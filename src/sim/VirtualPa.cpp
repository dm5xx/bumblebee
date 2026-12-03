#include "sim/VirtualPa.h"

#if BUMBLEBXX_SIMULATION

#include "util/Log.h"

namespace bumblebxx {

void VirtualPa::reset() {
  parser_ = civ::FrameParser{};
  out_.clear();
  hz_ = 0;
  mode_ = 0xFF;
}

void VirtualPa::write(const uint8_t* data, size_t length) {
  out_.push(data, length);  // bus echo
  for (size_t i = 0; i < length; ++i) {
    if (parser_.push(data[i])) handle(parser_.frame());
  }
}

void VirtualPa::handle(const civ::Frame& frame) {
  if (frame.from != settings_.address) return;
  if (frame.to != civ::kBroadcast && frame.to != kAddress) return;
  const uint8_t command = frame.command();
  if (command == civ::kSendFrequency || command == civ::kReadFrequency) {
    uint32_t hz = 0;
    if (!civ::decodeFrequency(frame.body + 1, frame.length - 1, hz) || hz == hz_) return;
    hz_ = hz;
    BB_LOG("Sim PA: %lu Hz (%s)", static_cast<unsigned long>(hz),
           command == civ::kSendFrequency ? "transceive" : "poll answer");
  } else if ((command == civ::kSendMode || command == civ::kReadMode) && frame.length >= 2 && frame.body[1] != mode_) {
    mode_ = frame.body[1];
    const char* name = civ::modeName(mode_);
    BB_LOG("Sim PA: mode %s", name != nullptr ? name : "?");
  }
}

void VirtualPa::loop(uint32_t nowMs) {
  if (nowMs - lastPollMs_ < kPollIntervalMs) return;
  lastPollMs_ = nowMs;
  const uint8_t body[] = {pollMode_ ? civ::kReadMode : civ::kReadFrequency};
  pollMode_ = !pollMode_;
  uint8_t frame[civ::kMaxFrame];
  // The PA's request also travels over the bus to the bridge.
  out_.push(frame, civ::buildFrame(settings_.address, kAddress, body, sizeof(body), frame, sizeof(frame)));
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
