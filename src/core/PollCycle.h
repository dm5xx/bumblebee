#pragma once

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// Round-robin polling of a rig, shared by the CI-V and serial CAT clients (core/CivRigClient, core/CatRigClient):
// one query waits for its answer at a time, the next one follows after the poll interval. A query the rig refuses
// or does not answer kMaxMisses times in a row is reported to the client, which may drop() it; a query that was
// answered once is supported and never reported again (collisions and noise also cost answers), and a dropped one is
// tried again every kRetryMs. Queries are the client's enum values 0..N-1. One query can have priority: it is sent in every second slot, the others share the
// slots in between (transmit state: hotswitch protect must know it before a rule's debounce time is over).
template <size_t N>
class PollCycle {
 public:
  static constexpr uint8_t kMaxMisses = 3;
  // An answer may take this long even when the poll interval is shorter: at 4800 baud a Kenwood IF answer alone is
  // on the line for 87 ms, and rigs answer late while they are busy.
  static constexpr uint32_t kAnswerTimeoutMs = 300;
  static constexpr uint32_t kRetryMs = 30000;

  static constexpr int kNoPriority = -1;

  // supported(query) -> bool decides which queries are polled; the first poll is due at once and is the first
  // query of the round, the priority query follows.
  template <typename Supported>
  void reset(uint32_t nowMs, uint32_t intervalMs, Supported supported, int priority = kNoPriority) {
    for (size_t i = 0; i < N; ++i) {
      supported_[i] = supported(i);
      dropped_[i] = proven_[i] = false;
      misses_[i] = 0;
    }
    priority_ = priority;
    priorityTurn_ = false;
    pending_ = false;
    next_ = 0;
    recheck_ = kNone;
    rechecked_ = false;
    lastRetryMs_ = nowMs;
    lastPollMs_ = nowMs - intervalMs;
  }

  bool pending() const { return pending_; }
  // The query sent last; meaningful while pending().
  size_t pendingQuery() const { return pendingQuery_; }
  bool supported(size_t query) const { return supported_[query]; }
  void drop(size_t query) {
    supported_[query] = false;
    dropped_[query] = true;
    misses_[query] = 0;
  }
  // The value of this query changed and needs a second reading (core/Confirmed): read it before the rest of the
  // round. Every second slot of the round at most, so a rig that changes all the time does not starve the others.
  void recheck(size_t query) {
    if (!rechecked_) recheck_ = static_cast<int>(query);
  }

  // The pending query got its answer.
  void answered() {
    pending_ = false;
    misses_[pendingQuery_] = 0;
    proven_[pendingQuery_] = true;
  }
  // The rig acknowledged or closed the pending query without an answer that counts either way.
  void settle() { pending_ = false; }
  // The rig refused the pending query. True when that was the kMaxMisses-th refusal or miss in a row: one proves
  // nothing ("not now", a collision or a transmission error look the same).
  bool refused() {
    if (!pending_) return false;
    pending_ = false;
    return missed();
  }
  // Call once per pass: the interval (at least kAnswerTimeoutMs) is over without an answer. Misses count only while the rig answers at all
  // (heard); a silent rig is a lost link instead. True when pendingQuery() is now due to be dropped.
  bool timedOut(uint32_t nowMs, uint32_t intervalMs, bool heard) {
    const uint32_t timeoutMs = intervalMs > kAnswerTimeoutMs ? intervalMs : kAnswerTimeoutMs;
    if (!pending_ || nowMs - lastPollMs_ < timeoutMs) return false;
    pending_ = false;
    return heard && missed();
  }
  // The next supported query when one is due (it is then pending), -1 otherwise.
  int next(uint32_t nowMs, uint32_t intervalMs) {
    if (pending_ || nowMs - lastPollMs_ < intervalMs) return -1;
    if (nowMs - lastRetryMs_ >= kRetryMs) retryDropped(nowMs);
    const bool hasPriority = priority_ >= 0 && supported_[priority_];
    if (hasPriority && priorityTurn_) {
      priorityTurn_ = false;
      return send(static_cast<size_t>(priority_), nowMs);
    }
    if (recheck_ != kNone && supported_[recheck_]) {
      const size_t query = static_cast<size_t>(recheck_);
      recheck_ = kNone;
      rechecked_ = priorityTurn_ = true;
      return send(query, nowMs);
    }
    recheck_ = kNone;
    rechecked_ = false;
    for (size_t i = 0; i < N; ++i) {
      const size_t query = (next_ + i) % N;
      if (!supported_[query] || (hasPriority && query == static_cast<size_t>(priority_))) continue;
      next_ = (query + 1) % N;
      priorityTurn_ = true;
      return send(query, nowMs);
    }
    return hasPriority ? send(static_cast<size_t>(priority_), nowMs) : -1;  // only the priority query is left
  }

 private:
  static constexpr int kNone = -1;

  bool missed() {
    if (proven_[pendingQuery_]) return false;
    return ++misses_[pendingQuery_] >= kMaxMisses;
  }
  // One dropped query gets one more chance; without an answer it is dropped again at once.
  void retryDropped(uint32_t nowMs) {
    lastRetryMs_ = nowMs;
    for (size_t i = 0; i < N; ++i) {
      const size_t query = (nextRetry_ + i) % N;
      if (!dropped_[query]) continue;
      nextRetry_ = (query + 1) % N;
      dropped_[query] = false;
      supported_[query] = true;
      misses_[query] = kMaxMisses - 1;
      return;
    }
  }
  int send(size_t query, uint32_t nowMs) {
    pending_ = true;
    pendingQuery_ = query;
    lastPollMs_ = nowMs;
    return static_cast<int>(query);
  }

  bool supported_[N] = {};
  bool dropped_[N] = {};
  bool proven_[N] = {};
  uint8_t misses_[N] = {};
  bool pending_ = false;
  size_t pendingQuery_ = 0;
  size_t next_ = 0;
  int priority_ = kNoPriority;
  bool priorityTurn_ = false;
  uint32_t lastPollMs_ = 0;
  uint32_t lastRetryMs_ = 0;
  size_t nextRetry_ = 0;
  int recheck_ = kNone;
  bool rechecked_ = false;
};

}  // namespace bumblebxx
