#include "app/ActiveSource.h"

namespace bumblebxx {

IRadioSource& ActiveSource::create(SourceId id, ICivPort* civPort, ICatPort* catPort) {
  switch (id) {
    case SourceId::Civ:
      civ_ = new CivRadioSource(settings_.civ);
      source_.reset(civ_);
      civ_->setPort(civPort);
      break;
    case SourceId::Cat:
      cat_ = new CatRadioSource(settings_.cat);
      source_.reset(cat_);
      cat_->setPort(catPort);
      break;
    case SourceId::Logger:
      logger_ = new LoggerSource(settings_.logger, saver_, network_, manager_);
      source_.reset(logger_);
      break;
    case SourceId::Flex:
    default:
      flex_ = new FlexRadioSource(network_, manager_);
      source_.reset(flex_);
      flex_->setEndpoint(settings_.flex.host.c_str(), settings_.flex.port);
      break;
  }
  return *source_;
}

void ActiveSource::setEndpoint(const std::string& host, uint16_t port) {
  if (flex_ != nullptr) flex_->setEndpoint(host, port);
}

}  // namespace bumblebxx
