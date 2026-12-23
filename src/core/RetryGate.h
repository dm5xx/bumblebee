#pragma once

#include <cstdint>

namespace bumblebxx {

// Wait after a failure before the next attempt. Safe at every uptime: a gate that never failed is open, and a
// failure long ago does not block (a deadline in a uint32_t, left at 0 and compared with int32_t(now - deadline) < 0,
// reads as "in the future" from day 24.86 to day 49.7 of uptime).
class RetryGate {
 public:
  void fail(uint32_t nowMs) {
    failed_ = true;
    failedAtMs_ = nowMs;
  }
  void clear() { failed_ = false; }
  // True while the wait after the last failure runs.
  bool waiting(uint32_t nowMs, uint32_t waitMs) {
    if (!failed_) return false;
    if (nowMs - failedAtMs_ < waitMs) return true;
    failed_ = false;
    return false;
  }

 private:
  bool failed_ = false;
  uint32_t failedAtMs_ = 0;
};

}  // namespace bumblebxx
