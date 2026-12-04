#pragma once

#include "core/FirmwareUpload.h"

namespace bumblebxx {

// IFirmwareWriter on Arduino's Update: writes into the next OTA partition and boots it after finish().
class OtaFirmwareWriter : public IFirmwareWriter {
 public:
  size_t maxSize() const override;
  bool begin(size_t size) override;
  bool write(const uint8_t* data, size_t length) override;
  bool finish() override;
  void abort() override;
  std::string error() const override { return error_; }

 private:
  bool failed();
  std::string error_;
};

}  // namespace bumblebxx
