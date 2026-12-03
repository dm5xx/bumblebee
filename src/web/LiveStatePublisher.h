#pragma once

#include "net/Mongoose.h"

#include <string>

#include "web/HttpServer.h"
#include "web/StateJson.h"

namespace bumblebxx {

// Pushes the live state to WebSocket clients on /ws whenever it changes.
// Skips a client whose send buffer is still full from the previous message.
class LiveStatePublisher {
 public:
  static constexpr size_t kMaxClients = 3;

  LiveStatePublisher(mg_mgr& manager, const StateJsonBuilder& state, uint32_t intervalMs);

  void begin(HttpServer& server);
  void loop();

  size_t clientCount() const;

 private:
  static constexpr size_t kMaxQueuedBytes = 2048;

  mg_mgr& manager_;
  const StateJsonBuilder& state_;
  const uint32_t intervalMs_;
  std::string message_;
  std::string lastMessage_;
  bool forceSend_ = false;
  uint32_t lastCheckMs_ = 0;
};

}  // namespace bumblebxx
