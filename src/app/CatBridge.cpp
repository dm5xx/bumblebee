#include "app/CatBridge.h"

#include <Arduino.h>

#include "core/CatProtocol.h"

namespace bumblebxx {

void CatBridge::begin() {
  if (!settings_.enabled || radios_.activeId() == SourceId::Cat) return;
  engine_.reset(new CatBridgeEngine());
  engine_->setPort(port_);
}

void CatBridge::setPort(ICatPort* port) {
  port_ = port;
  if (engine_) engine_->setPort(port);
}

const char* CatBridge::blockedReason() const {
  if (!settings_.enabled) return "off";
  if (radios_.activeId() == SourceId::Cat) return "not available while serial CAT is the source";
  if (!engine_) return "restart pending";
  if (port_ == nullptr) return "no serial interface (hardware not configured yet)";
  return "";
}

const char* CatBridge::modeName() const {
  if (!engine_ || !engine_->rig().modeKnown()) return "";
  const char* name = cat::modeName(engine_->rig().model().modes, engine_->rig().modeCode());
  return name != nullptr ? name : "";
}

const char* CatBridge::command(const RigValue& value) {
  if (!running()) return blockedReason();
  engine_->command(value, sourceValue());
  return nullptr;
}

void CatBridge::loop() {
  if (!running()) {
    if (engine_) engine_->stop();
    return;
  }
  engine_->run(sourceValue(), settings_.model, settings_.intervalS * 1000UL, millis());
}

}  // namespace bumblebxx
