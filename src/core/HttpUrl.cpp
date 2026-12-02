#include "core/HttpUrl.h"

#include <cstdlib>

namespace bumblebee {

namespace {
const char kScheme[] = "http://";
constexpr size_t kSchemeLength = sizeof(kScheme) - 1;
constexpr size_t kMaxHostLength = 63;
}  // namespace

bool parseHttpUrl(const std::string& url, HttpUrl& out, std::string& error) {
  if (url.compare(0, kSchemeLength, kScheme) != 0) {
    error = "URL must start with http://";
    return false;
  }
  if (url.find_first_of(" \t\r\n") != std::string::npos) {
    error = "URL must not contain whitespace";
    return false;
  }

  const size_t authorityEnd = url.find_first_of("/?#", kSchemeLength);
  const std::string authority = url.substr(kSchemeLength, authorityEnd == std::string::npos
                                                              ? std::string::npos
                                                              : authorityEnd - kSchemeLength);
  if (authority.find('@') != std::string::npos) {
    error = "user:password@ in URLs is not supported";
    return false;
  }
  if (authority.find('[') != std::string::npos) {
    error = "IPv6 addresses are not supported";
    return false;
  }

  HttpUrl parsed;
  const size_t colon = authority.find(':');
  parsed.host = authority.substr(0, colon);
  if (colon != std::string::npos) {
    const std::string portText = authority.substr(colon + 1);
    if (portText.empty() || portText.size() > 5 || portText.find_first_not_of("0123456789") != std::string::npos) {
      error = "Invalid port in URL";
      return false;
    }
    const unsigned long port = strtoul(portText.c_str(), nullptr, 10);
    if (port < 1 || port > 65535) {
      error = "Invalid port in URL";
      return false;
    }
    parsed.port = static_cast<uint16_t>(port);
  }
  if (parsed.host.empty() || parsed.host.size() > kMaxHostLength) {
    error = "Invalid host in URL";
    return false;
  }

  if (authorityEnd != std::string::npos) {
    std::string rest = url.substr(authorityEnd);
    const size_t fragment = rest.find('#');
    if (fragment != std::string::npos) rest.erase(fragment);
    if (rest.empty() || rest[0] == '?') rest.insert(0, "/");
    parsed.path = rest;
  }

  out = parsed;
  return true;
}

}  // namespace bumblebee
