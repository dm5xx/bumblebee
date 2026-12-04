#pragma once

namespace bumblebxx {

// "BUMBLEBXX-FIRMWARE:<version>:<variant>" (variant normal or simulation): kept in the image so an uploaded file
// can be recognised as a Bumblebxx firmware (core/FirmwareUpload) and the UI can show what it is.
const char* firmwareId();
// "<version>:<variant>", the part after the marker.
const char* firmwareInfo();

}  // namespace bumblebxx
