#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace bumblebxx {

// Every Bumblebxx firmware image contains "BUMBLEBXX-FIRMWARE:<version>:<variant>" (app/FirmwareInfo.cpp).
// An upload without it is refused, so a foreign image never replaces the running firmware.
constexpr char kFirmwareMarker[] = "BUMBLEBXX-FIRMWARE:";
constexpr uint8_t kEsp32ImageMagic = 0xE9;  // first byte of an ESP32 app image (esp_image_header_t)

// Finds kFirmwareMarker in a byte stream that arrives in pieces and reads the text after it ("0.3.0:normal").
class FirmwareMarkerScanner {
 public:
  static constexpr size_t kMaxInfo = 40;
  void reset();
  void feed(const uint8_t* data, size_t length);
  bool found() const { return complete_; }
  const std::string& info() const { return info_; }

 private:
  size_t matched_ = 0;  // characters of the marker matched so far
  bool inInfo_ = false;
  bool complete_ = false;
  std::string info_;
};

// Writes a new firmware into the update partition (implemented with Arduino's Update on the device).
class IFirmwareWriter {
 public:
  virtual ~IFirmwareWriter() = default;
  virtual size_t maxSize() const = 0;  // size of the partition the update goes to; 0 = no OTA partition
  virtual bool begin(size_t size) = 0;
  virtual bool write(const uint8_t* data, size_t length) = 0;
  // All bytes written: check the image and boot it next time.
  virtual bool finish() = 0;
  virtual void abort() = 0;
  virtual std::string error() const = 0;
};

// Firmware upload from the web UI in chunks (POST /api/update?offset=&size=, raw body): the request handler only
// checks and buffers a chunk, loop() writes it to flash (no flash writes in request handlers). Chunks must come
// in order; offset 0 starts a new upload. After the last chunk and the marker check the update is Done and the
// caller reboots. The chunk buffer exists only while an upload runs (8 KB of heap, not kept for the whole uptime).
class FirmwareUpload {
 public:
  static constexpr size_t kMaxChunk = 8192;
  static constexpr uint32_t kIdleTimeoutMs = 30000;

  enum class State { Idle, Receiving, Done, Failed };
  struct Answer {
    int status = 200;  // HTTP status for the request
    std::string error;
    bool ok() const { return status == 200; }
  };

  explicit FirmwareUpload(IFirmwareWriter& writer) : writer_(writer) {}

  Answer accept(size_t offset, size_t size, const uint8_t* data, size_t length, uint32_t nowMs);
  // Writes the buffered chunk; true when the update just became Done.
  bool loop(uint32_t nowMs);

  // The running firmware is still on trial (first minute after an update): no new upload may start.
  void setOnTrial(bool onTrial) { onTrial_ = onTrial; }

  State state() const { return state_; }
  // An upload is running (also while its last chunk is written).
  bool busy() const { return state_ == State::Receiving; }
  size_t received() const { return received_; }
  // Largest firmware the update partition takes; 0 = no OTA layout.
  size_t maxSize() const { return writer_.maxSize(); }
  size_t size() const { return size_; }
  const std::string& error() const { return error_; }
  // "<version>:<variant>" of the uploaded image, once its marker was seen.
  const std::string& uploadedInfo() const { return marker_.info(); }
  // The chunk buffer is allocated (only between the first chunk and Done/Failed).
  bool holdsBuffer() const { return buffer_ != nullptr; }

 private:
  void fail(const std::string& error);
  void releaseBuffer() { buffer_.reset(); }

  IFirmwareWriter& writer_;
  State state_ = State::Idle;
  size_t size_ = 0;
  size_t received_ = 0;
  bool begun_ = false;
  bool onTrial_ = false;
  uint32_t lastChunkMs_ = 0;
  std::unique_ptr<uint8_t[]> buffer_;
  size_t pending_ = 0;
  FirmwareMarkerScanner marker_;
  std::string error_;
};

}  // namespace bumblebxx
