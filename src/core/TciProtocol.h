#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace bumblebxx {
namespace tci {

// Expert Electronics TCI (github.com/ExpertSDR3/TCI, version 2.1): WebSocket text messages with one or more commands
// "name:arg1,arg2;". Names and logical arguments ignore the case. Nothing is copied: a Command points into the message.
struct Command {
  // The commands used here have at most 3 arguments; further ones are dropped.
  static constexpr size_t kMaxArgs = 4;

  std::string_view name;
  std::string_view args[kMaxArgs];
  size_t argCount = 0;

  bool is(std::string_view lowerCaseName) const;
  // The argument as index below limit; false when missing, not a number or too large.
  bool index(size_t arg, size_t limit, size_t& out) const;
  // Logical argument: "true" or "1" in any case is true, any other text false; returns false when it is missing.
  bool flag(size_t arg, bool& out) const;
  // Whole Hz above 0 that fit into 32 bits (transverter readings above 4.29 GHz are refused, not cut off).
  bool frequency(size_t arg, uint32_t& out) const;
  // A valid number of Hz that frequency() refuses because it does not fit.
  bool frequencyTooHigh(size_t arg) const;
};

// Takes the next complete command off the front of text; false when there is none left. Text after the last ';'
// is no command.
bool nextCommand(std::string_view& text, Command& out);

}  // namespace tci
}  // namespace bumblebxx
