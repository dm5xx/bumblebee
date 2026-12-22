#pragma once

#include <string>

#include "core/BridgeCommand.h"
#include "core/BridgeSchedule.h"
#include "core/CivProtocol.h"
#include "core/CivRigEmulator.h"
#include "core/ICivPort.h"

namespace bumblebxx {

// The CI-V bridge without hardware or framework: reports a value (source or URL command) as an Icom rig at address
// on its port. run() answers frequency/mode polls and sends transceive 00/01 on every change and every interval.
// app/CivBridge decides whether it runs and feeds it the source's value.
class CivBridgeEngine {
 public:
  void setPort(ICivPort* port);
  ICivPort* port() const { return port_; }

  void run(const RigValue& source, uint8_t address, uint32_t intervalMs, uint32_t nowMs);
  // Not running: nothing reported, a URL command is dropped, the next run() announces at once.
  void stop();
  // Reports value until the source differs from sourceNow.
  void command(const RigValue& value, const RigValue& sourceNow) { override_.set(value, sourceNow); }

  const CivRigEmulator& rig() const { return rig_; }
  bool commandActive() const { return override_.active(); }
  uint32_t framesSent() const { return framesSent_; }
  uint32_t pollsAnswered() const { return pollsAnswered_; }

 private:
  void update(const RigValue& value, uint8_t address);
  void send(const uint8_t* data, size_t length);

  ICivPort* port_ = nullptr;
  CivRigEmulator rig_;
  RigOverride override_;
  BridgeSchedule schedule_;
  civ::FrameParser parser_;
  uint32_t lastByteMs_ = 0;
  bool changed_ = false;  // a change that waits for a free bus
  uint32_t framesSent_ = 0;
  uint32_t pollsAnswered_ = 0;
  // Last mode name and its CI-V code: the table lookup runs only when the name changes.
  std::string modeName_;
  bool modeKnown_ = false;
  uint8_t modeCode_ = 0;
};

}  // namespace bumblebxx
