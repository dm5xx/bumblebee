#pragma once

#include <Arduino.h>

#include "core/IRadioSource.h"
#include "core/RuleEngine.h"

namespace bumblebee {

// Feeds the frequency of every open slice into the rule engine.
class RadioRuleBridge : public IRadioListener {
 public:
  explicit RadioRuleBridge(RuleEngine& engine) : engine_(engine) {}

  void onRadioStateChanged(const RadioState& state) override {
    if (!state.connected()) {
      engine_.onSourceLost();
      return;
    }
    engine_.setTransmitting(state.transmitting);
    const uint32_t now = millis();
    for (size_t i = 0; i < kSliceCount; ++i) {
      const SliceState& slice = state.slices[i];
      if (!slice.open) {
        engine_.onSliceLost(i);
      } else if (slice.hasFrequency) {
        engine_.onFrequency(i, slice.frequencyHz, now, slice.rxAntenna, slice.txAntenna);
      }
    }
  }

 private:
  RuleEngine& engine_;
};

}  // namespace bumblebee
