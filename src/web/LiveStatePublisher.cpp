#include "web/LiveStatePublisher.h"

#include <Arduino.h>

namespace bumblebxx {

LiveStatePublisher::LiveStatePublisher(mg_mgr& manager, const StateJsonBuilder& state, uint32_t intervalMs)
    : manager_(manager), state_(state), intervalMs_(intervalMs) {}

void LiveStatePublisher::begin(HttpServer& server) {
  server.on("GET", "/ws", [this](HttpRequest& request) {
    if (clientCount() >= kMaxClients) {
      request.sendText(503, "Too many live connections");
      return;
    }
    mg_ws_upgrade(request.connection(), request.message(), nullptr);
    forceSend_ = true;
  });
}

size_t LiveStatePublisher::clientCount() const {
  size_t count = 0;
  for (const mg_connection* c = manager_.conns; c != nullptr; c = c->next) {
    if (c->is_websocket && c->is_accepted && !c->is_closing) ++count;
  }
  return count;
}

void LiveStatePublisher::loop() {
  const uint32_t now = millis();
  if (now - lastCheckMs_ < intervalMs_) return;
  lastCheckMs_ = now;
  if (clientCount() == 0) return;

  JsonDocument doc;
  state_.write(doc.to<JsonObject>());
  message_.clear();
  serializeJson(doc, message_);
  if (!forceSend_ && message_ == lastMessage_) return;
  forceSend_ = false;
  lastMessage_.swap(message_);

  // A skipped client catches up with the next message (uptime changes every second).
  for (mg_connection* c = manager_.conns; c != nullptr; c = c->next) {
    if (!c->is_websocket || !c->is_accepted || c->is_closing || c->send.len > kMaxQueuedBytes) continue;
    mg_ws_send(c, lastMessage_.data(), lastMessage_.size(), WEBSOCKET_OP_TEXT);
  }
}

}  // namespace bumblebxx
