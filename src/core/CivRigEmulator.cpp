#include "core/CivRigEmulator.h"

namespace bumblebxx {

namespace {

// Filter byte in mode replies: FIL1.
constexpr uint8_t kFilter1 = 0x01;

}  // namespace

size_t CivRigEmulator::frequencyBody(uint8_t command, uint8_t* body) const {
  body[0] = command;
  civ::encodeFrequency(hz_, body + 1);
  return 1 + civ::kFrequencyBytes;
}

size_t CivRigEmulator::announce(uint8_t* out, size_t capacity) const {
  if (!hasFrequency_) return 0;
  uint8_t body[1 + civ::kFrequencyBytes];
  size_t length = civ::buildFrame(civ::kBroadcast, address_, body, frequencyBody(civ::kSendFrequency, body), out, capacity);
  if (length == 0 || !modeKnown_) return length;
  const uint8_t mode[] = {civ::kSendMode, mode_, kFilter1};
  const size_t more = civ::buildFrame(civ::kBroadcast, address_, mode, sizeof(mode), out + length, capacity - length);
  return more == 0 ? length : length + more;
}

size_t CivRigEmulator::answer(const civ::Frame& request, uint8_t* out, size_t capacity) const {
  if (request.to != address_ || request.from == address_ || request.length == 0) return 0;
  const uint8_t command = request.command();
  // Data in a reply or OK/NG from another device is not a request.
  if (command == civ::kOk || command == civ::kNg) return 0;

  if (command == civ::kReadFrequency && request.length == 1 && hasFrequency_) {
    uint8_t body[1 + civ::kFrequencyBytes];
    return civ::buildFrame(request.from, address_, body, frequencyBody(civ::kReadFrequency, body), out, capacity);
  }
  if (command == civ::kReadMode && request.length == 1 && modeKnown_) {
    const uint8_t body[] = {civ::kReadMode, mode_, kFilter1};
    return civ::buildFrame(request.from, address_, body, sizeof(body), out, capacity);
  }
  const uint8_t ng[] = {civ::kNg};
  return civ::buildFrame(request.from, address_, ng, sizeof(ng), out, capacity);
}

}  // namespace bumblebxx
