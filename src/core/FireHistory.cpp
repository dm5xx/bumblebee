#include "core/FireHistory.h"

namespace bumblebee {

void FireHistory::record(const FireResult& result) {
  ++sequence_;
  recent_.push_back(result);
  if (recent_.size() > kRecentCount) recent_.pop_front();

  for (auto it = byUrl_.begin(); it != byUrl_.end(); ++it) {
    if (it->url == result.url) {
      byUrl_.erase(it);
      break;
    }
  }
  byUrl_.push_back(result);
  if (byUrl_.size() > kMaxUrls) byUrl_.pop_front();
}

const FireResult* FireHistory::lastFor(const std::string& url) const {
  for (const FireResult& result : byUrl_) {
    if (result.url == url) return &result;
  }
  return nullptr;
}

}  // namespace bumblebee
