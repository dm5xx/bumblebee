#pragma once

#include <memory>

#include "app/RadioHub.h"
#include "config/PersistenceService.h"
#include "config/Settings.h"
#include "core/Channels.h"
#include "core/ICatPort.h"
#include "core/ICivPort.h"
#include "core/INetworkEndpoint.h"
#include "core/IRadioSource.h"
#include "core/ISystem.h"
#include "radio/CatRadioSource.h"
#include "radio/CivRadioSource.h"
#include "radio/FlexRadioSource.h"
#include "radio/LoggerSource.h"
#include "radio/TciRadioSource.h"

namespace bumblebxx {

// Owns the radio sources that are switched on in the settings. Only those are created (once, in setup()): a source
// that is off takes no RAM, no socket and no loop time. Switching one on or off goes through a reboot
// (ConnectionApi), so sources never come or go at run time.
class SourceSet {
 public:
  // settings is not const: the logger source stores the station ids it learns (and asks saver to save them).
  SourceSet(Settings& settings, ISaveScheduler& saver, const INetworkStatus& network, mg_mgr& manager)
      : settings_(settings), saver_(saver), network_(network), manager_(manager) {}

  // Once, in setup(): creates the sources that are on and adds them to the hub. The ports are the hardware of the
  // CI-V and serial CAT sources (nullptr = none).
  void create(RadioHub& hub, ICivPort* civPort, ICatPort* catPort);

  // A new address reaches the source when it exists; otherwise it is only stored in the settings.
  INetworkEndpoint& flexEndpoint() { return flexEndpoint_; }
  INetworkEndpoint& tciEndpoint() { return tciEndpoint_; }

  // nullptr while the source is off.
  const FlexRadioSource* flex() const { return flex_.get(); }
  const TciRadioSource* tci() const { return tci_.get(); }
  ICivPortUser* civ() const { return civ_.get(); }
  ICatPortUser* cat() const { return cat_.get(); }
  const LoggerSource* logger() const { return logger_.get(); }

 private:
  struct OptionalEndpoint : INetworkEndpoint {
    INetworkEndpoint* target = nullptr;
    void setEndpoint(const std::string& host, uint16_t port) override {
      if (target != nullptr) target->setEndpoint(host, port);
    }
  };

  Settings& settings_;
  ISaveScheduler& saver_;
  const INetworkStatus& network_;
  mg_mgr& manager_;
  std::unique_ptr<FlexRadioSource> flex_;
  std::unique_ptr<CivRadioSource> civ_;
  std::unique_ptr<CatRadioSource> cat_;
  std::unique_ptr<LoggerSource> logger_;
  std::unique_ptr<TciRadioSource> tci_;
  OptionalEndpoint flexEndpoint_;
  OptionalEndpoint tciEndpoint_;
};

}  // namespace bumblebxx
