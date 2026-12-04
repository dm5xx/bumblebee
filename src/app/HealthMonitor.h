#pragma once

#include <Arduino.h>

#include "app/CpuMonitor.h"
#include "core/HeapGuard.h"
#include "core/ISystem.h"

namespace bumblebxx {

// Watches the heap (core/HeapGuard): sheds web load when it runs low and restarts at a quiet moment when it
// stays critical. Also measures the CPU load and knows why the chip last reset.
class HealthMonitor : public IHealthStatus {
 public:
  HealthMonitor(ISystemControl& system, const IQuietCheck& quiet, IRestartHook& restartHook)
      : system_(system), quiet_(quiet), restartHook_(restartHook) {}

  // lowMemoryRestart: this boot follows the planned low-memory restart (app/LowMemoryRestart).
  void begin(bool lowMemoryRestart);
  void loop();

  // Simulation firmware (POST /api/sim-restart): run the planned low-memory restart as if the heap were critical.
  void simulateCriticalHeap() { guard_.forceCritical(); }

  bool shedding() const override { return guard_.shedding(); }
  bool lowMemoryRestart() const override { return lowMemoryRestart_; }

  uint32_t minFreeHeap() const { return ESP.getMinFreeHeap(); }
  const String& resetReason() const { return resetReason_; }
  CpuMonitor& cpu() { return cpu_; }
  const CpuMonitor& cpu() const { return cpu_; }

 private:
  ISystemControl& system_;
  const IQuietCheck& quiet_;
  IRestartHook& restartHook_;
  CpuMonitor cpu_;
  HeapGuard guard_;
  uint32_t lastCheckMs_ = 0;
  bool lowMemoryRestart_ = false;
  String resetReason_;
};

}  // namespace bumblebxx
