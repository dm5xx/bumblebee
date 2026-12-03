#pragma once

#include <cstdint>

namespace bumblebxx {

// Estimates the load of both cores from the time their FreeRTOS idle tasks get to run (the
// framework is built without run-time stats), and the longest pass through loop().
class CpuMonitor {
 public:
  static constexpr int kCores = 2;

  struct Report {
    uint8_t averagePercent[kCores] = {};
    uint8_t peakPercent[kCores] = {};  // busiest second
    uint32_t maxPassUs = 0;
    uint32_t passesPerS = 0;
  };

  void begin();
  // Call once per loop() pass.
  void loop();

  // Load during the last full second.
  uint8_t loadPercent(int core) const { return lastPercent_[core]; }
  // Longest loop() pass in the current and the previous report window.
  uint32_t recentMaxPassUs() const { return maxPassUs_ > previousMaxPassUs_ ? maxPassUs_ : previousMaxPassUs_; }

  // Values since the previous call; starts a new window.
  Report takeReport();

 private:
  static uint8_t percentBusy(uint32_t idleUs, uint32_t elapsedUs);

  uint32_t lastPassUs_ = 0;
  bool firstPass_ = true;  // the first loop() pass only starts the pass timing (setup() is not a pass)
  uint32_t passes_ = 0;
  uint32_t maxPassUs_ = 0;
  uint32_t previousMaxPassUs_ = 0;

  uint32_t secondStartUs_ = 0;
  uint32_t secondIdleUs_[kCores] = {};
  uint8_t lastPercent_[kCores] = {};
  uint8_t peakPercent_[kCores] = {};

  uint32_t reportStartUs_ = 0;
  uint32_t reportIdleUs_[kCores] = {};
};

}  // namespace bumblebxx
