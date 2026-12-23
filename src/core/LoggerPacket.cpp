#include "core/LoggerPacket.h"

namespace bumblebxx {

namespace {

char lower(char c) { return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c; }

// Position of needle in text, comparing letters case-insensitively; npos if not found.
size_t findNoCase(std::string_view text, std::string_view needle, size_t from = 0) {
  if (needle.size() > text.size()) return std::string_view::npos;
  for (size_t i = from; i + needle.size() <= text.size(); ++i) {
    size_t k = 0;
    while (k < needle.size() && lower(text[i + k]) == lower(needle[k])) ++k;
    if (k == needle.size()) return i;
  }
  return std::string_view::npos;
}

std::string_view trim(std::string_view text) {
  while (!text.empty() && (text.front() == ' ' || text.front() == '\t' || text.front() == '\r' || text.front() == '\n')) {
    text.remove_prefix(1);
  }
  while (!text.empty() && (text.back() == ' ' || text.back() == '\t' || text.back() == '\r' || text.back() == '\n')) {
    text.remove_suffix(1);
  }
  return text;
}

// The text between <name> and </name>, or false when the element is missing.
bool element(std::string_view body, std::string_view name, std::string_view& value) {
  char open[32];
  char close[33];
  if (name.size() + 3 > sizeof(open)) return false;
  open[0] = '<';
  close[0] = '<';
  close[1] = '/';
  for (size_t i = 0; i < name.size(); ++i) {
    open[1 + i] = name[i];
    close[2 + i] = name[i];
  }
  open[1 + name.size()] = '>';
  close[2 + name.size()] = '>';
  const std::string_view openTag(open, name.size() + 2);
  const std::string_view closeTag(close, name.size() + 3);
  const size_t start = findNoCase(body, openTag);
  if (start == std::string_view::npos) return false;
  const size_t from = start + openTag.size();
  const size_t end = findNoCase(body, closeTag, from);
  if (end == std::string_view::npos) return false;
  value = trim(body.substr(from, end - from));
  return true;
}

// Decimal digits only; false when empty, not a number or larger than max.
bool parseUnsigned(std::string_view text, uint32_t max, uint32_t& out) {
  if (text.empty()) return false;
  uint64_t value = 0;
  for (const char c : text) {
    if (c < '0' || c > '9') return false;
    value = value * 10 + static_cast<uint64_t>(c - '0');
    if (value > max) return false;
  }
  out = static_cast<uint32_t>(value);
  return true;
}

bool parseBool(std::string_view text, bool& out) {
  if (text == "1" || (text.size() == 4 && findNoCase(text, "true") == 0)) {
    out = true;
    return true;
  }
  if (text == "0" || (text.size() == 5 && findNoCase(text, "false") == 0)) {
    out = false;
    return true;
  }
  return false;
}

// Copies text into out, decoding the five predefined XML entities.
template <size_t N>
void assignDecoded(FixedString<N>& out, std::string_view text) {
  char buffer[N + 1];
  size_t length = 0;
  static constexpr struct {
    std::string_view entity;
    char c;
  } kEntities[] = {{"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'}, {"&apos;", '\''}};
  for (size_t i = 0; i < text.size() && length < N;) {
    bool decoded = false;
    if (text[i] == '&') {
      for (const auto& e : kEntities) {
        if (text.substr(i, e.entity.size()) == e.entity) {
          buffer[length++] = e.c;
          i += e.entity.size();
          decoded = true;
          break;
        }
      }
    }
    if (!decoded) buffer[length++] = text[i++];
    // Control characters (and NUL) become a space: a learned station name is saved and has to pass the settings
    // validation at the next boot, and the texts go to the UI.
    char& last = buffer[length - 1];
    if (static_cast<unsigned char>(last) < 0x20 || last == 0x7F) last = ' ';
  }
  out.assign(std::string_view(buffer, length));
}

// Units of 10 Hz -> Hz; false for 0, empty, not a number or more than fits uint32_t in Hz.
bool parseFrequency(std::string_view text, uint32_t& hz) {
  uint32_t tens = 0;
  if (!parseUnsigned(text, 429496729u, tens) || tens == 0) return false;
  hz = tens * 10u;
  return true;
}

}  // namespace

bool parseLoggerRadioInfo(std::string_view payload, LoggerRadioInfo& out) {
  out = LoggerRadioInfo();
  if (payload.size() > kMaxLoggerPacket) return false;
  // Root element: <RadioInfo> (other messages on the same port: contactinfo, lookupinfo, spot, AppInfo, ...).
  size_t root = findNoCase(payload, "<RadioInfo>");
  if (root == std::string_view::npos) root = findNoCase(payload, "<RadioInfo ");
  if (root == std::string_view::npos) return false;
  const size_t end = findNoCase(payload, "</RadioInfo>", root);
  if (end == std::string_view::npos) return false;
  const std::string_view body = payload.substr(root, end - root);

  std::string_view value;
  uint32_t number = 0;
  if (!element(body, "RadioNr", value) || !parseUnsigned(value, 255, number) || number == 0) return false;
  out.radioNr = static_cast<uint8_t>(number);
  if (element(body, "ActiveRadioNr", value) && parseUnsigned(value, 255, number)) {
    out.activeRadioNr = static_cast<uint8_t>(number);
  }
  if (element(body, "app", value)) assignDecoded(out.app, value);
  if (element(body, "StationName", value) || element(body, "Station", value)) assignDecoded(out.station, value);
  if ((element(body, "TXFreq", value) && parseFrequency(value, out.frequencyHz)) ||
      (element(body, "Freq", value) && parseFrequency(value, out.frequencyHz))) {
    out.hasFrequency = true;
  }
  if (element(body, "Mode", value)) assignDecoded(out.mode, value);
  bool running = false;
  if (element(body, "IsRunning", value) && parseBool(value, running)) {
    out.tags.run = running ? RunState::Run : RunState::SearchPounce;
  }
  if (element(body, "StationType", value)) assignDecoded(out.tags.role, value);
  if (element(body, "Antenna", value) && parseUnsigned(value, 63, number)) out.antenna = static_cast<int16_t>(number);
  return true;
}

}  // namespace bumblebxx
