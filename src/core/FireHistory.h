#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>

#include "core/IUrlTrigger.h"

namespace bumblebxx {

// The most recent URL calls made by rules, plus the latest result per URL. RAM only.
class FireHistory {
 public:
  static constexpr size_t kRecentCount = 10;
  // Bounds the per-URL results; more than the rules can hold, so edits do not evict live URLs.
  static constexpr size_t kMaxUrls = 48;

  void record(const FireResult& result);

  // Newest last.
  const std::deque<FireResult>& recent() const { return recent_; }
  // nullptr when the URL was not called since boot.
  const FireResult* lastFor(const std::string& url) const;
  // Changes with every recorded call.
  uint32_t sequence() const { return sequence_; }

 private:
  std::deque<FireResult> recent_;
  std::deque<FireResult> byUrl_;  // oldest first
  uint32_t sequence_ = 0;
};

}  // namespace bumblebxx
