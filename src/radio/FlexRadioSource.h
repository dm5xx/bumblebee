#pragma once

#include "net/Mongoose.h"

#include <string>
#include <string_view>

#include "core/INetworkEndpoint.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "radio/FlexProtocol.h"

namespace bumblebxx {

// Connects to a FlexRadio via the SmartSDR TCP API and reports slices A-D.
// Uses a Mongoose TCP connection and reconnects with backoff when the link drops.
class FlexRadioSource : public IRadioSource, public INetworkEndpoint {
 public:
  static constexpr uint16_t kDefaultPort = 4992;

  FlexRadioSource(const INetworkStatus& network, mg_mgr& manager);

  void setEndpoint(const std::string& host, uint16_t port) override;

  const char* name() const override { return "FlexRadio"; }
  const char* tag() const override { return "FLEX"; }
  void begin() override {}
  void loop() override;
  const RadioState& state() const override { return state_; }
  void setListener(IRadioListener* listener) override { listener_ = listener; }
  void describe(InfoList& out) const override;

  // Received bytes and lines since the radio was created (diagnostics).
  uint32_t receivedBytes() const { return receivedBytes_; }
  uint32_t receivedLines() const { return receivedLines_; }
  // Last octet of the radio's IPv4 address while connected (the TCP peer), else 0 (UDP beacon source tag).
  uint8_t remoteLastOctet() const {
    return phase_ == Phase::Connected && connection_ != nullptr && !connection_->rem.is_ip6
               ? connection_->rem.addr.ip[3]
               : 0;
  }

 private:
  enum class Phase : uint8_t { Idle, Waiting, Connecting, Handshake, Connected };

  static constexpr size_t kMaxRadioSlices = 16;
  static constexpr size_t kLineBufferSize = 1536;
  static constexpr uint32_t kConnectTimeoutMs = 5000;
  static constexpr uint32_t kHandshakeTimeoutMs = 5000;
  static constexpr uint32_t kMinRetryDelayMs = 2000;
  static constexpr uint32_t kMaxRetryDelayMs = 30000;
  static constexpr uint32_t kPingIntervalMs = 10000;
  static constexpr uint32_t kSilenceTimeoutMs = 30000;

  struct Slice {
    bool inUse = false;
    bool tx = false;
    char letter = 0;
    bool hasFrequency = false;
    uint32_t frequencyHz = 0;
    char mode[flex::SliceUpdate::kModeLength + 1] = {};
    char rxAntenna[flex::SliceUpdate::kAntennaLength + 1] = {};
    char txAntenna[flex::SliceUpdate::kAntennaLength + 1] = {};
  };

  static void onEvent(mg_connection* connection, int event, void* eventData);
  void handleEvent(mg_connection* connection, int event, void* eventData);

  void applyPendingEndpoint(uint32_t now);
  void startConnect(uint32_t now);
  void fail(const std::string& reason, uint32_t now);
  void goIdle(const char* reason);
  void releaseConnection();

  void onReceive(const char* data, size_t length);
  void handleLine(std::string_view line);
  void handleSlice(const flex::SliceUpdate& update);
  bool sendCommand(const char* command, uint32_t* sequenceOut);

  bool isActive() const { return phase_ == Phase::Connecting || phase_ == Phase::Handshake || phase_ == Phase::Connected; }
  void setPhase(Phase phase);
  void resetSession();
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
  uint32_t receivedBytes_ = 0;
  uint32_t receivedLines_ = 0;

  uint32_t sequence_ = 0;
  uint32_t infoSequence_ = 0;
  uint32_t subscribeSequence_ = 0;
  uint32_t radioSubscribeSequence_ = 0;
  bool transmitting_ = false;

  char line_[kLineBufferSize];
  size_t lineLength_ = 0;
  bool discardingLine_ = false;

  std::string version_;
  std::string handle_;
  std::string lastError_;
  InfoList info_;
  Slice slices_[kMaxRadioSlices];
  AntennaList rxAntennaList_;
  AntennaList txAntennaList_;
  RadioState state_;
};

}  // namespace bumblebxx
