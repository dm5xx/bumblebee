#pragma once

#include <cstddef>
#include <cstring>
#include <string_view>

namespace bumblebxx {

// Text of at most N characters in a fixed buffer: no heap, copied with the object. Longer input is cut at N.
// For values that outgrow std::string's small-string buffer (15 characters) and change often, e.g. antenna lists.
template <size_t N>
class FixedString {
 public:
  static constexpr size_t kCapacity = N;

  FixedString() = default;
  explicit FixedString(const char* text) { assign(text != nullptr ? std::string_view(text) : std::string_view()); }
  explicit FixedString(std::string_view text) { assign(text); }

  FixedString& operator=(const char* text) {
    assign(text != nullptr ? std::string_view(text) : std::string_view());
    return *this;
  }
  FixedString& operator=(std::string_view text) {
    assign(text);
    return *this;
  }

  void assign(std::string_view text) {
    length_ = text.size() <= N ? text.size() : N;
    std::memcpy(data_, text.data(), length_);
    data_[length_] = '\0';
  }
  void clear() { assign({}); }

  const char* c_str() const { return data_; }
  size_t size() const { return length_; }
  bool empty() const { return length_ == 0; }
  std::string_view view() const { return {data_, length_}; }
  operator std::string_view() const { return view(); }  // NOLINT

  friend bool operator==(const FixedString& a, const FixedString& b) { return a.view() == b.view(); }
  friend bool operator!=(const FixedString& a, const FixedString& b) { return !(a == b); }
  friend bool operator==(const FixedString& a, std::string_view b) { return a.view() == b; }
  friend bool operator!=(const FixedString& a, std::string_view b) { return a.view() != b; }

 private:
  char data_[N + 1] = {};
  size_t length_ = 0;
};

}  // namespace bumblebxx
