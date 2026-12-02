#include "core/FrequencyFormat.h"

#include <cstdio>

namespace bumblebee {

bool parseMHz(std::string_view text, uint32_t& hzOut) {
  uint64_t whole = 0;
  uint64_t fraction = 0;
  int fractionDigits = 0;
  bool seenDigit = false;
  bool seenDot = false;

  for (const char c : text) {
    if (c >= '0' && c <= '9') {
      seenDigit = true;
      if (!seenDot) {
        whole = whole * 10 + static_cast<uint64_t>(c - '0');
        if (whole > 4294) return false;
      } else if (fractionDigits < 6) {
        fraction = fraction * 10 + static_cast<uint64_t>(c - '0');
        ++fractionDigits;
      }
    } else if (c == '.' && !seenDot) {
      seenDot = true;
    } else {
      return false;
    }
  }
  if (!seenDigit) return false;

  while (fractionDigits < 6) {
    fraction *= 10;
    ++fractionDigits;
  }

  const uint64_t hz = whole * 1000000ULL + fraction;
  if (hz > UINT32_MAX) return false;
  hzOut = static_cast<uint32_t>(hz);
  return true;
}

std::string formatMHz(uint32_t hz) {
  char buffer[16];
  snprintf(buffer, sizeof(buffer), "%lu.%06lu", static_cast<unsigned long>(hz / 1000000UL),
           static_cast<unsigned long>(hz % 1000000UL));
  return buffer;
}

}  // namespace bumblebee
