#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "core/Channels.h"

namespace bumblebxx {

constexpr size_t kMaxRules = 32;
// A rule URL as typed, with placeholders; bounds the JSON body for all rules to ~9 KB.
constexpr size_t kMaxRuleUrlLength = 100;
// Any URL called, i.e. a rule URL with its placeholders replaced.
constexpr size_t kMaxUrlLength = 200;
constexpr size_t kMaxAntennaLength = 15;

// A frequency range [minHz, maxHz] (inclusive) mapped to a URL, for the channels in channelMask
// (core/Channels.h; bit 0 = Flex slice A; stored as "sliceMask") tuned to rxAntenna / txAntenna
// (empty = any antenna). band is the band name of minHz, stored for reference only. url switches
// the rule on; offUrl, if set, is called before the next rule of the same source switches on.
struct Rule {
  uint32_t minHz = 0;
  uint32_t maxHz = 0;
  std::string url;
  ChannelMask channelMask = channelBit(0);
  std::string band;
  std::string rxAntenna;
  std::string txAntenna;
  std::string offUrl;

  bool contains(uint32_t hz) const { return hz >= minHz && hz <= maxHz; }
  bool appliesTo(size_t channel) const { return (channelMask & channelBit(channel)) != 0; }
  bool matches(uint32_t hz, const std::string& rx, const std::string& tx) const {
    return contains(hz) && (rxAntenna.empty() || rxAntenna == rx) && (txAntenna.empty() || txAntenna == tx);
  }
  bool sameTarget(const Rule& other) const {
    return minHz == other.minHz && maxHz == other.maxHz && rxAntenna == other.rxAntenna && txAntenna == other.txAntenna;
  }
};

using RuleList = std::vector<Rule>;

}  // namespace bumblebxx
