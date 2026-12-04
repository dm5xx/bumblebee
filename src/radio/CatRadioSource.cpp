#include "radio/CatRadioSource.h"

#include <Arduino.h>

namespace bumblebxx {

CatLinkConfig CatRadioSource::linkConfig() const {
  CatLinkConfig config;
  config.model = settings_.model;
  config.pollIntervalMs = settings_.pollMs;
  config.autoInfo = settings_.autoInfo;
  return config;
}

void CatRadioSource::begin() {
  client_.configure(linkConfig(), millis());
  if (listener_ != nullptr) listener_->onRadioStateChanged(client_.state());
}

void CatRadioSource::setPort(ICatPort* port) {
  client_.setPort(port, millis());
  if (listener_ != nullptr) listener_->onRadioStateChanged(client_.state());
}

void CatRadioSource::loop() {
  const uint32_t now = millis();
  const RadioLink before = client_.state().link;
  client_.configure(linkConfig(), now);
  const bool changed = client_.loop(now);
  if ((changed || before != client_.state().link) && listener_ != nullptr) {
    listener_->onRadioStateChanged(client_.state());
  }
}

void CatRadioSource::describe(InfoList& out) const {
  const ICatPort* port = client_.port();
  const CatModel& model = catModel(settings_.model);
  out.emplace_back("Interface", port != nullptr ? port->description() : "none (serial hardware not configured yet)");
  out.emplace_back("Model", model.name);
  out.emplace_back("Serial", std::to_string(settings_.baud) + " Bd 8N" + std::to_string(settings_.stopBits));
  out.emplace_back("Reading", settings_.autoInfo ? "auto information + polling" : "polling");
  out.emplace_back("Messages received", std::to_string(client_.messagesReceived()));
  const RadioState& state = client_.state();
  if (model.antennas > 0) out.emplace_back("Antenna", state.rxAntennaList.empty() ? "not reported" : state.slices[0].rxAntenna);
  if (!model.readsTransmit) out.emplace_back("Transmit state", "not readable on this model");
}

}  // namespace bumblebxx
