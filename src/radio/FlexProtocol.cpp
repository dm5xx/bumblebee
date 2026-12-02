#include "radio/FlexProtocol.h"

#include <cstring>

#include "core/FrequencyFormat.h"

namespace bumblebee {
namespace flex {

namespace {

bool parseUnsigned(std::string_view text, int base, uint32_t& out) {
  if (text.empty() || text.size() > 10) return false;
  uint64_t value = 0;
  for (const char c : text) {
    int digit;
    if (c >= '0' && c <= '9') {
      digit = c - '0';
    } else if (base == 16 && c >= 'a' && c <= 'f') {
      digit = c - 'a' + 10;
    } else if (base == 16 && c >= 'A' && c <= 'F') {
      digit = c - 'A' + 10;
    } else {
      return false;
    }
    value = value * static_cast<uint64_t>(base) + static_cast<uint64_t>(digit);
  }
  if (value > UINT32_MAX) return false;
  out = static_cast<uint32_t>(value);
  return true;
}

std::string_view unquote(std::string_view value) {
  if (value.size() >= 2 && value.front() == '"' && value.back() == '"') return value.substr(1, value.size() - 2);
  return value;
}

// Copies at most maxLength characters and terminates; out holds maxLength + 1 bytes.
void copyValue(std::string_view value, char* out, size_t maxLength) {
  const size_t length = value.size() < maxLength ? value.size() : maxLength;
  memcpy(out, value.data(), length);
  out[length] = '\0';
}

}  // namespace

LineType classify(std::string_view line) {
  if (line.empty()) return LineType::Unknown;
  switch (line[0]) {
    case 'V':
      return LineType::Version;
    case 'H':
      return LineType::Handle;
    case 'R':
      return LineType::Response;
    case 'S':
      return LineType::Status;
    case 'M':
      return LineType::Message;
    default:
      return LineType::Unknown;
  }
}

bool parseResponse(std::string_view line, Response& out) {
  if (classify(line) != LineType::Response) return false;
  const size_t first = line.find('|');
  if (first == std::string_view::npos) return false;
  const size_t second = line.find('|', first + 1);

  if (!parseUnsigned(line.substr(1, first - 1), 10, out.sequence)) return false;
  const std::string_view code = line.substr(first + 1, second == std::string_view::npos ? std::string_view::npos
                                                                                          : second - first - 1);
  if (!parseUnsigned(code, 16, out.code)) return false;
  out.message = second == std::string_view::npos ? std::string_view() : line.substr(second + 1);
  return true;
}

bool statusBody(std::string_view line, std::string_view& body) {
  if (classify(line) != LineType::Status) return false;
  const size_t bar = line.find('|');
  if (bar == std::string_view::npos) return false;
  body = line.substr(bar + 1);
  return true;
}

bool parseSliceStatus(std::string_view body, SliceUpdate& out) {
  constexpr std::string_view kPrefix = "slice ";
  if (body.substr(0, kPrefix.size()) != kPrefix) return false;
  body.remove_prefix(kPrefix.size());

  size_t end = body.find(' ');
  uint32_t index = 0;
  if (!parseUnsigned(body.substr(0, end), 10, index)) return false;
  out = SliceUpdate();
  out.index = static_cast<int>(index);

  while (end != std::string_view::npos) {
    body.remove_prefix(end + 1);
    end = body.find(' ');
    const std::string_view token = body.substr(0, end);
    const size_t eq = token.find('=');
    if (eq == std::string_view::npos) continue;
    const std::string_view key = token.substr(0, eq);
    const std::string_view value = token.substr(eq + 1);

    if (key == "RF_frequency") {
      uint32_t hz = 0;
      if (parseMHz(value, hz)) {
        out.hasFrequency = true;
        out.frequencyHz = hz;
      }
    } else if (key == "mode") {
      copyValue(value, out.mode, SliceUpdate::kModeLength);
      out.hasMode = true;
    } else if (key == "rxant") {
      copyValue(value, out.rxAntenna, SliceUpdate::kAntennaLength);
      out.hasRxAntenna = true;
    } else if (key == "txant") {
      copyValue(value, out.txAntenna, SliceUpdate::kAntennaLength);
      out.hasTxAntenna = true;
    } else if (key == "ant_list") {
      copyValue(value, out.rxAntennaList, SliceUpdate::kAntennaListLength);
      out.hasRxAntennaList = true;
    } else if (key == "tx_ant_list") {
      copyValue(value, out.txAntennaList, SliceUpdate::kAntennaListLength);
      out.hasTxAntennaList = true;
    } else if (key == "index_letter") {
      if (value.size() == 1) out.letter = value[0];
    } else if (key == "tx") {
      out.hasTx = true;
      out.tx = value == "1";
    } else if (key == "in_use") {
      out.hasInUse = true;
      out.inUse = value == "1";
    }
  }
  return true;
}

bool parseInterlockStatus(std::string_view body, bool& transmitting) {
  constexpr std::string_view kPrefix = "interlock ";
  if (body.substr(0, kPrefix.size()) != kPrefix) return false;
  body.remove_prefix(kPrefix.size());

  while (!body.empty()) {
    const size_t end = body.find(' ');
    const std::string_view token = body.substr(0, end);
    constexpr std::string_view kState = "state=";
    if (token.substr(0, kState.size()) == kState) {
      const std::string_view state = token.substr(kState.size());
      transmitting = state == "PTT_REQUESTED" || state == "TRANSMITTING" || state == "UNKEY_REQUESTED";
      return true;
    }
    if (end == std::string_view::npos) break;
    body.remove_prefix(end + 1);
  }
  return false;
}

void parseKeyValues(std::string_view text, char separator, InfoList& out) {
  size_t start = 0;
  bool inQuotes = false;
  for (size_t i = 0; i <= text.size(); ++i) {
    const bool atEnd = i == text.size();
    if (!atEnd && text[i] == '"') inQuotes = !inQuotes;
    if (atEnd || (text[i] == separator && !inQuotes)) {
      const std::string_view token = text.substr(start, i - start);
      const size_t eq = token.find('=');
      if (eq != std::string_view::npos && eq > 0) {
        const std::string_view value = unquote(token.substr(eq + 1));
        out.emplace_back(std::string(token.substr(0, eq)), std::string(value));
      }
      start = i + 1;
    }
  }
}

}  // namespace flex
}  // namespace bumblebee
