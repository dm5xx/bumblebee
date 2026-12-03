#pragma once

#include <cstdint>
#include <string>

namespace bumblebxx {

// A radio source reached over TCP/IP (FlexRadio API, later TCI).
class INetworkEndpoint {
 public:
  virtual ~INetworkEndpoint() = default;
  virtual void setEndpoint(const std::string& host, uint16_t port) = 0;
};

}  // namespace bumblebxx
