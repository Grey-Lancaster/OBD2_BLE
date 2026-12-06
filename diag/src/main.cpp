/*
 * BLE scan + GATT prober for OBD2_BLE bring-up.
 *
 * Scans for nearby BLE devices and prints each one (name, address, RSSI,
 * advertised service UUIDs). Over Serial you can then connect to one and get
 * a full dump of every service/characteristic it exposes (UUID + properties),
 * auto-subscribe to anything that notifies, and send raw bytes to whichever
 * characteristic looks writable. This is only meant to find out what GATT
 * profile a real adapter (e.g. a Vgate iCar Pro BLE 4.0) actually uses, since
 * published UUIDs for these clones are unverified. No display/vehicle code:
 * runs on any ESP32 dev board.
 *
 * Serial commands (115200 baud, newline-terminated):
 *   scan                          - scan again for 10s
 *   connect AA:BB:CC:DD:EE:FF     - connect and dump its GATT table
 *   use <serviceUUID> <charUUID>  - pick which characteristic "send" writes to
 *   send <text>                  - write <text> + "\r" to the picked characteristic
 *   disconnect
 */
#include <Arduino.h>
#include <NimBLEDevice.h>

static bool looksLikeObd(const std::string &name) {
  std::string n = name;
  for (auto &c : n) c = toupper((unsigned char)c);
  static const char *needles[] = {"OBD", "ELM", "VLINK", "V-LINK", "VGATE", "KONNWEI", "ICAR", "CAR"};
  for (auto *s : needles)
    if (n.find(s) != std::string::npos) return true;
  return false;
}

static void notifyCB(NimBLERemoteCharacteristic *c, uint8_t *data, size_t len, bool isNotify) {
  Serial.printf("<< [%s] %s, %u bytes: ", c->getUUID().toString().c_str(), isNotify ? "notify" : "indicate", (unsigned)len);
  for (size_t i = 0; i < len; i++) Serial.printf("%02X ", data[i]);
  Serial.print(" | \"");
  for (size_t i = 0; i < len; i++) Serial.write(isprint(data[i]) ? data[i] : '.');
  Serial.println("\"");
}

class ScanCB : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *d) override {
    std::string name = d->haveName() ? d->getName() : "";
    bool obd = looksLikeObd(name);
    Serial.printf("  %-17s  rssi %4d  %s%s\n", d->getAddress().toString().c_str(), d->getRSSI(), name.c_str(),
                  obd ? "   <-- looks like an OBD adapter" : "");
    if (d->haveServiceUUID()) {
      for (int i = 0; i < d->getServiceUUIDCount(); i++) Serial.printf("      advertised service: %s\n", d->getServiceUUID(i).toString().c_str());
    }
  }
};

class ClientCB : public NimBLEClientCallbacks {
  void onConnect(NimBLEClient *c) override { Serial.println("Connected."); }
  void onDisconnect(NimBLEClient *c) override { Serial.println("Disconnected."); }
};

static ClientCB gClientCB;
static NimBLEClient *gClient = nullptr;
static NimBLERemoteCharacteristic *gWriteChar = nullptr;

static void dumpServices(NimBLEClient *c) {
  auto *services = c->getServices(true);
  Serial.printf("\n%u service(s):\n", (unsigned)services->size());
  for (auto *svc : *services) {
    Serial.printf("  service %s\n", svc->getUUID().toString().c_str());
    auto *chars = svc->getCharacteristics(true);
    for (auto *ch : *chars) {
      Serial.printf("    char %s  props:%s%s%s%s%s\n", ch->getUUID().toString().c_str(), ch->canRead() ? " read" : "",
                    ch->canWrite() ? " write" : "", ch->canWriteNoResponse() ? " write-nr" : "", ch->canNotify() ? " notify" : "",
                    ch->canIndicate() ? " indicate" : "");
      if (ch->canRead()) {
        std::string v = ch->readValue();
        Serial.print("      value: ");
        for (unsigned char b : v) Serial.printf("%02X ", b);
        Serial.println();
      }
      if (ch->canNotify() || ch->canIndicate()) {
        bool ok = ch->subscribe(ch->canNotify(), notifyCB);
        Serial.println(ok ? "      subscribed" : "      subscribe FAILED");
      }
      if (!gWriteChar && (ch->canWrite() || ch->canWriteNoResponse())) {
        gWriteChar = ch;
        Serial.println("      ^ auto-picked as the \"send\" target (override with: use <svc> <char>)");
      }
    }
  }
  Serial.println("\nTry:  send ATZ");
}

static void doScan() {
  Serial.println("Scanning for 10s...");
  NimBLEScan *pScan = NimBLEDevice::getScan();
  pScan->start(10, false);
  Serial.println("Scan done.");
}

static void doConnect(const String &macStr) {
  NimBLEAddress addr(std::string(macStr.c_str()));
  Serial.printf("\nConnecting to %s ...\n", addr.toString().c_str());
  gWriteChar = nullptr;
  if (gClient) {
    NimBLEDevice::deleteClient(gClient);
    gClient = nullptr;
  }
  gClient = NimBLEDevice::createClient();
  gClient->setClientCallbacks(&gClientCB, false);
  gClient->setConnectTimeout(8);
  if (!gClient->connect(addr)) {
    Serial.println("Connect failed.");
    NimBLEDevice::deleteClient(gClient);
    gClient = nullptr;
    return;
  }
  dumpServices(gClient);
}

static void doUse(const String &args) {
  int sp = args.indexOf(' ');
  if (sp < 0 || !gClient) {
    Serial.println("usage: use <serviceUUID> <charUUID>  (needs an active connection)");
    return;
  }
  String svcU = args.substring(0, sp);
  String chrU = args.substring(sp + 1);
  svcU.trim();
  chrU.trim();
  NimBLERemoteService *svc = gClient->getService(std::string(svcU.c_str()));
  if (!svc) {
    Serial.println("No such service.");
    return;
  }
  NimBLERemoteCharacteristic *ch = svc->getCharacteristic(std::string(chrU.c_str()));
  if (!ch) {
    Serial.println("No such characteristic.");
    return;
  }
  gWriteChar = ch;
  Serial.println("OK, send will write to that characteristic.");
}

static void doSend(const String &text) {
  if (!gWriteChar) {
    Serial.println("No write characteristic picked yet (connect first, or use \"use\").");
    return;
  }
  String withCr = text + "\r";
  bool ok = gWriteChar->writeValue((uint8_t *)withCr.c_str(), withCr.length(), gWriteChar->canWrite());
  Serial.printf(">> wrote %u bytes: %s\n", withCr.length(), ok ? "ok" : "FAILED");
}

static void handleCommand(const String &lineIn) {
  String line = lineIn;
  line.trim();
  if (line.length() == 0) return;
  int sp = line.indexOf(' ');
  String cmd = sp < 0 ? line : line.substring(0, sp);
  String rest = sp < 0 ? String("") : line.substring(sp + 1);
  cmd.toLowerCase();

  if (cmd == "scan") {
    doScan();
  } else if (cmd == "connect") {
    doConnect(rest);
  } else if (cmd == "use") {
    doUse(rest);
  } else if (cmd == "send") {
    doSend(rest);
  } else if (cmd == "disconnect") {
    if (gClient) gClient->disconnect();
  } else {
    Serial.println("commands: scan | connect <mac> | use <svc> <char> | send <text> | disconnect");
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\nOBD2_BLE GATT prober");
  Serial.println("commands: scan | connect <mac> | use <svc> <char> | send <text> | disconnect");

  NimBLEDevice::init("OBD2-BLE-probe");
  NimBLEScan *pScan = NimBLEDevice::getScan();
  pScan->setAdvertisedDeviceCallbacks(new ScanCB());
  pScan->setActiveScan(true);
  pScan->setInterval(45);
  pScan->setWindow(15);

  doScan();
}

void loop() {
  static String line;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (line.length()) handleCommand(line);
      line = "";
    } else {
      line += c;
    }
  }
  delay(5);
}
