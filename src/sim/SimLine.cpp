#include "sim/SimLine.h"

#if BUMBLEBXX_SIMULATION

#include <cstring>

namespace bumblebxx {

namespace {

constexpr uint8_t kJammer[] = {0xFC, 0xFC, 0xFC, 0xFC, 0xFC};

}  // namespace

void SimLine::reset() {
  stats_ = Stats();
  rxHead_ = rxCount_ = 0;
  hostLength_ = hostSent_ = 0;
  queueHead_ = queueCount_ = 0;
  sending_ = destroyed_ = false;
  hostEnd_ = deviceEnd_ = now();
}

uint32_t SimLine::byteTimeUs() const {
  const uint32_t bits = 9u + (stopBits_ != nullptr ? *stopBits_ : 1u);
  return baud_ > 0 ? bits * 1000000u / baud_ : 0;
}

uint64_t SimLine::now() {
  const uint32_t clock = clock_();
  time_ += static_cast<uint32_t>(clock - lastClock_);
  lastClock_ = clock;
  return time_;
}

uint32_t SimLine::random() {  // xorshift32: the same errors in every test run
  random_ ^= random_ << 13;
  random_ ^= random_ >> 17;
  random_ ^= random_ << 5;
  return random_;
}

bool SimLine::damage(uint8_t& byte) {
  if (fault_ == SimFault::WrongBaud) {
    ++stats_.damaged;
    byte = static_cast<uint8_t>(random() >> 8);
    return (random() & 0x100) != 0;
  }
  if (fault_ != SimFault::Noise || random() % kNoiseOneIn != 0) return true;
  ++stats_.damaged;
  const uint32_t kind = random() >> 8;
  if (kind % 3 == 0) return false;
  byte ^= static_cast<uint8_t>(1u << (kind % 8));
  return true;
}

void SimLine::receive(uint8_t byte) {
  if (!damage(byte)) return;
  if (rxCount_ == kRxBuffer) {
    ++stats_.overruns;
    return;
  }
  rx_[(rxHead_ + rxCount_) % kRxBuffer] = byte;
  ++rxCount_;
}

bool SimLine::enqueue(const uint8_t* data, size_t length, uint64_t notBefore) {
  if (length == 0 || length > kMaxDeviceFrame || queueCount_ == kDeviceQueue) return false;
  Frame& frame = queue_[(queueHead_ + queueCount_) % kDeviceQueue];
  memcpy(frame.data, data, length);
  frame.length = static_cast<uint8_t>(length);
  frame.notBefore = notBefore;
  ++queueCount_;
  return true;
}

void SimLine::advance(uint64_t t) {
  const uint32_t byteTime = byteTimeUs();
  for (;;) {
    if (!sending_ && queueCount_ > 0) {
      const Frame& next = queue_[queueHead_];
      uint64_t start = next.notBefore > deviceEnd_ ? next.notBefore : deviceEnd_;
      if (bus_ && hostEnd_ > start) start = hostEnd_;  // the device waits for a free bus
      if (start <= t) {
        sending_ = true;
        destroyed_ = false;
        deviceSent_ = 0;
        deviceNext_ = start + byteTime;
        deviceEnd_ = start + static_cast<uint64_t>(byteTime) * next.length;
      }
    }
    const bool echo = hostSent_ < hostLength_ && hostNext_ <= t;
    const bool device = sending_ && deviceNext_ <= t;
    if (!echo && !device) return;
    if (echo && (!device || hostNext_ <= deviceNext_)) {
      receive(host_[hostSent_++]);
      hostNext_ += byteTime;
      if (hostSent_ == hostLength_) hostSent_ = hostLength_ = 0;
      continue;
    }
    Frame& frame = queue_[queueHead_];
    receive(frame.data[deviceSent_++]);
    deviceNext_ += byteTime;
    if (deviceSent_ < frame.length) continue;
    sending_ = false;
    queueHead_ = (queueHead_ + 1) % kDeviceQueue;
    --queueCount_;
  }
}

size_t SimLine::hostWrite(uint8_t* data, size_t length) {
  const uint64_t t = now();
  advance(t);
  const uint32_t byteTime = byteTimeUs();
  const uint64_t start = hostEnd_ > t ? hostEnd_ : t;
  hostEnd_ = start + static_cast<uint64_t>(byteTime) * length;

  const bool echoes = bus_ && fault_ != SimFault::NoEcho;
  const bool collides = bus_ && sending_ && deviceEnd_ > start;
  if (collides) {
    // Both frames are on the wire: the bytes that overlap are wired AND for everyone, and the rest is a torso.
    Frame& frame = queue_[queueHead_];
    if (!destroyed_) {
      ++stats_.collisions;
      destroyed_ = true;
      Frame again = frame;
      const uint64_t retry = hostEnd_ > deviceEnd_ ? hostEnd_ : deviceEnd_;
      if (again.data[0] != kJammer[0] && enqueue(kJammer, sizeof(kJammer), retry)) {
        enqueue(again.data, again.length, retry);
      }
    }
    size_t overlap = 0;
    for (size_t i = deviceSent_; i < frame.length && overlap < length; ++i, ++overlap) {
      data[overlap] = frame.data[i] = static_cast<uint8_t>(frame.data[i] & data[overlap]);
    }
    if (echoes) {
      // The overlapping bytes arrive once, as device bytes; only the rest of the own frame follows as echo.
      if (hostLength_ == 0) hostNext_ = start + static_cast<uint64_t>(byteTime) * (overlap + 1);
      for (size_t i = overlap; i < length && hostLength_ < kHostBuffer; ++i) host_[hostLength_++] = data[i];
    }
  } else if (echoes) {
    if (hostLength_ == 0) hostNext_ = start + byteTime;
    for (size_t i = 0; i < length && hostLength_ < kHostBuffer; ++i) host_[hostLength_++] = data[i];
  }

  size_t arrived = 0;
  for (size_t i = 0; i < length; ++i) {
    uint8_t byte = data[i];
    if (damage(byte)) data[arrived++] = byte;
  }
  return arrived;
}

size_t SimLine::hostRead(uint8_t* out, size_t capacity) {
  advance(now());
  size_t n = 0;
  for (; n < capacity && rxCount_ > 0; ++n) {
    out[n] = rx_[rxHead_];
    rxHead_ = (rxHead_ + 1) % kRxBuffer;
    --rxCount_;
  }
  return n;
}

void SimLine::deviceWrite(const uint8_t* data, size_t length) {
  const uint64_t t = now();
  advance(t);
  const uint64_t from = hostEnd_ > t ? hostEnd_ : t;
  enqueue(data, length, from + (fault_ == SimFault::SlowRig ? kSlowReplyDelayUs : kReplyDelayUs));
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
