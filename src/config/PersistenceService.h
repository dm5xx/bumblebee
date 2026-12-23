#pragma once

#include "config/RuleRepository.h"
#include "config/Settings.h"
#include "core/ISystem.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

class ISaveScheduler {
 public:
  virtual ~ISaveScheduler() = default;
  virtual void requestSettingsSave() = 0;
  virtual void requestRulesSave() = 0;
  // Deletes all stored data and reboots with factory defaults.
  virtual void requestFactoryReset() = 0;
};

// The request that changed settings or rules was answered before the flash write, so a failed write is reported
// in the live state instead.
class ISaveStatus {
 public:
  virtual ~ISaveStatus() = default;
  // The last save of settings or rules failed: what runs now is lost at the next restart.
  virtual bool saveFailed() const = 0;
};

// Writes to flash later in loop(), so request handlers can answer before the slow flash write.
class PersistenceService : public ISaveScheduler, public ISaveStatus {
 public:
  PersistenceService(const Settings& settings, ISettingsRepository& settingsRepository, const RuleEngine& rules,
                     IRuleRepository& ruleRepository, ISystemControl& system)
      : settings_(settings),
        settingsRepository_(settingsRepository),
        rules_(rules),
        ruleRepository_(ruleRepository),
        system_(system) {}

  void requestSettingsSave() override { settingsDirty_ = true; }
  void requestRulesSave() override { rulesDirty_ = true; }
  void requestFactoryReset() override { factoryResetPending_ = true; }

  void loop();
  // A save or factory reset waits for the next loop().
  bool pending() const { return settingsDirty_ || rulesDirty_ || factoryResetPending_; }
  bool saveFailed() const override { return settingsFailed_ || rulesFailed_; }

 private:
  void factoryReset();

  const Settings& settings_;
  ISettingsRepository& settingsRepository_;
  const RuleEngine& rules_;
  IRuleRepository& ruleRepository_;
  ISystemControl& system_;
  bool settingsDirty_ = false;
  bool rulesDirty_ = false;
  bool factoryResetPending_ = false;
  bool resetDone_ = false;  // the files are deleted and the reboot is on its way: nothing is saved any more
  bool settingsFailed_ = false;
  bool rulesFailed_ = false;
};

}  // namespace bumblebxx
