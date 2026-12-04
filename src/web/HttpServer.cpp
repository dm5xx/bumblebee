#include "web/HttpServer.h"

#include <cstring>
#include <string>

#include "core/ConnectionPolicy.h"
#include "util/Log.h"
#include "web/IndexHtml.h"

namespace bumblebxx {

namespace {

const char* statusText(int code) {
  switch (code) {
    case 200: return "OK";
    case 304: return "Not Modified";
    case 400: return "Bad Request";
    case 401: return "Unauthorized";
    case 404: return "Not Found";
    case 409: return "Conflict";
    case 413: return "Payload Too Large";
    case 503: return "Service Unavailable";
    default: return "";
  }
}

bool equals(mg_str text, const char* value) { return mg_strcmp(text, mg_str(value)) == 0; }

}  // namespace

bool HttpRequest::headerEquals(const char* name, const char* value) const {
  const mg_str* header = mg_http_get_header(message_, name);
  return header != nullptr && equals(*header, value);
}

bool HttpRequest::query(const char* name, char* out, size_t size) const {
  return mg_http_get_var(&message_->query, name, out, size) >= 0;
}

void HttpRequest::sendHead(int code, const char* contentType, size_t length, const char* extraHeaders) {
  mg_printf(connection_, "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %u\r\n%s\r\n", code, statusText(code),
            contentType, static_cast<unsigned>(length), extraHeaders);
}

void HttpRequest::send(int code, const char* contentType, const void* body, size_t length, const char* extraHeaders) {
  sendHead(code, contentType, length, extraHeaders);
  if (length > 0) mg_send(connection_, body, length);
  finish();
}

void HttpRequest::sendText(int code, const char* text) { send(code, "text/plain", text, strlen(text)); }

// Serializes straight into the connection's send buffer: no temporary copy of the body on the heap.
void HttpRequest::sendJson(const JsonDocument& doc, int code, const char* extraHeaders) {
  const size_t length = measureJson(doc);
  sendHead(code, "application/json", length, extraHeaders);
  mg_iobuf& out = connection_->send;
  const size_t offset = out.len;
  // One spare byte for the terminator serializeJson writes; it is cut off again below.
  if (mg_iobuf_add(&out, offset, nullptr, length + 1) == length + 1 &&
      serializeJson(doc, reinterpret_cast<char*>(out.buf + offset), length + 1) == length) {
    out.len = offset + length;
  } else {
    out.len = offset;
    connection_->is_closing = 1;  // out of memory: the announced body cannot follow
    BB_LOG("HTTP reply of %u bytes dropped: out of memory", static_cast<unsigned>(length));
  }
  finish();
}

void HttpRequest::sendOk(bool rebooting) {
  JsonDocument doc;
  doc["ok"] = true;
  doc["reboot"] = rebooting;
  sendJson(doc);
}

void HttpRequest::sendError(const char* message, int code) {
  JsonDocument doc;
  doc["ok"] = false;
  doc["error"] = message;
  sendJson(doc, code);
}

void HttpServer::on(const char* method, const char* path, Handler handler) {
  routes_.push_back(Route{method, path, std::move(handler), true});
}

void HttpServer::onPublic(const char* method, const char* path, Handler handler) {
  routes_.push_back(Route{method, path, std::move(handler), false});
}

void HttpServer::begin() {
  if (mg_http_listen(&manager_, "http://0.0.0.0:80", &HttpServer::onEvent, this) == nullptr) {
    BB_LOG("Web server: cannot listen on port 80");
    return;
  }
  listening_ = true;
  BB_LOG("Web server listening on port 80");
}

void HttpServer::onEvent(mg_connection* connection, int event, void* eventData) {
  static_cast<HttpServer*>(connection->fn_data)->handleEvent(connection, event, eventData);
}

void HttpServer::handleEvent(mg_connection* connection, int event, void* eventData) {
  switch (event) {
    case MG_EV_ACCEPT:
      // Each connection holds a socket and buffers; a few browser tabs need far fewer.
      if (++openConnections_ > kMaxConnections) connection->is_closing = 1;
      touch(connection);
      break;

    case MG_EV_READ:
    case MG_EV_WRITE:
      if (connection->is_accepted) touch(connection);
      break;

    case MG_EV_POLL:
      if (connection->is_accepted && !connection->is_closing) closeIfDead(connection);
      break;

    case MG_EV_CLOSE:
      if (connection->is_accepted) --openConnections_;
      break;

    case MG_EV_HTTP_MSG: {
      HttpRequest request(connection, static_cast<mg_http_message*>(eventData));
      handleRequest(request);
      break;
    }

    default:
      break;
  }
}

// The time of the last traffic lives in the connection's scratch space (mg_connection::data). Mongoose uses
// that space only for file serving, uploads and its own TCP/IP stack, none of which this server uses.
void HttpServer::touch(mg_connection* connection) {
  static_assert(sizeof(connection->data) >= sizeof(uint32_t), "mg_connection::data too small");
  const uint32_t now = millis();
  memcpy(connection->data, &now, sizeof(now));
}

void HttpServer::closeIfDead(mg_connection* connection) const {
  uint32_t lastMs = 0;
  memcpy(&lastMs, connection->data, sizeof(lastMs));
  const uint32_t quietMs = millis() - lastMs;
  if (!ConnectionPolicy::shouldClose(connection->is_websocket, connection->send.len, quietMs, health_.shedding())) return;
  BB_LOG("Closing %s connection: %s for %lu s", connection->is_websocket ? "live" : "HTTP",
         connection->send.len > 0 ? "peer takes no data" : "idle", static_cast<unsigned long>(quietMs / 1000));
  connection->is_closing = 1;
}

void HttpServer::handleRequest(HttpRequest& request) {
  mg_http_message* message = request.message();
  for (Route& route : routes_) {
    if (!route.requiresAuth && equals(message->method, route.method) && equals(message->uri, route.path)) {
      route.handler(request);
      return;
    }
  }
  if (!authorized(message)) {
    request.send(401, "text/plain", "", 0, "WWW-Authenticate: Basic realm=\"Bumblebxx\"\r\n");
    return;
  }
  if (ConnectionPolicy::refuseBody(message->body.len, health_.shedding())) {
    request.sendError("Bumblebxx is low on memory right now. Please try again in a moment.", 503);
    return;
  }
  if (equals(message->method, "GET") && equals(message->uri, "/")) {
    serveIndex(request);
    return;
  }
  for (Route& route : routes_) {
    if (equals(message->method, route.method) && equals(message->uri, route.path)) {
      route.handler(request);
      return;
    }
  }
  request.sendText(404, "Not found");
}

bool HttpServer::authorized(mg_http_message* message) const {
  char user[64] = {}, password[80] = {};
  mg_http_creds(message, user, sizeof(user), password, sizeof(password));
  return settings_.auth.user == user && settings_.auth.password == password;
}

void HttpServer::serveIndex(HttpRequest& request) {
  if (request.headerEquals("If-None-Match", kIndexHtmlEtag)) {
    request.send(304, "text/html", "", 0, "Cache-Control: no-cache\r\n");
    return;
  }
  const std::string headers =
      std::string("Content-Encoding: gzip\r\nCache-Control: no-cache\r\nETag: ") + kIndexHtmlEtag + "\r\n";
  request.send(200, "text/html", kIndexHtmlGz, kIndexHtmlGzLength, headers.c_str());
}

}  // namespace bumblebxx
