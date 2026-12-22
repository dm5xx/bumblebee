#include "core/TciProtocol.h"

namespace bumblebxx {
namespace tci {

namespace {

char lower(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; }

bool equalsIgnoreCase(std::string_view text, std::string_view lowerCase) {
  if (text.size() != lowerCase.size()) return false;
  for (size_t i = 0; i < text.size(); ++i) {
    if (lower(text[i]) != lowerCase[i]) return false;
  }
  return true;
}

std::string_view trim(std::string_view text) {
  while (!text.empty() && static_cast<unsigned char>(text.front()) <= ' ') text.remove_prefix(1);
  while (!text.empty() && static_cast<unsigned char>(text.back()) <= ' ') text.remove_suffix(1);
  return text;
}

bool parseNumber(std::string_view text, uint64_t limit, uint64_t& out) {
  if (text.empty() || text.size() > 12) return false;
  uint64_t value = 0;
  for (const char c : text) {
    if (c < '0' || c > '9') return false;
    value = value * 10 + static_cast<uint64_t>(c - '0');
  }
  if (value > limit) return false;
  out = value;
  return true;
}

}  // namespace

bool Command::is(std::string_view lowerCaseName) const { return equalsIgnoreCase(name, lowerCaseName); }

bool Command::index(size_t arg, size_t limit, size_t& out) const {
  uint64_t value = 0;
  if (arg >= argCount || limit == 0 || !parseNumber(args[arg], limit - 1, value)) return false;
  out = static_cast<size_t>(value);
  return true;
}

bool Command::flag(size_t arg, bool& out) const {
  if (arg >= argCount) return false;
  out = args[arg] == "1" || equalsIgnoreCase(args[arg], "true");
  return true;
}

bool Command::frequency(size_t arg, uint32_t& out) const {
  uint64_t value = 0;
  if (arg >= argCount || !parseNumber(args[arg], UINT32_MAX, value) || value == 0) return false;
  out = static_cast<uint32_t>(value);
  return true;
}

bool Command::frequencyTooHigh(size_t arg) const {
  uint64_t value = 0;
  return arg < argCount && parseNumber(args[arg], UINT64_MAX, value) && value > UINT32_MAX;
}

bool nextCommand(std::string_view& text, Command& out) {
  for (;;) {
    const size_t end = text.find(';');
    if (end == std::string_view::npos) return false;
    std::string_view body = trim(text.substr(0, end));
    text.remove_prefix(end + 1);
    if (body.empty()) continue;

    out = Command();
    const size_t colon = body.find(':');
    out.name = trim(body.substr(0, colon));
    if (colon == std::string_view::npos) return true;
    std::string_view rest = body.substr(colon + 1);
    while (out.argCount < Command::kMaxArgs) {
      const size_t comma = rest.find(',');
      out.args[out.argCount++] = trim(rest.substr(0, comma));
      if (comma == std::string_view::npos) break;
      rest.remove_prefix(comma + 1);
    }
    return true;
  }
}

}  // namespace tci
}  // namespace bumblebxx
