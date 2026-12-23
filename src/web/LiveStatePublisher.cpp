#include "web/LiveStatePublisher.h"

#include <Arduino.h>

namespace bumblebxx {

LiveStatePublisher::LiveStatePublisher(mg_mgr& manager, const StateJsonBuilder& state, const IHealthStatus& health,
                                       uint32_t intervalMs)
    : manager_(manager), state_(state), health_(health), intervalMs_(intervalMs) {}

void LiveStatePublisher::begin(HttpServer& server) {
  server.on("GET", "/ws", [this](HttpRequest& request) {
    if (clientCount() >= kMaxClients) {
      request.sendText(503, "Too many live connections");
      return;
    }
    if (health_.shedding()) {
      request.sendText(503, "Low on memory, no new live connections");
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
  const uint32_t interval = health_.shedding() && intervalMs_ < kSheddingIntervalMs ? kSheddingIntervalMs : intervalMs_;
  if (now - lastCheckMs_ < interval) return;
  lastCheckMs_ = now;
  if (clientCount() == 0) return;

  JsonDocument doc;
  state_.write(doc.to<JsonObject>());
  message_.clear();
  serializeJson(doc, message_);
  // FNV-1a. Two different states with the same hash would only delay the page until uptimeS changes (1 s).
  uint32_t hash = 2166136261u;
  for (const char c : message_) hash = (hash ^ static_cast<uint8_t>(c)) * 16777619u;
  if (!forceSend_ && hash == lastHash_) return;
  forceSend_ = false;
  lastHash_ = hash;

  // A skipped client catches up with the next message (uptime changes every second).
  for (mg_connection* c = manager_.conns; c != nullptr; c = c->next) {
    if (!c->is_websocket || !c->is_accepted || c->is_closing || c->send.len > kMaxQueuedBytes) continue;
    // Out of memory after the frame header was queued: mg_ws_send() then returns the header length and the header
    // stays in the buffer without its text, which would garble everything that follows. End that connection.
    if (mg_ws_send(c, message_.data(), message_.size(), WEBSOCKET_OP_TEXT) < message_.size()) c->is_closing = 1;
  }
}

}  // namespace bumblebxx
