#include "sim/VirtualPa.h"

#if BUMBLEBXX_SIMULATION

#include <cstring>

namespace bumblebxx {

void VirtualPa::reset() {
  parser_ = civ::FrameParser{};
  line_.reset();
  hz_ = 0;
  mode_ = 0xFF;
  heard_ = false;
  lost_ = true;
  pollsSent_ = pollsAnswered_ = 0;
}

void VirtualPa::write(const uint8_t* data, size_t length) {
  uint8_t bytes[64];
  for (size_t done = 0; done < length;) {
    const size_t part = length - done < sizeof(bytes) ? length - done : sizeof(bytes);
    memcpy(bytes, data + done, part);
    done += part;
    const size_t arrived = line_.hostWrite(bytes, part);
    if (line_.fault() == SimFault::Standby) continue;
    for (size_t i = 0; i < arrived; ++i) {
      if (parser_.push(bytes[i])) handle(parser_.frame());
    }
  }
}

void VirtualPa::handle(const civ::Frame& frame) {
  // WrongAddress: the PA is set to another rig address than the bridge uses.
  if (frame.from != address_ || line_.fault() == SimFault::WrongAddress) return;
  if (frame.to != civ::kBroadcast && frame.to != kAddress) return;
  const uint8_t command = frame.command();
  if (command == civ::kSendFrequency || command == civ::kReadFrequency) {
    uint32_t hz = 0;
    if (!civ::decodeFrequency(frame.body + 1, frame.length - 1, hz)) return;
    hz_ = hz;
  } else if ((command == civ::kSendMode || command == civ::kReadMode) && frame.length >= 2) {
    mode_ = frame.body[1];
  } else {
    return;
  }
  heard_ = true;
  if (frame.to == kAddress) ++pollsAnswered_;
}

void VirtualPa::loop(uint32_t nowMs) {
  if (heard_) {
    heard_ = false;
    lost_ = false;
    lastHeardMs_ = nowMs;
  } else if (!lost_ && nowMs - lastHeardMs_ >= kLostMs) {
    lost_ = true;
  }
  if (nowMs - lastPollMs_ < kPollIntervalMs) return;
  lastPollMs_ = nowMs;
  if (line_.fault() == SimFault::Standby) return;
  const uint8_t body[] = {pollMode_ ? civ::kReadMode : civ::kReadFrequency};
  pollMode_ = !pollMode_;
  ++pollsSent_;
  const uint8_t target =
      line_.fault() != SimFault::WrongAddress ? address_ : static_cast<uint8_t>(address_ == 0x01 ? 0x02 : address_ - 1);
  uint8_t frame[civ::kMaxFrame];
  // The PA's request also travels over the bus to the bridge.
  line_.deviceWrite(frame, civ::buildFrame(target, kAddress, body, sizeof(body), frame, sizeof(frame)));
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
