#pragma once

#include <ArduinoJson.h>

#include <functional>

#include "web/HttpServer.h"

namespace bumblebxx {

// Registers /api routes on the HTTP server; POST handlers get the parsed JSON body. Shared by the REST API classes.
class JsonRoutes {
 public:
  using JsonHandler = std::function<void(HttpRequest&, JsonVariantConst)>;

  explicit JsonRoutes(HttpServer& server) : server_(server) {}

  void get(const char* path, HttpServer::Handler handler) { server_.on("GET", path, std::move(handler)); }
  // Parses the JSON body and answers 400/413 itself when it is invalid or too large.
  void post(const char* path, JsonHandler handler);
  HttpServer& server() { return server_; }

 private:
  HttpServer& server_;
};

}  // namespace bumblebxx
