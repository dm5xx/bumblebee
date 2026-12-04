#include "radio/CivRadioSource.h"

#include <Arduino.h>

#include <cstdio>

namespace bumblebxx {

namespace {

std::string hexAddress(uint8_t address) {
  char text[8];
  snprintf(text, sizeof(text), "%02X", address);
  return text;
}

}  // namespace

CivLinkConfig CivRadioSource::linkConfig() const {
  CivLinkConfig config;
  config.rigAddress = settings_.rigAddress;
  config.controllerAddress = settings_.controllerAddress;
  config.pollIntervalMs = settings_.pollMs;
  const CivModel& model = civModel(settings_.model);
  config.mainSub = model.mainSub;
  config.antennas = model.antennas;
  return config;
}

void CivRadioSource::begin() {
  client_.configure(linkConfig(), millis());
  if (listener_ != nullptr) listener_->onRadioStateChanged(client_.state());
}

void CivRadioSource::setPort(ICivPort* port) {
  client_.setPort(port, millis());
  if (listener_ != nullptr) listener_->onRadioStateChanged(client_.state());
}

void CivRadioSource::loop() {
  const uint32_t now = millis();
  const RadioLink before = client_.state().link;
  client_.configure(linkConfig(), now);
  const bool changed = client_.loop(now);
  if ((changed || before != client_.state().link) && listener_ != nullptr) {
    listener_->onRadioStateChanged(client_.state());
  }
}

void CivRadioSource::describe(InfoList& out) const {
  const ICivPort* port = client_.port();
  out.emplace_back("Interface", port != nullptr ? port->description() : "none (CI-V hardware not configured yet)");
  out.emplace_back("Model", civModel(settings_.model).name);
  out.emplace_back("Rig address", hexAddress(settings_.rigAddress));
  out.emplace_back("Own address", hexAddress(settings_.controllerAddress));
  out.emplace_back("Frames received", std::to_string(client_.framesReceived()));
  const RadioState& state = client_.state();
  const CivModel& model = civModel(settings_.model);
  if (model.mainSub) out.emplace_back("Sub receiver", state.slices[1].open ? "yes" : "not reported");
  if (model.antennas > 0) out.emplace_back("Antenna", state.rxAntennaList.empty() ? "not reported" : state.slices[0].rxAntenna);
}

}  // namespace bumblebxx
