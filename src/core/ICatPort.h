#pragma once

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// Byte access to a serial CAT line (RS-232 via a TTL converter, TX/RX only): a UART, or a simulated device.
// Unlike the CI-V bus there is no echo: a sent byte is not received back.
class ICatPort {
 public:
  virtual ~ICatPort() = default;
  // Copies up to capacity received bytes into buffer; never blocks.
  virtual size_t read(uint8_t* buffer, size_t capacity) = 0;
  virtual void write(const uint8_t* data, size_t length) = 0;
  // Shown on the Connect page, e.g. "UART1 9600 Bd 8N2".
  virtual const char* description() const = 0;
};

// Something that talks over a CAT port which can be exchanged at run time (no port = nullptr).
class ICatPortUser {
 public:
  virtual ~ICatPortUser() = default;
  virtual void setPort(ICatPort* port) = 0;
};

}  // namespace bumblebxx
