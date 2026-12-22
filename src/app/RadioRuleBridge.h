#pragma once

#include <Arduino.h>

#include "core/Channels.h"
#include "core/IRadioSource.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

// Feeds the frequency of every open slice of one source into the rule engine, as the channels of
// that source's block (slice i -> channel first + i).
class RadioRuleBridge : public IRadioListener {
 public:
  RadioRuleBridge(RuleEngine& engine, SourceId source) : engine_(engine), source_(source) {}

  void onRadioStateChanged(const RadioState& state) override {
    if (!state.connected()) {
      engine_.onSourceLost(source_);
      return;
    }
    engine_.setTransmitting(source_, state.transmitting);
    const ChannelBlock& block = channelsOf(source_);
    const uint32_t now = millis();
    for (size_t i = 0; i < block.count && i < kStateChannels; ++i) {
      const SliceState& slice = state.slices[i];
      const size_t channel = block.first + i;
      if (!slice.open) {
        engine_.onChannelLost(channel);
      } else if (slice.hasFrequency) {
        engine_.onFrequency(channel, slice.frequencyHz, now, slice.rxAntenna, slice.txAntenna, slice.tags);
      }
    }
  }

 private:
  RuleEngine& engine_;
  const SourceId source_;
};

}  // namespace bumblebxx
