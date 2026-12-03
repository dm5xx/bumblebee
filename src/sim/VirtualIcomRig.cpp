#include "sim/VirtualIcomRig.h"

#if BUMBLEBXX_SIMULATION

namespace bumblebxx {

void VirtualIcomRig::reset() {
  main = {14074000, 0x01};
  sub = {7074000, 0x00};
  antenna = 0;
  transmitting = false;
  silent = false;
  parser_ = civ::FrameParser{};
  out_.clear();
}

void VirtualIcomRig::write(const uint8_t* data, size_t length) {
  if (silent) return;
  out_.push(data, length);  // bus echo
  for (size_t i = 0; i < length; ++i) {
    if (parser_.push(data[i])) handle(parser_.frame());
  }
}

void VirtualIcomRig::reply(uint8_t to, const uint8_t* body, size_t length) {
  uint8_t frame[civ::kMaxFrame];
  out_.push(frame, civ::buildFrame(to, settings_.rigAddress, body, length, frame, sizeof(frame)));
}

void VirtualIcomRig::replyCode(uint8_t to, uint8_t code) { reply(to, &code, 1); }

void VirtualIcomRig::announceMain() {
  if (silent) return;
  uint8_t body[1 + civ::kFrequencyBytes] = {civ::kSendFrequency};
  civ::encodeFrequency(main.hz, body + 1);
  reply(civ::kBroadcast, body, sizeof(body));
  const uint8_t mode[] = {civ::kSendMode, main.mode, 0x01};
  reply(civ::kBroadcast, mode, sizeof(mode));
}

void VirtualIcomRig::handle(const civ::Frame& frame) {
  if (frame.to != settings_.rigAddress) return;
  const uint8_t to = frame.from;
  const uint8_t* b = frame.body;
  const size_t n = frame.length;
  uint8_t out[civ::kMaxBody];

  switch (b[0]) {
    case civ::kReadFrequency:
      out[0] = civ::kReadFrequency;
      civ::encodeFrequency(main.hz, out + 1);
      return reply(to, out, 1 + civ::kFrequencyBytes);
    case civ::kReadMode:
      out[0] = civ::kReadMode;
      out[1] = main.mode;
      out[2] = 0x01;
      return reply(to, out, 3);
    case 0x05:  // set frequency
      if (n >= 1 + civ::kFrequencyBytes && civ::decodeFrequency(b + 1, n - 1, main.hz)) return replyCode(to, civ::kOk);
      return replyCode(to, civ::kNg);
    case 0x06:  // set mode
      if (n >= 2 && civ::modeName(b[1]) != nullptr) {
        main.mode = b[1];
        return replyCode(to, civ::kOk);
      }
      return replyCode(to, civ::kNg);
    case civ::kSelectVfo:
      if (n == 2 && b[1] == 0xB0) {
        const Receiver swap = main;
        main = sub;
        sub = swap;
      }
      return replyCode(to, n == 2 && (b[1] == 0xB0 || b[1] == 0xD0 || b[1] == 0xD1) ? civ::kOk : civ::kNg);
    case civ::kVfoFrequency:
      if (n != 2 || b[1] > 0x01) return replyCode(to, civ::kNg);
      out[0] = civ::kVfoFrequency;
      out[1] = b[1];
      civ::encodeFrequency(b[1] == 0x01 ? sub.hz : main.hz, out + 2);
      return reply(to, out, 2 + civ::kFrequencyBytes);
    case civ::kVfoMode:
      if (n != 2 || b[1] > 0x01) return replyCode(to, civ::kNg);
      out[0] = civ::kVfoMode;
      out[1] = b[1];
      out[2] = b[1] == 0x01 ? sub.mode : main.mode;
      out[3] = 0x00;  // data mode off
      out[4] = 0x01;  // FIL1
      return reply(to, out, 5);
    case civ::kAntenna:
      if (n == 1) {
        out[0] = civ::kAntenna;
        out[1] = antenna;
        out[2] = 0x00;
        return reply(to, out, 3);
      }
      if (b[1] <= 0x01) {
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
