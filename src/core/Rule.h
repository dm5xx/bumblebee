#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "core/ChannelTags.h"
#include "core/Channels.h"

namespace bumblebxx {

constexpr size_t kMaxRules = 32;
// A rule URL as typed, with placeholders; bounds the JSON body for all rules to ~9 KB.
constexpr size_t kMaxRuleUrlLength = 100;
// Any URL called, i.e. a rule URL with its placeholders replaced.
constexpr size_t kMaxUrlLength = 200;
constexpr size_t kMaxAntennaLength = 15;

// Run/S&P condition of a rule: Any matches every channel; Run and SearchPounce need a logger channel that
// reports it.
enum class RunCondition : uint8_t { Any, Run, SearchPounce };

// A frequency range [minHz, maxHz] (inclusive) mapped to a URL, for the channels in channelMask
// (core/Channels.h; bit 0 = Flex slice A; stored as "sliceMask") tuned to rxAntenna / txAntenna
// (empty = any antenna). band is the band name of minHz, stored for reference only. url switches
// the rule on; offUrl, if set, is called before the next rule of the same source switches on.
// run and role (contest logger channels only) narrow the rule further: role empty = any role.
struct Rule {
  uint32_t minHz = 0;
  uint32_t maxHz = 0;
  std::string url;
  ChannelMask channelMask = channelBit(0);
  std::string band;
  std::string rxAntenna;
  std::string txAntenna;
  std::string offUrl;
  RunCondition run = RunCondition::Any;
  std::string role;

  bool contains(uint32_t hz) const { return hz >= minHz && hz <= maxHz; }
  bool appliesTo(size_t channel) const { return (channelMask & channelBit(channel)) != 0; }
  bool hasTagCondition() const { return run != RunCondition::Any || !role.empty(); }
  bool matchesTags(const ChannelTags& tags) const {
    if (run == RunCondition::Run && tags.run != RunState::Run) return false;
    if (run == RunCondition::SearchPounce && tags.run != RunState::SearchPounce) return false;
    return role.empty() || tags.role == role;
  }
  bool matches(uint32_t hz, const std::string& rx, const std::string& tx,
               const ChannelTags& tags = ChannelTags()) const {
    return contains(hz) && (rxAntenna.empty() || rxAntenna == rx) && (txAntenna.empty() || txAntenna == tx) &&
           matchesTags(tags);
  }
  // No channel state can match both rules: Run against S&P, two different roles, or two different RX (or TX)
  // antennas. "Any antenna" excludes nothing.
  bool excludes(const Rule& other) const {
    const bool runs = run != RunCondition::Any && other.run != RunCondition::Any && run != other.run;
    const bool roles = !role.empty() && !other.role.empty() && role != other.role;
    const bool rx = !rxAntenna.empty() && !other.rxAntenna.empty() && rxAntenna != other.rxAntenna;
    const bool tx = !txAntenna.empty() && !other.txAntenna.empty() && txAntenna != other.txAntenna;
    return runs || roles || rx || tx;
  }
  bool sameTarget(const Rule& other) const {
    return minHz == other.minHz && maxHz == other.maxHz && rxAntenna == other.rxAntenna &&
           txAntenna == other.txAntenna && run == other.run && role == other.role;
  }
};

using RuleList = std::vector<Rule>;

}  // namespace bumblebxx
