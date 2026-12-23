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
  // Blank out comments and string/char literals (same length, so offsets stay valid): braces in messages and
  // apostrophes in comments ("connection's") must not confuse the matching. One left-to-right pass, so a "//"
  // inside a string stays part of the string.
  const plain = src.replace(/"(\\.|[^"\\])*"|'(\\.|[^'\\\n])*'|\/\/[^\n]*|\/\*[\s\S]*?\*\//g,
    m => (m[0] === '/' ? m.replace(/[^\n]/g, ' ') : m[0] + ' '.repeat(m.length - 2) + m[0]));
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
// The REST API is split by topic (RestApi, ConnectionApi, BridgeApi, BeaconApi; JsonRoutes parses POST bodies).
const restApi = ['RestApi', 'ConnectionApi', 'BridgeApi', 'BeaconApi', 'JsonRoutes'].map(name => read('src/web/' + name + '.cpp')).join('\n');
const ruleJson = read('src/config/RuleJson.cpp');
const httpServer = read('src/web/HttpServer.cpp');
const serialSvc = read('src/serial/SerialConfigService.cpp');
// Request readers shared by the REST API and the USB setup protocol.
const settingsRequests = read('src/config/SettingsRequests.cpp');
const settingsValidator = read('src/config/SettingsValidator.cpp');
// Compiled only into the simulation firmware (BUMBLEBXX_SIMULATION).
const simApi = read('src/sim/SimulationApi.cpp');
const channelsH = read('src/core/Channels.h');
// Firmware update from the web UI (raw chunks, see core/FirmwareUpload.h).
const updateApi = read('src/web/FirmwareUpdateApi.cpp');
const firmwareUploadH = read('src/core/FirmwareUpload.h');

const fn = {
  stateWrite: body(stateJson, /void StateJsonBuilder::write\(/),
  radio: body(stateJson, /void StateJsonBuilder::writeRadio\(/),
  sourceView: body(stateJson, /void writeSourceView\(/),
  getBridge: body(restApi, /void \w+Api::getBridge\(/),
  getBeacon: body(restApi, /void \w+Api::getBeacon\(/),
  getSerialBridge: body(restApi, /void \w+Api::getSerialBridge\(/),
  getSim: body(simApi, /void SimulationApi::getSim\(/),
  fireResult: body(stateJson, /void writeFireResult\(/),
  loggerStations: body(stateJson, /void writeLoggerStations\(/),
  fireHistory: body(stateJson, /void writeFireHistory\(/),
  deviceInfo: body(stateJson, /void writeDeviceInfo\(/),
  systemInfo: body(stateJson, /void writeSystemInfo\(/),
  bandPlan: body(stateJson, /void writeBandPlan\(/),
  writeRules: body(ruleJson, /void writeRules\(/),
  readRule: body(ruleJson, /bool readRule\(/),
  writePlaceholders: body(ruleJson, /void writePlaceholders\(/),
  readPlaceholders: body(ruleJson, /bool readPlaceholders\(/),
  getRules: body(restApi, /void \w+Api::getRules\(/),
  getBackup: body(restApi, /void \w+Api::getBackup\(/),
  getConnection: body(restApi, /void \w+Api::getConnection\(/),
  connectionSource: body(restApi, /void writeSource\(/),
  catModels: body(restApi, /void writeCatModels\(/),
  civModels: body(restApi, /void writeCivModels\(/),
  getSettings: body(restApi, /void \w+Api::getSettings\(/),
  sendOk: body(httpServer, /void HttpRequest::sendOk\(/),
  sendInfo: body(serialSvc, /void SerialConfigService::sendInfo\(/),
  getBridgeSet: body(restApi, /void \w+Api::getBridgeSet\(/),
  getUpdate: body(updateApi, /void FirmwareUpdateApi::getUpdate\(/),
  postUpdate: body(updateApi, /void FirmwareUpdateApi::postUpdate\(/),
};

// CI-V mode names (core/CivProtocol.cpp): kModes = code -> Icom name, kAliases = FlexRadio names -> code.
const civProtocol = read('src/core/CivProtocol.cpp');
const modeTable = name => [...((civProtocol.match(new RegExp(name + String.raw`\[\]\s*=\s*\{([\s\S]*?)\};`)) || [])[1] || '')
  .matchAll(/\{0x([0-9A-Fa-f]+),\s*"([\w-]+)"\}/g)].map(m => ({ code: parseInt(m[1], 16), name: m[2] }));
const civModes = { names: modeTable('kModes'), aliases: modeTable('kAliases') };
if (!civModes.names.length || !civModes.aliases.length) throw new Error('CI-V mode table not found');

const post = name => keys(body(restApi, new RegExp('void \\w+Api::' + name + '\\(')));
// Both bridges read "source" with the shared helper BridgeApi::readSource.
const readsSource = name => (body(restApi, new RegExp('void \\w+Api::' + name + '\\(')).includes('readSource(') ? keys(body(restApi, /bool \w+Api::readSource\(/)) : []);
const serial = name => keys(body(serialSvc, new RegExp('void SerialConfigService::' + name + '\\(')));
// A reader in config/SettingsRequests.cpp; the handler that calls it must really call it.
const reader = (name, handler) => {
  if (!handler.includes(name + '(')) throw new Error('firmware handler does not call ' + name);
  return body(settingsRequests, new RegExp('bool ' + name + '\\('));
};
const handlerOf = (src, pattern) => body(src, new RegExp(pattern));
const postNetwork = handlerOf(restApi, 'void \\w+Api::postNetwork\\('), postAuth = handlerOf(restApi, 'void \\w+Api::postAuth\\(');
const postConnection = handlerOf(restApi, 'void \\w+Api::postConnection\\(');
const setNetwork = handlerOf(serialSvc, 'void SerialConfigService::setNetwork\\('), setFlex = handlerOf(serialSvc, 'void SerialConfigService::setFlex\\(');
const setAuth = handlerOf(serialSvc, 'void SerialConfigService::setAuth\\(');

// Limits of a request (web/HttpServer, web/JsonRoutes, lib/mongoose mongoose_config.h) and the POST content types.
const recvSize = (read('lib/mongoose/src/mongoose_config.h').match(/MG_MAX_RECV_SIZE \((\d+)UL \* (\d+)UL\)/) || []).slice(1).map(Number);
const requestLimits = {
  maxRequest: recvSize[0] * recvSize[1] - Number((read('src/web/HttpServer.h').match(/kMaxRequestBytes = MG_MAX_RECV_SIZE - (\d+)/) || [])[1]),
  maxJsonBody: (m => (m ? Number(m[1]) * Number(m[2]) : NaN))(read('src/web/JsonRoutes.cpp').match(/kMaxJsonBody = (\d+) \* (\d+)/)),
  tooLarge: (read('src/web/JsonRoutes.cpp').match(/sendError\("([^"]+)", 413\)/) || [])[1],
  postTypes: [...((httpServer.match(/const char\* allowed : \{([^}]*)\}/) || [])[1] || '').matchAll(/"([\w\/-]+)"/g)].map(m => m[1]),
  postTypeError: (httpServer.match(/sendError\("([^"]+)", 415\)/) || [])[1],
};
if (!requestLimits.maxRequest || !requestLimits.maxJsonBody || !requestLimits.tooLarge || requestLimits.postTypes.length !== 2 || !requestLimits.postTypeError) {
  throw new Error('firmware request limits not found');
}
if (requestLimits.maxJsonBody >= requestLimits.maxRequest) throw new Error('firmware: kMaxJsonBody must stay below kMaxRequestBytes');
if (!httpServer.includes('"{\\"ok\\":false,\\"error\\":\\"' + requestLimits.tooLarge + '\\"}"')) throw new Error('firmware: early 413 reply not found');

// Web login (config/SettingsValidator.cpp validateAuth).
const authBody = body(settingsValidator, /bool validateAuth\(/);
const authErrors = [...authBody.matchAll(/error = F\("([^"]+)"\)/g)].map(m => m[1]);
if (authErrors.length !== 4) throw new Error('firmware validateAuth messages not found');
const auth = { userLength: authErrors[0], colon: authErrors[1], passwordLength: authErrors[2], characters: authErrors[3] };

// constexpr size_t kName = 123;
const constants = {};
for (const file of ['src/core/Rule.h', 'src/core/Placeholder.h', 'src/core/Slices.h', 'src/core/Channels.h']) {
  for (const m of read(file).matchAll(/constexpr\s+\w+\s+(k\w+)\s*=\s*(\d+)\s*;/g)) constants[m[1]] = Number(m[2]);
}
const need = name => {
  if (!(name in constants)) throw new Error('firmware constant not found: ' + name);
  return constants[name];
};

const bands = [...read('src/core/BandPlan.cpp').matchAll(/\{"(\w+)",\s*(\d+),\s*(\d+)\}/g)]
  .map(m => ({ name: m[1], minHz: Number(m[2]), maxHz: Number(m[3]) }));
if (!bands.length) throw new Error('firmware band plan not found');

// Rule channels per source, as core/Channels.h defines them: Flex slices A.. from bit 0, then CI-V, CAT, logger and TCI.
const names = key => [...((channelsH.match(new RegExp(key + '\\[\\]\\s*=\\s*\\{([^}]*)\\}')) || [])[1] || '').matchAll(/"([\w-]+)"/g)].map(m => m[1]);
const civNames = names('kCivChannelNames');
if (!civNames.length) throw new Error('firmware CI-V channel names not found');
const catNames = names('kCatChannelNames');
if (!catNames.length) throw new Error('firmware serial CAT channel names not found');
const loggerNames = names('kLoggerChannelNames');
if (!loggerNames.length) throw new Error('firmware logger channel names not found');
const tciNames = names('kTciChannelNames');
if (!tciNames.length) throw new Error('firmware TCI channel names not found');
const sliceCount = need('kSliceCount');
const loggerStations = need('kLoggerStations');
const channels = {
  flex: Array.from({ length: sliceCount }, (_, i) => ({ bit: i, name: String.fromCharCode(65 + i) })),
  civ: civNames.map((name, i) => ({ bit: sliceCount + i, name })),
  serial: catNames.map((name, i) => ({ bit: sliceCount + civNames.length + i, name })),
  logger: loggerNames.map((name, i) => ({ bit: sliceCount + civNames.length + catNames.length + i, name })),
  tci: tciNames.map((name, i) => ({ bit: sliceCount + civNames.length + catNames.length + loggerNames.length + i, name })),
};
// sourceKey()/sourceName(): SourceId::X -> key and name shown in the UI, in the order of enum SourceId.
const sourceIds = [...((channelsH.match(/enum class SourceId[^{]*\{([^}]*)\}/) || [])[1] || '').matchAll(/(\w+)\s*(?:=\s*\d+)?\s*(?:,|$|\/)/g)].map(m => m[1]);
const sourceTexts = signature => Object.fromEntries([...body(channelsH, signature).matchAll(/((?:case SourceId::\w+:\s*|default:\s*)+)return "([^"]+)";/g)]
  .flatMap(m => [...m[1].matchAll(/SourceId::(\w+)/g)].map(id => [id[1], m[2]])));
const sourceKeys = sourceTexts('sourceKey('), sourceNames = sourceTexts('sourceName(');
const sources = sourceIds.filter(id => sourceKeys[id]).map(id => ({ key: sourceKeys[id], name: sourceNames[id] }));
if (sources.length !== Object.keys(channels).length || sources.some(s => !s.name || !channels[s.key])) throw new Error('firmware source keys and names not found');
// writeSourceView(): how the UI names channels and antennas per source ("rig" = CI-V and serial CAT).
const rigLine = fn.sourceView.match(/const bool rig = ([^;]+);/);
if (!rigLine || !/SourceId::Civ/.test(rigLine[1]) || !/SourceId::Cat/.test(rigLine[1])) throw new Error('firmware writeSourceView: rig sources not found');
if (!/const bool logger = source == SourceId::Logger;/.test(fn.sourceView) || !/const bool tci = source == SourceId::Tci;/.test(fn.sourceView)) throw new Error('firmware writeSourceView: logger source not found');
const wordLine = fn.sourceView.match(/"channelWord"\] = logger \? "(\w+)" : rig \|\| tci \? "(\w+)" : "(\w+)"/);
const antLine = fn.sourceView.match(/"antennaMode"\] = tci \? "(\w+)" : rig \|\| logger \? "(\w+)" : "(\w+)"/);
if (!wordLine || !antLine || !/"tagConditions"\] = logger;/.test(fn.sourceView)) throw new Error('firmware writeSourceView: fields not found');
const view = {
  flex: { channelWord: wordLine[3], antennaMode: antLine[3], tagConditions: false },
  civ: { channelWord: wordLine[2], antennaMode: antLine[2], tagConditions: false },
  serial: { channelWord: wordLine[2], antennaMode: antLine[2], tagConditions: false },
  logger: { channelWord: wordLine[1], antennaMode: antLine[2], tagConditions: true },
  tci: { channelWord: wordLine[2], antennaMode: antLine[1], tagConditions: false },
};

// Icom rig models (core/CivModels.cpp): key, name, default address, Main/Sub, antennas.
const civDefaultRig = parseInt((civProtocolH => (civProtocolH.match(/kDefaultRig\s*=\s*0x([0-9A-Fa-f]+)/) || [])[1])(read('src/core/CivProtocol.h')), 16);
const civModels = [...read('src/core/CivModels.cpp').matchAll(
  /\{CivModelId::\w+,\s*"(\w+)",\s*"([^"]+)",\s*(?:0x([0-9A-Fa-f]+)|civ::kDefaultRig),\s*(true|false),\s*(\d+)\}/g)]
  .map(m => ({ key: m[1], name: m[2], address: m[3] ? parseInt(m[3], 16) : civDefaultRig, mainSub: m[4] === 'true', antennas: Number(m[5]) }));
if (!civModels.length || Number.isNaN(civDefaultRig)) throw new Error('firmware CI-V model table not found');

// Serial CAT rig models (core/CatModels.cpp): the fields RestApi writeCatModels() reports.
const catModelsCpp = read('src/core/CatModels.cpp');
const catStrings = Object.fromEntries([...catModelsCpp.matchAll(/constexpr const char\* (k\w+) = "([^"]*)";/g)].map(m => [m[1], m[2]]));
const catModels = [...catModelsCpp.matchAll(
  /\{CatModelId::\w+,\s*"(\w+)",\s*"([^"]+)",\s*F::(\w+),\s*D::\w+,\s*M::\w+,\s*A::\w+,\s*(\d+),\s*(?:true|false),\s*(?:true|false),\s*(true|false),\s*(\d+),\s*(\d+),\s*(true|false),\s*(nullptr|k\w+)\}/g)]
  .map(m => ({
    key: m[1], name: m[2], family: m[3].toLowerCase(), maxBaud: Number(m[7]), stopBits: Number(m[6]), antennas: Number(m[4]),
    readsTransmit: m[5] === 'true', handshake: m[8] === 'true', handshakeMenu: m[9] === 'nullptr' ? '' : catStrings[m[9]],
  }));
if (!catModels.length || catModels.some(m => m.handshakeMenu === undefined)) throw new Error('firmware serial CAT model table not found');
// Mode table per CAT model (M::Name -> kName in core/CatProtocol.cpp) and the alias list of cat::modeCode().
const catProtocol = read('src/core/CatProtocol.cpp');
const catModelTable = Object.fromEntries([...catModelsCpp.matchAll(/\{CatModelId::\w+,\s*"(\w+)",[^}]*?M::(\w+)/g)].map(m => [m[1], m[2]]));
const catTables = Object.fromEntries([...catProtocol.matchAll(/constexpr Mode k(\w+)\[\]\s*=\s*\{([\s\S]*?)\};/g)]
  .map(m => [m[1], [...m[2].matchAll(/\{'(\w)',\s*"([\w-]+)"\}/g)].map(x => ({ code: x[1], name: x[2] }))]));
const catAliases = [...((catProtocol.match(/kAliases\[\]\s*=\s*\{([\s\S]*?)\n\};/) || [])[1] || '').matchAll(/\{"([\w-]+)",\s*\{([^}]*)\}\}/g)]
  .map(m => ({ from: m[1], to: [...m[2].matchAll(/"([\w-]+)"/g)].map(x => x[1]) }));
if (!catAliases.length || catModels.some(m => !catTables[catModelTable[m.key]])) throw new Error('firmware CAT mode tables not found');
// cat::modeCode() then cat::modeName(): the model's name for a source mode name, '' when it has none.
const catModeName = (modelKey, name) => {
  const table = catTables[catModelTable[modelKey]];
  const found = n => table.find(e => e.name === n);
  if (found(name)) return name;
  for (const alias of catAliases.filter(a => a.from === name)) {
    const to = alias.to.find(found);
    if (to) return to;
  }
  return '';
};
// core/BridgeCommand bridgeModeName(): every RTTY variant reaches the bridges as "RTTY".
const rttyVariants = [...((read('src/core/BridgeCommand.cpp').match(/kRtty\[\]\s*=\s*\{([^}]*)\}/) || [])[1] || '').matchAll(/"([\w-]+)"/g)].map(m => m[1]);
if (!rttyVariants.length) throw new Error('firmware RTTY variants not found');
const bridgeModeName = name => (rttyVariants.includes(name) ? 'RTTY' : name);
// Mode names the URL command accepts (core/BridgeCommand knownMode): CI-V names/aliases or any CAT table entry/alias.
const catModeNames = new Set([...Object.values(catTables).flat().map(e => e.name), ...catAliases.map(a => a.from)]);

// Load shedding while the heap is low (core/ConnectionPolicy.h, web/HttpServer.cpp).
const policyH = read('src/core/ConnectionPolicy.h');
const shedding = {
  maxBody: Number((policyH.match(/kMaxBodyWhileShedding\s*=\s*(\d+)/) || [])[1]),
  error: (httpServer.match(/refuseBody[\s\S]*?sendError\("([^"]+)", 503\)/) || [])[1],
};
if (!shedding.maxBody || !shedding.error) throw new Error('firmware load shedding constants not found');

// Firmware update: chunk size and image checks (core/FirmwareUpload.h).
const update = {
  maxChunk: Number((firmwareUploadH.match(/kMaxChunk\s*=\s*(\d+)/) || [])[1]),
  marker: (firmwareUploadH.match(/kFirmwareMarker\[\]\s*=\s*"([^"]+)"/) || [])[1],
  magic: parseInt((firmwareUploadH.match(/kEsp32ImageMagic\s*=\s*0x([0-9A-Fa-f]+)/) || [])[1], 16),
};
if (!update.maxChunk || !update.marker || Number.isNaN(update.magic)) throw new Error('firmware update constants not found');

module.exports = {
  civModels,
  catModels,
  catModeName,
  catModeNames,
  bridgeModeName,
  shedding,
  update,
  requestLimits,
  auth,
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
  sources,
  loggerStations,
  view,

  // 'GET /api/state', 'POST /api/rules', ...
  routes: [
    ...[...restApi.matchAll(/\b(get|post)\("(\/api\/[\w\/-]+)"/g)].map(m => m[1].toUpperCase() + ' ' + m[2]),
    ...[...restApi.matchAll(/onPublic\("(GET|POST)", "(\/api\/[\w\/-]+)"/g)].map(m => m[1] + ' ' + m[2]),
    ...[...updateApi.matchAll(/\.on\("(GET|POST)", "(\/api\/[\w\/-]+)"/g)].map(m => m[1] + ' ' + m[2]),
  ].sort(),
  // Routes that answer without login (HttpServer::onPublic).
  publicRoutes: [...restApi.matchAll(/onPublic\("(GET|POST)", "(\/api\/[\w\/-]+)"/g)].map(m => m[1] + ' ' + m[2]).sort(),
  civModes,
  // Routes only the simulation firmware has.
  simRoutes: [...simApi.matchAll(/\.on\("(GET|POST)", "(\/api\/[\w-]+)"/g)].map(m => m[1] + ' ' + m[2]).sort(),

  // Field names of every response (flat: nesting is ignored).
  response: {
    // stations (writeLoggerStations) is written only for the logger, i.e. while it is on: see stateLogger.
    state: keys(fn.stateWrite, fn.radio, fn.sourceView, fn.fireResult).filter(k => k !== 'stations'),
    stateLogger: keys(fn.stateWrite, fn.radio, fn.sourceView, fn.fireResult, fn.loggerStations),
    rules: keys(fn.getRules, fn.sourceView, fn.bandPlan, fn.writePlaceholders, fn.writeRules),
    fires: keys(fn.fireHistory, fn.fireResult),
    connection: keys(fn.getConnection, fn.connectionSource, fn.catModels, fn.civModels),
    bridge: keys(fn.getBridge),
    beacon: keys(fn.getBeacon),
    serialBridge: keys(fn.getSerialBridge),
    bridgeSet: keys(fn.getBridgeSet),
    sim: keys(fn.getSim),
    settings: keys(fn.getSettings, fn.deviceInfo, fn.systemInfo),
    backup: keys(fn.getBackup, fn.writePlaceholders, fn.writeRules),
    ok: keys(fn.sendOk),
    serialInfo: keys(fn.sendInfo, fn.deviceInfo),
    update: keys(fn.getUpdate),
    updateChunk: keys(fn.postUpdate),
  },

  // Field names the firmware reads from request bodies.
  request: {
    rule: keys(fn.readRule),
    placeholder: keys(fn.readPlaceholders),
    network: keys(postNetwork, reader('applyNetworkRequest', postNetwork)),
    connection: keys(postConnection, reader('readFlexRequest', postConnection), reader('readCivRequest', postConnection),
      reader('readCatRequest', postConnection), reader('readLoggerRequest', postConnection), reader('readTciRequest', postConnection)),
    bridge: [...new Set([...post('postBridge'), ...readsSource('postBridge')])].sort(),
    beacon: post('postBeacon'),
    serialBridge: [...new Set([...post('postSerialBridge'), ...readsSource('postSerialBridge')])].sort(),
    // Query parameters of GET /api/bridge/set.
    bridgeSet: [...fn.getBridgeSet.matchAll(/param\("(\w+)"/g)].map(m => m[1]).sort(),
    sim: keys(body(simApi, /void SimulationApi::postSim\(/)),
    auth: keys(postAuth, reader('applyAuthRequest', postAuth)),
    options: post('postOptions'),
    fire: post('postFire'),
    factoryReset: post('postFactoryReset'),
    serialNetwork: keys(setNetwork, reader('applyNetworkRequest', setNetwork)),
    serialFlex: keys(setFlex, reader('readFlexRequest', setFlex)),
    serialAuth: keys(setAuth, reader('applyAuthRequest', setAuth)),
    // Query parameters of POST /api/update (the body is the raw chunk).
    update: [...fn.postUpdate.matchAll(/number\(request, "(\w+)"/g)].map(m => m[1]).sort(),
  },

  serialCommands: [...serialSvc.matchAll(/strcmp\(command, "(\w+)"\)/g)].map(m => m[1]).sort(),
  // sendOk("setNetwork", true) -> {setNetwork: true}
  // POST /api/bridge and /api/serial-bridge reboot exactly when "enabled" changes (web/BridgeApi.cpp saveAndAnswer).
  bridgeRebootsOnToggle: /const bool enabledChanged = enabled != settings\.enabled;[\s\S]*const bool enabledChanged = enabled != settings\.enabled;/.test(restApi)
    && /request\.sendOk\(enabledChanged\)/.test(restApi),
  serialReboots: Object.fromEntries([...serialSvc.matchAll(/sendOk\("(\w+)",\s*(true|false)\)/g)].map(m => [m[1], m[2] === 'true'])),
  // What the backup endpoint insists on when restoring.
  backup: {
    type: (restApi.match(/body\["type"\] != "([\w-]+)"/) || [])[1],
    // Every version it takes; the last one is what GET /api/backup writes.
    versions: [...restApi.matchAll(/body\["version"\] != (\d+)/g)].map(m => Number(m[1])),
    version: Number((fn.getBackup.match(/\["version"\] = (\d+)/) || [])[1]),
    error: (restApi.match(/"(Not a Bumblebxx backup[^"]*)"/) || [])[1],
  },
  factoryResetWord: (restApi.match(/body\["confirm"\] != "(\w+)"/) || [])[1],
  // Requests that restart the device are refused with this text while a new firmware is on trial (web/TrialGuard.h).
  trialRestartError: (read('src/web/TrialGuard.h').match(/kTrialRestartError\[\] = "([^"]+)"/) || [])[1],
};
