#include <unity.h>

#include <algorithm>
#include <initializer_list>
#include <string>
#include <vector>

#include "core/BandPlan.h"
#include "core/CivProtocol.h"
#include "core/CivRigClient.h"
#include "core/CivRigEmulator.h"
#include "core/ICivPort.h"
#include "core/FireHistory.h"
#include "core/FrequencyFormat.h"
#include "core/HttpUrl.h"
#include "core/RuleEngine.h"
#include "core/RuleValidator.h"
#include "core/SwitchSequencer.h"
#include "radio/FlexProtocol.h"

using namespace bumblebxx;

namespace {

class RecordingTrigger : public IUrlTrigger {
 public:
  void fire(const std::string& url, const FireOrigin& origin) override {
    fired.push_back(url);
    origins.push_back(origin);
  }
  void switchTo(const SwitchJob& job) override {
    fired.push_back(job.onUrl);
    origins.push_back(FireOrigin{job.rule, job.channel, false});
    jobs.push_back(job);
  }
  std::vector<std::string> fired;
  std::vector<FireOrigin> origins;
  std::vector<SwitchJob> jobs;
};

static void test_placeholders() {
  const PlaceholderList list = {{"relay", "http://192.168.0.104:59"}, {"ch", "set1"}};
  std::string out, error;
  TEST_ASSERT_TRUE(validatePlaceholders(list, error));
  TEST_ASSERT_TRUE(expandPlaceholders("[Relay]/[ch]/0/1", list, out, error));
  TEST_ASSERT_EQUAL_STRING("http://192.168.0.104:59/set1/0/1", out.c_str());
  TEST_ASSERT_FALSE(expandPlaceholders("[nope]/x", list, out, error));
  TEST_ASSERT_FALSE(expandPlaceholders("[relay/x", list, out, error));

  TEST_ASSERT_FALSE(validatePlaceholders({{"a", "x"}, {"A", "y"}}, error));
  TEST_ASSERT_FALSE(validatePlaceholders({{"a", "[ch]"}}, error));
  TEST_ASSERT_FALSE(validatePlaceholders({{"abcdefghijk", "x"}}, error));
  TEST_ASSERT_FALSE(validatePlaceholders({{"a b", "x"}}, error));
  TEST_ASSERT_FALSE(validatePlaceholders({{"a", ""}}, error));

  const RuleList rules = {{14000000, 14350000, "[relay]/on"}};
  TEST_ASSERT_TRUE(validateRules(rules, error, 0, list));
  TEST_ASSERT_FALSE(validateRules(rules, error));
  const RuleList tooLong = {{14000000, 14350000, "http://h/" + std::string(100, 'x')}};
  TEST_ASSERT_FALSE(validateRules(tooLong, error));

  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setPlaceholders(list);
  engine.setRules(rules, 0);
  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://192.168.0.104:59/on", trigger.fired[0].c_str());
}

static void test_switch_sequencer() {
  SwitchSequencer sequencer;
  const SwitchJob first{0, 0, "http://h/on1", "http://h/off1"};
  const SwitchJob second{1, 1, "http://h/on2", ""};
  const SwitchJob third{2, 0, "http://h/on3", "http://h/off3"};

  // Nothing is on yet: ON only.
  SwitchSequencer::Step step = sequencer.begin(first);
  TEST_ASSERT_EQUAL_STRING("http://h/on1", step.url.c_str());
  TEST_ASSERT_FALSE(step.origin.off);
  TEST_ASSERT_FALSE(sequencer.finished(true).valid);

  // OFF of the rule that is on, then ON, whatever slice fires.
  step = sequencer.begin(second);
  TEST_ASSERT_EQUAL_STRING("http://h/off1", step.url.c_str());
  TEST_ASSERT_TRUE(step.origin.off);
  TEST_ASSERT_EQUAL(0, step.origin.rule);
  step = sequencer.finished(true);
  TEST_ASSERT_EQUAL_STRING("http://h/on2", step.url.c_str());
  TEST_ASSERT_FALSE(sequencer.finished(false).valid);

  // The rule that is on has no OFF URL: ON only, even after its ON failed.
  step = sequencer.begin(third);
  TEST_ASSERT_EQUAL_STRING("http://h/on3", step.url.c_str());
  sequencer.finished(true);

  // OFF fails: ON is skipped and the old rule stays on.
  step = sequencer.begin(first);
  TEST_ASSERT_EQUAL_STRING("http://h/off3", step.url.c_str());
  TEST_ASSERT_FALSE(sequencer.finished(false).valid);
  TEST_ASSERT_TRUE(sequencer.onSkipped());
  TEST_ASSERT_EQUAL(2, sequencer.offRule());
  step = sequencer.begin(second);
  TEST_ASSERT_EQUAL_STRING("http://h/off3", step.url.c_str());
  TEST_ASSERT_EQUAL_STRING("http://h/on2", sequencer.finished(true).url.c_str());
  sequencer.finished(true);

  // Same URLs as the rule that is on: no OFF.
  sequencer.begin(third);
  sequencer.finished(true);
  step = sequencer.begin(SwitchJob{5, 0, "http://h/on3", "http://h/off3"});
  TEST_ASSERT_EQUAL_STRING("http://h/on3", step.url.c_str());
}

static void test_fire_history() {
  FireHistory history;
  TEST_ASSERT_NULL(history.lastFor("http://a/"));
  for (int i = 0; i < 12; ++i) {
    FireResult result;
    result.url = i % 2 == 0 ? "http://a/" : "http://b/";
    result.httpCode = i == 11 ? 404 : 200;
    result.origin = FireOrigin{i, 0};
    history.record(result);
  }
  TEST_ASSERT_EQUAL(12, history.sequence());
  TEST_ASSERT_EQUAL(FireHistory::kRecentCount, history.recent().size());
  TEST_ASSERT_EQUAL(2, history.recent().front().origin.rule);
  TEST_ASSERT_EQUAL(10, history.lastFor("http://a/")->origin.rule);
  TEST_ASSERT_TRUE(history.lastFor("http://a/")->ok());
  TEST_ASSERT_FALSE(history.lastFor("http://b/")->ok());

  FireResult failed;
  failed.error = "timeout";
  TEST_ASSERT_FALSE(failed.ok());
}

RuleList bandRules() {
  return {{14000000, 14350000, "http://x/20m"}, {7000000, 7200000, "http://x/40m"}};
}

}  // namespace

void setUp() {}
void tearDown() {}

void test_parse_mhz() {
  uint32_t hz = 0;
  TEST_ASSERT_TRUE(parseMHz("14.074000", hz));
  TEST_ASSERT_EQUAL_UINT32(14074000, hz);
  TEST_ASSERT_TRUE(parseMHz("7.1", hz));
  TEST_ASSERT_EQUAL_UINT32(7100000, hz);
  TEST_ASSERT_TRUE(parseMHz("50", hz));
  TEST_ASSERT_EQUAL_UINT32(50000000, hz);
  TEST_ASSERT_TRUE(parseMHz("3.5000009", hz));
  TEST_ASSERT_EQUAL_UINT32(3500000, hz);
  TEST_ASSERT_FALSE(parseMHz("", hz));
  TEST_ASSERT_FALSE(parseMHz("14,074", hz));
  TEST_ASSERT_FALSE(parseMHz("5000", hz));
  TEST_ASSERT_EQUAL_STRING("14.074000", formatMHz(14074000).c_str());
  TEST_ASSERT_EQUAL_STRING("0.136000", formatMHz(136000).c_str());
}

void test_validator_rejects_overlap_and_bad_input() {
  std::string error;
  TEST_ASSERT_TRUE(validateRules(bandRules(), error));

  RuleList overlapping = bandRules();
  overlapping.push_back({14300000, 14400000, "http://x/overlap"});
  TEST_ASSERT_FALSE(validateRules(overlapping, error));

  RuleList touching = {{1000, 2000, "http://a"}, {2000, 3000, "http://b"}};
  TEST_ASSERT_FALSE(validateRules(touching, error));

  RuleList reversed = {{2000, 1000, "http://a"}};
  TEST_ASSERT_FALSE(validateRules(reversed, error));

  RuleList https = {{1000, 2000, "https://a"}};
  TEST_ASSERT_FALSE(validateRules(https, error));

  RuleList tooMany(kMaxRules + 1);
  TEST_ASSERT_FALSE(validateRules(tooMany, error));

  RuleList noUrl = {{1000, 2000, ""}};
  TEST_ASSERT_TRUE(validateRules(noUrl, error));
}

void test_validator_bands_only() {
  std::string error;
  TEST_ASSERT_TRUE(validateRules(bandRules(), error, channelBit(0)));
  RuleList partial = {{14000000, 14100000, "http://x"}};
  TEST_ASSERT_FALSE(validateRules(partial, error, channelBit(0)));
  // Only rules using a band-only channel must be whole bands.
  TEST_ASSERT_TRUE(validateRules(partial, error, channelBit(1)));
}

void test_channels() {
  TEST_ASSERT_EQUAL(0, channelsOf(SourceId::Flex).first);
  TEST_ASSERT_EQUAL(kSliceCount, channelsOf(SourceId::Flex).count);
  TEST_ASSERT_EQUAL_HEX16(0x000F, channelMaskOf(SourceId::Flex));
  TEST_ASSERT_EQUAL_HEX16(0x0030, channelMaskOf(SourceId::Civ));
  TEST_ASSERT_EQUAL_HEX16(kAllChannelsMask, channelMaskOf(SourceId::Flex) | channelMaskOf(SourceId::Civ));
  TEST_ASSERT_TRUE(sourceOfChannel(3) == SourceId::Flex);
  TEST_ASSERT_TRUE(sourceOfChannel(4) == SourceId::Civ);
  TEST_ASSERT_EQUAL_STRING("A", channelName(0).c_str());
  TEST_ASSERT_EQUAL_STRING("D", channelName(3).c_str());
  TEST_ASSERT_EQUAL_STRING("Main", channelName(4).c_str());
  TEST_ASSERT_EQUAL_STRING("Sub", channelName(5).c_str());
  TEST_ASSERT_EQUAL_STRING("", channelName(kChannelCount).c_str());
  SourceId source = SourceId::Flex;
  TEST_ASSERT_TRUE(parseSourceKey("civ", source) && source == SourceId::Civ);
  TEST_ASSERT_FALSE(parseSourceKey("bcd", source));
  TEST_ASSERT_EQUAL_STRING("flex", sourceKey(SourceId::Flex));
}

void test_validator_allowed_channels() {
  std::string error;
  RuleList civ = {{14000000, 14350000, "http://a", channelBit(4)}};
  TEST_ASSERT_TRUE(validateRules(civ, error, 0, PlaceholderList(), channelMaskOf(SourceId::Civ)));
  TEST_ASSERT_FALSE(validateRules(civ, error, 0, PlaceholderList(), channelMaskOf(SourceId::Flex)));
}

// --- CI-V ---

struct FakeCivPort : ICivPort {
  std::vector<uint8_t> written, toRead;
  size_t read(uint8_t* buffer, size_t capacity) override {
    const size_t n = std::min(capacity, toRead.size());
    std::copy(toRead.begin(), toRead.begin() + n, buffer);
    toRead.erase(toRead.begin(), toRead.begin() + n);
    return n;
  }
  void write(const uint8_t* data, size_t length) override { written.insert(written.end(), data, data + length); }
  const char* description() const override { return "fake"; }
  void receive(std::initializer_list<uint8_t> bytes) { toRead.insert(toRead.end(), bytes); }
};

void test_civ_frequency_bcd() {
  uint8_t data[5];
  civ::encodeFrequency(14074000, data);
  // 14.074.000 Hz -> 00 40 07 14 00 (least significant pair first)
  const uint8_t expected[] = {0x00, 0x40, 0x07, 0x14, 0x00};
  TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, data, 5);
  uint32_t hz = 0;
  TEST_ASSERT_TRUE(civ::decodeFrequency(data, 5, hz));
  TEST_ASSERT_EQUAL_UINT32(14074000, hz);
  const uint8_t bad[] = {0x0A, 0, 0, 0, 0};
  TEST_ASSERT_FALSE(civ::decodeFrequency(bad, 5, hz));
  TEST_ASSERT_FALSE(civ::decodeFrequency(data, 4, hz));
}

void test_civ_frame_parser() {
  civ::FrameParser parser;
  // Garbage, a jammer, then FE FE 94 E0 03 FD.
  const uint8_t bytes[] = {0x12, 0xFE, 0xFC, 0xFE, 0xFE, 0xFE, 0x94, 0xE0, 0x03, 0xFD};
  int frames = 0;
  for (const uint8_t b : bytes) {
    if (parser.push(b)) ++frames;
  }
  TEST_ASSERT_EQUAL(1, frames);
  TEST_ASSERT_EQUAL_HEX8(0x94, parser.frame().to);
  TEST_ASSERT_EQUAL_HEX8(0xE0, parser.frame().from);
  TEST_ASSERT_EQUAL_HEX8(0x03, parser.frame().command());

  uint8_t out[civ::kMaxFrame];
  const uint8_t body[] = {0x04};
  TEST_ASSERT_EQUAL(6, civ::buildFrame(0x94, 0xE0, body, 1, out, sizeof(out)));
  const uint8_t expected[] = {0xFE, 0xFE, 0x94, 0xE0, 0x04, 0xFD};
  TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, out, 6);
  TEST_ASSERT_EQUAL(0, civ::buildFrame(0x94, 0xE0, body, 1, out, 5));
}

void test_civ_modes() {
  uint8_t code = 0xFF;
  TEST_ASSERT_TRUE(civ::modeCode("USB", code) && code == 0x01);
  TEST_ASSERT_TRUE(civ::modeCode("DIGL", code) && code == 0x00);
  TEST_ASSERT_TRUE(civ::modeCode("RTTY", code) && code == 0x04);
  TEST_ASSERT_FALSE(civ::modeCode("FDV", code));
  TEST_ASSERT_EQUAL_STRING("CW-R", civ::modeName(0x07));
  TEST_ASSERT_NULL(civ::modeName(0x06));
}

void test_civ_rig_client() {
  FakeCivPort port;
  CivRigClient client;
  client.configure(CivLinkConfig{0x94, 0xE0, 100}, 0);
  client.setPort(&port, 0);
  TEST_ASSERT_TRUE(client.state().link == RadioLink::Connecting);

  client.loop(0);  // first poll: read frequency
  const uint8_t poll[] = {0xFE, 0xFE, 0x94, 0xE0, 0x03, 0xFD};
  TEST_ASSERT_EQUAL_HEX8_ARRAY(poll, port.written.data(), 6);

  // Echo of the poll (ignored), then the answer and a transceive mode message.
  port.receive({0xFE, 0xFE, 0x94, 0xE0, 0x03, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x03, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0x00, 0x94, 0x01, 0x01, 0x01, 0xFD});
  TEST_ASSERT_TRUE(client.loop(10));
  const RadioState& state = client.state();
  TEST_ASSERT_TRUE(state.connected());
  TEST_ASSERT_TRUE(state.slices[0].open);
  TEST_ASSERT_EQUAL_UINT32(14074000, state.slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("USB", state.slices[0].mode.c_str());
  TEST_ASSERT_FALSE(state.slices[1].open);
  TEST_ASSERT_EQUAL(2, client.framesReceived());

  // A frame from another address is not the rig.
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x03, 0x00, 0x00, 0x00, 0x07, 0x00, 0xFD});
  TEST_ASSERT_FALSE(client.loop(20));
  TEST_ASSERT_EQUAL_UINT32(14074000, client.state().slices[0].frequencyHz);

  // Idle passes and a repeated, unchanged answer report no change.
  TEST_ASSERT_FALSE(client.loop(30));
  port.receive({0xFE, 0xFE, 0x00, 0x94, 0x00, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
  TEST_ASSERT_FALSE(client.loop(40));
  TEST_ASSERT_EQUAL(3, client.framesReceived());

  // Silence for longer than the timeout drops the link, and that is a change.
  TEST_ASSERT_TRUE(client.loop(40 + CivRigClient::kSilenceTimeoutMs + 1));
  TEST_ASSERT_FALSE(client.state().connected());
  TEST_ASSERT_FALSE(client.state().slices[0].open);
}

void test_civ_rig_client_ng_drops_query() {
  FakeCivPort port;
  CivRigClient client;
  client.configure(CivLinkConfig{0x94, 0xE0, 100}, 0);
  client.setPort(&port, 0);
  uint32_t now = 0;
  // Answer frequency and mode; reply NG to everything else (sub, antenna, transmit).
  for (int i = 0; i < 12; ++i, now += 100) {
    port.written.clear();
    client.loop(now);
    if (port.written.size() < 5) continue;
    const uint8_t command = port.written[4];
    if (command == 0x03) port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x03, 0x00, 0x00, 0x10, 0x07, 0x00, 0xFD});
    else if (command == 0x04) port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x04, 0x00, 0x01, 0xFD});
    else port.receive({0xFE, 0xFE, 0xE0, 0x94, 0xFA, 0xFD});
    client.loop(now + 1);
  }
  // After the NGs only 03 and 04 are polled.
  for (int i = 0; i < 4; ++i, now += 100) {
    port.written.clear();
    client.loop(now);
    TEST_ASSERT_TRUE(port.written.size() >= 5);
    TEST_ASSERT_TRUE(port.written[4] == 0x03 || port.written[4] == 0x04);
    port.receive({0xFE, 0xFE, 0xE0, 0x94, 0xFB, 0xFD});
  }
  TEST_ASSERT_TRUE(client.state().connected());
  TEST_ASSERT_EQUAL_STRING("LSB", client.state().slices[0].mode.c_str());
  TEST_ASSERT_EQUAL_STRING("", client.state().rxAntennaList.c_str());
}

void test_civ_rig_emulator() {
  CivRigEmulator rig;
  rig.setAddress(0x94);
  uint8_t out[2 * civ::kMaxFrame];
  TEST_ASSERT_EQUAL(0, rig.announce(out, sizeof(out)));

  rig.setFrequency(7074000);
  rig.setMode(true, 0x00);
  const size_t length = rig.announce(out, sizeof(out));
  const uint8_t expected[] = {0xFE, 0xFE, 0x00, 0x94, 0x00, 0x00, 0x40, 0x07, 0x07, 0x00, 0xFD,
                              0xFE, 0xFE, 0x00, 0x94, 0x01, 0x00, 0x01, 0xFD};
  TEST_ASSERT_EQUAL(sizeof(expected), length);
  TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, out, length);

  civ::Frame poll;
  poll.to = 0x94;
  poll.from = 0xE1;
  poll.body[0] = civ::kReadFrequency;
  poll.length = 1;
  TEST_ASSERT_EQUAL(11, rig.answer(poll, out, sizeof(out)));
  TEST_ASSERT_EQUAL_HEX8(0xE1, out[2]);
  TEST_ASSERT_EQUAL_HEX8(0x03, out[4]);

  poll.body[0] = 0x14;  // unknown to the emulator -> NG
  TEST_ASSERT_EQUAL(6, rig.answer(poll, out, sizeof(out)));
  TEST_ASSERT_EQUAL_HEX8(civ::kNg, out[4]);

  poll.to = 0x98;  // another rig
  TEST_ASSERT_EQUAL(0, rig.answer(poll, out, sizeof(out)));
  poll.to = 0x94;
  poll.from = 0x94;  // own echo
  TEST_ASSERT_EQUAL(0, rig.answer(poll, out, sizeof(out)));

  rig.setMode(false, 0);
  poll.from = 0xE1;
  poll.body[0] = civ::kReadMode;
  TEST_ASSERT_EQUAL(6, rig.answer(poll, out, sizeof(out)));
  TEST_ASSERT_EQUAL_HEX8(civ::kNg, out[4]);
}

void test_engine_source_lost_clears_only_its_channels() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);
  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  engine.setTransmitting(SourceId::Flex, true);
  engine.onSourceLost(SourceId::Flex);
  TEST_ASSERT_EQUAL(RuleEngine::kNoRule, engine.activeRule(0));
  // The transmission ended with the source: the next rule fires.
  engine.onFrequency(0, 7074000, 1000);
  engine.tick(1600);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  TEST_ASSERT_TRUE(trigger.jobs[1].source == SourceId::Flex);
  TEST_ASSERT_EQUAL(0, trigger.jobs[1].channel);
}

void test_engine_rule_without_url_does_not_fire() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules({{14000000, 14350000, ""}, {7000000, 7200000, "http://x/40m"}}, 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));

  engine.onFrequency(0, 7074000, 700);
  engine.tick(1300);
  engine.onFrequency(0, 14074000, 1400);
  engine.tick(2000);
  engine.onFrequency(0, 7074000, 2100);
  engine.tick(2700);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
}

void test_engine_fires_after_debounce() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);

  engine.onFrequency(0, 14074000, 1000);
  engine.tick(1400);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  engine.tick(1500);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/20m", trigger.fired[0].c_str());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));
}

void test_engine_does_not_refire_same_range() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  engine.onFrequency(0, 14200000, 700);
  engine.tick(2000);
  engine.onFrequency(0, 10100000, 2100);  // outside all ranges
  engine.tick(3000);
  engine.onFrequency(0, 14074000, 3100);  // back to the same range
  engine.tick(4000);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());

  engine.onFrequency(0, 7074000, 4100);
  engine.tick(5000);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/40m", trigger.fired[1].c_str());
}

void test_engine_ignores_short_visits() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  engine.onFrequency(0, 7100000, 1000);   // tuned across 40m
  engine.onFrequency(0, 10100000, 1200);  // left again before 500 ms
  engine.tick(2000);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
}

void test_engine_refires_after_source_lost() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  engine.onSourceLost(SourceId::Flex);
  engine.onFrequency(0, 14074000, 1000);
  engine.tick(1600);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
}

void test_engine_keeps_active_rule_when_rules_reordered() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);
  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);

  RuleList reordered = {bandRules()[1], bandRules()[0]};
  engine.setRules(reordered, 700);
  engine.tick(2000);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL(1, engine.activeRule(0));
}

void test_validator_overlap_only_for_shared_slices() {
  std::string error;
  RuleList separate = {{14000000, 14350000, "http://a", channelBit(0)}, {14000000, 14350000, "http://b", channelBit(1)}};
  TEST_ASSERT_TRUE(validateRules(separate, error));
  RuleList shared = {{14000000, 14350000, "http://a", channelBit(0) | channelBit(1)}, {14100000, 14200000, "http://b", channelBit(1)}};
  TEST_ASSERT_FALSE(validateRules(shared, error));
  RuleList unknown = {{14000000, 14350000, "http://a", 0x40}};
  TEST_ASSERT_FALSE(validateRules(unknown, error));
}

void test_engine_rule_only_for_checked_slices() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules({{14000000, 14350000, "http://x/20m", channelBit(1)}}, 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  TEST_ASSERT_EQUAL(RuleEngine::kNoRule, engine.activeRule(0));

  engine.onFrequency(1, 14074000, 700);
  engine.tick(1300);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL(0, engine.activeRule(1));
}

void test_engine_shared_rule_fires_once() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  RuleList rules = bandRules();
  for (Rule& rule : rules) rule.channelMask =channelBit(0) | channelBit(1);
  engine.setRules(rules, 0);

  // Both slices arrive together (e.g. after connecting): one call.
  engine.onFrequency(0, 14074000, 0);
  engine.onFrequency(1, 14200000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());

  // B leaves and comes back while A stays: no call.
  engine.onFrequency(1, 7074000, 700);
  engine.tick(1300);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  engine.onFrequency(1, 14100000, 1400);
  engine.tick(2000);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  TEST_ASSERT_EQUAL(0, engine.activeRule(1));
}

void test_engine_reopened_slice_fires_again() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  engine.onChannelLost(0);
  TEST_ASSERT_EQUAL(RuleEngine::kNoRule, engine.activeRule(0));
  engine.onFrequency(0, 14074000, 1000);
  engine.tick(1600);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
}

void test_validator_antennas() {
  std::string error;
  RuleList rules = {{14000000, 14350000, "http://a", channelBit(0), "", "ANT2", "XVTA"}};
  TEST_ASSERT_TRUE(validateRules(rules, error));
  rules[0].rxAntenna = "ANT 2";
  TEST_ASSERT_FALSE(validateRules(rules, error));
  // Different antennas do not make overlapping ranges of the same slice valid.
  RuleList overlap = {{14000000, 14350000, "http://a", channelBit(0), "", "ANT1", ""},
                      {14000000, 14350000, "http://b", channelBit(0), "", "ANT2", ""}};
  TEST_ASSERT_FALSE(validateRules(overlap, error));
}

void test_engine_antenna_change_fires() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules({{14000000, 14350000, "http://x/ant2", channelBit(0), "", "ANT2", ""}}, 0);

  engine.onFrequency(0, 14074000, 0, "ANT1", "ANT1");
  engine.tick(600);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());

  engine.onFrequency(0, 14074000, 700, "ANT2", "ANT1");
  engine.tick(1300);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));
}

void test_engine_hotswitch_protect_drops_rule() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(bandRules(), 0);

  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  TEST_ASSERT_TRUE(engine.holding());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));

  engine.setTransmitting(SourceId::Flex, false);
  TEST_ASSERT_FALSE(engine.holding());
  engine.tick(1200);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());

  engine.setHotSwitchProtect(false);
  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 7074000, 1300);
  engine.tick(1900);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
}

void test_flex_interlock_status() {
  bool transmitting = false;
  TEST_ASSERT_TRUE(flex::parseInterlockStatus("interlock state=PTT_REQUESTED reason=AMP:X source=MIC tx_allowed=1", transmitting));
  TEST_ASSERT_TRUE(transmitting);
  TEST_ASSERT_TRUE(flex::parseInterlockStatus("interlock tx_allowed=1 state=READY", transmitting));
  TEST_ASSERT_FALSE(transmitting);
  TEST_ASSERT_TRUE(flex::parseInterlockStatus("interlock state=UNKEY_REQUESTED", transmitting));
  TEST_ASSERT_TRUE(transmitting);
  TEST_ASSERT_FALSE(flex::parseInterlockStatus("interlock timeout=60000", transmitting));
  TEST_ASSERT_FALSE(flex::parseInterlockStatus("slice 0 tx=1", transmitting));
}

void test_flex_slice_antennas() {
  flex::SliceUpdate update;
  TEST_ASSERT_TRUE(flex::parseSliceStatus("slice 0 ant_list=ANT1,ANT2,RXA,RXB,XVTA tx_ant_list=ANT1,ANT2,XVTA", update));
  TEST_ASSERT_TRUE(update.hasRxAntennaList);
  TEST_ASSERT_EQUAL_STRING("ANT1,ANT2,RXA,RXB,XVTA", update.rxAntennaList);
  TEST_ASSERT_TRUE(update.hasTxAntennaList);
  TEST_ASSERT_EQUAL_STRING("ANT1,ANT2,XVTA", update.txAntennaList);

  TEST_ASSERT_TRUE(flex::parseSliceStatus("slice 1 rxant=ANT2 txant=ANT1 index_letter=B", update));
  TEST_ASSERT_EQUAL(1, update.index);
  TEST_ASSERT_TRUE(update.hasRxAntenna);
  TEST_ASSERT_EQUAL_STRING("ANT2", update.rxAntenna);
  TEST_ASSERT_TRUE(update.hasTxAntenna);
  TEST_ASSERT_EQUAL_STRING("ANT1", update.txAntenna);
  TEST_ASSERT_EQUAL('B', update.letter);
}

void test_flex_slice_status() {
  std::string_view body;
  TEST_ASSERT_TRUE(flex::statusBody("S4A2B1C3D|slice 0 RF_frequency=14.074000 mode=DIGU tx=1 active=1", body));
  flex::SliceUpdate update;
  TEST_ASSERT_TRUE(flex::parseSliceStatus(body, update));
  TEST_ASSERT_EQUAL(0, update.index);
  TEST_ASSERT_TRUE(update.hasFrequency);
  TEST_ASSERT_EQUAL_UINT32(14074000, update.frequencyHz);
  TEST_ASSERT_EQUAL_STRING("DIGU", update.mode);
  TEST_ASSERT_TRUE(update.hasTx);
  TEST_ASSERT_TRUE(update.tx);

  TEST_ASSERT_TRUE(flex::parseSliceStatus("slice 3 in_use=0", update));
  TEST_ASSERT_EQUAL(3, update.index);
  TEST_ASSERT_TRUE(update.hasInUse);
  TEST_ASSERT_FALSE(update.inUse);

  TEST_ASSERT_FALSE(flex::parseSliceStatus("radio slices=4", update));
}

void test_flex_response_and_info() {
  flex::Response response;
  TEST_ASSERT_TRUE(flex::parseResponse("R12|0|model=\"FLEX-6600\",name=\"My Flex\",callsign=\"DL1ABC\"", response));
  TEST_ASSERT_EQUAL_UINT32(12, response.sequence);
  TEST_ASSERT_EQUAL_UINT32(0, response.code);

  InfoList info;
  flex::parseKeyValues(response.message, ',', info);
  TEST_ASSERT_EQUAL(3, info.size());
  TEST_ASSERT_EQUAL_STRING("model", info[0].first.c_str());
  TEST_ASSERT_EQUAL_STRING("FLEX-6600", info[0].second.c_str());
  TEST_ASSERT_EQUAL_STRING("My Flex", info[1].second.c_str());

  TEST_ASSERT_TRUE(flex::parseResponse("R3|50000015|", response));
  TEST_ASSERT_EQUAL_HEX32(0x50000015, response.code);
}

void test_band_plan() {
  TEST_ASSERT_EQUAL(11, bandCount());
  TEST_ASSERT_EQUAL_STRING("160m", findBand(1810000)->name);
  TEST_ASSERT_EQUAL_STRING("160m", findBand(2000000)->name);
  TEST_ASSERT_NULL(findBand(1809999));
  TEST_ASSERT_EQUAL_STRING("60m", findBand(5357000)->name);
  TEST_ASSERT_NULL(findBand(5366501));
  TEST_ASSERT_EQUAL_STRING("20m", findBand(14074000)->name);
  TEST_ASSERT_EQUAL_STRING("10m", findBand(29700000)->name);
  TEST_ASSERT_EQUAL_STRING("6m", findBand(50313000)->name);
  TEST_ASSERT_NULL(findBand(52000001));
  for (size_t i = 1; i < bandCount(); ++i) {
    TEST_ASSERT_TRUE(bandAt(i - 1).maxHz < bandAt(i).minHz);
  }
}

void test_http_url() {
  HttpUrl url;
  std::string error;
  TEST_ASSERT_TRUE(parseHttpUrl("http://192.168.1.10/relay?band=20", url, error));
  TEST_ASSERT_EQUAL_STRING("192.168.1.10", url.host.c_str());
  TEST_ASSERT_EQUAL(80, url.port);
  TEST_ASSERT_EQUAL_STRING("/relay?band=20", url.path.c_str());

  TEST_ASSERT_TRUE(parseHttpUrl("http://switch:8080", url, error));
  TEST_ASSERT_EQUAL_STRING("switch", url.host.c_str());
  TEST_ASSERT_EQUAL(8080, url.port);
  TEST_ASSERT_EQUAL_STRING("/", url.path.c_str());

  TEST_ASSERT_TRUE(parseHttpUrl("http://host?x=1#frag", url, error));
  TEST_ASSERT_EQUAL_STRING("/?x=1", url.path.c_str());

  TEST_ASSERT_FALSE(parseHttpUrl("https://host/", url, error));
  TEST_ASSERT_FALSE(parseHttpUrl("http://user:pw@host/", url, error));
  TEST_ASSERT_FALSE(parseHttpUrl("http://host:0/", url, error));
  TEST_ASSERT_FALSE(parseHttpUrl("http://host:99999/", url, error));
  TEST_ASSERT_FALSE(parseHttpUrl("http:///path", url, error));
  TEST_ASSERT_FALSE(parseHttpUrl("http://host/a b", url, error));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_band_plan);
  RUN_TEST(test_fire_history);
  RUN_TEST(test_switch_sequencer);
  RUN_TEST(test_placeholders);
  RUN_TEST(test_http_url);
  RUN_TEST(test_parse_mhz);
  RUN_TEST(test_validator_rejects_overlap_and_bad_input);
  RUN_TEST(test_validator_bands_only);
  RUN_TEST(test_channels);
  RUN_TEST(test_validator_allowed_channels);
  RUN_TEST(test_civ_frequency_bcd);
  RUN_TEST(test_civ_frame_parser);
  RUN_TEST(test_civ_modes);
  RUN_TEST(test_civ_rig_client);
  RUN_TEST(test_civ_rig_client_ng_drops_query);
  RUN_TEST(test_civ_rig_emulator);
  RUN_TEST(test_engine_source_lost_clears_only_its_channels);
  RUN_TEST(test_engine_rule_without_url_does_not_fire);
  RUN_TEST(test_engine_fires_after_debounce);
  RUN_TEST(test_engine_does_not_refire_same_range);
  RUN_TEST(test_engine_ignores_short_visits);
  RUN_TEST(test_engine_refires_after_source_lost);
  RUN_TEST(test_engine_keeps_active_rule_when_rules_reordered);
  RUN_TEST(test_validator_overlap_only_for_shared_slices);
  RUN_TEST(test_engine_rule_only_for_checked_slices);
  RUN_TEST(test_engine_shared_rule_fires_once);
  RUN_TEST(test_engine_reopened_slice_fires_again);
  RUN_TEST(test_validator_antennas);
  RUN_TEST(test_engine_antenna_change_fires);
  RUN_TEST(test_engine_hotswitch_protect_drops_rule);
  RUN_TEST(test_flex_slice_status);
  RUN_TEST(test_flex_slice_antennas);
  RUN_TEST(test_flex_interlock_status);
  RUN_TEST(test_flex_response_and_info);
  return UNITY_END();
}
