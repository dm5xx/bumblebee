#include "config/JsonFile.h"

#include <LittleFS.h>

#include "util/Log.h"

namespace bumblebxx {

bool readJsonFile(const char* path, JsonDocument& doc) {
  if (!LittleFS.exists(path)) return false;
  File file = LittleFS.open(path, "r");
  if (!file) return false;
  if (file.size() > kMaxJsonFileSize) {
    BB_LOG("Cannot read %s: %u bytes, more than %u", path, static_cast<unsigned>(file.size()),
           static_cast<unsigned>(kMaxJsonFileSize));
    file.close();
    return false;
  }
  const DeserializationError error = deserializeJson(doc, file);
  file.close();
  if (error) {
    BB_LOG("Cannot parse %s: %s", path, error.c_str());
    return false;
  }
  return true;
}

namespace {

// ArduinoJson writer that compares the serialized output with the stored file byte by byte.
class FileCompareWriter {
 public:
  explicit FileCompareWriter(File& file) : file_(file) {}
  size_t write(uint8_t c) {
    if (same_) same_ = file_.read() == c;
    return 1;
  }
  size_t write(const uint8_t* data, size_t length) {
    for (size_t i = 0; i < length && same_; ++i) write(data[i]);
    return length;
  }
  bool same() const { return same_; }

 private:
  File& file_;
  bool same_ = true;
};

bool fileMatches(const char* path, const JsonDocument& doc) {
  if (!LittleFS.exists(path)) return false;
  File file = LittleFS.open(path, "r");
  if (!file) return false;
  bool same = file.size() == measureJson(doc);
  if (same) {
    FileCompareWriter writer(file);
    serializeJson(doc, writer);
    same = writer.same();
  }
  file.close();
  return same;
}

}  // namespace

bool writeJsonFile(const char* path, const JsonDocument& doc) {
  // Out of memory while the document was built: ArduinoJson leaves members out without another sign. Such a
  // document has a valid size and would replace the good file with one that lacks settings or rules.
  if (doc.overflowed()) {
    BB_LOG("%s not written: out of memory while collecting its content", path);
    return false;
  }
  if (fileMatches(path, doc)) {
    BB_LOG("%s unchanged, not written", path);
    return true;
  }
  const String tempPath = String(path) + ".tmp";
  File file = LittleFS.open(tempPath, "w");
  if (!file) {
    BB_LOG("Cannot open %s for writing", tempPath.c_str());
    return false;
  }
  // A file written only in part (flash full) must never replace the good one.
  const size_t expected = measureJson(doc);
  const size_t written = serializeJson(doc, file);
  file.close();
  // close() does not report a failed last flush (core 2.0.17 ignores the fclose result), so the byte count alone
  // proves nothing: read the file back before it replaces the good one.
  if (written != expected || !fileMatches(tempPath.c_str(), doc)) {
    BB_LOG("Writing %s failed: %u of %u bytes", tempPath.c_str(), static_cast<unsigned>(written),
           static_cast<unsigned>(expected));
    LittleFS.remove(tempPath);
    return false;
  }
  if (!LittleFS.rename(tempPath, path)) {
    BB_LOG("Renaming %s failed", tempPath.c_str());
    return false;
  }
  return true;
}

}  // namespace bumblebxx
