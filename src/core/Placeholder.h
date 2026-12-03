#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace bumblebxx {

constexpr size_t kMaxPlaceholders = 20;
constexpr size_t kMaxPlaceholderName = 10;
constexpr size_t kMaxPlaceholderValue = 100;

// A part of a URL that rule URLs use as [name]. Names compare case-insensitively.
struct Placeholder {
  std::string name;
  std::string value;
};

using PlaceholderList = std::vector<Placeholder>;

// 1 to kMaxPlaceholderName letters, digits, '_' and '-'.
bool isValidPlaceholderName(const std::string& name);

// Checks count, names (unique), and values: 1 to kMaxPlaceholderValue characters without
// whitespace or brackets, as values cannot contain placeholders themselves.
bool validatePlaceholders(const PlaceholderList& placeholders, std::string& error);

// Replaces every [name] in text by its value. Fails on an unknown name or an unclosed '['.
bool expandPlaceholders(const std::string& text, const PlaceholderList& placeholders, std::string& out,
                        std::string& error);

}  // namespace bumblebxx
