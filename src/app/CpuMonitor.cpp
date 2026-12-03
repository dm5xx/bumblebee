#include "app/CpuMonitor.h"

#include <Arduino.h>
#include <esp_freertos_hooks.h>
#include <esp_timer.h>

#include "util/Log.h"

namespace bumblebxx {

namespace {

// A longer gap between two idle hook calls means another task or a long interrupt ran.
constexpr uint32_t kIdleGapUs = 200;

volatile uint32_t idleUs[CpuMonitor::kCores];
uint32_t lastIdleCallUs[CpuMonitor::kCores];

uint32_t nowUs() { return static_cast<uint32_t>(esp_timer_get_time()); }

template <int Core>
bool idleHook() {
  const uint32_t now = nowUs();
  const uint32_t gap = now - lastIdleCallUs[Core];
  if (gap < kIdleGapUs) idleUs[Core] += gap;
  lastIdleCallUs[Core] = now;
  // false keeps the idle task spinning instead of sleeping until the next interrupt, so the
  // whole idle time passes through this hook.
  return false;
}

}  // namespace

void CpuMonitor::begin() {
  if (esp_register_freertos_idle_hook_for_cpu(&idleHook<0>, 0) != ESP_OK ||
      esp_register_freertos_idle_hook_for_cpu(&idleHook<1>, 1) != ESP_OK) {
    BB_LOG("CPU load measurement unavailable");
  }
  lastPassUs_ = secondStartUs_ = reportStartUs_ = nowUs();
  for (int core = 0; core < kCores; ++core) secondIdleUs_[core] = reportIdleUs_[core] = idleUs[core];
}

void CpuMonitor::loop() {
  const uint32_t now = nowUs();
  const uint32_t pass = now - lastPassUs_;
  lastPassUs_ = now;
  if (firstPass_) {
    firstPass_ = false;
    return;
  }
  ++passes_;
  if (pass > maxPassUs_) maxPassUs_ = pass;

  const uint32_t elapsed = now - secondStartUs_;
  if (elapsed < 1000000) return;
  secondStartUs_ = now;
  for (int core = 0; core < kCores; ++core) {
    const uint32_t idle = idleUs[core];
    lastPercent_[core] = percentBusy(idle - secondIdleUs_[core], elapsed);
    secondIdleUs_[core] = idle;
    if (lastPercent_[core] > peakPercent_[core]) peakPercent_[core] = lastPercent_[core];
  }
}

CpuMonitor::Report CpuMonitor::takeReport() {
  const uint32_t now = nowUs();
  const uint32_t elapsed = now - reportStartUs_;
  Report report;
  for (int core = 0; core < kCores; ++core) {
    const uint32_t idle = idleUs[core];
    report.averagePercent[core] = percentBusy(idle - reportIdleUs_[core], elapsed);
    report.peakPercent[core] = peakPercent_[core];
    reportIdleUs_[core] = idle;
    peakPercent_[core] = 0;
  }
  report.maxPassUs = maxPassUs_;
  report.passesPerS = elapsed == 0 ? 0 : static_cast<uint32_t>(static_cast<uint64_t>(passes_) * 1000000 / elapsed);

  reportStartUs_ = now;
  previousMaxPassUs_ = maxPassUs_;
  maxPassUs_ = 0;
  passes_ = 0;
  return report;
}

uint8_t CpuMonitor::percentBusy(uint32_t idleUs, uint32_t elapsedUs) {
  if (elapsedUs == 0 || idleUs >= elapsedUs) return 0;
  return static_cast<uint8_t>(100 - static_cast<uint64_t>(idleUs) * 100 / elapsedUs);
}

}  // namespace bumblebxx
