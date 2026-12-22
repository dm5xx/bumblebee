#pragma once

#include "net/Mongoose.h"

#include <string>

#include "core/INetworkEndpoint.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "core/TciRigState.h"

namespace bumblebxx {

// Client of a TCI server (WebSocket): ExpertSDR3 (SunSDR2 Pro), Thetis or AetherSDR (Hermes Lite 2). The server pushes
// every change; this source only reads and never tunes or keys the radio. Reconnects with backoff like FlexRadioSource.
class TciRadioSource : public IRadioSource, public INetworkEndpoint {
 public:
  static constexpr uint16_t kDefaultPort = 50001;

  TciRadioSource(const INetworkStatus& network, mg_mgr& manager) : network_(network), manager_(manager) {}

  void setEndpoint(const std::string& host, uint16_t port) override;

  const char* name() const override { return "TCI"; }
  const char* tag() const override { return "TCI"; }
  void begin() override {}
  void loop() override;
  const RadioState& state() const override { return state_; }
  void setListener(IRadioListener* listener) override { listener_ = listener; }
  void describe(InfoList& out) const override;

  // Last octet of the server's IPv4 address, 0 when it is not connected (UDP beacon source tag).
  uint8_t remoteLastOctet() const;

 private:
  enum class Phase : uint8_t { Idle, Waiting, Connecting, Handshake, Connected };

  static constexpr uint32_t kConnectTimeoutMs = 5000;
  // From the open WebSocket to "ready;".
  static constexpr uint32_t kHandshakeTimeoutMs = 10000;
  static constexpr uint32_t kMinRetryDelayMs = 2000;
  static constexpr uint32_t kMaxRetryDelayMs = 30000;
  // A read of VFO A: every server answers it, so an idle radio is told from a dead link.
  static constexpr uint32_t kPingIntervalMs = 10000;
  static constexpr uint32_t kSilenceTimeoutMs = 30000;

  static void onEvent(mg_connection* connection, int event, void* eventData);
  void handleEvent(mg_connection* connection, int event, void* eventData);
  void onText(const char* data, size_t length);

  void applyPendingEndpoint(uint32_t now);
  void startConnect(uint32_t now);
  bool send(const std::string& text);
  void fail(const std::string& reason, uint32_t now);
  void goIdle(const char* reason);
  void releaseConnection();
  bool isActive() const { return phase_ >= Phase::Connecting; }
  void setPhase(Phase phase);
  void publish();

  const INetworkStatus& network_;
  mg_mgr& manager_;
  IRadioListener* listener_ = nullptr;
  mg_connection* connection_ = nullptr;

  std::string host_;
  uint16_t port_ = kDefaultPort;
  std::string pendingHost_;
  uint16_t pendingPort_ = kDefaultPort;
  bool endpointPending_ = false;

  Phase phase_ = Phase::Idle;
  uint32_t phaseSinceMs_ = 0;
  uint32_t nextAttemptMs_ = 0;
  uint32_t retryDelayMs_ = kMinRetryDelayMs;
  uint32_t lastPingMs_ = 0;
  uint32_t lastReceiveMs_ = 0;

  std::string lastError_;
  TciRigState rig_;
  RadioState state_;
};

}  // namespace bumblebxx
