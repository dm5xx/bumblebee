#include "core/SwitchSequencer.h"

namespace bumblebee {

SwitchSequencer::Step SwitchSequencer::begin(const SwitchJob& job) {
  job_ = job;
  skipped_ = false;
  // Switching off and on again the same URLs would only toggle the same device.
  const bool sameUrls = on_.onUrl == job.onUrl && on_.offUrl == job.offUrl;
  if (!hasOn_ || on_.offUrl.empty() || sameUrls) return onStep();

  phase_ = Phase::Off;
  Step step;
  step.valid = true;
  step.url = on_.offUrl;
  step.origin = FireOrigin{on_.rule, job.slice, true};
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

SwitchSequencer::Step SwitchSequencer::onStep() {
  phase_ = Phase::On;
  // The ON call may fail half way, so the rule counts as on and gets its OFF next time.
  on_ = job_;
  hasOn_ = true;
  Step step;
  step.valid = true;
  step.url = job_.onUrl;
  step.origin = FireOrigin{job_.rule, job_.slice, false};
  return step;
}

}  // namespace bumblebee
