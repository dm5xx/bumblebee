#pragma once

#include <memory>

#include "app/RadioRuleBridge.h"
#include "core/Channels.h"
#include "core/IRadioSource.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

// The radio sources that are switched on. They run in parallel: each is driven from loop() and feeds its own channels
// into the rule engine, which switches per source; the URL calls of all sources go through one queue, so the source
// that moved last also calls last. No source at all is fine (the bridges still take URL commands).
class RadioHub {
 public:
  explicit RadioHub(RuleEngine& engine) : engine_(engine) {}

  // In setup(), before begin(), only for sources that are switched on.
  void add(SourceId id, IRadioSource& source) {
    const size_t index = static_cast<size_t>(id);
    sources_[index] = &source;
    bridges_[index].reset(new RadioRuleBridge(engine_, id));
    source.setListener(bridges_[index].get());
  }

  void begin() {
    for (IRadioSource* source : sources_) {
      if (source != nullptr) source->begin();
    }
  }

  void loop() {
    for (IRadioSource* source : sources_) {
      if (source != nullptr) source->loop();
    }
  }

  // nullptr when the source is off.
  const IRadioSource* source(SourceId id) const { return sources_[static_cast<size_t>(id)]; }
  bool enabled(SourceId id) const { return source(id) != nullptr; }

  bool anyTransmitting() const {
    for (const IRadioSource* source : sources_) {
      if (source != nullptr && source->state().transmitting) return true;
    }
    return false;
  }

  // Channels rules of the source may use: its block, or less when the running source has fewer (CivRadioSource: model).
  size_t ruleChannelCount(SourceId id) const {
    const size_t block = channelsOf(id).count;
    const size_t count = enabled(id) ? source(id)->channelCount(block) : block;
    return count < block ? count : block;
  }
  // All sources, also those that are off: their rules stay stored and rest.
  ChannelMask ruleChannels() const {
    ChannelMask mask = 0;
    for (size_t i = 0; i < kSourceCount; ++i) {
      const SourceId id = static_cast<SourceId>(i);
      mask |= ((ChannelMask{1} << ruleChannelCount(id)) - 1) << channelsOf(id).first;
    }
    return mask;
  }

  // Channels of sources that report only the band (rules there must be whole bands).
  ChannelMask bandOnlyChannels() const {
    ChannelMask mask = 0;
    for (size_t i = 0; i < kSourceCount; ++i) {
      if (sources_[i] != nullptr && !sources_[i]->providesExactFrequency()) mask |= channelMaskOf(static_cast<SourceId>(i));
    }
    return mask;
  }

 private:
  RuleEngine& engine_;
  IRadioSource* sources_[kSourceCount] = {};
  std::unique_ptr<RadioRuleBridge> bridges_[kSourceCount];
};

}  // namespace bumblebxx
