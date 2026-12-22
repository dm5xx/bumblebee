#include "core/UdpBeacon.h"

namespace bumblebxx {

namespace {

// FNV-1a, 32 bit.
class Fnv {
 public:
  void add(const void* data, size_t size) {
    const uint8_t* bytes = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) hash_ = (hash_ ^ bytes[i]) * 16777619u;
  }
  void add(const std::string& text) {
    add(text.data(), text.size());
    add(uint8_t{0});  // separator: "AB"+"C" differs from "A"+"BC"
  }
  template <typename T>
  void add(T value) {
    add(&value, sizeof(value));
  }
  uint32_t value() const { return hash_; }

 private:
  uint32_t hash_ = 2166136261u;
};

}  // namespace

uint32_t beaconFingerprint(const RadioState& state, size_t channelCount, const BeaconFields& fields,
                           const std::string& sourceTag) {
  Fnv fnv;
  fnv.add(sourceTag);
  for (size_t i = 0; i < channelCount && i < kStateChannels; ++i) {
    const SliceState& slice = state.slices[i];
    if (!slice.open || !state.connected()) continue;
    fnv.add(static_cast<uint8_t>(i));
    fnv.add(slice.letter);
    fnv.add(slice.hasFrequency);
    fnv.add(slice.frequencyHz);
    fnv.add(slice.mode);
    if (fields.antennas) {
      fnv.add(slice.rxAntenna);
      fnv.add(slice.txAntenna);
    }
    if (fields.tx) fnv.add(slice.tx);
  }
  if (fields.pttIsChange) fnv.add(state.transmitting);
  return fnv.value();
}

std::string beaconSourceTag(SourceId source, uint8_t lastOctet) {
  std::string tag = source == SourceId::Civ      ? "civ"
                    : source == SourceId::Cat    ? "ser"
                    : source == SourceId::Logger ? "log"
                    : source == SourceId::Tci    ? "tci"
                                                 : "flex";
  if (lastOctet != 0) tag += std::to_string(lastOctet);
  return tag;
}

uint8_t lastIpv4Octet(const char* text) {
  // Hand-written instead of sscanf: sscanf links newlib's scanf (about 30 KB flash).
  if (text == nullptr) return 0;
  unsigned value = 0;
  int digits = 0, dots = 0;
  for (const char* p = text;; ++p) {
    if (*p >= '0' && *p <= '9') {
      value = value * 10 + static_cast<unsigned>(*p - '0');
      if (++digits > 3 || value > 255) return 0;
    } else if ((*p == '.' && dots < 3) || *p == '\0') {
      if (digits == 0) return 0;
      if (*p == '\0') return dots == 3 ? static_cast<uint8_t>(value) : 0;
      ++dots;
      value = 0;
      digits = 0;
    } else {
      return 0;
    }
  }
}

bool BeaconScheduler::due(bool enabled, uint32_t fingerprint, uint32_t nowMs, uint32_t cooldownMs,
                          uint32_t heartbeatMs) {
  if (!enabled) {
    active_ = false;
    return false;
  }
  if (!active_) {
    active_ = true;
    pending_ = true;
    hasSent_ = false;
    seen_ = fingerprint;
    changedAtMs_ = nowMs;
    sentAtMs_ = nowMs;
  } else if (fingerprint != seen_) {
    seen_ = fingerprint;
    changedAtMs_ = nowMs;
    pending_ = !hasSent_ || fingerprint != sentFingerprint_;
  }
  if (pending_ && nowMs - changedAtMs_ >= cooldownMs) return true;
  // The heartbeat also fires while the status keeps changing faster than the cool-down (continuous tuning).
  return nowMs - sentAtMs_ >= heartbeatMs;
}

void BeaconScheduler::sent(uint32_t fingerprint, uint32_t nowMs) {
  pending_ = false;
  hasSent_ = true;
  sentFingerprint_ = fingerprint;
  sentAtMs_ = nowMs;
}

}  // namespace bumblebxx
