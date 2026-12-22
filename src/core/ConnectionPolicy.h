#pragma once

#include <cstddef>
#include <cstdint>

namespace bumblebxx {

// When the web server drops an accepted connection that no longer does anything. Without it a vanished
// browser (sleeping laptop, pulled cable) keeps its socket and buffers forever, and after a few of them the
// connection limit locks out the UI until a reboot.
struct ConnectionPolicy {
  // HTTP keep-alive connection without any traffic (browsers reconnect transparently).
  static constexpr uint32_t kIdleTimeoutMs = 30000;
  // Data waits to be sent but the peer takes nothing (dead peer or stuck client); also WebSocket clients.
  static constexpr uint32_t kStallTimeoutMs = 15000;
  // Idle timeout while the heap is low (HeapGuard shedding): free the buffers sooner.
  static constexpr uint32_t kIdleTimeoutSheddingMs = 5000;
  // When all connections are in use, a new one takes the place of an HTTP connection that is quiet for at least this
  // long. Shorter: its request may still be on the way.
  static constexpr uint32_t kReplaceableAfterMs = 1000;
  // Largest POST body accepted while shedding: parsing rules or a backup needs several times its size.
  static constexpr size_t kMaxBodyWhileShedding = 1024;

  // quietMs: time since the last byte was received or sent on the connection.
  static constexpr bool shouldClose(bool websocket, size_t pendingSend, uint32_t quietMs, bool shedding = false) {
    if (pendingSend > 0 && quietMs >= kStallTimeoutMs) return true;
    return !websocket && quietMs >= (shedding ? kIdleTimeoutSheddingMs : kIdleTimeoutMs);
  }
  // A keep-alive connection between two requests. Never a live one, a half received request or an unsent reply.
  static constexpr bool replaceable(bool websocket, size_t pendingReceive, size_t pendingSend, uint32_t quietMs) {
    return !websocket && pendingReceive == 0 && pendingSend == 0 && quietMs >= kReplaceableAfterMs;
  }
  static constexpr bool refuseBody(size_t length, bool shedding) { return shedding && length > kMaxBodyWhileShedding; }
};

}  // namespace bumblebxx
