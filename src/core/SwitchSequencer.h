#pragma once

#include <string>

#include "core/IUrlTrigger.h"

namespace bumblebxx {

// Runs one SwitchJob at a time as up to two URL calls: the OFF URL of the rule that is on for the
// job's source, then the ON URL of the new rule. The OFF step is chosen when the job starts, so
// queued jobs see the outcome of earlier ones. If OFF fails the ON call is skipped and the old
// rule stays on.
class SwitchSequencer {
 public:
  struct Step {
    bool valid = false;
    std::string url;
    FireOrigin origin;
  };

  Step begin(const SwitchJob& job);
  // Reports the outcome of the step returned last; returns the next step, or an invalid step
  // when the job is done.
  Step finished(bool ok);

  // Rule switched on for the source, -1 if none; assumeOn() sets it without a call (after a restart).
  int onRule(SourceId source) const { return on(source).valid ? on(source).job.rule : -1; }
  void assumeOn(const SwitchJob& job) { on(job.source) = OnState{true, job}; }

  // The job ended without its ON call because OFF failed.
  bool onSkipped() const { return skipped_; }
  const SwitchJob& job() const { return job_; }
  // The rule whose OFF URL failed (when onSkipped()).
  int offRule() const { return on(job_.source).job.rule; }

 private:
  enum class Phase { Idle, Off, On };
  struct OnState {
    bool valid = false;
    SwitchJob job;  // the rule that is switched on
  };

  Step onStep();
  OnState& on(SourceId source) { return on_[static_cast<size_t>(source)]; }
  const OnState& on(SourceId source) const { return on_[static_cast<size_t>(source)]; }

  Phase phase_ = Phase::Idle;
  SwitchJob job_;
  bool skipped_ = false;
  OnState on_[kSourceCount];
};

}  // namespace bumblebxx
