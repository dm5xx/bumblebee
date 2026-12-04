#include "app/CivBridge.h"

#include <Arduino.h>

namespace bumblebxx {

const char* CivBridge::blockedReason() const {
  if (!settings_.enabled) return "off";
  if (radios_.activeId() == SourceId::Civ) return "not available while CI-V is the source";
  if (engine_.port() == nullptr) return "no CI-V interface (hardware not configured yet)";
  return "";
}

const char* CivBridge::command(const RigValue& value) {
  if (!running()) return blockedReason();
  engine_.command(value, sourceValue());
  return nullptr;
}

void CivBridge::loop() {
  if (!running()) {
    engine_.stop();
    return;
  }
  engine_.run(sourceValue(), settings_.address, settings_.intervalS * 1000UL, millis());
}

}  // namespace bumblebxx
