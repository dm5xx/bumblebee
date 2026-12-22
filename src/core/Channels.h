#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "core/Slices.h"

namespace bumblebxx {

// Radio sources. Any number of them runs in parallel, each switched on or off on the Connect page. Each owns a fixed
// block of rule channels: a channel is one thing that reports a frequency (a Flex slice, the
// main or sub receiver of a CI-V rig, the band lines of a BCD interface). Rules address channels
// with a bit mask that is stored in rules.json, so a block must never move: add new sources at
// the end of both lists.
enum class SourceId : uint8_t { Flex, Civ, Cat, Logger, Tci };
constexpr size_t kSourceCount = 5;

inline constexpr const char* kCivChannelNames[] = {"Main", "Sub"};
// Serial CAT: VFO A / VFO B (Main / Sub band on TS-990S and FTDX101, read with FA/FB as well).
inline constexpr const char* kCatChannelNames[] = {"A", "B"};
// Contest logger (N1MM RadioInfo over UDP): station slot 1 and 2, each radio 1, radio 2 and the transmitting radio.
inline constexpr size_t kLoggerStations = 2;
inline constexpr size_t kLoggerChannelsPerStation = 3;
inline constexpr const char* kLoggerChannelNames[] = {"1-R1", "1-R2", "1-TX", "2-R1", "2-R2", "2-TX"};
// TCI (ExpertSDR3, Thetis, AetherSDR): receiver 1 and 2, each VFO A and B.
inline constexpr size_t kTciReceivers = 2;
inline constexpr size_t kTciVfos = 2;
inline constexpr const char* kTciChannelNames[] = {"1-A", "1-B", "2-A", "2-B"};

struct ChannelBlock {
  uint8_t first;
  uint8_t count;
  // Tag of the source ("FLEX", "CIV"), also the name of a single-channel block.
  const char* name;
  // Names of the channels; nullptr = letters A, B, ...
  const char* const* channelNames;
};

inline constexpr ChannelBlock kChannelBlocks[kSourceCount] = {
    {0, kSliceCount, "FLEX", nullptr},          // SourceId::Flex, slices A-D
    {kSliceCount, 2, "CIV", kCivChannelNames},  // SourceId::Civ, main and sub receiver
    {kSliceCount + 2, 2, "CAT", kCatChannelNames},  // SourceId::Cat, VFO A and B
    {kSliceCount + 4, kLoggerStations * kLoggerChannelsPerStation, "LOG",
     kLoggerChannelNames},  // SourceId::Logger, stations 1-2 x R1, R2, TX
    {kSliceCount + 4 + kLoggerStations * kLoggerChannelsPerStation, kTciReceivers * kTciVfos, "TCI",
     kTciChannelNames},  // SourceId::Tci, receivers 1-2 x VFO A, B
};

// Sum of all blocks; checked below.
constexpr size_t kChannelCount =
    kSliceCount + 4 + kLoggerStations * kLoggerChannelsPerStation + kTciReceivers * kTciVfos;

using ChannelMask = uint32_t;

constexpr ChannelMask channelBit(size_t channel) { return static_cast<ChannelMask>(1u << channel); }
constexpr ChannelMask kAllChannelsMask = static_cast<ChannelMask>((1u << kChannelCount) - 1);

constexpr const ChannelBlock& channelsOf(SourceId source) { return kChannelBlocks[static_cast<size_t>(source)]; }

constexpr ChannelMask channelMaskOf(SourceId source) {
  return static_cast<ChannelMask>(((1u << channelsOf(source).count) - 1) << channelsOf(source).first);
}

// The source owning channel; channel must be < kChannelCount.
constexpr SourceId sourceOfChannel(size_t channel) {
  for (size_t s = 0; s < kSourceCount; ++s) {
    if (channel >= kChannelBlocks[s].first && channel < kChannelBlocks[s].first + kChannelBlocks[s].count) {
      return static_cast<SourceId>(s);
    }
  }
  return SourceId::Flex;
}

// "A".."D" for Flex slices, "Main"/"Sub" for CI-V, the block name for single-channel sources.
inline std::string channelName(size_t channel) {
  if (channel >= kChannelCount) return "";
  const ChannelBlock& block = channelsOf(sourceOfChannel(channel));
  if (block.channelNames != nullptr) return block.channelNames[channel - block.first];
  if (block.count == 1) return block.name;
  return std::string(1, sliceLetter(channel - block.first));
}

// Name of channel i of a source's block as the UI shows it: Flex reports its own slice letter, other sources use
// the channel name.
inline std::string sliceName(const ChannelBlock& block, size_t i, char letter) {
  return letter != 0 && block.channelNames == nullptr ? std::string(1, letter) : channelName(block.first + i);
}

// "flex" / "civ" / "serial" / "logger" / "tci": the source as stored in settings.json and used by the REST API.
inline const char* sourceKey(SourceId source) {
  switch (source) {
    case SourceId::Civ: return "civ";
    case SourceId::Cat: return "serial";
    case SourceId::Logger: return "logger";
    case SourceId::Tci: return "tci";
    case SourceId::Flex:
    default: return "flex";
  }
}

// What the UI calls the source.
inline const char* sourceName(SourceId source) {
  switch (source) {
    case SourceId::Civ: return "Icom CI-V";
    case SourceId::Cat: return "Serial CAT";
    case SourceId::Logger: return "Contest logger";
    case SourceId::Tci: return "TCI";
    case SourceId::Flex:
    default: return "FlexRadio";
  }
}

inline bool parseSourceKey(const char* text, SourceId& out) {
  if (text == nullptr) return false;
  const std::string key(text);
  if (key == "flex") out = SourceId::Flex;
  else if (key == "civ") out = SourceId::Civ;
  else if (key == "serial") out = SourceId::Cat;
  else if (key == "logger") out = SourceId::Logger;
  else if (key == "tci") out = SourceId::Tci;
  else return false;
  return true;
}

namespace detail {
constexpr bool channelBlocksValid() {
  size_t next = 0;
  for (size_t s = 0; s < kSourceCount; ++s) {
    if (kChannelBlocks[s].first != next || kChannelBlocks[s].count == 0) return false;
    next += kChannelBlocks[s].count;
  }
  return next == kChannelCount;
}
}  // namespace detail

static_assert(detail::channelBlocksValid(), "channel blocks must be contiguous and add up to kChannelCount");
static_assert(kChannelCount <= sizeof(ChannelMask) * 8, "ChannelMask too small");
static_assert(sizeof(kLoggerChannelNames) / sizeof(kLoggerChannelNames[0]) == kLoggerStations * kLoggerChannelsPerStation,
              "one name per logger channel");

namespace detail {
constexpr bool blocksFitState() {
  for (size_t s = 0; s < kSourceCount; ++s) {
    if (kChannelBlocks[s].count > kStateChannels) return false;
  }
  return true;
}
}  // namespace detail

static_assert(detail::blocksFitState(), "a source block is larger than RadioState::slices (kStateChannels)");

}  // namespace bumblebxx
