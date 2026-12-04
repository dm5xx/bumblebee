#pragma once

#include "config/Settings.h"
#include "core/CatRigClient.h"
#include "core/ICatPort.h"
#include "core/IRadioSource.h"

namespace bumblebxx {

// A Kenwood, Elecraft or Yaesu rig over serial CAT: VFO A and VFO B (Main/Sub band on TS-990S and FTDX101) as
// channels A/B, mode, antenna (models that report it) and transmit state; what is read follows settings.model.
// Reads its settings on every pass, so changes on the Connect page apply at once.
// Without a port (no serial hardware yet) the link stays disconnected.
class CatRadioSource : public IRadioSource, public ICatPortUser {
 public:
  explicit CatRadioSource(const CatSettings& settings) : settings_(settings) {}

  const char* name() const override { return "Serial CAT"; }
  const char* tag() const override { return "CAT"; }
  void begin() override;
  void loop() override;
  const RadioState& state() const override { return client_.state(); }
  void setListener(IRadioListener* listener) override { listener_ = listener; }
  void describe(InfoList& out) const override;

  void setPort(ICatPort* port) override;

 private:
  CatLinkConfig linkConfig() const;

  const CatSettings& settings_;
  CatRigClient client_;
  IRadioListener* listener_ = nullptr;
};

}  // namespace bumblebxx
