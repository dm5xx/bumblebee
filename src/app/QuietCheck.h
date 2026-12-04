#pragma once

#include "app/RadioHub.h"
#include "config/PersistenceService.h"
#include "core/FirmwareUpload.h"
#include "core/ISystem.h"
#include "core/IUrlTrigger.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

// A restart now would go unnoticed: no transmission, no URL call or OFF->ON switch running, no rule waiting in
// its debounce, nothing waiting to be saved, no firmware upload running.
class QuietCheck : public IQuietCheck {
 public:
  QuietCheck(const RadioHub& radios, const RuleEngine& rules, const IFireLog& fires,
             const PersistenceService& persistence, const FirmwareUpload& upload)
      : radios_(radios), rules_(rules), fires_(fires), persistence_(persistence), upload_(upload) {}

  bool quiet() const override {
    return !radios_.active().state().transmitting && !rules_.settling() && !fires_.busy() && !persistence_.pending() &&
           !upload_.busy();
  }

 private:
  const RadioHub& radios_;
  const RuleEngine& rules_;
  const IFireLog& fires_;
  const PersistenceService& persistence_;
  const FirmwareUpload& upload_;
};

}  // namespace bumblebxx
