// Reads the firmware sources (C++) and extracts everything the web UI depends on: JSON field names of
// every endpoint, request fields, routes, serial commands, limits and the band plan.
// The mock device takes its constants from here and tests/contract.spec.js compares the mock against it,
// so a firmware change shows up as a failing contract test instead of a silently stale mock.
const fs = require('fs');
const path = require('path');

const root = path.resolve(__dirname, '../..');
const read = rel => fs.readFileSync(path.join(root, rel), 'utf8');

// Text of the {...} block of the first function whose header matches `signature`.
function body(src, signature) {
  const start = typeof signature === 'string' ? src.indexOf(signature) : src.search(signature);
  if (start < 0) throw new Error('firmware function not found: ' + signature);
  // Blank out string/char literals so braces inside messages do not confuse the matching.
  const plain = src.replace(/"(\\.|[^"\\])*"|'(\\.|[^'\\])*'/g, m => m[0] + ' '.repeat(m.length - 2) + m[0]);
  const open = plain.indexOf('{', start);
  let depth = 0;
  for (let i = open; i < plain.length; i++) {
    if (plain[i] === '{') depth++;
    else if (plain[i] === '}' && --depth === 0) return src.slice(open, i + 1);
  }
  throw new Error('unbalanced braces after ' + signature);
}

// All ["name"] subscripts, plus names listed in "for (const char* key : {...})" loops.
function keys(...texts) {
  const out = new Set();
  for (const text of texts) {
    for (const m of text.matchAll(/\["(\w+)"\]/g)) out.add(m[1]);
    for (const loop of text.matchAll(/const char\* key : \{([^}]*)\}/g)) {
      for (const m of loop[1].matchAll(/"(\w+)"/g)) out.add(m[1]);
    }
  }
  return [...out].sort();
}

const stateJson = read('src/web/StateJson.cpp');
const restApi = read('src/web/RestApi.cpp');
const ruleJson = read('src/config/RuleJson.cpp');
const httpServer = read('src/web/HttpServer.cpp');
const serialSvc = read('src/serial/SerialConfigService.cpp');
// Compiled only into the simulation firmware (BUMBLEBXX_SIMULATION).
const simApi = read('src/sim/SimulationApi.cpp');
const channelsH = read('src/core/Channels.h');

const fn = {
  stateWrite: body(stateJson, /void StateJsonBuilder::write\(/),
  sourceView: body(stateJson, /void writeSourceView\(/),
  getBridge: body(restApi, /void RestApi::getBridge\(/),
  getSim: body(simApi, /void SimulationApi::getSim\(/),
  fireResult: body(stateJson, /void writeFireResult\(/),
  fireHistory: body(stateJson, /void writeFireHistory\(/),
  deviceInfo: body(stateJson, /void writeDeviceInfo\(/),
  systemInfo: body(stateJson, /void writeSystemInfo\(/),
  bandPlan: body(stateJson, /void writeBandPlan\(/),
  writeRules: body(ruleJson, /void writeRules\(/),
  readRule: body(ruleJson, /bool readRule\(/),
  writePlaceholders: body(ruleJson, /void writePlaceholders\(/),
  readPlaceholders: body(ruleJson, /bool readPlaceholders\(/),
  getRules: body(restApi, /void RestApi::getRules\(/),
  getBackup: body(restApi, /void RestApi::getBackup\(/),
  getConnection: body(restApi, /void RestApi::getConnection\(/),
  getSettings: body(restApi, /void RestApi::getSettings\(/),
  sendOk: body(httpServer, /void HttpRequest::sendOk\(/),
  sendInfo: body(serialSvc, /void SerialConfigService::sendInfo\(/),
};

const post = name => keys(body(restApi, new RegExp('void RestApi::' + name + '\\(')));
const serial = name => keys(body(serialSvc, new RegExp('void SerialConfigService::' + name + '\\(')));

// constexpr size_t kName = 123;
const constants = {};
for (const file of ['src/core/Rule.h', 'src/core/Placeholder.h', 'src/core/Slices.h']) {
  for (const m of read(file).matchAll(/constexpr\s+\w+\s+(k\w+)\s*=\s*(\d+)\s*;/g)) constants[m[1]] = Number(m[2]);
}
const need = name => {
  if (!(name in constants)) throw new Error('firmware constant not found: ' + name);
  return constants[name];
};

const bands = [...read('src/core/BandPlan.cpp').matchAll(/\{"(\w+)",\s*(\d+),\s*(\d+)\}/g)]
  .map(m => ({ name: m[1], minHz: Number(m[2]), maxHz: Number(m[3]) }));
if (!bands.length) throw new Error('firmware band plan not found');

// Rule channels per source, as core/Channels.h defines them: Flex slices A.. from bit 0, then the CI-V channels.
const civNames = [...((channelsH.match(/kCivChannelNames\[\]\s*=\s*\{([^}]*)\}/) || [])[1] || '').matchAll(/"(\w+)"/g)].map(m => m[1]);
if (!civNames.length) throw new Error('firmware CI-V channel names not found');
const sliceCount = need('kSliceCount');
const channels = {
  flex: Array.from({ length: sliceCount }, (_, i) => ({ bit: i, name: String.fromCharCode(65 + i) })),
  civ: civNames.map((name, i) => ({ bit: sliceCount + i, name })),
};
// writeSourceView(): how the UI names channels and antennas per source.
const viewField = name => {
  const m = fn.sourceView.match(new RegExp('"' + name + '"\\] = civ \\? "(\\w+)" : "(\\w+)"'));
  if (!m) throw new Error('firmware writeSourceView: ' + name + ' not found');
  return { civ: m[1], flex: m[2] };
};
const word = viewField('channelWord'), antenna = viewField('antennaMode');
const view = {
  flex: { channelWord: word.flex, antennaMode: antenna.flex },
  civ: { channelWord: word.civ, antennaMode: antenna.civ },
};

module.exports = {
  limits: {
    maxRules: need('kMaxRules'),
    maxUrlLength: need('kMaxRuleUrlLength'),
    maxExpandedUrlLength: need('kMaxUrlLength'),
    maxPlaceholders: need('kMaxPlaceholders'),
    maxPlaceholderName: need('kMaxPlaceholderName'),
    maxPlaceholderValue: need('kMaxPlaceholderValue'),
    sliceCount,
  },
  bands,
  channels,
  view,

  // 'GET /api/state', 'POST /api/rules', ...
  routes: [...restApi.matchAll(/\b(get|post)\("(\/api\/[\w-]+)"/g)].map(m => m[1].toUpperCase() + ' ' + m[2]).sort(),
  // Routes only the simulation firmware has.
  simRoutes: [...simApi.matchAll(/\.on\("(GET|POST)", "(\/api\/[\w-]+)"/g)].map(m => m[1] + ' ' + m[2]).sort(),

  // Field names of every response (flat: nesting is ignored).
  response: {
    state: keys(fn.stateWrite, fn.sourceView, fn.fireResult),
    rules: keys(fn.getRules, fn.sourceView, fn.bandPlan, fn.writePlaceholders, fn.writeRules),
    fires: keys(fn.fireHistory, fn.fireResult),
    connection: keys(fn.getConnection),
    bridge: keys(fn.getBridge),
    sim: keys(fn.getSim),
    settings: keys(fn.getSettings, fn.deviceInfo, fn.systemInfo),
    backup: keys(fn.getBackup, fn.writePlaceholders, fn.writeRules),
    ok: keys(fn.sendOk),
    serialInfo: keys(fn.sendInfo, fn.deviceInfo),
  },

  // Field names the firmware reads from request bodies.
  request: {
    rule: keys(fn.readRule),
    placeholder: keys(fn.readPlaceholders),
    network: post('postNetwork'),
    connection: post('postConnection'),
    bridge: post('postBridge'),
    sim: keys(body(simApi, /void SimulationApi::postSim\(/)),
    auth: post('postAuth'),
    options: post('postOptions'),
    fire: post('postFire'),
    factoryReset: post('postFactoryReset'),
    serialNetwork: serial('setNetwork'),
    serialFlex: serial('setFlex'),
    serialAuth: serial('setAuth'),
  },

  serialCommands: [...serialSvc.matchAll(/strcmp\(command, "(\w+)"\)/g)].map(m => m[1]).sort(),
  // sendOk("setNetwork", true) -> {setNetwork: true}
  serialReboots: Object.fromEntries([...serialSvc.matchAll(/sendOk\("(\w+)",\s*(true|false)\)/g)].map(m => [m[1], m[2] === 'true'])),
  // What the backup endpoint insists on when restoring.
  backup: {
    type: (restApi.match(/body\["type"\] != "([\w-]+)"/) || [])[1],
    version: Number((restApi.match(/body\["version"\] != (\d+)/) || [])[1]),
  },
  factoryResetWord: (restApi.match(/body\["confirm"\] != "(\w+)"/) || [])[1],
};
