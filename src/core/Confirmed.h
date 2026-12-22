#pragma once

#include <cstdint>

namespace bumblebxx {

// Guards values read over a serial line without checksum (CI-V, CAT): a damaged digit is a valid but wrong value and
// could switch the wrong antenna. A value that differs by more than tolerance from the current one is taken only when
// two readings in a row say the same (within tolerance). The first value ever and small steps count at once.
template <typename T>
class Confirmed {
 public:
  explicit constexpr Confirmed(T tolerance = 0) : tolerance_(tolerance) {}

  // True: take next. False: read it again (unconfirmed() is then true).
  bool accept(bool known, T current, T next) {
    const bool good = !known || near(current, next) || (waiting_ && near(candidate_, next));
    waiting_ = !good;
    candidate_ = next;
    return good;
  }
  bool unconfirmed() const { return waiting_; }
  void reset() { waiting_ = false; }

 private:
  bool near(T a, T b) const { return (a > b ? a - b : b - a) <= tolerance_; }

  T tolerance_;
  T candidate_ = 0;
  bool waiting_ = false;
};

// Largest frequency step taken at once: tuning stays below it, and one flipped bit in the 10 kHz digit or higher is
// above it.
constexpr uint32_t kFrequencyStepHz = 5000;
// A step from here on counts at once but is read again soon.
constexpr uint32_t kRecheckStepHz = 1000;

}  // namespace bumblebxx
