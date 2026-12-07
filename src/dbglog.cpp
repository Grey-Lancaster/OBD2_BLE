#include "dbglog.h"
#include <esp_partition.h>
#include <Preferences.h>
#include <stdarg.h>

static const esp_partition_t *gPart = nullptr;
static uint32_t gWriteOff = 0;  // bytes already written to the partition (across all boots)
static bool gFull = false;
static String gPrior;    // everything read back from flash at boot (prior boots' log)
static String gThisText; // lines logged this boot, appended to as dbgLogf() is called
static Preferences dbgPrefs;

// Loading the whole log into one String at boot crashed (LoadProhibited inside a memmove)
// once the log had grown close to the partition's 64 KB over a long debugging session --
// only the most recent lines are ever actually useful to read after a reboot anyway, so at
// most this much is kept in RAM; the rest stays on flash (still counted in gWriteOff) but
// is simply never loaded back.
static const uint32_t MAX_LOAD = 8192;

static void loadFromFlash() {
  gPrior = "";
  uint32_t len = dbgPrefs.getUInt("len", 0);
  if (len > gPart->size) len = 0;  // corrupt/stale pointer: don't read garbage
  uint32_t loadLen = len > MAX_LOAD ? MAX_LOAD : len;
  uint32_t loadStart = len - loadLen;
  if (loadLen > 0) {
    char *buf = (char *)malloc(loadLen + 1);
    if (buf) {
      if (esp_partition_read(gPart, loadStart, buf, loadLen) == ESP_OK) {
        buf[loadLen] = 0;
        gPrior = String(buf);
        if (loadStart > 0) {  // started mid-line: drop the truncated partial line
          int nl = gPrior.indexOf('\n');
          if (nl >= 0) gPrior = gPrior.substring(nl + 1);
          gPrior = "...(earlier log truncated)...\n" + gPrior;
        }
      }
      free(buf);
    }
  }
  gWriteOff = len;
  gFull = len >= gPart->size;
}

void dbgLogClear() {
  if (gPart) esp_partition_erase_range(gPart, 0, gPart->size);
  gWriteOff = 0;
  gFull = false;
  gPrior = "";
  gThisText = "";
  dbgPrefs.putUInt("len", 0);
  dbgPrefs.putUInt("boot", 0);
}

void dbgLogInit() {
  dbgPrefs.begin("dbglog", false);
  gPart = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, (esp_partition_subtype_t)0x40, "dbglog");
  if (!gPart) {
    Serial.println("dbglog: partition not found, logging to Serial only");
    return;
  }

  loadFromFlash();
  Serial.printf("=== BLE log so far, all prior boots (%u bytes) ===\n", (unsigned)gWriteOff);
  if (gPrior.length()) Serial.print(gPrior);
  Serial.println("=== end of prior log ===");

  uint32_t bootNum = dbgPrefs.getUInt("boot", 0) + 1;
  dbgPrefs.putUInt("boot", bootNum);
  dbgLogf("----- boot %u -----", (unsigned)bootNum);
}

void dbgLogf(const char *fmt, ...) {
  char msg[188];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(msg, sizeof(msg), fmt, ap);
  va_end(ap);

  char buf[200];
  snprintf(buf, sizeof(buf), "[%lu] %s", (unsigned long)millis(), msg);

  Serial.println(buf);
  gThisText += buf;
  gThisText += '\n';

  if (!gPart || gFull) return;
  size_t len = strlen(buf);
  if (gWriteOff + len + 1 > gPart->size) {
    gFull = true;
    Serial.println("dbglog: partition full, no longer persisting new lines (clear it via /blelog/clear)");
    return;
  }
  esp_partition_write(gPart, gWriteOff, buf, len);
  esp_partition_write(gPart, gWriteOff + len, "\n", 1);
  gWriteOff += len + 1;
  dbgPrefs.putUInt("len", gWriteOff);
}

String dbgLogAll() {
  String s;
  s.reserve(gPrior.length() + gThisText.length() + 64);
  s += gPrior;
  s += gThisText;
  return s;
}
