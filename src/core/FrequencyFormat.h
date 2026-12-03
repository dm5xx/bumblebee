#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace bumblebxx {

// Parses a decimal MHz string such as "14.074000" into Hz without floating point.
// Digits beyond the 6th decimal place are truncated.
bool parseMHz(std::string_view text, uint32_t& hzOut);

// Formats Hz as MHz with six decimals, e.g. 14074000 -> "14.074000".
std::string formatMHz(uint32_t hz);

}  // namespace bumblebxx
