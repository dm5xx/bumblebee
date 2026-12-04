#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "core/CatModels.h"

namespace bumblebxx {

// Rig side of serial CAT, for devices that expect a Kenwood, Elecraft or Yaesu rig (e.g. the OM Power OM4000A on its
// TCVR RS-232 port): reports one frequency (VFO A = VFO B) and mode, on receive, simplex, VFO A.
// announce() builds what a rig in auto-information mode sends on a change (FA + mode); answer() replies to read
// commands: FA, FB, IF, MD/MD0/OM0, TX (Yaesu), TQ (Elecraft), FT, FR, AI. Other reads get "?;", set commands
// (command with parameters) no reply. Formats: knowledge/cat.md and the command references in docs/cat/.
class CatRigEmulator {
 public:
  static constexpr size_t kMaxReply = 48;

  void setModel(CatModelId model) { model_ = &catModel(model); }
  const CatModel& model() const { return *model_; }

  void setFrequency(uint32_t hz) {
    hz_ = hz;
    hasFrequency_ = true;
  }
  // false when the model has no code for the mode name; the mode is then neither announced nor answered.
  bool setMode(std::string_view name);
  void clear() { hasFrequency_ = modeKnown_ = false; }

  bool hasFrequency() const { return hasFrequency_; }
  uint32_t frequencyHz() const { return hz_; }
  bool modeKnown() const { return modeKnown_; }
  char modeCode() const { return mode_; }

  // FA (and the mode when known) into out; returns the length, 0 without frequency.
  size_t announce(char* out, size_t capacity) const;
  // Reply to one message (without its ';'); 0 = no reply.
  size_t answer(std::string_view request, char* out, size_t capacity) const;

 private:
  size_t modeMessage(char* out, size_t capacity) const;
  size_t info(char* out, size_t capacity) const;

  const CatModel* model_ = &catModel(CatModelId::Ftdx10);
  bool hasFrequency_ = false;
  uint32_t hz_ = 0;
  bool modeKnown_ = false;
  char mode_ = 0;
};

}  // namespace bumblebxx
