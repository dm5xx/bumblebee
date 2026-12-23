#include "core/RuleEngine.h"

#include <vector>

namespace bumblebxx {

RuleEngine::RuleEngine(IUrlTrigger& trigger, uint32_t debounceMs) : trigger_(trigger), debounceMs_(debounceMs) {}

namespace {

// Where a rule of the old list is in the new one: same range and conditions, sharing a channel. kNoRule if gone.
int movedTo(const Rule& previous, const RuleList& rules, ChannelMask channels) {
  for (size_t i = 0; i < rules.size(); ++i) {
    if (rules[i].sameTarget(previous) && (rules[i].channelMask & channels) != 0) return static_cast<int>(i);
  }
  return RuleEngine::kNoRule;
}

}  // namespace

void RuleEngine::setRules(const RuleList& rules, uint32_t nowMs) {
  for (size_t channel = 0; channel < kChannelCount; ++channel) {
    ChannelTracking& state = channels_[channel];
    if (state.active != kNoRule) {
      state.active = movedTo(rules_[static_cast<size_t>(state.active)], rules, channelBit(channel));
    }
    state.pending = kNoRule;
  }
  std::vector<int> moved(rules_.size(), kNoRule);
  for (size_t i = 0; i < rules_.size(); ++i) moved[i] = movedTo(rules_[i], rules, rules_[i].channelMask);
  for (SourceTracking& source : sources_) {
    if (source.on != kNoRule) source.on = moved[static_cast<size_t>(source.on)];
  }
  trigger_.renumberRules(moved);
  rules_ = rules;
  for (Resume& resume : resume_) resume = Resume();
  for (size_t channel = 0; channel < kChannelCount; ++channel) {
    if (channels_[channel].hasFrequency) evaluate(channel, nowMs);
  }
}

void RuleEngine::resumeActive(size_t channel, int rule, uint32_t untilMs) {
  if (channel >= kChannelCount || rule < 0 || static_cast<size_t>(rule) >= rules_.size()) return;
  if (!rules_[static_cast<size_t>(rule)].appliesTo(channel)) return;
  resume_[channel] = Resume{rule, untilMs};
}

bool RuleEngine::settling() const {
  for (const ChannelTracking& state : channels_) {
    if (state.pending != kNoRule) return true;
  }
  return false;
}

void RuleEngine::onFrequency(size_t channel, uint32_t hz, uint32_t nowMs, const std::string& rxAntenna,
                             const std::string& txAntenna, const ChannelTags& tags) {
  if (channel >= kChannelCount) return;
  ChannelTracking& state = channels_[channel];
  state.hasFrequency = true;
  state.hz = hz;
  state.rxAntenna = rxAntenna;
  state.txAntenna = txAntenna;
  state.tags = tags;
  evaluate(channel, nowMs);
}

void RuleEngine::onChannelLost(size_t channel) {
  if (channel < kChannelCount) channels_[channel] = ChannelTracking();
}

void RuleEngine::onSourceLost(SourceId source) {
  const ChannelBlock& block = channelsOf(source);
  for (size_t channel = block.first; channel < block.first + block.count; ++channel) onChannelLost(channel);
  setTransmitting(source, false);
}

void RuleEngine::tick(uint32_t nowMs) {
  for (size_t channel = 0; channel < kChannelCount; ++channel) {
    ChannelTracking& state = channels_[channel];
    if (state.pending == kNoRule) continue;
    if (static_cast<uint32_t>(nowMs - state.pendingSinceMs) < debounceMs_) continue;

    state.active = state.pending;
    state.pending = kNoRule;
    switchToActive(channel);
  }
}

// Calls the ON URL of the channel's active rule, unless the rule is on already or the source transmits.
void RuleEngine::switchToActive(size_t channel) {
  const int active = channels_[channel].active;
  if (active == kNoRule) return;
  const SourceId source = sourceOfChannel(channel);
  SourceTracking& owner = sources_[static_cast<size_t>(source)];
  const Rule& rule = rules_[static_cast<size_t>(active)];
  const std::string onUrl = expandUrl(rule.url);
  if (protect_ && owner.transmitting) {
    if (active == owner.on) {
      // Back in the rule that is on: nothing is left to make up for after the transmission.
      if (owner.heldChannel == static_cast<int>(channel)) owner.heldChannel = -1;
    } else if (!onUrl.empty() && !alreadyOn(channel, active)) {
      owner.held = true;
      owner.heldChannel = static_cast<int>(channel);
    }
    return;
  }
  if (onUrl.empty() || alreadyOn(channel, active)) return;
  owner.on = active;
  trigger_.switchTo(SwitchJob{active, static_cast<int>(channel), onUrl, expandUrl(rule.offUrl), source});
}

// The transmission ended (or the protection was switched off): the rule held back last fires now.
void RuleEngine::release(SourceTracking& owner) {
  const int channel = owner.heldChannel;
  owner.held = false;
  owner.heldChannel = -1;
  if (channel >= 0) switchToActive(static_cast<size_t>(channel));
}

std::string RuleEngine::expandUrl(const std::string& url) const {
  std::string expanded, error;
  if (url.empty() || !expandPlaceholders(url, placeholders_, expanded, error)) return "";
  return expanded;
}

void RuleEngine::setHotSwitchProtect(bool enabled) {
  protect_ = enabled;
  if (!enabled) {
    for (SourceTracking& source : sources_) release(source);
  }
}

void RuleEngine::setTransmitting(SourceId source, bool transmitting) {
  SourceTracking& state = sources_[static_cast<size_t>(source)];
  state.transmitting = transmitting;
  if (!transmitting) release(state);
}

bool RuleEngine::holding() const {
  for (const SourceTracking& source : sources_) {
    if (source.held) return true;
  }
  return false;
}

int RuleEngine::findRule(size_t channel) const {
  const ChannelTracking& state = channels_[channel];
  for (size_t i = 0; i < rules_.size(); ++i) {
    if (rules_[i].appliesTo(channel) && rules_[i].matches(state.hz, state.rxAntenna, state.txAntenna, state.tags)) {
      return static_cast<int>(i);
    }
  }
  return kNoRule;
}

void RuleEngine::evaluate(size_t channel, uint32_t nowMs) {
  ChannelTracking& state = channels_[channel];
  const int match = findRule(channel);
  Resume& resume = resume_[channel];
  if (resume.rule != kNoRule) {
    const bool same = match == resume.rule && static_cast<int32_t>(nowMs - resume.untilMs) < 0;
    resume = Resume();
    if (same) {
      state.active = match;
      state.pending = kNoRule;
      // What the source switched on last (assumeOn() ran before the resume), not the channel that reports last:
      // another channel of the source may rest in a different rule.
      const SourceId source = sourceOfChannel(channel);
      const int on = trigger_.switchedOnRule(source);
      sources_[static_cast<size_t>(source)].on = on != kNoRule ? on : match;
      return;
    }
  }
  if (match == kNoRule || match == state.active) {
    state.pending = kNoRule;
    return;
  }
  if (match != state.pending) {
    state.pending = match;
    state.pendingSinceMs = nowMs;
  }
}

// The device is on this rule already: another channel is settled in it and its source switched it on last, and
// this channel's source has not switched to a different rule since. Only settled channels count, so channels
// arriving at the same time fire once.
bool RuleEngine::alreadyOn(size_t channel, int rule) const {
  const int own = sources_[static_cast<size_t>(sourceOfChannel(channel))].on;
  if (own != kNoRule && own != rule) return false;
  const Rule& r = rules_[static_cast<size_t>(rule)];
  for (size_t other = 0; other < kChannelCount; ++other) {
    const ChannelTracking& state = channels_[other];
    if (other != channel && state.hasFrequency && state.active == rule &&
        sources_[static_cast<size_t>(sourceOfChannel(other))].on == rule &&
        r.matches(state.hz, state.rxAntenna, state.txAntenna, state.tags)) {
      return true;
    }
  }
  return false;
}

}  // namespace bumblebxx
