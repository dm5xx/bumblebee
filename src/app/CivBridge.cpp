#include "app/CivBridge.h"

#include <Arduino.h>

#include "core/CivProtocol.h"

namespace bumblebxx {

void CivBridge::begin() {
  if (!settings_.enabled || radios_.activeId() == SourceId::Civ) return;
  engine_.reset(new CivBridgeEngine());
  engine_->setPort(port_);
}

void CivBridge::setPort(ICivPort* port) {
  port_ = port;
  if (engine_) engine_->setPort(port);
}

const char* CivBridge::blockedReason() const {
  if (!settings_.enabled) return "off";
  if (radios_.activeId() == SourceId::Civ) return "not available while CI-V is the source";
  if (!engine_) return "restart pending";
  if (port_ == nullptr) return "no CI-V interface (hardware not configured yet)";
  return "";
}

const char* CivBridge::modeName() const {
  if (!engine_ || !engine_->rig().modeKnown()) return "";
  const char* name = civ::modeName(engine_->rig().mode());
  return name != nullptr ? name : "";
}

const char* CivBridge::command(const RigValue& value) {
  if (!running()) return blockedReason();
  engine_->command(value, sourceValue());
  return nullptr;
}

void CivBridge::loop() {
  if (!running()) {
    if (engine_) engine_->stop();
    return;
  }
  engine_->run(sourceValue(), settings_.address, settings_.intervalS * 1000UL, millis());
}

}  // namespace bumblebxx
