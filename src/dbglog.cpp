#include "dbglog.h"
#include <esp_partition.h>
#include <Preferences.h>
#include <stdarg.h>

static const esp_partition_t *gPart = nullptr;
static uint32_t gWriteOff = 0;
static bool gFull = false;
static String gPrevText;  // previous boot's log, read once in dbgLogInit()
static String gThisText;  // this boot's log, appended to as dbgLogf() is called
static Preferences dbgPrefs;

void dbgLogInit() {
  dbgPrefs.begin("dbglog", false);
  gPart = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, (esp_partition_subtype_t)0x40, "dbglog");
  if (!gPart) {
    Serial.println("dbglog: partition not found, logging to Serial only");
    return;
  }

  uint32_t prevLen = dbgPrefs.getUInt("len", 0);
  if (prevLen > gPart->size) prevLen = 0;  // corrupt/stale pointer: don't read garbage
  if (prevLen > 0) {
    char *buf = (char *)malloc(prevLen + 1);
    if (buf) {
      if (esp_partition_read(gPart, 0, buf, prevLen) == ESP_OK) {
        buf[prevLen] = 0;
        gPrevText = String(buf);
      }
      free(buf);
    }
  }
  Serial.printf("=== BLE log from previous boot (%u bytes) ===\n", (unsigned)prevLen);
  if (gPrevText.length()) Serial.print(gPrevText);
  Serial.println("=== end of previous log ===");

  esp_partition_erase_range(gPart, 0, gPart->size);
  gWriteOff = 0;
  gFull = false;
  dbgPrefs.putUInt("len", 0);
}

void dbgLogf(const char *fmt, ...) {
  char buf[200];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);

  Serial.println(buf);
  gThisText += buf;
  gThisText += '\n';

  if (!gPart || gFull) return;
  size_t len = strlen(buf);
  if (gWriteOff + len + 1 > gPart->size) {
    gFull = true;
    Serial.println("dbglog: partition full, no longer persisting new lines this session");
    return;
  }
  esp_partition_write(gPart, gWriteOff, buf, len);
  esp_partition_write(gPart, gWriteOff + len, "\n", 1);
  gWriteOff += len + 1;
  dbgPrefs.putUInt("len", gWriteOff);
}

String dbgLogAll() {
  String s;
  s.reserve(gPrevText.length() + gThisText.length() + 64);
  if (gPrevText.length()) {
    s += F("=== previous boot ===\n");
    s += gPrevText;
    s += '\n';
  }
  s += F("=== this session ===\n");
  s += gThisText;
  return s;
}
