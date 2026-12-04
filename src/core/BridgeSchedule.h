#pragma once

#include <cstdint>

namespace bumblebxx {

// When a bridge sends its value unasked: at once on a change or when nothing was sent yet, otherwise every interval.
class BridgeSchedule {
 public:
  void reset() { announced_ = false; }
  // True when the bridge should send now; then counts as sent at nowMs.
  bool due(bool changed, uint32_t nowMs, uint32_t intervalMs) {
    if (!changed && announced_ && nowMs - lastMs_ < intervalMs) return false;
    lastMs_ = nowMs;
    announced_ = true;
    return true;
  }

 private:
  uint32_t lastMs_ = 0;
  bool announced_ = false;
};

}  // namespace bumblebxx
