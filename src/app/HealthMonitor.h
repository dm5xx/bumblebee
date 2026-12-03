#pragma once

#include <Arduino.h>

#include "app/CpuMonitor.h"
#include "core/ISystem.h"

namespace bumblebxx {

// Tracks heap usage and reboots if the heap stays critically low, which otherwise
// ends in random allocation failures.
class HealthMonitor {
 public:
  static constexpr uint32_t kCriticalFreeHeap = 16384;
  static constexpr uint32_t kCriticalDurationMs = 5000;

  explicit HealthMonitor(ISystemControl& system) : system_(system) {}

  void begin();
  void loop();

  uint32_t minFreeHeap() const { return ESP.getMinFreeHeap(); }
  const String& resetReason() const { return resetReason_; }
  CpuMonitor& cpu() { return cpu_; }
  const CpuMonitor& cpu() const { return cpu_; }

 private:
  ISystemControl& system_;
  CpuMonitor cpu_;
  uint32_t lastCheckMs_ = 0;
  uint32_t lowSinceMs_ = 0;
  bool low_ = false;
  bool rebootRequested_ = false;
  String resetReason_;
};

}  // namespace bumblebxx
