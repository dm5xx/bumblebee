#pragma once

#include <cstddef>
#include <cstdint>

#include "core/CivProtocol.h"

namespace bumblebxx {

// Rig side of CI-V, for devices that expect an Icom rig (e.g. an OM Power PA): reports one
// frequency and mode. announce() builds the transceive messages (00 frequency, 01 mode, sent to
// 00) and answer() replies to read requests (03, 04) sent to the emulated address. Every other
// request to that address gets NG (FA), as from a rig that does not know the command.
class CivRigEmulator {
 public:
  void setAddress(uint8_t address) { address_ = address; }
  uint8_t address() const { return address_; }

  void setFrequency(uint32_t hz) {
    hz_ = hz;
    hasFrequency_ = true;
  }
  // known == false: the mode has no Icom equivalent; it is then neither announced nor answered.
  void setMode(bool known, uint8_t code) {
    modeKnown_ = known;
    mode_ = code;
  }
  void clear() { hasFrequency_ = modeKnown_ = false; }

  bool hasFrequency() const { return hasFrequency_; }
  uint32_t frequencyHz() const { return hz_; }
  bool modeKnown() const { return modeKnown_; }
  uint8_t mode() const { return mode_; }

  // Writes the 00 frame (and the 01 frame when the mode is known) into out; returns the length,
  // 0 without frequency.
  size_t announce(uint8_t* out, size_t capacity) const;

  // Reply to one frame read from the bus; 0 = no reply (not for us, echo, or our own command).
  size_t answer(const civ::Frame& request, uint8_t* out, size_t capacity) const;

 private:
  size_t frequencyBody(uint8_t command, uint8_t* body) const;

  uint8_t address_ = civ::kDefaultRig;
  bool hasFrequency_ = false;
  uint32_t hz_ = 0;
  bool modeKnown_ = false;
  uint8_t mode_ = 0;
};

}  // namespace bumblebxx
