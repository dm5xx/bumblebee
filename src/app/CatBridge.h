#pragma once

#include <memory>

#include "app/RadioHub.h"
#include "config/Settings.h"
#include "core/BridgeCommand.h"
#include "core/CatBridgeEngine.h"
#include "core/ICatPort.h"

namespace bumblebxx {

// Serial bridge: sends the frequency and mode of the TX slice of settings.source over serial CAT as a Kenwood, Elecraft
// or Yaesu rig (settings.model) would (core/CatBridgeEngine: FA + mode on every change and every intervalS, answers
// read commands). Use case: an OM Power OM4000A on its TCVR RS-232 port. Runs next to the CI-V bridge (each
// follows its own source). Not available while the serial CAT source is on, because that source uses the serial port. A URL command
// (GET /api/bridge/set) sets frequency/mode directly; it wins until the source's value changes.
// Memory: the engine exists only when the bridge was enabled at boot and the serial CAT source is off; switching
// the bridge on or off saves and reboots (BridgeApi).
class CatBridge : public ICatPortUser {
 public:
  CatBridge(const RadioHub& radios, const SerialBridgeSettings& settings) : radios_(radios), settings_(settings) {}

  // In setup(), after the sources were added: creates the engine when the bridge can run.
  void begin();
  void setPort(ICatPort* port) override;
  void loop();

  // Empty when the bridge runs; otherwise why it does not.
  const char* blockedReason() const;
  bool running() const { return blockedReason()[0] == '\0'; }
  const char* portDescription() const { return port_ != nullptr ? port_->description() : ""; }
  bool hasFrequency() const { return engine_ && engine_->rig().hasFrequency(); }
  uint32_t frequencyHz() const { return engine_ ? engine_->rig().frequencyHz() : 0; }
  // Name of the mode it reports, "" when none.
  const char* modeName() const;
  uint32_t messagesSent() const { return engine_ ? engine_->messagesSent() : 0; }
  uint32_t pollsAnswered() const { return engine_ ? engine_->pollsAnswered() : 0; }

  // Reports value instead of the source's until the source's value changes. Returns nullptr when taken, else why
  // not (blockedReason()). Announced on the next loop().
  const char* command(const RigValue& value);
  bool commandActive() const { return engine_ && engine_->commandActive(); }

 private:
  // Nothing while the chosen source is off: a URL command still gets through.
  RigValue sourceValue() const {
    const IRadioSource* source = radios_.source(settings_.source);
    return source != nullptr ? txSliceValue(source->state()) : RigValue();
  }

  const RadioHub& radios_;
  const SerialBridgeSettings& settings_;
  ICatPort* port_ = nullptr;
  std::unique_ptr<CatBridgeEngine> engine_;
};

}  // namespace bumblebxx
