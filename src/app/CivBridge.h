#pragma once

#include "app/RadioHub.h"
#include "config/Settings.h"
#include "core/CivProtocol.h"
#include "core/CivRigEmulator.h"
#include "core/ICivPort.h"

#include <string>

namespace bumblebxx {

// Bridge mode: sends the frequency and mode of the active source's TX slice over CI-V as an Icom
// rig would (transceive messages on change and every intervalS) and answers frequency/mode polls
// to its address. Use case: an OM Power PA that follows an Icom rig. Not available while CI-V is
// the active source, because that source uses the one CI-V port.
class CivBridge : public ICivPortUser {
 public:
  CivBridge(const RadioHub& radios, const BridgeSettings& settings) : radios_(radios), settings_(settings) {}

  void setPort(ICivPort* port) override;
  void loop();

  // Empty when the bridge runs; otherwise why it does not.
  const char* blockedReason() const;
  bool running() const { return blockedReason()[0] == '\0'; }
  const CivRigEmulator& rig() const { return rig_; }
  const char* portDescription() const { return port_ != nullptr ? port_->description() : ""; }
  uint32_t framesSent() const { return framesSent_; }
  uint32_t pollsAnswered() const { return pollsAnswered_; }

 private:
  void updateRig();
  void send(const uint8_t* data, size_t length);

  const RadioHub& radios_;
  const BridgeSettings& settings_;
  ICivPort* port_ = nullptr;
  CivRigEmulator rig_;
  civ::FrameParser parser_;
  uint32_t lastAnnounceMs_ = 0;
  bool announced_ = false;
  uint32_t framesSent_ = 0;
  uint32_t pollsAnswered_ = 0;
  // Last mode name and its CI-V code: the table lookup runs only when the mode text changes.
  std::string modeName_;
  bool modeKnown_ = false;
  uint8_t modeCode_ = 0;
};

}  // namespace bumblebxx
