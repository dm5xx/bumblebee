#include "core/BridgeCommand.h"

#include <string>

#include "core/BandPlan.h"
#include "core/CatProtocol.h"
#include "core/CivProtocol.h"
#include "core/FrequencyFormat.h"

namespace bumblebxx {

namespace {

bool given(const char* text) { return text != nullptr && text[0] != '\0'; }

bool parseHz(std::string_view text, uint32_t& out) {
  if (text.empty() || text.size() > 10) return false;
  uint64_t value = 0;
  for (const char c : text) {
    if (c < '0' || c > '9') return false;
    value = value * 10 + static_cast<uint64_t>(c - '0');
  }
  if (value == 0 || value > UINT32_MAX) return false;
  out = static_cast<uint32_t>(value);
  return true;
}

// Known to the CI-V table (Icom and FlexRadio names) or to any serial CAT model's table.
bool knownMode(const std::string& name) {
  uint8_t civCode = 0;
  if (civ::modeCode(name, civCode)) return true;
  char catCode = 0;
  for (size_t i = 0; i < catModelCount(); ++i) {
    if (cat::modeCode(catModelAt(i).modes, name, catCode)) return true;
  }
  return false;
}

}  // namespace

std::string_view bridgeModeName(std::string_view name) {
  static constexpr std::string_view kRtty[] = {"RTTY-R", "FSK", "FSK-R", "RTTY-L", "RTTY-U", "RTTY-LSB", "RTTY-USB"};
  for (std::string_view variant : kRtty) {
    if (name == variant) return "RTTY";
  }
  return name;
}

RigValue txSliceValue(const RadioState& state) {
  RigValue value;
  if (!state.connected()) return value;
  for (const SliceState& slice : state.slices) {
    if (slice.open && slice.tx && slice.hasFrequency) {
      value.hasFrequency = true;
      value.hz = slice.frequencyHz;
      value.setMode(bridgeModeName(slice.mode));
      break;
    }
  }
  return value;
}

uint32_t bandCentreHz(uint32_t minHz, uint32_t maxHz) {
  const uint32_t centre = minHz + (maxHz - minHz) / 2;
  return centre - centre % 1000;
}

const char* parseBridgeCommand(const char* band, const char* hz, const char* mhz, const char* mode,
                               BridgeCommand& out) {
  out = BridgeCommand();
  const int count = (given(band) ? 1 : 0) + (given(hz) ? 1 : 0) + (given(mhz) ? 1 : 0);
  if (count == 0) return "give band, hz or mhz";
  if (count > 1) return "give only one of band, hz or mhz";

  uint32_t frequency = 0;
  if (given(band)) {
    const Band* found = findBandByName(band);
    if (found == nullptr) return "unknown band";
    frequency = bandCentreHz(found->minHz, found->maxHz);
    out.band = found->name;
  } else if (given(hz)) {
    if (!parseHz(hz, frequency)) return "hz must be a whole number of Hz, e.g. 14074000";
  } else if (!parseMHz(mhz, frequency) || frequency == 0) {
    return "mhz must be a frequency in MHz, e.g. 14.074";
  }
  out.value.hasFrequency = true;
  out.value.hz = frequency;

  if (given(mode)) {
    std::string name(mode);
    for (char& c : name) {
      if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    }
    if (name.size() > RigValue::kMaxMode || !knownMode(name)) return "unknown mode";
    out.value.setMode(bridgeModeName(name));
  }
  return nullptr;
}

}  // namespace bumblebxx
