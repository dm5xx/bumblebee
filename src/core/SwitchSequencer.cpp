#include "core/SwitchSequencer.h"

namespace bumblebxx {

SwitchSequencer::Step SwitchSequencer::begin(const SwitchJob& job) {
  job_ = job;
  skipped_ = false;
  const OnState& current = on(job.source);
  // Switching off and on again the same URLs would only toggle the same device.
  const bool sameUrls = current.job.onUrl == job.onUrl && current.job.offUrl == job.offUrl;
  if (!current.valid || current.job.offUrl.empty() || sameUrls) return onStep();

  phase_ = Phase::Off;
  Step step;
  step.valid = true;
  step.url = current.job.offUrl;
  step.origin = FireOrigin{current.job.rule, job.channel, true};
  return step;
}

SwitchSequencer::Step SwitchSequencer::finished(bool ok) {
  if (phase_ == Phase::Off) {
    if (ok) return onStep();
    skipped_ = true;
  }
  phase_ = Phase::Idle;
  return Step();
}

void SwitchSequencer::renumber(const std::vector<int>& newIndex) {
  const auto move = [&newIndex](int& rule) {
    rule = rule >= 0 && static_cast<size_t>(rule) < newIndex.size() ? newIndex[static_cast<size_t>(rule)] : -1;
  };
  for (OnState& state : on_) move(state.job.rule);
  move(job_.rule);
}

SwitchSequencer::Step SwitchSequencer::onStep() {
  phase_ = Phase::On;
  // The ON call may fail half way, so the rule counts as on and gets its OFF next time.
  OnState& current = on(job_.source);
  current.job = job_;
  current.valid = true;
  Step step;
  step.valid = true;
  step.url = job_.onUrl;
  step.origin = FireOrigin{job_.rule, job_.channel, false};
  return step;
}

}  // namespace bumblebxx
