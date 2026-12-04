#include "app/FirmwareInfo.h"

#include "core/FirmwareUpload.h"

namespace bumblebxx {

namespace {

#if BUMBLEBXX_SIMULATION
#define BUMBLEBXX_VARIANT "simulation"
#else
#define BUMBLEBXX_VARIANT "normal"
#endif

// One string literal, so the marker and its info lie back to back in the image.
const char kId[] = "BUMBLEBXX-FIRMWARE:" BUMBLEBXX_VERSION ":" BUMBLEBXX_VARIANT;
static_assert(sizeof("BUMBLEBXX-FIRMWARE:") == sizeof(kFirmwareMarker), "marker text differs from kFirmwareMarker");

}  // namespace

const char* firmwareId() { return kId; }
const char* firmwareInfo() { return kId + sizeof(kFirmwareMarker) - 1; }

}  // namespace bumblebxx
