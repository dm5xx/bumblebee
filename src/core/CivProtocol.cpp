#include "core/CivProtocol.h"

namespace bumblebxx {
namespace civ {

namespace {

struct ModeEntry {
  uint8_t code;
  const char* name;
};

constexpr ModeEntry kModes[] = {
    {0x00, "LSB"}, {0x01, "USB"}, {0x02, "AM"},     {0x03, "CW"},  {0x04, "RTTY"},
    {0x05, "FM"},  {0x07, "CW-R"}, {0x08, "RTTY-R"}, {0x17, "DV"}, {0x22, "DD"},
};

// FlexRadio and TCI modes without an Icom name of their own.
constexpr ModeEntry kAliases[] = {
    {0x00, "DIGL"}, {0x01, "DIGU"}, {0x02, "SAM"}, {0x05, "NFM"}, {0x05, "DFM"},
    {0x03, "CWU"},  {0x07, "CWL"},
};

uint8_t bcd(uint32_t twoDigits) { return static_cast<uint8_t>(((twoDigits / 10) << 4) | (twoDigits % 10)); }

}  // namespace

bool FrameParser::push(uint8_t byte) {
  if (byte == kJammer) {
    stage_ = Stage::Idle;
    return false;
  }
  switch (stage_) {
    case Stage::Idle:
      if (byte == kPreamble) stage_ = Stage::Preamble;
      return false;
    case Stage::Preamble:
      stage_ = byte == kPreamble ? Stage::To : Stage::Idle;
      return false;
    case Stage::To:
      if (byte == kPreamble) return false;  // more than two preamble bytes
      if (byte == kEnd) {
        stage_ = Stage::Idle;
        return false;
      }
      frame_ = Frame{};
      frame_.to = byte;
      stage_ = Stage::From;
      return false;
    case Stage::From:
      if (byte == kEnd || byte == kPreamble) {
        stage_ = byte == kPreamble ? Stage::Preamble : Stage::Idle;
        return false;
      }
      frame_.from = byte;
      stage_ = Stage::Body;
      return false;
    case Stage::Body:
      if (byte == kEnd) {
        stage_ = Stage::Idle;
        return frame_.length > 0;
      }
      if (byte == kPreamble) {  // a new frame started before this one ended
        stage_ = Stage::Preamble;
        return false;
      }
      if (frame_.length >= kMaxBody) {
        stage_ = Stage::Overflow;
        return false;
      }
      frame_.body[frame_.length++] = byte;
      return false;
    case Stage::Overflow:
      if (byte == kEnd) stage_ = Stage::Idle;
      return false;
  }
  return false;
}

size_t buildFrame(uint8_t to, uint8_t from, const uint8_t* body, size_t length, uint8_t* out, size_t capacity) {
  const size_t total = length + 5;
  if (length == 0 || length > kMaxBody || total > capacity) return 0;
  out[0] = kPreamble;
  out[1] = kPreamble;
  out[2] = to;
  out[3] = from;
  for (size_t i = 0; i < length; ++i) out[4 + i] = body[i];
  out[total - 1] = kEnd;
  return total;
}

void encodeFrequency(uint32_t hz, uint8_t* out) {
  for (size_t i = 0; i < kFrequencyBytes; ++i) {
    out[i] = bcd(hz % 100);
    hz /= 100;
  }
}

bool decodeFrequency(const uint8_t* data, size_t length, uint32_t& hz) {
  if (length < kFrequencyBytes) return false;
  uint64_t value = 0;
  for (size_t i = kFrequencyBytes; i-- > 0;) {
    const uint8_t high = data[i] >> 4, low = data[i] & 0x0F;
    if (high > 9 || low > 9) return false;
    value = value * 100 + high * 10 + low;
  }
  if (value > 0xFFFFFFFFull) return false;
  hz = static_cast<uint32_t>(value);
  return true;
}

const char* modeName(uint8_t code) {
  for (const ModeEntry& mode : kModes) {
    if (mode.code == code) return mode.name;
  }
  return nullptr;
}

bool modeCode(const std::string& name, uint8_t& code) {
  for (const ModeEntry& mode : kModes) {
    if (name == mode.name) {
      code = mode.code;
      return true;
    }
  }
  for (const ModeEntry& mode : kAliases) {
    if (name == mode.name) {
      code = mode.code;
      return true;
    }
  }
  return false;
}

}  // namespace civ
}  // namespace bumblebxx
