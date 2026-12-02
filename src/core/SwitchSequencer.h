#pragma once

#include <string>

#include "core/IUrlTrigger.h"

namespace bumblebee {

// Runs one SwitchJob at a time as up to two URL calls: the OFF URL of the rule that is on, then
// the ON URL of the new rule. The OFF step is chosen when the job starts, so queued jobs see the
// outcome of earlier ones. If OFF fails the ON call is skipped and the old rule stays on.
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

  // The job ended without its ON call because OFF failed.
  bool onSkipped() const { return skipped_; }
  const SwitchJob& job() const { return job_; }
  // The rule whose OFF URL failed (when onSkipped()).
  int offRule() const { return on_.rule; }

 private:
  enum class Phase { Idle, Off, On };

  Step onStep();

  Phase phase_ = Phase::Idle;
  SwitchJob job_;
  bool skipped_ = false;
  bool hasOn_ = false;
  SwitchJob on_;  // the rule that is switched on
};

}  // namespace bumblebee
