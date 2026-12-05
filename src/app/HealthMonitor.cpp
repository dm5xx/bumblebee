#include "app/HealthMonitor.h"

#include <esp_system.h>

#include "util/Log.h"

namespace bumblebxx {

namespace {

const char* resetReasonText(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_POWERON: return "power on";
    case ESP_RST_EXT: return "external reset";
    case ESP_RST_SW: return "software restart";
    case ESP_RST_PANIC: return "crash (exception)";
    case ESP_RST_INT_WDT: return "interrupt watchdog";
    case ESP_RST_TASK_WDT: return "task watchdog";
    case ESP_RST_WDT: return "watchdog";
    case ESP_RST_DEEPSLEEP: return "deep sleep wakeup";
    case ESP_RST_BROWNOUT: return "brownout (power supply too weak)";
    case ESP_RST_SDIO: return "SDIO";
    default: return "unknown";
  }
}

}  // namespace

void HealthMonitor::begin(bool lowMemoryRestart) {
  lowMemoryRestart_ = lowMemoryRestart;
  loopTask_ = xTaskGetCurrentTaskHandle();
  resetReason_ = lowMemoryRestart ? "low memory (planned restart)" : resetReasonText(esp_reset_reason());
  BB_LOG("Reset reason: %s, free heap %u", resetReason_.c_str(), ESP.getFreeHeap());
  cpu_.begin();
}

void HealthMonitor::loop() {
  cpu_.loop();
  const uint32_t now = millis();
  if (now - lastCheckMs_ < 1000) return;
  lastCheckMs_ = now;

  const uint32_t freeHeap = ESP.getFreeHeap();
  const uint32_t largestBlock = ESP.getMaxAllocHeap();
  switch (guard_.update(freeHeap, largestBlock, quiet_.quiet(), now)) {
    case HeapGuard::Action::StartShedding:
      BB_LOG("Heap low (free %u, largest block %u): shedding web load", freeHeap, largestBlock);
      break;
    case HeapGuard::Action::StopShedding:
      BB_LOG("Heap recovered (free %u, largest block %u): normal operation", freeHeap, largestBlock);
      break;
    case HeapGuard::Action::RestartPending:
      BB_LOG("Heap critical (free %u, largest block %u): restarting at the next quiet moment", freeHeap, largestBlock);
      break;
    case HeapGuard::Action::Restart:
      BB_LOG("Heap critical (free %u, largest block %u): planned restart", freeHeap, largestBlock);
      restartHook_.beforeLowMemoryRestart(freeHeap, largestBlock);
      system_.scheduleReboot(100);
      break;
    case HeapGuard::Action::None:
      break;
  }
}

}  // namespace bumblebxx
