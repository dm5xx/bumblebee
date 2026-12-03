#pragma once

#include "config/Settings.h"

namespace bumblebxx {

class LittleFsSettingsRepository : public ISettingsRepository {
 public:
  explicit LittleFsSettingsRepository(const char* path) : path_(path) {}

  bool load(Settings& settings) override;
  bool save(const Settings& settings) override;

 private:
  const char* path_;
};

}  // namespace bumblebxx
