#include "core/CatProtocol.h"

#include <cstdio>

namespace bumblebxx {
namespace cat {

namespace {

struct Mode {
  char code;
  const char* name;
};

// Tables from the command references in docs/cat/ (MD / OM parameter lists); FT-891 from Hamlib newcat_mode_conv.
constexpr Mode kKenwood[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW"}, {'4', "FM"}, {'5', "AM"},
                             {'6', "FSK"}, {'7', "CW-R"}, {'9', "FSK-R"}};
constexpr Mode kTs890[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW"}, {'4', "FM"}, {'5', "AM"}, {'6', "FSK"},
                           {'7', "CW-R"}, {'9', "FSK-R"}, {'A', "PSK"}, {'B', "PSK-R"}, {'C', "LSB-D"},
                           {'D', "USB-D"}, {'E', "FM-D"}, {'F', "AM-D"}};
constexpr Mode kTs990[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW"}, {'4', "FM"}, {'5', "AM"}, {'6', "FSK"},
                           {'7', "CW-R"}, {'9', "FSK-R"}, {'A', "PSK"}, {'B', "PSK-R"}, {'C', "LSB-D1"},
                           {'D', "USB-D1"}, {'E', "FM-D1"}, {'F', "AM-D1"}, {'G', "LSB-D2"}, {'H', "USB-D2"},
                           {'I', "FM-D2"}, {'J', "AM-D2"}, {'K', "LSB-D3"}, {'L', "USB-D3"}, {'M', "FM-D3"},
                           {'N', "AM-D3"}};
constexpr Mode kElecraft[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW"}, {'4', "FM"}, {'5', "AM"},
                              {'6', "DATA"}, {'7', "CW-REV"}, {'9', "DATA-REV"}};
constexpr Mode kYaesu[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW-U"}, {'4', "FM"}, {'5', "AM"},
                           {'6', "RTTY-L"}, {'7', "CW-L"}, {'8', "DATA-L"}, {'9', "RTTY-U"}, {'A', "DATA-FM"},
                           {'B', "FM-N"}, {'C', "DATA-U"}, {'D', "AM-N"}, {'E', "PSK"}, {'F', "DATA-FM-N"}};
constexpr Mode kYaesuFtdx101[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW-U"}, {'4', "FM"}, {'5', "AM"},
                                  {'6', "RTTY-L"}, {'7', "CW-L"}, {'8', "DATA-L"}, {'9', "RTTY-U"},
                                  {'A', "DATA-FM"}, {'B', "FM-N"}, {'C', "DATA-U"}, {'D', "AM-N"},
                                  {'E', "PKT"}, {'F', "DATA-FM-N"}};
constexpr Mode kYaesuFt991[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW-U"}, {'4', "FM"}, {'5', "AM"},
                                {'6', "RTTY-LSB"}, {'7', "CW-L"}, {'8', "DATA-LSB"}, {'9', "RTTY-USB"},
                                {'A', "DATA-FM"}, {'B', "FM-N"}, {'C', "DATA-USB"}, {'D', "AM-N"}, {'E', "C4FM"}};
constexpr Mode kYaesuFt891[] = {{'1', "LSB"}, {'2', "USB"}, {'3', "CW"}, {'4', "FM"}, {'5', "AM"},
                                {'6', "RTTY"}, {'7', "CW-R"}, {'8', "DATA-LSB"}, {'9', "RTTY-R"},
                                {'A', "DATA-FM"}, {'B', "FM-N"}, {'C', "DATA-USB"}, {'D', "AM-N"}};

struct Table {
  const Mode* modes;
  size_t count;
};

template <size_t N>
constexpr Table table(const Mode (&modes)[N]) {
  return {modes, N};
}

Table tableOf(CatModeTable id) {
  switch (id) {
    case CatModeTable::Ts890: return table(kTs890);
    case CatModeTable::Ts990: return table(kTs990);
    case CatModeTable::Elecraft: return table(kElecraft);
    case CatModeTable::Yaesu: return table(kYaesu);
    case CatModeTable::YaesuFtdx101: return table(kYaesuFtdx101);
    case CatModeTable::YaesuFt991: return table(kYaesuFt991);
    case CatModeTable::YaesuFt891: return table(kYaesuFt891);
    case CatModeTable::Kenwood:
    default: return table(kKenwood);
  }
}

// Other names for the same mode, tried in order when the table has no exact match (Flex: DIGU/DIGL, CI-V: CW-R).
struct Alias {
  const char* from;
  const char* to[4];
};
constexpr Alias kAliases[] = {
    {"CW", {"CW-U"}},
    {"CW-R", {"CW-L", "CW-REV"}},
    {"CW-REV", {"CW-R", "CW-L"}},
    {"CW-L", {"CW-R", "CW-REV"}},
    {"CW-U", {"CW"}},
    {"DIGU", {"USB-D", "USB-D1", "DATA-U", "DATA-USB"}},
    {"DIGL", {"LSB-D", "LSB-D1", "DATA-L", "DATA-LSB"}},
    {"NFM", {"FM-N", "FM"}},
    // TCI names (Thetis): CWU is the normal CW side, CWL the reverse one.
    {"CWU", {"CW", "CW-U"}},
    {"CWL", {"CW-R", "CW-L", "CW-REV"}},
    // RTTY without L/U or reverse (user decision 2026-12-04): the model's normal RTTY mode; Elecraft has none.
    {"RTTY", {"FSK", "RTTY-L", "RTTY-LSB"}},
};

bool find(const Table& t, std::string_view name, char& code) {
  for (size_t i = 0; i < t.count; ++i) {
    if (name == t.modes[i].name) {
      code = t.modes[i].code;
      return true;
    }
  }
  return false;
}

}  // namespace

bool MessageParser::push(uint8_t c) {
  if (c == ';') {
    const bool ok = !overflow_ && length_ > 0;
    completeLength_ = ok ? length_ : 0;
    buffer_[completeLength_] = '\0';
    length_ = 0;
    overflow_ = false;
    return ok;
  }
  if (c < 0x20 || c > 0x7E) return false;
  if (length_ >= kMaxMessage) {
    overflow_ = true;
    return false;
  }
  buffer_[length_++] = static_cast<char>(c);
  return false;
}

const char* modeName(CatModeTable id, char code) {
  const Table t = tableOf(id);
  for (size_t i = 0; i < t.count; ++i) {
    if (t.modes[i].code == code) return t.modes[i].name;
  }
  return nullptr;
}

bool modeCode(CatModeTable id, std::string_view name, char& code) {
  const Table t = tableOf(id);
  if (find(t, name, code)) return true;
  for (const Alias& alias : kAliases) {
    if (name != alias.from) continue;
    for (const char* to : alias.to) {
      if (to != nullptr && find(t, to, code)) return true;
    }
  }
  return false;
}

uint8_t frequencyDigits(CatFamily family) { return family == CatFamily::Yaesu ? 9 : 11; }

bool parseDigits(std::string_view text, size_t count, uint32_t& out) {
  if (text.size() < count || count == 0 || count > 11) return false;
  uint64_t value = 0;
  for (size_t i = 0; i < count; ++i) {
    const char c = text[i];
    if (c < '0' || c > '9') return false;
    value = value * 10 + static_cast<uint64_t>(c - '0');
  }
  if (value > 0xFFFFFFFFull) return false;
  out = static_cast<uint32_t>(value);
  return true;
}

size_t formatFrequency(char* out, size_t capacity, const char* command, uint32_t hz, uint8_t digits) {
  if (digits == 9 && hz > 999999999u) return 0;
  const int n = snprintf(out, capacity, "%s%0*lu;", command, static_cast<int>(digits), static_cast<unsigned long>(hz));
  return n > 0 && static_cast<size_t>(n) < capacity ? static_cast<size_t>(n) : 0;
}

size_t formatInfo(char* out, size_t capacity, const CatModel& model, uint32_t hz, char mode, bool transmitting) {
  const unsigned long f = static_cast<unsigned long>(hz);
  const char tx = transmitting ? '1' : '0';
  int n = 0;
  if (model.family == CatFamily::Yaesu) {
    if (hz > 999999999u) return 0;  // nine digits: a longer number would shift every field behind it
    // FTDX10 CAT reference: IF P1(3 memory) P2(9 VFO-A Hz) P3(+0000 clarifier) P4 P5 P6(mode) P7(0 VFO) P8 P9(00) P10.
    n = snprintf(out, capacity, "IF000%09lu+000000%c00000;", f, mode);
  } else if (model.family == CatFamily::Elecraft) {
    // K3/K4 programmer's reference: IF[f]*****+yyyyrx*00tmvspbd1*
    n = snprintf(out, capacity, "IF%011lu     +000000 00%c%c000001 ;", f, tx, mode);
  } else {
    // Kenwood: TX [28], mode [29], VFO [30], split [32] (TS-590SG reference p. 13), memory/tone fields 0.
    n = snprintf(out, capacity, "IF%011lu     +000000000%c%c0000000;", f, tx, mode);
  }
  return n > 0 && static_cast<size_t>(n) < capacity ? static_cast<size_t>(n) : 0;
}

size_t formatAntenna(char* out, size_t capacity, const CatModel& model, uint8_t index) {
  if (index >= model.antennas) return 0;
  int n = 0;
  switch (model.antennaQuery) {
    case CatAntennaQuery::An: n = snprintf(out, capacity, "AN%c;", '1' + index); break;
    case CatAntennaQuery::Ts590: n = snprintf(out, capacity, "AN%c00;", '0' + index); break;
    case CatAntennaQuery::Ts890: n = snprintf(out, capacity, "AN%c000;", '1' + index); break;
    case CatAntennaQuery::Ts990: n = snprintf(out, capacity, "AN00%c00;", '1' + index); break;
    case CatAntennaQuery::Yaesu: n = snprintf(out, capacity, "AN0%c0;", '1' + index); break;
    case CatAntennaQuery::None: return 0;
  }
  return n > 0 && static_cast<size_t>(n) < capacity ? static_cast<size_t>(n) : 0;
}

int8_t parseAntenna(const CatModel& model, std::string_view m) {
  if (m.substr(0, 2) != "AN") return -1;
  char c = 0;
  char base = '1';
  switch (model.antennaQuery) {
    case CatAntennaQuery::An:
    case CatAntennaQuery::Ts890:
      if (m.size() >= 3) c = m[2];
      break;
    case CatAntennaQuery::Ts590:
      if (m.size() >= 3) c = m[2];
      base = '0';
      break;
    case CatAntennaQuery::Ts990:
      if (m.size() >= 5 && m[2] == '0' && m[3] == '0') c = m[4];
      break;
    case CatAntennaQuery::Yaesu:
      if (m.size() >= 4 && m[2] == '0') c = m[3];
      break;
    case CatAntennaQuery::None:
      return -1;
  }
  const int index = c - base;
  return c != 0 && index >= 0 && index < model.antennas ? static_cast<int8_t>(index) : -1;
}

}  // namespace cat
}  // namespace bumblebxx
