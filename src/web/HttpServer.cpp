#include "web/HttpServer.h"

#include <cstring>
#include <string>

#include "util/Log.h"
#include "web/IndexHtml.h"

namespace bumblebee {

namespace {

const char* statusText(int code) {
  switch (code) {
    case 200: return "OK";
    case 304: return "Not Modified";
    case 400: return "Bad Request";
    case 401: return "Unauthorized";
    case 404: return "Not Found";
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

void HttpRequest::send(int code, const char* contentType, const void* body, size_t length, const char* extraHeaders) {
  mg_printf(connection_, "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %u\r\n%s\r\n", code, statusText(code),
            contentType, static_cast<unsigned>(length), extraHeaders);
  if (length > 0) mg_send(connection_, body, length);
  // Mongoose parses the next request on a keep-alive connection only once the response is marked done.
  connection_->pfn_data = nullptr;
}

void HttpRequest::sendText(int code, const char* text) { send(code, "text/plain", text, strlen(text)); }

void HttpRequest::sendJson(const JsonDocument& doc, int code, const char* extraHeaders) {
  std::string body;
  serializeJson(doc, body);
  send(code, "application/json", body.data(), body.size(), extraHeaders);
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
  routes_.push_back(Route{method, path, std::move(handler)});
}

void HttpServer::begin() {
  if (mg_http_listen(&manager_, "http://0.0.0.0:80", &HttpServer::onEvent, this) == nullptr) {
    BB_LOG("Web server: cannot listen on port 80");
    return;
  }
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

void HttpServer::handleRequest(HttpRequest& request) {
  mg_http_message* message = request.message();
  if (!authorized(message)) {
    request.send(401, "text/plain", "", 0, "WWW-Authenticate: Basic realm=\"Bumblebee\"\r\n");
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

}  // namespace bumblebee
