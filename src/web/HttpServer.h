#pragma once

#include <ArduinoJson.h>
#include "net/Mongoose.h"

#include <functional>
#include <vector>

#include "config/Settings.h"
#include "core/ISystem.h"

namespace bumblebxx {

// One HTTP request inside a Mongoose MG_EV_HTTP_MSG event, with response helpers.
class HttpRequest {
 public:
  HttpRequest(mg_connection* connection, mg_http_message* message) : connection_(connection), message_(message) {}

  mg_connection* connection() const { return connection_; }
  mg_http_message* message() const { return message_; }
  mg_str body() const { return message_->body; }
  bool headerEquals(const char* name, const char* value) const;
  // URL-decoded query parameter into out (always terminated); false when it is missing or does not fit.
  bool query(const char* name, char* out, size_t size) const;

  void send(int code, const char* contentType, const void* body, size_t length, const char* extraHeaders = "");
  void sendText(int code, const char* text);
  // pretty: indented, for files a person reads (backup download).
  void sendJson(const JsonDocument& doc, int code = 200, const char* extraHeaders = "", bool pretty = false);
  void sendOk(bool rebooting = false);
  void sendError(const char* message, int code = 400);

 private:
  void sendHead(int code, const char* contentType, size_t length, const char* extraHeaders);
  // Mongoose parses the next request on a keep-alive connection only once the response is marked done.
  void finish() { connection_->pfn_data = nullptr; }

  mg_connection* connection_;
  mg_http_message* message_;
};

// HTTP server on port 80 with Basic auth on every route (except those added with onPublic) and the UI
// page on "/".
class HttpServer {
 public:
  using Handler = std::function<void(HttpRequest&)>;

  HttpServer(const Settings& settings, mg_mgr& manager, const IHealthStatus& health)
      : settings_(settings), manager_(manager), health_(health) {}

  // Exact path match; register all routes before begin().
  void on(const char* method, const char* path, Handler handler);
  // Route without login (user decision for URL commands from other devices); use sparingly.
  void onPublic(const char* method, const char* path, Handler handler);
  void begin();
  bool listening() const { return listening_; }

  // Accepted HTTP and WebSocket connections that are still open.
  int openConnections() const { return openConnections_; }

 private:
  // Socket budget: .claude/context/architecture.md. A new connection over it replaces an idle one (closeIdlest).
  static constexpr int kMaxConnections = 6;
  // Head and body of one request; Mongoose drops the connection once its receive buffer holds MG_MAX_RECV_SIZE.
  static constexpr size_t kMaxRequestBytes = MG_MAX_RECV_SIZE - 512;

  struct Route {
    const char* method;
    const char* path;
    Handler handler;
    bool requiresAuth;
  };

  static void onEvent(mg_connection* connection, int event, void* eventData);
  void handleEvent(mg_connection* connection, int event, void* eventData);
  // Idle and stalled connections are closed (core/ConnectionPolicy).
  static void touch(mg_connection* connection);
  static uint32_t quietMs(const mg_connection* connection);
  void closeIfDead(mg_connection* connection) const;
  // Closes the idle HTTP connection that is quiet longest; false when there is none.
  bool closeIdlest();
  void handleRequest(HttpRequest& request);
  bool authorized(mg_http_message* message) const;
  static bool postTypeAllowed(mg_http_message* message);
  void serveIndex(HttpRequest& request);

  const Settings& settings_;
  mg_mgr& manager_;
  const IHealthStatus& health_;
  std::vector<Route> routes_;
  int openConnections_ = 0;
  bool listening_ = false;
};

}  // namespace bumblebxx
