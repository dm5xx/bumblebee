#include "core/RuleEngine.h"

namespace bumblebee {

RuleEngine::RuleEngine(IUrlTrigger& trigger, uint32_t debounceMs) : trigger_(trigger), debounceMs_(debounceMs) {}

void RuleEngine::setRules(const RuleList& rules, uint32_t nowMs) {
  for (size_t slice = 0; slice < kSliceCount; ++slice) {
    SliceTracking& state = slices_[slice];
    int remapped = kNoRule;
    if (state.active != kNoRule) {
      const Rule& previous = rules_[static_cast<size_t>(state.active)];
      for (size_t i = 0; i < rules.size(); ++i) {
        if (rules[i].sameTarget(previous) && rules[i].appliesTo(slice)) {
          remapped = static_cast<int>(i);
          break;
        }
      }
    }
    state.active = remapped;
    state.pending = kNoRule;
  }
  rules_ = rules;
  for (size_t slice = 0; slice < kSliceCount; ++slice) {
    if (slices_[slice].hasFrequency) evaluate(slice, nowMs);
  }
}

void RuleEngine::onFrequency(size_t slice, uint32_t hz, uint32_t nowMs, const std::string& rxAntenna,
                             const std::string& txAntenna) {
  if (slice >= kSliceCount) return;
  SliceTracking& state = slices_[slice];
  state.hasFrequency = true;
  state.hz = hz;
  state.rxAntenna = rxAntenna;
  state.txAntenna = txAntenna;
  evaluate(slice, nowMs);
}

void RuleEngine::onSliceLost(size_t slice) {
  if (slice < kSliceCount) slices_[slice] = SliceTracking();
}

void RuleEngine::onSourceLost() {
  for (SliceTracking& state : slices_) state = SliceTracking();
  setTransmitting(false);
}

void RuleEngine::tick(uint32_t nowMs) {
  for (size_t slice = 0; slice < kSliceCount; ++slice) {
    SliceTracking& state = slices_[slice];
    if (state.pending == kNoRule) continue;
    if (static_cast<uint32_t>(nowMs - state.pendingSinceMs) < debounceMs_) continue;

    state.active = state.pending;
    state.pending = kNoRule;
    const Rule& rule = rules_[static_cast<size_t>(state.active)];
    const std::string onUrl = expandUrl(rule.url);
    if (onUrl.empty() || otherSliceInRule(slice, state.active)) continue;
    if (protect_ && transmitting_) {
      held_ = true;
    } else {
      trigger_.switchTo(SwitchJob{state.active, static_cast<int>(slice), onUrl, expandUrl(rule.offUrl)});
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
  if (!enabled) held_ = false;
}

void RuleEngine::setTransmitting(bool transmitting) {
  transmitting_ = transmitting;
  if (!transmitting) held_ = false;
}

int RuleEngine::findRule(size_t slice) const {
  const SliceTracking& state = slices_[slice];
  for (size_t i = 0; i < rules_.size(); ++i) {
    if (rules_[i].appliesTo(slice) && rules_[i].matches(state.hz, state.rxAntenna, state.txAntenna)) {
      return static_cast<int>(i);
    }
  }
  return kNoRule;
}

void RuleEngine::evaluate(size_t slice, uint32_t nowMs) {
  SliceTracking& state = slices_[slice];
  const int match = findRule(slice);
  if (match == kNoRule || match == state.active) {
    state.pending = kNoRule;
    return;
  }
  if (match != state.pending) {
    state.pending = match;
    state.pendingSinceMs = nowMs;
  }
}

// Only slices that already settled in the rule count, so slices arriving at the same time fire once.
bool RuleEngine::otherSliceInRule(size_t slice, int rule) const {
  const Rule& r = rules_[static_cast<size_t>(rule)];
  for (size_t other = 0; other < kSliceCount; ++other) {
    const SliceTracking& state = slices_[other];
    if (other != slice && state.hasFrequency && state.active == rule &&
        r.matches(state.hz, state.rxAntenna, state.txAntenna)) {
      return true;
    }
  }
  return false;
}

}  // namespace bumblebee
