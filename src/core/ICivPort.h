#pragma once

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// Byte access to a CI-V bus: a UART with the CI-V interface, or a simulated device.
// On the real one-wire bus every sent byte is also received (echo).
class ICivPort {
 public:
  virtual ~ICivPort() = default;
  // Copies up to capacity received bytes into buffer; never blocks.
  virtual size_t read(uint8_t* buffer, size_t capacity) = 0;
  virtual void write(const uint8_t* data, size_t length) = 0;
  // Shown on the Connect page, e.g. "UART2 19200 Bd".
  virtual const char* description() const = 0;
};

// A frame that stopped in the middle blocks the bus for this long at most (4800 baud: 2 ms per byte).
constexpr uint32_t kCivTornFrameMs = 20;

// Something that talks over a CI-V port which can be exchanged at run time (no port = nullptr).
class ICivPortUser {
 public:
  virtual ~ICivPortUser() = default;
  virtual void setPort(ICivPort* port) = 0;
};

}  // namespace bumblebxx
