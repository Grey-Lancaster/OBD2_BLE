#include "ble_elm.h"
#include "dbglog.h"

BleElmStream bleStream;

// ------------------------------------------------------------------ Stream side
int BleElmStream::available() {
  portENTER_CRITICAL(&lock_);
  int n = (int)((rxHead_ - rxTail_ + kRxSize) % kRxSize);
  portEXIT_CRITICAL(&lock_);
  return n;
}

int BleElmStream::peek() {
  if (!available()) return -1;
  portENTER_CRITICAL(&lock_);
  int c = rx_[rxTail_];
  portEXIT_CRITICAL(&lock_);
  return c;
}

int BleElmStream::read() {
  if (!available()) return -1;
  portENTER_CRITICAL(&lock_);
  int c = rx_[rxTail_];
  rxTail_ = (rxTail_ + 1) % kRxSize;
  portEXIT_CRITICAL(&lock_);
  return c;
}

// Printable-ASCII-safe rendering for the log: ELM327 traffic is normally ASCII AT
// commands/responses, but show anything unexpected as \xHH rather than garbling the line.
static String escapeBytes(const uint8_t *d, size_t n) {
  String s;
  size_t cap = n > 48 ? 48 : n;
  for (size_t i = 0; i < cap; i++) {
    uint8_t c = d[i];
    if (c == '\r') s += "\\r";
    else if (c == '\n') s += "\\n";
    else if (c >= 0x20 && c < 0x7f) s += (char)c;
    else {
      char hex[6];
      snprintf(hex, sizeof(hex), "\\x%02X", c);
      s += hex;
    }
  }
  if (n > cap) s += "...";
  return s;
}

void BleElmStream::onNotify(const uint8_t *data, size_t len) {
  dbgLogf("BLE RX (%u B): %s", (unsigned)len, escapeBytes(data, len).c_str());
  portENTER_CRITICAL(&lock_);
  for (size_t i = 0; i < len; i++) {
    size_t next = (rxHead_ + 1) % kRxSize;
    if (next == rxTail_) break;  // full: drop rather than overwrite unread data
    rx_[rxHead_] = data[i];
    rxHead_ = next;
  }
  portEXIT_CRITICAL(&lock_);
}

void BleElmStream::reset() {
  portENTER_CRITICAL(&lock_);
  rxHead_ = rxTail_ = 0;
  portEXIT_CRITICAL(&lock_);
  txLen_ = 0;
}

void BleElmStream::flushTx() {
  if (tx_ && txLen_) {
    // Prefer write-without-response when the characteristic offers it: these cheap BLE-UART
    // bridge chips ACK a write-with-response at the GATT layer either way (hence writes always
    // logging "ok"), but some only actually relay Write Command payloads to the attached UART,
    // which would explain writes always succeeding yet the adapter never responding.
    bool withResponse = tx_->canWrite() && !tx_->canWriteNoResponse();
    bool ok = tx_->writeValue(txBuf_, txLen_, withResponse);
    dbgLogf("BLE TX (%u B, %s): %s -> %s", (unsigned)txLen_, withResponse ? "w/resp" : "no resp",
            escapeBytes(txBuf_, txLen_).c_str(), ok ? "ok" : "FAILED");
  }
  txLen_ = 0;
}

void BleElmStream::flush() { flushTx(); }

size_t BleElmStream::write(uint8_t b) {
  if (txLen_ < sizeof(txBuf_)) txBuf_[txLen_++] = b;
  if (b == '\r' || txLen_ >= sizeof(txBuf_)) flushTx();
  return 1;
}

size_t BleElmStream::write(const uint8_t *buf, size_t len) {
  size_t n = 0;
  for (size_t i = 0; i < len; i++) n += write(buf[i]);
  return n;
}

// ------------------------------------------------------------------ scanning
static BleDeviceFoundCb gFoundCb = nullptr;

class ScanCB : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice *d) override {
    if (!gFoundCb) return;
    std::string name = d->haveName() ? d->getName() : "";
    std::string addr = d->getAddress().toString();
    unsigned m[6] = {0};
    uint8_t mac[6] = {0};
    if (sscanf(addr.c_str(), "%x:%x:%x:%x:%x:%x", &m[0], &m[1], &m[2], &m[3], &m[4], &m[5]) == 6)
      for (int i = 0; i < 6; i++) mac[i] = (uint8_t)m[i];
    uint8_t addrType = d->getAddress().getType();
    dbgLogf("BLE scan: %s %s type=%u rssi %d", name.length() ? name.c_str() : "(no name)",
            addr.c_str(), addrType, d->getRSSI());
    gFoundCb(name.c_str(), mac, addrType, d->getRSSI());
  }
};
static ScanCB gScanCb;

void bleInit(const char *localName) {
  NimBLEDevice::init(localName);
  // No bonding (nothing to remember across power cycles -- the adapter de-pairs on its own
  // anyway), but Secure Connections stays on and IO cap is NoInputNoOutput so a peer that
  // demands encryption before it'll honor a CCCD/characteristic write (which some of these BLE
  // OBD adapters do -- see a reference ESP-IDF project using this same GATT profile) can still
  // pair "Just Works" on demand, driven by NimBLE's own retry-on-insufficient-auth logic.
  NimBLEDevice::setSecurityAuth(false, false, true);
  NimBLEDevice::setSecurityIOCap(ESP_IO_CAP_NONE);
  NimBLEScan *pScan = NimBLEDevice::getScan();
  pScan->setAdvertisedDeviceCallbacks(&gScanCb);
  pScan->setActiveScan(true);
  pScan->setInterval(45);
  pScan->setWindow(15);
}

void bleScan(uint32_t seconds, BleDeviceFoundCb cb) {
  gFoundCb = cb;
  NimBLEDevice::getScan()->start(seconds, false);
  gFoundCb = nullptr;
}

// ------------------------------------------------------------------ connecting
// GATT profiles reported for BLE ELM327-style adapters, tried in this order.
// The first is this project's own "IOS-Vlink" adapter's real data channel: a
// Feasycom FSC-BT826N module, confirmed from this exact adapter's own GATT map
// (dumped live -- see git history) and matching an independent community report
// of the same device name. It also exposes 18F0/2AF0/2AF1 (next in the list),
// which looks like a usable ELM327 BLE profile (notify+write both present) but
// in practice never answers a single AT command -- it's likely a compatibility
// shim, not live. The rest are common generic clone defaults, unverified. If
// none of them match, every service on the device is probed for a usable pair.
struct BleProfile {
  const char *svc, *notify, *write, *label;
};
static const BleProfile kProfiles[] = {
    {"e7810a71-73ae-499d-8c15-faa9aef0c3f2", "bef8d6c9-9c21-4c9e-b632-bd58c1009f9f",
     "bef8d6c9-9c21-4c9e-b632-bd58c1009f9f", "Feasycom custom UART (IOS-Vlink)"},
    {"18f0", "2af0", "2af1", "iCar Pro BLE (community-reported)"},
    {"fff0", "fff1", "fff2", "generic ELM327 BLE clone"},
    {"ffe0", "ffe1", "ffe1", "HM-10/JDY UART-style"},
};

// NimBLEUtils::returnCodeToString() is compiled out by default (nimconfig.h), so it always
// returns ""; name the handful of codes we actually see at connect time ourselves.
static const char *rcName(int rc) {
  switch (rc) {
    case 0: return "success";
    case BLE_HS_ENOTCONN: return "not connected";
    case BLE_HS_ETIMEOUT: return "timeout -- no response from the adapter at that address/type";
    case BLE_HS_EDONE: return "already connected to this address";
    case BLE_HS_EALREADY: return "already connecting to this address";
    case BLE_HS_EREJECT: return "connection rejected by peer";
    case BLE_HS_ENOADDR: return "no address available";
    case BLE_HS_ENOTSYNCED: return "host not synced with controller yet";
    default: return "see NimBLE's BLE_HS_* codes";
  }
}

static NimBLEClient *gClient = nullptr;
static NimBLERemoteCharacteristic *gRx = nullptr;

static void notifyThunk(NimBLERemoteCharacteristic *c, uint8_t *data, size_t len, bool isNotify) {
  bleStream.onNotify(data, len);
}

class ClientCB : public NimBLEClientCallbacks {
  void onDisconnect(NimBLEClient *c) override { dbgLogf("BLE: adapter disconnected"); }
};
static ClientCB gClientCb;

bool bleConnect(const uint8_t mac[6], uint8_t addrType) {
  bleDisconnect();
  char s[18];
  snprintf(s, sizeof(s), "%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  uint8_t macCopy[6];
  memcpy(macCopy, mac, 6);
  NimBLEAddress addr(macCopy, addrType);  // addrType matters: wrong type = connect() silently never finds the peer

  dbgLogf("BLE: connecting to %s (addr type %u)...", s, addrType);
  gClient = NimBLEDevice::createClient();
  gClient->setClientCallbacks(&gClientCb, false);
  gClient->setConnectTimeout(8);
  if (!gClient->connect(addr)) {
    int rc = gClient->getLastError();
    dbgLogf("BLE: connect failed, rc=%d (%s)", rc, rcName(rc));
    NimBLEDevice::deleteClient(gClient);
    gClient = nullptr;
    return false;
  }
  dbgLogf("BLE: connected, MTU=%u", gClient->getMTU());

  NimBLERemoteCharacteristic *rx = nullptr, *tx = nullptr;
  for (auto &p : kProfiles) {
    NimBLERemoteService *svc = gClient->getService(p.svc);
    dbgLogf("BLE: profile %s (service %s): %s", p.label, p.svc, svc ? "service found" : "no such service");
    if (!svc) continue;
    NimBLERemoteCharacteristic *n = svc->getCharacteristic(p.notify);
    NimBLERemoteCharacteristic *w = svc->getCharacteristic(p.write);
    dbgLogf("  notify %s: %s%s  write %s: %s%s", p.notify, n ? "found" : "missing",
            n && (n->canNotify() || n->canIndicate()) ? ", notifiable" : (n ? ", NOT notifiable" : ""),
            p.write, w ? "found" : "missing",
            w && (w->canWrite() || w->canWriteNoResponse()) ? ", writable" : (w ? ", NOT writable" : ""));
    if (n && w && (n->canNotify() || n->canIndicate()) && (w->canWrite() || w->canWriteNoResponse())) {
      rx = n;
      tx = w;
      dbgLogf("BLE: using %s profile (service %s)", p.label, p.svc);
      break;
    }
  }
  // Only force the heavier full-service/characteristic re-discovery when the known profile
  // didn't already match: doing it unconditionally on every connect (on top of the targeted
  // getService() lookup above) was too much for this adapter's BLE stack and caused a
  // crash/reboot on a real connect. The known profile already tells us notify/write work.
  if (!rx || !tx) {
    dbgLogf("BLE: no known profile matched, probing all services...");
    auto *services = gClient->getServices(true);
    dbgLogf("BLE: adapter exposes %u service(s)", (unsigned)services->size());
    for (auto *svc : *services) {
      auto *chars = svc->getCharacteristics(true);
      dbgLogf("  service %s: %u characteristic(s)", svc->getUUID().toString().c_str(), (unsigned)chars->size());
      for (auto *ch : *chars) {
        dbgLogf("    char %s  notify=%d indicate=%d write=%d writeNR=%d read=%d",
                ch->getUUID().toString().c_str(), ch->canNotify(), ch->canIndicate(), ch->canWrite(),
                ch->canWriteNoResponse(), ch->canRead());
        if (!rx && (ch->canNotify() || ch->canIndicate())) rx = ch;
        if (!tx && (ch->canWrite() || ch->canWriteNoResponse())) tx = ch;
      }
    }
    if (rx && tx)
      dbgLogf("BLE: probed, using notify=%s write=%s", rx->getUUID().toString().c_str(), tx->getUUID().toString().c_str());
  }
  if (!rx || !tx) {
    dbgLogf("BLE: could not find usable notify+write characteristics");
    gClient->disconnect();
    return false;
  }
  // NimBLE's subscribe()/setNotify() silently returns true (no peer write at all) when the
  // characteristic has no 0x2902 CCCD descriptor -- "ok" from subscribe() alone doesn't prove
  // the peer was ever told to turn notifications on, so check for the CCCD explicitly.
  NimBLERemoteDescriptor *cccd = rx->getDescriptor(NimBLEUUID((uint16_t)0x2902));
  dbgLogf("BLE: %s has a CCCD (0x2902): %s", rx->getUUID().toString().c_str(), cccd ? "yes" : "NO");
  // Ask for a write response on the CCCD write (subscribe()'s 3rd arg defaults to false, i.e.
  // "fire and forget" -- that path never learns whether the peer actually accepted the write,
  // so a peer that silently requires an encrypted link first would still get reported "ok" with
  // notifications never really turned on. response=true makes NimBLE wait for the real ATT
  // result and, on an insufficient-auth/-encryption error, automatically pair and retry once.
  bool sub = rx->subscribe(rx->canNotify(), notifyThunk, true);
  dbgLogf("BLE: subscribe to %s: %s", rx->getUUID().toString().c_str(), sub ? "ok" : "FAILED");
  if (!sub) {
    gClient->disconnect();
    return false;
  }
  gRx = rx;
  bleStream.reset();
  bleStream.setTx(tx);
  return true;
}

bool bleConnected() { return gClient && gClient->isConnected(); }

void bleDisconnect() {
  if (gClient) {
    if (gClient->isConnected()) gClient->disconnect();
    NimBLEDevice::deleteClient(gClient);
    gClient = nullptr;
  }
  gRx = nullptr;
  bleStream.setTx(nullptr);
}

void bleEnd() {
  bleDisconnect();
  NimBLEDevice::deinit(true);
}
