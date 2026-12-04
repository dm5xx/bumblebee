#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "core/CatModels.h"

namespace bumblebxx {
namespace cat {

// Longest message kept (a Kenwood IF answer is 37 characters + ';'); longer ones are dropped.
constexpr size_t kMaxMessage = 48;

// Collects one ASCII CAT message up to its ';' (CR/LF and other control characters are ignored).
class MessageParser {
 public:
  // True when c completed a message; text() is valid until the next push().
  bool push(uint8_t c);
  std::string_view text() const { return {buffer_, completeLength_}; }

 private:
  char buffer_[kMaxMessage + 1] = {};
  size_t length_ = 0;
  size_t completeLength_ = 0;
  bool overflow_ = false;
};

// Mode name for a one-character code of the model's table, nullptr when the code is unknown.
const char* modeName(CatModeTable table, char code);
// Code for a mode name as reported by a source (Flex, CI-V or CAT names); false when the table has no such mode.
bool modeCode(CatModeTable table, std::string_view name, char& code);

// Frequency digits of the family: 11 (Kenwood, Elecraft), 9 (Yaesu).
uint8_t frequencyDigits(CatFamily family);
// Reads count decimal digits; false on anything else.
bool parseDigits(std::string_view text, size_t count, uint32_t& out);
// "FA" + hz in digits + ';' into out; returns the length (0 when it does not fit or hz has too many digits).
size_t formatFrequency(char* out, size_t capacity, const char* command, uint32_t hz, uint8_t digits);
// IF answer of the model on VFO A, simplex, no RIT/XIT, memory/tone fields 0; mode = the model's code ('0' = none).
// Kenwood/Elecraft carry transmit at [28] and the mode at [29]; Yaesu (27 characters) has no transmit field.
size_t formatInfo(char* out, size_t capacity, const CatModel& model, uint32_t hz, char mode, bool transmitting);
// Antenna answer of the model for antenna index (0 = ANT1), 0 when the model reports none. Formats from the command
// references: TS-480/Elecraft "ANn;" (n = 1..), TS-590S/SG "AN" P1 (0 = ANT1, 1 = ANT2) P2 P3, TS-890S "AN" P1 (1..)
// P2 P3 P4, TS-990S "AN0" P1 (0 = Main) P2 (1..4) P3 P4, FTDX101 "AN" P1 (0 = Main) P2 (1..3) P4 (0).
size_t formatAntenna(char* out, size_t capacity, const CatModel& model, uint8_t index);
// Antenna index (0 = ANT1) from an "AN..." answer of the model; -1 when it is not one or out of range.
int8_t parseAntenna(const CatModel& model, std::string_view message);

}  // namespace cat
}  // namespace bumblebxx
