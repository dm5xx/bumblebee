#include "core/IRadioSource.h"

namespace bumblebee {

const char* radioLinkName(RadioLink link) {
  switch (link) {
    case RadioLink::Connected:
      return "connected";
    case RadioLink::Connecting:
      return "connecting";
    case RadioLink::Disconnected:
    default:
      return "disconnected";
  }
}

}  // namespace bumblebee
