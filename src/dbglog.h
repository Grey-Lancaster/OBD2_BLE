// Small flash-backed debug log for the BLE connect path. NVS is too small and both OTA app
// slots already claim the rest of the 4 MB, so this uses the "dbglog" partition (see
// partitions.csv) directly via the esp_partition_* API: a plain append-only byte region that
// ACCUMULATES ACROSS EVERY BOOT -- it is never erased automatically, so no reboot or power
// cycle during a test session loses anything already logged. It only stops growing once the
// 64 KB partition fills (new lines still go to Serial/RAM, just not to flash), or when
// dbgLogClear() is called explicitly. Exists so a log from a test drive with no PC attached
// still survives any number of reboots/power-cycles -- it prints automatically at every boot,
// and (once WiFi is reachable) is also served at http://<host>.local/blelog.
#pragma once
#include <Arduino.h>

// Call once near the top of setup(), right after Serial.begin(): prints everything logged so
// far (all prior boots this log has accumulated), marks a new boot boundary, and keeps
// appending -- it does NOT erase anything.
void dbgLogInit();

void dbgLogf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

// Every line logged since the log was last cleared (or first flashed), across all boots.
String dbgLogAll();

// Erases the log and starts over. Only called explicitly (e.g. the /blelog/clear endpoint),
// never automatically, so a test session is never silently wiped by a reboot.
void dbgLogClear();
