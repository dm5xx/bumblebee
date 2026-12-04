#include "app/CatBridge.h"

#include <Arduino.h>

namespace bumblebxx {

const char* CatBridge::blockedReason() const {
  if (!settings_.enabled) return "off";
  if (radios_.activeId() == SourceId::Cat) return "not available while serial CAT is the source";
  if (engine_.port() == nullptr) return "no serial interface (hardware not configured yet)";
  return "";
}

const char* CatBridge::command(const RigValue& value) {
  if (!running()) return blockedReason();
  engine_.command(value, sourceValue());
  return nullptr;
}

void CatBridge::loop() {
  if (!running()) {
    engine_.stop();
    return;
  }
  engine_.run(sourceValue(), settings_.model, settings_.intervalS * 1000UL, millis());
}

}  // namespace bumblebxx
