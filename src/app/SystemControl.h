#pragma once

#include <Arduino.h>

#include "core/ISystem.h"

namespace bumblebxx {

// Reboots from loop() so pending HTTP or serial replies can still be sent.
class SystemControl : public ISystemControl {
 public:
  void scheduleReboot(uint32_t delayMs) override {
    rebootAtMs_ = millis() + delayMs;
    rebootPending_ = true;
  }

  void loop() {
    if (rebootPending_ && static_cast<int32_t>(millis() - rebootAtMs_) >= 0) {
      Serial.flush();
      ESP.restart();
    }
  }

 private:
  bool rebootPending_ = false;
  uint32_t rebootAtMs_ = 0;
};

}  // namespace bumblebxx
