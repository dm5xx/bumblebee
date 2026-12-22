#include "sim/VirtualIcomRig.h"

#if BUMBLEBXX_SIMULATION

#include <cstring>

namespace bumblebxx {

void VirtualIcomRig::reset() {
  main = {14074000, 0x01};
  sub = {7074000, 0x00};
  subSelected = false;
  antenna = 0;
  transmitting = false;
  silent = false;
  parser_ = civ::FrameParser{};
  line_.reset();
}

void VirtualIcomRig::write(const uint8_t* data, size_t length) {
  if (silent) return;
  uint8_t bytes[64];
  for (size_t done = 0; done < length;) {
    const size_t part = length - done < sizeof(bytes) ? length - done : sizeof(bytes);
    memcpy(bytes, data + done, part);
    done += part;
    const size_t arrived = line_.hostWrite(bytes, part);
    for (size_t i = 0; i < arrived; ++i) {
      if (parser_.push(bytes[i])) handle(parser_.frame());
    }
  }
}

uint8_t VirtualIcomRig::ownAddress() const {
  if (line_.fault() != SimFault::WrongAddress) return address_;
  return address_ == 0x01 ? 0x02 : static_cast<uint8_t>(address_ - 1);
}

void VirtualIcomRig::loop(uint32_t nowMs) {
  if (line_.fault() != SimFault::Busy || nowMs - lastDialMs_ < dialPauseMs_) return;
  lastDialMs_ = nowMs;
  dialRandom_ = dialRandom_ * 1103515245u + 12345u;
  dialPauseMs_ = kDialStepMs + (dialRandom_ >> 26);
  // 10 Hz up and down within 1 kHz, so the band stays the scenario's.
  Receiver& rx = selected();
  rx.hz = rx.hz % 1000 >= 990 ? rx.hz - 990 : rx.hz + 10;
  sendFrequency();
}

void VirtualIcomRig::reply(uint8_t to, const uint8_t* body, size_t length) {
  if (silent || line_.fault() == SimFault::Standby) return;
  uint8_t frame[civ::kMaxFrame];
  line_.deviceWrite(frame, civ::buildFrame(to, ownAddress(), body, length, frame, sizeof(frame)));
}

void VirtualIcomRig::replyCode(uint8_t to, uint8_t code) { reply(to, &code, 1); }

void VirtualIcomRig::sendFrequency() {
  uint8_t body[1 + civ::kFrequencyBytes] = {civ::kSendFrequency};
  civ::encodeFrequency(selected().hz, body + 1);
  reply(civ::kBroadcast, body, sizeof(body));
}

void VirtualIcomRig::announceMain() {
  sendFrequency();
  const uint8_t mode[] = {civ::kSendMode, selected().mode, 0x01};
  reply(civ::kBroadcast, mode, sizeof(mode));
}

void VirtualIcomRig::handle(const civ::Frame& frame) {
  if (frame.to != ownAddress()) return;
  const CivModel& model = civModel(model_);
  const uint8_t to = frame.from;
  const uint8_t* b = frame.body;
  const size_t n = frame.length;
  uint8_t out[civ::kMaxBody];
  const bool basic = b[0] == civ::kReadFrequency || b[0] == civ::kReadMode;
  if (line_.fault() == SimFault::Limited && !basic) return replyCode(to, civ::kNg);

  switch (b[0]) {
    case civ::kReadFrequency:
      out[0] = civ::kReadFrequency;
      civ::encodeFrequency(selected().hz, out + 1);
      return reply(to, out, 1 + civ::kFrequencyBytes);
    case civ::kReadMode:
      out[0] = civ::kReadMode;
      out[1] = selected().mode;
      out[2] = 0x01;
      return reply(to, out, 3);
    case 0x05:  // set frequency
      if (n >= 1 + civ::kFrequencyBytes && civ::decodeFrequency(b + 1, n - 1, selected().hz)) return replyCode(to, civ::kOk);
      return replyCode(to, civ::kNg);
    case 0x06:  // set mode
      if (n >= 2 && civ::modeName(b[1]) != nullptr) {
        selected().mode = b[1];
        return replyCode(to, civ::kOk);
      }
      return replyCode(to, civ::kNg);
    case civ::kSelectVfo:
      if (!model.mainSub || n != 2) return replyCode(to, civ::kNg);
      switch (b[1]) {
        case civ::kMainSubSelection:
          out[0] = civ::kSelectVfo;
          out[1] = civ::kMainSubSelection;
          out[2] = subSelected ? 0x01 : 0x00;
          return reply(to, out, 3);
        case 0xD0:
        case 0xD1:
          subSelected = b[1] == 0xD1;
          return replyCode(to, civ::kOk);
        case 0xB0: {
          const Receiver swap = main;
          main = sub;
          sub = swap;
          return replyCode(to, civ::kOk);
        }
        default:
          return replyCode(to, civ::kNg);
      }
    case civ::kVfoFrequency:
      if (n != 2 || b[1] > 0x01) return replyCode(to, civ::kNg);
      out[0] = civ::kVfoFrequency;
      out[1] = b[1];
      civ::encodeFrequency(b[1] == 0x01 ? other().hz : selected().hz, out + 2);
      return reply(to, out, 2 + civ::kFrequencyBytes);
    case civ::kVfoMode:
      if (n != 2 || b[1] > 0x01) return replyCode(to, civ::kNg);
      out[0] = civ::kVfoMode;
      out[1] = b[1];
      out[2] = b[1] == 0x01 ? other().mode : selected().mode;
      out[3] = 0x00;  // data mode off
      out[4] = 0x01;  // FIL1
      return reply(to, out, 5);
    case civ::kAntenna:
      if (model.antennas == 0) return replyCode(to, civ::kNg);
      if (n == 1) {
        out[0] = civ::kAntenna;
        out[1] = antenna;
        out[2] = 0x00;
        return reply(to, out, 3);
      }
      if (b[1] < model.antennas) {
        antenna = b[1];
        return replyCode(to, civ::kOk);
      }
      return replyCode(to, civ::kNg);
    case civ::kTransceiverStatus:
      if (n == 2 && b[1] == 0x00) {
        out[0] = civ::kTransceiverStatus;
        out[1] = 0x00;
        out[2] = transmitting ? 0x01 : 0x00;
        return reply(to, out, 3);
      }
      return replyCode(to, civ::kNg);
    default:
      return replyCode(to, civ::kNg);
  }
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
