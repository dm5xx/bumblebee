#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace bumblebxx {
namespace civ {

// Icom CI-V framing and data formats (.claude/context/knowledge/civ.md):
// FE FE <to> <from> <command> [sub command] [data] FD.
constexpr uint8_t kPreamble = 0xFE;
constexpr uint8_t kEnd = 0xFD;
constexpr uint8_t kOk = 0xFB;
constexpr uint8_t kNg = 0xFA;
constexpr uint8_t kJammer = 0xFC;
constexpr uint8_t kBroadcast = 0x00;
constexpr uint8_t kDefaultController = 0xE0;
// IC-7300; used as default rig address and as the address the bridge answers on.
constexpr uint8_t kDefaultRig = 0x94;

constexpr uint8_t kSendFrequency = 0x00;  // transceive, no reply
constexpr uint8_t kSendMode = 0x01;       // transceive, no reply
constexpr uint8_t kReadFrequency = 0x03;
constexpr uint8_t kReadMode = 0x04;
constexpr uint8_t kSelectVfo = 0x07;      // D0 main band, D1 sub band, B0 exchange (IC-9700, IC-7610)
constexpr uint8_t kMainSubSelection = 0xD2;  // sub command of 07: read main(00)/sub selection (IC-7610, IC-785x)
constexpr uint8_t kAntenna = 0x12;        // 00..03 = ANT1..ANT4 (IC-7610, IC-7800)
constexpr uint8_t kTransceiverStatus = 0x1C;  // sub 00: 00 receive, 01 transmit (IC-9700)
constexpr uint8_t kVfoFrequency = 0x25;   // sub 00 selected, 01 unselected VFO (IC-9700)
constexpr uint8_t kVfoMode = 0x26;        // sub 00 selected, 01 unselected VFO (IC-9700)

constexpr size_t kFrequencyBytes = 5;
// Longest frame body (command .. last data byte) this firmware sends or accepts.
constexpr size_t kMaxBody = 16;
constexpr size_t kMaxFrame = kMaxBody + 5;

struct Frame {
  uint8_t to = 0;
  uint8_t from = 0;
  // Command, sub command and data.
  uint8_t body[kMaxBody] = {};
  uint8_t length = 0;

  uint8_t command() const { return length > 0 ? body[0] : 0; }
};

// Splits a byte stream into frames. Bytes outside a frame, jammer codes and frames longer than
// kMaxBody are dropped.
class FrameParser {
 public:
  // True when byte completed a frame; read it with frame() before the next push().
  bool push(uint8_t byte);
  const Frame& frame() const { return frame_; }
  // A frame has begun and its end has not arrived: the bus is in use.
  bool receiving() const { return stage_ != Stage::Idle; }

 private:
  enum class Stage { Idle, Preamble, To, From, Body, Overflow };
  Stage stage_ = Stage::Idle;
  Frame frame_;
};

// Writes FE FE to from body FD into out; returns the frame length or 0 when it does not fit.
size_t buildFrame(uint8_t to, uint8_t from, const uint8_t* body, size_t length, uint8_t* out, size_t capacity);

// 5 bytes BCD, least significant pair first: b1 = 10 Hz|1 Hz ... b5 = 1 GHz|100 MHz.
void encodeFrequency(uint32_t hz, uint8_t* out);
bool decodeFrequency(const uint8_t* data, size_t length, uint32_t& hz);

// Icom mode code (00 LSB, 01 USB, 02 AM, 03 CW, 04 RTTY, 05 FM, 07 CW-R, 08 RTTY-R, 0x17 DV,
// 0x22 DD) to text; nullptr for unknown codes.
const char* modeName(uint8_t code);
// Mode name as reported by a source (Icom names and FlexRadio names such as DIGU or SAM) to the
// Icom code; false when there is no matching Icom mode.
bool modeCode(const std::string& name, uint8_t& code);

}  // namespace civ
}  // namespace bumblebxx
