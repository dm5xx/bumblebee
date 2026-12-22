#include "sim/VirtualCatPa.h"

#if BUMBLEBXX_SIMULATION

#include <cstring>

namespace bumblebxx {

void VirtualCatPa::reset() {
  parser_ = cat::MessageParser{};
  line_.reset();
  heard_ = false;
  lost_ = true;
  hz_ = 0;
  mode_ = 0;
}

void VirtualCatPa::write(const uint8_t* data, size_t length) {
  uint8_t bytes[64];
  for (size_t done = 0; done < length;) {
    const size_t part = length - done < sizeof(bytes) ? length - done : sizeof(bytes);
    memcpy(bytes, data + done, part);
    done += part;
    const size_t arrived = line_.hostWrite(bytes, part);
    if (line_.fault() == SimFault::Standby) continue;
    for (size_t i = 0; i < arrived; ++i) {
      if (parser_.push(bytes[i])) handle(parser_.text());
    }
  }
}

void VirtualCatPa::handle(std::string_view m) {
  const CatModel& rig = model();
  const uint8_t digits = cat::frequencyDigits(rig.family);
  uint32_t hz = 0;
  char mode = 0;
  const bool frequency = m.substr(0, 2) == "FA" && cat::parseDigits(m.substr(2), digits, hz);
  if (frequency) {
    // FA only carries the frequency
  } else if (m.substr(0, 2) == "IF" && rig.family == CatFamily::Yaesu && m.size() >= 22 &&
             cat::parseDigits(m.substr(5), digits, hz)) {
    mode = m[21];
  } else if (m.substr(0, 2) == "IF" && rig.family != CatFamily::Yaesu && m.size() >= 30 &&
             cat::parseDigits(m.substr(2), digits, hz)) {
    mode = m[29];
  } else if ((m.substr(0, 3) == "MD0" || m.substr(0, 3) == "OM0") && m.size() >= 4) {
    mode = m[3];
  } else if (m.substr(0, 2) == "MD" && m.size() >= 3) {
    mode = m[2];
  } else {
    return;
  }
  if (hz != 0) hz_ = hz;
  if (mode != 0) mode_ = mode;
  heard_ = true;
}

void VirtualCatPa::loop(uint32_t nowMs) {
  if (heard_) {
    heard_ = false;
    lost_ = false;
    lastHeardMs_ = nowMs;
  } else if (!lost_ && nowMs - lastHeardMs_ >= kLostMs) {
    lost_ = true;
  }
  if (nowMs - lastPollMs_ < kPollIntervalMs) return;
  lastPollMs_ = nowMs;
  if (line_.fault() == SimFault::Standby) return;
  const CatModel& m = model();
  const char* modeRead = m.dialect == CatDialect::Ts990 ? "OM0;" : m.family == CatFamily::Yaesu ? "MD0;" : "MD;";
  const char* request = pollMode_ ? modeRead : "FA;";
  pollMode_ = !pollMode_;
  line_.deviceWrite(reinterpret_cast<const uint8_t*>(request), strlen(request));
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
