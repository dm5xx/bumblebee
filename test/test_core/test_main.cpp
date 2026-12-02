#include <unity.h>

#include <string>
#include <vector>

#include "core/BandPlan.h"
#include "core/FireHistory.h"
#include "core/FrequencyFormat.h"
#include "core/HttpUrl.h"
#include "core/RuleEngine.h"
#include "core/RuleValidator.h"
#include "core/SwitchSequencer.h"
#include "radio/FlexProtocol.h"

using namespace bumblebee;

namespace {

class RecordingTrigger : public IUrlTrigger {
 public:
  void fire(const std::string& url, const FireOrigin& origin) override {
    fired.push_back(url);
    origins.push_back(origin);
  }
  void switchTo(const SwitchJob& job) override {
    fired.push_back(job.onUrl);
    origins.push_back(FireOrigin{job.rule, job.slice, false});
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
  TEST_ASSERT_TRUE(validateRules(rules, error, false, list));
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
  TEST_ASSERT_TRUE(validateRules(bandRules(), error, true));
  RuleList partial = {{14000000, 14100000, "http://x"}};
  TEST_ASSERT_FALSE(validateRules(partial, error, true));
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
  engine.onSourceLost();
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
  RuleList separate = {{14000000, 14350000, "http://a", sliceBit(0)}, {14000000, 14350000, "http://b", sliceBit(1)}};
  TEST_ASSERT_TRUE(validateRules(separate, error));
  RuleList shared = {{14000000, 14350000, "http://a", sliceBit(0) | sliceBit(1)}, {14100000, 14200000, "http://b", sliceBit(1)}};
  TEST_ASSERT_FALSE(validateRules(shared, error));
  RuleList unknown = {{14000000, 14350000, "http://a", 0x10}};
  TEST_ASSERT_FALSE(validateRules(unknown, error));
}

void test_engine_rule_only_for_checked_slices() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules({{14000000, 14350000, "http://x/20m", sliceBit(1)}}, 0);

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
  for (Rule& rule : rules) rule.sliceMask = sliceBit(0) | sliceBit(1);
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
  engine.onSliceLost(0);
  TEST_ASSERT_EQUAL(RuleEngine::kNoRule, engine.activeRule(0));
  engine.onFrequency(0, 14074000, 1000);
  engine.tick(1600);
  TEST_ASSERT_EQUAL(2, trigger.fired.size());
}

void test_validator_antennas() {
  std::string error;
  RuleList rules = {{14000000, 14350000, "http://a", sliceBit(0), "", "ANT2", "XVTA"}};
  TEST_ASSERT_TRUE(validateRules(rules, error));
  rules[0].rxAntenna = "ANT 2";
  TEST_ASSERT_FALSE(validateRules(rules, error));
  // Different antennas do not make overlapping ranges of the same slice valid.
  RuleList overlap = {{14000000, 14350000, "http://a", sliceBit(0), "", "ANT1", ""},
                      {14000000, 14350000, "http://b", sliceBit(0), "", "ANT2", ""}};
  TEST_ASSERT_FALSE(validateRules(overlap, error));
}

void test_engine_antenna_change_fires() {
  RecordingTrigger trigger;
  RuleEngine engine(trigger, 500);
  engine.setRules({{14000000, 14350000, "http://x/ant2", sliceBit(0), "", "ANT2", ""}}, 0);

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

  engine.setTransmitting(true);
  engine.onFrequency(0, 14074000, 0);
  engine.tick(600);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());
  TEST_ASSERT_TRUE(engine.holding());
  TEST_ASSERT_EQUAL(0, engine.activeRule(0));

  engine.setTransmitting(false);
  TEST_ASSERT_FALSE(engine.holding());
  engine.tick(1200);
  TEST_ASSERT_EQUAL(0, trigger.fired.size());

  engine.setHotSwitchProtect(false);
  engine.setTransmitting(true);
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
