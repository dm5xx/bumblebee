#pragma once

#include <memory>

#include "app/RadioHub.h"
#include "config/Settings.h"
#include "core/BridgeCommand.h"
#include "core/CivBridgeEngine.h"
#include "core/ICivPort.h"

namespace bumblebxx {

// Bridge mode, always next to the rules: sends the frequency and mode of the TX slice of settings.source over CI-V as an Icom
// rig would (core/CivBridgeEngine: transceive messages on change and every intervalS, answers
// frequency/mode polls to its address). Use case: an OM Power PA that follows an Icom rig. Not
// available while the CI-V source is on, because that source uses the one CI-V port. A URL
// command (GET /api/bridge/set) sets frequency/mode directly; it wins until the source's value changes.
// Memory: the engine (emulator, parser, schedule) exists only when the bridge was enabled at boot and the CI-V
// source is off; switching the bridge on or off saves and reboots (BridgeApi). Without it this is a few bytes.
class CivBridge : public ICivPortUser {
 public:
  CivBridge(const RadioHub& radios, const BridgeSettings& settings) : radios_(radios), settings_(settings) {}

  // In setup(), after the sources were added: creates the engine when the bridge can run.
  void begin();
  void setPort(ICivPort* port) override;
  void loop();

  // Empty when the bridge runs; otherwise why it does not.
  const char* blockedReason() const;
  bool running() const { return blockedReason()[0] == '\0'; }
  const char* portDescription() const { return port_ != nullptr ? port_->description() : ""; }
  bool hasFrequency() const { return engine_ && engine_->rig().hasFrequency(); }
  uint32_t frequencyHz() const { return engine_ ? engine_->rig().frequencyHz() : 0; }
  // Name of the mode it reports, "" when none.
  const char* modeName() const;
  uint32_t framesSent() const { return engine_ ? engine_->framesSent() : 0; }
  uint32_t pollsAnswered() const { return engine_ ? engine_->pollsAnswered() : 0; }

  // Reports value instead of the source's until the source's value changes. Returns nullptr when
  // taken, else why not (blockedReason()). Announced on the next loop().
  const char* command(const RigValue& value);
  // True while the reported value comes from a URL command.
  bool commandActive() const { return engine_ && engine_->commandActive(); }

 private:
  // Nothing while the chosen source is off: a URL command still gets through.
  RigValue sourceValue() const {
    const IRadioSource* source = radios_.source(settings_.source);
    return source != nullptr ? txSliceValue(source->state()) : RigValue();
  }

  const RadioHub& radios_;
  const BridgeSettings& settings_;
  ICivPort* port_ = nullptr;
  std::unique_ptr<CivBridgeEngine> engine_;
};

}  // namespace bumblebxx
