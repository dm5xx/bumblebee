#include "config/PersistenceService.h"

#include <LittleFS.h>

#include "util/Log.h"

namespace bumblebxx {

void PersistenceService::loop() {
  // Between the factory reset and its reboot (500 ms) a learned logger station or a POST would write the old
  // settings back, login included.
  if (resetDone_) return;
  if (factoryResetPending_) {
    factoryResetPending_ = false;
    settingsDirty_ = rulesDirty_ = false;
    factoryReset();
    return;
  }
  if (settingsDirty_) {
    settingsDirty_ = false;
    settingsFailed_ = !settingsRepository_.save(settings_);
    if (!settingsFailed_) {
      BB_LOG("Settings saved");
    } else {
      BB_LOG("Saving settings failed");
    }
  }
  if (rulesDirty_) {
    rulesDirty_ = false;
    rulesFailed_ = !ruleRepository_.save(rules_.rules(), rules_.placeholders());
    if (!rulesFailed_) {
      BB_LOG("%u rules, %u placeholders saved", static_cast<unsigned>(rules_.rules().size()),
             static_cast<unsigned>(rules_.placeholders().size()));
    } else {
      BB_LOG("Saving rules failed");
    }
  }
}

void PersistenceService::factoryReset() {
  BB_LOG("Factory reset: deleting all stored data");
  // Removing while iterating can skip entries, so restart the listing after each delete.
  for (int guard = 0; guard < 32; ++guard) {
    File root = LittleFS.open("/");
    if (!root) break;
    String path;
    for (File entry = root.openNextFile(); entry; entry = root.openNextFile()) {
      if (entry.isDirectory()) continue;
      path = entry.path();
      break;
    }
    root.close();
    if (path.isEmpty() || !LittleFS.remove(path)) break;
  }
  resetDone_ = true;
  system_.scheduleReboot(500);
}

}  // namespace bumblebxx
