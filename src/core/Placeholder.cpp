#include "core/Placeholder.h"

namespace bumblebxx {

namespace {

char lower(char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c; }

bool sameName(const std::string& a, const std::string& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (lower(a[i]) != lower(b[i])) return false;
  }
  return true;
}

const Placeholder* find(const PlaceholderList& placeholders, const std::string& name) {
  for (const Placeholder& placeholder : placeholders) {
    if (sameName(placeholder.name, name)) return &placeholder;
  }
  return nullptr;
}

}  // namespace

bool isValidPlaceholderName(const std::string& name) {
  if (name.empty() || name.size() > kMaxPlaceholderName) return false;
  for (const char c : name) {
    const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
    if (!ok) return false;
  }
  return true;
}

bool validatePlaceholders(const PlaceholderList& placeholders, std::string& error) {
  if (placeholders.size() > kMaxPlaceholders) {
    error = "At most " + std::to_string(kMaxPlaceholders) + " placeholders are allowed";
    return false;
  }
  for (size_t i = 0; i < placeholders.size(); ++i) {
    const Placeholder& placeholder = placeholders[i];
    const std::string prefix = "Placeholder " + std::to_string(i + 1) + ": ";
    if (!isValidPlaceholderName(placeholder.name)) {
      error = prefix + "name must be 1 to " + std::to_string(kMaxPlaceholderName) + " letters, digits, _ or -";
      return false;
    }
    if (find(placeholders, placeholder.name) != &placeholder) {
      error = prefix + "name [" + placeholder.name + "] is used twice";
      return false;
    }
    if (placeholder.value.empty() || placeholder.value.size() > kMaxPlaceholderValue) {
      error = prefix + "value must be 1 to " + std::to_string(kMaxPlaceholderValue) + " characters";
      return false;
    }
    for (const char c : placeholder.value) {
      if (c == '[' || c == ']' || c == ' ' || c == '\t' || c == '\r' || c == '\n') {
        error = prefix + "value must not contain spaces or brackets";
        return false;
      }
    }
  }
  return true;
}

bool expandPlaceholders(const std::string& text, const PlaceholderList& placeholders, std::string& out,
                        std::string& error) {
  out.clear();
  size_t pos = 0;
  while (pos < text.size()) {
    const size_t open = text.find('[', pos);
    if (open == std::string::npos) {
      out.append(text, pos, std::string::npos);
      break;
    }
    const size_t close = text.find(']', open + 1);
    if (close == std::string::npos) {
      error = "'[' without ']'";
      return false;
    }
    const std::string name = text.substr(open + 1, close - open - 1);
    const Placeholder* placeholder = find(placeholders, name);
    if (placeholder == nullptr) {
      error = "unknown placeholder [" + name + "]";
      return false;
    }
    out.append(text, pos, open - pos);
    out += placeholder->value;
    pos = close + 1;
  }
  return true;
}

}  // namespace bumblebxx
