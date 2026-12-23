#include <unity.h>

#include <algorithm>
#include <initializer_list>
#include <string>
#include <vector>

#include "core/BandPlan.h"
#include "core/BridgeCommand.h"
#include "core/BridgeSchedule.h"
#include "core/CatBridgeEngine.h"
#include "core/CivBridgeEngine.h"
#include "core/CatModels.h"
#include "core/CatProtocol.h"
#include "core/CatRigClient.h"
#include "core/CatRigEmulator.h"
#include "core/CivModels.h"
#include "core/ICatPort.h"
#include "core/ConnectionPolicy.h"
#include "core/FirmwareUpload.h"
#include "core/HeapGuard.h"
#include "core/RestartMemo.h"
#include "core/RetryGate.h"
#include "core/CivProtocol.h"
#include "core/CivRigClient.h"
#include "core/CivRigEmulator.h"
#include "core/ICivPort.h"
#include "core/FireHistory.h"
#include "core/FixedString.h"
#include "core/FrequencyFormat.h"
#include "core/HttpUrl.h"
#include "core/LoggerPacket.h"
#include "core/LoggerStations.h"
#include "core/PollCycle.h"
#include "core/UdpBeacon.h"
#include "core/RuleEngine.h"
#include "core/RuleValidator.h"
#include "core/SwitchSequencer.h"
#include "core/TciProtocol.h"
#include "core/TciRigState.h"
#include "core/UrlQueue.h"
#include "radio/FlexProtocol.h"
#include "sim/VirtualCatPa.h"
#include "sim/VirtualCatRig.h"
#include "sim/VirtualIcomRig.h"
#include "sim/VirtualPa.h"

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
  int switchedOnRule(SourceId source) const override {
    for (auto it = jobs.rbegin(); it != jobs.rend(); ++it) {
      if (it->source == source) return it->rule;
    }
    return assumed.source == source ? assumed.rule : -1;
  }
  void assumeOn(const SwitchJob& job) override { assumed = job; }
  void renumberRules(const std::vector<int>& newIndex) override { renumbered = newIndex; }
  std::vector<int> renumbered;
  std::vector<std::string> fired;
  std::vector<FireOrigin> origins;
  std::vector<SwitchJob> jobs;
  SwitchJob assumed;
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

  // Renumbered rules: the rule that is on keeps its OFF URL under its new number, also when it was removed.
  sequencer.renumber({3, 4, 5});
  TEST_ASSERT_EQUAL(4, sequencer.onRule(SourceId::Flex));
  sequencer.renumber({0, 1, 2, 0, 1});
  TEST_ASSERT_EQUAL(1, sequencer.onRule(SourceId::Flex));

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
  TEST_ASSERT_EQUAL_HEX16(0x00C0, channelMaskOf(SourceId::Cat));
  TEST_ASSERT_EQUAL_HEX16(0x3F00, channelMaskOf(SourceId::Logger));
  TEST_ASSERT_EQUAL_HEX32(0x3C000, channelMaskOf(SourceId::Tci));
  TEST_ASSERT_EQUAL_HEX32(kAllChannelsMask, channelMaskOf(SourceId::Flex) | channelMaskOf(SourceId::Civ) |
                                                channelMaskOf(SourceId::Cat) | channelMaskOf(SourceId::Logger) |
                                                channelMaskOf(SourceId::Tci));
  TEST_ASSERT_TRUE(sourceOfChannel(8) == SourceId::Logger);
  TEST_ASSERT_TRUE(sourceOfChannel(13) == SourceId::Logger);
  TEST_ASSERT_EQUAL_STRING("1-R1", channelName(8).c_str());
  TEST_ASSERT_EQUAL_STRING("2-TX", channelName(13).c_str());
  TEST_ASSERT_TRUE(sourceOfChannel(3) == SourceId::Flex);
  TEST_ASSERT_TRUE(sourceOfChannel(4) == SourceId::Civ);
  TEST_ASSERT_TRUE(sourceOfChannel(6) == SourceId::Cat);
  TEST_ASSERT_EQUAL_STRING("A", channelName(6).c_str());
  TEST_ASSERT_EQUAL_STRING("B", channelName(7).c_str());
  TEST_ASSERT_EQUAL_STRING("A", channelName(0).c_str());
  TEST_ASSERT_EQUAL_STRING("D", channelName(3).c_str());
  TEST_ASSERT_EQUAL_STRING("Main", channelName(4).c_str());
  TEST_ASSERT_EQUAL_STRING("Sub", channelName(5).c_str());
  TEST_ASSERT_EQUAL_STRING("", channelName(kChannelCount).c_str());
  SourceId source = SourceId::Flex;
  TEST_ASSERT_TRUE(parseSourceKey("civ", source) && source == SourceId::Civ);
  TEST_ASSERT_TRUE(parseSourceKey("serial", source) && source == SourceId::Cat);
  TEST_ASSERT_EQUAL_STRING("serial", sourceKey(SourceId::Cat));
  TEST_ASSERT_TRUE(parseSourceKey("logger", source) && source == SourceId::Logger);
  TEST_ASSERT_EQUAL_STRING("logger", sourceKey(SourceId::Logger));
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

void test_poll_cycle() {
  PollCycle<3> poll;
  poll.reset(1000, 100, [](size_t query) { return query != 1; });
  TEST_ASSERT_EQUAL(0, poll.next(1000, 100));  // the first poll is due at once
  TEST_ASSERT_TRUE(poll.pending());
  TEST_ASSERT_EQUAL(-1, poll.next(1050, 100));  // waits for the answer
  poll.answered();
  TEST_ASSERT_EQUAL(-1, poll.next(1050, 100));  // and for the interval
  TEST_ASSERT_EQUAL(2, poll.next(1100, 100));   // 1 is not supported

  // Refused: once proves nothing.
  TEST_ASSERT_FALSE(poll.refused());
  TEST_ASSERT_FALSE(poll.refused());  // nothing pending: ignored
  TEST_ASSERT_EQUAL(0, poll.next(1200, 100));
  poll.answered();
  TEST_ASSERT_EQUAL(2, poll.next(1300, 100));
  TEST_ASSERT_FALSE(poll.refused());
  TEST_ASSERT_EQUAL(0, poll.next(1400, 100));
  poll.settle();
  TEST_ASSERT_EQUAL(2, poll.next(1500, 100));
  poll.answered();
  uint32_t now = 1600;
  for (int round = 0; round < 3; ++round, now += 200) {
    TEST_ASSERT_EQUAL(0, poll.next(now, 100));
    poll.answered();
    TEST_ASSERT_EQUAL(2, poll.next(now + 100, 100));
    TEST_ASSERT_FALSE(poll.refused());  // it was answered once: supported, however often it is refused now
  }
  TEST_ASSERT_EQUAL(2, poll.pendingQuery());
  poll.drop(2);
  TEST_ASSERT_FALSE(poll.supported(2));
  TEST_ASSERT_EQUAL(0, poll.next(now, 100));

  // A priority query takes every second slot; the others share the rest. The round starts with the first query.
  PollCycle<4> urgent;
  urgent.reset(0, 100, [](size_t query) { return query != 1; }, 3);
  const int order[] = {0, 3, 2, 3, 0, 3};
  uint32_t at = 0;
  for (int expected : order) {
    TEST_ASSERT_EQUAL(expected, urgent.next(at, 100));
    urgent.answered();
    at += 100;
  }
  urgent.drop(3);  // refused by the rig: plain round robin again
  TEST_ASSERT_EQUAL(2, urgent.next(at, 100));
  urgent.answered();
  TEST_ASSERT_EQUAL(0, urgent.next(at + 100, 100));
  urgent.answered();
  PollCycle<2> only;
  only.reset(0, 100, [](size_t query) { return query == 1; }, 1);
  TEST_ASSERT_EQUAL(1, only.next(0, 100));
  only.answered();
  TEST_ASSERT_EQUAL(1, only.next(100, 100));

  // No answer: a miss while the rig is heard, nothing while it is silent. An answer has at least kAnswerTimeoutMs,
  // even with a shorter interval.
  PollCycle<1> silent;
  constexpr uint32_t kWait = PollCycle<1>::kAnswerTimeoutMs;
  silent.reset(0, 100, [](size_t) { return true; });
  TEST_ASSERT_EQUAL(0, silent.next(0, 100));
  TEST_ASSERT_FALSE(silent.timedOut(100, 100, true));
  TEST_ASSERT_TRUE(silent.pending());
  TEST_ASSERT_FALSE(silent.timedOut(kWait, 100, false));
  TEST_ASSERT_FALSE(silent.pending());
  uint32_t at2 = kWait;
  for (int miss = 1; miss <= 3; ++miss) {
    TEST_ASSERT_EQUAL(0, silent.next(at2, 100));
    at2 += kWait;
    TEST_ASSERT_EQUAL(miss == 3, silent.timedOut(at2, 100, true));
  }
  // Dropped: asked again after kRetryMs, one more miss drops it at once; an answer makes it supported for good.
  silent.drop(0);
  TEST_ASSERT_EQUAL(-1, silent.next(at2, 100));
  at2 += PollCycle<1>::kRetryMs;
  TEST_ASSERT_EQUAL(0, silent.next(at2, 100));
  TEST_ASSERT_TRUE(silent.refused());
  silent.drop(0);
  at2 += PollCycle<1>::kRetryMs;
  TEST_ASSERT_EQUAL(0, silent.next(at2, 100));
  silent.answered();
  for (int miss = 0; miss < 10; ++miss) {
    at2 += 100;
    TEST_ASSERT_EQUAL(0, silent.next(at2, 100));
    TEST_ASSERT_FALSE(silent.refused());
  }

  // A value that needs a second reading goes first, but not twice in a row.
  PollCycle<3> again;
  again.reset(0, 100, [](size_t) { return true; });
  const int rechecks[] = {0, 0, 1, 0, 2};
  for (int i = 0; i < 5; ++i) {
    TEST_ASSERT_EQUAL(rechecks[i], again.next(i * 100, 100));
    again.answered();
    again.recheck(0);
  }
}

void test_civ_rig_client_ng_drops_query() {
  FakeCivPort port;
  CivRigClient client;
  client.configure(CivLinkConfig{0x94, 0xE0, 100}, 0);
  client.setPort(&port, 0);
  uint32_t now = 0;
  // Answer frequency and mode; reply NG to everything else (sub, antenna, transmit) until each was refused
  // three times in a row.
  for (int i = 0; i < 24; ++i, now += 100) {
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

void test_civ_models() {
  TEST_ASSERT_EQUAL(8, civModelCount());
  TEST_ASSERT_EQUAL_STRING("generic", civModelAt(0).key);
  const struct {
    const char* key;
    uint8_t address;
    bool mainSub;
    uint8_t antennas;
  } expected[] = {{"ic7300", 0x94, false, 0}, {"ic7300mk2", 0xB6, false, 0}, {"ic705", 0xA4, false, 0},
                  {"ic7610", 0x98, true, 2},  {"ic7760", 0xB2, true, 4},      {"ic7800", 0x6A, true, 4},
                  {"ic785x", 0x8E, true, 4}};
  for (const auto& e : expected) {
    const CivModel* model = findCivModel(e.key);
    TEST_ASSERT_NOT_NULL(model);
    TEST_ASSERT_EQUAL_HEX8(e.address, model->defaultAddress);
    TEST_ASSERT_EQUAL(e.mainSub, model->mainSub);
    TEST_ASSERT_EQUAL(e.antennas, model->antennas);
    TEST_ASSERT_TRUE(&civModel(model->id) == model);
  }
  TEST_ASSERT_NULL(findCivModel("ic9700"));
  for (size_t i = 0; i < civModelCount(); ++i) {
    for (size_t j = i + 1; j < civModelCount(); ++j) TEST_ASSERT_TRUE(std::string(civModelAt(i).key) != civModelAt(j).key);
  }
}

// Commands (command byte, sub command) of the first polls with the given capabilities.
static std::vector<std::pair<uint8_t, uint8_t>> civPolls(bool mainSub, uint8_t antennas, size_t count) {
  FakeCivPort port;
  CivRigClient client;
  CivLinkConfig config{0x98, 0xE0, 100};
  config.mainSub = mainSub;
  config.antennas = antennas;
  client.configure(config, 0);
  client.setPort(&port, 0);
  std::vector<std::pair<uint8_t, uint8_t>> sent;
  for (uint32_t now = 0; sent.size() < count && now < 5000; now += 100) {
    port.written.clear();
    client.loop(now);
    if (port.written.size() < 6) continue;
    const std::pair<uint8_t, uint8_t> cmd{port.written[4], port.written.size() > 6 ? port.written[5] : 0};
    sent.push_back(cmd);
    port.receive({0xFE, 0xFE, 0xE0, 0x98, 0xFB, 0xFD});  // OK keeps every query
  }
  return sent;
}

void test_civ_rig_client_polls_by_model() {
  using P = std::pair<uint8_t, uint8_t>;
  // The transmit state (1C 00) is asked in every second slot: hotswitch protect needs it fresh.
  const P tx{0x1C, 0x00};
  const std::vector<P> generic = {{0x03, 0}, tx, {0x04, 0}, tx, {0x03, 0}, tx};
  TEST_ASSERT_TRUE(civPolls(false, 0, 6) == generic);
  const std::vector<P> ic7610 = {{0x03, 0}, tx, {0x04, 0}, tx, {0x07, 0xD2}, tx, {0x25, 0x01}, tx,
                                 {0x26, 0x01}, tx, {0x12, 0}, tx, {0x03, 0}, tx};
  TEST_ASSERT_TRUE(civPolls(true, 2, 14) == ic7610);
}

void test_civ_rig_client_main_sub_follow_selection() {
  FakeCivPort port;
  CivRigClient client;
  CivLinkConfig config{0x98, 0xE0, 100};
  config.mainSub = true;
  config.antennas = 4;
  client.configure(config, 0);
  client.setPort(&port, 0);
  // Main receiver on 14.074 USB is selected, sub on 7.074 LSB; ANT4.
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x07, 0xD2, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x03, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x04, 0x01, 0x01, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x25, 0x01, 0x00, 0x40, 0x07, 0x07, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x26, 0x01, 0x00, 0x00, 0x01, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x12, 0x03, 0x00, 0xFD});
  client.loop(10);
  const RadioState& s = client.state();
  TEST_ASSERT_EQUAL_UINT32(14074000, s.slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("USB", s.slices[0].mode.c_str());
  TEST_ASSERT_EQUAL_UINT32(7074000, s.slices[1].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("LSB", s.slices[1].mode.c_str());
  TEST_ASSERT_EQUAL_STRING("ANT4", s.slices[0].rxAntenna.c_str());
  TEST_ASSERT_EQUAL_STRING("ANT1,ANT2,ANT3,ANT4", s.rxAntennaList.c_str());

  // The operator switches to the sub receiver: Main and Sub keep their frequencies, at once and after new polls.
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x07, 0xD2, 0x01, 0xFD});
  client.loop(20);
  TEST_ASSERT_TRUE(client.state().slices[0].tx);  // one reading may be a damaged byte: nothing changes yet
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x07, 0xD2, 0x01, 0xFD});
  client.loop(20);
  TEST_ASSERT_EQUAL_UINT32(14074000, client.state().slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_UINT32(7074000, client.state().slices[1].frequencyHz);
  // Tuning the (selected) sub receiver arrives as transceive 00.
  port.receive({0xFE, 0xFE, 0x00, 0x98, 0x00, 0x00, 0x50, 0x07, 0x07, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x25, 0x01, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
  client.loop(30);
  TEST_ASSERT_EQUAL_UINT32(14074000, client.state().slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_UINT32(7075000, client.state().slices[1].frequencyHz);
  TEST_ASSERT_TRUE(client.state().slices[0].tx);
  TEST_ASSERT_FALSE(client.state().slices[1].tx);

  // An antenna change has to be read twice; an index beyond the model is ignored.
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x12, 0x00, 0x00, 0xFD});
  client.loop(35);
  TEST_ASSERT_EQUAL_STRING("ANT4", client.state().slices[0].rxAntenna.c_str());
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x12, 0x00, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x98, 0x12, 0x04, 0x00, 0xFD});
  client.loop(40);
  TEST_ASSERT_EQUAL_STRING("ANT1", client.state().slices[0].rxAntenna.c_str());
}

void test_civ_rig_client_without_sub_ignores_other_vfo() {
  FakeCivPort port;
  CivRigClient client;
  client.configure(CivLinkConfig{0x94, 0xE0, 100}, 0);  // IC-7300: VFO A/B, no sub receiver, no command 12
  client.setPort(&port, 0);
  port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x03, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x25, 0x01, 0x00, 0x40, 0x07, 0x07, 0x00, 0xFD});
  port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x12, 0x01, 0x00, 0xFD});
  client.loop(10);
  TEST_ASSERT_TRUE(client.state().slices[0].open);
  TEST_ASSERT_FALSE(client.state().slices[1].open);
  TEST_ASSERT_EQUAL_STRING("", client.state().rxAntennaList.c_str());
}

void test_connection_policy() {
  using P = ConnectionPolicy;
  // HTTP: kept while traffic is recent, closed once idle.
  TEST_ASSERT_FALSE(P::shouldClose(false, 0, P::kIdleTimeoutMs - 1));
  TEST_ASSERT_TRUE(P::shouldClose(false, 0, P::kIdleTimeoutMs));
  // WebSocket: an idle live connection stays (the device pushes), a stalled one goes.
  TEST_ASSERT_FALSE(P::shouldClose(true, 0, P::kIdleTimeoutMs * 10));
  TEST_ASSERT_FALSE(P::shouldClose(true, 100, P::kStallTimeoutMs - 1));
  TEST_ASSERT_TRUE(P::shouldClose(true, 100, P::kStallTimeoutMs));
  // A reply the peer does not take closes HTTP earlier than idle.
  TEST_ASSERT_TRUE(P::shouldClose(false, 1, P::kStallTimeoutMs));
  TEST_ASSERT_TRUE(P::kStallTimeoutMs < P::kIdleTimeoutMs);
}

void test_connection_policy_shedding() {
  using P = ConnectionPolicy;
  TEST_ASSERT_FALSE(P::shouldClose(false, 0, P::kIdleTimeoutSheddingMs - 1, true));
  TEST_ASSERT_TRUE(P::shouldClose(false, 0, P::kIdleTimeoutSheddingMs, true));
  TEST_ASSERT_FALSE(P::shouldClose(false, 0, P::kIdleTimeoutSheddingMs, false));
  TEST_ASSERT_FALSE(P::shouldClose(true, 0, P::kIdleTimeoutMs, true));
  TEST_ASSERT_FALSE(P::refuseBody(P::kMaxBodyWhileShedding, true));
  TEST_ASSERT_TRUE(P::refuseBody(P::kMaxBodyWhileShedding + 1, true));
  TEST_ASSERT_FALSE(P::refuseBody(100000, false));
}

void test_heap_guard_shedding_with_hysteresis() {
  using G = HeapGuard;
  HeapGuard guard;
  const uint32_t plenty = 200000;
  TEST_ASSERT_TRUE(guard.update(plenty, plenty, true, 0) == G::Action::None);
  TEST_ASSERT_FALSE(guard.shedding());
  // Low total or a small largest block start shedding.
  TEST_ASSERT_TRUE(guard.update(G::kShedBelowFree - 1, plenty, true, 1000) == G::Action::StartShedding);
  TEST_ASSERT_TRUE(guard.shedding());
  // Between the thresholds it stays (hysteresis).
  TEST_ASSERT_TRUE(guard.update(G::kShedBelowFree + 100, G::kShedBelowBlock + 100, true, 2000) == G::Action::None);
  TEST_ASSERT_TRUE(guard.shedding());
  TEST_ASSERT_TRUE(guard.update(G::kRecoverFree, G::kRecoverBlock, true, 3000) == G::Action::StopShedding);
  TEST_ASSERT_FALSE(guard.shedding());
  TEST_ASSERT_TRUE(guard.update(plenty, G::kShedBelowBlock - 1, true, 4000) == G::Action::StartShedding);
}

void test_heap_guard_restart_waits_for_quiet() {
  using G = HeapGuard;
  HeapGuard guard;
  const uint32_t plenty = 200000, low = G::kCriticalFree - 1;
  // A short dip does not restart.
  guard.update(low, plenty, true, 0);
  guard.update(plenty, plenty, true, 1000);
  guard.update(low, plenty, true, 2000);
  TEST_ASSERT_FALSE(guard.restartPending());
  TEST_ASSERT_TRUE(guard.update(low, plenty, false, 2000 + G::kCriticalForMs - 1) != G::Action::Restart);
  // Critical long enough while not quiet: pending, waits.
  TEST_ASSERT_TRUE(guard.update(low, plenty, false, 2000 + G::kCriticalForMs) == G::Action::RestartPending);
  TEST_ASSERT_TRUE(guard.restartPending());
  TEST_ASSERT_TRUE(guard.shedding());
  // Recovery does not cancel it, and it keeps shedding.
  TEST_ASSERT_TRUE(guard.update(plenty, plenty, false, 9000) == G::Action::None);
  TEST_ASSERT_TRUE(guard.shedding());
  TEST_ASSERT_TRUE(guard.update(plenty, plenty, true, 10000) == G::Action::Restart);
  TEST_ASSERT_TRUE(guard.update(low, low, true, 11000) == G::Action::None);  // only once
}

void test_heap_guard_restart_forced_after_wait() {
  using G = HeapGuard;
  HeapGuard guard;
  const uint32_t low = G::kCriticalBlock - 1, plenty = 200000;
  guard.update(plenty, low, false, 0);
  TEST_ASSERT_TRUE(guard.update(plenty, low, false, G::kCriticalForMs) == G::Action::RestartPending);
  TEST_ASSERT_TRUE(guard.update(plenty, low, false, G::kCriticalForMs + G::kMaxQuietWaitMs - 1) == G::Action::None);
  TEST_ASSERT_TRUE(guard.update(plenty, low, false, G::kCriticalForMs + G::kMaxQuietWaitMs) == G::Action::Restart);
}

void test_heap_guard_forced_critical() {
  using G = HeapGuard;
  HeapGuard guard;
  const uint32_t plenty = 200000;
  guard.forceCritical();
  guard.update(plenty, plenty, false, 0);
  TEST_ASSERT_TRUE(guard.update(plenty, plenty, false, G::kCriticalForMs) == G::Action::RestartPending);
  TEST_ASSERT_TRUE(guard.update(plenty, plenty, true, G::kCriticalForMs + 1000) == G::Action::Restart);
}

void test_restart_memo() {
  RestartMemo memo;
  TEST_ASSERT_FALSE(restartMemoValid(memo));
  memo.activeRule[0] = 3;
  memo.switchedOn[0] = 3;
  memo.freeHeap = 12000;
  sealRestartMemo(memo);
  TEST_ASSERT_TRUE(restartMemoValid(memo));
  RestartMemo changed = memo;
  changed.activeRule[1] = 2;
  TEST_ASSERT_FALSE(restartMemoValid(changed));

  RuleList rules = {{14000000, 14350000, "http://h/on"}};
  const uint32_t before = rulesFingerprint(rules);
  TEST_ASSERT_EQUAL_UINT32(before, rulesFingerprint(rules));
  rules[0].offUrl = "http://h/off";
  TEST_ASSERT_NOT_EQUAL(before, rulesFingerprint(rules));
  rules[0].offUrl.clear();
  rules[0].channelMask = channelBit(1);
  TEST_ASSERT_NOT_EQUAL(before, rulesFingerprint(rules));
}

void test_rule_engine_resume_after_restart() {
  const RuleList rules = {{14000000, 14350000, "http://h/20"}, {7000000, 7200000, "http://h/40"}};
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules(rules, 0);
  engine.resumeActive(0, 0, 120000);
  // The radio reconnects: link loss on the way must not drop the resume.
  engine.onSourceLost(SourceId::Flex);
  engine.onChannelLost(0);
  engine.onFrequency(0, 14074000, 3000);
  TEST_ASSERT_FALSE(engine.settling());
  engine.tick(4000);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));
  // Later changes fire as usual.
  engine.onFrequency(0, 7074000, 5000);
  TEST_ASSERT_TRUE(engine.settling());
  engine.tick(5600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://h/40", trigger.fired[0].c_str());

  // First frequency in another rule: that one fires.
  RecordingTrigger other;
  RuleEngine moved(other, 500);
  moved.setRules(rules, 0);
  moved.resumeActive(0, 0, 120000);
  moved.onFrequency(0, 7074000, 1000);
  moved.tick(1600);
  TEST_ASSERT_EQUAL(1, other.fired.size());

  // Too late: fires again.
  RecordingTrigger late;
  RuleEngine expired(late, 500);
  expired.setRules(rules, 0);
  expired.resumeActive(0, 0, 1000);
  expired.onFrequency(0, 14074000, 1000);
  expired.tick(1600);
  TEST_ASSERT_EQUAL(1, late.fired.size());

  // New rules drop the resume; a rule that does not apply to the channel is ignored.
  RecordingTrigger changed;
  RuleEngine edited(changed, 500);
  edited.setRules(rules, 0);
  edited.resumeActive(0, 0, 120000);
  edited.resumeActive(1, 0, 120000);  // rule 0 is on channel 0 only
  edited.setRules(rules, 10);
  edited.onFrequency(0, 14074000, 1000);
  edited.onFrequency(1, 14074000, 1000);
  edited.tick(1600);
  TEST_ASSERT_EQUAL(1, changed.fired.size());
}

void test_switch_sequencer_assume_on() {
  SwitchSequencer sequencer;
  TEST_ASSERT_EQUAL(-1, sequencer.onRule(SourceId::Flex));
  sequencer.assumeOn(SwitchJob{0, -1, "http://h/on1", "http://h/off1", SourceId::Flex});
  TEST_ASSERT_EQUAL(0, sequencer.onRule(SourceId::Flex));
  TEST_ASSERT_EQUAL(-1, sequencer.onRule(SourceId::Civ));
  const SwitchSequencer::Step step = sequencer.begin(SwitchJob{1, 0, "http://h/on2", "", SourceId::Flex});
  TEST_ASSERT_EQUAL_STRING("http://h/off1", step.url.c_str());
  TEST_ASSERT_TRUE(step.origin.off);
}

class FakeFirmwareWriter : public IFirmwareWriter {
 public:
  size_t maxSize() const override { return limit; }
  bool begin(size_t size) override { begun = size; return !failBegin; }
  bool write(const uint8_t* data, size_t length) override {
    if (failWrite) return false;
    written.insert(written.end(), data, data + length);
    return true;
  }
  bool finish() override { finished = !failFinish; return !failFinish; }
  void abort() override { aborted = true; }
  std::string error() const override { return "flash says no"; }
  size_t limit = 100000;
  size_t begun = 0;
  bool failBegin = false, failWrite = false, failFinish = false, finished = false, aborted = false;
  std::vector<uint8_t> written;
};

static std::vector<uint8_t> fakeImage(size_t size, const std::string& id) {
  std::vector<uint8_t> image(size, 0x55);
  image[0] = kEsp32ImageMagic;
  const std::string bare = std::string(kFirmwareMarker);  // the constant itself, followed by '\0'
  std::copy(bare.begin(), bare.end(), image.begin() + 100);
  image[100 + bare.size()] = 0;
  std::copy(id.begin(), id.end(), image.begin() + size / 2);
  image[size / 2 + id.size()] = 0;
  return image;
}

static void sendImage(FirmwareUpload& upload, const std::vector<uint8_t>& image, size_t chunk, uint32_t& now) {
  for (size_t offset = 0; offset < image.size(); offset += chunk) {
    const size_t length = std::min(chunk, image.size() - offset);
    const FirmwareUpload::Answer answer = upload.accept(offset, image.size(), image.data() + offset, length, now);
    TEST_ASSERT_TRUE_MESSAGE(answer.ok(), answer.error.c_str());
    upload.loop(now += 10);
  }
}

void test_firmware_marker_scanner() {
  FirmwareMarkerScanner scanner;
  // Split across pieces, after a near miss that ends like the marker's start ("BUMB" + "BUMBLEBXX...").
  const std::string text = std::string("xxBUMBBUMBLEBXX-FIRMWARE:0.4.0:normal") + '\0' + "tail";
  for (size_t i = 0; i < text.size(); i += 3) {
    scanner.feed(reinterpret_cast<const uint8_t*>(text.data()) + i, std::min<size_t>(3, text.size() - i));
  }
  TEST_ASSERT_TRUE(scanner.found());
  TEST_ASSERT_EQUAL_STRING("0.4.0:normal", scanner.info().c_str());
  // The bare constant alone is no firmware id.
  scanner.reset();
  const std::string bare = std::string(kFirmwareMarker) + '\0' + "BUMBLEBXX-FIRMWARE";
  scanner.feed(reinterpret_cast<const uint8_t*>(bare.data()), bare.size());
  TEST_ASSERT_FALSE(scanner.found());
}

void test_firmware_upload_writes_in_loop_and_finishes() {
  FakeFirmwareWriter writer;
  FirmwareUpload upload(writer);
  const std::vector<uint8_t> image = fakeImage(20000, "BUMBLEBXX-FIRMWARE:0.4.0:simulation");
  uint32_t now = 0;
  // No chunk buffer until an upload starts.
  TEST_ASSERT_FALSE(upload.holdsBuffer());
  // The handler only buffers: nothing is written before loop().
  TEST_ASSERT_TRUE(upload.accept(0, image.size(), image.data(), FirmwareUpload::kMaxChunk, now).ok());
  TEST_ASSERT_TRUE(upload.holdsBuffer());
  TEST_ASSERT_EQUAL(0, writer.written.size());
  TEST_ASSERT_TRUE(upload.busy());
  // A second chunk before the first was written: busy.
  TEST_ASSERT_EQUAL(503, upload.accept(FirmwareUpload::kMaxChunk, image.size(), image.data(), 10, now).status);
  upload.loop(now);
  TEST_ASSERT_EQUAL(FirmwareUpload::kMaxChunk, writer.written.size());
  TEST_ASSERT_EQUAL(image.size(), writer.begun);
  // Out of order and changed size are refused.
  TEST_ASSERT_EQUAL(409, upload.accept(0 + 1, image.size(), image.data(), 10, now).status);
  TEST_ASSERT_EQUAL(409, upload.accept(FirmwareUpload::kMaxChunk, image.size() + 1, image.data(), 10, now).status);
  // Restart from 0 and send it all.
  FakeFirmwareWriter fresh;
  FirmwareUpload again(fresh);
  sendImage(again, image, FirmwareUpload::kMaxChunk, now);
  TEST_ASSERT_TRUE(again.state() == FirmwareUpload::State::Done);
  TEST_ASSERT_TRUE(fresh.finished);
  TEST_ASSERT_TRUE(fresh.written == image);
  TEST_ASSERT_EQUAL_STRING("0.4.0:simulation", again.uploadedInfo().c_str());
  TEST_ASSERT_FALSE(again.busy());
  TEST_ASSERT_FALSE(again.holdsBuffer());  // released once done
  // A stalled upload fails and gives the buffer back as well.
  TEST_ASSERT_TRUE(upload.holdsBuffer());
  upload.loop(now + FirmwareUpload::kIdleTimeoutMs + 1);
  TEST_ASSERT_TRUE(upload.state() == FirmwareUpload::State::Failed);
  TEST_ASSERT_FALSE(upload.holdsBuffer());
}

void test_firmware_upload_refuses_bad_images() {
  uint32_t now = 0;
  {
    FakeFirmwareWriter writer;
    FirmwareUpload upload(writer);
    std::vector<uint8_t> image = fakeImage(5000, "BUMBLEBXX-FIRMWARE:1:normal");
    image[0] = 0x00;
    TEST_ASSERT_EQUAL(400, upload.accept(0, image.size(), image.data(), 1000, now).status);
    writer.limit = 4000;
    image[0] = kEsp32ImageMagic;
    TEST_ASSERT_EQUAL(400, upload.accept(0, image.size(), image.data(), 1000, now).status);
    writer.limit = 0;
    TEST_ASSERT_EQUAL(409, upload.accept(0, image.size(), image.data(), 1000, now).status);
    TEST_ASSERT_EQUAL(409, upload.accept(1000, image.size(), image.data(), 1000, now).status);  // nothing running
    TEST_ASSERT_EQUAL(400, upload.accept(0, image.size(), image.data(), FirmwareUpload::kMaxChunk + 1, now).status);
  }
  {
    // A valid ESP32 image without the Bumblebxx id is never booted.
    FakeFirmwareWriter writer;
    FirmwareUpload upload(writer);
    std::vector<uint8_t> image(9000, 0x11);
    image[0] = kEsp32ImageMagic;
    sendImage(upload, image, 4096, now);
    TEST_ASSERT_TRUE(upload.state() == FirmwareUpload::State::Failed);
    TEST_ASSERT_EQUAL_STRING("Not a Bumblebxx firmware", upload.error().c_str());
    TEST_ASSERT_TRUE(writer.aborted);
    TEST_ASSERT_FALSE(writer.finished);
  }
  {
    // Flash errors and a stalled upload fail and abort.
    FakeFirmwareWriter writer;
    writer.failWrite = true;
    FirmwareUpload upload(writer);
    const std::vector<uint8_t> image = fakeImage(9000, "BUMBLEBXX-FIRMWARE:1:normal");
    TEST_ASSERT_TRUE(upload.accept(0, image.size(), image.data(), 4096, now).ok());
    upload.loop(now);
    TEST_ASSERT_TRUE(upload.state() == FirmwareUpload::State::Failed);
    TEST_ASSERT_EQUAL_STRING("flash says no", upload.error().c_str());
    TEST_ASSERT_TRUE(writer.aborted);

    FakeFirmwareWriter quiet;
    FirmwareUpload stalled(quiet);
    TEST_ASSERT_TRUE(stalled.accept(0, image.size(), image.data(), 4096, 1000).ok());
    stalled.loop(1000);
    stalled.loop(1000 + FirmwareUpload::kIdleTimeoutMs - 1);
    TEST_ASSERT_TRUE(stalled.busy());
    stalled.loop(1000 + FirmwareUpload::kIdleTimeoutMs);
    TEST_ASSERT_TRUE(stalled.state() == FirmwareUpload::State::Failed);
    TEST_ASSERT_TRUE(quiet.aborted);
  }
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
  RuleList unknown = {{14000000, 14350000, "http://a", static_cast<ChannelMask>(kAllChannelsMask + 1)}};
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

  // B leaves: its rule switches on (the channel moved last wins, although A is still on 20 m).
  engine.onFrequency(1, 7074000, 700);
  engine.tick(1300);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  // B comes back: the device is on 40 m, so 20 m must switch on again although A never left it.
  engine.onFrequency(1, 14100000, 1400);
  engine.tick(2000);
  TEST_ASSERT_EQUAL(3, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/20m", trigger.fired[2].c_str());
  TEST_ASSERT_EQUAL(0, engine.activeRule(1));
  // A moves inside 20 m and B follows a second time into the rule that is on: no call.
  engine.onFrequency(0, 14250000, 2100);
  engine.onFrequency(1, 10100000, 2100);  // outside all ranges
  engine.tick(2700);
  engine.onFrequency(1, 14300000, 2800);
  engine.tick(3400);
  TEST_ASSERT_EQUAL(3, trigger.fired.size());
}

void test_engine_two_sources_share_a_rule() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  const size_t civ = channelsOf(SourceId::Civ).first;
  RuleList rules = bandRules();
  for (Rule& rule : rules) rule.channelMask = channelBit(0) | channelBit(civ);
  engine.setRules(rules, 0);

  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  // The other source arrives in the rule that is on: no call.
  engine.onFrequency(civ, 14200000, 700);
  engine.tick(1300);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  // It leaves and comes back: both times its own switch.
  engine.onFrequency(civ, 7074000, 1400);
  engine.tick(2000);
  engine.onFrequency(civ, 14200000, 2100);
  engine.tick(2700);
  TEST_ASSERT_EQUAL(3, trigger.fired.size());
  TEST_ASSERT_TRUE(trigger.jobs[2].source == SourceId::Civ);
  TEST_ASSERT_EQUAL_STRING("http://x/20m", trigger.fired[2].c_str());
}

void test_engine_renumbers_switched_on_rule() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  RuleList rules = bandRules();
  for (Rule& rule : rules) rule.channelMask = channelBit(0) | channelBit(1);
  engine.setRules(rules, 0);
  engine.onFrequency(0, 14074000, 0);
  engine.onFrequency(1, 14200000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());

  // Reordered: the trigger learns the new numbers, and the rule that is on stays known as on.
  engine.setRules({rules[1], rules[0]}, 700);
  TEST_ASSERT_EQUAL(2, trigger.renumbered.size());
  TEST_ASSERT_EQUAL(1, trigger.renumbered[0]);
  TEST_ASSERT_EQUAL(0, trigger.renumbered[1]);
  engine.onFrequency(1, 10100000, 800);
  engine.tick(1400);
  engine.onFrequency(1, 14100000, 1500);
  engine.tick(2100);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());

  // 20 m (now the second rule) removed: -1.
  engine.setRules({rules[1]}, 2200);
  TEST_ASSERT_EQUAL(0, trigger.renumbered[0]);
  TEST_ASSERT_EQUAL(-1, trigger.renumbered[1]);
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
  // Ranges of the same slice may overlap when the rules name different antennas: only one of them can match.
  RuleList overlap = {{14000000, 14350000, "http://a", channelBit(0), "", "ANT1", ""},
                      {14000000, 14350000, "http://b", channelBit(0), "", "ANT2", ""}};
  TEST_ASSERT_TRUE_MESSAGE(validateRules(overlap, error), error.c_str());
  overlap[0].rxAntenna = "";
  overlap[0].txAntenna = "ANT1";
  overlap[1].rxAntenna = "";
  overlap[1].txAntenna = "ANT2";
  TEST_ASSERT_TRUE_MESSAGE(validateRules(overlap, error), error.c_str());
  // "Any antenna" matches together with a named one, and so do the same antenna or RX against TX.
  overlap[1].txAntenna = "";
  TEST_ASSERT_FALSE(validateRules(overlap, error));
  overlap[1].txAntenna = "ANT1";
  TEST_ASSERT_FALSE(validateRules(overlap, error));
  overlap[1].txAntenna = "";
  overlap[1].rxAntenna = "ANT2";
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

void test_engine_hotswitch_protect_holds_rule_until_tx_ends() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  RuleList rules = bandRules();
  rules.push_back({3500000, 3800000, "http://x/80m"});
  engine.setRules(rules, 0);

  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  TEST_ASSERT_TRUE(engine.holding());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));

  // The transmission ends: the held rule fires at once, and only once.
  engine.setTransmitting(SourceId::Flex, false);
  TEST_ASSERT_FALSE(engine.holding());
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/20m", trigger.fired[0].c_str());
  engine.setTransmitting(SourceId::Flex, false);
  engine.tick(1200);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());

  // Two changes while transmitting: only the last one fires afterwards.
  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 7074000, 1300);
  engine.tick(1900);
  engine.onFrequency(0, 3600000, 2000);
  engine.tick(2600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  engine.setTransmitting(SourceId::Flex, false);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/80m", trigger.fired[1].c_str());

  // Away and back into the rule that is on while transmitting: nothing to make up for.
  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 7074000, 2700);
  engine.tick(3300);
  TEST_ASSERT_TRUE(engine.holding());
  engine.onFrequency(0, 3650000, 3400);
  engine.tick(4000);
  engine.setTransmitting(SourceId::Flex, false);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());

  // The channel closes while its rule is held: nothing fires.
  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 7074000, 4100);
  engine.tick(4700);
  engine.onChannelLost(0);
  engine.setTransmitting(SourceId::Flex, false);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());

  // Switching the protection off releases a held rule and lets rules fire while transmitting.
  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(0, 14074000, 4800);
  engine.tick(5400);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  engine.setHotSwitchProtect(false);
  TEST_ASSERT_FALSE(engine.holding());
  TEST_ASSERT_EQUAL(3, trigger.fired.size());
  engine.onFrequency(0, 7074000, 5500);
  engine.tick(6100);
  TEST_ASSERT_EQUAL(4, trigger.fired.size());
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

void test_band_by_name_and_centre() {
  TEST_ASSERT_NOT_NULL(findBandByName("20m"));
  TEST_ASSERT_EQUAL_UINT32(14000000, findBandByName("20M")->minHz);
  TEST_ASSERT_NULL(findBandByName("2m"));
  TEST_ASSERT_NULL(findBandByName("20"));
  TEST_ASSERT_EQUAL_UINT32(14175000, bandCentreHz(14000000, 14350000));
  TEST_ASSERT_EQUAL_UINT32(5359000, bandCentreHz(5351500, 5366500));
  TEST_ASSERT_EQUAL_UINT32(1905000, bandCentreHz(1810000, 2000000));
}

void test_bridge_command_parse() {
  BridgeCommand c;
  TEST_ASSERT_NULL(parseBridgeCommand("20m", nullptr, nullptr, nullptr, c));
  TEST_ASSERT_TRUE(c.value.hasFrequency);
  TEST_ASSERT_EQUAL_UINT32(14175000, c.value.hz);
  TEST_ASSERT_FALSE(c.value.hasMode());
  TEST_ASSERT_EQUAL_STRING("20m", c.band);

  TEST_ASSERT_NULL(parseBridgeCommand(nullptr, "14074000", nullptr, "usb", c));
  TEST_ASSERT_EQUAL_UINT32(14074000, c.value.hz);
  TEST_ASSERT_EQUAL_STRING("USB", c.value.mode);
  TEST_ASSERT_NULL(c.band);

  TEST_ASSERT_NULL(parseBridgeCommand(nullptr, nullptr, "7.1", "CW", c));
  TEST_ASSERT_EQUAL_UINT32(7100000, c.value.hz);
  TEST_ASSERT_EQUAL_STRING("CW", c.value.mode);
  TEST_ASSERT_NULL(parseBridgeCommand(nullptr, nullptr, "21.2", "DIGU", c));
  TEST_ASSERT_EQUAL_STRING("DIGU", c.value.mode);
  // Names only a serial CAT table knows are taken too (the CI-V bridge then sends no mode).
  TEST_ASSERT_NULL(parseBridgeCommand(nullptr, nullptr, "21.2", "data-u", c));
  TEST_ASSERT_EQUAL_STRING("DATA-U", c.value.mode);

  TEST_ASSERT_EQUAL_STRING("give band, hz or mhz", parseBridgeCommand(nullptr, "", nullptr, "USB", c));
  TEST_ASSERT_EQUAL_STRING("give only one of band, hz or mhz", parseBridgeCommand("20m", "14000000", nullptr, nullptr, c));
  TEST_ASSERT_EQUAL_STRING("unknown band", parseBridgeCommand("2m", nullptr, nullptr, nullptr, c));
  for (const char* bad : {"0", "-1", "14.074", "abc", "99999999999", "4294967296"}) {
    TEST_ASSERT_EQUAL_STRING("hz must be a whole number of Hz, e.g. 14074000", parseBridgeCommand(nullptr, bad, nullptr, nullptr, c));
  }
  TEST_ASSERT_EQUAL_STRING("mhz must be a frequency in MHz, e.g. 14.074", parseBridgeCommand(nullptr, nullptr, "x", nullptr, c));
  TEST_ASSERT_EQUAL_STRING("mhz must be a frequency in MHz, e.g. 14.074", parseBridgeCommand(nullptr, nullptr, "0", nullptr, c));
  TEST_ASSERT_EQUAL_STRING("unknown mode", parseBridgeCommand("20m", nullptr, nullptr, "XYZ", c));
}

void test_tx_slice_value() {
  RadioState state;
  state.slices[0].open = state.slices[1].open = true;
  state.slices[1].tx = true;
  state.slices[1].hasFrequency = true;
  state.slices[1].frequencyHz = 7074000;
  state.slices[1].mode = "DIGU";
  TEST_ASSERT_FALSE(txSliceValue(state).hasFrequency);  // not connected
  state.link = RadioLink::Connected;
  const RigValue value = txSliceValue(state);
  TEST_ASSERT_TRUE(value.hasFrequency);
  TEST_ASSERT_EQUAL_UINT32(7074000, value.hz);
  TEST_ASSERT_EQUAL_STRING("DIGU", value.mode);
  // Every RTTY variant reaches the bridges as RTTY; each bridge maps it to its rig's normal RTTY mode.
  for (const char* rtty : {"RTTY-R", "FSK", "FSK-R", "RTTY-L", "RTTY-U", "RTTY-LSB", "RTTY-USB"}) {
    state.slices[1].mode = rtty;
    TEST_ASSERT_EQUAL_STRING_MESSAGE("RTTY", txSliceValue(state).mode, rtty);
  }
  char code = 0;
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::Kenwood, "RTTY", code) && code == '6');      // FSK
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::Yaesu, "RTTY", code) && code == '6');        // RTTY-L
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::YaesuFt991, "RTTY", code) && code == '6');   // RTTY-LSB
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::YaesuFt891, "RTTY", code) && code == '6');   // RTTY
  TEST_ASSERT_FALSE(cat::modeCode(CatModeTable::Elecraft, "RTTY", code));
  uint8_t civCode = 0;
  TEST_ASSERT_TRUE(civ::modeCode("RTTY", civCode) && civCode == 0x04);
  BridgeCommand command;
  TEST_ASSERT_NULL(parseBridgeCommand("20m", nullptr, nullptr, "rtty-u", command));
  TEST_ASSERT_EQUAL_STRING("RTTY", command.value.mode);
  state.slices[1].mode = "A-VERY-LONG-MODE-NAME";
  TEST_ASSERT_FALSE(txSliceValue(state).hasMode());
  state.slices[1].hasFrequency = false;
  TEST_ASSERT_FALSE(txSliceValue(state).hasFrequency);
}

void test_rig_override_until_source_changes() {
  RigOverride override;
  RigValue source{true, 7100000};
  source.setMode("LSB");
  TEST_ASSERT_TRUE(override.select(source) == source);

  const RigValue url{true, 14175000};
  override.set(url, source);
  TEST_ASSERT_TRUE(override.active());
  TEST_ASSERT_TRUE(override.select(source) == url);
  TEST_ASSERT_TRUE(override.select(source) == url);

  source.hz = 7101000;  // the radio tunes: it takes over again
  TEST_ASSERT_TRUE(override.select(source) == source);
  TEST_ASSERT_FALSE(override.active());

  // Without a source value the URL value stays until the source reports one.
  const RigValue none;
  override.set(url, none);
  TEST_ASSERT_TRUE(override.select(none) == url);
  source.setMode("USB");
  TEST_ASSERT_TRUE(override.select(source) == source);

  // Mode change alone ends it as well.
  override.set(url, source);
  RigValue moded = source;
  moded.setMode("CW");
  TEST_ASSERT_TRUE(override.select(moded) == moded);

  override.set(url, source);
  override.clear();
  TEST_ASSERT_TRUE(override.select(source) == source);
}

// --- serial CAT (Kenwood, Elecraft, Yaesu) ---

struct FakeCatPort : ICatPort {
  std::string written, toRead;
  size_t read(uint8_t* buffer, size_t capacity) override {
    const size_t n = std::min(capacity, toRead.size());
    std::copy(toRead.begin(), toRead.begin() + n, buffer);
    toRead.erase(0, n);
    return n;
  }
  void write(const uint8_t* data, size_t length) override { written.append(reinterpret_cast<const char*>(data), length); }
  const char* description() const override { return "fake"; }
  // Everything written since the last call.
  std::string take() {
    std::string out;
    out.swap(written);
    return out;
  }
};

CatRigClient catClient(FakeCatPort& port, CatModelId model, bool autoInfo = false) {
  CatRigClient client;
  CatLinkConfig config;
  config.model = model;
  config.pollIntervalMs = 100;
  config.autoInfo = autoInfo;
  client.configure(config, 0);
  client.setPort(&port, 0);
  return client;
}

// Runs one poll step: loop at nowMs, returns what the client sent.
std::string catStep(CatRigClient& client, FakeCatPort& port, uint32_t nowMs, const std::string& reply = "") {
  port.toRead += reply;
  client.loop(nowMs);
  return port.take();
}

void test_cat_models() {
  TEST_ASSERT_EQUAL_size_t(16, catModelCount());
  for (size_t i = 0; i < catModelCount(); ++i) {
    for (size_t j = i + 1; j < catModelCount(); ++j) TEST_ASSERT_TRUE(std::string(catModelAt(i).key) != catModelAt(j).key);
  }
  const CatModel* ftdx10 = findCatModel("ftdx10");
  TEST_ASSERT_NOT_NULL(ftdx10);
  TEST_ASSERT_TRUE(ftdx10->dialect == CatDialect::Yaesu);
  TEST_ASSERT_EQUAL_UINT8(2, ftdx10->stopBits);
  TEST_ASSERT_FALSE(findCatModel("ts990s")->readsTransmit);
  TEST_ASSERT_FALSE(findCatModel("ft891")->txBandQuery);
  TEST_ASSERT_NULL(findCatModel("ic7300"));
  TEST_ASSERT_EQUAL_STRING("yaesu", catFamilyKey(CatFamily::Yaesu));
}

void test_cat_message_parser() {
  cat::MessageParser parser;
  std::vector<std::string> got;
  for (char c : std::string("FA00014074000;\r\nMD2;;")) {
    if (parser.push(static_cast<uint8_t>(c))) got.emplace_back(parser.text());
  }
  TEST_ASSERT_EQUAL_size_t(2, got.size());
  TEST_ASSERT_EQUAL_STRING("FA00014074000", got[0].c_str());
  TEST_ASSERT_EQUAL_STRING("MD2", got[1].c_str());
  // Too long: dropped, the next message is fine again.
  for (size_t i = 0; i < cat::kMaxMessage + 5; ++i) TEST_ASSERT_FALSE(parser.push('X'));
  TEST_ASSERT_FALSE(parser.push(';'));
  for (char c : std::string("TX0")) parser.push(static_cast<uint8_t>(c));
  TEST_ASSERT_TRUE(parser.push(';'));
  TEST_ASSERT_EQUAL_STRING("TX0", std::string(parser.text()).c_str());
}

void test_cat_modes() {
  TEST_ASSERT_EQUAL_STRING("USB", cat::modeName(CatModeTable::Kenwood, '2'));
  TEST_ASSERT_EQUAL_STRING("DATA-U", cat::modeName(CatModeTable::Yaesu, 'C'));
  TEST_ASSERT_EQUAL_STRING("C4FM", cat::modeName(CatModeTable::YaesuFt991, 'E'));
  TEST_ASSERT_NULL(cat::modeName(CatModeTable::Kenwood, '8'));
  char code = 0;
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::Yaesu, "CW", code));
  TEST_ASSERT_EQUAL_CHAR('3', code);
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::Elecraft, "CW-R", code));
  TEST_ASSERT_EQUAL_CHAR('7', code);
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::Ts890, "DIGU", code));
  TEST_ASSERT_EQUAL_CHAR('D', code);
  TEST_ASSERT_TRUE(cat::modeCode(CatModeTable::Yaesu, "DIGL", code));
  TEST_ASSERT_EQUAL_CHAR('8', code);
  TEST_ASSERT_FALSE(cat::modeCode(CatModeTable::Kenwood, "DIGU", code));
  uint32_t hz = 0;
  TEST_ASSERT_TRUE(cat::parseDigits("014250000", 9, hz));
  TEST_ASSERT_EQUAL_UINT32(14250000, hz);
  TEST_ASSERT_FALSE(cat::parseDigits("0142500x0", 9, hz));
  TEST_ASSERT_FALSE(cat::parseDigits("99999999999", 11, hz));
  char out[32];
  TEST_ASSERT_EQUAL_size_t(14, cat::formatFrequency(out, sizeof(out), "FA", 14074000, 11));
  TEST_ASSERT_EQUAL_STRING("FA00014074000;", out);
  TEST_ASSERT_EQUAL_size_t(0, cat::formatFrequency(out, sizeof(out), "FA", 1000000000, 9));
}

void test_cat_client_kenwood() {
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::Ts590sg);
  TEST_ASSERT_TRUE(client.state().link == RadioLink::Connecting);
  TEST_ASSERT_EQUAL_STRING("FA;", catStep(client, port, 0).c_str());
  // IF carries the transmit state: it is asked in every second slot.
  TEST_ASSERT_EQUAL_STRING("IF;", catStep(client, port, 100, "FA00014074000;").c_str());
  TEST_ASSERT_TRUE(client.state().connected());
  TEST_ASSERT_EQUAL_UINT32(14074000, client.state().slices[0].frequencyHz);
  // IF: receive, USB, VFO A, simplex.
  const char* receiving = "IF00014074000     +0000000000200000000;";
  TEST_ASSERT_EQUAL_STRING("FB;", catStep(client, port, 200, receiving).c_str());
  TEST_ASSERT_EQUAL_STRING("USB", client.state().slices[0].mode.c_str());
  TEST_ASSERT_TRUE(client.state().slices[0].tx);
  TEST_ASSERT_FALSE(client.state().slices[1].tx);
  TEST_ASSERT_FALSE(client.state().transmitting);
  TEST_ASSERT_EQUAL_STRING("IF;", catStep(client, port, 300, "FB00007100000;").c_str());
  TEST_ASSERT_EQUAL_UINT32(7100000, client.state().slices[1].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("AN;", catStep(client, port, 400, receiving).c_str());
  // Antenna: TS-590 answer "AN" P1 P2 P3 with P1 0 = ANT1, 1 = ANT2 (TS-590S/SG reference).
  TEST_ASSERT_EQUAL_STRING("IF;", catStep(client, port, 500, "AN100;").c_str());
  TEST_ASSERT_EQUAL_STRING("ANT2", client.state().slices[0].rxAntenna.c_str());
  TEST_ASSERT_EQUAL_STRING("ANT1,ANT2", client.state().rxAntennaList.c_str());
  // Transmitting in split: TX VFO is B.
  TEST_ASSERT_EQUAL_STRING("FA;", catStep(client, port, 600, "IF00014074000     +0000000001300101000;").c_str());
  TEST_ASSERT_TRUE(client.state().transmitting);
  TEST_ASSERT_FALSE(client.state().slices[0].tx);
  TEST_ASSERT_TRUE(client.state().slices[1].tx);
  TEST_ASSERT_EQUAL_STRING("CW", client.state().slices[0].mode.c_str());
}

void test_cat_client_yaesu() {
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::Ftdx10);
  std::string sent;
  // TX (transmit state) is asked in every second slot.
  const char* replies[] = {"FA014250000;", "TX0;", "FB007074000;", "TX0;", "MD02;", "TX0;", "MD1C;", "TX2;", "FT1;"};
  for (uint32_t i = 0; i < 9; ++i) sent += catStep(client, port, i * 100, i > 0 ? replies[i - 1] : "");
  TEST_ASSERT_EQUAL_STRING("FA;TX;FB;TX;MD0;TX;MD1;TX;FT;", sent.c_str());
  catStep(client, port, 900, replies[8]);
  const RadioState& s = client.state();
  TEST_ASSERT_EQUAL_UINT32(14250000, s.slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_UINT32(7074000, s.slices[1].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("USB", s.slices[0].mode.c_str());
  TEST_ASSERT_EQUAL_STRING("DATA-U", s.slices[1].mode.c_str());
  TEST_ASSERT_TRUE(s.transmitting);
  TEST_ASSERT_TRUE(s.slices[1].tx);
  TEST_ASSERT_TRUE(s.rxAntennaList.empty());  // FTDX10: no antenna query
  // IF (auto information) also carries VFO A and the mode.
  catStep(client, port, 950, "IF000014100000+000000300000;");
  TEST_ASSERT_EQUAL_UINT32(14250000, client.state().slices[0].frequencyHz);  // a jump has to be read twice
  catStep(client, port, 960, "FA014100000;");
  TEST_ASSERT_EQUAL_UINT32(14100000, client.state().slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("CW-U", client.state().slices[0].mode.c_str());
}

static size_t countOf(const std::string& text, const char* part) {
  size_t count = 0;
  for (size_t at = text.find(part); at != std::string::npos; at = text.find(part, at + 1)) ++count;
  return count;
}

void test_cat_client_drops_refused_query() {
  const auto lastWas = [](const std::string& sent, const char* query) {
    return sent.size() >= 3 && sent.substr(sent.size() - 3) == query;
  };
  // FT refused every time: given up after the third refusal in a row.
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::Ftdx10);
  std::string sent;
  for (uint32_t t = 0; t <= 6000; t += 100) {
    sent += catStep(client, port, t, lastWas(sent, "FT;") ? "?;" : lastWas(sent, "TX;") ? "TX0;" : "FA014250000;");
  }
  TEST_ASSERT_EQUAL(CatRigClient::kMaxMisses, countOf(sent, "FT;"));

  // Refused twice, then answered ("?" also means "not now"): FT stays polled.
  FakeCatPort busyPort;
  CatRigClient busy = catClient(busyPort, CatModelId::Ftdx10);
  std::string asked;
  size_t answers = 0;
  for (uint32_t t = 0; t <= 20000; t += 100) {  // below the 30 s after which a dropped query is tried again
    std::string reply = lastWas(asked, "TX;") ? "TX0;" : "FA014250000;";
    if (lastWas(asked, "FT;")) reply = ++answers % 3 == 0 ? "FT0;" : "?;";
    asked += catStep(busy, busyPort, t, reply);
  }
  TEST_ASSERT_TRUE(countOf(asked, "FT;") > 2 * CatRigClient::kMaxMisses);
}

void test_cat_client_link_loss_and_auto_info() {
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::K3, true);
  TEST_ASSERT_EQUAL_STRING("FA;", catStep(client, port, 0).c_str());
  // First answer: auto information is switched on; polling slows to 1 s.
  TEST_ASSERT_EQUAL_STRING("AI1;", catStep(client, port, 100, "FA00014074000;").c_str());
  TEST_ASSERT_EQUAL_STRING("", catStep(client, port, 500).c_str());
  TEST_ASSERT_EQUAL_STRING("IF;", catStep(client, port, 1000).c_str());
  // Unsolicited IF (K3 auto info): transmit.
  catStep(client, port, 1100, "IF00014074000     +000000 0012000001 ;");
  TEST_ASSERT_TRUE(client.state().transmitting);
  // Silence for more than 3 s: link lost, values cleared.
  catStep(client, port, 4200);
  TEST_ASSERT_TRUE(client.state().link == RadioLink::Connecting);
  TEST_ASSERT_FALSE(client.state().slices[0].hasFrequency);
  TEST_ASSERT_FALSE(client.state().transmitting);
}

void test_cat_client_ts990_bands() {
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::Ts990s);
  std::string sent;
  const char* replies[] = {"FA00014074000;", "FB00007074000;", "OM02;", "OM13;", "TB1;", "CB0;", "AN00300;"};
  for (uint32_t i = 0; i < 8; ++i) sent += catStep(client, port, i * 100, i > 0 ? replies[i - 1] : "");
  TEST_ASSERT_EQUAL_STRING("FA;FB;OM0;OM1;TB;CB;AN0;FA;", sent.c_str());
  const RadioState& s = client.state();
  TEST_ASSERT_EQUAL_STRING("USB", s.slices[0].mode.c_str());
  TEST_ASSERT_EQUAL_STRING("CW", s.slices[1].mode.c_str());
  TEST_ASSERT_TRUE(s.slices[1].tx);
  TEST_ASSERT_EQUAL_STRING("ANT3", s.slices[0].rxAntenna.c_str());
  TEST_ASSERT_FALSE(s.transmitting);  // TS-990S: transmit state is not read
}

// The emulator's answers read back by the client give the same values (one model per family).
void test_cat_rig_emulator_round_trip() {
  for (CatModelId id : {CatModelId::Ftdx10, CatModelId::Ts590sg, CatModelId::K4}) {
    CatRigEmulator rig;
    rig.setModel(id);
    rig.setFrequency(14074000);
    TEST_ASSERT_TRUE(rig.setMode("USB"));
    char out[CatRigEmulator::kMaxReply];
    const size_t n = rig.answer("IF", out, sizeof(out));
    const size_t expected = id == CatModelId::Ftdx10 ? 28 : 38;
    TEST_ASSERT_EQUAL_size_t(expected, n);
    FakeCatPort port;
    CatRigClient client = catClient(port, id);
    catStep(client, port, 0);
    catStep(client, port, 50, std::string(out, n));
    TEST_ASSERT_EQUAL_UINT32(14074000, client.state().slices[0].frequencyHz);
    TEST_ASSERT_EQUAL_STRING("USB", client.state().slices[0].mode.c_str());
    TEST_ASSERT_FALSE(client.state().transmitting);
  }
}

void test_cat_rig_emulator() {
  CatRigEmulator rig;  // default: Yaesu FTDX10
  char out[CatRigEmulator::kMaxReply];
  TEST_ASSERT_EQUAL_size_t(0, rig.announce(out, sizeof(out)));
  TEST_ASSERT_EQUAL_size_t(2, rig.answer("FA", out, sizeof(out)));
  TEST_ASSERT_EQUAL_STRING("?;", out);
  rig.setFrequency(14074000);
  TEST_ASSERT_TRUE(rig.setMode("DIGU"));
  rig.announce(out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("FA014074000;MD0C;", out);
  rig.answer("FB", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("FB014074000;", out);
  rig.answer("TX", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("TX0;", out);
  rig.answer("ID", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("?;", out);
  TEST_ASSERT_EQUAL_size_t(0, rig.answer("FA014000000", out, sizeof(out)));  // set command: no reply
  TEST_ASSERT_FALSE(rig.setMode("SAM"));
  rig.announce(out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("FA014074000;", out);
  rig.setModel(CatModelId::Ts990s);
  rig.setMode("CW");
  rig.announce(out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("FA00014074000;OM03;", out);
  rig.setModel(CatModelId::K3);
  rig.setMode("LSB");
  rig.answer("MD", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("MD1;", out);
  rig.answer("TQ", out, sizeof(out));
  TEST_ASSERT_EQUAL_STRING("TQ0;", out);
}

// Antenna answers as the command references give them, read back by the client's parser.
void test_cat_antenna_formats() {
  char out[16];
  const struct {
    CatModelId model;
    uint8_t index;
    const char* text;
  } cases[] = {
      {CatModelId::Ts480, 1, "AN2;"},      {CatModelId::K3, 0, "AN1;"},         {CatModelId::Ts590sg, 0, "AN000;"},
      {CatModelId::Ts590s, 1, "AN100;"},   {CatModelId::Ts890s, 1, "AN2000;"},  {CatModelId::Ts990s, 3, "AN00400;"},
      {CatModelId::Ftdx101d, 2, "AN030;"},
  };
  for (const auto& c : cases) {
    const CatModel& model = catModel(c.model);
    const size_t n = cat::formatAntenna(out, sizeof(out), model, c.index);
    TEST_ASSERT_EQUAL_STRING_MESSAGE(c.text, std::string(out, n).c_str(), model.key);
    TEST_ASSERT_EQUAL_INT8_MESSAGE(c.index, cat::parseAntenna(model, std::string(out, n - 1)), model.key);
  }
  TEST_ASSERT_EQUAL(0, cat::formatAntenna(out, sizeof(out), catModel(CatModelId::Ftdx10), 0));  // no AN on FTDX10
  TEST_ASSERT_EQUAL(0, cat::formatAntenna(out, sizeof(out), catModel(CatModelId::Ts590sg), 2));  // ANT1/ANT2 only
  TEST_ASSERT_EQUAL_INT8(-1, cat::parseAntenna(catModel(CatModelId::Ts590sg), "AN200"));
  TEST_ASSERT_EQUAL_INT8(-1, cat::parseAntenna(catModel(CatModelId::Ts990s), "AN01300"));  // sub band
  TEST_ASSERT_EQUAL_INT8(-1, cat::parseAntenna(catModel(CatModelId::Ts480), "AN0"));
}

// IF carries transmit at [28] and the mode at [29] on Kenwood and Elecraft.
void test_cat_info_transmit() {
  char out[48];
  for (CatModelId id : {CatModelId::Ts480, CatModelId::K4}) {
    const size_t n = cat::formatInfo(out, sizeof(out), catModel(id), 7074000, '2', true);
    TEST_ASSERT_EQUAL(38, n);
    TEST_ASSERT_EQUAL_CHAR('1', out[28]);
    TEST_ASSERT_EQUAL_CHAR('2', out[29]);
    TEST_ASSERT_EQUAL_CHAR('0', out[30]);
    TEST_ASSERT_EQUAL_CHAR('0', out[32]);
  }
  TEST_ASSERT_EQUAL(28, cat::formatInfo(out, sizeof(out), catModel(CatModelId::Ftdx10), 7074000, '2', true));
}

// Clock of the simulated lines (sim/SimLine), in microseconds.
uint32_t simUs = 0;
uint32_t simClock() { return simUs; }
constexpr uint32_t kSimBaud = 9600;
constexpr uint8_t kSimStopBits = 2;

// Runs client and virtual rig against each other until nowMs.
void runCat(CatRigClient& client, VirtualCatRig& rig, uint32_t& nowMs, uint32_t untilMs) {
  for (; nowMs <= untilMs; nowMs += 5) {
    simUs = nowMs * 1000;
    client.loop(nowMs);
  }
}

// Every model profile: the client reads what the simulated rig of the same model reports.
void test_virtual_cat_rig_all_models() {
  for (size_t i = 0; i < catModelCount(); ++i) {
    const CatModel& model = catModelAt(i);
    CatModelId id = model.id;
    VirtualCatRig rig(id, kSimBaud, kSimStopBits, simClock);
    rig.antenna = model.antennas > 1 ? 1 : 0;
    CatRigClient client;
    CatLinkConfig config;
    config.model = id;
    config.pollIntervalMs = 50;
    client.configure(config, 0);
    client.setPort(&rig, 0);
    uint32_t now = 0;
    runCat(client, rig, now, 2000);
    const RadioState& s = client.state();
    TEST_ASSERT_TRUE_MESSAGE(s.connected(), model.key);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(14074000, s.slices[0].frequencyHz, model.key);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(7074000, s.slices[1].frequencyHz, model.key);
    TEST_ASSERT_EQUAL_STRING_MESSAGE("USB", s.slices[0].mode.c_str(), model.key);
    TEST_ASSERT_TRUE_MESSAGE(s.slices[0].tx, model.key);
    if (model.antennas > 1) TEST_ASSERT_EQUAL_STRING_MESSAGE("ANT2", s.slices[0].rxAntenna.c_str(), model.key);

    rig.transmitting = true;
    rig.a.hz = 14075000;
    runCat(client, rig, now, 4000);
    TEST_ASSERT_EQUAL_MESSAGE(model.readsTransmit, client.state().transmitting, model.key);

    rig.transmitting = false;
    rig.a.mode = "CW";  // Yaesu: CW-U, Elecraft/Kenwood: CW
    runCat(client, rig, now, 6000);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(14075000, client.state().slices[0].frequencyHz, model.key);
    const char* cw = model.family == CatFamily::Yaesu && model.modes != CatModeTable::YaesuFt891 ? "CW-U" : "CW";
    TEST_ASSERT_EQUAL_STRING_MESSAGE(cw, client.state().slices[0].mode.c_str(), model.key);

    rig.silent = true;
    runCat(client, rig, now, 6000 + CatRigClient::kSilenceTimeoutMs + 500);
    TEST_ASSERT_FALSE_MESSAGE(client.state().connected(), model.key);
  }
}

// With auto information on, the rig reports a change at once (IF on Kenwood/Elecraft, FA + mode on Yaesu).
void test_virtual_cat_rig_auto_info() {
  for (CatModelId id : {CatModelId::Ts590sg, CatModelId::Ftdx10, CatModelId::K3}) {
    VirtualCatRig rig(id, kSimBaud, kSimStopBits, simClock);
    const uint8_t on[] = {'A', 'I', '1', ';'};
    rig.write(on, sizeof(on));
    TEST_ASSERT_TRUE(rig.autoInfo());
    rig.a.hz = 21074000;
    rig.announce();
    uint8_t buffer[64];
    TEST_ASSERT_EQUAL(0, rig.read(buffer, sizeof(buffer)));  // the bytes are still on the line
    simUs += 200000;
    const std::string sent(reinterpret_cast<char*>(buffer), rig.read(buffer, sizeof(buffer)));
    TEST_ASSERT_TRUE_MESSAGE(sent.find("21074000") != std::string::npos, sent.c_str());
    const uint8_t off[] = {'A', 'I', '0', ';'};
    rig.write(off, sizeof(off));
    rig.announce();
    simUs += 200000;
    TEST_ASSERT_EQUAL(0, rig.read(buffer, sizeof(buffer)));
  }
}

// Real client against the simulated Icom rig, with real line times. Counts the frequency changes the client reports.
struct CivBench {
  CivModelId model;
  uint8_t address = 0x98;
  uint32_t baud;
  VirtualIcomRig rig;
  CivRigClient client;
  uint32_t now = 0;

  CivBench(CivModelId id, uint32_t lineBaud, uint16_t pollMs, SimFault fault)
      : model(id), baud(lineBaud), rig(model, address, baud, simClock) {
    simUs = 0;
    rig.reset();
    rig.setFault(fault);
    const CivModel& m = civModel(id);
    CivLinkConfig config;
    config.rigAddress = address;
    config.pollIntervalMs = pollMs;
    config.mainSub = m.mainSub;
    config.antennas = m.antennas;
    client.configure(config, 0);
    client.setPort(&rig, 0);
  }
  template <typename Check>
  void run(uint32_t ms, Check check) {
    for (const uint32_t end = now + ms; now < end; now += 5) {
      simUs = now * 1000;
      rig.loop(now);
      client.loop(now);
      check();
    }
  }
  void run(uint32_t ms) {
    run(ms, [] {});
  }
};

// Bytes take their time, the own bytes come back, and an overlapping frame destroys both.
void test_sim_line_timing() {
  const uint32_t baud = 9600;
  SimLine line(true, baud, nullptr, simClock);
  simUs = 0;
  line.reset();
  uint8_t request[] = {0xFE, 0xFE, 0x94, 0xE0, 0x03, 0xFD};
  uint8_t in[64];
  TEST_ASSERT_EQUAL(1041, line.byteTimeUs());
  TEST_ASSERT_EQUAL(sizeof(request), line.hostWrite(request, sizeof(request)));
  const uint8_t reply[] = {0xFE, 0xFE, 0xE0, 0x94, 0xFB, 0xFD};
  line.deviceWrite(reply, sizeof(reply));
  TEST_ASSERT_EQUAL(0, line.hostRead(in, sizeof(in)));
  simUs = 3 * 1041;
  TEST_ASSERT_EQUAL(3, line.hostRead(in, sizeof(in)));  // half of the echo
  simUs = 6 * 1041 + SimLine::kReplyDelayUs;
  TEST_ASSERT_EQUAL(3, line.hostRead(in, sizeof(in)));  // the rest, the answer has not started
  simUs += 2 * 1041;
  TEST_ASSERT_EQUAL(2, line.hostRead(in, sizeof(in)));
  // The firmware talks into the answer: both are destroyed, the device jams and repeats.
  uint8_t again[] = {0xFE, 0xFE, 0x94, 0xE0, 0x04, 0xFD};
  line.hostWrite(again, sizeof(again));
  TEST_ASSERT_EQUAL(1, line.stats().collisions);
  TEST_ASSERT_EQUAL_HEX8(0x94 & 0xFB, again[2]);
  simUs += 100000;
  const size_t n = line.hostRead(in, sizeof(in));
  TEST_ASSERT_EQUAL(6 + 5 + 6, n);
  TEST_ASSERT_EQUAL_HEX8(0xFC, in[6]);
  TEST_ASSERT_EQUAL_MEMORY(reply, in + n - sizeof(reply), sizeof(reply));
  // Nobody reads for a long time: what does not fit the receive buffer is lost.
  for (int i = 0; i < 60; ++i) {
    line.deviceWrite(reply, sizeof(reply));
    simUs += 20000;
  }
  line.hostRead(in, 1);
  TEST_ASSERT_EQUAL(60 * 6 - SimLine::kRxBuffer, line.stats().overruns);
}

// Every CI-V model at the slowest and a usual baud rate, also with the shortest poll interval: everything is read.
void test_sim_civ_all_models_and_speeds() {
  for (size_t i = 0; i < civModelCount(); ++i) {
    const CivModel& m = civModelAt(i);
    for (const uint32_t baud : {4800u, 19200u}) {
      for (const uint16_t poll : {50, 200}) {
        for (const SimFault fault : {SimFault::None, SimFault::NoEcho, SimFault::SlowRig}) {
          CivBench bench(m.id, baud, poll, fault);
          bench.rig.antenna = m.antennas > 1 ? 1 : 0;
          bench.rig.transmitting = true;
          bench.run(8000);
          char what[80];
          snprintf(what, sizeof(what), "%s %u Bd poll %u fault %d", m.key, static_cast<unsigned>(baud), poll,
                   static_cast<int>(fault));
          const RadioState& s = bench.client.state();
          TEST_ASSERT_TRUE_MESSAGE(s.connected(), what);
          TEST_ASSERT_EQUAL_UINT32_MESSAGE(14074000, s.slices[0].frequencyHz, what);
          TEST_ASSERT_TRUE_MESSAGE(s.transmitting, what);
          if (m.mainSub) TEST_ASSERT_EQUAL_UINT32_MESSAGE(7074000, s.slices[1].frequencyHz, what);
          if (m.antennas > 1) TEST_ASSERT_EQUAL_STRING_MESSAGE("ANT2", s.slices[0].rxAntenna.c_str(), what);
          TEST_ASSERT_EQUAL_MESSAGE(0, bench.rig.lineStats().collisions, what);
        }
      }
    }
  }
}

// An hour of dial turning with collisions: the PTT state must stay readable (hotswitch protect depends on it).
void test_sim_civ_busy_bus_keeps_ptt() {
  for (const uint32_t baud : {4800u, 19200u}) {
    CivBench bench(CivModelId::Ic7610, baud, 200, SimFault::Busy);
    bench.run(3600000);
    TEST_ASSERT_TRUE(bench.rig.lineStats().collisions > 100);
    TEST_ASSERT_TRUE(bench.client.state().connected());
    bench.rig.transmitting = true;
    bench.run(5000);
    TEST_ASSERT_TRUE(bench.client.state().transmitting);
    TEST_ASSERT_EQUAL_UINT32(7074000, bench.client.state().slices[1].frequencyHz);
    TEST_ASSERT_EQUAL_STRING("ANT1", bench.client.state().slices[0].rxAntenna.c_str());
  }
}

// CI-V has no checksum: a damaged digit is a valid wrong frequency. A deviation of 1 kHz or more must be gone within
// the debounce time of the rules (kRuleDebounceMs in main.cpp: 500 ms).
void test_sim_civ_noise() {
  CivBench bench(CivModelId::Ic7610, 19200, 200, SimFault::Noise);
  uint32_t wrongSince = 0, longest = 0;
  bench.run(3600000, [&] {
    const SliceState& main = bench.client.state().slices[0];
    const bool wrong = main.open && (main.frequencyHz >= 14075000 || main.frequencyHz <= 14073000);
    if (!wrong) wrongSince = 0;
    else if (wrongSince == 0) wrongSince = bench.now;
    else if (bench.now - wrongSince > longest) longest = bench.now - wrongSince;
  });
  char what[60];
  snprintf(what, sizeof(what), "wrong frequency for %u ms", static_cast<unsigned>(longest));
  TEST_ASSERT_TRUE_MESSAGE(bench.rig.lineStats().damaged > 1000, "no noise");
  TEST_ASSERT_TRUE_MESSAGE(longest < 500, what);
  bench.rig.transmitting = true;
  bench.run(5000);
  TEST_ASSERT_TRUE(bench.client.state().transmitting);
}

// Settings that do not fit and a rig that is off: never connected, never a frequency.
void test_sim_civ_wrong_settings() {
  for (const SimFault fault : {SimFault::WrongBaud, SimFault::WrongAddress, SimFault::Standby}) {
    CivBench bench(CivModelId::Ic7300, 19200, 200, fault);
    bench.run(600000, [&] { TEST_ASSERT_FALSE(bench.client.state().connected()); });
    bench.rig.setFault(SimFault::None);  // put right: connects without a restart
    bench.run(5000);
    TEST_ASSERT_TRUE(bench.client.state().connected());
  }
}

// An older rig refuses the optional queries: Main works, the rest stays empty.
void test_sim_civ_limited_rig() {
  CivBench bench(CivModelId::Ic7800, 19200, 200, SimFault::Limited);
  bench.run(120000);
  const RadioState& s = bench.client.state();
  TEST_ASSERT_TRUE(s.connected());
  TEST_ASSERT_EQUAL_UINT32(14074000, s.slices[0].frequencyHz);
  TEST_ASSERT_FALSE(s.slices[1].open);
  TEST_ASSERT_TRUE(s.slices[0].rxAntenna.empty());
}

// The CAT rigs at the slowest rate, with every line fault that leaves them usable.
void test_sim_cat_speeds_and_faults() {
  for (size_t i = 0; i < catModelCount(); ++i) {
    const CatModel& m = catModelAt(i);
    for (const uint16_t poll : {50, 200}) {
      for (const SimFault fault : {SimFault::None, SimFault::SlowRig, SimFault::Busy, SimFault::Noise}) {
        const CatModelId id = m.id;
        const uint32_t baud = 4800;
        VirtualCatRig rig(id, baud, m.stopBits, simClock);
        simUs = 0;
        rig.reset();
        rig.setFault(fault);
        rig.antenna = m.antennas > 1 ? 1 : 0;
        CatRigClient client;
        CatLinkConfig config;
        config.model = id;
        config.pollIntervalMs = poll;
        client.configure(config, 0);
        client.setPort(&rig, 0);
        uint32_t now = 0;
        runCat(client, rig, now, 600000);
        rig.transmitting = m.readsTransmit;
        rig.setFault(fault == SimFault::Noise ? SimFault::None : fault);  // values are checked on a clean line
        runCat(client, rig, now, 610000);
        char what[80];
        snprintf(what, sizeof(what), "%s poll %u fault %d", m.key, poll, static_cast<int>(fault));
        const RadioState& s = client.state();
        TEST_ASSERT_TRUE_MESSAGE(s.connected(), what);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(14074000, s.slices[0].frequencyHz, what);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(7074000, s.slices[1].frequencyHz, what);
        TEST_ASSERT_EQUAL_STRING_MESSAGE("USB", s.slices[0].mode.c_str(), what);
        TEST_ASSERT_EQUAL_MESSAGE(m.readsTransmit, s.transmitting, what);
        if (m.antennas > 1) TEST_ASSERT_EQUAL_STRING_MESSAGE("ANT2", s.slices[0].rxAntenna.c_str(), what);
      }
    }
  }
}

// CI-V bridge and simulated PA: listening and polling, a wrong setting shows as lost communication.
void test_sim_civ_pa() {
  const uint8_t address = 0x94;
  const uint32_t baud = 4800;
  VirtualPa pa(address, baud, simClock);
  CivBridgeEngine bridge;
  bridge.setPort(&pa);
  RigValue value;
  value.hasFrequency = true;
  value.hz = 14074000;
  strcpy(value.mode, "USB");
  uint32_t now = 0;
  const auto run = [&](uint32_t ms) {
    for (const uint32_t end = now + ms; now < end; now += 5) {
      simUs = now * 1000;
      pa.loop(now);
      bridge.run(value, address, 1000, now);
    }
  };
  simUs = 0;
  pa.reset();
  TEST_ASSERT_TRUE(pa.communicationLost());
  run(600000);
  TEST_ASSERT_FALSE(pa.communicationLost());
  TEST_ASSERT_EQUAL_UINT32(14074000, pa.frequencyHz());
  TEST_ASSERT_EQUAL_STRING("USB", pa.mode());
  TEST_ASSERT_TRUE_MESSAGE(pa.pollsAnswered() * 10 >= pa.pollsSent() * 9, "polls stay unanswered");
  for (const SimFault fault : {SimFault::WrongBaud, SimFault::WrongAddress, SimFault::Standby}) {
    pa.setFault(fault);
    run(20000);
    TEST_ASSERT_TRUE(pa.communicationLost());
    pa.setFault(SimFault::None);
    value.hz += 1000;
    run(5000);
    TEST_ASSERT_FALSE(pa.communicationLost());
    TEST_ASSERT_EQUAL_UINT32(value.hz, pa.frequencyHz());
  }
}

void test_fixed_string() {
  FixedString<8> text;
  TEST_ASSERT_TRUE(text.empty());
  text = "ANT1,ANT2";  // 9 characters: cut at 8
  TEST_ASSERT_EQUAL_STRING("ANT1,ANT", text.c_str());
  TEST_ASSERT_EQUAL(8, text.size());
  text = std::string_view("XVTA");
  TEST_ASSERT_TRUE(text == "XVTA");
  FixedString<8> copy = text;
  TEST_ASSERT_TRUE(copy == text);
  copy.clear();
  TEST_ASSERT_TRUE(copy != text);
  TEST_ASSERT_EQUAL_STRING("", copy.c_str());
  text = static_cast<const char*>(nullptr);
  TEST_ASSERT_TRUE(text.empty());
}

void test_bridge_schedule() {
  BridgeSchedule schedule;
  TEST_ASSERT_TRUE(schedule.due(false, 0, 1000));  // nothing sent yet
  TEST_ASSERT_FALSE(schedule.due(false, 500, 1000));
  TEST_ASSERT_TRUE(schedule.due(true, 600, 1000));  // change: at once
  TEST_ASSERT_FALSE(schedule.due(false, 1500, 1000));
  TEST_ASSERT_TRUE(schedule.due(false, 1600, 1000));  // interval since the last send
  schedule.reset();
  TEST_ASSERT_TRUE(schedule.due(false, 1700, 1000));
}

RigValue rigValue(uint32_t hz, const char* mode) {
  RigValue value{true, hz};
  value.setMode(mode);
  return value;
}

void test_civ_bridge_engine() {
  FakeCivPort port;
  CivBridgeEngine engine;
  engine.run(rigValue(14074000, "USB"), 0x94, 1000, 0);  // no port: nothing
  TEST_ASSERT_EQUAL(0, engine.framesSent());
  engine.setPort(&port);
  engine.run(rigValue(14074000, "DIGU"), 0x94, 1000, 0);
  TEST_ASSERT_EQUAL(1, engine.framesSent());  // transceive 00 + 01 in one write
  TEST_ASSERT_TRUE(engine.rig().modeKnown());
  TEST_ASSERT_EQUAL_UINT8(0x01, engine.rig().mode());  // DIGU -> USB
  engine.run(rigValue(14074000, "DIGU"), 0x94, 1000, 500);
  TEST_ASSERT_EQUAL(1, engine.framesSent());
  engine.run(rigValue(14074000, "DIGU"), 0x94, 1000, 1000);
  TEST_ASSERT_EQUAL(2, engine.framesSent());
  engine.run(rigValue(7074000, "LSB"), 0x94, 1000, 1100);
  TEST_ASSERT_EQUAL(3, engine.framesSent());
  // A PA polls the frequency: answered and counted.
  port.receive({0xFE, 0xFE, 0x94, 0xE1, 0x03, 0xFD});
  engine.run(rigValue(7074000, "LSB"), 0x94, 1000, 1200);
  TEST_ASSERT_EQUAL(1, engine.pollsAnswered());
  // URL command until the source changes.
  engine.command(rigValue(21074000, "USB"), rigValue(7074000, "LSB"));
  engine.run(rigValue(7074000, "LSB"), 0x94, 1000, 1300);
  TEST_ASSERT_EQUAL_UINT32(21074000, engine.rig().frequencyHz());
  TEST_ASSERT_TRUE(engine.commandActive());
  engine.run(rigValue(7075000, "LSB"), 0x94, 1000, 1400);
  TEST_ASSERT_EQUAL_UINT32(7075000, engine.rig().frequencyHz());
  TEST_ASSERT_FALSE(engine.commandActive());
  // Stopped: nothing reported; the next run announces at once.
  engine.stop();
  TEST_ASSERT_FALSE(engine.rig().hasFrequency());
  const uint32_t sent = engine.framesSent();
  engine.run(rigValue(7075000, "LSB"), 0x94, 1000, 1450);
  TEST_ASSERT_EQUAL(sent + 1, engine.framesSent());
  // No TX slice: nothing announced.
  engine.run(RigValue{}, 0x94, 1000, 5000);
  TEST_ASSERT_EQUAL(sent + 1, engine.framesSent());
}

void test_cat_bridge_engine() {
  FakeCatPort port;
  CatBridgeEngine engine;
  engine.setPort(&port);
  engine.run(rigValue(14074000, "DIGU"), CatModelId::Ftdx10, 1000, 0);
  TEST_ASSERT_EQUAL_STRING("FA014074000;MD0C;", port.take().c_str());  // DIGU -> DATA-U (C)
  engine.run(rigValue(14074000, "DIGU"), CatModelId::Ftdx10, 1000, 999);
  TEST_ASSERT_EQUAL_STRING("", port.take().c_str());
  engine.run(rigValue(14074000, "DIGU"), CatModelId::Ftdx10, 1000, 1000);
  TEST_ASSERT_EQUAL_STRING("FA014074000;MD0C;", port.take().c_str());
  // Reads are answered and counted; an unknown read gets "?;" and is not counted.
  port.toRead = "FA;ZZ;";
  engine.run(rigValue(14074000, "DIGU"), CatModelId::Ftdx10, 1000, 1100);
  TEST_ASSERT_EQUAL_STRING("FA014074000;?;", port.take().c_str());
  TEST_ASSERT_EQUAL(1, engine.pollsAnswered());
  // Another model changes the format at once.
  engine.run(rigValue(14074000, "RTTY"), CatModelId::Ts590sg, 1000, 1200);
  TEST_ASSERT_EQUAL_STRING("FA00014074000;MD6;", port.take().c_str());  // RTTY -> FSK (6)
  // URL command until the source changes; stop drops it.
  engine.command(rigValue(7100000, "CW"), rigValue(14074000, "RTTY"));
  engine.run(rigValue(14074000, "RTTY"), CatModelId::Ts590sg, 1000, 1300);
  TEST_ASSERT_EQUAL_STRING("FA00007100000;MD3;", port.take().c_str());
  engine.stop();
  TEST_ASSERT_FALSE(engine.commandActive());
  TEST_ASSERT_FALSE(engine.rig().hasFrequency());
}

// ---- UDP beacon (core/UdpBeacon) ----
static RadioState beaconState() {
  RadioState state;
  state.link = RadioLink::Connected;
  state.slices[0].open = true;
  state.slices[0].letter = 'A';
  state.slices[0].hasFrequency = true;
  state.slices[0].frequencyHz = 14074000;
  state.slices[0].mode = "USB";
  state.slices[0].rxAntenna = "ANT1";
  state.slices[0].txAntenna = "ANT1";
  return state;
}

void test_beacon_fingerprint() {
  BeaconFields base;
  const RadioState state = beaconState();
  const uint32_t fp = beaconFingerprint(state, 4, base, "flex118");
  RadioState other = state;
  other.slices[0].frequencyHz = 14075000;
  TEST_ASSERT_NOT_EQUAL(fp, beaconFingerprint(other, 4, base, "flex118"));
  other = state;
  other.slices[0].mode = "CW";
  TEST_ASSERT_NOT_EQUAL(fp, beaconFingerprint(other, 4, base, "flex118"));
  TEST_ASSERT_NOT_EQUAL(fp, beaconFingerprint(state, 4, base, "flex119"));
  // Fields that are not selected do not count.
  other = state;
  other.slices[0].rxAntenna = "ANT2";
  other.slices[0].tx = true;
  other.transmitting = true;
  TEST_ASSERT_EQUAL_UINT32(fp, beaconFingerprint(other, 4, base, "flex118"));
  BeaconFields antennas;
  antennas.antennas = true;
  TEST_ASSERT_NOT_EQUAL(beaconFingerprint(state, 4, antennas, "flex118"), beaconFingerprint(other, 4, antennas, "flex118"));
  // tx counts with fields.tx, PTT only with pttIsChange.
  BeaconFields tx;
  tx.tx = true;
  RadioState ptt = state;
  ptt.transmitting = true;
  TEST_ASSERT_EQUAL_UINT32(beaconFingerprint(state, 4, tx, "flex118"), beaconFingerprint(ptt, 4, tx, "flex118"));
  BeaconFields pttChange;
  pttChange.pttIsChange = true;
  TEST_ASSERT_NOT_EQUAL(beaconFingerprint(state, 4, pttChange, "flex118"), beaconFingerprint(ptt, 4, pttChange, "flex118"));
  // Slices beyond the source's block and slices of a disconnected radio do not count.
  other = state;
  other.slices[1] = state.slices[0];
  TEST_ASSERT_EQUAL_UINT32(beaconFingerprint(state, 1, base, "x"), beaconFingerprint(other, 1, base, "x"));
  other = state;
  other.link = RadioLink::Disconnected;
  TEST_ASSERT_EQUAL_UINT32(beaconFingerprint(RadioState(), 4, base, "x"), beaconFingerprint(other, 4, base, "x"));
}

void test_beacon_source_tag() {
  TEST_ASSERT_EQUAL_STRING("flex118", beaconSourceTag(SourceId::Flex, 118).c_str());
  TEST_ASSERT_EQUAL_STRING("civ159", beaconSourceTag(SourceId::Civ, 159).c_str());
  TEST_ASSERT_EQUAL_STRING("ser159", beaconSourceTag(SourceId::Cat, 159).c_str());
  TEST_ASSERT_EQUAL_STRING("log159", beaconSourceTag(SourceId::Logger, 159).c_str());
  TEST_ASSERT_EQUAL_STRING("flex", beaconSourceTag(SourceId::Flex, 0).c_str());
  TEST_ASSERT_EQUAL_UINT8(118, lastIpv4Octet("192.168.0.118"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet(""));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("radio.local"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("192.168.0.300"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("192.168.0.1x"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet(nullptr));
  TEST_ASSERT_EQUAL_UINT8(1, lastIpv4Octet("10.0.0.1"));
  TEST_ASSERT_EQUAL_UINT8(255, lastIpv4Octet("255.255.255.255"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("1.2.3"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("1.2.3.4.5"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("1..3.4"));
  TEST_ASSERT_EQUAL_UINT8(0, lastIpv4Octet("1.2.3.0004"));
}

void test_beacon_scheduler() {
  BeaconScheduler s;
  const uint32_t cool = 2000, beat = 60000;
  TEST_ASSERT_FALSE(s.due(false, 1, 0, cool, beat));
  // Switching on counts as a change: sent after the cool-down.
  TEST_ASSERT_FALSE(s.due(true, 1, 1000, cool, beat));
  TEST_ASSERT_FALSE(s.due(true, 1, 2999, cool, beat));
  TEST_ASSERT_TRUE(s.due(true, 1, 3000, cool, beat));
  s.sent(1, 3000);
  TEST_ASSERT_FALSE(s.due(true, 1, 3001, cool, beat));
  // Every change restarts the wait (turning the VFO).
  TEST_ASSERT_FALSE(s.due(true, 2, 10000, cool, beat));
  TEST_ASSERT_FALSE(s.due(true, 3, 11500, cool, beat));
  TEST_ASSERT_FALSE(s.due(true, 3, 13499, cool, beat));
  TEST_ASSERT_TRUE(s.due(true, 3, 13500, cool, beat));
  // Not marked as sent (send failed): still due.
  TEST_ASSERT_TRUE(s.due(true, 3, 13600, cool, beat));
  s.sent(3, 13600);
  // Back to the sent value within the cool-down: nothing to send.
  TEST_ASSERT_FALSE(s.due(true, 4, 20000, cool, beat));
  TEST_ASSERT_FALSE(s.due(true, 3, 21000, cool, beat));
  TEST_ASSERT_FALSE(s.due(true, 3, 30000, cool, beat));
  // Heartbeat: heartbeatMs after the last packet without a change.
  TEST_ASSERT_FALSE(s.due(true, 3, 73599, cool, beat));
  TEST_ASSERT_TRUE(s.due(true, 3, 73600, cool, beat));
  s.sent(3, 73600);
  TEST_ASSERT_FALSE(s.due(true, 3, 80000, cool, beat));
  // Off and on again: a change, sent after the cool-down.
  TEST_ASSERT_FALSE(s.due(false, 3, 81000, cool, beat));
  TEST_ASSERT_FALSE(s.due(true, 3, 82000, cool, beat));
  TEST_ASSERT_TRUE(s.due(true, 3, 84000, cool, beat));
  // Cool-down 0: due on the next call.
  BeaconScheduler zero;
  TEST_ASSERT_TRUE(zero.due(true, 5, 100, 0, beat));
  // Status changes faster than the cool-down: the heartbeat still sends.
  BeaconScheduler busy;
  uint32_t t = 0, fp = 10;
  for (; t < beat; t += 500) TEST_ASSERT_FALSE(busy.due(true, fp++, t, cool, beat));
  TEST_ASSERT_TRUE(busy.due(true, fp, beat, cool, beat));
  busy.sent(fp, beat);
  TEST_ASSERT_FALSE(busy.due(true, ++fp, beat + 500, cool, beat));
  TEST_ASSERT_FALSE(busy.due(true, ++fp, 2 * beat - 1, cool, beat));
  TEST_ASSERT_TRUE(busy.due(true, ++fp, 2 * beat, cool, beat));
}

// --- Logger source (N1MM-format RadioInfo; packets from the N1MM, DXLog and OpsLog docs) ---

static const char* kN1mmRadioInfo =
    "<?xml version=\"1.0\" encoding=\"utf-8\"?>\r\n<RadioInfo>\r\n\t<app>N1MM</app>\r\n\t<StationName>CW-80m</StationName>"
    "\r\n\t<RadioNr>1</RadioNr>\r\n\t<Freq>352211</Freq>\r\n\t<TXFreq>352211</TXFreq>\r\n\t<Mode>CW</Mode>\r\n"
    "\t<mycall>W1ABC</mycall>\r\n\t<OpCall>W1ABC</OpCall>\r\n\t<IsRunning>False</IsRunning>\r\n\t<FocusEntry>204626</FocusEntry>"
    "\r\n\t<EntryWindowHwnd>275678</EntryWindowHwnd>\r\n\t<Antenna>8</Antenna>\r\n\t<Rotors></Rotors>\r\n"
    "\t<FocusRadioNr>1</FocusRadioNr>\r\n\t<IsStereo>False</IsStereo>\r\n\t<IsSplit>False</IsSplit>\r\n"
    "\t<ActiveRadioNr>1</ActiveRadioNr>\r\n\t<IsTransmitting>False</IsTransmitting>\r\n"
    "\t<FunctionKeyCaption></FunctionKeyCaption>\r\n\t<RadioName></RadioName>\r\n    <AuxAntSelected>-1</AuxAntSelected>\r\n"
    "    <AuxAntSelectedName></AuxAntSelectedName>\r\n    <IsConnected></IsConnected>\r\n</RadioInfo>";

static const char* kDxlogRadioInfo =
    "<?xml version = \"1.0\"?>\n<RadioInfo>\n    <app>DXLog</app>\n    <logger>DXLog v2.4.13</logger>\n"
    "    <Station>STN1</Station>\n    <RadioNr>1</RadioNr>\n    <Freq>704000</Freq>\n    <TXFreq>704000</TXFreq>\n"
    "    <InactiveFreq>702500</InactiveFreq>\n    <Mode>CW</Mode>\n    <OpCall>K1XM</OpCall>\n    <mycall>HQ9X</mycall>\n"
    "    <IsRunning>False</IsRunning>\n    <FocusEntry>591124</FocusEntry>\n    <Antenna>1</Antenna>\n    <Rotors>ABC</Rotors>\n"
    "    <FocusRadioNr>1</FocusRadioNr>\n    <IsStereo>False</IsStereo>\n    <IsSplit>False</IsSplit>\n"
    "    <ActiveRadioNr>1</ActiveRadioNr>\n    <Technique>SO2R</Technique>\n    <StationType>R1</StationType>\n"
    "    <IsTransmitting>False</IsTransmitting>\n    <IFFrequency>8215000</IFFrequency>\n</RadioInfo>";

// OpsLog: one line, no <app>.
static const char* kOpsLogRadioInfo =
    "<?xml version=\"1.0\" encoding=\"utf-8\"?><RadioInfo><StationName>F4BPO</StationName><RadioNr>1</RadioNr>"
    "<Freq>1402550</Freq><TXFreq>1402550</TXFreq><Mode>CW</Mode><OpCall>F4BPO</OpCall><IsRunning>True</IsRunning>"
    "<FocusEntry>0</FocusEntry><Antenna>0</Antenna><Rotors></Rotors><FocusRadioNr>1</FocusRadioNr>"
    "<IsStereo>False</IsStereo><ActiveRadioNr>1</ActiveRadioNr></RadioInfo>";

static std::string radioInfo(const std::string& station, int radio, int active, uint32_t tens, const char* running,
                             const char* role = nullptr) {
  std::string out = "<RadioInfo><app>N1MM</app><StationName>" + station + "</StationName><RadioNr>" +
                    std::to_string(radio) + "</RadioNr><Freq>" + std::to_string(tens) + "</Freq><TXFreq>" +
                    std::to_string(tens) + "</TXFreq><Mode>USB</Mode><IsRunning>" + running + "</IsRunning>";
  if (active > 0) out += "<ActiveRadioNr>" + std::to_string(active) + "</ActiveRadioNr>";
  if (role != nullptr) out += std::string("<StationType>") + role + "</StationType>";
  return out + "</RadioInfo>";
}

void test_logger_packet_parses_n1mm_dxlog_opslog() {
  LoggerRadioInfo info;
  TEST_ASSERT_TRUE(parseLoggerRadioInfo(kN1mmRadioInfo, info));
  TEST_ASSERT_EQUAL_STRING("N1MM", info.app.c_str());
  TEST_ASSERT_EQUAL_STRING("CW-80m", info.station.c_str());
  TEST_ASSERT_EQUAL(1, info.radioNr);
  TEST_ASSERT_EQUAL(1, info.activeRadioNr);
  TEST_ASSERT_TRUE(info.hasFrequency);
  TEST_ASSERT_EQUAL_UINT32(3522110, info.frequencyHz);
  TEST_ASSERT_EQUAL_STRING("CW", info.mode.c_str());
  TEST_ASSERT_TRUE(info.tags.run == RunState::SearchPounce);
  TEST_ASSERT_TRUE(info.tags.role.empty());
  TEST_ASSERT_EQUAL(8, info.antenna);

  TEST_ASSERT_TRUE(parseLoggerRadioInfo(kDxlogRadioInfo, info));
  TEST_ASSERT_EQUAL_STRING("DXLog", info.app.c_str());
  TEST_ASSERT_EQUAL_STRING("STN1", info.station.c_str());
  TEST_ASSERT_EQUAL_UINT32(7040000, info.frequencyHz);
  TEST_ASSERT_EQUAL_STRING("R1", info.tags.role.c_str());
  TEST_ASSERT_EQUAL(1, info.antenna);

  TEST_ASSERT_TRUE(parseLoggerRadioInfo(kOpsLogRadioInfo, info));
  TEST_ASSERT_TRUE(info.app.empty());
  TEST_ASSERT_EQUAL_STRING("F4BPO", info.station.c_str());
  TEST_ASSERT_EQUAL_UINT32(14025500, info.frequencyHz);
  TEST_ASSERT_TRUE(info.tags.run == RunState::Run);
  TEST_ASSERT_EQUAL(0, info.antenna);
}

void test_logger_packet_edge_cases() {
  LoggerRadioInfo info;
  // Not RadioInfo, incomplete, no RadioNr.
  TEST_ASSERT_FALSE(parseLoggerRadioInfo("<contactinfo><app>N1MM</app><RadioNr>1</RadioNr></contactinfo>", info));
  TEST_ASSERT_FALSE(parseLoggerRadioInfo("<RadioInfo><RadioNr>1</RadioNr>", info));
  TEST_ASSERT_FALSE(parseLoggerRadioInfo("<RadioInfo><Freq>352211</Freq></RadioInfo>", info));
  TEST_ASSERT_FALSE(parseLoggerRadioInfo("<RadioInfo><RadioNr>0</RadioNr></RadioInfo>", info));
  TEST_ASSERT_FALSE(parseLoggerRadioInfo("", info));
  // Empty Freq and TXFreq: no frequency; empty TXFreq falls back to Freq.
  TEST_ASSERT_TRUE(parseLoggerRadioInfo("<RadioInfo><RadioNr>2</RadioNr><Freq></Freq><TXFreq></TXFreq></RadioInfo>", info));
  TEST_ASSERT_FALSE(info.hasFrequency);
  TEST_ASSERT_EQUAL(2, info.radioNr);
  TEST_ASSERT_EQUAL(0, info.activeRadioNr);
  TEST_ASSERT_TRUE(parseLoggerRadioInfo("<RadioInfo><RadioNr>1</RadioNr><Freq>712345</Freq><TXFreq>0</TXFreq></RadioInfo>", info));
  TEST_ASSERT_EQUAL_UINT32(7123450, info.frequencyHz);
  // Booleans 1/0 and lower case, unknown text leaves Unknown; tags in other case.
  TEST_ASSERT_TRUE(parseLoggerRadioInfo("<RadioInfo><radionr>1</radionr><isrunning>1</isrunning></RadioInfo>", info));
  TEST_ASSERT_TRUE(info.tags.run == RunState::Run);
  TEST_ASSERT_TRUE(parseLoggerRadioInfo("<RadioInfo><RadioNr>1</RadioNr><IsRunning>0</IsRunning></RadioInfo>", info));
  TEST_ASSERT_TRUE(info.tags.run == RunState::SearchPounce);
  TEST_ASSERT_TRUE(parseLoggerRadioInfo("<RadioInfo><RadioNr>1</RadioNr><IsRunning>yes</IsRunning></RadioInfo>", info));
  TEST_ASSERT_TRUE(info.tags.run == RunState::Unknown);
  // Entities, too large values, antenna out of range.
  TEST_ASSERT_TRUE(parseLoggerRadioInfo(
      "<RadioInfo><StationName>A&amp;B</StationName><RadioNr>1</RadioNr><TXFreq>999999999</TXFreq>"
      "<Antenna>64</Antenna></RadioInfo>",
      info));
  TEST_ASSERT_EQUAL_STRING("A&B", info.station.c_str());
  TEST_ASSERT_FALSE(info.hasFrequency);
  TEST_ASSERT_EQUAL(-1, info.antenna);
  // Longer than kMaxLoggerPacket: dropped.
  std::string big = std::string("<RadioInfo><RadioNr>1</RadioNr>") + std::string(kMaxLoggerPacket, ' ') + "</RadioInfo>";
  TEST_ASSERT_FALSE(parseLoggerRadioInfo(big, info));
}

static LoggerRadioInfo parsed(const std::string& text) {
  LoggerRadioInfo info;
  TEST_ASSERT_TRUE(parseLoggerRadioInfo(text, info));
  return info;
}

void test_logger_stations_learn_and_channels() {
  const Ipv4 pcA = 0xC0A80105, pcB = 0xC0A80106, pcC = 0xC0A80107;
  LoggerStations stations;
  // Free slots learn the first two stations; a third is heard but refused.
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo("RUN-PC", 1, 1, 1402500, "True")), pcA, 1000) ==
                   LoggerStations::Result::Learned);
  TEST_ASSERT_EQUAL_STRING("RUN-PC", stations.slot(0).id.c_str());
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo("RUN-PC", 2, 1, 2102500, "False")), pcA, 1100) ==
                   LoggerStations::Result::Updated);
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo("MULT-PC", 1, 0, 702500, "False", "M")), pcB, 1200) ==
                   LoggerStations::Result::Learned);
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo("THIRD", 1, 1, 352500, "True")), pcC, 1300) ==
                   LoggerStations::Result::Ignored);
  TEST_ASSERT_EQUAL(3, stations.heardCount());
  TEST_ASSERT_TRUE(stations.heard(2).refused);
  TEST_ASSERT_EQUAL(-1, stations.heard(2).slot);

  RadioState state;
  stations.fill(state);
  // Slot 1: R1 14.025 run (TX), R2 21.025 S&P, TX = R1.
  TEST_ASSERT_TRUE(state.slices[0].open);
  TEST_ASSERT_EQUAL_UINT32(14025000, state.slices[0].frequencyHz);
  TEST_ASSERT_TRUE(state.slices[0].tx);
  TEST_ASSERT_TRUE(state.slices[0].tags.run == RunState::Run);
  TEST_ASSERT_EQUAL_UINT32(21025000, state.slices[1].frequencyHz);
  TEST_ASSERT_FALSE(state.slices[1].tx);
  TEST_ASSERT_EQUAL_UINT32(14025000, state.slices[2].frequencyHz);
  TEST_ASSERT_TRUE(state.slices[2].tx);
  // Slot 2: no ActiveRadioNr -> the reporting radio transmits; role M; radio 2 never seen.
  TEST_ASSERT_EQUAL_UINT32(7025000, state.slices[3].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("M", state.slices[3].tags.role.c_str());
  TEST_ASSERT_FALSE(state.slices[4].open);
  TEST_ASSERT_EQUAL_UINT32(7025000, state.slices[5].frequencyHz);

  // SO2R: ActiveRadioNr 2 moves the TX channel to radio 2.
  stations.onPacket(parsed(radioInfo("RUN-PC", 1, 2, 1402500, "True")), pcA, 2000);
  stations.fill(state);
  TEST_ASSERT_FALSE(state.slices[0].tx);
  TEST_ASSERT_TRUE(state.slices[1].tx);
  TEST_ASSERT_EQUAL_UINT32(21025000, state.slices[2].frequencyHz);

  // Same id from another address while the slot hears its own: refused; after 30 s silence it takes over.
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo("RUN-PC", 1, 1, 352500, "True")), pcC, 3000) ==
                   LoggerStations::Result::Ignored);
  TEST_ASSERT_EQUAL_UINT32(pcA, stations.slot(0).ip);
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo("RUN-PC", 1, 1, 352500, "True")), pcC,
                                     2000 + LoggerStations::kAddressTakeoverMs) == LoggerStations::Result::Updated);
  TEST_ASSERT_EQUAL_UINT32(pcC, stations.slot(0).ip);

  // A changed slot id starts empty; configure with the same id keeps the state.
  stations.configure(1, "MULT-PC");
  stations.fill(state);
  TEST_ASSERT_TRUE(state.slices[3].open);
  stations.configure(1, "OTHER");
  stations.fill(state);
  TEST_ASSERT_FALSE(state.slices[3].open);
  TEST_ASSERT_FALSE(state.slices[5].open);
}

void test_logger_stations_without_name_and_radio_numbers() {
  LoggerStations stations;
  stations.configure(0, "ip 10.0.0.9");
  stations.configure(1, "X");
  // No StationName: known by its address.
  TEST_ASSERT_TRUE(stations.onPacket(parsed("<RadioInfo><RadioNr>1</RadioNr><TXFreq>1402500</TXFreq></RadioInfo>"),
                                     0x0A000009, 10) == LoggerStations::Result::Updated);
  // RadioNr 3: station heard, no channel.
  TEST_ASSERT_TRUE(stations.onPacket(parsed("<RadioInfo><StationName>X</StationName><RadioNr>3</RadioNr></RadioInfo>"),
                                     0x0A000008, 20) == LoggerStations::Result::Updated);
  RadioState state;
  stations.fill(state);
  TEST_ASSERT_TRUE(state.slices[0].open);
  TEST_ASSERT_FALSE(state.slices[3].open);
  TEST_ASSERT_EQUAL_STRING("10.0.0.9", formatIpv4(0x0A000009).c_str());
}

void test_rules_with_run_and_role_conditions() {
  const size_t r1 = channelsOf(SourceId::Logger).first;
  const ChannelMask mask = channelBit(r1);
  Rule run{14000000, 14350000, "http://x/run"};
  run.channelMask = mask;
  run.run = RunCondition::Run;
  Rule sp{14000000, 14350000, "http://x/sp"};
  sp.channelMask = mask;
  sp.run = RunCondition::SearchPounce;
  std::string error;
  // Run and S&P on the same range and channel exclude each other; Any and Run do not.
  TEST_ASSERT_TRUE(validateRules({run, sp}, error, 0, {}, channelMaskOf(SourceId::Logger)));
  Rule any{14000000, 14350000, "http://x/any"};
  any.channelMask = mask;
  TEST_ASSERT_FALSE(validateRules({run, any}, error, 0, {}, channelMaskOf(SourceId::Logger)));
  // Different roles exclude each other, a role and no role do not.
  Rule roleR = any, roleM = any;
  roleR.role = "R";
  roleM.role = "M";
  TEST_ASSERT_TRUE(validateRules({roleR, roleM}, error, 0, {}, channelMaskOf(SourceId::Logger)));
  TEST_ASSERT_FALSE(validateRules({roleR, any}, error, 0, {}, channelMaskOf(SourceId::Logger)));
  Rule badRole = any;
  badRole.role = "X";
  TEST_ASSERT_FALSE(validateRules({badRole}, error, 0, {}, channelMaskOf(SourceId::Logger)));
  // Run/S&P on a Flex slice: refused.
  Rule flexRun = run;
  flexRun.channelMask = channelBit(0);
  TEST_ASSERT_FALSE(validateRules({flexRun}, error));
  TEST_ASSERT_EQUAL_STRING("Rule 1: Run/S&P and role need the logger source", error.c_str());

  // Engine: the rule follows Run/S&P on the same frequency.
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules({run, sp}, 0);
  ChannelTags tags;
  tags.run = RunState::Run;
  engine.onFrequency(r1, 14025000, 0, "", "", tags);
  engine.tick(600);
  TEST_ASSERT_EQUAL(1, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/run", trigger.fired[0].c_str());
  tags.run = RunState::SearchPounce;
  engine.onFrequency(r1, 14025000, 700, "", "", tags);
  engine.tick(1300);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  TEST_ASSERT_EQUAL_STRING("http://x/sp", trigger.fired[1].c_str());
  // Unknown run state matches neither: the active rule stays.
  engine.onFrequency(r1, 14025000, 1400, "", "", ChannelTags());
  engine.tick(2000);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
  TEST_ASSERT_EQUAL(1, engine.activeRule(r1));
}

// --- TCI and parallel sources ---

void tciFeed(TciRigState& rig, std::string_view text, uint32_t nowMs) {
  tci::Command command;
  while (tci::nextCommand(text, command)) rig.apply(command, nowMs);
}

RadioState tciState(const TciRigState& rig) {
  RadioState state;
  state.link = RadioLink::Connected;
  rig.write(state);
  return state;
}

// What app/RadioRuleBridge does with a new state.
void feedEngine(RuleEngine& engine, SourceId source, const RadioState& state, uint32_t nowMs) {
  engine.setTransmitting(source, state.transmitting);
  const ChannelBlock& block = channelsOf(source);
  for (size_t i = 0; i < block.count; ++i) {
    const SliceState& slice = state.slices[i];
    if (!slice.open) engine.onChannelLost(block.first + i);
    else if (slice.hasFrequency) engine.onFrequency(block.first + i, slice.frequencyHz, nowMs);
  }
}

// Greeting of Thetis (mi0bot, Hermes Lite 2), shortened: RX2 is off.
constexpr const char* kThetisGreeting =
    "protocol:ExpertSDR3,2.0;device:HERMESLITE;receive_only:false;trx_count:2;channels_count:2;"
    "vfo_limits:0,61440000;modulations_list:AM,SAM,DSB,LSB,USB,NFM,FM,DIGL,DIGU,CWL,CWU;dds:0,14100000;"
    "if:0,0,-26000;vfo:0,0,14074000;vfo:0,1,7074000;vfo:1,0,7074000;vfo:1,1,7074000;tx_frequency:14074000;"
    "tx_frequency_ex:14074000,b20m,false,false;modulation:0,DIGU;modulation:1,LSB;rx_enable:0,true;"
    "rx_enable:1,false;split_enable:0,false;split_enable:1,false;trx:0,false;trx:1,false;ready;";

void test_tci_protocol() {
  std::string_view text = " VFO:0,1,7100000;;ready;TRX:0,True,tci;vfo:0,0,-5;vfo:0,0,10489550000;vfo:0,,7;half:1";
  tci::Command c;
  uint32_t hz = 0;
  size_t index = 9;
  bool on = false;
  TEST_ASSERT_TRUE(tci::nextCommand(text, c));
  TEST_ASSERT_TRUE(c.is("vfo"));
  TEST_ASSERT_EQUAL(3, c.argCount);
  TEST_ASSERT_TRUE(c.index(1, 2, index));
  TEST_ASSERT_EQUAL(1, index);
  TEST_ASSERT_FALSE(c.index(1, 1, index));
  TEST_ASSERT_TRUE(c.frequency(2, hz));
  TEST_ASSERT_EQUAL_UINT32(7100000, hz);
  TEST_ASSERT_TRUE(tci::nextCommand(text, c));
  TEST_ASSERT_TRUE(c.is("ready"));
  TEST_ASSERT_EQUAL(0, c.argCount);
  TEST_ASSERT_FALSE(c.flag(0, on));
  TEST_ASSERT_TRUE(tci::nextCommand(text, c));
  TEST_ASSERT_TRUE(c.flag(1, on) && on);
  TEST_ASSERT_TRUE(tci::nextCommand(text, c));
  TEST_ASSERT_FALSE(c.frequency(2, hz));  // negative
  TEST_ASSERT_TRUE(tci::nextCommand(text, c));
  TEST_ASSERT_FALSE(c.frequency(2, hz));  // 10 GHz does not fit
  TEST_ASSERT_TRUE(tci::nextCommand(text, c));
  TEST_ASSERT_FALSE(c.index(1, 2, index));  // empty argument
  TEST_ASSERT_FALSE(tci::nextCommand(text, c));  // no ';'
}

void test_tci_state_thetis() {
  TciRigState rig;
  tciFeed(rig, kThetisGreeting, 0);
  TEST_ASSERT_TRUE(rig.ready());
  TEST_ASSERT_EQUAL_STRING("HERMESLITE", rig.device());
  rig.tick(5000);
  RadioState s = tciState(rig);
  TEST_ASSERT_TRUE(s.slices[0].open && s.slices[0].tx);
  TEST_ASSERT_EQUAL_UINT32(14074000, s.slices[0].frequencyHz);
  TEST_ASSERT_EQUAL_STRING("DIGU", s.slices[0].mode.c_str());
  TEST_ASSERT_FALSE(s.slices[1].open);  // VFO B unused
  TEST_ASSERT_FALSE(s.slices[2].open);  // RX2 off
  // The greeting left out only the state of the B channels: only reads are sent, never a value.
  TEST_ASSERT_EQUAL_STRING("rx_channel_enable:0,1;rx_channel_enable:1,1;", rig.readRequests().c_str());

  // Split: transmits on VFO B.
  tciFeed(rig, "split_enable:0,true;tx_frequency:7074000;", 6000);
  s = tciState(rig);
  TEST_ASSERT_TRUE(s.slices[1].open && s.slices[1].tx && !s.slices[0].tx);
  TEST_ASSERT_EQUAL_UINT32(7074000, txSliceValue(s).hz);
}

void test_tci_state_expertsdr3() {
  TciRigState rig;
  tciFeed(rig, "VFO_LIMITS:10000,160000000;TRX_COUNT:2;CHANNELS_COUNT:2;DEVICE:SunSDR2PRO;PROTOCOL:ExpertSDR3,2.1;", 0);
  tciFeed(rig, "vfo:0,0,14025000;vfo:0,1,14030000;vfo:1,0,21025000;vfo:1,1,21030000;modulation:0,cw;modulation:1,cw;", 0);
  tciFeed(rig, "rx_enable:0,true;rx_enable:1,true;rx_channel_enable:0,1,true;rx_channel_enable:1,1,false;ready;", 0);
  RadioState s = tciState(rig);
  TEST_ASSERT_TRUE(s.slices[0].open && s.slices[1].open && s.slices[2].open && !s.slices[3].open);
  TEST_ASSERT_EQUAL_STRING("CW", s.slices[2].mode.c_str());
  TEST_ASSERT_TRUE(s.slices[0].tx);
  // Keyed on the second receiver: it stays the transmitting one, exactly one channel carries TX.
  tciFeed(rig, "trx:1,true;", 100);
  s = tciState(rig);
  TEST_ASSERT_TRUE(s.transmitting && s.slices[2].tx && !s.slices[0].tx && !s.slices[1].tx);
  tciFeed(rig, "trx:1,false;", 200);
  s = tciState(rig);
  TEST_ASSERT_TRUE(!s.transmitting && s.slices[2].tx);
  // Receiver 2 switched off: closed after the delay.
  tciFeed(rig, "rx_enable:1,false;", 1000);
  TEST_ASSERT_FALSE(rig.tick(1900));
  TEST_ASSERT_TRUE(rig.tick(2000));
  TEST_ASSERT_FALSE(tciState(rig).slices[2].open);
}

void test_tci_state_incomplete_greeting() {
  TciRigState rig;
  tciFeed(rig, "trx_count:1;ready;", 0);
  TEST_ASSERT_EQUAL_STRING(
      "vfo:0,0;vfo:0,1;modulation:0;split_enable:0;rx_channel_enable:0,1;rx_enable:0;trx:0;", rig.readRequests().c_str());
  TEST_ASSERT_FALSE(tciState(rig).slices[0].hasFrequency);
  TEST_ASSERT_FALSE(txSliceValue(tciState(rig)).hasFrequency);
  // An old server without rx_enable: receiver 2 opens after the delay.
  rig.reset();
  tciFeed(rig, "trx_count:2;vfo:1,0,7000000;ready;", 0);
  rig.tick(500);
  TEST_ASSERT_FALSE(tciState(rig).slices[2].open);
  rig.tick(1000);
  TEST_ASSERT_TRUE(tciState(rig).slices[2].open);
}

// Thetis disables its receivers while it transmits: no rule may fire again after an over.
void test_tci_over_does_not_refire() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  Rule rule;
  rule.minHz = 14000000;
  rule.maxHz = 14350000;
  rule.url = "http://x/20";
  rule.channelMask = channelMaskOf(SourceId::Tci);
  engine.setRules({rule}, 0);
  TciRigState rig;
  tciFeed(rig, kThetisGreeting, 0);
  tciFeed(rig, "vfo:1,0,14200000;rx_enable:1,true;", 0);
  feedEngine(engine, SourceId::Tci, tciState(rig), 0);
  engine.tick(600);
  const size_t fired = trigger.fired.size();
  TEST_ASSERT_TRUE(fired >= 1);
  tciFeed(rig, "rx_enable:0,false;rx_enable:1,false;trx:0,true;", 1000);
  for (uint32_t t = 1000; t < 20000; t += 100) {
    rig.tick(t);
    feedEngine(engine, SourceId::Tci, tciState(rig), t);
    engine.tick(t);
  }
  TEST_ASSERT_TRUE(tciState(rig).slices[2].open);
  tciFeed(rig, "trx:0,false;rx_enable:0,true;rx_enable:1,true;", 20000);
  for (uint32_t t = 20000; t < 25000; t += 100) {
    rig.tick(t);
    feedEngine(engine, SourceId::Tci, tciState(rig), t);
    engine.tick(t);
  }
  TEST_ASSERT_EQUAL(fired, trigger.fired.size());
}

// User decision 2026-12-22: every source switches only its own rules, one call after the other; the last one wins.
void test_parallel_sources_switch_separately() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  const auto make = [](uint32_t from, uint32_t to, const char* url, const char* off, SourceId source) {
    Rule r;
    r.minHz = from;
    r.maxHz = to;
    r.url = url;
    r.offUrl = off;
    r.channelMask = channelMaskOf(source);
    return r;
  };
  const RuleList rules = {make(7000000, 7200000, "http://f/40/on", "http://f/40/off", SourceId::Flex),
                          make(14000000, 14350000, "http://f/20/on", "http://f/20/off", SourceId::Flex),
                          make(14000000, 14350000, "http://l/20/on", "http://l/20/off", SourceId::Logger)};
  std::string error;
  TEST_ASSERT_TRUE_MESSAGE(validateRules(rules, error, 0, {}, kAllChannelsMask), error.c_str());
  engine.setRules(rules, 0);
  const size_t flex = channelsOf(SourceId::Flex).first, logger = channelsOf(SourceId::Logger).first;

  SwitchSequencer sequencer;
  std::vector<std::string> calls;
  size_t done = 0;
  const auto run = [&]() {
    for (; done < trigger.jobs.size(); ++done) {
      for (SwitchSequencer::Step step = sequencer.begin(trigger.jobs[done]); step.valid; step = sequencer.finished(true)) {
        calls.push_back(step.url);
      }
    }
  };
  engine.onFrequency(flex, 7050000, 0);
  engine.tick(500);
  engine.onFrequency(logger, 14050000, 1000);
  engine.tick(1500);
  run();
  TEST_ASSERT_EQUAL(2, calls.size());  // no OFF of the Flex rule
  TEST_ASSERT_EQUAL_STRING("http://f/40/on", calls[0].c_str());
  TEST_ASSERT_EQUAL_STRING("http://l/20/on", calls[1].c_str());
  // The Flex follows to 20 m: its own OFF, then its own ON as the last call.
  engine.onFrequency(flex, 14050000, 2000);
  engine.tick(2500);
  run();
  TEST_ASSERT_EQUAL(4, calls.size());
  TEST_ASSERT_EQUAL_STRING("http://f/40/off", calls[2].c_str());
  TEST_ASSERT_EQUAL_STRING("http://f/20/on", calls[3].c_str());

  // PTT of one source holds back only its own rules.
  engine.setTransmitting(SourceId::Flex, true);
  engine.onFrequency(flex, 7050000, 3000);
  engine.tick(3500);
  TEST_ASSERT_TRUE(engine.holding(SourceId::Flex));
  TEST_ASSERT_FALSE(engine.holding(SourceId::Logger));
  engine.onSourceLost(SourceId::Logger);
  engine.onFrequency(logger, 14050000, 4000);
  engine.tick(4500);
  run();
  // The same rule fires again: only its ON, switching its own device off first would just toggle it.
  TEST_ASSERT_EQUAL(5, calls.size());
  TEST_ASSERT_EQUAL_STRING("http://l/20/on", calls[4].c_str());
}

void test_validator_rule_belongs_to_one_source() {
  Rule rule;
  rule.minHz = 14000000;
  rule.maxHz = 14350000;
  rule.url = "http://x/on";
  std::string error;
  rule.channelMask = channelBit(0) | channelBit(channelsOf(SourceId::Tci).first);
  TEST_ASSERT_FALSE(validateRules({rule}, error));
  rule.channelMask = channelMaskOf(SourceId::Tci);
  TEST_ASSERT_TRUE(validateRules({rule}, error));
  rule.rxAntenna = "ANT1";
  TEST_ASSERT_FALSE(validateRules({rule}, error));
  // Stored rules address channels by bit: these positions must never move.
  TEST_ASSERT_EQUAL_UINT32(0x0000F, channelMaskOf(SourceId::Flex));
  TEST_ASSERT_EQUAL_UINT32(0x00030, channelMaskOf(SourceId::Civ));
  TEST_ASSERT_EQUAL_UINT32(0x000C0, channelMaskOf(SourceId::Cat));
  TEST_ASSERT_EQUAL_UINT32(0x03F00, channelMaskOf(SourceId::Logger));
  TEST_ASSERT_EQUAL_UINT32(0x3C000, channelMaskOf(SourceId::Tci));
}

// The bridge gets its value straight from the source, without any rule.
void test_tci_to_civ_bridge_value() {
  TciRigState rig;
  tciFeed(rig, kThetisGreeting, 0);
  tciFeed(rig, "modulation:0,CWL;", 0);
  const RigValue value = txSliceValue(tciState(rig));
  TEST_ASSERT_TRUE(value.hasFrequency);
  uint8_t code = 0xFF;
  TEST_ASSERT_TRUE(civ::modeCode(value.mode, code));
  TEST_ASSERT_EQUAL_HEX8(0x07, code);

  CivRigEmulator emulator;
  emulator.setAddress(0x94);
  emulator.setFrequency(value.hz);
  uint8_t out[32];
  const size_t length = emulator.announce(out, sizeof(out));
  const uint8_t expected[] = {0xFE, 0xFE, 0x00, 0x94, 0x00, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD};
  TEST_ASSERT_TRUE(length >= sizeof(expected));
  TEST_ASSERT_EQUAL_HEX8_ARRAY(expected, out, sizeof(expected));
  char cat = 0;
  for (const char* mode : {"USB", "LSB", "CW", "CWU", "CWL", "NFM", "DIGU", "DIGL"}) {
    TEST_ASSERT_TRUE_MESSAGE(civ::modeCode(mode, code), mode);
    TEST_ASSERT_TRUE_MESSAGE(cat::modeCode(catModel(CatModelId::Ftdx10).modes, mode, cat), mode);
  }
}

// --- Parallel sources share the URL queue; slow polling; several browser tabs ---

UrlRequest switchRequest(SourceId source, size_t channel, const char* url, int rule = 0) {
  UrlRequest request;
  request.isSwitch = true;
  request.job = SwitchJob{rule, static_cast<int>(channelsOf(source).first + channel), url, "", source};
  return request;
}

void test_url_queue_keeps_other_sources() {
  UrlQueue queue;
  UrlRequest dropped;
  TEST_ASSERT_FALSE(queue.push(switchRequest(SourceId::Tci, 0, "tci"), dropped));
  // The Flex tunes through many bands while a device hangs: only its own jobs give way, the oldest first.
  for (int i = 0; i < 4; ++i) {
    TEST_ASSERT_FALSE(queue.push(switchRequest(SourceId::Flex, 0, ("flex" + std::to_string(i)).c_str(), i), dropped));
  }
  TEST_ASSERT_TRUE(queue.push(switchRequest(SourceId::Flex, 0, "flex4", 4), dropped));
  TEST_ASSERT_EQUAL_STRING("flex0", dropped.job.onUrl.c_str());
  // Manual calls have their own share as well.
  UrlRequest manual;
  for (int i = 0; i < 4; ++i) {
    manual.url = "manual" + std::to_string(i);
    TEST_ASSERT_FALSE(queue.push(manual, dropped));
  }
  manual.url = "manual4";
  TEST_ASSERT_TRUE(queue.push(manual, dropped));
  TEST_ASSERT_EQUAL_STRING("manual0", dropped.url.c_str());

  queue.renumber({5, 6, 7, -1, 9});
  const char* expected[] = {"tci", "flex1", "flex2", "flex3", "flex4"};
  const int rules[] = {5, 6, 7, -1, 9};
  for (int i = 0; i < 5; ++i) {
    const UrlRequest request = queue.pop();
    TEST_ASSERT_EQUAL_STRING(expected[i], request.job.onUrl.c_str());
    TEST_ASSERT_EQUAL(rules[i], request.job.rule);
  }
  TEST_ASSERT_EQUAL(4, queue.size());
}

// Two slices of one radio may switch different devices: the last job of a channel is never dropped, for any source.
void test_url_queue_keeps_last_job_of_every_channel() {
  for (size_t s = 0; s < kSourceCount; ++s) {
    const SourceId source = static_cast<SourceId>(s);
    const size_t channels = channelsOf(source).count;
    UrlQueue queue;
    UrlRequest dropped;
    for (size_t c = 1; c < channels; ++c) queue.push(switchRequest(source, c, "once"), dropped);
    for (int i = 0; i < 20; ++i) queue.push(switchRequest(source, 0, "hop", i), dropped);
    TEST_ASSERT_EQUAL(UrlQueue::shareOf(source), queue.size());
    std::vector<int> last(channels, -1);
    while (!queue.empty()) {
      const UrlRequest request = queue.pop();
      last[static_cast<size_t>(request.job.channel) - channelsOf(source).first] = request.job.rule;
    }
    TEST_ASSERT_EQUAL(19, last[0]);
    for (size_t c = 1; c < channels; ++c) TEST_ASSERT_EQUAL(0, last[c]);
  }
}

void test_switch_faults_per_source() {
  SwitchFaults faults;
  TEST_ASSERT_EQUAL_UINT32(0, faults.latest().sequence);
  FireResult failed;
  failed.sequence = 7;
  failed.url = "flex";
  faults.set(SourceId::Flex, failed);
  faults.clear(SourceId::Logger);  // another source switched successfully
  TEST_ASSERT_EQUAL_STRING("flex", faults.latest().url.c_str());
  failed.sequence = 9;
  failed.url = "tci";
  faults.set(SourceId::Tci, failed);
  TEST_ASSERT_EQUAL_STRING("tci", faults.latest().url.c_str());
  faults.clear(SourceId::Tci);
  TEST_ASSERT_EQUAL_STRING("flex", faults.latest().url.c_str());  // still standing
  faults.clear(SourceId::Flex);
  TEST_ASSERT_EQUAL_UINT32(0, faults.latest().sequence);
}

void test_tci_closed_tx_receiver_falls_back() {
  TciRigState rig;
  tciFeed(rig, "trx_count:2;vfo:0,0,14025000;vfo:1,0,21025000;rx_enable:0,true;rx_enable:1,true;ready;", 0);
  tciFeed(rig, "trx:1,true;trx:1,false;", 100);
  TEST_ASSERT_EQUAL_UINT32(21025000, txSliceValue(tciState(rig)).hz);
  tciFeed(rig, "rx_enable:1,false;", 1000);
  TEST_ASSERT_EQUAL_UINT32(21025000, txSliceValue(tciState(rig)).hz);  // not closed yet
  TEST_ASSERT_TRUE(rig.tick(2000));
  const RadioState s = tciState(rig);
  TEST_ASSERT_TRUE(s.slices[0].tx && !s.slices[2].open);
  TEST_ASSERT_EQUAL_UINT32(14025000, txSliceValue(s).hz);  // the bridges go on with receiver 1
}

void test_tci_frequency_above_32_bit() {
  TciRigState rig;
  tciFeed(rig, "trx_count:1;vfo:0,0,14074000;tx_frequency:14074000;ready;", 0);
  TEST_ASSERT_EQUAL_UINT32(14074000, txSliceValue(tciState(rig)).hz);
  // Transverter on 6 cm: no frequency instead of the old one, and the caller hears about the change.
  std::string_view text = "vfo:0,0,5760100000;";
  tci::Command command;
  TEST_ASSERT_TRUE(tci::nextCommand(text, command));
  TEST_ASSERT_TRUE(command.frequencyTooHigh(2));
  TEST_ASSERT_TRUE(rig.apply(command, 100));
  tciFeed(rig, "tx_frequency:5760100000;", 100);
  TEST_ASSERT_TRUE(tciState(rig).slices[0].open);
  TEST_ASSERT_FALSE(tciState(rig).slices[0].hasFrequency);
  TEST_ASSERT_FALSE(txSliceValue(tciState(rig)).hasFrequency);
  // Garbage changes nothing; the next valid value counts.
  tciFeed(rig, "vfo:0,0,14080000;vfo:0,0,abc;vfo:0,0,-5;vfo:0,0;vfo:0,0,0;", 200);
  TEST_ASSERT_EQUAL_UINT32(14080000, txSliceValue(tciState(rig)).hz);
}

void test_poll_cycle_recheck_between_slow_slots() {
  using P = PollCycle<3>;
  constexpr uint32_t kSlow = 2000;
  P poll;
  poll.reset(0, kSlow, [](size_t) { return true; }, 2);
  TEST_ASSERT_EQUAL(0, poll.next(0, kSlow));
  poll.answered();
  poll.recheck(0);
  TEST_ASSERT_EQUAL(-1, poll.next(100, kSlow));  // the pause starts
  TEST_ASSERT_EQUAL(-1, poll.next(100 + P::kRecheckGapMs - 1, kSlow));
  TEST_ASSERT_EQUAL(0, poll.next(100 + P::kRecheckGapMs, kSlow));
  // Not answered: given up after kAnswerTimeoutMs, not after the slow interval, and asked again.
  const uint32_t lost = 100 + P::kRecheckGapMs + P::kAnswerTimeoutMs;
  TEST_ASSERT_FALSE(poll.timedOut(lost - 1, kSlow, true));
  TEST_ASSERT_TRUE(poll.pending());
  poll.timedOut(lost, kSlow, true);
  TEST_ASSERT_FALSE(poll.pending());
  TEST_ASSERT_EQUAL(-1, poll.next(lost, kSlow));
  TEST_ASSERT_EQUAL(0, poll.next(lost + P::kRecheckGapMs, kSlow));
  poll.answered();
  // The slots keep their times and the transmit query its turn; shortly before a slot nothing is squeezed in.
  poll.recheck(0);
  TEST_ASSERT_EQUAL(-1, poll.next(kSlow - P::kAnswerTimeoutMs - 60, kSlow));
  TEST_ASSERT_EQUAL(-1, poll.next(kSlow - P::kAnswerTimeoutMs, kSlow));
  TEST_ASSERT_EQUAL(-1, poll.next(kSlow - 1, kSlow));
  TEST_ASSERT_EQUAL(2, poll.next(kSlow, kSlow));
}

void test_slow_poll_takes_announced_band_change_soon() {
  // CI-V transceive, one poll every 2 s.
  FakeCivPort port;
  CivRigClient client;
  client.configure(CivLinkConfig{0x94, 0xE0, 2000}, 0);
  client.setPort(&port, 0);
  client.loop(0);
  port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x03, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
  client.loop(50);
  TEST_ASSERT_EQUAL_UINT32(14074000, client.state().slices[0].frequencyHz);
  port.written.clear();
  port.receive({0xFE, 0xFE, 0x00, 0x94, 0x00, 0x00, 0x40, 0x07, 0x07, 0x00, 0xFD});  // the rig goes to 7.074 MHz
  uint32_t taken = 0;
  for (uint32_t t = 300; t < 2000 && taken == 0; t += 10) {
    client.loop(t);
    if (port.written.size() >= 5 && port.written[4] == 0x03) {
      port.written.clear();
      port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x03, 0x00, 0x40, 0x07, 0x07, 0x00, 0xFD});
    }
    if (client.state().slices[0].frequencyHz == 7074000) taken = t;
  }
  TEST_ASSERT_TRUE(taken > 0 && taken <= 400);

  // CAT with auto information (at least 1 s between polls).
  FakeCatPort catPort;
  CatRigClient cat = catClient(catPort, CatModelId::Ftdx10, true);
  catStep(cat, catPort, 0);
  catStep(cat, catPort, 50, "FA014074000;");
  catStep(cat, catPort, 200, "FA007074000;");
  TEST_ASSERT_EQUAL_UINT32(14074000, cat.state().slices[0].frequencyHz);
  taken = 0;
  for (uint32_t t = 210; t < 1000 && taken == 0; t += 10) {
    if (catStep(cat, catPort, t).find("FA;") != std::string::npos) catStep(cat, catPort, t, "FA007074000;");
    if (cat.state().slices[0].frequencyHz == 7074000) taken = t;
  }
  TEST_ASSERT_TRUE(taken > 0 && taken <= 300);
}

// The rig said "transmitting" and then refuses only that query: hotswitch protect must not hold the rules for ever.
void test_unconfirmed_transmit_expires() {
  FakeCivPort port;
  CivRigClient client;
  client.configure(CivLinkConfig{0x94, 0xE0, 100}, 0);
  client.setPort(&port, 0);
  uint32_t confirmed = 0, released = 0;
  bool answersTx = true;
  const auto run = [&](uint32_t from, uint32_t to) {
    for (uint32_t t = from; t < to; t += 10) {
      port.written.clear();
      client.loop(t);
      if (client.state().transmitting) released = 0;
      else if (released == 0) released = t;
      if (port.written.size() < 5) continue;
      if (port.written[4] == 0x03) {
        port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x03, 0x00, 0x40, 0x07, 0x14, 0x00, 0xFD});
      } else if (port.written[4] == 0x04) {
        port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x04, 0x01, 0x01, 0xFD});
      } else if (port.written[4] == 0x1C && answersTx) {
        port.receive({0xFE, 0xFE, 0xE0, 0x94, 0x1C, 0x00, 0x01, 0xFD});
        confirmed = t;
      } else {
        port.receive({0xFE, 0xFE, 0xE0, 0x94, 0xFA, 0xFD});
      }
    }
  };
  run(0, 10000);
  TEST_ASSERT_TRUE(client.state().transmitting);  // confirmed all the time: a long over stays an over
  answersTx = false;
  run(10000, 12500);
  TEST_ASSERT_TRUE(client.state().transmitting);  // some lost answers do not end it
  run(12500, 16000);
  TEST_ASSERT_TRUE(client.state().connected());
  TEST_ASSERT_FALSE(client.state().transmitting);
  TEST_ASSERT_TRUE(released - confirmed >= CivRigClient::kTransmitExpiryMs);
  answersTx = true;  // still asked: the next answer counts again
  run(16000, 17000);
  TEST_ASSERT_TRUE(client.state().transmitting);

  // Same for serial CAT: Yaesu TX and Kenwood IF.
  for (const CatModelId model : {CatModelId::Ftdx10, CatModelId::Ts590sg}) {
    const bool yaesu = model == CatModelId::Ftdx10;
    FakeCatPort catPort;
    CatRigClient cat = catClient(catPort, model);
    const std::string query = yaesu ? "TX;" : "IF;";
    const std::string keyed = yaesu ? "TX2;" : "IF00014074000     +0000000001200000000;";
    std::string reply;
    for (uint32_t t = 0; t < 12000; t += 10) {
      const std::string sent = catStep(cat, catPort, t, reply);
      reply.clear();
      if (sent.find(query) != std::string::npos) reply = t < 5000 ? keyed : "?;";
      else if (!sent.empty()) reply = yaesu ? "FA014074000;" : "FA00014074000;";
      if (t == 7000) TEST_ASSERT_TRUE(cat.state().transmitting);
    }
    TEST_ASSERT_TRUE(cat.state().connected());
    TEST_ASSERT_FALSE(cat.state().transmitting);
  }
}

void test_connection_policy_replaceable() {
  using P = ConnectionPolicy;
  TEST_ASSERT_TRUE(P::replaceable(false, 0, 0, P::kReplaceableAfterMs));
  TEST_ASSERT_FALSE(P::replaceable(false, 0, 0, P::kReplaceableAfterMs - 1));  // its request may be on the way
  TEST_ASSERT_FALSE(P::replaceable(true, 0, 0, P::kIdleTimeoutMs));            // live connection
  TEST_ASSERT_FALSE(P::replaceable(false, 10, 0, P::kIdleTimeoutMs));          // half a request
  TEST_ASSERT_FALSE(P::replaceable(false, 0, 10, P::kIdleTimeoutMs));          // unsent reply
}

// ---- Review 2026-12-23 ----------------------------------------------------------------------------------------------

// A deadline left at 0 (or long past) compared with int32_t(now - deadline) < 0 blocked from day 24.86 to 49.7 of
// uptime: the beacon went silent and the logger port was not reopened.
void test_retry_gate_any_uptime() {
  RetryGate gate;
  for (const uint32_t now : {0u, 1000u, 0x7FFFFFFFu, 0x80000001u, 0xFFFFFFFFu}) TEST_ASSERT_FALSE(gate.waiting(now, 5000));
  gate.fail(0xFFFFFF00u);  // just before millis() rolls over
  TEST_ASSERT_TRUE(gate.waiting(0xFFFFFF00u, 5000));
  TEST_ASSERT_TRUE(gate.waiting(0x00000100u, 5000));  // 512 ms later
  TEST_ASSERT_FALSE(gate.waiting(0xFFFFFF00u + 5000u, 5000));
  gate.fail(1000);  // a failure long ago does not block either
  TEST_ASSERT_FALSE(gate.waiting(1000u + 0x80000001u, 5000));
  gate.fail(2000);
  gate.clear();
  TEST_ASSERT_FALSE(gate.waiting(2001, 5000));
}

// Arduino's Update has no guard of its own: an upload while the running image is still on trial would overwrite the
// only confirmed image, and one after "done" the slot that boots next.
void test_firmware_upload_refused_on_trial_and_when_done() {
  const std::vector<uint8_t> image = fakeImage(20000, "BUMBLEBXX-FIRMWARE:0.4.0:simulation");
  uint32_t now = 0;
  FakeFirmwareWriter writer;
  FirmwareUpload upload(writer);
  upload.setOnTrial(true);
  TEST_ASSERT_EQUAL(409, upload.accept(0, image.size(), image.data(), FirmwareUpload::kMaxChunk, now).status);
  TEST_ASSERT_FALSE(upload.busy());
  TEST_ASSERT_FALSE(upload.holdsBuffer());
  upload.setOnTrial(false);
  sendImage(upload, image, FirmwareUpload::kMaxChunk, now);
  TEST_ASSERT_TRUE(upload.state() == FirmwareUpload::State::Done);
  writer.begun = 0;
  TEST_ASSERT_EQUAL(409, upload.accept(0, image.size(), image.data(), FirmwareUpload::kMaxChunk, now).status);
  upload.loop(now + 10);
  TEST_ASSERT_TRUE(upload.state() == FirmwareUpload::State::Done);
  TEST_ASSERT_EQUAL(0, writer.begun);
  // A failed upload can be started again.
  FakeFirmwareWriter bad;
  bad.failWrite = true;
  FirmwareUpload retry(bad);
  TEST_ASSERT_TRUE(retry.accept(0, image.size(), image.data(), FirmwareUpload::kMaxChunk, now).ok());
  retry.loop(now);
  TEST_ASSERT_TRUE(retry.state() == FirmwareUpload::State::Failed);
  bad.failWrite = false;
  TEST_ASSERT_TRUE(retry.accept(0, image.size(), image.data(), FirmwareUpload::kMaxChunk, now).ok());
}

// After a low-memory restart the rule the source switched on last counts, not the channel that reports last.
void test_rule_engine_resume_order_of_channels() {
  const auto make = [](uint32_t from, uint32_t to, const char* url) {
    Rule r;
    r.minHz = from;
    r.maxHz = to;
    r.url = url;
    r.channelMask = channelBit(0) | channelBit(1);
    return r;
  };
  const RuleList rules = {make(14000000, 14350000, "http://h/20"), make(7000000, 7200000, "http://h/40")};
  for (const bool restingLast : {false, true}) {
    RecordingTrigger trigger;
    RuleEngine engine(trigger, 500);
    engine.setRules(rules, 0);
    // Before the restart: slice A rests in 20 m, slice B switched 40 m on last.
    trigger.assumeOn(SwitchJob{1, -1, "http://h/40", "", SourceId::Flex});
    engine.resumeActive(0, 0, 120000);
    engine.resumeActive(1, 1, 120000);
    if (restingLast) {
      engine.onFrequency(1, 7074000, 1000);
      engine.onFrequency(0, 14074000, 1100);
    } else {
      engine.onFrequency(0, 14074000, 1000);
      engine.onFrequency(1, 7074000, 1100);
    }
    engine.tick(2000);
    TEST_ASSERT_EQUAL(0, trigger.fired.size());
    // Slice B follows to 20 m: the device is on 40 m, so 20 m has to be switched on.
    engine.onFrequency(1, 14074000, 3000);
    engine.tick(3600);
    TEST_ASSERT_EQUAL_MESSAGE(1, trigger.fired.size(), restingLast ? "resting channel last" : "resting channel first");
    TEST_ASSERT_EQUAL_STRING("http://h/20", trigger.fired[0].c_str());
  }
}

// Frequency and transmit state are what the rules and hotswitch protect live on: a rig that refuses them for a
// moment (right after power-on) must not make the client blind for 30 s.
void test_cat_client_keeps_frequency_and_transmit_queries() {
  const auto lastWas = [](const std::string& sent, const char* query) {
    return sent.size() >= 3 && sent.substr(sent.size() - 3) == query;
  };
  char info[64];
  TEST_ASSERT_TRUE(cat::formatInfo(info, sizeof(info), *findCatModel("ts590sg"), 14074000, '2', false) > 0);
  for (const char* refused : {"IF;", "FA;"}) {
    FakeCatPort port;
    CatRigClient client = catClient(port, CatModelId::Ts590sg);
    std::string sent;
    for (uint32_t t = 0; t <= 6000; t += 100) {
      const char* reply = lastWas(sent, refused) ? "?;" : lastWas(sent, "IF;") ? info :
                          lastWas(sent, "FA;") ? "FA00014074000;" : "FB00007074000;";
      sent += catStep(client, port, t, reply);
    }
    TEST_ASSERT_TRUE_MESSAGE(countOf(sent, refused) > 2 * CatRigClient::kMaxMisses, refused);
  }
}

void test_cat_frequency_length_and_range() {
  // Yaesu has nine digits: 1296.2 MHz cannot be told, and no IF with shifted fields may leave.
  char out[64];
  TEST_ASSERT_EQUAL_size_t(0, cat::formatInfo(out, sizeof(out), *findCatModel("ftdx10"), 1296200000u, '2', false));
  TEST_ASSERT_TRUE(cat::formatInfo(out, sizeof(out), *findCatModel("ftdx10"), 432200000u, '2', false) > 0);
  TEST_ASSERT_TRUE(cat::formatInfo(out, sizeof(out), *findCatModel("ts590sg"), 1296200000u, '2', false) > 0);
  // An FA answer of the wrong length (other rig family, or two messages run together) is no frequency.
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::Ftdx10);
  catStep(client, port, 0, "FA014250000;");
  TEST_ASSERT_EQUAL_UINT32(14250000, client.state().slices[0].frequencyHz);
  catStep(client, port, 100, "FA00014074000;");
  catStep(client, port, 200, "FA00014074000;");
  TEST_ASSERT_EQUAL_UINT32(14250000, client.state().slices[0].frequencyHz);
  catStep(client, port, 300, "FA0142510;");
  catStep(client, port, 400, "FA0142510;");
  TEST_ASSERT_EQUAL_UINT32(14250000, client.state().slices[0].frequencyHz);
}

// Kenwood IF [30] = 2 is memory mode: the IF frequency is the memory channel's, FA is VFO A and must not replace it
// (while transmitting the IF frequency is not read, so FA alone would move the channel to another band).
void test_cat_client_kenwood_memory_mode() {
  char info[64];
  const CatModel& model = *findCatModel("ts590sg");
  const auto infoOf = [&](uint32_t hz, bool tx, char vfo) {
    TEST_ASSERT_TRUE(cat::formatInfo(info, sizeof(info), model, hz, '2', tx) > 0);
    info[30] = vfo;
    return std::string(info);
  };
  FakeCatPort port;
  CatRigClient client = catClient(port, CatModelId::Ts590sg);
  uint32_t t = 0;
  catStep(client, port, t += 100, infoOf(7100000, false, '2'));
  TEST_ASSERT_EQUAL_UINT32(7100000, client.state().slices[0].frequencyHz);
  for (int i = 0; i < 6; ++i) {
    catStep(client, port, t += 100, infoOf(7100000, true, '2'));
    catStep(client, port, t += 100, "FA00014074000;");
    catStep(client, port, t += 100, "FA00014074000;");
    TEST_ASSERT_EQUAL_UINT32(7100000, client.state().slices[0].frequencyHz);
  }
  TEST_ASSERT_TRUE(client.state().transmitting);
  // Back on VFO A: FA counts again.
  catStep(client, port, t += 100, infoOf(14074000, false, '0'));
  catStep(client, port, t += 100, infoOf(14074000, false, '0'));
  catStep(client, port, t += 100, "FA00014075000;");
  TEST_ASSERT_EQUAL_UINT32(14075000, client.state().slices[0].frequencyHz);
}

// A station name with a control character was learned and saved, and the next boot threw the whole logger section
// away (settings validation); with a NUL the name was cut and both slots filled up.
void test_logger_packet_control_characters() {
  TEST_ASSERT_EQUAL_STRING("A B", parsed(radioInfo("A\tB", 1, 1, 1402500, "True")).station.c_str());
  TEST_ASSERT_EQUAL_STRING("A B", parsed(radioInfo(std::string("A\0B", 3), 1, 1, 1402500, "True")).station.c_str());
  TEST_ASSERT_EQUAL_STRING("R N", parsed(radioInfo("R\x7F" "N", 1, 1, 1402500, "True")).station.c_str());
  LoggerStations stations;
  const std::string name("A\0B", 3);
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo(name, 1, 1, 1402500, "True")), 0xC0A80105, 1000) ==
                   LoggerStations::Result::Learned);
  TEST_ASSERT_TRUE(stations.onPacket(parsed(radioInfo(name, 1, 1, 1402600, "True")), 0xC0A80105, 1100) ==
                   LoggerStations::Result::Updated);
  TEST_ASSERT_TRUE(stations.slot(1).id.empty());
}

// The operator selects the other receiver: 03 then tells the sub receiver's frequency. Main and Sub must keep their
// frequencies at every moment of the poll round (Main showed the Sub frequency for up to 3 s and fired its rules).
void test_sim_civ_selection_switch_keeps_main_and_sub() {
  for (const uint16_t pollMs : {50, 200, 500}) {
    CivBench bench(CivModelId::Ic7610, 19200, pollMs, SimFault::None);
    bench.run(10000);
    TEST_ASSERT_EQUAL_UINT32(14074000, bench.client.state().slices[0].frequencyHz);
    TEST_ASSERT_EQUAL_UINT32(7074000, bench.client.state().slices[1].frequencyHz);
    uint32_t wrong = 0;
    for (uint32_t phase = 0; phase < 8; ++phase) {
      bench.run(3000 + phase * (pollMs / 4 + 5));  // another moment of the poll round each time
      bench.rig.subSelected = !bench.rig.subSelected;
      bench.run(6000, [&] {
        const RadioState& s = bench.client.state();
        if (s.slices[0].open && s.slices[0].frequencyHz != 14074000) wrong += 5;
        if (s.slices[1].open && s.slices[1].frequencyHz != 7074000) wrong += 5;
      });
    }
    char what[60];
    snprintf(what, sizeof(what), "poll %u ms: wrong for %u ms", static_cast<unsigned>(pollMs), static_cast<unsigned>(wrong));
    TEST_ASSERT_EQUAL_MESSAGE(0, wrong, what);
    // A real band change of the selected receiver still arrives: within a poll round (12 slots, the rig announces
    // nothing here) plus the readings of the selection and the two of the frequency.
    bench.rig.subSelected = false;
    bench.run(6000);
    bench.rig.main.hz = 21074000;
    uint32_t took = 0;
    for (; took < 60000 && bench.client.state().slices[0].frequencyHz != 21074000; took += 5) bench.run(5);
    snprintf(what, sizeof(what), "poll %u ms: band change took %u ms", static_cast<unsigned>(pollMs), static_cast<unsigned>(took));
    TEST_ASSERT_TRUE_MESSAGE(took <= 18u * pollMs + 1000u, what);
  }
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
  RUN_TEST(test_poll_cycle);
  RUN_TEST(test_civ_rig_client_ng_drops_query);
  RUN_TEST(test_civ_models);
  RUN_TEST(test_civ_rig_client_polls_by_model);
  RUN_TEST(test_civ_rig_client_main_sub_follow_selection);
  RUN_TEST(test_civ_rig_client_without_sub_ignores_other_vfo);
  RUN_TEST(test_connection_policy);
  RUN_TEST(test_connection_policy_shedding);
  RUN_TEST(test_heap_guard_shedding_with_hysteresis);
  RUN_TEST(test_heap_guard_restart_waits_for_quiet);
  RUN_TEST(test_heap_guard_restart_forced_after_wait);
  RUN_TEST(test_heap_guard_forced_critical);
  RUN_TEST(test_restart_memo);
  RUN_TEST(test_rule_engine_resume_after_restart);
  RUN_TEST(test_switch_sequencer_assume_on);
  RUN_TEST(test_firmware_marker_scanner);
  RUN_TEST(test_firmware_upload_writes_in_loop_and_finishes);
  RUN_TEST(test_firmware_upload_refuses_bad_images);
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
  RUN_TEST(test_engine_hotswitch_protect_holds_rule_until_tx_ends);
  RUN_TEST(test_engine_two_sources_share_a_rule);
  RUN_TEST(test_engine_renumbers_switched_on_rule);
  RUN_TEST(test_flex_slice_status);
  RUN_TEST(test_flex_slice_antennas);
  RUN_TEST(test_flex_interlock_status);
  RUN_TEST(test_band_by_name_and_centre);
  RUN_TEST(test_bridge_command_parse);
  RUN_TEST(test_tx_slice_value);
  RUN_TEST(test_fixed_string);
  RUN_TEST(test_bridge_schedule);
  RUN_TEST(test_civ_bridge_engine);
  RUN_TEST(test_cat_bridge_engine);
  RUN_TEST(test_rig_override_until_source_changes);
  RUN_TEST(test_flex_response_and_info);
  RUN_TEST(test_cat_models);
  RUN_TEST(test_cat_message_parser);
  RUN_TEST(test_cat_modes);
  RUN_TEST(test_cat_client_kenwood);
  RUN_TEST(test_cat_client_yaesu);
  RUN_TEST(test_cat_client_drops_refused_query);
  RUN_TEST(test_cat_client_link_loss_and_auto_info);
  RUN_TEST(test_cat_client_ts990_bands);
  RUN_TEST(test_cat_rig_emulator_round_trip);
  RUN_TEST(test_cat_rig_emulator);
  RUN_TEST(test_cat_antenna_formats);
  RUN_TEST(test_cat_info_transmit);
  RUN_TEST(test_virtual_cat_rig_all_models);
  RUN_TEST(test_virtual_cat_rig_auto_info);
  RUN_TEST(test_sim_line_timing);
  RUN_TEST(test_sim_civ_all_models_and_speeds);
  RUN_TEST(test_sim_civ_busy_bus_keeps_ptt);
  RUN_TEST(test_sim_civ_noise);
  RUN_TEST(test_sim_civ_wrong_settings);
  RUN_TEST(test_sim_civ_limited_rig);
  RUN_TEST(test_sim_cat_speeds_and_faults);
  RUN_TEST(test_sim_civ_pa);
  RUN_TEST(test_beacon_fingerprint);
  RUN_TEST(test_beacon_source_tag);
  RUN_TEST(test_beacon_scheduler);
  RUN_TEST(test_logger_packet_parses_n1mm_dxlog_opslog);
  RUN_TEST(test_logger_packet_edge_cases);
  RUN_TEST(test_logger_stations_learn_and_channels);
  RUN_TEST(test_logger_stations_without_name_and_radio_numbers);
  RUN_TEST(test_rules_with_run_and_role_conditions);
  RUN_TEST(test_tci_protocol);
  RUN_TEST(test_tci_state_thetis);
  RUN_TEST(test_tci_state_expertsdr3);
  RUN_TEST(test_tci_state_incomplete_greeting);
  RUN_TEST(test_tci_over_does_not_refire);
  RUN_TEST(test_parallel_sources_switch_separately);
  RUN_TEST(test_validator_rule_belongs_to_one_source);
  RUN_TEST(test_tci_to_civ_bridge_value);
  RUN_TEST(test_url_queue_keeps_other_sources);
  RUN_TEST(test_url_queue_keeps_last_job_of_every_channel);
  RUN_TEST(test_switch_faults_per_source);
  RUN_TEST(test_tci_closed_tx_receiver_falls_back);
  RUN_TEST(test_tci_frequency_above_32_bit);
  RUN_TEST(test_poll_cycle_recheck_between_slow_slots);
  RUN_TEST(test_slow_poll_takes_announced_band_change_soon);
  RUN_TEST(test_unconfirmed_transmit_expires);
  RUN_TEST(test_connection_policy_replaceable);
  RUN_TEST(test_retry_gate_any_uptime);
  RUN_TEST(test_firmware_upload_refused_on_trial_and_when_done);
  RUN_TEST(test_rule_engine_resume_order_of_channels);
  RUN_TEST(test_cat_client_keeps_frequency_and_transmit_queries);
  RUN_TEST(test_cat_frequency_length_and_range);
  RUN_TEST(test_cat_client_kenwood_memory_mode);
  RUN_TEST(test_logger_packet_control_characters);
  RUN_TEST(test_sim_civ_selection_switch_keeps_main_and_sub);
  return UNITY_END();
}
