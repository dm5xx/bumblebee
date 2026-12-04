#include "app/OtaFirmwareWriter.h"

#include <Update.h>
#include <esp_ota_ops.h>

namespace bumblebxx {

size_t OtaFirmwareWriter::maxSize() const {
  const esp_partition_t* next = esp_ota_get_next_update_partition(nullptr);
  return next != nullptr ? next->size : 0;
}

bool OtaFirmwareWriter::failed() {
  error_ = Update.errorString();
  return false;
}

bool OtaFirmwareWriter::begin(size_t size) {
  error_.clear();
  return Update.begin(size, U_FLASH) || failed();
}

bool OtaFirmwareWriter::write(const uint8_t* data, size_t length) {
  // Update::write does not change the data; its signature just lacks const.
  return Update.write(const_cast<uint8_t*>(data), length) == length || failed();
}

bool OtaFirmwareWriter::finish() { return Update.end(false) || failed(); }

void OtaFirmwareWriter::abort() { Update.abort(); }

}  // namespace bumblebxx
