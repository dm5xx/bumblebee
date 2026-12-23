#pragma once

#include <Arduino.h>

#include "app/FirmwareValidation.h"
#include "core/ISystem.h"

namespace bumblebxx {

// Reboots from loop() so pending HTTP or serial replies can still be sent.
class SystemControl : public ISystemControl {
 public:
  void scheduleReboot(uint32_t delayMs) override {
    rebootAtMs_ = millis() + delayMs;
    rebootPending_ = true;
  }

  // The firmware trial decides whether a restart asked for over the web is taken (web/TrialGuard.h).
  void setTrial(const FirmwareValidation* trial) { trial_ = trial; }
  bool rebootAllowed() const override { return trial_ == nullptr || !trial_->restartRollsBack(); }

  void loop() {
    if (rebootPending_ && static_cast<int32_t>(millis() - rebootAtMs_) >= 0) {
      Serial.flush();
      ESP.restart();
    }
  }

 private:
  const FirmwareValidation* trial_ = nullptr;
  bool rebootPending_ = false;
  uint32_t rebootAtMs_ = 0;
};

}  // namespace bumblebxx
