#pragma once

#include <cstdint>

#include "core/Channels.h"
#include "core/Rule.h"

namespace bumblebxx {

// What a planned low-memory restart hands to the next boot (kept in RTC memory, see app/LowMemoryRestart):
// the active rule per channel, so the same rule does not fire again after the restart (user decision
// 2026-12-04). Only used when the stored rules are the same (fingerprint) and the memo is intact (checksum).
struct RestartMemo {
  static constexpr uint32_t kMagic = 0xB5B1EB02;  // 02: 8 channels (serial CAT source)

  uint32_t magic = 0;
  uint32_t rulesFingerprint = 0;
  int8_t activeRule[kChannelCount] = {};
  int8_t switchedOn[kSourceCount] = {};  // SwitchSequencer: rule whose OFF URL comes next, per source
  uint32_t freeHeap = 0;
  uint32_t largestBlock = 0;
  uint32_t uptimeS = 0;
  uint32_t checksum = 0;
};

// FNV-1a over everything that decides what a rule calls and when.
uint32_t rulesFingerprint(const RuleList& rules);
// Sets magic and checksum.
void sealRestartMemo(RestartMemo& memo);
// Magic and checksum fit: not random RAM content after power-on.
bool restartMemoValid(const RestartMemo& memo);

}  // namespace bumblebxx
