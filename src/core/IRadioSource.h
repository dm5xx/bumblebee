#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "core/Slices.h"

namespace bumblebxx {

enum class RadioLink { Disconnected, Connecting, Connected };

struct SliceState {
  bool open = false;
  bool tx = false;
  char letter = 0;  // 'A', 'B', ...
  bool hasFrequency = false;
  uint32_t frequencyHz = 0;
  std::string mode;
  std::string rxAntenna;
  std::string txAntenna;

  bool operator==(const SliceState& other) const {
    return open == other.open && tx == other.tx && letter == other.letter && hasFrequency == other.hasFrequency &&
           frequencyHz == other.frequencyHz && mode == other.mode && rxAntenna == other.rxAntenna &&
           txAntenna == other.txAntenna;
  }
  bool operator!=(const SliceState& other) const { return !(*this == other); }
};

struct RadioState {
  RadioLink link = RadioLink::Disconnected;
  SliceState slices[kSliceCount];
  // Valid antennas as reported by the radio, comma separated; empty when unknown.
  std::string rxAntennaList;
  std::string txAntennaList;
  // PTT pressed until the radio is back on receive.
  bool transmitting = false;

  bool connected() const { return link == RadioLink::Connected; }

  bool operator==(const RadioState& other) const {
    if (link != other.link || rxAntennaList != other.rxAntennaList || txAntennaList != other.txAntennaList ||
        transmitting != other.transmitting) {
      return false;
    }
    for (size_t i = 0; i < kSliceCount; ++i) {
      if (slices[i] != other.slices[i]) return false;
    }
    return true;
  }
  bool operator!=(const RadioState& other) const { return !(*this == other); }
};

const char* radioLinkName(RadioLink link);

using InfoList = std::vector<std::pair<std::string, std::string>>;

class IRadioListener {
 public:
  virtual ~IRadioListener() = default;
  virtual void onRadioStateChanged(const RadioState& state) = 0;
};

// A rig that reports frequency and mode per slice (FlexRadio today; TCI, CI-V, BCD later
// report a single slice A). Several sources run in parallel through app/RadioHub; slice i of a
// source is rule channel channelsOf(id).first + i (core/Channels.h).
class IRadioSource {
 public:
  virtual ~IRadioSource() = default;
  virtual const char* name() const = 0;
  // Suffix shown next to the logo: "FLEX", "CIV", "BCD".
  virtual const char* tag() const = 0;
  // False for sources that only report the band (Yaesu BCD): rules are then band + URL,
  // without free from/to frequencies.
  virtual bool providesExactFrequency() const { return true; }
  virtual void begin() = 0;
  virtual void loop() = 0;
  virtual const RadioState& state() const = 0;
  virtual void setListener(IRadioListener* listener) = 0;
  // Human readable connection details for the UI.
  virtual void describe(InfoList& out) const = 0;
};

}  // namespace bumblebxx
