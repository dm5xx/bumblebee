#pragma once

#include "config/Settings.h"
#include "core/CivRigClient.h"
#include "core/ICivPort.h"
#include "core/IRadioSource.h"

namespace bumblebxx {

// An Icom rig over CI-V: main and sub receiver (channels Main/Sub), mode, antenna ANT1/ANT2 and
// transmit state. Reads its settings on every pass, so changes on the Connect page apply at once.
// Without a port (no CI-V hardware yet) the link stays disconnected.
class CivRadioSource : public IRadioSource, public ICivPortUser {
 public:
  explicit CivRadioSource(const CivSettings& settings) : settings_(settings) {}

  const char* name() const override { return "Icom CI-V"; }
  const char* tag() const override { return "CIV"; }
  void begin() override;
  void loop() override;
  const RadioState& state() const override { return client_.state(); }
  void setListener(IRadioListener* listener) override { listener_ = listener; }
  void describe(InfoList& out) const override;

  void setPort(ICivPort* port) override;

 private:
  CivLinkConfig linkConfig() const;

  const CivSettings& settings_;
  CivRigClient client_;
  IRadioListener* listener_ = nullptr;
};

}  // namespace bumblebxx
