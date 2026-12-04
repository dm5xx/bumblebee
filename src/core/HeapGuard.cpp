#include "core/HeapGuard.h"

namespace bumblebxx {

HeapGuard::Action HeapGuard::update(uint32_t freeHeap, uint32_t largestBlock, bool quiet, uint32_t nowMs) {
  if (restarted_) return Action::None;

  if (!restartPending_) {
    const bool critical = forced_ || freeHeap < kCriticalFree || largestBlock < kCriticalBlock;
    if (!critical) {
      critical_ = false;
    } else if (!critical_) {
      critical_ = true;
      criticalSinceMs_ = nowMs;
    } else if (nowMs - criticalSinceMs_ >= kCriticalForMs) {
      // Once decided, the restart stays: a heap that was this low is not trusted any more.
      restartPending_ = true;
      pendingSinceMs_ = nowMs;
      shedding_ = true;
      if (!quiet) return Action::RestartPending;
    }
  }
  if (restartPending_ && (quiet || nowMs - pendingSinceMs_ >= kMaxQuietWaitMs)) {
    restarted_ = true;
    return Action::Restart;
  }

  if (!shedding_ && (freeHeap < kShedBelowFree || largestBlock < kShedBelowBlock)) {
    shedding_ = true;
    return Action::StartShedding;
  }
  if (shedding_ && !restartPending_ && freeHeap >= kRecoverFree && largestBlock >= kRecoverBlock) {
    shedding_ = false;
    return Action::StopShedding;
  }
  return Action::None;
}

}  // namespace bumblebxx
