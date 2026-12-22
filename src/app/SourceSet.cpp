#include "app/SourceSet.h"

namespace bumblebxx {

void SourceSet::create(RadioHub& hub, ICivPort* civPort, ICatPort* catPort) {
  if (settings_.sourceOn(SourceId::Flex)) {
    flex_.reset(new FlexRadioSource(network_, manager_));
    flexEndpoint_.target = flex_.get();
    flex_->setEndpoint(settings_.flex.host.c_str(), settings_.flex.port);
    hub.add(SourceId::Flex, *flex_);
  }
  if (settings_.sourceOn(SourceId::Civ)) {
    civ_.reset(new CivRadioSource(settings_.civ));
    civ_->setPort(civPort);
    hub.add(SourceId::Civ, *civ_);
  }
  if (settings_.sourceOn(SourceId::Cat)) {
    cat_.reset(new CatRadioSource(settings_.cat));
    cat_->setPort(catPort);
    hub.add(SourceId::Cat, *cat_);
  }
  if (settings_.sourceOn(SourceId::Logger)) {
    logger_.reset(new LoggerSource(settings_.logger, saver_, network_, manager_));
    hub.add(SourceId::Logger, *logger_);
  }
  if (settings_.sourceOn(SourceId::Tci)) {
    tci_.reset(new TciRadioSource(network_, manager_));
    tciEndpoint_.target = tci_.get();
    tci_->setEndpoint(settings_.tci.host.c_str(), settings_.tci.port);
    hub.add(SourceId::Tci, *tci_);
  }
}

}  // namespace bumblebxx
