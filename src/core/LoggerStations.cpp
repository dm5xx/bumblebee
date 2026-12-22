#include "core/LoggerStations.h"

namespace bumblebxx {

std::string formatIpv4(Ipv4 ip) {
  return std::to_string((ip >> 24) & 0xFF) + "." + std::to_string((ip >> 16) & 0xFF) + "." +
         std::to_string((ip >> 8) & 0xFF) + "." + std::to_string(ip & 0xFF);
}

LoggerStationId LoggerStations::stationId(const LoggerRadioInfo& info, Ipv4 ip) {
  if (!info.station.empty()) return info.station;
  return LoggerStationId(std::string_view("ip " + formatIpv4(ip)));
}

bool LoggerStations::configure(size_t slot, std::string_view id) {
  if (slot >= kLoggerStations || slots_[slot].id == id) return false;
  slots_[slot] = Slot();
  slots_[slot].id.assign(id);
  for (size_t i = 0; i < heardCount_; ++i) {
    if (heard_[i].slot == static_cast<int8_t>(slot)) heard_[i].slot = -1;
  }
  return true;
}

LoggerStations::Result LoggerStations::onPacket(const LoggerRadioInfo& info, Ipv4 ip, uint32_t nowMs) {
  ++packets_;
  const LoggerStationId id = stationId(info, ip);
  int index = -1;
  for (size_t i = 0; i < kLoggerStations; ++i) {
    if (!slots_[i].id.empty() && slots_[i].id == id) index = static_cast<int>(i);
  }
  Result result = Result::Updated;
  if (index < 0) {
    for (size_t i = 0; i < kLoggerStations && index < 0; ++i) {
      if (slots_[i].id.empty()) {
        slots_[i] = Slot();
        slots_[i].id = id;
        index = static_cast<int>(i);
        result = Result::Learned;
      }
    }
  }
  if (index < 0) {
    remember(id, ip, info, nowMs, -1, true);
    return Result::Ignored;
  }
  Slot& slot = slots_[static_cast<size_t>(index)];
  if (slot.seen && slot.ip != ip && nowMs - slot.lastMs < kAddressTakeoverMs) {
    remember(id, ip, info, nowMs, -1, true);
    return Result::Ignored;
  }
  remember(id, ip, info, nowMs, index, false);
  slot.seen = true;
  slot.ip = ip;
  slot.app = info.app;
  slot.lastMs = nowMs;
  if (info.radioNr < 1 || info.radioNr > 2) return result;  // only radios 1 and 2 have channels
  // The transmitting radio: ActiveRadioNr; a logger that does not send it counts the reporting radio as active.
  slot.activeRadio = (info.activeRadioNr == 1 || info.activeRadioNr == 2) ? info.activeRadioNr : info.radioNr;
  Radio& radio = slot.radios[info.radioNr - 1];
  radio.seen = true;
  radio.lastMs = nowMs;
  SliceState& slice = radio.slice;
  slice.open = true;
  slice.hasFrequency = info.hasFrequency;
  slice.frequencyHz = info.hasFrequency ? info.frequencyHz : 0;
  slice.mode = std::string(info.mode.view());
  slice.rxAntenna = info.antenna >= 0 ? std::to_string(info.antenna) : std::string();
  slice.txAntenna = slice.rxAntenna;
  slice.tags = info.tags;
  return result;
}

void LoggerStations::remember(const LoggerStationId& id, Ipv4 ip, const LoggerRadioInfo& info, uint32_t nowMs,
                              int slot, bool refused) {
  size_t index = heardCount_;
  for (size_t i = 0; i < heardCount_; ++i) {
    if (heard_[i].id == id && heard_[i].ip == ip) index = i;
  }
  if (index == heardCount_) {
    if (heardCount_ < kMaxHeard) {
      ++heardCount_;
    } else {
      index = 0;  // replace the one heard longest ago
      for (size_t i = 1; i < kMaxHeard; ++i) {
        if (nowMs - heard_[i].lastMs > nowMs - heard_[index].lastMs) index = i;
      }
    }
  }
  Heard& entry = heard_[index];
  entry.id = id;
  entry.ip = ip;
  entry.app = info.app;
  entry.lastMs = nowMs;
  entry.slot = static_cast<int8_t>(slot);
  entry.refused = refused;
  // The slot now follows this address: other entries with the same id no longer belong to it.
  if (slot >= 0) {
    for (size_t i = 0; i < heardCount_; ++i) {
      if (i != index && heard_[i].slot == static_cast<int8_t>(slot)) heard_[i].slot = -1;
    }
  }
}

void LoggerStations::fill(RadioState& state) const {
  const ChannelBlock& block = channelsOf(SourceId::Logger);
  static_assert(kLoggerStations * kLoggerChannelsPerStation <= kStateChannels, "logger block fits the state");
  for (size_t s = 0; s < kLoggerStations; ++s) {
    const Slot& slot = slots_[s];
    const size_t base = s * kLoggerChannelsPerStation;
    for (size_t r = 0; r < 2; ++r) {
      SliceState slice = slot.radios[r].seen ? slot.radios[r].slice : SliceState();
      slice.tx = slot.radios[r].seen && slot.activeRadio == r + 1;
      state.slices[base + r] = slice;
    }
    const bool txKnown = slot.activeRadio >= 1 && slot.activeRadio <= 2 && slot.radios[slot.activeRadio - 1].seen;
    SliceState tx = txKnown ? slot.radios[slot.activeRadio - 1].slice : SliceState();
    tx.tx = txKnown;
    state.slices[base + 2] = tx;
  }
  for (size_t i = block.count; i < kStateChannels; ++i) state.slices[i] = SliceState();
}

}  // namespace bumblebxx
