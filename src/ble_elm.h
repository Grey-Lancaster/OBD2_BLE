// Minimal NimBLE-based transport so ELMduino (which only needs an Arduino
// Stream) can talk to a BLE ELM327-style OBD adapter instead of a Classic
// Bluetooth SPP one. Vendors don't agree on one GATT profile for these
// clones, so bleConnect() tries a short list of known/reported profiles
// (see ble_elm.cpp) and, if none match, falls back to probing every service
// for a notifying and a writable characteristic.
#pragma once
#include <Arduino.h>
#include <NimBLEDevice.h>

class BleElmStream : public Stream {
 public:
  int available() override;
  int read() override;
  int peek() override;
  void flush() override;
  size_t write(uint8_t b) override;
  size_t write(const uint8_t *buf, size_t len) override;

  // Fed from the BLE notify callback (a different task) with bytes from the adapter.
  void onNotify(const uint8_t *data, size_t len);
  void setTx(NimBLERemoteCharacteristic *tx) { tx_ = tx; }
  void reset();

 private:
  void flushTx();
  NimBLERemoteCharacteristic *tx_ = nullptr;

  static const size_t kRxSize = 1024;
  uint8_t rx_[kRxSize];
  volatile size_t rxHead_ = 0, rxTail_ = 0;  // ring buffer: onNotify() writes, read()/peek() drain
  portMUX_TYPE lock_ = portMUX_INITIALIZER_UNLOCKED;

  // One ELM327 command/response line is always short; buffer a whole write()
  // call (flushed on '\r') into one BLE write instead of one per byte.
  uint8_t txBuf_[64];
  size_t txLen_ = 0;
};

// Pass this to elm.begin(bleStream, ...) in place of a BluetoothSerial instance.
extern BleElmStream bleStream;

void bleInit(const char *localName);

// Scans for `seconds`, calling cb(name, mac, addrType, rssi) for every advertisement seen.
// addrType is the BLE_ADDR_* the device advertised with (public/random/etc) -- pass it back
// into bleConnect() unchanged; guessing it wrong is a silent-timeout connect failure. Blocking.
typedef void (*BleDeviceFoundCb)(const char *name, const uint8_t mac[6], uint8_t addrType, int rssi);
void bleScan(uint32_t seconds, BleDeviceFoundCb cb);

bool bleConnect(const uint8_t mac[6], uint8_t addrType);
bool bleConnected();
void bleDisconnect();
void bleEnd();  // release the BLE stack's memory for good (WiFi "home mode")
