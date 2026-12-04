#pragma once

#include "app/RadioHub.h"
#include "config/Settings.h"
#include "core/BridgeCommand.h"
#include "core/CatBridgeEngine.h"
#include "core/ICatPort.h"

namespace bumblebxx {

// Serial bridge: sends the frequency and mode of the active source's TX slice over serial CAT as a Kenwood, Elecraft
// or Yaesu rig (settings.model) would (core/CatBridgeEngine: FA + mode on every change and every intervalS, answers
// read commands). Use case: an OM Power OM4000A on its TCVR RS-232 port. Runs next to the CI-V bridge (both send the
// same value). Not available while serial CAT is the source, because that source uses the serial port. A URL command
// (GET /api/bridge/set) sets frequency/mode directly; it wins until the source's value changes.
class CatBridge : public ICatPortUser {
 public:
  CatBridge(const RadioHub& radios, const SerialBridgeSettings& settings) : radios_(radios), settings_(settings) {}

  void setPort(ICatPort* port) override { engine_.setPort(port); }
  void loop();

  // Empty when the bridge runs; otherwise why it does not.
  const char* blockedReason() const;
  bool running() const { return blockedReason()[0] == '\0'; }
  const CatRigEmulator& rig() const { return engine_.rig(); }
  const char* portDescription() const { return engine_.port() != nullptr ? engine_.port()->description() : ""; }
  uint32_t messagesSent() const { return engine_.messagesSent(); }
  uint32_t pollsAnswered() const { return engine_.pollsAnswered(); }

  // Reports value instead of the source's until the source's value changes. Returns nullptr when taken, else why
  // not (blockedReason()). Announced on the next loop().
  const char* command(const RigValue& value);
  bool commandActive() const { return engine_.commandActive(); }

 private:
  RigValue sourceValue() const { return txSliceValue(radios_.active().state()); }

  const RadioHub& radios_;
  const SerialBridgeSettings& settings_;
  CatBridgeEngine engine_;
};

}  // namespace bumblebxx
