#include "core/CivBridgeEngine.h"

namespace bumblebxx {

void CivBridgeEngine::setPort(ICivPort* port) {
  port_ = port;
  parser_ = civ::FrameParser{};
  schedule_.reset();
}

void CivBridgeEngine::stop() {
  rig_.clear();
  override_.clear();
  schedule_.reset();
}

void CivBridgeEngine::update(const RigValue& value, uint8_t address) {
  rig_.setAddress(address);
  if (!value.hasFrequency) {
    rig_.clear();
    return;
  }
  if (modeName_ != value.mode) {
    modeName_ = value.mode;
    modeKnown_ = civ::modeCode(modeName_, modeCode_);
    if (!modeKnown_) modeCode_ = 0;
  }
  rig_.setFrequency(value.hz);
  rig_.setMode(modeKnown_, modeCode_);
}

void CivBridgeEngine::send(const uint8_t* data, size_t length) {
  if (length == 0) return;
  port_->write(data, length);
  ++framesSent_;
}

void CivBridgeEngine::run(const RigValue& source, uint8_t address, uint32_t intervalMs, uint32_t nowMs) {
  if (port_ == nullptr) return;
  const bool hadFrequency = rig_.hasFrequency();
  const uint32_t lastHz = rig_.frequencyHz();
  const bool lastModeKnown = rig_.modeKnown();
  const uint8_t lastMode = rig_.mode();
  update(override_.select(source), address);
  changed_ = changed_ || rig_.hasFrequency() != hadFrequency || rig_.frequencyHz() != lastHz ||
                       rig_.modeKnown() != lastModeKnown || rig_.mode() != lastMode;

  uint8_t out[2 * civ::kMaxFrame];
  uint8_t buffer[64];
  // Bounded so a busy bus cannot hold up loop().
  for (size_t total = 0, count; total < 256 && (count = port_->read(buffer, sizeof(buffer))) > 0; total += count) {
    lastByteMs_ = nowMs;
    for (size_t i = 0; i < count; ++i) {
      if (!parser_.push(buffer[i])) continue;
      const civ::Frame& request = parser_.frame();
      const size_t length = rig_.answer(request, out, sizeof(out));
      if (length == 0) continue;
      send(out, length);
      if (request.command() == civ::kReadFrequency || request.command() == civ::kReadMode) ++pollsAnswered_;
    }
  }

  // Never talk into a running frame (one-wire bus); the change is sent when it is over.
  if (parser_.receiving() && nowMs - lastByteMs_ < kCivTornFrameMs) return;
  const bool changed = changed_;
  changed_ = false;
  if (rig_.hasFrequency() && schedule_.due(changed, nowMs, intervalMs)) send(out, rig_.announce(out, sizeof(out)));
}

}  // namespace bumblebxx
