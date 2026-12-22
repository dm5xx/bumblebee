#include "app/LowMemoryRestart.h"

#include <Arduino.h>
#include <esp_attr.h>
#include <esp_system.h>

#include <cstring>

#include "core/RestartMemo.h"
#include "util/Log.h"
#include "util/Uptime.h"

namespace bumblebxx {

namespace {

// Raw bytes on purpose: a RestartMemo object would be zeroed by its constructor at every boot. Random content
// after power-on is caught by the magic and the checksum.
RTC_NOINIT_ATTR uint32_t rtcMemo[(sizeof(RestartMemo) + 3) / 4];

}  // namespace

bool LowMemoryRestart::resumeAfterBoot(uint32_t nowMs) {
  RestartMemo memo;
  memcpy(&memo, rtcMemo, sizeof(memo));
  memset(rtcMemo, 0, sizeof(rtcMemo));  // used once
  if (esp_reset_reason() != ESP_RST_SW || !restartMemoValid(memo)) return false;

  if (memo.rulesFingerprint != rulesFingerprint(rules_.rules())) {
    BB_LOG("Planned restart: rules changed, active rules not resumed");
    return true;
  }
  // The device behind the URLs still has these rules on: their OFF URL comes before the next ON.
  for (size_t i = 0; i < kSourceCount; ++i) {
    const int rule = memo.switchedOn[i];
    if (rule < 0 || static_cast<size_t>(rule) >= rules_.rules().size()) continue;
    const Rule& on = rules_.rules()[static_cast<size_t>(rule)];
    trigger_.assumeOn(SwitchJob{rule, -1, rules_.expandUrl(on.url), rules_.expandUrl(on.offUrl), static_cast<SourceId>(i)});
  }
  unsigned resumed = 0;
  for (size_t channel = 0; channel < kChannelCount; ++channel) {
    if (memo.activeRule[channel] < 0) continue;
    rules_.resumeActive(channel, memo.activeRule[channel], nowMs + kResumeWindowMs);
    ++resumed;
  }
  BB_LOG("Planned restart (heap was %lu free, largest block %lu, after %lu s): %u active rules resume",
         static_cast<unsigned long>(memo.freeHeap), static_cast<unsigned long>(memo.largestBlock),
         static_cast<unsigned long>(memo.uptimeS), resumed);
  return true;
}

void LowMemoryRestart::beforeLowMemoryRestart(uint32_t freeHeap, uint32_t largestBlock) {
  RestartMemo memo;
  memo.rulesFingerprint = rulesFingerprint(rules_.rules());
  for (size_t channel = 0; channel < kChannelCount; ++channel) {
    const int rule = rules_.activeRule(channel);
    memo.activeRule[channel] = static_cast<int8_t>(rule >= 0 && rule <= INT8_MAX ? rule : -1);
  }
  for (size_t i = 0; i < kSourceCount; ++i) {
    const int rule = trigger_.switchedOnRule(static_cast<SourceId>(i));
    memo.switchedOn[i] = static_cast<int8_t>(rule >= 0 && rule <= INT8_MAX ? rule : -1);
  }
  memo.freeHeap = freeHeap;
  memo.largestBlock = largestBlock;
  memo.uptimeS = uptimeSeconds();
  sealRestartMemo(memo);
  memcpy(rtcMemo, &memo, sizeof(memo));
}

}  // namespace bumblebxx
