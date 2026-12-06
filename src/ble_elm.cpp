#include "ble_elm.h"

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

void BleElmStream::onNotify(const uint8_t *data, size_t len) {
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
  if (tx_ && txLen_) tx_->writeValue(txBuf_, txLen_, tx_->canWrite());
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
    gFoundCb(name.c_str(), mac, d->getRSSI());
  }
};
static ScanCB gScanCb;

void bleInit(const char *localName) {
  NimBLEDevice::init(localName);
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
// The first is the Vgate iCar Pro BLE 4.0's profile per a community report
// (an ABRP feature-request ticket), not vendor documentation, so it is
// unverified; the others are common generic clone defaults. If none of them
// match, every service on the device is probed for a usable pair instead.
struct BleProfile {
  const char *svc, *notify, *write, *label;
};
static const BleProfile kProfiles[] = {
    {"18f0", "2af0", "2af1", "iCar Pro BLE (community-reported)"},
    {"fff0", "fff1", "fff2", "generic ELM327 BLE clone"},
    {"ffe0", "ffe1", "ffe1", "HM-10/JDY UART-style"},
};

static NimBLEClient *gClient = nullptr;
static NimBLERemoteCharacteristic *gRx = nullptr;

static void notifyThunk(NimBLERemoteCharacteristic *c, uint8_t *data, size_t len, bool isNotify) {
  bleStream.onNotify(data, len);
}

class ClientCB : public NimBLEClientCallbacks {
  void onDisconnect(NimBLEClient *c) override { Serial.println("BLE: adapter disconnected"); }
};
static ClientCB gClientCb;

bool bleConnect(const uint8_t mac[6]) {
  bleDisconnect();
  char s[18];
  snprintf(s, sizeof(s), "%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  NimBLEAddress addr(s);

  gClient = NimBLEDevice::createClient();
  gClient->setClientCallbacks(&gClientCb, false);
  gClient->setConnectTimeout(8);
  if (!gClient->connect(addr)) {
    Serial.println("BLE: connect failed");
    NimBLEDevice::deleteClient(gClient);
    gClient = nullptr;
    return false;
  }

  NimBLERemoteCharacteristic *rx = nullptr, *tx = nullptr;
  for (auto &p : kProfiles) {
    NimBLERemoteService *svc = gClient->getService(p.svc);
    if (!svc) continue;
    NimBLERemoteCharacteristic *n = svc->getCharacteristic(p.notify);
    NimBLERemoteCharacteristic *w = svc->getCharacteristic(p.write);
    if (n && w && (n->canNotify() || n->canIndicate()) && (w->canWrite() || w->canWriteNoResponse())) {
      rx = n;
      tx = w;
      Serial.printf("BLE: using %s profile (service %s)\n", p.label, p.svc);
      break;
    }
  }
  if (!rx || !tx) {
    Serial.println("BLE: no known profile matched, probing all services...");
    auto *services = gClient->getServices(true);
    for (auto *svc : *services) {
      auto *chars = svc->getCharacteristics(true);
      for (auto *ch : *chars) {
        if (!rx && (ch->canNotify() || ch->canIndicate())) rx = ch;
        if (!tx && (ch->canWrite() || ch->canWriteNoResponse())) tx = ch;
      }
    }
    if (rx && tx)
      Serial.printf("BLE: probed, using notify=%s write=%s\n", rx->getUUID().toString().c_str(), tx->getUUID().toString().c_str());
  }
  if (!rx || !tx) {
    Serial.println("BLE: could not find usable notify+write characteristics");
    gClient->disconnect();
    return false;
  }
  if (!rx->subscribe(rx->canNotify(), notifyThunk)) {
    Serial.println("BLE: subscribe failed");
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
