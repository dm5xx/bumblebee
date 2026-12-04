#include "core/CatRigEmulator.h"

#include <cstdio>
#include <cstring>

#include "core/CatProtocol.h"

namespace bumblebxx {

namespace {

size_t copy(char* out, size_t capacity, const char* text) {
  const size_t length = strlen(text);
  if (length >= capacity) return 0;
  memcpy(out, text, length + 1);
  return length;
}

bool isLetters(std::string_view text) {
  for (char c : text) {
    if (c < 'A' || c > 'Z') return false;
  }
  return !text.empty();
}

}  // namespace

bool CatRigEmulator::setMode(std::string_view name) {
  char code = 0;
  modeKnown_ = cat::modeCode(model_->modes, name, code);
  mode_ = modeKnown_ ? code : 0;
  return modeKnown_;
}

size_t CatRigEmulator::modeMessage(char* out, size_t capacity) const {
  if (!modeKnown_) return 0;
  const char* prefix = model_->dialect == CatDialect::Ts990 ? "OM0" : model_->family == CatFamily::Yaesu ? "MD0" : "MD";
  const int n = snprintf(out, capacity, "%s%c;", prefix, mode_);
  return n > 0 && static_cast<size_t>(n) < capacity ? static_cast<size_t>(n) : 0;
}

size_t CatRigEmulator::announce(char* out, size_t capacity) const {
  if (!hasFrequency_) return 0;
  size_t length = cat::formatFrequency(out, capacity, "FA", hz_, cat::frequencyDigits(model_->family));
  if (length == 0) return 0;
  length += modeMessage(out + length, capacity - length);
  return length;
}

// IF answer on receive, VFO A, simplex, no RIT/XIT. Unknown mode: '0' (no mode in any table).
size_t CatRigEmulator::info(char* out, size_t capacity) const {
  return cat::formatInfo(out, capacity, *model_, hz_, modeKnown_ ? mode_ : '0', false);
}

size_t CatRigEmulator::answer(std::string_view request, char* out, size_t capacity) const {
  const CatModel& m = *model_;
  const bool yaesu = m.family == CatFamily::Yaesu;
  const uint8_t digits = cat::frequencyDigits(m.family);

  if (request == "FA" || request == "FB") {
    if (!hasFrequency_) return copy(out, capacity, "?;");
    return cat::formatFrequency(out, capacity, request == "FA" ? "FA" : "FB", hz_, digits);
  }
  if (request == "IF") return hasFrequency_ ? info(out, capacity) : copy(out, capacity, "?;");
  if ((yaesu && request == "MD0") || (m.dialect == CatDialect::Ts990 && request == "OM0") ||
      (!yaesu && m.dialect != CatDialect::Ts990 && request == "MD")) {
    return modeKnown_ ? modeMessage(out, capacity) : copy(out, capacity, "?;");
  }
  if (yaesu && request == "TX") return copy(out, capacity, "TX0;");
  if (m.family == CatFamily::Elecraft && request == "TQ") return copy(out, capacity, "TQ0;");
  if (request == "FT") return copy(out, capacity, "FT0;");
  if (request == "FR" && !yaesu) return copy(out, capacity, "FR0;");
  if (request == "AI") return copy(out, capacity, "AI0;");
  // A read the emulated rig does not know; a set command (with parameters) gets no reply, as on a real rig.
  return isLetters(request) && request.size() <= 3 ? copy(out, capacity, "?;") : 0;
}

}  // namespace bumblebxx
