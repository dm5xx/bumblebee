#include "core/CatBridgeEngine.h"

namespace bumblebxx {

void CatBridgeEngine::setPort(ICatPort* port) {
  port_ = port;
  parser_ = cat::MessageParser{};
  schedule_.reset();
}

void CatBridgeEngine::stop() {
  rig_.clear();
  override_.clear();
  schedule_.reset();
}

void CatBridgeEngine::update(const RigValue& value, CatModelId model) {
  if (&rig_.model() != &catModel(model)) rig_.setModel(model);
  if (!value.hasFrequency) {
    rig_.clear();
    return;
  }
  rig_.setFrequency(value.hz);
  rig_.setMode(value.mode);
}

void CatBridgeEngine::send(const char* data, size_t length) {
  if (length == 0) return;
  port_->write(reinterpret_cast<const uint8_t*>(data), length);
  ++messagesSent_;
}

void CatBridgeEngine::run(const RigValue& source, CatModelId model, uint32_t intervalMs, uint32_t nowMs) {
  if (port_ == nullptr) return;
  const CatModel* lastModel = &rig_.model();
  const bool hadFrequency = rig_.hasFrequency();
  const uint32_t lastHz = rig_.frequencyHz();
  const bool lastModeKnown = rig_.modeKnown();
  const char lastMode = rig_.modeCode();
  update(override_.select(source), model);
  const bool changed = &rig_.model() != lastModel || rig_.hasFrequency() != hadFrequency ||
                       rig_.frequencyHz() != lastHz || rig_.modeKnown() != lastModeKnown || rig_.modeCode() != lastMode;

  char out[2 * CatRigEmulator::kMaxReply];
  uint8_t buffer[64];
  // Bounded so a chatty device cannot hold up loop().
  for (size_t total = 0, count; total < 256 && (count = port_->read(buffer, sizeof(buffer))) > 0; total += count) {
    for (size_t i = 0; i < count; ++i) {
      if (!parser_.push(buffer[i])) continue;
      const size_t length = rig_.answer(parser_.text(), out, sizeof(out));
      if (length == 0) continue;
      send(out, length);
      if (out[0] != '?') ++pollsAnswered_;
    }
  }

  if (rig_.hasFrequency() && schedule_.due(changed, nowMs, intervalMs)) send(out, rig_.announce(out, sizeof(out)));
}

}  // namespace bumblebxx
