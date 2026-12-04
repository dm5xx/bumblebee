#pragma once

#include "core/BridgeCommand.h"
#include "core/BridgeSchedule.h"
#include "core/CatProtocol.h"
#include "core/CatRigEmulator.h"
#include "core/ICatPort.h"

namespace bumblebxx {

// The serial bridge without hardware or framework: reports a value (source or URL command) as a Kenwood, Elecraft or
// Yaesu rig of the given model on its port. run() answers read commands and sends FA + mode on every change and every
// interval. app/CatBridge decides whether it runs and feeds it the source's value.
class CatBridgeEngine {
 public:
  void setPort(ICatPort* port);
  ICatPort* port() const { return port_; }

  void run(const RigValue& source, CatModelId model, uint32_t intervalMs, uint32_t nowMs);
  // Not running: nothing reported, a URL command is dropped, the next run() announces at once.
  void stop();
  // Reports value until the source differs from sourceNow.
  void command(const RigValue& value, const RigValue& sourceNow) { override_.set(value, sourceNow); }

  const CatRigEmulator& rig() const { return rig_; }
  bool commandActive() const { return override_.active(); }
  uint32_t messagesSent() const { return messagesSent_; }
  uint32_t pollsAnswered() const { return pollsAnswered_; }

 private:
  void update(const RigValue& value, CatModelId model);
  void send(const char* data, size_t length);

  ICatPort* port_ = nullptr;
  CatRigEmulator rig_;
  RigOverride override_;
  BridgeSchedule schedule_;
  cat::MessageParser parser_;
  uint32_t messagesSent_ = 0;
  uint32_t pollsAnswered_ = 0;
};

}  // namespace bumblebxx
