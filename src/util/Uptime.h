#pragma once

#include <esp_timer.h>

#include <cstdint>

namespace bumblebxx {

// Seconds since boot. millis() / 1000 starts again at 0 after 49.7 days; this lasts 136 years.
inline uint32_t uptimeSeconds() { return static_cast<uint32_t>(esp_timer_get_time() / 1000000); }

}  // namespace bumblebxx
