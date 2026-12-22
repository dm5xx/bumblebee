#pragma once

#include "net/Mongoose.h"

#include <string>

#include "web/HttpServer.h"
#include "web/StateJson.h"

namespace bumblebxx {

// Pushes the live state to WebSocket clients on /ws whenever it changes.
// Skips a client whose send buffer is still full from the previous message. While the heap is low
// (IHealthStatus::shedding) it pushes at most once a second and accepts no new clients; the page then polls.
class LiveStatePublisher {
 public:
  static constexpr size_t kMaxClients = 3;

  static constexpr uint32_t kSheddingIntervalMs = 1000;

  LiveStatePublisher(mg_mgr& manager, const StateJsonBuilder& state, const IHealthStatus& health, uint32_t intervalMs);

  void begin(HttpServer& server);
  void loop();

  size_t clientCount() const;

 private:
  static constexpr size_t kMaxQueuedBytes = 2048;

  mg_mgr& manager_;
  const StateJsonBuilder& state_;
  const IHealthStatus& health_;
  const uint32_t intervalMs_;
  std::string message_;      // kept for its capacity: no allocation per message
  uint32_t lastHash_ = 0;    // of the message sent last; a second copy of it would cost its size in RAM
  bool forceSend_ = false;
  uint32_t lastCheckMs_ = 0;
};

}  // namespace bumblebxx
