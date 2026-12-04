#pragma once

#include "app/RadioHub.h"
#include "config/Settings.h"
#include "core/BridgeCommand.h"
#include "core/CivBridgeEngine.h"
#include "core/ICivPort.h"

namespace bumblebxx {

// Bridge mode: sends the frequency and mode of the active source's TX slice over CI-V as an Icom
// rig would (core/CivBridgeEngine: transceive messages on change and every intervalS, answers
// frequency/mode polls to its address). Use case: an OM Power PA that follows an Icom rig. Not
// available while CI-V is the active source, because that source uses the one CI-V port. A URL
// command (GET /api/bridge/set) sets frequency/mode directly; it wins until the source's value changes.
class CivBridge : public ICivPortUser {
 public:
  CivBridge(const RadioHub& radios, const BridgeSettings& settings) : radios_(radios), settings_(settings) {}

  void setPort(ICivPort* port) override { engine_.setPort(port); }
  void loop();

  // Empty when the bridge runs; otherwise why it does not.
  const char* blockedReason() const;
  bool running() const { return blockedReason()[0] == '\0'; }
  const CivRigEmulator& rig() const { return engine_.rig(); }
  const char* portDescription() const { return engine_.port() != nullptr ? engine_.port()->description() : ""; }
  uint32_t framesSent() const { return engine_.framesSent(); }
  uint32_t pollsAnswered() const { return engine_.pollsAnswered(); }

  // Reports value instead of the source's until the source's value changes. Returns nullptr when
  // taken, else why not (blockedReason()). Announced on the next loop().
  const char* command(const RigValue& value);
  // True while the reported value comes from a URL command.
  bool commandActive() const { return engine_.commandActive(); }

 private:
  RigValue sourceValue() const { return txSliceValue(radios_.active().state()); }

  const RadioHub& radios_;
  const BridgeSettings& settings_;
  CivBridgeEngine engine_;
};

}  // namespace bumblebxx
