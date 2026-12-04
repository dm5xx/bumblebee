#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "core/CatModels.h"
#include "core/CatProtocol.h"
#include "core/ICatPort.h"
#include "core/IRadioSource.h"

namespace bumblebxx {

struct CatLinkConfig {
  CatModelId model = CatModelId::Ftdx10;
  uint16_t pollIntervalMs = 200;
  // Auto information: the rig is switched to send changes by itself (AI1, TS-990S AI2); polling continues at
  // kAutoInfoPollMs at least, so a rig that does not report everything (or was switched off) is still noticed.
  bool autoInfo = false;

  bool operator==(const CatLinkConfig& o) const {
    return model == o.model && pollIntervalMs == o.pollIntervalMs && autoInfo == o.autoInfo;
  }
  bool operator!=(const CatLinkConfig& o) const { return !(*this == o); }
};

// Controller side of serial CAT (Kenwood, Elecraft, Yaesu ASCII): polls one rig round robin and takes the messages
// it sends by itself (auto information); reports a RadioState with slice 0 = VFO A / Main band, slice 1 = VFO B /
// Sub band. What is read follows the model (core/CatModels): frequencies FA/FB, then IF (Kenwood, Elecraft: TX,
// mode and RX VFO, split), CB/TB/OM (TS-990S) or MD/TX/FT (Yaesu), and the antenna where the model reports it.
// A query answered "?" (or E/O) or missed 3x while the rig answers others is dropped until the link is lost.
// Facts: knowledge/cat.md.
class CatRigClient {
 public:
  static constexpr uint32_t kSilenceTimeoutMs = 3000;
  static constexpr uint32_t kAutoInfoPollMs = 1000;
  static constexpr uint8_t kMaxMisses = 3;

  void configure(const CatLinkConfig& config, uint32_t nowMs);
  const CatLinkConfig& config() const { return config_; }
  // nullptr = no interface: the link stays disconnected.
  void setPort(ICatPort* port, uint32_t nowMs);
  ICatPort* port() const { return port_; }

  // Reads answers and sends the next poll; true when state() changed.
  bool loop(uint32_t nowMs);

  const RadioState& state() const { return state_; }
  uint32_t messagesReceived() const { return messagesReceived_; }

 private:
  enum Query : uint8_t {
    FreqA, FreqB, Info, ModeMain, ModeSub, TxState, TxBand, OpBand, Antenna, kQueryCount
  };

  void reset(uint32_t nowMs);
  void handle(std::string_view message, uint32_t nowMs);
  bool decode(std::string_view message);
  void sendQuery(Query query, uint32_t nowMs);
  void send(std::string_view text);
  void markUnsupported(Query query);
  bool wanted(Query query) const;
  const char* queryText(Query query) const;
  uint32_t pollInterval() const;
  // Rebuilds state_ from the decoded values; true when it changed. Only called when dirty_.
  bool refresh();

  CatLinkConfig config_;
  const CatModel* model_ = &catModel(CatModelId::Ftdx10);
  ICatPort* port_ = nullptr;
  cat::MessageParser parser_;
  RadioState state_;

  bool supported_[kQueryCount] = {};
  uint8_t misses_[kQueryCount] = {};
  bool pending_ = false;
  Query pendingQuery_ = FreqA;
  Query nextQuery_ = FreqA;
  uint32_t lastPollMs_ = 0;
  uint32_t lastHeardMs_ = 0;
  bool heard_ = false;
  uint32_t messagesReceived_ = 0;

  struct Vfo {
    bool known = false;
    uint32_t hz = 0;
    const char* mode = nullptr;
  };
  Vfo vfo_[2];
  uint8_t rxVfo_ = 0;  // Kenwood IF / TS-990 CB: the VFO or band the operator works on
  uint8_t txVfo_ = 0;  // VFO or band that transmits
  bool split_ = false;
  int8_t antenna_ = -1;  // 0 = ANT1, -1 = unknown
  RadioLink link_ = RadioLink::Disconnected;
  bool transmitting_ = false;
  bool dirty_ = false;
};

}  // namespace bumblebxx
