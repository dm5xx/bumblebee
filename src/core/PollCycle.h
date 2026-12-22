#pragma once

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// Round-robin polling of a rig, shared by the CI-V and serial CAT clients (core/CivRigClient, core/CatRigClient):
// one query waits for its answer at a time, the next one follows after the poll interval. A query the rig refuses
// or does not answer kMaxMisses times in a row is reported to the client, which may drop() it. Queries are the
// client's enum values 0..N-1. One query can have priority: it is sent in every second slot, the others share the
// slots in between (transmit state: hotswitch protect must know it before a rule's debounce time is over).
template <size_t N>
class PollCycle {
 public:
  static constexpr uint8_t kMaxMisses = 3;

  static constexpr int kNoPriority = -1;

  // supported(query) -> bool decides which queries are polled; the first poll is due at once and is the first
  // query of the round, the priority query follows.
  template <typename Supported>
  void reset(uint32_t nowMs, uint32_t intervalMs, Supported supported, int priority = kNoPriority) {
    for (size_t i = 0; i < N; ++i) {
      supported_[i] = supported(i);
      misses_[i] = 0;
    }
    priority_ = priority;
    priorityTurn_ = false;
    pending_ = false;
    next_ = 0;
    lastPollMs_ = nowMs - intervalMs;
  }

  bool pending() const { return pending_; }
  // The query sent last; meaningful while pending().
  size_t pendingQuery() const { return pendingQuery_; }
  bool supported(size_t query) const { return supported_[query]; }
  void drop(size_t query) {
    supported_[query] = false;
    misses_[query] = 0;
  }

  // The pending query got its answer.
  void answered() {
    pending_ = false;
    misses_[pendingQuery_] = 0;
  }
  // The rig acknowledged or closed the pending query without an answer that counts either way.
  void settle() { pending_ = false; }
  // The rig refused the pending query. True when that was the kMaxMisses-th refusal or miss in a row: one proves
  // nothing ("not now", a collision or a transmission error look the same).
  bool refused() {
    if (!pending_) return false;
    pending_ = false;
    return ++misses_[pendingQuery_] >= kMaxMisses;
  }
  // Call once per pass: the interval is over without an answer. Misses count only while the rig answers at all
  // (heard); a silent rig is a lost link instead. True when pendingQuery() is now due to be dropped.
  bool timedOut(uint32_t nowMs, uint32_t intervalMs, bool heard) {
    if (!pending_ || nowMs - lastPollMs_ < intervalMs) return false;
    pending_ = false;
    return heard && ++misses_[pendingQuery_] >= kMaxMisses;
  }
  // The next supported query when one is due (it is then pending), -1 otherwise.
  int next(uint32_t nowMs, uint32_t intervalMs) {
    if (pending_ || nowMs - lastPollMs_ < intervalMs) return -1;
    const bool hasPriority = priority_ >= 0 && supported_[priority_];
    if (hasPriority && priorityTurn_) {
      priorityTurn_ = false;
      return send(static_cast<size_t>(priority_), nowMs);
    }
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
  int send(size_t query, uint32_t nowMs) {
    pending_ = true;
    pendingQuery_ = query;
    lastPollMs_ = nowMs;
    return static_cast<int>(query);
  }

  bool supported_[N] = {};
  uint8_t misses_[N] = {};
  bool pending_ = false;
  size_t pendingQuery_ = 0;
  size_t next_ = 0;
  int priority_ = kNoPriority;
  bool priorityTurn_ = false;
  uint32_t lastPollMs_ = 0;
};

}  // namespace bumblebxx
