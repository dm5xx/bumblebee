#pragma once

#include <memory>

#include "app/RadioRuleBridge.h"
#include "core/Channels.h"
#include "core/IRadioSource.h"
#include "core/RuleEngine.h"

namespace bumblebxx {

// The radio sources the firmware knows (Flex, CI-V; later Serial, BCD). Exactly one is active: it
// alone is started and driven from loop() and feeds the rule engine through its bridge. A new
// source is one SourceId/ChannelBlock entry (core/Channels.h), an IRadioSource implementation and
// one add() call in main.cpp.
class RadioHub {
 public:
  explicit RadioHub(RuleEngine& engine) : engine_(engine) {}

  // In setup(), before begin(); a second add() for the same id replaces the first.
  void add(SourceId id, IRadioSource& source) {
    const size_t index = static_cast<size_t>(id);
    sources_[index] = &source;
    bridges_[index].reset(new RadioRuleBridge(engine_, id));
    source.setListener(bridges_[index].get());
  }

  // In setup(), before begin(). Changing the source at run time goes through a reboot.
  void setActive(SourceId id) { active_ = id; }

  void begin() {
    if (IRadioSource* source = sources_[static_cast<size_t>(active_)]) source->begin();
  }

  void loop() {
    if (IRadioSource* source = sources_[static_cast<size_t>(active_)]) source->loop();
  }

  SourceId activeId() const { return active_; }
  // The active source; it must have been added.
  const IRadioSource& active() const { return *sources_[static_cast<size_t>(active_)]; }

  // nullptr when the source is not known.
  const IRadioSource* source(SourceId id) const { return sources_[static_cast<size_t>(id)]; }

  // Channels a rule may use: those of the active source that it uses now (CivRadioSource: model).
  size_t ruleChannelCount() const {
    const ChannelBlock& block = channelsOf(active_);
    const IRadioSource* source = sources_[static_cast<size_t>(active_)];
    const size_t count = source != nullptr ? source->channelCount(block.count) : block.count;
    return count < block.count ? count : block.count;
  }
  ChannelMask ruleChannels() const {
    return static_cast<ChannelMask>(((1u << ruleChannelCount()) - 1) << channelsOf(active_).first);
  }

  // Channels of the active source when it reports only the band (rules there must be whole bands).
  ChannelMask bandOnlyChannels() const {
    const IRadioSource* source = sources_[static_cast<size_t>(active_)];
    return source != nullptr && !source->providesExactFrequency() ? channelMaskOf(active_) : 0;
  }

 private:
  RuleEngine& engine_;
  SourceId active_ = SourceId::Flex;
  IRadioSource* sources_[kSourceCount] = {};
  std::unique_ptr<RadioRuleBridge> bridges_[kSourceCount];
};

}  // namespace bumblebxx
