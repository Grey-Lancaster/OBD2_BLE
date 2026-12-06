// Small flash-backed debug log for the BLE connect path. NVS is too small and both OTA app
// slots already claim the rest of the 4 MB, so this uses the "dbglog" partition (see
// partitions.csv) directly via the esp_partition_* API: a plain append-only byte region,
// erased and started fresh each boot. Exists so a log from a test drive with no PC attached
// still survives a reboot/power-cycle -- it prints automatically at the next boot, and (once
// WiFi is reachable) is also served at http://<host>.local/blelog.
#pragma once
#include <Arduino.h>

// Call once near the top of setup(), right after Serial.begin(): prints whatever was logged
// last boot, then erases the partition and starts this session's log.
void dbgLogInit();

void dbgLogf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

// Previous boot's log (if any) followed by this session's so far.
String dbgLogAll();
