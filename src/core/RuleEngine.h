#pragma once

#include <cstdint>
#include <string>

#include "core/Channels.h"
#include "core/IUrlTrigger.h"
#include "core/Placeholder.h"
#include "core/Rule.h"

namespace bumblebxx {

// Per channel (core/Channels.h): fires a rule's URL when the channel's frequency and antennas
// settle in a rule other than its active one. Matching no rule keeps the active rule, so
// returning to it does not fire again. A rule does not fire while it is on already: another of its
// channels is settled in it and no other rule was switched on since (the channel moved last wins).
// Hotswitch protect: while a source transmits, a rule that settles on one of its channels becomes
// active without firing; the rule held back last fires when the transmission ends. Other sources
// keep switching.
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
  // tags: Run/S&P and station role (contest logger channels); a change of them alone is evaluated like a new frequency.
  void onFrequency(size_t channel, uint32_t hz, uint32_t nowMs, const std::string& rxAntenna = "",
                   const std::string& txAntenna = "", const ChannelTags& tags = ChannelTags());
  // Channel closed: when it reappears, its next frequency fires again.
  void onChannelLost(size_t channel);
  // Source lost or reconnected: the same for all its channels; ends its transmission.
  void onSourceLost(SourceId source);
  void tick(uint32_t nowMs);

  void setHotSwitchProtect(bool enabled);
  void setTransmitting(SourceId source, bool transmitting);
  bool hotSwitchProtect() const { return protect_; }
  // True while a source transmits after a rule of it was held back during this transmission; it fires when the
  // transmission ends or the protection is switched off.
  bool holding() const;
  bool holding(SourceId source) const { return sources_[static_cast<size_t>(source)].held; }

  // After a planned restart: the channel had this rule active. If its first frequency until untilMs matches
  // the same rule, the rule becomes active without firing again; any other frequency fires as usual.
  // Survives channel and source loss (the radio reconnects after the restart); setRules() drops it.
  void resumeActive(size_t channel, int rule, uint32_t untilMs);
  // A rule waits in its debounce and fires soon.
  bool settling() const;

  const RuleList& rules() const { return rules_; }
  int activeRule(size_t channel) const { return channel < kChannelCount ? channels_[channel].active : kNoRule; }

 private:
  struct ChannelTracking {
    int active = kNoRule;
    int pending = kNoRule;
    uint32_t pendingSinceMs = 0;
    bool hasFrequency = false;
    uint32_t hz = 0;
    std::string rxAntenna;
    std::string txAntenna;
    ChannelTags tags;
  };
  struct Resume {
    int rule = kNoRule;
    uint32_t untilMs = 0;
  };
  struct SourceTracking {
    bool transmitting = false;
    bool held = false;
    int heldChannel = -1;  // its active rule fires when the transmission ends
    int on = kNoRule;      // the rule this source asked for last, taken as switched on
  };

  int findRule(size_t channel) const;
  void evaluate(size_t channel, uint32_t nowMs);
  void switchToActive(size_t channel);
  void release(SourceTracking& owner);
  bool alreadyOn(size_t channel, int rule) const;

  IUrlTrigger& trigger_;
  const uint32_t debounceMs_;
  RuleList rules_;
  PlaceholderList placeholders_;
  ChannelTracking channels_[kChannelCount];
  Resume resume_[kChannelCount];
  SourceTracking sources_[kSourceCount];
  bool protect_ = true;
};

}  // namespace bumblebxx
