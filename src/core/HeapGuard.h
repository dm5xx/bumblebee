#pragma once

#include <cstdint>

namespace bumblebxx {

// Two-stage reaction to a low heap (user decision 2026-12-04), so the user ideally notices nothing:
// 1. Shedding: the web side does less (slower live updates, no new live clients, short idle timeout, no large
//    POSTs) while radio following and URL switching go on. Ends with hysteresis once the heap recovered.
// 2. Planned restart: when the heap stays critical, restart at a quiet moment (no TX, no switching, no rule
//    waiting in its debounce, nothing to save), at the latest after kMaxQuietWaitMs.
// The largest free block counts as much as the free total: a fragmented heap fails allocations early.
class HeapGuard {
 public:
  static constexpr uint32_t kShedBelowFree = 40960;
  static constexpr uint32_t kShedBelowBlock = 16384;
  static constexpr uint32_t kRecoverFree = 49152;
  static constexpr uint32_t kRecoverBlock = 20480;
  static constexpr uint32_t kCriticalFree = 16384;
  static constexpr uint32_t kCriticalBlock = 8192;
  static constexpr uint32_t kCriticalForMs = 5000;
  static constexpr uint32_t kMaxQuietWaitMs = 45000;

  enum class Action { None, StartShedding, StopShedding, RestartPending, Restart };

  // Call about once a second. quiet: nothing would be disturbed by a restart right now.
  Action update(uint32_t freeHeap, uint32_t largestBlock, bool quiet, uint32_t nowMs);

  // Simulation/test only: from now on the heap counts as critical whatever it reads, so the whole path
  // (5 s critical, quiet wait, memo, restart) runs as with a real low heap.
  void forceCritical() { forced_ = true; }

  bool shedding() const { return shedding_; }
  bool restartPending() const { return restartPending_; }

 private:
  bool shedding_ = false;
  bool critical_ = false;
  uint32_t criticalSinceMs_ = 0;
  bool restartPending_ = false;
  uint32_t pendingSinceMs_ = 0;
  bool restarted_ = false;
  bool forced_ = false;
};

}  // namespace bumblebxx
