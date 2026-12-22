#pragma once

#include <memory>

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

namespace bumblebxx {

// Owns the one radio source the settings select. Only that source is created (once, in setup()); the others
// never take RAM. Switching the source goes through a reboot (ConnectionApi), so it is never replaced at run time.
// It is also the FlexRadio endpoint (INetworkEndpoint): a new address reaches the Flex source when it is the
// active one; otherwise it is only stored in the settings.
class ActiveSource : public INetworkEndpoint {
 public:
  // settings is not const: the logger source stores the station ids it learns (and asks saver to save them).
  ActiveSource(Settings& settings, ISaveScheduler& saver, const INetworkStatus& network, mg_mgr& manager)
      : settings_(settings), saver_(saver), network_(network), manager_(manager) {}

  // Once, in setup(). The ports are the hardware of the CI-V and serial CAT sources (nullptr = none).
  IRadioSource& create(SourceId id, ICivPort* civPort, ICatPort* catPort);

  void setEndpoint(const std::string& host, uint16_t port) override;

  // The typed source when it is the active one, else nullptr.
  const FlexRadioSource* flex() const { return flex_; }
  ICivPortUser* civ() const { return civ_; }
  ICatPortUser* cat() const { return cat_; }
  const LoggerSource* logger() const { return logger_; }

 private:
  Settings& settings_;
  ISaveScheduler& saver_;
  const INetworkStatus& network_;
  mg_mgr& manager_;
  std::unique_ptr<IRadioSource> source_;
  FlexRadioSource* flex_ = nullptr;
  CivRadioSource* civ_ = nullptr;
  CatRadioSource* cat_ = nullptr;
  LoggerSource* logger_ = nullptr;
};

}  // namespace bumblebxx
