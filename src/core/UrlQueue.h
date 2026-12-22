#pragma once

#include <array>
#include <cstddef>
#include <deque>
#include <string>
#include <utility>
#include <vector>

#include "core/Channels.h"
#include "core/IUrlTrigger.h"

namespace bumblebxx {

// A URL call that waits its turn: a rule switching on (job), or a manual call (url, origin).
struct UrlRequest {
  bool isSwitch = false;
  std::string url;
  FireOrigin origin;
  SwitchJob job;
};

// Waiting URL calls of all sources, first in first out. Every source has its own share, so an unreachable device of
// one source never costs another source its only switch (the rule engine does not ask twice). A source over its share
// loses its oldest job whose channel has a newer one; the share is at least its channel count, so there always is one
// and the last job of a channel is never lost. Not one job per source: its channels may switch different devices.
class UrlQueue {
 public:
  static constexpr size_t kMinShare = 4;  // also the share of manual calls

  static constexpr size_t shareOf(SourceId source) {
    return channelsOf(source).count > kMinShare ? channelsOf(source).count : kMinShare;
  }

  // Returns true when a request had to give way; it is then in dropped.
  bool push(UrlRequest request, UrlRequest& dropped) {
    size_t waiting = 0;
    for (const UrlRequest& other : queue_) waiting += sameOwner(other, request) ? 1 : 0;
    const bool full = waiting >= (request.isSwitch ? shareOf(request.job.source) : kMinShare);
    queue_.push_back(std::move(request));
    if (!full) return false;
    const size_t victim = oldestReplaceable();
    dropped = std::move(queue_[victim]);
    queue_.erase(queue_.begin() + static_cast<std::ptrdiff_t>(victim));
    return true;
  }
  // Only when not empty().
  UrlRequest pop() {
    UrlRequest request = std::move(queue_.front());
    queue_.pop_front();
    return request;
  }
  bool empty() const { return queue_.empty(); }
  size_t size() const { return queue_.size(); }

  // The rule list changed: newIndex[old] is the rule's index now, -1 if it is gone.
  void renumber(const std::vector<int>& newIndex) {
    for (UrlRequest& request : queue_) {
      int& rule = request.job.rule;
      if (!request.isSwitch) continue;
      rule = rule >= 0 && static_cast<size_t>(rule) < newIndex.size() ? newIndex[static_cast<size_t>(rule)] : -1;
    }
  }

 private:
  static bool sameOwner(const UrlRequest& a, const UrlRequest& b) {
    return a.isSwitch == b.isSwitch && (!a.isSwitch || a.job.source == b.job.source);
  }
  // Among the requests of the newest one's owner: the oldest with a newer job for its channel, else the oldest.
  size_t oldestReplaceable() const {
    const UrlRequest& newest = queue_.back();
    size_t oldest = queue_.size() - 1;
    for (size_t i = queue_.size(); i-- > 0;) {
      if (sameOwner(queue_[i], newest)) oldest = i;
    }
    if (!newest.isSwitch) return oldest;
    for (size_t i = oldest; i < queue_.size(); ++i) {
      if (!sameOwner(queue_[i], newest)) continue;
      for (size_t later = i + 1; later < queue_.size(); ++later) {
        if (sameOwner(queue_[later], newest) && queue_[later].job.channel == queue_[i].job.channel) return i;
      }
    }
    return oldest;
  }

  std::deque<UrlRequest> queue_;
};

// The failed switch of every source: it stays until that source switches successfully, whatever the others do.
class SwitchFaults {
 public:
  void set(SourceId source, const FireResult& result) { faults_[static_cast<size_t>(source)] = result; }
  void clear(SourceId source) { faults_[static_cast<size_t>(source)] = FireResult(); }
  // The newest one still standing; sequence == 0 when there is none.
  const FireResult& latest() const {
    const FireResult* newest = &faults_[0];
    for (const FireResult& fault : faults_) {
      if (fault.sequence > newest->sequence) newest = &fault;
    }
    return *newest;
  }

 private:
  std::array<FireResult, kSourceCount> faults_;
};

}  // namespace bumblebxx
