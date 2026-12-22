#include "core/RestartMemo.h"

#include <cstddef>
#include <string>

namespace bumblebxx {

namespace {

constexpr uint32_t kFnvOffset = 2166136261u;
constexpr uint32_t kFnvPrime = 16777619u;

void mix(uint32_t& hash, const void* data, size_t length) {
  const uint8_t* bytes = static_cast<const uint8_t*>(data);
  for (size_t i = 0; i < length; ++i) {
    hash ^= bytes[i];
    hash *= kFnvPrime;
  }
}

void mixNumber(uint32_t& hash, uint32_t value) {
  const uint8_t bytes[4] = {static_cast<uint8_t>(value), static_cast<uint8_t>(value >> 8),
                            static_cast<uint8_t>(value >> 16), static_cast<uint8_t>(value >> 24)};
  mix(hash, bytes, sizeof(bytes));
}

void mixText(uint32_t& hash, const std::string& text) {
  mixNumber(hash, static_cast<uint32_t>(text.size()));
  mix(hash, text.data(), text.size());
}

// Field by field, so struct padding never enters the checksum.
uint32_t checksumOf(const RestartMemo& memo) {
  uint32_t hash = kFnvOffset;
  mixNumber(hash, memo.magic);
  mixNumber(hash, memo.rulesFingerprint);
  mix(hash, memo.activeRule, sizeof(memo.activeRule));
  mix(hash, memo.switchedOn, sizeof(memo.switchedOn));
  mixNumber(hash, memo.freeHeap);
  mixNumber(hash, memo.largestBlock);
  mixNumber(hash, memo.uptimeS);
  return hash;
}

}  // namespace

uint32_t rulesFingerprint(const RuleList& rules) {
  uint32_t hash = kFnvOffset;
  mixNumber(hash, static_cast<uint32_t>(rules.size()));
  for (const Rule& rule : rules) {
    mixNumber(hash, rule.minHz);
    mixNumber(hash, rule.maxHz);
    mixNumber(hash, static_cast<uint32_t>(rule.channelMask));
    mixText(hash, rule.url);
    mixText(hash, rule.offUrl);
    mixText(hash, rule.rxAntenna);
    mixText(hash, rule.txAntenna);
    mixNumber(hash, static_cast<uint32_t>(rule.run));
    mixText(hash, rule.role);
  }
  return hash;
}

void sealRestartMemo(RestartMemo& memo) {
  memo.magic = RestartMemo::kMagic;
  memo.checksum = checksumOf(memo);
}

bool restartMemoValid(const RestartMemo& memo) {
  return memo.magic == RestartMemo::kMagic && memo.checksum == checksumOf(memo);
}

}  // namespace bumblebxx
