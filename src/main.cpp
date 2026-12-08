/*
  OBD2-BLE: OBD-II gauges and trouble codes on a 2.8" CYD (ESP32-2432S028).

  Talks to a BLE ELM327 adapter (e.g. Vgate iCar Pro BLE 4.0) plugged into the
  vehicle's OBD port. Built for a 2006 Hummer H3 (J1850 VPW) and a 2011 Chevy
  Silverado (CAN). The vehicle is detected from its VIN (or, if the VIN can't
  be read, from the protocol), and the ELM327 auto-detects the protocol, so
  other vehicles work too with a generic profile.

  Pages (tabs at the top):
    GAUGES  RPM, speed, coolant, intake air, battery, load, throttle, fuel trims.
            Tap the RPM / speed area to switch between day and night brightness.
    MORE    Bank 2 fuel trims (V8), transmission temp (GM CAN trucks, experimental),
            timing advance, MAF, manifold pressure, fuel level.
    CODES   Read stored + pending trouble codes, check engine light status, clear codes.
    LINK    Vehicle, VIN, adapter details, protocol, readings per second, reconnect,
            pick a new adapter, recalibrate touch.

  First start: touch calibration (5 crosshairs), then a BLE scan to pick the
  adapter (remembered). Hold a finger on the screen while it starts to recalibrate.
*/

#include <Arduino.h>
#include <TFT_eSPI.h>
#include "ble_elm.h"
#include "dbglog.h"
#include <ELMduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ElegantOTA.h>
#include <lvgl.h>
#include <TouchWifiProvisioner.h>
#include "dtc_text.h"

#define FW_VERSION "0.2.0"
#define DEFAULT_HOSTNAME "obd2"  // http://obd2.local in home mode; configurable on the web page

// 2.8" CYD resistive touch (XPT2046 on its own pins, bit-banged)
#define XPT2046_IRQ 36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK 25
#define XPT2046_CS 33

#ifdef BOARD_FREENOVE_S3
// Freenove FNK0104S 4.0" (ESP32-S3): FT6336U capacitive touch on I2C, not the XPT2046 pins above.
#include <Wire.h>
#include "FT6336U.h"
#define TOUCH_SDA 16
#define TOUCH_SCL 15
#define TOUCH_RST 18
#define TOUCH_INT 17
#endif

// RGB LED (active low), kept off -- not present on the Freenove S3 board; GPIO 16/17 are the
// capacitive touch I2C pins there, so this block is skipped entirely on that build (see setup()).
#define LED_R 4
#define LED_G 16
#define LED_B 17

#define BL_PIN TFT_BL  // 21 on the 2.8" boards, 27 on the 4.0"
#define BL_CHANNEL 0

// Colours
#define C_BG TFT_BLACK
#define C_PANEL 0x18E3   // very dark grey
#define C_EDGE 0x4208    // dark grey
#define C_LABEL 0x9CF3   // light grey
#define C_TEXT TFT_WHITE
#define C_ACCENT 0x05FF  // cyan-blue
#define C_GOOD 0x07E0
#define C_WARN 0xFE60    // amber
#define C_BAD 0xF800

// Native resolution per panel: 320x240 on the 2.8"/3.5" boards, full 480x320 on the
// Freenove 4.0" (used to be a 320x240 layout letterboxed in the middle of that screen).
#ifdef BOARD_CYD40
static const int W = 480, H = 320;
#else
static const int W = 320, H = 240;
#endif
// Scales a coordinate/size from the original 320x240 design to the actual screen: identity
// on every board except cyd40, so this is the only thing that needed to change to make
// every screen use the 4.0" panel's full native area instead of a centred letterboxed one.
#define SX(v) ((int)((long)(v) * W / 320))
#define SY(v) ((int)((long)(v) * H / 240))

static const int TAB_H = SY(28);

TFT_eSPI tft;
ELM327 elm;
Preferences prefs;
static String hostName;  // mDNS/home-mode hostname, loaded from NVS ("host"), default DEFAULT_HOSTNAME

// ------------------------------------------------------------------ state
enum AppState { ST_PICK, ST_CONNECT, ST_INIT, ST_RUN, ST_HOME };
static void enterHome();
enum Page { PG_GAUGES, PG_MORE, PG_CODES, PG_LINK };
static AppState state = ST_CONNECT;
static Page page = PG_GAUGES;

// ------------------------------------------------------------------ vehicle profiles
struct Profile {
  const char *id;     // short tag for saved history when the VIN is unknown
  const char *name;
  uint8_t banks;      // 1 = inline engine (no bank 2 trims to ask for)
  bool gmTransTemp;   // GM CAN trucks: transmission temp via Mode 22 from the TCM
  bool diesel;        // compression ignition: no fuel trims, show boost instead
};
static const Profile PROF_H3 = {"H3", "Hummer H3", 1, false};
static const Profile PROF_SILVERADO = {"SILV", "Silverado", 2, true};
static const Profile PROF_GENERIC = {"GEN", "Vehicle", 2, false};
static const Profile PROF_DIESEL = {"DSL", "Diesel", 2, false, true};
static const Profile PROF_F73 = {"F73", "Ford 7.3L Diesel", 2, false, true};
static const Profile PROF_F60 = {"F60", "Ford 6.0L Diesel", 2, false, true};
static const Profile PROF_F64 = {"F64", "Ford 6.4L Diesel", 2, false, true};
static const Profile *profile = &PROF_GENERIC;
static String vin;          // empty if the vehicle did not report one
static int vinYear = 0;
static String detectedBy;   // "VIN" or "protocol"
static int codeAlert = 0;   // last code read: 0 none, 1 pending only, 2 stored codes

static uint8_t adapterMac[6];
static uint8_t adapterAddrType = 0;  // BLE_ADDR_PUBLIC/RANDOM/etc, as advertised; 0 (public) for old saved adapters
static bool haveAdapter = false;
static String adapterName;
static String protoText = "?";
static String elmVersion = "?";
static bool isCan = false;
static bool isDiesel = false;  // set at connect (see detectDiesel)
static bool invertColours = false;  // web page setting: invert relative to the build's default
static bool flipped = false;        // web page setting: screen turned 180 degrees (USB on the left)

static uint32_t lastEcuOk = 0;      // last successful reading from the vehicle
static bool ecuNoAnswer = false;    // ELM said UNABLE TO CONNECT (key off?)
static uint32_t pollPauseUntil = 0;
static int timeoutsInRow = 0;
static uint32_t okCount = 0, rateWindowStart = 0;
static float readingsPerSec = 0;

// ------------------------------------------------------------------ small UI helpers
struct Btn {
  int x, y, w, h;
};

static bool hit(const Btn &b, int x, int y) {
  return x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h;
}

static void drawButton(const Btn &b, const char *label, uint16_t color) {
  tft.fillRoundRect(b.x, b.y, b.w, b.h, SX(6), C_PANEL);
  tft.drawRoundRect(b.x, b.y, b.w, b.h, SX(6), color);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(color, C_PANEL);
#ifdef BOARD_CYD40
  // The 4" panel has enough headroom to show button labels a size up (font 4 vs 2), but a
  // few labels ("NEW ADAPTER", "RECONNECT"...) are too wide for the narrower buttons at that
  // size -- fall back to the normal size for those rather than overflow the button.
  int font = tft.textWidth(label, 4) <= b.w - SX(12) ? 4 : 2;
#else
  int font = 2;
#endif
  tft.drawString(label, b.x + b.w / 2, b.y + b.h / 2, font);
}

// Centred message screen (used while connecting etc.)
static void showMessage(const char *title, const String &l1 = "", const String &l2 = "", uint16_t color = C_ACCENT) {
  tft.fillScreen(C_BG);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(color, C_BG);
  tft.drawString(title, W / 2, SY(70), 4);
  tft.setTextColor(C_TEXT, C_BG);
#ifdef BOARD_CYD40
  // Short status lines ("IOS-Vlink", "BLE...") read better a size up on the 4" panel; a long
  // one ("Key ON so the adapter has power.") would overflow the screen at that size, so each
  // line falls back to the normal size on its own -- and l2 drops further down when l1 grew,
  // so a taller l1 never collides with it.
  int f1 = 2;
  if (l1.length()) {
    f1 = tft.textWidth(l1, 4) <= W - SX(24) ? 4 : 2;
    tft.drawString(l1, W / 2, SY(112), f1);
  }
  if (l2.length()) {
    int f2 = tft.textWidth(l2, 4) <= W - SX(24) ? 4 : 2;
    tft.drawString(l2, W / 2, SY(112) + (f1 == 4 ? SY(34) : SY(22)), f2);
  }
#else
  if (l1.length()) tft.drawString(l1, W / 2, SY(112), 2);
  if (l2.length()) tft.drawString(l2, W / 2, SY(134), 2);
#endif
}

// Always full brightness (a tap-to-dim night mode was too easy to trigger by accident in the car).
static void setBacklight() {
  ledcWrite(BL_CHANNEL, 255);
}

// Rotation, colour inversion and the 4.0" centred viewport. Safe to call again at any time.
static void applyDisplay() {
#ifdef TFT_INVERSION_ON
  const bool invBase = true;
#else
  const bool invBase = false;  // TFT_eSPI's ILI9341/ST7789/ST7796 init leaves inversion off
#endif
  tft.resetViewport();
  tft.setRotation(flipped ? 3 : 1);  // landscape: 1 = USB on the right, 3 = turned 180 degrees
  tft.invertDisplay(invBase != invertColours);
  tft.fillScreen(C_BG);
  // W/H match the physical panel exactly on every board now (480x320 native on cyd40, not
  // a centred 320x240 letterboxed inside it), so this is normally a no-op; kept as a safety
  // net in case a future board's W/H ever end up smaller than its physical panel.
  if (tft.width() > W || tft.height() > H) tft.setViewport((tft.width() - W) / 2, (tft.height() - H) / 2, W, H);
}

static String macToString(const uint8_t *m) {
  char s[18];
  snprintf(s, sizeof(s), "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
  return s;
}

// Draw a string, cutting it short with ".." if it is wider than maxW pixels.
static void drawFit(String s, int x, int y, int font, int maxW) {
  if (tft.textWidth(s, font) > maxW) {
    while (s.length() > 1 && tft.textWidth(s + "..", font) > maxW) s.remove(s.length() - 1);
    s += "..";
  }
  tft.drawString(s, x, y, font);
}

// ------------------------------------------------------------------ touch (bit-banged XPT2046)
// Same driver and 5-point calibration as CYD-PhotoFrame: panels differ between board
// revisions (axes swapped, skewed), so a fitted transform is stored.
struct RawTouch {
  uint16_t xRaw, yRaw, zRaw;
};
static float touchAff[6];
static bool haveAff = false;

static void xptWrite(uint8_t cmd) {
  for (int i = 7; i >= 0; i--) {
    digitalWrite(XPT2046_MOSI, cmd & (1 << i));
    digitalWrite(XPT2046_CLK, LOW);
    delayMicroseconds(5);
    digitalWrite(XPT2046_CLK, HIGH);
    delayMicroseconds(5);
  }
  digitalWrite(XPT2046_MOSI, LOW);
  digitalWrite(XPT2046_CLK, LOW);
}

static uint16_t xptConvert(uint8_t cmd) {
  xptWrite(cmd);
  uint16_t v = 0;
  for (int i = 15; i >= 0; i--) {
    digitalWrite(XPT2046_CLK, HIGH);
    delayMicroseconds(5);
    digitalWrite(XPT2046_CLK, LOW);
    delayMicroseconds(5);
    v |= digitalRead(XPT2046_MISO) << i;
  }
  return v >> 4;
}

static uint16_t median3(uint16_t a, uint16_t b, uint16_t c) {
  if (a > b) { uint16_t t = a; a = b; b = t; }
  if (b > c) { b = c; }
  return a > b ? a : b;
}

#if defined(BOARD_FREENOVE_S3)
// Freenove FNK0104S: FT6336U capacitive touch (I2C, pins above). The controller already reports
// an absolute position (just in its own portrait frame), not raw ADC counts, so there is no
// 5-point calibration here -- touchXY() takes xRaw/yRaw as final coordinates for this board.
// They are still mapped to the same "normal" (non-flipped) landscape orientation the XPT2046
// boards calibrate to, so the shared 180-degree "flipped" mirror in touchXY() keeps working.
// A direct 5-byte burst read is used instead of the FT6336U library's scan(), which puts a
// 10 ms delay on every register read and makes quick taps invisible to a poller.
static FT6336U ctp(TOUCH_SDA, TOUCH_SCL, TOUCH_RST, TOUCH_INT);

static void xptBegin() {
  ctp.begin();
  Wire.setClock(400000);
}

static bool rawTouched(RawTouch &p) {
  Wire.beginTransmission(0x38);
  Wire.write(0x02);  // TD_STATUS
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)0x38, (uint8_t)5) != 5) return false;
  uint8_t status = Wire.read() & 0x0F;
  uint8_t xh = Wire.read(), xl = Wire.read(), yh = Wire.read(), yl = Wire.read();
  if (status == 0 || status > 2) return false;
  int rawX = constrain(((xh & 0x0F) << 8) | xl, 0, H - 1);  // panel's own portrait frame
  int rawY = constrain(((yh & 0x0F) << 8) | yl, 0, W - 1);
  p.xRaw = rawY;              // normal (non-flipped) landscape orientation
  p.yRaw = (H - 1) - rawX;
  p.zRaw = 1;
  return true;
}
#elif defined(TOUCH_CS)
// 4.0" board: touch shares the display's SPI bus, so TFT_eSPI reads it (a bit-banged
// driver would take over the display's pins). Raw 12-bit values go through the same
// 5-point calibration as the 2.8" boards.
static void xptBegin() {}

static bool rawTouched(RawTouch &p) {
  uint16_t z = tft.getTouchRawZ();
  if (z < 350) return false;
  uint16_t x, y;
  tft.getTouchRaw(&x, &y);
  p.xRaw = x;
  p.yRaw = y;
  p.zRaw = z;
  return true;
}
#else
static void xptBegin() {
  pinMode(XPT2046_MOSI, OUTPUT);
  pinMode(XPT2046_MISO, INPUT);
  pinMode(XPT2046_CLK, OUTPUT);
  pinMode(XPT2046_CS, OUTPUT);
  digitalWrite(XPT2046_CS, HIGH);
  digitalWrite(XPT2046_CLK, LOW);
}

static bool rawTouched(RawTouch &p) {
  digitalWrite(XPT2046_CS, LOW);
  int z = xptConvert(0xB1) + 4095 - xptConvert(0xC1);
  if (z < 400) {
    digitalWrite(XPT2046_CS, HIGH);
    return false;
  }
  xptConvert(0x91);  // first conversion after a channel change is unreliable
  xptConvert(0xD1);
  uint16_t x[3], y[3];
  for (int k = 0; k < 3; k++) {
    y[k] = xptConvert(0xD1);
    x[k] = xptConvert(0x91);
  }
  xptConvert(0xD0);  // back to power-down
  digitalWrite(XPT2046_CS, HIGH);
  p.xRaw = median3(x[0], x[1], x[2]);
  p.yRaw = median3(y[0], y[1], y[2]);
  p.zRaw = z;
  return true;
}
#endif

static bool solve3(const double A[3][3], const double b[3], double out[3]) {
  auto det = [](const double m[3][3]) {
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
           m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
  };
  double d = det(A);
  if (fabs(d) < 1e-6) return false;
  for (int c = 0; c < 3; c++) {
    double M[3][3];
    memcpy(M, A, sizeof(M));
    for (int r = 0; r < 3; r++) M[r][c] = b[r];
    out[c] = det(M) / d;
  }
  return true;
}

static bool fitAffine(const double *rx, const double *ry, const double *sx, const double *sy, int n, float out[6], double &rms) {
  double A[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, (double)n}};
  double bx[3] = {0, 0, 0}, by[3] = {0, 0, 0};
  for (int i = 0; i < n; i++) {
    A[0][0] += rx[i] * rx[i];
    A[0][1] += rx[i] * ry[i];
    A[0][2] += rx[i];
    A[1][1] += ry[i] * ry[i];
    A[1][2] += ry[i];
    bx[0] += rx[i] * sx[i]; bx[1] += ry[i] * sx[i]; bx[2] += sx[i];
    by[0] += rx[i] * sy[i]; by[1] += ry[i] * sy[i]; by[2] += sy[i];
  }
  A[1][0] = A[0][1];
  A[2][0] = A[0][2];
  A[2][1] = A[1][2];
  double px[3], py[3];
  if (!solve3(A, bx, px) || !solve3(A, by, py)) return false;
  double sum = 0;
  for (int i = 0; i < n; i++) {
    double ex = px[0] * rx[i] + px[1] * ry[i] + px[2] - sx[i];
    double ey = py[0] * rx[i] + py[1] * ry[i] + py[2] - sy[i];
    sum += ex * ex + ey * ey;
  }
  rms = sqrt(sum / n);
  for (int k = 0; k < 3; k++) {
    out[k] = (float)px[k];
    out[3 + k] = (float)py[k];
  }
  return true;
}

static void calibrateTouch() {
  const int insetX = SX(30), insetY = SY(30);
  const int tx[5] = {insetX, W - insetX, W - insetX, insetX, W / 2};
  const int ty[5] = {insetY, insetY, H - insetY, H - insetY, H / 2};
  double rx[5], ry[5], sx[5], sy[5];
  float fit[6];
  double rms = 0;
  bool ok = false;

  showMessage("Touch calibration", "Touch each crosshair as it appears");
  delay(2000);
  RawTouch p;
  for (int attempt = 0; attempt < 3 && !ok; attempt++) {
    for (int i = 0; i < 5; i++) {
      tft.fillScreen(C_BG);
      tft.drawFastHLine(tx[i] - SX(14), ty[i], SX(29), TFT_WHITE);
      tft.drawFastVLine(tx[i], ty[i] - SY(14), SY(29), TFT_WHITE);
      tft.drawCircle(tx[i], ty[i], SX(8), C_GOOD);
      tft.setTextDatum(MC_DATUM);
      tft.setTextColor(C_WARN, C_BG);
#ifdef BOARD_CYD40
      tft.drawString(String("Touch the crosshair ") + (i + 1) + "/5", W / 2, i == 4 ? H / 2 + SY(36) : H / 2, 4);
#else
      tft.drawString(String("Touch the crosshair ") + (i + 1) + "/5", W / 2, i == 4 ? H / 2 + SY(36) : H / 2, 2);
#endif
      while (rawTouched(p)) delay(10);
      delay(250);
      while (!rawTouched(p)) delay(10);
      double sumX = 0, sumY = 0;
      int n = 0;
      delay(60);
      for (int k = 0; k < 24 && rawTouched(p); k++) {
        sumX += p.xRaw;
        sumY += p.yRaw;
        n++;
        delay(8);
      }
      if (n == 0) { i--; continue; }
      rx[i] = sumX / n; ry[i] = sumY / n;
      // Store the fit in the normal orientation (touchXY mirrors it when turned 180 degrees).
      sx[i] = flipped ? W - 1 - tx[i] : tx[i];
      sy[i] = flipped ? H - 1 - ty[i] : ty[i];
    }
    ok = fitAffine(rx, ry, sx, sy, 5, fit, rms) && rms <= 12.0;
    Serial.printf("Touch cal: %s, rms %.1f px\n", ok ? "ok" : "inconsistent", rms);
    if (!ok) {
      showMessage("Taps were not consistent", "Let's try again", "", C_WARN);
      delay(1800);
    }
  }
  while (rawTouched(p)) delay(10);
  if (ok) {
    memcpy(touchAff, fit, sizeof(touchAff));
    haveAff = true;
    prefs.putBytes("aff", touchAff, sizeof(touchAff));
  }
}

static bool touchXY(int &x, int &y) {
  RawTouch p;
  if (!rawTouched(p)) return false;
#ifdef BOARD_FREENOVE_S3
  x = p.xRaw;
  y = p.yRaw;
#else
  if (haveAff) {
    x = lroundf(touchAff[0] * p.xRaw + touchAff[1] * p.yRaw + touchAff[2]);
    y = lroundf(touchAff[3] * p.xRaw + touchAff[4] * p.yRaw + touchAff[5]);
  } else {
    x = map(p.xRaw, 0, 4095, 0, W - 1);
    y = map(p.yRaw, 0, 4095, 0, H - 1);
  }
#endif
  // The calibration is kept in the normal orientation; a 180-degree turn just mirrors it.
  if (flipped) {
    x = W - 1 - x;
    y = H - 1 - y;
  }
  x = constrain(x, 0, W - 1);
  y = constrain(y, 0, H - 1);
  return true;
}

// True once per press (on the finger going down).
static bool getTap(int &x, int &y) {
  static uint32_t lastPoll = 0, lastDown = 0;
  static bool isDown = false;
  if (millis() - lastPoll < 20) return false;
  lastPoll = millis();
  int tx, ty;
  bool down = touchXY(tx, ty);
  if (down) lastDown = millis();
  bool nowDown = millis() - lastDown < 150;
  bool tap = down && !isDown;
  isDown = nowDown;
  if (tap) {
    x = tx;
    y = ty;
  }
  return tap;
}

// ------------------------------------------------------------------ live values
enum PidId {
  P_RPM, P_SPD, P_ECT, P_IAT, P_VOLT, P_LOAD, P_TPS, P_STFT, P_LTFT,             // GAUGES page
  P_STFT2, P_LTFT2, P_TIMING, P_MAF, P_MAP, P_FUEL, P_TRANS,                     // MORE page
  P_BARO,                                                                         // diesels: for boost
  P_COUNT
};

struct Pid {
  float (*read)();
  float (*conv)(float);
  float value;
  bool valid;
  bool unsupported;
  uint8_t fails;
  uint32_t retryAt;
  bool dirty;
};

static float cToF(float c) { return c * 9.0f / 5.0f + 32.0f; }
static float kphToMph(float k) { return k * 0.621371f; }

static float rdRpm() { return elm.rpm(); }
static float rdSpd() { return (float)elm.kph(); }
static float rdEct() { return elm.engineCoolantTemp(); }
static float rdIat() { return elm.intakeAirTemp(); }
static float rdVolt() { return elm.batteryVoltage(); }
static float rdLoad() { return elm.engineLoad(); }
static float rdTps() { return elm.throttle(); }
static float rdStft() { return elm.shortTermFuelTrimBank_1(); }
static float rdLtft() { return elm.longTermFuelTrimBank_1(); }
static float rdStft2() { return elm.shortTermFuelTrimBank_2(); }
static float rdLtft2() { return elm.longTermFuelTrimBank_2(); }
static float rdTiming() { return elm.timingAdvance(); }
static float rdMaf() { return elm.mafRate(); }
static float rdMap() { return (float)elm.manifoldPressure(); }
static float rdFuel() { return elm.fuelLevel(); }
static float rdBaro() { return (float)elm.absBaroPressure(); }

// Mode 01 PID number of each value (0 = not a Mode 01 PID: battery volts come from the
// adapter, trans temp is GM Mode 22).
static const uint8_t PID_CODE[P_COUNT] = {0x0C, 0x0D, 0x05, 0x0F, 0, 0x04, 0x11, 0x06, 0x07,
                                          0x08, 0x09, 0x0E, 0x10, 0x0B, 0x2F, 0, 0x33};

// Which Mode 01 PIDs the engine computer says it supports (PIDs 00 / 20 / 40 bitmaps).
// Some computers answer an unsupported PID with zeros instead of NO DATA (a 2001 Ford
// diesel showed fuel trims of -100/-100), so values not in the map are never asked for.
// The 4 bytes after "41 <base>" cover PIDs base+1 .. base+32, first byte's top bit = base+1,
// so PID p is bit 7-((p-1)%8) of pidSup[(p-1)/8].
static uint8_t pidSup[12];     // PIDs 0x01..0x60
static bool pidMapKnown = false;

static bool pidBit(uint8_t pid) {
  return pid >= 1 && pid <= 0x60 && (pidSup[(pid - 1) / 8] & (0x80 >> ((pid - 1) % 8)));
}

static bool pidSupported(uint8_t pid) {
  if (!pidMapKnown || pid == 0) return true;
  return pidBit(pid);
}

static bool notSupported(int id) {
  return pidMapKnown && PID_CODE[id] && !pidSupported(PID_CODE[id]);
}

// P_TRANS has no reader: it is a blocking GM-specific request (see readGmTransTemp).
static Pid pids[P_COUNT] = {
  {rdRpm, nullptr},    {rdSpd, kphToMph},   {rdEct, cToF},       {rdIat, cToF},     {rdVolt, nullptr},
  {rdLoad, nullptr},   {rdTps, nullptr},    {rdStft, nullptr},   {rdLtft, nullptr},
  {rdStft2, nullptr},  {rdLtft2, nullptr},  {rdTiming, nullptr}, {rdMaf, nullptr},  {rdMap, nullptr},
  {rdFuel, nullptr},   {nullptr, nullptr},  {rdBaro, nullptr},
};
static const PidId COLD[] = {P_ECT, P_VOLT, P_IAT, P_LOAD, P_TPS, P_STFT, P_LTFT, P_MAP, P_BARO};
static const int N_COLD = sizeof(COLD) / sizeof(COLD[0]);
static const PidId MORE_LIST[] = {P_STFT2, P_LTFT2, P_TIMING, P_MAF, P_MAP, P_FUEL, P_VOLT};
static const int N_MORE = sizeof(MORE_LIST) / sizeof(MORE_LIST[0]);

static int curPid = -1;  // PID query in flight, or -1

static void invalidateAll() {
  for (Pid &p : pids) {
    if (p.valid) p.dirty = true;
    p.valid = false;
  }
}

static void resetPids() {
  for (Pid &p : pids) {
    p.valid = false;
    p.unsupported = false;
    p.fails = 0;
    p.dirty = true;
  }
  curPid = -1;
}

static bool usable(int i) {
  Pid &p = pids[i];
  if (!p.read) return false;
  if ((i == P_STFT2 || i == P_LTFT2) && profile->banks < 2) return false;
  if (notSupported(i)) return false;
  if (i == P_BARO && !isDiesel) return false;
  if (p.unsupported && millis() >= p.retryAt) {
    p.unsupported = false;
    p.fails = 0;
  }
  return !p.unsupported;
}

static bool usableTrans() {
  Pid &p = pids[P_TRANS];
  if (p.unsupported && millis() >= p.retryAt) {
    p.unsupported = false;
    p.fails = 0;
  }
  return !p.unsupported;
}

// RPM and speed every other query; the slower values take turns in between.
// On the MORE page only that page's values (plus battery) are asked for.
static int nextPid() {
  static uint8_t slot = 0;
  static uint8_t cold = 0;
  static uint8_t more = 0;
  if (page == PG_MORE) {
    for (int k = 0; k < N_MORE; k++) {
      int id = MORE_LIST[more++ % N_MORE];
      if (usable(id)) return id;
    }
    return P_VOLT;
  }
  for (int guard = 0; guard < 12; guard++) {
    uint8_t s = slot++ % 4;
    if (s == 0 && usable(P_RPM)) return P_RPM;
    if (s == 2 && usable(P_SPD)) return P_SPD;
    if (s == 1 || s == 3) {
      for (int k = 0; k < N_COLD; k++) {
        int id = COLD[cold++ % N_COLD];
        // gauges page: fuel trims on gas engines, boost (manifold + baro) on diesels
        if (isDiesel ? (id == P_STFT || id == P_LTFT) : (id == P_MAP || id == P_BARO)) continue;
        if (usable(id)) return id;
      }
    }
  }
  return P_VOLT;  // answered by the adapter itself, always works
}

static void enterInit();
static void readGmTransTemp();
static uint32_t nextTransAt = 0;

// One step of the non-blocking query cycle. Call often.
static void pollStep() {
  if (millis() < pollPauseUntil) return;
  // Between normal queries, every 2 s on the MORE page: GM transmission temp (blocking).
  if (curPid < 0 && page == PG_MORE && profile->gmTransTemp && millis() >= nextTransAt && usableTrans()) {
    nextTransAt = millis() + 2000;
    readGmTransTemp();
    return;
  }
  if (curPid < 0) curPid = nextPid();
  Pid &p = pids[curPid];
  float v = p.read();
  int8_t s = elm.nb_rx_state;
  if (s == ELM_GETTING_MSG) return;

  if (s == ELM_SUCCESS) {
    float nv = p.conv ? p.conv(v) : v;
    if (!p.valid || fabsf(nv - p.value) > 0.05f) p.dirty = true;
    p.value = nv;
    p.valid = true;
    p.fails = 0;
    timeoutsInRow = 0;
    if (curPid != P_VOLT) {
      lastEcuOk = millis();
      ecuNoAnswer = false;
    }
    okCount++;
  } else if (s == ELM_NO_DATA) {
    timeoutsInRow = 0;
    if (++p.fails >= 3) {
      p.unsupported = true;
      p.retryAt = millis() + 60000;
      if (p.valid) p.dirty = true;
      p.valid = false;
      Serial.printf("PID %d: no data, skipping for a minute\n", curPid);
    }
  } else if (s == ELM_UNABLE_TO_CONNECT) {
    // Adapter is fine but the vehicle does not answer: usually the key is off.
    ecuNoAnswer = true;
    invalidateAll();
    pollPauseUntil = millis() + 2000;
  } else {
    Serial.printf("PID %d error %d\n", curPid, s);
    if (++timeoutsInRow >= 4) {
      timeoutsInRow = 0;
      curPid = -1;
      invalidateAll();
      enterInit();
      return;
    }
  }
  curPid = -1;
}

// Let a query that is still in flight finish before sending something else.
static void finishPending() {
  uint32_t t = millis();
  while (curPid >= 0 && millis() - t < 8000) pollStep();
  curPid = -1;
}

// ------------------------------------------------------------------ tab bar
static const int N_TABS = 4;
static const Btn TABS[N_TABS] = {{SX(0), 0, SX(72), TAB_H}, {SX(72), 0, SX(72), TAB_H}, {SX(144), 0, SX(72), TAB_H}, {SX(216), 0, SX(72), TAB_H}};
static const char *TAB_NAMES[N_TABS] = {"GAUGES", "MORE", "CODES", "LINK"};

static void drawTabs() {
  tft.fillRect(0, 0, W, TAB_H, C_BG);
  for (int i = 0; i < N_TABS; i++) {
    bool sel = (int)page == i;
    const Btn &b = TABS[i];
    tft.fillRect(b.x + 1, b.y, b.w - 2, b.h - 2, sel ? C_ACCENT : C_PANEL);
    tft.setTextDatum(MC_DATUM);
    // the CODES tab turns red (stored codes) or amber (pending only) when there are codes
    uint16_t fg = sel ? TFT_BLACK : C_LABEL;
    if (i == PG_CODES && codeAlert) fg = codeAlert == 2 ? C_BAD : C_WARN;
    tft.setTextColor(fg, sel ? C_ACCENT : C_PANEL);
    tft.drawString(TAB_NAMES[i], b.x + b.w / 2, b.h / 2 - 1, 2);
  }
  tft.drawFastHLine(0, TAB_H - 1, W, C_EDGE);
}

static uint16_t linkColor() {
  if (!bleConnected()) return C_BAD;
  if (millis() - lastEcuOk < 3000) return C_GOOD;
  return C_WARN;
}

static void drawStatusDot(bool force = false) {
  static uint16_t shown = 0;
  uint16_t c = linkColor();
  if (!force && c == shown) return;
  shown = c;
  tft.fillCircle(SX(304), TAB_H / 2 - 1, SX(8), c);
}

// ------------------------------------------------------------------ gauges page
struct Tile {
  int x, y;
  const char *label;
};
static const int TILE_W = SX(100), TILE_H = SY(52);
static const Tile TILES[6] = {
  {SX(4), SY(124), "Coolant (F)"}, {SX(110), SY(124), "Intake air (F)"}, {SX(216), SY(124), "Battery (V)"},
  {SX(4), SY(180), "Load (%)"},    {SX(110), SY(180), "Throttle (%)"},   {SX(216), SY(180), "Trim S/L (%)"},
};

static const Tile BOOST_TILE = {SX(216), SY(180), "Boost (psi)"};  // replaces fuel trims on diesels

static void drawTileFrame(const Tile &t) {
  tft.fillRoundRect(t.x, t.y, TILE_W, TILE_H, SX(6), C_PANEL);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_LABEL, C_PANEL);
  tft.drawString(t.label, t.x + SX(6), t.y + SY(4), 2);
}

static void drawGaugesStatic() {
  tft.fillRect(0, TAB_H, W, H - TAB_H, C_BG);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(C_LABEL, C_BG);
  tft.drawString("RPM", SX(168), SY(84), 2);
  tft.drawString("MPH", SX(312), SY(84), 2);
  for (int i = 0; i < 6; i++) drawTileFrame(i == 5 && isDiesel ? BOOST_TILE : TILES[i]);
  for (Pid &p : pids) p.dirty = true;
}

static void drawBigNumber(const Pid &p, int rightX, int maxW, int rounding) {
  tft.setTextDatum(TR_DATUM);
  tft.setTextPadding(maxW);
  if (p.valid) {
    long v = lroundf(p.value / rounding) * rounding;
    if (v < 0) v = 0;
    tft.setTextColor(C_TEXT, C_BG);
    tft.drawString(String(v), rightX, SY(34), 7);
  } else {
    tft.setTextColor(C_EDGE, C_BG);
    tft.drawString("--", rightX, SY(34), 7);
  }
  tft.setTextPadding(0);
}

static void drawRpmBar() {
  const int x = SX(8), y = SY(104), w = SX(304), h = SY(12);
  const int maxRpm = isDiesel ? 4000 : 6000;  // diesels redline around 3000-3500
  float v = pids[P_RPM].valid ? pids[P_RPM].value : 0;
  int fill = constrain((int)(v / maxRpm * w), 0, w);
  uint16_t c = v < maxRpm * 0.75f ? C_GOOD : (v < maxRpm * 0.87f ? C_WARN : C_BAD);
  tft.fillRect(x, y, fill, h, c);
  tft.fillRect(x + fill, y, w - fill, h, C_PANEL);
  // 1000 rpm tick marks
  for (int r = 1000; r < maxRpm; r += 1000) tft.drawFastVLine(x + r * w / maxRpm, y, h, C_BG);
}

static void drawTileValue(const Tile &t, const String &text, uint16_t color) {
  tft.fillRect(t.x + SX(4), t.y + SY(22), TILE_W - SX(8), TILE_H - SY(26), C_PANEL);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(color, C_PANEL);
  tft.drawString(text, t.x + TILE_W / 2, t.y + SY(35), 4);
}

static void drawSimpleTile(const Tile &tile, PidId id, int decimals, uint16_t color) {
  const Pid &p = pids[id];
  if (!p.valid) drawTileValue(tile, notSupported(id) ? "n/a" : "--", C_EDGE);
  else drawTileValue(tile, String(p.value, decimals), color);
}

static String signedInt(float v) {
  long n = lroundf(v);
  return (n > 0 ? "+" : "") + String(n);
}

// Short / long term fuel trim pair, e.g. "+2/-5"
static void drawTrimTile(const Tile &tile, PidId sid, PidId lid) {
  const Pid &s = pids[sid], &l = pids[lid];
  if (!s.valid && !l.valid) {
    drawTileValue(tile, notSupported(sid) && notSupported(lid) ? "n/a" : "--", C_EDGE);
  } else {
    float worst = max(s.valid ? fabsf(s.value) : 0.0f, l.valid ? fabsf(l.value) : 0.0f);
    String txt = (s.valid ? signedInt(s.value) : String("-")) + "/" + (l.valid ? signedInt(l.value) : String("-"));
    drawTileValue(tile, txt, worst > 25 ? C_BAD : worst > 15 ? C_WARN : C_TEXT);
  }
}

static void updateGauges() {
  if (pids[P_RPM].dirty) {
    drawBigNumber(pids[P_RPM], SX(168), SX(160), 10);
    drawRpmBar();
    pids[P_RPM].dirty = false;
  }
  if (pids[P_SPD].dirty) {
    drawBigNumber(pids[P_SPD], SX(312), SX(136), 1);
    pids[P_SPD].dirty = false;
  }
  if (pids[P_ECT].dirty) {
    float v = pids[P_ECT].value;
    drawSimpleTile(TILES[0], P_ECT, 0, v >= 230 ? C_BAD : v >= 220 ? C_WARN : v < 140 ? C_ACCENT : C_TEXT);
    pids[P_ECT].dirty = false;
  }
  if (pids[P_IAT].dirty) {
    drawSimpleTile(TILES[1], P_IAT, 0, C_TEXT);
    pids[P_IAT].dirty = false;
  }
  if (pids[P_VOLT].dirty) {
    float v = pids[P_VOLT].value;
    drawSimpleTile(TILES[2], P_VOLT, 1, (v < 11.8f || v > 15.2f) ? C_BAD : v < 12.2f ? C_WARN : C_TEXT);
    pids[P_VOLT].dirty = false;
  }
  if (pids[P_LOAD].dirty) {
    drawSimpleTile(TILES[3], P_LOAD, 0, C_TEXT);
    pids[P_LOAD].dirty = false;
  }
  if (pids[P_TPS].dirty) {
    drawSimpleTile(TILES[4], P_TPS, 0, C_TEXT);
    pids[P_TPS].dirty = false;
  }
  if (isDiesel && (pids[P_MAP].dirty || pids[P_BARO].dirty)) {
    // boost = manifold absolute pressure - barometric (sea level if the truck doesn't report it)
    const Pid &m = pids[P_MAP], &b = pids[P_BARO];
    if (!m.valid) drawTileValue(BOOST_TILE, notSupported(P_MAP) ? "n/a" : "--", C_EDGE);
    else {
      float psi = (m.value - (b.valid ? b.value : 101.3f)) * 0.145038f;
      if (psi < 0) psi = 0;
      drawTileValue(BOOST_TILE, String(psi, 1), C_TEXT);
    }
    pids[P_MAP].dirty = pids[P_BARO].dirty = false;
  } else if (!isDiesel && (pids[P_STFT].dirty || pids[P_LTFT].dirty)) {
    drawTrimTile(TILES[5], P_STFT, P_LTFT);
    pids[P_STFT].dirty = pids[P_LTFT].dirty = false;
  }
}

// ------------------------------------------------------------------ MORE page
static const Tile MORE_TILES[6] = {
  {SX(4), SY(40), "B2 trim S/L (%)"}, {SX(110), SY(40), "Trans (F)"},     {SX(216), SY(40), "Timing (deg)"},
  {SX(4), SY(100), "MAF (g/s)"},      {SX(110), SY(100), "Manifold kPa"}, {SX(216), SY(100), "Fuel level %"},
};

static void drawMoreStatic() {
  tft.fillRect(0, TAB_H, W, H - TAB_H, C_BG);
  for (const Tile &t : MORE_TILES) drawTileFrame(t);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_LABEL, C_BG);
  int y = SY(164);
  tft.drawString(String(profile->name) + (vinYear ? String(" ") + vinYear : String("")) + " (by " + detectedBy + ")", SX(8), y, 2);
  tft.setTextColor(C_EDGE, C_BG);
  if (isDiesel) tft.drawString("Diesel: no fuel trims. Boost is on GAUGES.", SX(8), y + SY(20), 2);
  else if (profile->banks < 2) tft.drawString("Inline engine: no bank 2.", SX(8), y + SY(20), 2);
  if (profile->gmTransTemp) tft.drawString("Trans temp is GM-specific (experimental).", SX(8), y + SY(40), 2);
  else tft.drawString("Trans temp: GM CAN trucks only.", SX(8), y + SY(40), 2);
  for (Pid &p : pids) p.dirty = true;
}

static void updateMore() {
  if (pids[P_STFT2].dirty || pids[P_LTFT2].dirty) {
    if (profile->banks < 2) drawTileValue(MORE_TILES[0], "n/a", C_EDGE);
    else drawTrimTile(MORE_TILES[0], P_STFT2, P_LTFT2);
    pids[P_STFT2].dirty = pids[P_LTFT2].dirty = false;
  }
  if (pids[P_TRANS].dirty) {
    float v = pids[P_TRANS].value;
    if (!profile->gmTransTemp) drawTileValue(MORE_TILES[1], "n/a", C_EDGE);
    else drawSimpleTile(MORE_TILES[1], P_TRANS, 0, v >= 240 ? C_BAD : v >= 210 ? C_WARN : C_TEXT);
    pids[P_TRANS].dirty = false;
  }
  if (pids[P_TIMING].dirty) {
    drawSimpleTile(MORE_TILES[2], P_TIMING, 0, C_TEXT);
    pids[P_TIMING].dirty = false;
  }
  if (pids[P_MAF].dirty) {
    drawSimpleTile(MORE_TILES[3], P_MAF, 1, C_TEXT);
    pids[P_MAF].dirty = false;
  }
  if (pids[P_MAP].dirty) {
    drawSimpleTile(MORE_TILES[4], P_MAP, 0, C_TEXT);
    pids[P_MAP].dirty = false;
  }
  if (pids[P_FUEL].dirty) {
    float v = pids[P_FUEL].value;
    drawSimpleTile(MORE_TILES[5], P_FUEL, 0, v < 10 ? C_BAD : v < 20 ? C_WARN : C_TEXT);
    pids[P_FUEL].dirty = false;
  }
}

// ------------------------------------------------------------------ codes page
struct Dtc {
  char code[6];
  bool pending;
};
static Dtc dtcs[24];
static int dtcCount = 0;
static bool codesRead = false;
static bool codesError = false;
static int milState = -1;  // -1 unknown, 0 off, 1 on
static int milCount = 0;
static String codesNote;

// CODES page views
enum CodesView { CV_CURRENT, CV_HISTORY, CV_DETAIL, CV_CONFIRM_CLEAR, CV_CONFIRM_ERASE };
static CodesView codesView = CV_CURRENT;
static CodesView detailBack = CV_CURRENT;  // where BACK goes from the detail view
static char detailCode[6];
static int histPage = 0;

// Tappable code rows of the list currently on screen
static const int ROW_H = SY(21);
static const int MAX_ROWS = 8;
static char rowCode[MAX_ROWS][6];
static int rowTop[MAX_ROWS];
static int rowCount = 0;

// Three buttons along the bottom (CODES and LINK pages), and the two-button confirm row
static const Btn B3[3] = {{SX(4), SY(200), SX(100), SY(36)}, {SX(110), SY(200), SX(100), SY(36)}, {SX(216), SY(200), SX(100), SY(36)}};
static const Btn BTN_CANCEL = {SX(4), SY(200), SX(152), SY(36)};
static const Btn BTN_CONFIRM = {SX(164), SY(200), SX(152), SY(36)};

// ------------------------------------------------------------------ saved code history
// Kept in NVS (survives power-off). One entry per vehicle + code. There is no clock, so
// times are "drives": a drive is one power-up during which the vehicle answered.
struct FreezeFrame {
  uint8_t valid;
  uint8_t mph;
  uint8_t load;
  int8_t stft, ltft;
  uint16_t rpm;
  int16_t coolF, iatF;
};

struct HistEntry {
  char code[6];
  char veh[9];            // last 8 VIN characters, or the profile id
  uint8_t flags;          // HF_* below
  uint16_t firstDrive, lastDrive, drives, clearedDrive;
  FreezeFrame ff;
};
// HF_CLEARED: cleared with the CYD. HF_GONE: no longer reported by the vehicle (cleared by another
// tool, battery disconnected, or dropped by the engine computer). Both keep the drive in clearedDrive.
static const uint8_t HF_STORED = 1, HF_PENDING = 2, HF_CLEARED = 4, HF_GONE = 8;
static const int HIST_MAX = 40;
static const uint8_t HIST_VERSION = 1;
static HistEntry hist[HIST_MAX];
static int histCount = 0;
static String vehTag;
static uint16_t currentDrive = 0;
static String driveCountedFor;  // vehicle whose drive counter was bumped this power-up

static void histLoad() {
  histCount = 0;
  if (prefs.getUChar("histv", 0) != HIST_VERSION) return;
  size_t len = prefs.getBytesLength("hist");
  if (len == 0 || len % sizeof(HistEntry) || len > sizeof(hist)) return;
  prefs.getBytes("hist", hist, len);
  histCount = len / sizeof(HistEntry);
}

static void histSave() {
  prefs.putUChar("histv", HIST_VERSION);
  if (histCount == 0) prefs.remove("hist");
  else prefs.putBytes("hist", hist, histCount * sizeof(HistEntry));
}

static HistEntry *histFind(const char *code) {
  for (int i = 0; i < histCount; i++)
    if (vehTag == hist[i].veh && strcmp(hist[i].code, code) == 0) return &hist[i];
  return nullptr;
}

// Count this power-up as a new drive for the vehicle (once per power-up).
// v0.5.3 and older misread J1850 VINs (frame headers read as letters), giving tags like
// "6I6820I9" for a real tail "6820xxx9...": c9 I c10 c11 c12 c13 I c14. Move that history
// (and its drive count) to the real VIN once it is read correctly.
static void histAdoptMisreadVin() {
  if (vin.length() != 17) return;
  String bad;
  for (int i = 0; i < histCount; i++) {
    String t(hist[i].veh);
    if (t.length() != 8 || (t.indexOf('I') < 0 && t.indexOf('O') < 0 && t.indexOf('Q') < 0)) continue;
    if (t.substring(2, 6) != vehTag.substring(0, 4) || t[7] != vehTag[4]) continue;
    strlcpy(hist[i].veh, vehTag.c_str(), sizeof(hist[i].veh));
    bad = t;
  }
  if (!bad.length()) return;
  String oldKey = "dv_" + bad, newKey = "dv_" + vehTag;
  uint16_t oldDrives = prefs.getUShort(oldKey.c_str(), 0);
  if (oldDrives > prefs.getUShort(newKey.c_str(), 0)) prefs.putUShort(newKey.c_str(), oldDrives);
  prefs.remove(oldKey.c_str());
  prefs.remove(("vn_" + bad).c_str());
  histSave();
  Serial.printf("History moved from misread VIN tag %s to %s\n", bad.c_str(), vehTag.c_str());
}

static void histStartDrive() {
  vehTag = vin.length() == 17 ? vin.substring(9) : String(profile->id);
  if (driveCountedFor == vehTag) return;
  histAdoptMisreadVin();
  String key = "dv_" + vehTag;
  prefs.putString(("vn_" + vehTag).c_str(), (vinYear ? String(vinYear) + " " : String("")) + profile->name);
  currentDrive = prefs.getUShort(key.c_str(), 0) + 1;
  prefs.putUShort(key.c_str(), currentDrive);
  driveCountedFor = vehTag;
  Serial.printf("Vehicle %s, drive %u\n", vehTag.c_str(), currentDrive);
}

static void histRecord(const char *code, bool pending, const FreezeFrame *ff) {
  HistEntry *e = histFind(code);
  if (!e) {
    if (histCount >= HIST_MAX) {  // full: drop the entry seen longest ago
      int old = 0;
      for (int i = 1; i < histCount; i++)
        if (hist[i].lastDrive < hist[old].lastDrive) old = i;
      hist[old] = hist[--histCount];
    }
    e = &hist[histCount++];
    memset(e, 0, sizeof(*e));
    strlcpy(e->code, code, sizeof(e->code));
    strlcpy(e->veh, vehTag.c_str(), sizeof(e->veh));
    e->firstDrive = currentDrive;
  }
  if (e->lastDrive != currentDrive || e->drives == 0) e->drives++;
  e->lastDrive = currentDrive;
  if (e->flags & (HF_CLEARED | HF_GONE)) e->flags = 0;  // back again: start its status fresh
  e->flags |= pending ? HF_PENDING : HF_STORED;
  if (ff && ff->valid) e->ff = *ff;
}

static void histMarkCleared() {
  for (int i = 0; i < histCount; i++)
    if (vehTag == hist[i].veh) {
      hist[i].flags |= HF_CLEARED;
      hist[i].clearedDrive = currentDrive;
    }
  histSave();
}

// After a complete read: saved codes for this vehicle that it no longer reports are marked gone.
static bool histMarkGone() {
  bool changed = false;
  for (int i = 0; i < histCount; i++) {
    HistEntry &h = hist[i];
    if (vehTag != h.veh || (h.flags & (HF_CLEARED | HF_GONE))) continue;
    bool present = false;
    for (int k = 0; k < dtcCount && !present; k++) present = strcmp(dtcs[k].code, h.code) == 0;
    if (!present) {
      h.flags |= HF_GONE;
      h.clearedDrive = currentDrive;
      changed = true;
    }
  }
  return changed;
}

static void histEraseVehicle() {
  int n = 0;
  for (int i = 0; i < histCount; i++)
    if (vehTag != hist[i].veh) hist[n++] = hist[i];
  histCount = n;
  histSave();
}

// This vehicle's entries, most recently seen first.
static int histList(int *idx, int max) {
  int n = 0;
  for (int i = 0; i < histCount && n < max; i++)
    if (vehTag == hist[i].veh) idx[n++] = i;
  for (int a = 1; a < n; a++)
    for (int b = a; b > 0 && hist[idx[b]].lastDrive > hist[idx[b - 1]].lastDrive; b--) {
      int t = idx[b]; idx[b] = idx[b - 1]; idx[b - 1] = t;
    }
  return n;
}

static int hexVal(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  return -1;
}

// Hex text -> bytes. Returns the number of bytes, or -1 if the text is not hex.
static int hexToBytes(const String &s, uint8_t *out, int maxOut) {
  if (s.length() % 2) return -1;
  int n = 0;
  for (unsigned i = 0; i + 1 < s.length() && n < maxOut; i += 2) {
    int a = hexVal(s[i]), b = hexVal(s[i + 1]);
    if (a < 0 || b < 0) return -1;
    out[n++] = (a << 4) | b;
  }
  return n;
}

// Two DTC bytes -> "P0133"
static void dtcFromBytes(uint8_t a, uint8_t b, char code[6]) {
  static const char TYPE[4] = {'P', 'C', 'B', 'U'};
  snprintf(code, 6, "%c%d%X%02X", TYPE[a >> 6], (a >> 4) & 3, a & 0x0F, b);
}

static void addDtc(uint8_t a, uint8_t b, bool pending) {
  if (a == 0 && b == 0) return;  // padding
  char code[6];
  dtcFromBytes(a, b, code);
  for (int i = 0; i < dtcCount; i++)
    if (strcmp(dtcs[i].code, code) == 0) return;  // already listed (stored beats pending)
  if (dtcCount >= (int)(sizeof(dtcs) / sizeof(dtcs[0]))) return;
  strcpy(dtcs[dtcCount].code, code);
  dtcs[dtcCount].pending = pending;
  dtcCount++;
}

// Parse a Mode 03 / 07 reply. ELMduino's own parser assumes the CAN layout, so this
// handles both:
//   J1850 / ISO 9141 / KWP: one line per 3 codes, "43 01 33 00 00 00 00" (zero padded)
//   CAN single frame:       "43 01 01 33" (byte 2 = number of codes)
//   CAN multi frame:        "00A" then "0:43 04 ..." "1:..." continuation lines
// All hex digits of an ELMduino payload as bytes. ELMduino strips the spaces AND the line
// breaks: J1850 frames arrive back to back ("43xxxxxxxxxxxx43xxxx..."), and CAN multi-frame
// replies arrive already joined (the "0:", "1:" markers removed).
static int payloadBytes(const char *payload, uint8_t *out, int maxOut) {
  String p(payload);  // status words the ELM327 can put in front of the data (their A/C/E/B are hex digits)
  p.replace("SEARCHING", "");
  p.replace("BUSINIT", "");
  int n = 0, hi = -1;
  for (const char *c = p.c_str(); *c && n < maxOut; c++) {
    int v = hexVal(*c);
    if (v < 0) continue;
    if (hi < 0) hi = v;
    else {
      out[n++] = (hi << 4) | v;
      hi = -1;
    }
  }
  return n;
}

// Mode 03 / 07 reply.
//   J1850 / ISO: 7-byte frames "43 a1 b1 a2 b2 a3 b3", one per 3 codes (and per module), padded with 00 00.
//   CAN:         "43 <count> a1 b1 ...", one block per module.
static void parseDtcReply(const char *payload, uint8_t svc, bool pending) {
  uint8_t b[128];
  int n = payloadBytes(payload, b, sizeof(b));
  int i = 0;
  while (i < n && b[i] == svc) {
    if (isCan) {
      int cnt = i + 1 < n ? b[i + 1] : 0;
      int k = 0;
      for (; k < cnt && i + 3 + k * 2 < n; k++) addDtc(b[i + 2 + k * 2], b[i + 3 + k * 2], pending);
      i += 2 + k * 2;
    } else {
      for (int k = 1; k + 1 < 7 && i + k + 1 < n; k += 2) addDtc(b[i + k], b[i + k + 1], pending);
      i += 7;
    }
  }
}

// GM CAN trucks (6L80 etc.): Mode 22 PID 1940 from the transmission module at CAN id 7E2,
// transmission fluid temp = A - 40 deg C. Blocking; only called between normal queries.
static void readGmTransTemp() {
  Pid &p = pids[P_TRANS];
  int8_t s = ELM_GENERAL_ERROR;
  String resp;
  if (elm.sendCommand_Blocking("ATSH7E2") == ELM_SUCCESS) {
    s = elm.sendCommand_Blocking("221940");
    resp = elm.payload;
    elm.sendCommand_Blocking("ATSH7DF");  // back to the normal OBD broadcast address
  }
  int i = resp.indexOf("621940");
  int hi = -1, lo = -1;
  if (i >= 0 && (int)resp.length() >= i + 8) {
    hi = hexVal(resp[i + 6]);
    lo = hexVal(resp[i + 7]);
  }
  int a = (hi >= 0 && lo >= 0) ? (hi << 4 | lo) : -1;
  if (s == ELM_SUCCESS && a >= 0) {
    float f = cToF(a - 40);
    if (!p.valid || fabsf(f - p.value) > 0.05f) p.dirty = true;
    p.value = f;
    p.valid = true;
    p.fails = 0;
    lastEcuOk = millis();
    okCount++;
  } else {
    Serial.printf("Trans temp: state %d reply '%s'\n", s, resp.c_str());
    if (++p.fails >= 3) {
      p.unsupported = true;
      p.retryAt = millis() + 60000;
      if (p.valid) p.dirty = true;
      p.valid = false;
    }
  }
}

// VIN from a Mode 09 PID 02 reply (see payloadBytes: no line breaks left).
//   CAN:   "49 02 01" then the 17 ASCII characters
//   J1850: five frames "49 02 NN d1 d2 d3 d4" back to back (the first one 00 00 00 + 1 character)
static String parseVin(const char *payload) {
  uint8_t b[128];
  int n = payloadBytes(payload, b, sizeof(b));
  String v;
  for (int i = 0; i < n && v.length() < 17;) {
    if (i + 2 < n && b[i] == 0x49 && b[i + 1] == 0x02) {  // frame header + frame number
      i += 3;
      continue;
    }
    if (isalnum(b[i])) v += (char)toupper(b[i]);
    i++;
  }
  if (v.length() != 17) return "";
  for (unsigned k = 0; k < v.length(); k++)
    if (v[k] == 'I' || v[k] == 'O' || v[k] == 'Q') return "";  // never in a real VIN: misread
  return v;
}

static int yearFromVin(char c) {
  if (c >= '1' && c <= '9') return 2000 + (c - '0');
  const char *L = "ABCDEFGHJKLMNPRSTVWXY";
  const char *p = strchr(L, c);
  return p ? 2010 + (p - L) : 0;
}

// Pick the vehicle profile: from the VIN if the vehicle reports one, else from the protocol.
static void detectVehicle(char protocolChar) {
  vin = "";
  vinYear = 0;
  if (elm.sendCommand_Blocking("0902") == ELM_SUCCESS) vin = parseVin(elm.payload);
  Serial.printf("VIN reply '%s' -> '%s'\n", elm.payload, vin.c_str());
  if (vin.length() == 17) {
    detectedBy = "VIN";
    vinYear = yearFromVin(vin[9]);
    String wmi = vin.substring(0, 3);
    bool gmTruck = (wmi[0] >= '1' && wmi[0] <= '3') && wmi[1] == 'G' && (wmi[2] == 'C' || wmi[2] == 'T');
    if (wmi == "5GT") profile = &PROF_H3;
    else if (gmTruck && isCan) profile = &PROF_SILVERADO;
    else profile = &PROF_GENERIC;
  } else {
    detectedBy = "protocol";
    if (protocolChar == '2') profile = &PROF_H3;             // J1850 VPW
    else if (protocolChar == '6') profile = &PROF_SILVERADO; // CAN 11 bit 500k
    else profile = &PROF_GENERIC;
  }
  Serial.printf("Vehicle: %s (by %s)\n", profile->name, detectedBy.c_str());
}

// Supported-PID bitmaps (Mode 01 PID 00, 20, 40). Every module that answers is OR-ed in.
// Replies: "41 <base> b1 b2 b3 b4" per module, back to back (see payloadBytes).
static void readSupportedPids() {
  memset(pidSup, 0, sizeof(pidSup));
  pidMapKnown = false;
  for (uint8_t base = 0x00; base <= 0x40; base += 0x20) {
    if (base && !pidBit(base)) break;  // PID 20 / 40 = "the next range is supported"
    char cmd[6];
    snprintf(cmd, sizeof(cmd), "01%02X", base);
    if (elm.sendCommand_Blocking(cmd) != ELM_SUCCESS) break;
    uint8_t b[64];
    int n = payloadBytes(elm.payload, b, sizeof(b));
    bool got = false;
    for (int i = 0; i + 5 < n;) {
      if (b[i] == 0x41 && b[i + 1] == base) {
        for (int k = 0; k < 4; k++) pidSup[base / 8 + k] |= b[i + 2 + k];
        got = true;
        i += 6;
      } else {
        i++;
      }
    }
    if (!got) break;
    if (base == 0x00) pidMapKnown = true;
  }
  Serial.printf("Supported PIDs known: %d, map %02X%02X%02X%02X %02X%02X%02X%02X\n", pidMapKnown, pidSup[0], pidSup[1],
                pidSup[2], pidSup[3], pidSup[4], pidSup[5], pidSup[6], pidSup[7]);
}

// Ford diesels by the VIN's engine code (8th character) and model year.
static const Profile *fordDieselByVin() {
  if (vin.length() != 17) return nullptr;
  String wmi = vin.substring(0, 3);
  if (wmi != "1FT" && wmi != "1FD" && wmi != "3FT" && wmi != "3FD" && wmi != "1FM") return nullptr;
  char e = vin[7];
  if (e == 'F' && vinYear && vinYear <= 2003) return &PROF_F73;  // 7.3L Power Stroke (1999-2003)
  if (wmi == "1FM") return nullptr;                                // Excursion: only the 7.3 is matched
  if (e == 'P' && vinYear >= 2003 && vinYear <= 2007) return &PROF_F60;
  if (e == 'R' && vinYear >= 2008 && vinYear <= 2010) return &PROF_F64;
  return nullptr;
}

// Diesel if: a Ford diesel VIN (and no fuel trims reported), or the engine computer's
// "compression ignition" flag (Mode 01 PID 01 byte B bit 3, newer computers), or it
// supports neither fuel trims nor oxygen sensors (every gas OBD-II engine has both).
static void detectDiesel() {
  bool ciFlag = false;
  if (elm.sendCommand_Blocking("0101") == ELM_SUCCESS) {
    uint8_t b[64];
    int n = payloadBytes(elm.payload, b, sizeof(b));
    for (int i = 0; i + 3 < n; i++)
      if (b[i] == 0x41 && b[i + 1] == 0x01) ciFlag |= (b[i + 3] & 0x08) != 0;
  }
  bool trims = pidSupported(0x06) || pidSupported(0x07);
  bool o2 = false;
  for (uint8_t q : {0x13, 0x1D, 0x14, 0x15, 0x24, 0x34}) o2 |= pidSupported(q);
  const Profile *ford = fordDieselByVin();
  bool noFuelControl = pidMapKnown && !trims && !o2;
  isDiesel = (ford && !(pidMapKnown && trims)) || ciFlag || noFuelControl;
  if (isDiesel) {
    if (ford) profile = ford;
    else if (profile == &PROF_GENERIC) profile = &PROF_DIESEL;
  }
  Serial.printf("Diesel: %d (VIN %d, flag %d, no trims/O2 %d) -> %s\n", isDiesel, ford != nullptr, ciFlag,
                noFuelControl, profile->name);
}

static void drawCodesPage();

// Freeze frame: the snapshot the engine computer saved when a code set (Mode 02, frame 0).
// Reply "42 <pid> 00 <data...>". Returns false if the vehicle has no frame or no answer.
static bool ffQuery(uint8_t pid, uint8_t *data, int need) {
  char cmd[8];
  snprintf(cmd, sizeof(cmd), "02%02X00", pid);
  if (elm.sendCommand_Blocking(cmd) != ELM_SUCCESS) return false;
  String all(elm.payload);
  int st = 0;
  while (st <= (int)all.length()) {
    int e = all.indexOf('\r', st);
    if (e < 0) e = all.length();
    String line = all.substring(st, e);
    st = e + 1;
    line.trim();
    uint8_t b[16];
    int n = hexToBytes(line, b, sizeof(b));
    if (n >= 3 + need && b[0] == 0x42 && b[1] == pid) {
      memcpy(data, b + 3, need);
      return true;
    }
  }
  return false;
}

// Reads the freeze frame. Sets ffCode to the code that caused it ("" if none).
static bool readFreezeFrame(FreezeFrame &ff, char ffCode[6]) {
  memset(&ff, 0, sizeof(ff));
  ffCode[0] = 0;
  uint8_t d[2];
  if (!ffQuery(0x02, d, 2) || (d[0] == 0 && d[1] == 0)) return false;
  dtcFromBytes(d[0], d[1], ffCode);
  if (ffQuery(0x0C, d, 2)) ff.rpm = ((d[0] << 8) | d[1]) / 4;
  if (ffQuery(0x0D, d, 1)) ff.mph = lroundf(d[0] * 0.621371f);
  if (ffQuery(0x05, d, 1)) ff.coolF = lroundf(cToF(d[0] - 40));
  if (ffQuery(0x0F, d, 1)) ff.iatF = lroundf(cToF(d[0] - 40));
  if (ffQuery(0x04, d, 1)) ff.load = d[0] * 100 / 255;
  if (ffQuery(0x06, d, 1)) ff.stft = (d[0] - 128) * 100 / 128;
  if (ffQuery(0x07, d, 1)) ff.ltft = (d[0] - 128) * 100 / 128;
  ff.valid = 1;
  Serial.printf("Freeze frame for %s: %u rpm, %u mph, %d F\n", ffCode, ff.rpm, ff.mph, ff.coolF);
  return true;
}

// Ask the vehicle for its codes and record them in the saved history.
// show = draw the "Reading" message and the result (CODES page); false when it runs by
// itself after connecting.
static void readCodes(bool show = true) {
  if (show) {
    tft.fillRect(0, TAB_H, W, H - TAB_H, C_BG);
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(C_ACCENT, C_BG);
    tft.drawString("Reading codes...", W / 2, SY(110), 4);
  }
  finishPending();

  dtcCount = 0;
  milState = -1;
  milCount = 0;
  codesError = false;
  codesNote = "";
  bool pendingReadOk = false;

  // Mode 01 PID 01: check engine light + number of stored codes (per module)
  int8_t s = elm.sendCommand_Blocking("0101");
  if (s == ELM_SUCCESS) {
    String all(elm.payload);
    int st = 0;
    while (st <= (int)all.length()) {
      int e = all.indexOf('\r', st);
      if (e < 0) e = all.length();
      String line = all.substring(st, e);
      st = e + 1;
      line.trim();
      uint8_t b[16];
      int n = hexToBytes(line, b, sizeof(b));
      if (n >= 3 && b[0] == 0x41 && b[1] == 0x01) {
        if (milState < 0) milState = 0;
        if (b[2] & 0x80) milState = 1;
        milCount += b[2] & 0x7F;
      }
    }
  } else if (s == ELM_UNABLE_TO_CONNECT) {
    codesError = true;
    codesNote = "Vehicle not answering. Is the key ON?";
  }

  if (!codesError) {
    s = elm.sendCommand_Blocking("03");
    Serial.printf("03 -> %d '%s'\n", s, elm.payload);
    if (s == ELM_SUCCESS) parseDtcReply(elm.payload, 0x43, false);
    else if (s != ELM_NO_DATA) codesError = true;

    s = elm.sendCommand_Blocking("07");
    Serial.printf("07 -> %d '%s'\n", s, elm.payload);
    if (s == ELM_SUCCESS) parseDtcReply(elm.payload, 0x47, true);
    pendingReadOk = s == ELM_SUCCESS || s == ELM_NO_DATA;
    if (codesError) codesNote = "The adapter did not answer properly. Try again.";
  }

  if (!codesError) {
    bool anyStored = false;
    for (int i = 0; i < dtcCount; i++) anyStored |= !dtcs[i].pending;
    FreezeFrame ff;
    char ffCode[6] = "";
    bool haveFf = anyStored && readFreezeFrame(ff, ffCode);
    for (int i = 0; i < dtcCount; i++)
      histRecord(dtcs[i].code, dtcs[i].pending, (haveFf && strcmp(ffCode, dtcs[i].code) == 0) ? &ff : nullptr);
    // Only a complete read (stored and pending) can say a saved code has gone away.
    bool gone = pendingReadOk && histMarkGone();
    if (dtcCount || gone) histSave();
    codeAlert = anyStored ? 2 : (dtcCount ? 1 : 0);
  }
  codesRead = true;
  if (show) {
    codesView = CV_CURRENT;
    drawCodesPage();
  }
}

static void clearCodes() {
  tft.fillRect(0, TAB_H, W, H - TAB_H, C_BG);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(C_ACCENT, C_BG);
  tft.drawString("Clearing codes...", W / 2, SY(110), 4);
  finishPending();
  bool ok = elm.resetDTC();
  codesView = CV_CURRENT;
  if (ok) {
    histMarkCleared();  // the history keeps them, marked as cleared
    delay(500);
    readCodes();        // show what is left
    codesNote = "Codes cleared. History keeps a record.";
  } else {
    codesRead = true;
    codesError = true;
    codesNote = "Clear failed. Engine must be OFF, key ON.";
  }
  drawCodesPage();
}

static bool codeIsCurrent(const char *code, bool *pending = nullptr) {
  for (int i = 0; i < dtcCount; i++)
    if (strcmp(dtcs[i].code, code) == 0) {
      if (pending) *pending = dtcs[i].pending;
      return true;
    }
  return false;
}

// Word-wrapped text; returns the y below the last line.
static int drawWrapped(const String &text, int x, int y, int maxW, int font, int lineH, int maxLines) {
  String line, word;
  int lines = 0;
  for (unsigned i = 0; i <= text.length() && lines < maxLines; i++) {
    char c = i < text.length() ? text[i] : ' ';
    if (c != ' ') {
      word += c;
      continue;
    }
    if (!word.length()) continue;
    String tryLine = line.length() ? line + " " + word : word;
    if (tft.textWidth(tryLine, font) <= maxW || !line.length()) {
      line = tryLine;
    } else {
      bool last = lines == maxLines - 1;
      drawFit(last ? line + " " + word : line, x, y, font, maxW);
      y += lineH;
      lines++;
      line = word;
      if (last) line = "";
    }
    word = "";
  }
  if (line.length() && lines < maxLines) {
    drawFit(line, x, y, font, maxW);
    y += lineH;
  }
  return y;
}

static void addRow(const char *code, int y) {
  if (rowCount >= MAX_ROWS) return;
  strlcpy(rowCode[rowCount], code, 6);
  rowTop[rowCount] = y;
  rowCount++;
}

// One list row: code, description, optional note on the right.
static void drawCodeRow(const char *code, uint16_t codeColor, String desc, const String &right, int y) {
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(codeColor, C_BG);
  tft.drawString(code, SX(8), y, 2);
  int rightW = right.length() ? tft.textWidth(right, 2) + SX(8) : 0;
  tft.setTextColor(C_TEXT, C_BG);
  drawFit(desc, SX(62), y, 2, W - SX(70) - rightW);
  if (rightW) {
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString(right, W - SX(8), y, 2);
  }
  tft.drawFastHLine(SX(8), y + ROW_H - SY(3), W - SX(16), C_PANEL);
  addRow(code, y);
}

static void drawCodesCurrent() {
  int y = TAB_H + SY(6);
  tft.setTextDatum(TL_DATUM);
  if (!codesRead) {
    tft.setTextColor(C_TEXT, C_BG);
    tft.drawString("Tap READ to check the vehicle", SX(8), y + SY(40), 2);
    tft.drawString("for trouble codes.", SX(8), y + SY(58), 2);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString("Key ON (engine running or not).", SX(8), y + SY(90), 2);
  } else {
    if (milState >= 0) {
      tft.setTextColor(milState ? C_BAD : C_GOOD, C_BG);
      tft.drawString(milState ? "Check engine light: ON" : "Check engine light: OFF", SX(8), y, 2);
    } else {
      tft.setTextColor(C_LABEL, C_BG);
      tft.drawString("Check engine light: unknown", SX(8), y, 2);
    }
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString(String(dtcCount) + (dtcCount == 1 ? " code" : " codes"), W - SX(8), y, 2);
    tft.setTextDatum(TL_DATUM);
    y += SY(22);
    if (codesNote.length()) {
      tft.setTextColor(codesError ? C_WARN : C_GOOD, C_BG);
      drawFit(codesNote, SX(8), y, 2, W - SX(16));
      y += SY(20);
    }
    if (dtcCount == 0 && !codesError) {
      tft.setTextColor(C_GOOD, C_BG);
      tft.drawString("No trouble codes", W / 2 - tft.textWidth("No trouble codes", 4) / 2, y + SY(20), 4);
    } else if (dtcCount) {
      tft.setTextColor(C_EDGE, C_BG);
      tft.drawString("Tap a code for details", SX(8), y, 1);
      y += SY(12);
    }
    int maxRows = min(MAX_ROWS, (B3[0].y - SY(2) - y) / ROW_H);
    for (int i = 0; i < dtcCount && i < maxRows; i++) {
      if (i == maxRows - 1 && dtcCount > maxRows) {
        tft.setTextColor(C_LABEL, C_BG);
        tft.drawString(String("+") + (dtcCount - i) + " more: see HISTORY", SX(8), y, 2);
        break;
      }
      HistEntry *e = histFind(dtcs[i].code);
      String right = (e && e->ff.valid) ? "FF" : "";
      drawCodeRow(dtcs[i].code, dtcs[i].pending ? C_WARN : C_BAD,
                  (dtcs[i].pending ? "(pending) " : "") + dtcDescription(dtcs[i].code), right, y);
      y += ROW_H;
    }
  }
  drawButton(B3[0], "READ", C_ACCENT);
  drawButton(B3[1], "HISTORY", C_TEXT);
  drawButton(B3[2], "CLEAR", C_WARN);
}

static const int HIST_ROWS = 7;

static void drawCodesHistory() {
  int idx[HIST_MAX];
  int n = histList(idx, HIST_MAX);
  int pages = max(1, (n + HIST_ROWS - 1) / HIST_ROWS);
  if (histPage >= pages) histPage = 0;

  int y = TAB_H + SY(6);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_ACCENT, C_BG);
  String title = String("History: ") + (vinYear ? String(vinYear) + " " : String("")) + profile->name;
  drawFit(title, SX(8), y, 2, SX(200));
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(C_LABEL, C_BG);
  tft.drawString(String("drive ") + currentDrive + (pages > 1 ? String("  ") + (histPage + 1) + "/" + pages : String("")), W - SX(8), y, 2);
  y += SY(22);
  tft.setTextDatum(TL_DATUM);
  if (n == 0) {
    tft.setTextColor(C_TEXT, C_BG);
    tft.drawString("No codes recorded yet.", SX(8), y + SY(20), 2);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString("Codes are saved each time they are read", SX(8), y + SY(46), 2);
    tft.drawString("(automatically after connecting).", SX(8), y + SY(64), 2);
  }
  for (int r = 0; r < HIST_ROWS && histPage * HIST_ROWS + r < n; r++) {
    const HistEntry &e = hist[idx[histPage * HIST_ROWS + r]];
    bool pend;
    bool now = codeIsCurrent(e.code, &pend);
    uint16_t c = now ? (pend ? C_WARN : C_BAD) : C_LABEL;
    String right = String("x") + e.drives + (e.lastDrive == currentDrive ? "" : String(" #") + e.lastDrive);
    drawCodeRow(e.code, c, dtcDescription(e.code), right, y);
    y += ROW_H;
  }
  drawButton(B3[0], "BACK", C_TEXT);
  drawButton(B3[1], pages > 1 ? "NEXT PAGE" : "PAGE", pages > 1 ? C_ACCENT : C_EDGE);
  drawButton(B3[2], "ERASE", n ? C_WARN : C_EDGE);
}

static void drawCodeDetail() {
  const char *code = detailCode;
  bool pend = false;
  bool now = codeIsCurrent(code, &pend);
  HistEntry *e = histFind(code);

  int y = TAB_H + SY(4);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(now ? (pend ? C_WARN : C_BAD) : C_LABEL, C_BG);
  tft.drawString(code, SX(8), y, 4);
  tft.setTextDatum(TR_DATUM);
  String status = now ? (pend ? "PENDING now" : "STORED now") : (e && (e->flags & HF_CLEARED) ? "Cleared" : e && (e->flags & HF_GONE) ? "Gone" : "Not present now");
  tft.drawString(status, W - SX(8), y + SY(5), 2);
  y += SY(28);

  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_TEXT, C_BG);
  y = drawWrapped(dtcFullDescription(code), SX(8), y, W - SX(16), 2, SY(16), 3) + SY(4);

  tft.setTextColor(C_LABEL, C_BG);
  if (e) {
    String l1 = String("First seen drive ") + e->firstDrive + ", last drive " + e->lastDrive + " (now " + currentDrive + ")";
    drawFit(l1, SX(8), y, 2, W - SX(16));
    y += SY(17);
    String l2 = String("Seen on ") + e->drives + (e->drives == 1 ? " drive" : " drives");
    if (e->clearedDrive) l2 += String(", cleared on drive ") + e->clearedDrive;
    drawFit(l2, SX(8), y, 2, W - SX(16));
    y += SY(19);
  }

  if (e && e->ff.valid) {
    const FreezeFrame &f = e->ff;
    tft.setTextColor(C_ACCENT, C_BG);
    tft.drawString("Freeze frame (when the code set):", SX(8), y, 2);
    y += SY(17);
    tft.setTextColor(C_TEXT, C_BG);
    tft.drawString(String(f.rpm) + " rpm", SX(8), y, 2);
    tft.drawString(String(f.mph) + " mph", SX(112), y, 2);
    tft.drawString(String("Coolant ") + f.coolF + " F", SX(200), y, 2);
    y += SY(17);
    tft.drawString(String("Load ") + f.load + "%", SX(8), y, 2);
    tft.drawString(String("Trim ") + (f.stft > 0 ? "+" : "") + f.stft + "/" + (f.ltft > 0 ? "+" : "") + f.ltft, SX(112), y, 2);
    tft.drawString(String("Intake ") + f.iatF + " F", SX(200), y, 2);
  } else if (y < SY(180)) {
    tft.setTextColor(C_EDGE, C_BG);
    tft.drawString("No freeze frame for this code.", SX(8), y, 2);
  }
  drawButton(B3[0], "BACK", C_TEXT);
}

static void drawConfirm(const char *title, const char *l1, const char *l2, const char *l3, const char *warn, const char *okLabel) {
  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(C_WARN, C_BG);
  tft.drawString(title, W / 2, SY(40), 4);
  tft.setTextColor(C_TEXT, C_BG);
#ifdef BOARD_CYD40
  // Same per-line auto-fit as showMessage(): each of these sentences grows a size on the 4"
  // panel only if it still fits the screen width at that size, and y always advances by
  // however tall the line actually came out, so nothing overlaps regardless of the mix.
  int y = SY(82);
  auto confirmLine = [&](const char *s, uint16_t color) {
    tft.setTextColor(color, C_BG);
    int f = tft.textWidth(s, 4) <= W - SX(24) ? 4 : 2;
    tft.drawString(s, W / 2, y, f);
    y += f == 4 ? SY(30) : SY(18);
  };
  confirmLine(l1, C_TEXT);
  confirmLine(l2, C_TEXT);
  confirmLine(l3, C_TEXT);
  y += SY(14);  // extra breathing room before the standalone warning line
  confirmLine(warn, C_WARN);
#else
  tft.drawString(l1, W / 2, SY(82), 2);
  tft.drawString(l2, W / 2, SY(100), 2);
  tft.drawString(l3, W / 2, SY(118), 2);
  tft.setTextColor(C_WARN, C_BG);
  tft.drawString(warn, W / 2, SY(150), 2);
#endif
  drawButton(BTN_CANCEL, "CANCEL", C_LABEL);
  drawButton(BTN_CONFIRM, okLabel, C_BAD);
}

static void drawCodesPage() {
  tft.fillRect(0, TAB_H, W, H - TAB_H, C_BG);
  rowCount = 0;
  switch (codesView) {
    case CV_CURRENT: drawCodesCurrent(); break;
    case CV_HISTORY: drawCodesHistory(); break;
    case CV_DETAIL: drawCodeDetail(); break;
    case CV_CONFIRM_CLEAR:
      drawConfirm("Clear all trouble codes?", "Turns off the check engine light and",
                  "resets the emissions readiness monitors", "(it re-learns them while driving).",
                  "Engine OFF, key ON.", "CLEAR CODES");
      break;
    case CV_CONFIRM_ERASE:
      drawConfirm("Erase code history?", "Deletes the saved history for this", "vehicle on the device. Nothing is sent",
                  "to the vehicle.", "This cannot be undone.", "ERASE");
      break;
  }
}

static void codesTap(int x, int y) {
  switch (codesView) {
    case CV_CURRENT:
      if (hit(B3[0], x, y)) readCodes();
      else if (hit(B3[1], x, y)) {
        codesView = CV_HISTORY;
        histPage = 0;
        drawCodesPage();
      } else if (hit(B3[2], x, y)) {
        codesView = CV_CONFIRM_CLEAR;
        drawCodesPage();
      }
      break;
    case CV_HISTORY: {
      int idx[HIST_MAX];
      int n = histList(idx, HIST_MAX);
      if (hit(B3[0], x, y)) {
        codesView = CV_CURRENT;
        drawCodesPage();
      } else if (hit(B3[1], x, y) && n > HIST_ROWS) {
        histPage++;
        drawCodesPage();
      } else if (hit(B3[2], x, y) && n) {
        codesView = CV_CONFIRM_ERASE;
        drawCodesPage();
      }
      break;
    }
    case CV_DETAIL:
      if (hit(B3[0], x, y)) {
        codesView = detailBack;
        drawCodesPage();
      }
      return;
    case CV_CONFIRM_CLEAR:
      if (hit(BTN_CONFIRM, x, y)) clearCodes();
      else if (hit(BTN_CANCEL, x, y)) {
        codesView = CV_CURRENT;
        drawCodesPage();
      }
      return;
    case CV_CONFIRM_ERASE:
      if (hit(BTN_CONFIRM, x, y)) {
        histEraseVehicle();
        codesView = CV_HISTORY;
        drawCodesPage();
      } else if (hit(BTN_CANCEL, x, y)) {
        codesView = CV_HISTORY;
        drawCodesPage();
      }
      return;
  }
  // a tap on a code row opens its details
  if (codesView == CV_CURRENT || codesView == CV_HISTORY) {
    for (int i = 0; i < rowCount; i++)
      if (y >= rowTop[i] - 2 && y < rowTop[i] + ROW_H - 2 && y < B3[0].y) {
        detailBack = codesView;
        strlcpy(detailCode, rowCode[i], sizeof(detailCode));
        codesView = CV_DETAIL;
        drawCodesPage();
        return;
      }
  }
}

// ------------------------------------------------------------------ link page
static const Btn BTN_RECONNECT = {SX(4), SY(200), SX(100), SY(36)};
static const Btn BTN_NEWADAPTER = {SX(110), SY(200), SX(100), SY(36)};
static const Btn BTN_TOUCHCAL = {SX(216), SY(200), SX(100), SY(36)};

static void drawLinkRow(int row, const char *label, const String &value, uint16_t color = C_TEXT) {
  int y = TAB_H + SY(4) + row * SY(20);
  tft.fillRect(0, y, W, SY(18), C_BG);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_LABEL, C_BG);
  tft.drawString(label, SX(8), y, 2);
  tft.setTextColor(color, C_BG);
  drawFit(value, SX(110), y, 2, W - SX(118));
}

static void updateLinkDynamic() {
  String st;
  uint16_t c = linkColor();
  if (!bleConnected()) st = "Bluetooth disconnected";
  else if (c == C_GOOD) st = "Reading data";
  else if (ecuNoAnswer) st = "No answer (key off?)";
  else st = "Waiting for the vehicle";
  drawLinkRow(5, "Status", st, c);
  drawLinkRow(6, "Readings/sec", String(readingsPerSec, 1));
  const Pid &v = pids[P_VOLT];
  drawLinkRow(7, "Battery", v.valid ? String(v.value, 1) + " V" : String("--"));
}

static void drawLinkPage() {
  tft.fillRect(0, TAB_H, W, H - TAB_H, C_BG);
  String veh = (vinYear ? String(vinYear) + " " : String("")) + profile->name + " (by " + detectedBy + ")";
  drawLinkRow(0, "Vehicle", veh);
  drawLinkRow(1, "VIN", vin.length() ? vin : String("not reported"));
  drawLinkRow(2, "Adapter", (adapterName.length() ? adapterName : String("(no name)")) + "  " + macToString(adapterMac));
  drawLinkRow(3, "ELM version", elmVersion);
  drawLinkRow(4, "Protocol", protoText);
  updateLinkDynamic();
  tft.setTextDatum(BR_DATUM);
  tft.setTextColor(C_EDGE, C_BG);
  tft.drawString("OBD2-BLE v" FW_VERSION, W - SX(6), SY(196), 1);
  drawButton(BTN_RECONNECT, "RECONNECT", C_ACCENT);
  drawButton(BTN_NEWADAPTER, "NEW ADAPTER", C_WARN);
  drawButton(BTN_TOUCHCAL, "TOUCH CAL", C_LABEL);
}

// ------------------------------------------------------------------ page switching
static void drawPage() {
  drawTabs();
  drawStatusDot(true);
  if (page == PG_GAUGES) drawGaugesStatic();
  else if (page == PG_MORE) drawMoreStatic();
  else if (page == PG_CODES) drawCodesPage();
  else drawLinkPage();
}

// ------------------------------------------------------------------ adapter picking
struct Found {
  String name;
  uint8_t mac[6];
  uint8_t addrType;
};
static Found found[5];
static int foundCount = 0;
static const Btn BTN_RESCAN = {SX(4), SY(200), SX(152), SY(36)};
static const Btn BTN_PICKHOME = {SX(164), SY(200), SX(152), SY(36)};

static bool looksLikeObd(String n) {
  n.toUpperCase();
  return n.indexOf("OBD") >= 0 || n.indexOf("ELM") >= 0 || n.indexOf("V-LINK") >= 0 || n.indexOf("VLINK") >= 0 ||
         n.indexOf("VGATE") >= 0 || n.indexOf("KONNWEI") >= 0 || n.indexOf("ICAR") >= 0 || n.indexOf("CAR") >= 0;
}

static void drawPickList() {
  tft.fillScreen(C_BG);
  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(C_ACCENT, C_BG);
  tft.drawString("Pick your OBD adapter", W / 2, SY(6), 4);
  if (foundCount == 0) {
#ifdef BOARD_CYD40
    int y = SY(70);
    auto pickMsgLine = [&](const char *s, uint16_t color, int normalGapAfter) {
      tft.setTextColor(color, C_BG);
      int f = tft.textWidth(s, 4) <= W - SX(24) ? 4 : 2;
      tft.drawString(s, W / 2, y, f);
      y += SY(normalGapAfter) + (f == 4 ? SY(12) : 0);
    };
    pickMsgLine("No Bluetooth adapters found.", C_TEXT, 26);
    pickMsgLine("Plug the ELM327 into the OBD port,", C_TEXT, 18);
    pickMsgLine("turn the key ON, then scan again.", C_TEXT, 32);
    pickMsgLine("(Close any phone app connected to", C_LABEL, 18);
    pickMsgLine("it first: most allow one link.)", C_LABEL, 0);
#else
    tft.setTextColor(C_TEXT, C_BG);
    tft.drawString("No Bluetooth adapters found.", W / 2, SY(70), 2);
    tft.drawString("Plug the ELM327 into the OBD port,", W / 2, SY(96), 2);
    tft.drawString("turn the key ON, then scan again.", W / 2, SY(114), 2);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString("(Close any phone app connected to", W / 2, SY(146), 2);
    tft.drawString("it first: most allow one link.)", W / 2, SY(164), 2);
#endif
  }
  for (int i = 0; i < foundCount; i++) {
    int y = SY(40) + i * SY(31);
    bool obd = looksLikeObd(found[i].name);
    tft.fillRoundRect(SX(8), y, W - SX(16), SY(28), SX(5), C_PANEL);
    tft.setTextDatum(ML_DATUM);
    tft.setTextColor(obd ? C_GOOD : C_TEXT, C_PANEL);
    drawFit(found[i].name.length() ? found[i].name : String("(no name)"), SX(16), y + SY(14), 2, SX(150));
    tft.setTextDatum(MR_DATUM);
    tft.setTextColor(C_LABEL, C_PANEL);
    tft.drawString(macToString(found[i].mac), W - SX(16), y + SY(14), 2);
  }
  drawButton(BTN_RESCAN, "SCAN AGAIN", C_ACCENT);
  drawButton(BTN_PICKHOME, "WIFI (HOME)", C_TEXT);
}

// Tapping NEW ADAPTER means the currently saved adapter is wrong; forget it so a stray failure
// (e.g. backing out to WIFI (HOME) without picking a new one) can't fall back to reconnecting
// to it again. useAdapter() overwrites all of this as soon as a new pick is actually made.
static void forgetAdapter() {
  haveAdapter = false;
  prefs.remove("mac");
  prefs.remove("atype");
  prefs.remove("name");
}

static void useAdapter(const Found &f) {
  dbgLogf("useAdapter: saving %s %s type=%u as the adapter to connect to", f.name.c_str(),
          macToString(f.mac).c_str(), f.addrType);
  memcpy(adapterMac, f.mac, 6);
  adapterAddrType = f.addrType;
  adapterName = f.name;
  haveAdapter = true;
  prefs.putBytes("mac", adapterMac, 6);
  prefs.putUChar("atype", adapterAddrType);
  prefs.putString("name", adapterName);
  state = ST_CONNECT;
}

// NimBLE calls onResult() once per advertisement packet, not once per device
// (a device sends several a second), so drop repeats by MAC ourselves.
static void onBleDeviceFound(const char *name, const uint8_t mac[6], uint8_t addrType, int rssi) {
  for (int i = 0; i < foundCount; i++)
    if (memcmp(found[i].mac, mac, 6) == 0) return;
  if (foundCount >= 5) return;
  Found &f = found[foundCount];
  f.name = String(name);
  memcpy(f.mac, mac, 6);
  f.addrType = addrType;
  dbgLogf("Found %s %s type=%u rssi %d", f.name.c_str(), macToString(f.mac).c_str(), addrType, rssi);
  foundCount++;
}

// allowAutoPick skips the picker list and connects straight away when exactly one BLE device
// looks like an OBD adapter. That shortcut is only for the very first, unattended setup: once
// the user has explicitly asked to pick a (different) adapter, always show the list, even if
// only one device (possibly the same wrong one) is currently in range.
static void scanAdapters(bool allowAutoPick) {
  dbgLogf("scanAdapters: starting 10s scan");
  showMessage("Scanning for adapters", "Looking for BLE devices (10 s)...", "Key ON so the adapter has power.");
  bleDisconnect();
  foundCount = 0;
  bleScan(10, onBleDeviceFound);
  int nObd = 0, obdIdx = -1;
  for (int i = 0; i < foundCount; i++) {
    if (looksLikeObd(found[i].name)) {
      nObd++;
      obdIdx = i;
    }
  }
  dbgLogf("scanAdapters: done, %d device(s) found, %d look like an OBD adapter", foundCount, nObd);
  if (allowAutoPick && nObd == 1) {  // exactly one adapter-looking device: use it straight away
    useAdapter(found[obdIdx]);
    return;
  }
  drawPickList();
}

static void enterPick(bool allowAutoPick = true) {
  state = ST_PICK;
  scanAdapters(allowAutoPick);
}

// ------------------------------------------------------------------ connecting
static const Btn BTN_RETRY = {SX(4), SY(200), SX(100), SY(36)};
static const Btn BTN_PICK = {SX(110), SY(200), SX(100), SY(36)};
static const Btn BTN_HOME = {SX(216), SY(200), SX(100), SY(36)};
static uint32_t nextAttempt = 0;
static int connectTries = 0;
static int connectFails = 0;  // in a row; 3 = not in the truck: home mode

static void showConnectProblem(const char *title, const String &l1, const String &l2) {
  showMessage(title, l1, l2, C_WARN);
  drawButton(BTN_RETRY, "RETRY", C_ACCENT);
  drawButton(BTN_PICK, "NEW ADAPTER", C_WARN);
  drawButton(BTN_HOME, "WIFI", C_TEXT);
}

static void enterInit() {
  state = ST_INIT;
  nextAttempt = 0;
}

// Some adapters pick a new static-random BLE address every power-up (the type is fixed by
// our earlier fix, but the address itself can still change), which would otherwise mean
// retrying a now-dead address forever. A short rescan for a device with the same name,
// right after the first failure of a streak, catches that and updates the saved adapter
// before we give up and fall back to WiFi home mode. Returns true if the address changed.
static bool refreshAdapterAddress() {
  if (!adapterName.length()) return false;
  foundCount = 0;
  dbgLogf("BLE: rescanning for '%s' in case its address changed...", adapterName.c_str());
  bleScan(4, onBleDeviceFound);
  for (int i = 0; i < foundCount; i++) {
    if (found[i].name == adapterName) {
      bool changed = memcmp(found[i].mac, adapterMac, 6) != 0 || found[i].addrType != adapterAddrType;
      if (changed) {
        dbgLogf("BLE: %s's address changed (%s type %u -> %s type %u), updating saved adapter",
                adapterName.c_str(), macToString(adapterMac).c_str(), adapterAddrType,
                macToString(found[i].mac).c_str(), found[i].addrType);
        memcpy(adapterMac, found[i].mac, 6);
        adapterAddrType = found[i].addrType;
        prefs.putBytes("mac", adapterMac, 6);
        prefs.putUChar("atype", adapterAddrType);
      } else {
        dbgLogf("BLE: %s still at the same address", adapterName.c_str());
      }
      return changed;
    }
  }
  dbgLogf("BLE: %s not seen in that scan", adapterName.c_str());
  return false;
}

static void tryConnect() {
  showMessage("Connecting", adapterName.length() ? adapterName : macToString(adapterMac), "BLE...");
  connectTries++;
  bool ok = bleConnect(adapterMac, adapterAddrType);
  if (ok) {
    dbgLogf("BLE connected");
    connectTries = 0;
    connectFails = 0;
    enterInit();
  } else {
    dbgLogf("BLE connect failed (try %d, %d in a row)", connectTries, connectFails + 1);
    if (connectFails == 0) refreshAdapterAddress();  // once per fail streak, before we give up
    if (++connectFails >= 3) {  // adapter out of reach: probably in the house
      enterHome();
      return;
    }
    showConnectProblem("Can't reach adapter", "Key ON, phone app closed? Retrying.",
                       String("WiFi home mode after ") + (3 - connectFails) + (3 - connectFails == 1 ? " more try." : " more tries."));
    nextAttempt = millis() + 6000;
  }
}

static String askElm(const char *cmd) {
  if (elm.sendCommand_Blocking(cmd) != ELM_SUCCESS) return "?";
  String s(elm.payload);
  s.replace("\r", " ");
  s.trim();
  return s;
}

static const char *protocolName(char c) {
  switch (c) {
    case '1': return "SAE J1850 PWM";
    case '2': return "SAE J1850 VPW";
    case '3': return "ISO 9141-2";
    case '4': return "ISO 14230 KWP (5 baud)";
    case '5': return "ISO 14230 KWP (fast)";
    case '6': return "CAN 11 bit 500k";
    case '7': return "CAN 29 bit 500k";
    case '8': return "CAN 11 bit 250k";
    case '9': return "CAN 29 bit 250k";
    case 'A': return "SAE J1939 CAN";
  }
  return "Unknown";
}

static void tryInit() {
  if (!bleConnected()) {
    state = ST_CONNECT;
    nextAttempt = 0;
    return;
  }
  showMessage("Talking to the vehicle", "Finding the OBD protocol...", "(can take up to 30 s the first time)");
  // payload of 256 chars: room for multi-line trouble code replies
  if (!elm.begin(bleStream, false, 4000, '0', 256)) {
    dbgLogf("ELM init failed");
    showConnectProblem("No answer from vehicle", "Adapter is connected. Turn the key ON", "(engine running is best). Retrying...");
    nextAttempt = millis() + 6000;
    return;
  }
  elmVersion = askElm("ATI");
  String dpn = askElm("ATDPN");  // e.g. "A2": auto-detected, protocol 2
  char pc = dpn.length() ? dpn[dpn.length() - 1] : '?';
  isCan = pc >= '6' && pc <= '9';
  protoText = String(protocolName(pc));
  dbgLogf("ELM %s, protocol %s (%s)", elmVersion.c_str(), dpn.c_str(), protoText.c_str());
  showMessage("Talking to the vehicle", "Reading the VIN...", protoText);
  detectVehicle(pc);
  showMessage("Talking to the vehicle", "Checking what it reports...", profile->name);
  readSupportedPids();
  detectDiesel();
  histStartDrive();
  // Check for codes once per connection, so the history builds up without tapping READ.
  showMessage("Talking to the vehicle", "Checking for trouble codes...", profile->name);
  readCodes(false);
  resetPids();
  nextTransAt = 0;
  lastEcuOk = millis();
  ecuNoAnswer = false;
  timeoutsInRow = 0;
  state = ST_RUN;
  drawPage();
}

// ------------------------------------------------------------------ home mode (WiFi)
// When the adapter can't be reached (the CYD was brought into the house) or WIFI is
// tapped: Bluetooth is shut down for good (memory handed to WiFi), WiFi joins a saved
// network or shows the TouchWifiProvisioner picker, and a web page at
// http://<hostname>.local (default obd2.local, configurable there) shows the saved code
// history. /update takes firmware over WiFi.
// Going back to truck mode = restart (TRUCK MODE button, or just power it in the truck).
static WebServer web(80);
static bool homeLvReady = false;
static bool homeWifiUp = false;
static bool homeServicesUp = false;
static bool homePickerOpen = false;
static bool homeOtaRunning = false;
static uint32_t homeSince = 0;
static uint32_t homeLastTouch = 0;
static lv_disp_draw_buf_t lvDrawBuf;
static lv_color_t lvPixels[W * 10];

static void lvFlush(lv_disp_drv_t *disp, const lv_area_t *a, lv_color_t *colors) {
  uint32_t w = a->x2 - a->x1 + 1, h = a->y2 - a->y1 + 1;
  tft.setSwapBytes(true);
  tft.pushImage(a->x1, a->y1, w, h, (uint16_t *)&colors->full);  // respects the 4.0" viewport
  tft.setSwapBytes(false);
  lv_disp_flush_ready(disp);
}

static void lvTouch(lv_indev_drv_t *, lv_indev_data_t *data) {
  int x, y;
  if (touchXY(x, y)) {
    data->state = LV_INDEV_STATE_PR;
    data->point.x = x;
    data->point.y = y;
    homeLastTouch = millis();
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
}

static String htmlEscape(const String &s) {
  String o;
  o.reserve(s.length() + 8);
  for (unsigned i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '<') o += "&lt;";
    else if (c == '>') o += "&gt;";
    else if (c == '&') o += "&amp;";
    else if (c == '"') o += "&quot;";
    else o += c;
  }
  return o;
}

static String vehicleName(const char *tag) {
  return prefs.getString((String("vn_") + tag).c_str(), String(tag));
}

// Distinct vehicle tags in the history
static int histVehicles(String *tags, int max) {
  int n = 0;
  for (int i = 0; i < histCount; i++) {
    bool seen = false;
    for (int k = 0; k < n; k++) seen |= tags[k] == hist[i].veh;
    if (!seen && n < max) tags[n++] = hist[i].veh;
  }
  return n;
}

// History key: the last 8 VIN characters, or a profile id (H3 / SILV / GEN) when no VIN was reported.
static String vehIdText(const String &tag) {
  if (tag.length() == 8) return "VIN ending " + htmlEscape(tag);
  return F("No VIN reported (detected by protocol)");
}

static String drivesText(unsigned n) {
  return String(n) + (n == 1 ? " drive" : " drives");
}

// ---- drive dates: the CYD has no clock, so dates are added by hand on the web page.
// Per vehicle, NVS key "dd_<tag>": {drive, day} pairs sorted by drive, day = days since 2000-01-01.
struct DriveDate {
  uint16_t drive, day;
};
static const int DD_MAX = 120;
static DriveDate ddBuf[DD_MAX];

static int ddLoad(const String &tag, DriveDate *out) {
  String key = "dd_" + tag;
  size_t len = prefs.getBytesLength(key.c_str());
  if (len == 0 || len % sizeof(DriveDate) || len > sizeof(DriveDate) * DD_MAX) return 0;
  prefs.getBytes(key.c_str(), out, len);
  return len / sizeof(DriveDate);
}

static void ddSave(const String &tag, const DriveDate *dd, int n) {
  String key = "dd_" + tag;
  if (n == 0) prefs.remove(key.c_str());
  else prefs.putBytes(key.c_str(), dd, n * sizeof(DriveDate));
}

static int ddFind(const DriveDate *dd, int n, unsigned drive) {
  for (int i = 0; i < n; i++)
    if (dd[i].drive == drive) return dd[i].day;
  return -1;
}

// Gregorian date <-> days since 2000-01-01 (H. Hinnant's algorithms)
static long daysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2;
  const long era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (long)doe - 719468 - 10957;
}

static void civilFromDays(long z, int &y, unsigned &m, unsigned &d) {
  z += 719468 + 10957;
  const long era = (z >= 0 ? z : z - 146096) / 146097;
  const unsigned doe = (unsigned)(z - era * 146097);
  const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const unsigned mp = (5 * doy + 2) / 153;
  d = doy - (153 * mp + 2) / 5 + 1;
  m = mp < 10 ? mp + 3 : mp - 9;
  y = (int)(yoe + era * 400) + (m <= 2);
}

static String isoDate(int day) {
  int y;
  unsigned m, d;
  civilFromDays(day, y, m, d);
  char b[12];
  snprintf(b, sizeof(b), "%04d-%02u-%02u", y, m, d);
  return b;
}

static String niceDate(int day) {
  static const char *MON[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  int y;
  unsigned m, d;
  civilFromDays(day, y, m, d);
  return String(MON[m - 1]) + " " + d + ", " + y;
}

// "#3" or "#3, Dec 1, 2026"
static String driveRef(unsigned drive, const DriveDate *dd, int n) {
  int day = ddFind(dd, n, drive);
  return String("#") + drive + (day >= 0 ? ", " + niceDate(day) : String(""));
}

static bool validTag(const String &t) {
  if (t.length() == 0 || t.length() > 8) return false;
  for (unsigned i = 0; i < t.length(); i++)
    if (!isalnum((unsigned char)t[i])) return false;
  return true;
}

static void handleRoot() {
  String h;
  h.reserve(8000);
  h += F("<!doctype html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
         "<title>OBD2-BLE</title><style>"
         ":root{--bg:#f4f5f7;--card:#fff;--tx:#1d2330;--mu:#5d6676;--ed:#dde1e7;--ac:#0a84c6;--bad:#c62828;--warn:#b26a00}"
         "@media(prefers-color-scheme:dark){:root{--bg:#11151c;--card:#1a2029;--tx:#e6e9ef;--mu:#9aa3b2;--ed:#2c3440;--ac:#2aa8ec;--bad:#ff6b6b;--warn:#f0a63a}}"
         "body{margin:0;background:var(--bg);color:var(--tx);font:15px/1.5 system-ui,sans-serif}"
         "main{max-width:900px;margin:0 auto;padding:20px 16px 40px}h1{margin:0 0 4px}h2{margin:0 0 10px;font-size:1.15rem}"
         ".card{background:var(--card);border:1px solid var(--ed);border-radius:10px;padding:16px;margin:14px 0;overflow-x:auto}"
         ".mu{color:var(--mu)}table{border-collapse:collapse;width:100%}th,td{text-align:left;padding:7px 6px;border-bottom:1px solid var(--ed);vertical-align:top}"
         "th{color:var(--mu);font-weight:600}.code{font-weight:700;white-space:nowrap}.st{color:var(--bad)}.pe{color:var(--warn)}.cl{color:var(--mu)}"
         "a{color:var(--ac)}.ff{font-size:.88rem;color:var(--mu)}.dd{margin-top:12px;display:flex;flex-wrap:wrap;gap:8px;align-items:center}.dd select,.dd input,.dd button{font:inherit;padding:5px 8px;border:1px solid var(--ed);border-radius:6px;background:var(--bg);color:var(--tx)}.dd button{background:var(--ac);color:#fff;border-color:var(--ac);cursor:pointer}</style></head><body><main>");
  h += F("<h1>OBD2-BLE</h1><p class='mu'>Saved trouble code history. Firmware v" FW_VERSION " &middot; <a href='/update'>Firmware update</a> &middot; <a href='/api/history'>JSON</a>"
         " &middot; <a href='/share'>Share screen</a> &middot; <a href='/screen.bmp'>Raw screen mirror</a>"
         " &middot; <a href='/blelog'>BLE log</a></p>");

  String tags[8];
  int nv = histVehicles(tags, 8);
  if (nv == 0) h += F("<div class='card'>No codes recorded yet. Codes are saved each time the device reads them in the vehicle.</div>");
  for (int v = 0; v < nv; v++) {
    String key = "dv_" + tags[v];
    unsigned nDrives = prefs.getUShort(key.c_str(), 0);
    int nd = ddLoad(tags[v], ddBuf);
    h += "<div class='card'><h2>" + htmlEscape(vehicleName(tags[v].c_str())) + "</h2><p class='mu'>" + vehIdText(tags[v]) +
         " &middot; " + drivesText(prefs.getUShort(key.c_str(), 0)) + " so far</p>";
    h += F("<table><tr><th>Code</th><th>Description</th><th>Status</th><th>Seen</th></tr>");
    for (int i = 0; i < histCount; i++) {
      const HistEntry &e = hist[i];
      if (tags[v] != e.veh) continue;
      const char *cls = (e.flags & (HF_CLEARED | HF_GONE)) ? "cl" : (e.flags & HF_STORED) ? "st" : "pe";
      String status = (e.flags & HF_CLEARED) ? "Cleared (drive " + driveRef(e.clearedDrive, ddBuf, nd) + ")"
                      : (e.flags & HF_GONE)  ? "Gone (drive " + driveRef(e.clearedDrive, ddBuf, nd) + ")"
                      : (e.flags & HF_STORED) ? String("Stored") : String("Pending");
      h += String("<tr><td class='code ") + cls + "'>" + e.code + "</td><td>" + htmlEscape(dtcFullDescription(e.code));
      if (e.ff.valid)
        h += String("<div class='ff'>Freeze frame: ") + e.ff.rpm + " rpm, " + e.ff.mph + " mph, coolant " + e.ff.coolF +
             " F, intake " + e.ff.iatF + " F, load " + e.ff.load + "%, trims " + e.ff.stft + "/" + e.ff.ltft + "%</div>";
      h += String("</td><td class='") + cls + "'>" + status + "</td><td>" + e.drives + (e.drives == 1 ? " drive" : " drives") +
           "<div class='ff'>first " + driveRef(e.firstDrive, ddBuf, nd) + "<br>last " + driveRef(e.lastDrive, ddBuf, nd) +
           "</div></td></tr>";
    }
    h += F("</table>");
    if (nDrives) {
      h += "<form class='dd' method='post' action='/drivedate'><input type='hidden' name='v' value='" + tags[v] +
           "'><span>Date a drive:</span><select name='n'>";
      for (unsigned k = nDrives; k >= 1 && k + 200 > nDrives; k--) {  // newest first, the last 200 at most
        int day = ddFind(ddBuf, nd, k);
        h += String("<option value='") + k + "'" + (day >= 0 ? " data-d='" + isoDate(day) + "'" : String("")) + ">#" + k +
             (day >= 0 ? " (" + niceDate(day) + ")" : String(" (no date)")) + "</option>";
      }
      h += F("</select><input type='date' name='d'><button type='submit'>Save</button>"
             "<span class='mu ff'>Empty date removes it.</span></form>");
    }
    h += F("</div>");
  }
  h += F("<div class='card'><h2>Network</h2><form method='post' action='/hostname'>"
         "<label>mDNS name: <input type='text' name='host' maxlength='32' value='");
  h += hostName;
  h += F("'> <span class='mu'>.local</span></label><br>"
         "<p class='mu' style='margin:6px 0 0'>Letters, numbers, hyphens. Only matters if more than one of these is on the network at once.</p>"
         "<button type='submit' style='margin-top:10px;padding:6px 16px'>Save</button></form></div>");
  h += F("<div class='card'><h2>Display</h2><form method='post' action='/settings'>"
         "<label><input type='checkbox' name='inv' value='1'");
  if (invertColours) h += F(" checked");
  h += F("> Invert colours <span class='mu'>(for a negative-looking picture)</span></label><br>"
         "<label><input type='checkbox' name='flip' value='1'");
  if (flipped) h += F(" checked");
  h += F("> Rotate 180&deg; <span class='mu'>(USB on the left; touch follows)</span></label><br>"
         "<button type='submit' style='margin-top:10px;padding:6px 16px'>Save</button></form></div>");
  // Date field follows the chosen drive (its saved date, or empty).
  h += F("<script>document.querySelectorAll('form.dd').forEach(f=>{const s=f.n,d=f.d;"
         "const u=()=>{d.value=s.selectedOptions[0].dataset.d||''};s.onchange=u;u();});</script>");
  h += F("</main></body></html>");
  web.send(200, "text/html", h);
}

static void handleDriveDate() {
  String tag = web.arg("v");
  long n = web.arg("n").toInt();
  String d = web.arg("d");
  String key = "dv_" + tag;
  if (!validTag(tag) || n < 1 || n > prefs.getUShort(key.c_str(), 0)) {
    web.send(400, "text/plain", "Unknown vehicle or drive");
    return;
  }
  int day = -1;
  if (d.length()) {
    int y = d.substring(0, 4).toInt(), m = d.substring(5, 7).toInt(), dd = d.substring(8, 10).toInt();
    if (d.length() != 10 || y < 2000 || y > 2150 || m < 1 || m > 12 || dd < 1 || dd > 31) {
      web.send(400, "text/plain", "Bad date");
      return;
    }
    day = daysFromCivil(y, m, dd);
  }
  int cnt = ddLoad(tag, ddBuf), j = 0;
  for (int i = 0; i < cnt; i++)
    if (ddBuf[i].drive != n) ddBuf[j++] = ddBuf[i];
  cnt = j;
  if (day >= 0) {
    if (cnt >= DD_MAX) {  // full: drop the oldest drive
      memmove(ddBuf, ddBuf + 1, (cnt - 1) * sizeof(DriveDate));
      cnt--;
    }
    int at = cnt;
    while (at > 0 && ddBuf[at - 1].drive > n) at--;
    memmove(ddBuf + at + 1, ddBuf + at, (cnt - at) * sizeof(DriveDate));
    ddBuf[at] = {(uint16_t)n, (uint16_t)day};
    cnt++;
  }
  ddSave(tag, ddBuf, cnt);
  web.sendHeader("Location", "/");
  web.send(303);
}

static void drawHome();

static void handleSettings() {
  invertColours = web.hasArg("inv");
  flipped = web.hasArg("flip");
  prefs.putBool("inv", invertColours);
  prefs.putBool("flip", flipped);
  applyDisplay();
  if (homePickerOpen) lv_obj_invalidate(lv_scr_act());
  else drawHome();
  web.sendHeader("Location", "/");
  web.send(303);
}

static void handleHostname() {
  String h = web.arg("host");
  h.trim();
  h.toLowerCase();
  String clean;
  for (size_t i = 0; i < h.length(); i++) {
    char c = h[i];
    if (isalnum((unsigned char)c) || c == '-') clean += c;
  }
  if (clean.length() == 0) clean = DEFAULT_HOSTNAME;
  if (clean.length() > 32) clean = clean.substring(0, 32);
  if (clean != hostName) {
    hostName = clean;
    prefs.putString("host", hostName);
    MDNS.end();
    if (MDNS.begin(hostName.c_str())) MDNS.addService("http", "tcp", 80);
  }
  web.sendHeader("Location", "/");
  web.send(303);
}

// Screen mirror: reads the display's own GRAM back over the TFT's MISO line (already
// wired on every panel this project supports -- it's the 2.8" boards' own readback pin,
// and on the 4.0" board it's shared with the resistive touch controller's SPI bus,
// so touch working there already proves it's connected) and streams it out as a 24-bit
// BMP of the WxH logical canvas (320x240 on the 2.8"/3.5" boards, the full native 480x320
// on cyd40), needing no rotation/offset handling of its own.
static void handleScreenBmp() {
  const uint32_t rowBytes = (uint32_t)W * 3;  // 320*3 = 960, a multiple of 4: no BMP row padding needed
  const uint32_t pixelDataSize = rowBytes * H;
  const uint32_t fileSize = 54 + pixelDataSize;

  uint8_t header[54] = {0};
  header[0] = 'B'; header[1] = 'M';
  memcpy(&header[2], &fileSize, 4);
  uint32_t dataOffset = 54;
  memcpy(&header[10], &dataOffset, 4);
  uint32_t dibSize = 40;
  memcpy(&header[14], &dibSize, 4);
  int32_t w32 = W, hNeg = -H;  // negative height = rows stored top-down
  memcpy(&header[18], &w32, 4);
  memcpy(&header[22], &hNeg, 4);
  uint16_t planes = 1, bpp = 24;
  memcpy(&header[26], &planes, 2);
  memcpy(&header[28], &bpp, 2);
  memcpy(&header[34], &pixelDataSize, 4);

  web.setContentLength(fileSize);
  web.send(200, "image/bmp", "");
  web.sendContent((const char *)header, sizeof(header));

  uint16_t rowPix[W];
  uint8_t rowOut[W * 3];
  for (int y = 0; y < H; y++) {
    tft.readRect(0, y, W, 1, rowPix);
    for (int x = 0; x < W; x++) {
      uint16_t p = rowPix[x];
#ifdef BOARD_CYD40
      // The ST7796's readback arrives one bit late: TFT_eSPI hands back each pixel's two
      // bytes (byte-swapped for pushRect) shifted right by one bit, with the next pixel's
      // top bit missing from its bottom. Undo both. Confirmed on this exact board (the
      // Freenove 4" panel this env targets) via /debug/rawpix-style probing.
      auto unswap = [](uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); };
      uint16_t next = (x + 1 < W) ? unswap(rowPix[x + 1]) : 0;
      p = (uint16_t)((unswap(p) << 1) | (next >> 15));
#else
      // ILI9341 (cyd/cyd2b) and ST7789 (cyd2usb) take the same generic 18-bit RGB
      // readback path in TFT_eSPI (only ST7796/ST7735/ILI9488 get their own branch), which
      // comes back two bytes out of step: this pixel's red/green are actually the
      // *previous* pixel's, and its blue is this pixel's own top bits. Confirmed on a
      // real 2.8" ILI9341 CYD; cyd2usb's ST7789 isn't separately confirmed but takes the
      // identical TFT_eSPI code path, so the same fix-up should hold.
      auto unswap = [](uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); };
      uint16_t cur = unswap(p), prev = x > 0 ? unswap(rowPix[x - 1]) : 0;
      uint16_t r5 = ((prev >> 5) & 0x3F) >> 1, g6 = (prev & 0x1F) << 1, b5 = cur >> 11;
      p = (uint16_t)((r5 << 11) | (g6 << 5) | b5);
#endif
      uint8_t r = (p >> 11) & 0x1F, g = (p >> 5) & 0x3F, b = p & 0x1F;
      uint8_t r8 = (r * 255) / 31, g8 = (g * 255) / 63, b8 = (b * 255) / 31;
      // No un-invert step even with invertColours on: the readback already matches what
      // the panel shows either way (confirmed on the 2.8" board).
      rowOut[x * 3 + 0] = b8;
      rowOut[x * 3 + 1] = g8;
      rowOut[x * 3 + 2] = r8;
    }
    web.sendContent((const char *)rowOut, rowBytes);
  }
}

// A friendly page around /screen.bmp: full-size, auto-refreshing, with a save link --
// for grabbing a quick shot of the screen to post or send, rather than reading raw
// pixel data.
static void handleShare() {
  String html;
  html.reserve(1024);
  html += F("<!doctype html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
             "<title>OBD2-BLE - screen</title><style>"
             ":root{--bg:#f4f5f7;--card:#fff;--tx:#1d2330;--mu:#5d6676;--ed:#dde1e7;--ac:#0a84c6}"
             "@media(prefers-color-scheme:dark){:root{--bg:#11151c;--card:#1a2029;--tx:#e6e9ef;--mu:#9aa3b2;--ed:#2c3440;--ac:#2aa8ec}}"
             "body{margin:0;background:var(--bg);color:var(--tx);font:15px/1.5 system-ui,sans-serif}"
             "main{max-width:480px;margin:0 auto;padding:20px 16px 40px}h1{margin:0 0 4px}"
             ".card{background:var(--card);border:1px solid var(--ed);border-radius:10px;overflow:hidden;margin:14px 0}"
             ".mu{color:var(--mu)}a{color:var(--ac)}</style></head><body><main>");
  html += F("<h1>OBD2-BLE</h1>"
             "<div class='card'><img id='shot' src='/screen.bmp' style='display:block;width:100%;image-rendering:pixelated' "
             "onload=\"document.getElementById('ts').textContent=new Date().toLocaleTimeString()\"></div>"
             "<p class='mu'>Last updated <span id='ts'>just now</span></p>"
             "<p><a href='/screen.bmp' download='cyd-obd-ble.bmp'>Save image</a> &middot; "
             "<a href=\"javascript:document.getElementById('shot').src='/screen.bmp?'+Date.now()\">Refresh</a> "
             "&middot; <a href='/'>Back</a></p>");
  html += F("</main></body></html>");
  web.send(200, "text/html", html);
}

// The flash-backed BLE connect log (see dbglog.cpp): readable over WiFi without needing a
// PC on Serial, e.g. after a test drive where the board wasn't plugged into anything.
static void handleBleLog() {
  web.send(200, "text/plain", dbgLogAll());
}

// Explicit reset for the accumulating log above -- it never clears itself, so this is the
// only way to start a fresh log before a new test session.
static void handleBleLogClear() {
  dbgLogClear();
  web.send(200, "text/plain", "cleared\n");
}

static void handleJson() {
  String j = "[";
  for (int i = 0; i < histCount; i++) {
    const HistEntry &e = hist[i];
    if (i) j += ",";
    j += String("{\"vehicle\":\"") + e.veh + "\",\"code\":\"" + e.code + "\",\"stored\":" + ((e.flags & HF_STORED) ? "true" : "false") +
         ",\"pending\":" + ((e.flags & HF_PENDING) ? "true" : "false") + ",\"cleared\":" + ((e.flags & HF_CLEARED) ? "true" : "false") +
         ",\"gone\":" + ((e.flags & HF_GONE) ? "true" : "false") +
         ((e.flags & (HF_CLEARED | HF_GONE)) ? String(",\"endedDrive\":") + e.clearedDrive : String("")) +
         ",\"firstDrive\":" + e.firstDrive + ",\"lastDrive\":" + e.lastDrive + ",\"drives\":" + e.drives;
    int nd = ddLoad(e.veh, ddBuf), day;
    if ((day = ddFind(ddBuf, nd, e.firstDrive)) >= 0) j += ",\"firstDate\":\"" + isoDate(day) + "\"";
    if ((day = ddFind(ddBuf, nd, e.lastDrive)) >= 0) j += ",\"lastDate\":\"" + isoDate(day) + "\"";
    if ((e.flags & (HF_CLEARED | HF_GONE)) && (day = ddFind(ddBuf, nd, e.clearedDrive)) >= 0)
      j += ",\"endedDate\":\"" + isoDate(day) + "\"";
    if (e.ff.valid)
      j += String(",\"freezeFrame\":{\"rpm\":") + e.ff.rpm + ",\"mph\":" + e.ff.mph + ",\"coolantF\":" + e.ff.coolF +
           ",\"intakeF\":" + e.ff.iatF + ",\"load\":" + e.ff.load + ",\"stft\":" + e.ff.stft + ",\"ltft\":" + e.ff.ltft + "}";
    j += "}";
  }
  j += "]";
  web.send(200, "application/json", j);
}

static const Btn HOME_BTNS[3] = {{SX(4), SY(200), SX(100), SY(36)}, {SX(110), SY(200), SX(100), SY(36)}, {SX(216), SY(200), SX(100), SY(36)}};

static void drawHome() {
  tft.fillScreen(C_BG);
  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(C_ACCENT, C_BG);
  tft.drawString("Home mode", SX(8), SY(6), 4);
  tft.setTextDatum(TR_DATUM);
  tft.setTextColor(C_LABEL, C_BG);
  tft.drawString("v" FW_VERSION, W - SX(8), SY(12), 2);
  tft.setTextDatum(TL_DATUM);
  int y = SY(40);
#ifdef BOARD_CYD40
  // Each line tries the larger font across (almost) the full screen width before falling
  // back, so short lines (an SSID, an IP) grow a size, and the two longer sentences wrap
  // using that same full width -- using fewer, bigger lines instead of shrinking -- via
  // drawWrapped(). The line-to-line gap comes from the font's own real height, not a guess,
  // so whichever size a line lands on, the next one never overlaps it.
  const int maxW = W - SX(16);
  auto homeLine = [&](const String &s, uint16_t color) {
    tft.setTextColor(color, C_BG);
    int f = tft.textWidth(s, 4) <= maxW ? 4 : 2;
    tft.drawString(s, SX(8), y, f);
    y += tft.fontHeight(f) + SY(4);
  };
  if (homeWifiUp) {
    homeLine(String("WiFi: ") + WiFi.SSID(), C_GOOD);
    homeLine(String("http://") + hostName + ".local", C_TEXT);
    homeLine(String("or http://") + WiFi.localIP().toString(), C_LABEL);
    y += SY(4);
  } else {
    homeLine("WiFi: connecting...", C_WARN);
    tft.setTextColor(C_LABEL, C_BG);
    y = drawWrapped("Trying the saved networks. The network picker opens if none is in range.",
                     SX(8), y, maxW, 4, tft.fontHeight(4) + SY(4), 2);
    drawWrapped("No WiFi for 3 min: back to vehicle mode.", SX(8), y, maxW, 4, tft.fontHeight(4) + SY(4), 1);
    return;  // buttons only once WiFi is up (the picker may take over the screen)
  }
  String tags[8];
  int nv = histVehicles(tags, 8);
  homeLine(String("Saved codes: ") + histCount + (nv ? String(" (") + nv + (nv == 1 ? " vehicle)" : " vehicles)") : String("")), C_TEXT);
  tft.setTextColor(C_LABEL, C_BG);
  y = drawWrapped("Web page: history + firmware update.", SX(8), y, maxW, 4, tft.fontHeight(4) + SY(4), 2);
  drawWrapped("Back to the vehicle: tap VEHICLE, or just power it up in the vehicle.",
              SX(8), y, maxW, 4, tft.fontHeight(4) + SY(4), 2);
#else
  if (homeWifiUp) {
    tft.setTextColor(C_GOOD, C_BG);
    drawFit(String("WiFi: ") + WiFi.SSID(), SX(8), y, 2, W - SX(16));
    y += SY(20);
    tft.setTextColor(C_TEXT, C_BG);
    tft.drawString(String("http://") + hostName + ".local", SX(8), y, 4);
    y += SY(28);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString(String("or http://") + WiFi.localIP().toString(), SX(8), y, 2);
    y += SY(24);
  } else {
    tft.setTextColor(C_WARN, C_BG);
    tft.drawString("WiFi: connecting...", SX(8), y, 2);
    y += SY(22);
    tft.setTextColor(C_LABEL, C_BG);
    tft.drawString("Trying the saved networks. The network", SX(8), y, 2);
    tft.drawString("picker opens if none is in range.", SX(8), y + SY(18), 2);
    tft.drawString("No WiFi for 3 min: back to vehicle mode.", SX(8), y + SY(36), 2);
    return;  // buttons only once WiFi is up (the picker may take over the screen)
  }
  String tags[8];
  int nv = histVehicles(tags, 8);
  tft.setTextColor(C_TEXT, C_BG);
  tft.drawString(String("Saved codes: ") + histCount + (nv ? String(" (") + nv + (nv == 1 ? " vehicle)" : " vehicles)") : String("")), SX(8), y, 2);
  y += SY(20);
  tft.setTextColor(C_LABEL, C_BG);
  tft.drawString("Web page: history + firmware update.", SX(8), y, 2);
  y += SY(18);
  tft.drawString("Back to the vehicle: tap VEHICLE, or", SX(8), y, 2);
  tft.drawString("just power it up in the vehicle.", SX(8), y + SY(18), 2);
#endif
  drawButton(HOME_BTNS[0], "VEHICLE", C_ACCENT);
  drawButton(HOME_BTNS[1], "WIFI", C_TEXT);
}

static void homeStartServices() {
  if (MDNS.begin(hostName.c_str())) MDNS.addService("http", "tcp", 80);
  web.on("/", handleRoot);
  web.on("/api/history", handleJson);
  web.on("/settings", HTTP_POST, handleSettings);
  web.on("/hostname", HTTP_POST, handleHostname);
  web.on("/drivedate", HTTP_POST, handleDriveDate);
  web.on("/screen.bmp", HTTP_GET, handleScreenBmp);
  web.on("/share", HTTP_GET, handleShare);
  web.on("/blelog", HTTP_GET, handleBleLog);
  web.on("/blelog/clear", HTTP_GET, handleBleLogClear);
  ElegantOTA.begin(&web);
  ElegantOTA.onStart([]() {
    homeOtaRunning = true;
    showMessage("Updating firmware", "Receiving over WiFi...", "Don't unplug the device.");
  });
  ElegantOTA.onEnd([](bool ok) {
    homeOtaRunning = false;
    if (ok) showMessage("Update done", "Restarting...", "", C_GOOD);
    else {
      showMessage("Update failed", "The old firmware is still installed.", "", C_BAD);
      delay(2500);
      drawHome();
    }
  });
  web.begin();
  homeServicesUp = true;
  dbgLogf("Home mode: web page at http://%s.local", hostName.c_str());
}

static void enterHome() {
  if (state == ST_HOME) return;
  dbgLogf("enterHome (from state %d)", (int)state);
  state = ST_HOME;
  showMessage("Home mode", "Bluetooth off, starting WiFi...");
  // Bluetooth is not coming back without a restart: stop it and give its memory to WiFi.
  bleEnd();

  if (!homeLvReady) {
    lv_init();
    lv_disp_draw_buf_init(&lvDrawBuf, lvPixels, nullptr, sizeof(lvPixels) / sizeof(lvPixels[0]));
    static lv_disp_drv_t dispDrv;
    lv_disp_drv_init(&dispDrv);
    dispDrv.hor_res = W;
    dispDrv.ver_res = H;
    dispDrv.flush_cb = lvFlush;
    dispDrv.draw_buf = &lvDrawBuf;
    lv_disp_drv_register(&dispDrv);
    static lv_indev_drv_t indevDrv;
    lv_indev_drv_init(&indevDrv);
    indevDrv.type = LV_INDEV_TYPE_POINTER;
    indevDrv.read_cb = lvTouch;
    lv_indev_drv_register(&indevDrv);
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_black(), 0);
    homeLvReady = true;
  }
  // Nothing saved: begin() shows its own screens (language, picker) at once, so ours must not go on top.
  bool haveSaved = !TouchWifiProvisioner::savedNetworks().empty();
  TouchWifiProvisioner::setOnDisconnected([]() {
    homeWifiUp = false;
    if (!homePickerOpen && !homeOtaRunning) drawHome();
  });
  TouchWifiProvisioner::begin(lv_scr_act(), hostName.c_str(), [](const String &ip) {
    homeWifiUp = true;
    homePickerOpen = false;
    dbgLogf("Home mode: WiFi up, %s", ip.c_str());
    if (!homeServicesUp) homeStartServices();
    drawHome();
  });
  lv_obj_invalidate(lv_scr_act());
  lv_timer_handler();  // LVGL's first full-screen paint
  homeSince = millis();
  homeLastTouch = millis();
  if (!homeWifiUp && haveSaved) drawHome();  // "trying saved networks" until it connects or the picker opens
}

static void homeLoop() {
  TouchWifiProvisioner::loop();
  // The library builds its screens later too (saved networks out of range): when its widgets
  // change, repaint the whole LVGL screen so none of our own drawing is left underneath.
  static uint32_t lvKids = 0;
  if (!homeWifiUp) {
    uint32_t k = lv_obj_get_child_cnt(lv_scr_act());
    if (k != lvKids) {
      lvKids = k;
      if (k) lv_obj_invalidate(lv_scr_act());
    }
  }
  // LVGL only runs while the library's own screens (language, picker, keyboard) may be up.
  if (!homeWifiUp || homePickerOpen) lv_timer_handler();
  if (homeServicesUp) {
    web.handleClient();
    ElegantOTA.loop();
  }
  // Not at home after all (no WiFi for 3 minutes, nobody touching): try the truck again.
  if (!homeWifiUp && !homePickerOpen && millis() - homeSince > 180000 && millis() - homeLastTouch > 180000) {
    dbgLogf("Home mode: no WiFi for 3 min, nobody touching -- restarting to try the vehicle again");
    showMessage("No WiFi here", "Trying the vehicle again...", "", C_WARN);
    delay(1500);
    ESP.restart();
  }
}

static void homeTap(int x, int y) {
  homeLastTouch = millis();
  if (hit(HOME_BTNS[0], x, y)) {
    dbgLogf("Tap: Vehicle mode (restarting)");
    showMessage("Vehicle mode", "Restarting...");
    delay(500);
    ESP.restart();
  } else if (hit(HOME_BTNS[1], x, y)) {
    homePickerOpen = true;
    TouchWifiProvisioner::openPicker([]() {
      homePickerOpen = false;
      drawHome();
    });
  }
}

// ------------------------------------------------------------------ touch dispatch
static void handleTap(int x, int y) {
  dbgLogf("Tap %d,%d (state %d)", x, y, (int)state);
  switch (state) {
    case ST_PICK:
      if (hit(BTN_RESCAN, x, y)) {
        dbgLogf("Tap: RESCAN");
        scanAdapters(false);
        return;
      }
      if (hit(BTN_PICKHOME, x, y)) {
        dbgLogf("Tap: WIFI (from pick list)");
        enterHome();
        return;
      }
      for (int i = 0; i < foundCount; i++) {
        Btn row = {SX(8), SY(40) + i * SY(31), W - SX(16), SY(28)};
        if (hit(row, x, y)) {
          dbgLogf("Tap: picked %s %s", found[i].name.c_str(), macToString(found[i].mac).c_str());
          useAdapter(found[i]);
          return;
        }
      }
      dbgLogf("Tap: no button hit in ST_PICK");
      return;

    case ST_CONNECT:
    case ST_INIT:
      if (hit(BTN_RETRY, x, y)) {
        dbgLogf("Tap: RETRY");
        nextAttempt = 0;
      } else if (hit(BTN_PICK, x, y)) {
        dbgLogf("Tap: NEW ADAPTER");
        forgetAdapter();
        enterPick(false);
      } else if (hit(BTN_HOME, x, y)) {
        dbgLogf("Tap: WIFI (from connect screen)");
        enterHome();
      } else {
        dbgLogf("Tap: no button hit in ST_CONNECT/ST_INIT");
      }
      return;

    case ST_HOME:
      homeTap(x, y);
      return;

    case ST_RUN:
      break;
  }

  for (int i = 0; i < N_TABS; i++) {
    if (hit(TABS[i], x, y)) {
      if ((int)page != i) {
        page = (Page)i;
        codesView = CV_CURRENT;
        drawPage();
      }
      return;
    }
  }

  if (page == PG_CODES) {
    codesTap(x, y);
  } else if (page == PG_LINK) {
    if (hit(BTN_RECONNECT, x, y)) {
      finishPending();
      bleDisconnect();
      state = ST_CONNECT;
      nextAttempt = 0;
    } else if (hit(BTN_NEWADAPTER, x, y)) {
      finishPending();
      forgetAdapter();
      enterPick(false);
    } else if (hit(BTN_TOUCHCAL, x, y)) {
#ifndef BOARD_FREENOVE_S3
      calibrateTouch();
#endif
      drawPage();
    }
  }
}

// ------------------------------------------------------------------ setup / loop
void setup() {
  Serial.begin(115200);
  Serial.println("\nOBD2-BLE v" FW_VERSION);
  dbgLogInit();  // prints/persists the BLE connect log across a reboot with no PC attached

#ifndef BOARD_FREENOVE_S3
  for (int p : {LED_R, LED_G, LED_B}) {
    pinMode(p, OUTPUT);
    digitalWrite(p, HIGH);
  }
#endif

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(C_BG);
#ifdef ENV_CYD2B
  // Gamma curve selection for the cyd2b panel (same as CYD-PhotoFrame)
  tft.writecommand(0x26);
  tft.writedata(2);
  delay(120);
  tft.writecommand(0x26);
  tft.writedata(1);
#endif
  ledcSetup(BL_CHANNEL, 5000, 8);
  ledcAttachPin(BL_PIN, BL_CHANNEL);

  prefs.begin("cydobd", false);
  prefs.remove("dim");  // old night-brightness setting (removed in 0.5.6)
  invertColours = prefs.getBool("inv", false);
  flipped = prefs.getBool("flip", false);
  hostName = prefs.getString("host", DEFAULT_HOSTNAME);
  if (hostName.length() == 0) hostName = DEFAULT_HOSTNAME;
  applyDisplay();
  setBacklight();
  histLoad();

  xptBegin();
#ifdef BOARD_FREENOVE_S3
  // Capacitive touch needs no calibration -- see the FT6336U branch of rawTouched() above.
  showMessage("OBD2-BLE", "OBD-II gauges  v" FW_VERSION);
#else
  haveAff = prefs.getBytes("aff", touchAff, sizeof(touchAff)) == sizeof(touchAff);

  showMessage("OBD2-BLE", "OBD-II gauges  v" FW_VERSION, "Hold the screen now to recalibrate touch");
  bool held = true;
  for (int i = 0; i < 15; i++) {  // 1.5 s
    RawTouch p;
    if (!rawTouched(p)) held = false;
    delay(100);
  }
  if (!haveAff || held) calibrateTouch();
#endif

  haveAdapter = prefs.getBytes("mac", adapterMac, 6) == 6;
  adapterAddrType = prefs.getUChar("atype", 0);
  adapterName = prefs.getString("name", "");

  bleInit("OBD2-BLE");

  if (haveAdapter) {
    state = ST_CONNECT;
    nextAttempt = 0;
  } else {
    enterPick();
  }
}

void loop() {
  int x, y;
  if (state == ST_HOME) {
    // Until WiFi is up the library's screens may be showing and LVGL reads the touch
    // panel itself; the home screen's buttons only work once WiFi is connected.
    if (homeWifiUp && !homePickerOpen && getTap(x, y)) handleTap(x, y);
    homeLoop();
    delay(1);
    return;
  }
  if (getTap(x, y)) handleTap(x, y);

  switch (state) {
    case ST_PICK:
      break;
    case ST_CONNECT:
      if (millis() >= nextAttempt) tryConnect();
      break;
    case ST_INIT:
      if (millis() >= nextAttempt) tryInit();
      break;
    case ST_RUN: {
      if (!bleConnected()) {
        dbgLogf("Bluetooth link lost");
        curPid = -1;
        invalidateAll();
        state = ST_CONNECT;
        nextAttempt = millis() + 1000;
        showMessage("Link lost", "Reconnecting to the adapter...", "", C_WARN);
        break;
      }
      pollStep();
      if (state != ST_RUN) break;  // pollStep may have dropped back to init

      if (millis() - rateWindowStart >= 2000) {
        readingsPerSec = okCount * 1000.0f / (millis() - rateWindowStart);
        okCount = 0;
        rateWindowStart = millis();
        if (page == PG_LINK) updateLinkDynamic();
      }

      static uint32_t lastDot = 0;
      if (millis() - lastDot > 500) {
        lastDot = millis();
        drawStatusDot();
        // nothing from the truck for a while: blank the gauges instead of showing stale values
        if (millis() - lastEcuOk > 5000) {
          for (int i = 0; i < P_COUNT; i++)
            if (i != P_VOLT && pids[i].valid) {
              pids[i].valid = false;
              pids[i].dirty = true;
            }
        }
      }
      if (page == PG_GAUGES) updateGauges();
      else if (page == PG_MORE) updateMore();
      break;
    }
  }
  delay(1);
}
