#include "core/RuleEngine.h"

namespace bumblebxx {

RuleEngine::RuleEngine(IUrlTrigger& trigger, uint32_t debounceMs) : trigger_(trigger), debounceMs_(debounceMs) {}

void RuleEngine::setRules(const RuleList& rules, uint32_t nowMs) {
  for (size_t channel = 0; channel < kChannelCount; ++channel) {
    ChannelTracking& state = channels_[channel];
    int remapped = kNoRule;
    if (state.active != kNoRule) {
      const Rule& previous = rules_[static_cast<size_t>(state.active)];
      for (size_t i = 0; i < rules.size(); ++i) {
        if (rules[i].sameTarget(previous) && rules[i].appliesTo(channel)) {
          remapped = static_cast<int>(i);
          break;
        }
      }
    }
    state.active = remapped;
    state.pending = kNoRule;
  }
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
    const Rule& rule = rules_[static_cast<size_t>(state.active)];
    const std::string onUrl = expandUrl(rule.url);
    if (onUrl.empty() || otherChannelInRule(channel, state.active)) continue;
    const SourceId source = sourceOfChannel(channel);
    SourceTracking& owner = sources_[static_cast<size_t>(source)];
    if (protect_ && owner.transmitting) {
      owner.held = true;
    } else {
      trigger_.switchTo(SwitchJob{state.active, static_cast<int>(channel), onUrl, expandUrl(rule.offUrl), source});
    }
  }
}

std::string RuleEngine::expandUrl(const std::string& url) const {
  std::string expanded, error;
  if (url.empty() || !expandPlaceholders(url, placeholders_, expanded, error)) return "";
  return expanded;
}

void RuleEngine::setHotSwitchProtect(bool enabled) {
  protect_ = enabled;
  if (!enabled) {
    for (SourceTracking& source : sources_) source.held = false;
  }
}

void RuleEngine::setTransmitting(SourceId source, bool transmitting) {
  SourceTracking& state = sources_[static_cast<size_t>(source)];
  state.transmitting = transmitting;
  if (!transmitting) state.held = false;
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

// Only channels that already settled in the rule count, so channels arriving at the same time fire once.
bool RuleEngine::otherChannelInRule(size_t channel, int rule) const {
  const Rule& r = rules_[static_cast<size_t>(rule)];
  for (size_t other = 0; other < kChannelCount; ++other) {
    const ChannelTracking& state = channels_[other];
    if (other != channel && state.hasFrequency && state.active == rule &&
        r.matches(state.hz, state.rxAntenna, state.txAntenna, state.tags)) {
      return true;
    }
  }
  return false;
}

}  // namespace bumblebxx
