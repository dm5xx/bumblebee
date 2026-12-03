#pragma once

// Simulation only: compiled when platformio.ini sets BUMBLEBXX_SIMULATION (env wt32_eth01_sim).
#if BUMBLEBXX_SIMULATION

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// Fixed-size byte FIFO for the simulated CI-V bus; drops bytes when full, like an overrun UART.
class CivByteQueue {
 public:
  void push(const uint8_t* data, size_t length) {
    for (size_t i = 0; i < length && count_ < kSize; ++i) {
      buffer_[(head_ + count_) % kSize] = data[i];
      ++count_;
    }
  }
  size_t pop(uint8_t* out, size_t capacity) {
    size_t n = 0;
    for (; n < capacity && count_ > 0; ++n) {
      out[n] = buffer_[head_];
      head_ = (head_ + 1) % kSize;
      --count_;
    }
    return n;
  }
  void clear() { head_ = count_ = 0; }

 private:
  static constexpr size_t kSize = 512;
  uint8_t buffer_[kSize] = {};
  size_t head_ = 0;
  size_t count_ = 0;
};

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
