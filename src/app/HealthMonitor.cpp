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

void HealthMonitor::begin() {
  resetReason_ = resetReasonText(esp_reset_reason());
  BB_LOG("Reset reason: %s, free heap %u", resetReason_.c_str(), ESP.getFreeHeap());
  cpu_.begin();
}

void HealthMonitor::loop() {
  cpu_.loop();
  const uint32_t now = millis();
  if (now - lastCheckMs_ < 1000) return;
  lastCheckMs_ = now;

  const uint32_t freeHeap = ESP.getFreeHeap();

  if (freeHeap >= kCriticalFreeHeap) {
    low_ = false;
    return;
  }
  if (!low_) {
    low_ = true;
    lowSinceMs_ = now;
    BB_LOG("Heap critically low: %u bytes", freeHeap);
  } else if (!rebootRequested_ && now - lowSinceMs_ >= kCriticalDurationMs) {
    rebootRequested_ = true;
    BB_LOG("Heap low for %lu s, rebooting", static_cast<unsigned long>(kCriticalDurationMs / 1000));
    system_.scheduleReboot(100);
  }
}

}  // namespace bumblebxx
