#include "app/CivBridge.h"

#include <Arduino.h>

namespace bumblebxx {

void CivBridge::setPort(ICivPort* port) {
  port_ = port;
  parser_ = civ::FrameParser{};
  announced_ = false;
}

const char* CivBridge::blockedReason() const {
  if (!settings_.enabled) return "off";
  if (radios_.activeId() == SourceId::Civ) return "not available while CI-V is the source";
  if (port_ == nullptr) return "no CI-V interface (hardware not configured yet)";
  return "";
}

void CivBridge::updateRig() {
  rig_.setAddress(settings_.address);
  const RadioState& state = radios_.active().state();
  const SliceState* tx = nullptr;
  if (state.connected()) {
    for (const SliceState& slice : state.slices) {
      if (slice.open && slice.tx && slice.hasFrequency) {
        tx = &slice;
        break;
      }
    }
  }
  if (tx == nullptr) {
    rig_.clear();
    return;
  }
  if (tx->mode != modeName_) {
    modeName_ = tx->mode;
    modeKnown_ = civ::modeCode(modeName_, modeCode_);
    if (!modeKnown_) modeCode_ = 0;
  }
  rig_.setFrequency(tx->frequencyHz);
  rig_.setMode(modeKnown_, modeCode_);
}

void CivBridge::send(const uint8_t* data, size_t length) {
  if (length == 0) return;
  port_->write(data, length);
  ++framesSent_;
}

void CivBridge::loop() {
  if (!running()) {
    rig_.clear();
    announced_ = false;
    return;
  }

  const bool hadFrequency = rig_.hasFrequency();
  const uint32_t lastHz = rig_.frequencyHz();
  const bool lastModeKnown = rig_.modeKnown();
  const uint8_t lastMode = rig_.mode();
  updateRig();
  const bool changed = rig_.hasFrequency() != hadFrequency || rig_.frequencyHz() != lastHz ||
                       rig_.modeKnown() != lastModeKnown || rig_.mode() != lastMode;

  uint8_t out[2 * civ::kMaxFrame];
  uint8_t buffer[64];
  // Bounded so a busy bus cannot hold up loop().
  for (size_t total = 0, count; total < 256 && (count = port_->read(buffer, sizeof(buffer))) > 0; total += count) {
    for (size_t i = 0; i < count; ++i) {
      if (!parser_.push(buffer[i])) continue;
      const civ::Frame& request = parser_.frame();
      const size_t length = rig_.answer(request, out, sizeof(out));
      if (length == 0) continue;
      send(out, length);
      if (request.command() == civ::kReadFrequency || request.command() == civ::kReadMode) ++pollsAnswered_;
    }
  }

  const uint32_t now = millis();
  if (!rig_.hasFrequency()) return;
  if (changed || !announced_ || now - lastAnnounceMs_ >= settings_.intervalS * 1000UL) {
    send(out, rig_.announce(out, sizeof(out)));
    lastAnnounceMs_ = now;
    announced_ = true;
  }
}

}  // namespace bumblebxx
