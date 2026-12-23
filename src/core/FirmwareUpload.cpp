#include "core/FirmwareUpload.h"

#include <cstring>
#include <new>

namespace bumblebxx {

namespace {

constexpr size_t kMarkerLength = sizeof(kFirmwareMarker) - 1;

// KMP failure table: longest proper prefix of the marker that is also a suffix of its first i+1 characters.
struct MarkerTable {
  size_t fallback[kMarkerLength] = {};
  constexpr MarkerTable() {
    for (size_t i = 1, k = 0; i < kMarkerLength; ++i) {
      while (k > 0 && kFirmwareMarker[i] != kFirmwareMarker[k]) k = fallback[k - 1];
      if (kFirmwareMarker[i] == kFirmwareMarker[k]) ++k;
      fallback[i] = k;
    }
  }
};
constexpr MarkerTable kTable;

}  // namespace

void FirmwareMarkerScanner::reset() { *this = FirmwareMarkerScanner(); }

void FirmwareMarkerScanner::feed(const uint8_t* data, size_t length) {
  for (size_t i = 0; i < length && !complete_; ++i) {
    const char c = static_cast<char>(data[i]);
    if (inInfo_) {
      if (c == '\0' && info_.empty()) {
        inInfo_ = false;  // the bare marker constant (kFirmwareMarker itself): keep looking for the real one
        matched_ = 0;
      } else if (c == '\0' || info_.size() >= kMaxInfo) {
        complete_ = true;
      } else {
        info_ += c;
      }
      continue;
    }
    while (matched_ > 0 && c != kFirmwareMarker[matched_]) matched_ = kTable.fallback[matched_ - 1];
    if (c == kFirmwareMarker[matched_] && ++matched_ == kMarkerLength) inInfo_ = true;
  }
}

FirmwareUpload::Answer FirmwareUpload::accept(size_t offset, size_t size, const uint8_t* data, size_t length,
                                              uint32_t nowMs) {
  if (length == 0 || length > kMaxChunk) return {400, "A chunk must have 1-" + std::to_string(kMaxChunk) + " bytes"};
  if (offset == 0) {
    // Arduino's Update has no guard of its own (it does not use esp_ota_begin): a new upload now would overwrite
    // the slot that boots next, or the only confirmed image while the running one is still on trial.
    if (state_ == State::Done) return {409, "The update is complete: the device restarts"};
    if (onTrial_) {
      return {409, "The running firmware is still on trial (first minute after an update): try again in a minute"};
    }
    if (state_ == State::Receiving && begun_) writer_.abort();
    state_ = State::Idle;
    begun_ = false;
    pending_ = 0;
    received_ = 0;
    error_.clear();
    marker_.reset();
    const size_t limit = writer_.maxSize();
    if (limit == 0) return {409, "This device has no update partition: flash it once over USB with the update layout"};
    if (size == 0 || size > limit) {
      return {400, "Firmware size " + std::to_string(size) + " bytes, allowed 1-" + std::to_string(limit)};
    }
    if (data[0] != kEsp32ImageMagic) return {400, "Not an ESP32 firmware image"};
    if (!buffer_) buffer_.reset(new (std::nothrow) uint8_t[kMaxChunk]);
    if (!buffer_) return {503, "Not enough free memory for the update right now, try again"};
    state_ = State::Receiving;
    size_ = size;
  } else {
    if (state_ != State::Receiving) return {409, "No update running: start again at offset 0"};
    if (size != size_) return {409, "Size changed during the update"};
    if (offset != received_) return {409, "Expected offset " + std::to_string(received_)};
  }
  if (pending_ > 0) return {503, "Busy writing, send the chunk again"};
  if (length > size_ - received_) return {400, "Chunk goes beyond the firmware size"};

  memcpy(buffer_.get(), data, length);
  pending_ = length;
  received_ += length;
  lastChunkMs_ = nowMs;
  marker_.feed(data, length);
  return {};
}

bool FirmwareUpload::loop(uint32_t nowMs) {
  if (state_ != State::Receiving) return false;
  if (pending_ == 0) {
    if (nowMs - lastChunkMs_ >= kIdleTimeoutMs) fail("Upload stopped: no data for 30 s");
    return false;
  }
  if (!begun_) {
    if (!writer_.begin(size_)) {
      fail(writer_.error());
      return false;
    }
    begun_ = true;
  }
  const size_t length = pending_;
  pending_ = 0;
  if (!writer_.write(buffer_.get(), length)) {
    fail(writer_.error());
    return false;
  }
  if (received_ < size_) return false;
  if (!marker_.found()) {
    fail("Not a Bumblebxx firmware");
    return false;
  }
  if (!writer_.finish()) {
    begun_ = false;  // the writer is done either way
    fail(writer_.error());
    return false;
  }
  state_ = State::Done;
  releaseBuffer();
  return true;
}

void FirmwareUpload::fail(const std::string& error) {
  if (begun_) writer_.abort();
  begun_ = false;
  pending_ = 0;
  error_ = error.empty() ? "Update failed" : error;
  state_ = State::Failed;
  releaseBuffer();
}

}  // namespace bumblebxx
