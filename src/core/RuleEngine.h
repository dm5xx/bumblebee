#pragma once

#include <cstdint>
#include <string>

#include "core/IUrlTrigger.h"
#include "core/Placeholder.h"
#include "core/Rule.h"
#include "core/Slices.h"

namespace bumblebee {

// Per slice: fires a rule's URL when the slice's frequency and antennas settle in a rule other
// than its active one. Matching no rule keeps the active rule, so returning to it does not fire
// again. A rule does not fire while another of its slices is already settled in it.
// Hotswitch protect: while transmitting, a rule that settles becomes active without firing.
class RuleEngine {
 public:
  static constexpr int kNoRule = -1;

  RuleEngine(IUrlTrigger& trigger, uint32_t debounceMs);

  void setRules(const RuleList& rules, uint32_t nowMs);
  // Replaced in the rule URLs when a rule fires.
  void setPlaceholders(const PlaceholderList& placeholders) { placeholders_ = placeholders; }
  const PlaceholderList& placeholders() const { return placeholders_; }
  // The URL as called: placeholders replaced; empty if it cannot be expanded.
  std::string expandUrl(const std::string& url) const;
  void onFrequency(size_t slice, uint32_t hz, uint32_t nowMs, const std::string& rxAntenna = "",
                   const std::string& txAntenna = "");
  // Slice closed: when it reappears, its next frequency fires again.
  void onSliceLost(size_t slice);
  // Radio lost or reconnected: the same for all slices.
  void onSourceLost();
  void tick(uint32_t nowMs);

  void setHotSwitchProtect(bool enabled);
  void setTransmitting(bool transmitting);
  bool hotSwitchProtect() const { return protect_; }
  // True while transmitting after a rule was held back during this transmission.
  bool holding() const { return held_; }

  const RuleList& rules() const { return rules_; }
  int activeRule(size_t slice) const { return slice < kSliceCount ? slices_[slice].active : kNoRule; }

 private:
  struct SliceTracking {
    int active = kNoRule;
    int pending = kNoRule;
    uint32_t pendingSinceMs = 0;
    bool hasFrequency = false;
    uint32_t hz = 0;
    std::string rxAntenna;
    std::string txAntenna;
  };

  int findRule(size_t slice) const;
  void evaluate(size_t slice, uint32_t nowMs);
  bool otherSliceInRule(size_t slice, int rule) const;

  IUrlTrigger& trigger_;
  const uint32_t debounceMs_;
  RuleList rules_;
  PlaceholderList placeholders_;
  SliceTracking slices_[kSliceCount];
  bool protect_ = true;
  bool transmitting_ = false;
  bool held_ = false;
};

}  // namespace bumblebee
