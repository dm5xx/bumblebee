#pragma once

#include <cstdint>
#include <string>

namespace bumblebxx {

struct HttpUrl {
  std::string host;
  uint16_t port = 80;
  std::string path = "/";  // includes the query string
};

// Accepts http://host[:port][/path][?query]; no https, no user:password@, no IPv6 literals.
bool parseHttpUrl(const std::string& url, HttpUrl& out, std::string& error);

}  // namespace bumblebxx
