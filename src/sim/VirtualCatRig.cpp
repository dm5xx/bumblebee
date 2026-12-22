#include "sim/VirtualCatRig.h"

#if BUMBLEBXX_SIMULATION

#include <cstdio>
#include <cstring>

namespace bumblebxx {

void VirtualCatRig::reset() {
  parser_ = cat::MessageParser{};
  line_.reset();
  autoInfo_ = false;
  modeA_ = '2';
  modeB_ = '1';
}

void VirtualCatRig::write(const uint8_t* data, size_t length) {
  if (silent) return;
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

char VirtualCatRig::modeCode(const Vfo& vfo, char& last) const {
  char code = 0;
  if (vfo.mode != nullptr && cat::modeCode(model().modes, vfo.mode, code)) last = code;
  return last;
}

void VirtualCatRig::reply(const char* text, size_t length) {
  if (silent || line_.fault() == SimFault::Standby) return;
  line_.deviceWrite(reinterpret_cast<const uint8_t*>(text), length);
}

void VirtualCatRig::replyText(const char* text) { reply(text, strlen(text)); }

void VirtualCatRig::announce() {
  if (!autoInfo_ || silent) return;
  const CatModel& m = model();
  char out[64];
  if (m.dialect == CatDialect::KenwoodIf) {
    reply(out, cat::formatInfo(out, sizeof(out), m, a.hz, modeCode(a, modeA_), transmitting));
    return;
  }
  reply(out, cat::formatFrequency(out, sizeof(out), "FA", a.hz, cat::frequencyDigits(m.family)));
  const int n = snprintf(out, sizeof(out), m.dialect == CatDialect::Ts990 ? "OM0%c;" : "MD0%c;", modeCode(a, modeA_));
  if (n > 0) reply(out, static_cast<size_t>(n));
}

void VirtualCatRig::handle(std::string_view r) {
  const CatModel& m = model();
  const CatDialect d = m.dialect;
  const bool yaesu = m.family == CatFamily::Yaesu;
  char out[64];
  int n = 0;

  // Set commands that change what the rig sends; other set commands are taken silently.
  if (r == "AI0" || r == "AI1" || r == "AI2") {
    autoInfo_ = r != "AI0";
    return;
  }
  if (line_.fault() == SimFault::Busy && ++reads_ % kBusyEvery == 0) return replyText("?;");
  if (line_.fault() == SimFault::Limited && r != "FA" && r != "FB" && r != "IF" && r.substr(0, 2) != "MD" &&
      r.substr(0, 2) != "OM") {
    return replyText("?;");
  }
  if (r == "FA" || r == "FB") {
    const Vfo& vfo = r == "FA" ? a : b;
    reply(out, cat::formatFrequency(out, sizeof(out), r == "FA" ? "FA" : "FB", vfo.hz, cat::frequencyDigits(m.family)));
  } else if (r == "IF" && d != CatDialect::Ts990) {
    reply(out, cat::formatInfo(out, sizeof(out), m, a.hz, modeCode(a, modeA_), transmitting));
  } else if (r == "MD" && d == CatDialect::KenwoodIf) {
    n = snprintf(out, sizeof(out), "MD%c;", modeCode(a, modeA_));
  } else if (yaesu && (r == "MD0" || (r == "MD1" && m.subMode))) {
    n = r == "MD0" ? snprintf(out, sizeof(out), "MD0%c;", modeCode(a, modeA_))
                   : snprintf(out, sizeof(out), "MD1%c;", modeCode(b, modeB_));
  } else if (d == CatDialect::Ts990 && (r == "OM0" || r == "OM1")) {
    n = r == "OM0" ? snprintf(out, sizeof(out), "OM0%c;", modeCode(a, modeA_))
                   : snprintf(out, sizeof(out), "OM1%c;", modeCode(b, modeB_));
  } else if (yaesu && r == "TX" && m.readsTransmit) {
    replyText(transmitting ? "TX2;" : "TX0;");  // 2: radio TX (PTT)
  } else if (m.family == CatFamily::Elecraft && r == "TQ") {
    replyText(transmitting ? "TQ1;" : "TQ0;");
  } else if (yaesu && r == "FT" && m.txBandQuery) {
    replyText("FT0;");
  } else if (d == CatDialect::Ts990 && (r == "CB" || r == "TB")) {
    replyText(r == "CB" ? "CB0;" : "TB0;");
  } else if ((r == "AN" || r == "AN0") && m.antennaQuery != CatAntennaQuery::None) {
    const bool wantsZero = m.antennaQuery == CatAntennaQuery::Ts990 || m.antennaQuery == CatAntennaQuery::Yaesu;
    if ((r == "AN0") == wantsZero) {
      reply(out, cat::formatAntenna(out, sizeof(out), m, antenna));
    } else {
      replyText("?;");
    }
  } else if (r == "AI") {
    replyText(autoInfo_ ? (d == CatDialect::Ts990 ? "AI2;" : "AI1;") : "AI0;");
  } else if (!r.empty() && r.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ") == std::string_view::npos) {
    replyText("?;");  // a read this rig does not know (set commands carry parameters and get no reply)
  }
  if (n > 0) reply(out, static_cast<size_t>(n));
}

}  // namespace bumblebxx

#endif  // BUMBLEBXX_SIMULATION
