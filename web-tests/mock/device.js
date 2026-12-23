// Stateful mock of the Bumblebxx device: REST API (/api/*) and the live WebSocket (/ws).
// Tests mutate `dev` (rules, radio, settings, ...) before the page loads, or afterwards followed by dev.push().

const fw = require('./firmware');

// Limits and the band plan come straight from the firmware sources, so the mock cannot drift from them.
const BANDS = fw.bands;
const bandName = hz => (BANDS.find(b => hz >= b.minHz && hz <= b.maxHz) || { name: '' }).name;

const RELAY = 'http://192.168.0.104:59';
const HOSTNAME_ERROR = "Hostname must be 1-63 letters, digits or '-', not starting or ending with '-'";

// Live radio state per source, as the firmware reports it.
const flexRadio = () => ({
  source: 'FlexRadio', tag: 'FLEX', ...fw.view.flex, link: 'connected', rxAntennas: 'ANT1,ANT2', txAntennas: 'ANT1,ANT2', ptt: false,
  slices: [
    { index: 0, name: 'A', tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'DIGU', rxAnt: 'ANT1', txAnt: 'ANT1', band: '20m', activeRule: 0 },
    { index: 1, name: 'B', tx: false, hasFrequency: true, frequencyHz: 7100000, mode: 'LSB', rxAnt: 'ANT2', txAnt: 'ANT2', band: '40m', activeRule: 1 },
  ],
});
// The rig model decides what CI-V reports (core/CivRigClient): Sub only with Main/Sub, antennas ANT1..ANTn.
const civModel = key => fw.civModels.find(m => m.key === key) || fw.civModels[0];
const civChannels = key => (civModel(key).mainSub ? fw.channels.civ : fw.channels.civ.slice(0, 1));
const civRadio = key => {
  const model = civModel(key);
  const antennas = Array.from({ length: model.antennas }, (_, i) => 'ANT' + (i + 1)).join(',');
  const ant = model.antennas ? 'ANT1' : '';
  return {
    source: 'Icom CI-V', tag: 'CIV', ...fw.view.civ, link: 'connected', rxAntennas: antennas, txAntennas: antennas, ptt: false,
    slices: [
      { index: 0, name: fw.channels.civ[0].name, tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'USB', rxAnt: ant, txAnt: ant, band: '20m', activeRule: -1 },
      ...model.mainSub ? [{ index: 1, name: fw.channels.civ[1].name, tx: false, hasFrequency: true, frequencyHz: 7074000, mode: 'LSB', rxAnt: ant, txAnt: ant, band: '40m', activeRule: -1 }] : [],
    ],
  };
};
// Serial CAT (core/CatRigClient): VFO A and B; antenna ANT1 where the model reports one.
const catModel = key => fw.catModels.find(m => m.key === key) || fw.catModels[0];
const catRadio = key => {
  const model = catModel(key);
  const antennas = Array.from({ length: model.antennas }, (_, i) => 'ANT' + (i + 1)).join(',');
  const ant = model.antennas ? 'ANT1' : '';
  return {
    source: 'Serial CAT', tag: 'CAT', ...fw.view.serial, link: 'connected', rxAntennas: antennas, txAntennas: antennas, ptt: false,
    slices: [
      { index: 0, name: fw.channels.serial[0].name, tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'USB', rxAnt: ant, txAnt: ant, band: '20m', activeRule: -1 },
      { index: 1, name: fw.channels.serial[1].name, tx: false, hasFrequency: true, frequencyHz: 7074000, mode: 'LSB', rxAnt: ant, txAnt: ant, band: '40m', activeRule: -1 },
    ],
  };
};
// Contest logger (radio/LoggerSource, core/LoggerStations): per station slot Radio 1, Radio 2 and the TX radio.
// Station 1 = an N1MM PC in SO2R (radio 2 transmits, running), station 2 = a DXLog Mult station (radio 1, S&P).
// Radio 2 of station 2 was never heard: closed, so the firmware leaves it out of the slices.
const loggerSlice = (index, freq, mode, tx, run, role, ant) => ({
  index, name: fw.channels.logger[index].name, tx, hasFrequency: freq > 0, frequencyHz: freq, mode, rxAnt: ant, txAnt: ant,
  band: bandName(freq), activeRule: -1, run, role,
});
const loggerRadio = () => ({
  source: 'Contest logger', tag: 'LOG', ...fw.view.logger, link: 'connected', rxAntennas: '', txAntennas: '', ptt: false,
  slices: [
    loggerSlice(0, 14025000, 'CW', false, 'run', '', '1'),
    loggerSlice(1, 21025000, 'CW', true, 'run', '', '2'),
    loggerSlice(2, 21025000, 'CW', true, 'run', '', '2'),
    loggerSlice(3, 7010000, 'CW', true, 'sp', 'M', '0'),
    loggerSlice(5, 7010000, 'CW', true, 'sp', 'M', '0'),
  ],
  // writeLoggerStations: the two slots first, then stations heard but not followed (slot 0, refused).
  stations: [
    { slot: 1, id: 'CONTEST-PC1', ip: '192.168.1.21', app: 'N1MM', ageS: 2, activeRadio: 2, radios: [3, 2], refused: false },
    { slot: 2, id: 'STN2', ip: '192.168.1.22', app: 'DXLog', ageS: 5, activeRadio: 1, radios: [5, null], refused: false },
    { slot: 0, id: 'STN3', ip: '192.168.1.23', app: 'DXLog', ageS: 9, activeRadio: 0, radios: [], refused: true },
  ],
});
// TCI (radio/TciRadioSource, core/TciRigState): receiver 1 and 2 with VFO A and B, no antenna. Thetis with split off:
// VFO B of both receivers is closed.
const tciRadio = () => ({
  source: 'TCI', tag: 'TCI', ...fw.view.tci, link: 'connected', rxAntennas: '', txAntennas: '', ptt: false,
  slices: [
    { index: 0, name: fw.channels.tci[0].name, tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'DIGU', rxAnt: '', txAnt: '', band: '20m', activeRule: -1 },
    { index: 2, name: fw.channels.tci[2].name, tx: false, hasFrequency: true, frequencyHz: 7074000, mode: 'LSB', rxAnt: '', txAnt: '', band: '40m', activeRule: -1 },
  ],
});
const SOURCES = fw.sources.map(s => s.key);
const RUNS = ['', 'run', 'sp'], ROLES = ['', 'R', 'M', 'R1', 'R2', 'R+'];
const BAUDS = [4800, 9600, 19200, 38400, 57600, 115200];
const SIM_FAULTS = [{ id: 'none', name: 'None (clean line, real baud rate timing)' }, { id: 'noise', name: 'Interference (1 % of the bytes damaged or lost)' }];
const SCENARIOS = [{ id: 'bands', name: 'Band change (next band every 3 s)' }, { id: 'tune', name: 'Tuning (5 kHz steps every 0.5 s)' }];

// options.simulation: the device runs the simulation firmware (env wt32_eth01_sim) and has /api/sim.
function makeDevice(options = {}) {
  const dev = {
    simBuild: !!options.simulation,
    // Sources that are on (key -> live state of /api/state "radios"); a source that is off does not exist here.
    // dev.source / dev.radio are the first one, dev.useSource(key) switches to a single one, dev.useSources([...]) to several.
    radios: { flex: flexRadio() },
    calls: [],          // every API call: {path, method, body}
    fail: {},           // '/api/x' or 'POST /api/x' -> error text (answers HTTP 400 {ok:false,error})
    sockets: [],
    wsEnabled: true,
    shedding: false,          // heap low (core/HeapGuard): large POSTs answer 503, no new live connections
    lowMemoryRestart: false,  // this boot follows the planned low-memory restart
    saveFailed: false,        // the last flash write of settings or rules failed (config/PersistenceService)
    switchFault: null,        // makeFire({...}) of a rule call that failed also when repeated (net/HttpUrlTrigger)
    uptimeS: 1000,
    fireSeq: 1,

    // /api/rules
    bands: BANDS,
    maxRules: fw.limits.maxRules,
    frequencyRules: true,
    maxUrlLength: fw.limits.maxUrlLength,
    limits: {
      maxPlaceholders: fw.limits.maxPlaceholders, maxPlaceholderName: fw.limits.maxPlaceholderName,
      maxPlaceholderValue: fw.limits.maxPlaceholderValue, maxExpandedUrlLength: fw.limits.maxExpandedUrlLength,
    },
    placeholders: [{ name: 'relay', value: RELAY }],
    rules: [
      { minHz: 14000000, maxHz: 14350000, url: '[relay]/set1/0/1', offUrl: '[relay]/set1/0/0', sliceMask: 1, rxAnt: '', txAnt: '', run: '', role: '' },
      { minHz: 7000000, maxHz: 7200000, url: 'http://10.0.0.5/40m', offUrl: '', sliceMask: 3, rxAnt: 'ANT1', txAnt: '', run: '', role: '' },
    ],

    // /api/state
    network: { state: 'connected', ip: '192.168.1.50' },
    hotSwitch: { enabled: true, holding: false },

    // /api/fires
    fires: { uptimeS: 1000, recent: [], urls: {} },

    // /api/connection
    connection: {
      host: '192.168.0.118', port: 4992,
      tci: { host: '', port: 50001 },
      // available: the device has the serial interface of that source (or simulates the rig); tests of the normal
      // firmware without interface set it to false.
      civ: { model: 'generic', rigAddress: 0x94, controllerAddress: 0xE0, baud: 19200, pollMs: 200, available: true },
      civModels: fw.civModels,
      // Firmware defaults (config/Settings.h CatSettings).
      serial: { model: 'ftdx10', baud: 9600, stopBits: 2, pollMs: 200, autoInfo: false, available: true },
      serialModels: fw.catModels,
      // Firmware defaults (config/Settings.h LoggerSettings): N1MM port, both slots free (learnt from the first packets).
      logger: { port: 12060, stations: ['', ''] },
    },
    // Connection details per source ("info" of /api/connection "sources").
    info: { flex: [['Radio', 'FLEX-6600'], ['Firmware', 'v3.5.9'], ['Slices', '2']] },

    // /api/bridge
    bridge: {
      enabled: false, source: 'flex', model: 'generic', address: 0x94, baud: 19200, intervalS: 1, running: false, reason: 'off', interface: '',
      hasFrequency: false, frequencyHz: 0, mode: '', framesSent: 0, pollsAnswered: 0, urlCommand: false,
    },

    // /api/serial-bridge (defaults: config/Settings.h SerialBridgeSettings)
    serialBridge: {
      enabled: false, source: 'flex', model: 'ftdx10', baud: 9600, stopBits: 2, intervalS: 1, running: false, reason: 'off', interface: '',
      hasFrequency: false, frequencyHz: 0, mode: '', messagesSent: 0, pollsAnswered: 0, urlCommand: false,
    },

    // /api/beacon (defaults: config/Settings.h BeaconSettings); beaconSent = packets sent (live state "beacon.sent").
    beacon: {
      enabled: false, address: '255.255.255.255', port: 14555, cooldownS: 2, heartbeatS: 60,
      band: false, antennas: false, tx: false, pttIsChange: false,
    },
    beaconSent: 0,

    // /api/sim (simulation firmware only)
    sim: { enabled: false, scenario: '', scenarios: SCENARIOS, fault: 'none', faults: SIM_FAULTS, collisions: 0, damaged: 0, overruns: 0 },

    // /api/update (web/FirmwareUpdateApi.cpp). updateRebootPolls: GET answers that still say "done" before the
    // mock "restarts" into the uploaded firmware; updateBusy: chunks answered 503 (device still writing).
    update: {
      running: '1.4.2:' + (options.simulation ? 'simulation' : 'normal'), partition: 'app0', pendingVerify: false, rolledBack: false,
      maxSize: 1966080, maxChunk: fw.update.maxChunk, state: 'idle', received: 0, size: 0, uploaded: '', error: '',
    },
    updateRebootPolls: 1,
    updateBusy: 0,
    updateWriteError: '',  // writer.finish() fails with this text (e.g. flash write error)
    updateRollback: false,  // the uploaded firmware does not start: the bootloader goes back to the running one
    updateChunks: [],

    // /api/settings
    settings: {
      version: '1.4.2', hostname: 'bbxx', network: 'connected', link: '100 Mbps full duplex', ip: '192.168.1.50',
      dnsServer: '192.168.1.1', mac: 'AA:BB:CC:DD:EE:FF',
      netConfig: { dhcp: true, ip: '', subnet: '', gateway: '', dns: '' },
      hotSwitchProtect: true, authUser: 'admin',
      system: {
        uptimeS: 3700, freeHeap: 150000, minFreeHeap: 120000, maxFreeBlock: 90000, loopStackFree: 5200, heapOutsideLargestBlock: 40,
        cpu: { core0: 12, core1: 3, maxLoopMs: 7 }, resetReason: 'power on',
      },
    },
  };

  dev.callsTo = (path, method) => dev.calls.filter(c => c.path === path && (!method || c.method === method));
  dev.lastBody = (path, method = 'POST') => { const c = dev.callsTo(path, method); return c.length ? c[c.length - 1].body : undefined; };

  const on = key => key in dev.radios;
  const makeRadio = key => ({ civ: () => civRadio(dev.connection.civ.model), serial: () => catRadio(dev.connection.serial.model),
    logger: loggerRadio, tci: tciRadio, flex: flexRadio }[key]());
  const makeInfo = key => ({
    civ: () => [['Interface', dev.sim.enabled ? 'simulated Icom rig' : 'none (CI-V hardware not configured yet)'], ['Rig address', '94']],
    serial: () => [['Interface', dev.sim.enabled ? 'simulated CAT rig' : 'none (serial hardware not configured yet)'], ['Model', catModel(dev.connection.serial.model).name]],
    logger: () => [['UDP port', dev.connection.logger.port + ' (listening)'], ['Packets received', '42'], ['Other datagrams', '0']],
    tci: () => [['Status', 'Connected'], ['Host', dev.connection.tci.host || '-'], ['Port', String(dev.connection.tci.port)], ['Device', 'Thetis'], ['Protocol', 'ExpertSDR3 1.8'], ['Receivers', '2']],
    flex: () => [['Radio', 'FLEX-6600'], ['Firmware', 'v3.5.9'], ['Slices', '2']],
  }[key]());
  // The sources that are on, as after the reboot that follows switching on the Connect page. Rules are kept.
  dev.useSources = keys => {
    dev.radios = {}; dev.info = {};
    for (const key of SOURCES.filter(k => keys.includes(k))) { dev.radios[key] = makeRadio(key); dev.info[key] = makeInfo(key); }
  };
  // Only this source. model: rig model key of that source (CI-V or serial CAT; default: keep the configured one).
  dev.useSource = (source, model) => {
    if (model && source === 'civ') dev.connection.civ.model = model;
    if (model && source === 'serial') dev.connection.serial.model = model;
    dev.useSources([source]);
  };
  Object.defineProperty(dev, 'source', { get: () => Object.keys(dev.radios)[0] });
  Object.defineProperty(dev, 'radio', { get: () => Object.values(dev.radios)[0] });

  dev.state = () => ({
    uptimeS: dev.uptimeS, lowMemoryRestart: dev.lowMemoryRestart, saveFailed: dev.saveFailed, network: dev.network, hotSwitch: dev.hotSwitch,
    switchFault: dev.switchFault ? { active: true, ...dev.switchFault } : { active: false },
    // Every slice carries run/role (empty outside the logger source); "stations" only with the logger source.
    radios: Object.entries(dev.radios).map(([key, { stations, ...radio }]) => ({
      key, holding: false, ...radio, slices: radio.slices.map(sl => ({ run: '', role: '', ...sl })), ...key === 'logger' ? { stations: stations || [] } : {},
    })),
    beacon: { enabled: dev.beacon.enabled, sent: dev.beaconSent },
    lastFire: { ...dev.makeFire(), busy: false }, fireSeq: dev.fireSeq,
  });
  dev.push = () => dev.sockets.forEach(ws => ws.send(JSON.stringify(dev.state())));
  dev.closeSockets = () => { dev.sockets.forEach(ws => ws.close()); dev.sockets = []; };

  // A fire record as the device reports it.
  dev.makeFire = (o = {}) => ({
    seq: 1, url: RELAY + '/set1/0/1', manual: false, off: false, rule: 0, slice: 'A', source: 'flex', ok: true, code: 200, error: '',
    atUptimeS: 970, ms: 35, tries: 1, ...o,
  });

  // Channels a rule may use, also while the source is off (RadioHub::ruleChannelCount).
  const channelsOf = key => (key === 'civ' && on('civ') ? civChannels(dev.connection.civ.model) : fw.channels[key]);
  const maskOf = list => list.reduce((m, c) => m | (1 << c.bit), 0);
  const withBand = r => ({ run: '', role: '', ...r, band: bandName(r.minHz) });
  // RuleValidator: role from the DXLog list, Run/S&P and role only on logger channels.
  const tagError = rules => {
    const logger = fw.channels.logger.reduce((m, c) => m | (1 << c.bit), 0);
    for (const [i, r] of rules.entries()) {
      if (!RUNS.includes(r.run || '')) return 'Rule ' + (i + 1) + ': invalid entry';
      if (!ROLES.includes(r.role || '')) return 'Rule ' + (i + 1) + ': invalid role (R, M, R1, R2 or R+)';
      if ((r.run || r.role) && (r.sliceMask & ~logger)) return 'Rule ' + (i + 1) + ': Run/S&P and role need the logger source';
    }
    return '';
  };
  // RuleValidator: known channels of exactly one source, no antenna on TCI rules.
  const channelError = rules => {
    const allowed = SOURCES.reduce((m, key) => m | maskOf(channelsOf(key)), 0);
    for (const [i, r] of rules.entries()) {
      if (r.sliceMask & ~allowed) return 'Rule ' + (i + 1) + ': slice or VFO not available';
      if (SOURCES.filter(key => r.sliceMask & maskOf(fw.channels[key])).length > 1) return 'Rule ' + (i + 1) + ': slices or VFOs of different sources';
      if ((r.sliceMask & maskOf(fw.channels.tci)) && (r.rxAnt || r.txAnt)) return 'Rule ' + (i + 1) + ': TCI reports no antenna';
    }
    return '';
  };
  // web/BridgeApi readSource: any source but the one on the bridge's own port.
  const bridgeSource = (body, own) => body.source === undefined || (SOURCES.includes(body.source) && body.source !== own);
  const ok = (rebooting = false) => ({ ok: true, reboot: rebooting });
  const fail = message => ({ __error: message });
  // web/TrialGuard.h: no restart while a new firmware is on trial (it would bring the previous one back).
  const onTrial = () => (dev.update.pendingVerify ? { __error: fw.trialRestartError, __status: 409 } : null);

  // One handler per firmware route. Keep the response shapes in line with src/web/RestApi.cpp; the contract
  // tests compare them with the C++ sources.
  const handlers = {
    'GET /api/state': () => dev.state(),
    'GET /api/fires': () => ({ ...dev.fires }),
    'GET /api/rules': () => ({
      maxRules: dev.maxRules, maxUrlLength: dev.maxUrlLength, ...dev.limits,
      // dev.frequencyRules = false: the Flex reports bands only.
      sources: fw.sources.map(({ key, name }) => ({ key, name, enabled: on(key), frequencyRules: key !== 'flex' || dev.frequencyRules, ...fw.view[key], channels: channelsOf(key) })),
      bands: dev.bands, placeholders: dev.placeholders, rules: dev.rules.map(withBand),
    }),
    'POST /api/rules': body => {
      if (!Array.isArray(body.rules)) return fail('Expected "rules":[...]');
      if (channelError(body.rules)) return fail(channelError(body.rules));
      if (tagError(body.rules)) return fail(tagError(body.rules));
      dev.rules = body.rules; dev.placeholders = body.placeholders || [];
      return ok();
    },
    'POST /api/fire': body => (/^http:\/\//i.test(body.url || '') ? ok() : fail('URL must start with http://')),
    // ?models=0: without the rig model tables (the page has them after its first request).
    'GET /api/connection': q => {
      const { civModels, serialModels, ...rest } = dev.connection;
      const sources = fw.sources.map(({ key, name }) => ({ key, name, enabled: on(key), link: on(key) ? dev.radios[key].link : 'off', info: dev.info[key] || [] }));
      return { sources, ...q.models === '0' ? rest : dev.connection };
    },
    'POST /api/connection': body => {
      const wanted = Object.fromEntries(SOURCES.map(key => [key, on(key)]));
      for (const key of SOURCES) {
        const value = (body.sources || {})[key];
        if (value !== undefined && typeof value !== 'boolean') return fail('Expected "sources":{"flex":true or false, ...}');
        if (value !== undefined) wanted[key] = value;
      }
      const tci = { ...dev.connection.tci, ...body.tci || {} };
      tci.host = tci.host.trim();
      if (!(Number.isInteger(tci.port) && tci.port >= 1 && tci.port <= 65535)) return fail('TCI: Port must be 1-65535');
      const key = (body.civ && body.civ.model) || dev.connection.civ.model;
      const model = fw.civModels.find(m => m.key === key);
      if (!model) return fail('Unknown rig model');
      // Serial CAT settings (SettingsValidator validateCat): fields missing from the body keep their value.
      const serial = { ...dev.connection.serial, ...body.serial || {} };
      const cat = fw.catModels.find(m => m.key === serial.model);
      if (!cat) return fail('Unknown serial rig model');
      if (!BAUDS.includes(serial.baud)) return fail('Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200');
      if (serial.baud > cat.maxBaud) return fail(cat.name + ' supports up to ' + cat.maxBaud + ' baud');
      if (serial.stopBits !== 1 && serial.stopBits !== 2) return fail('Stop bits must be 1 or 2');
      if (!(serial.pollMs >= 50 && serial.pollMs <= 5000)) return fail('Poll interval must be 50-5000 ms');
      // Logger settings (ConnectionApi + SettingsValidator validateLogger): ids trimmed, applied live.
      const logIn = body.logger || {}, logPort = logIn.port === undefined ? dev.connection.logger.port : logIn.port;
      let logStations = dev.connection.logger.stations;
      if (logIn.stations !== undefined) {
        if (!Array.isArray(logIn.stations) || logIn.stations.length !== fw.loggerStations || logIn.stations.some(x => typeof x !== 'string')) {
          return fail('logger.stations must be a list of 2 station ids');
        }
        logStations = logIn.stations.map(x => x.trim());
      }
      if (!(Number.isInteger(logPort) && logPort >= 1 && logPort <= 65535)) return fail('Logger port must be 1-65535');
      const badStation = logStations.findIndex(id => id.length > 31 || /[\x00-\x1f\x7f]/.test(id));
      if (badStation >= 0) return fail('Station ' + (badStation + 1) + ': at most 31 printable characters');
      // A rig without sub receiver: rules on Sub would be left without a channel (RestApi::postConnection).
      if (wanted.civ && !model.mainSub) {
        const sub = 1 << fw.channels.civ[1].bit, onSub = dev.rules.filter(r => r.sliceMask & sub).length;
        if (onSub) return fail(onSub + (onSub === 1 ? ' rule uses' : ' rules use') + ' Sub, which the ' + model.name + ' does not have. Remove Sub from the rules first.');
      }
      // Switching a source on or off restarts: refused before anything is taken over (ConnectionApi + TrialGuard).
      if (!SOURCES.every(k => wanted[k] === on(k)) && onTrial()) return onTrial();
      // SettingsRequests readFlexRequest: fields missing from the body keep their value.
      if (body.host !== undefined) dev.connection.host = String(body.host).trim();
      if (body.port !== undefined) dev.connection.port = body.port;
      if (body.civ) dev.connection.civ = { ...dev.connection.civ, ...body.civ, model: key };
      dev.connection.serial = serial;
      dev.connection.logger = { port: logPort, stations: logStations };
      dev.connection.tci = tci;
      if (SOURCES.every(k => wanted[k] === on(k))) {
        for (const k of ['civ', 'serial']) if (on(k)) dev.radios[k] = makeRadio(k);
        return ok();
      }
      dev.useSources(SOURCES.filter(k => wanted[k]));
      return ok(true);
    },
    'GET /api/bridge': () => ({ ...dev.bridge, sourceOn: on(dev.bridge.source) }),
    'POST /api/bridge': body => {
      if (typeof body.enabled !== 'boolean') return fail('Expected "enabled": true or false');
      if (!(body.address >= 1 && body.address <= 0xEF)) return fail('CI-V address must be 01-EF (hex)');
      if (!BAUDS.includes(body.baud)) return fail('Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200');
      if (!(body.intervalS >= 1 && body.intervalS <= 60)) return fail('Repeat interval must be 1-60 s');
      const model = body.model === undefined ? dev.bridge.model : body.model;
      if (!fw.civModels.some(m => m.key === model)) return fail('Unknown rig model');
      if (!bridgeSource(body, 'civ')) return fail('Unknown source for this bridge');
      // Firmware (web/BridgeApi.cpp): switching the bridge on or off saves and reboots (engine created at boot only).
      const reboot = body.enabled !== dev.bridge.enabled;
      if (reboot && onTrial()) return onTrial();
      Object.assign(dev.bridge, { enabled: body.enabled, source: body.source || dev.bridge.source, model, address: body.address, baud: body.baud, intervalS: body.intervalS });
      dev.bridge.reason = !body.enabled ? 'off' : on('civ') ? 'not available while the CI-V source is on' : dev.bridge.reason;
      return ok(reboot);
    },
    'GET /api/serial-bridge': () => ({ ...dev.serialBridge, sourceOn: on(dev.serialBridge.source) }),
    'POST /api/serial-bridge': body => {
      if (typeof body.enabled !== 'boolean') return fail('Expected "enabled": true or false');
      const model = fw.catModels.find(m => m.key === (body.model === undefined ? dev.serialBridge.model : body.model));
      if (!model) return fail('Unknown serial rig model');
      if (!BAUDS.includes(body.baud)) return fail('Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200');
      if (body.baud > model.maxBaud) return fail(model.name + ' supports up to ' + model.maxBaud + ' baud');
      if (body.stopBits !== 1 && body.stopBits !== 2) return fail('Stop bits must be 1 or 2');
      if (!(body.intervalS >= 1 && body.intervalS <= 60)) return fail('Repeat interval must be 1-60 s');
      if (!bridgeSource(body, 'serial')) return fail('Unknown source for this bridge');
      const reboot = body.enabled !== dev.serialBridge.enabled;
      if (reboot && onTrial()) return onTrial();
      Object.assign(dev.serialBridge, { enabled: body.enabled, source: body.source || dev.serialBridge.source, model: model.key, baud: body.baud, stopBits: body.stopBits, intervalS: body.intervalS });
      dev.serialBridge.reason = !body.enabled ? 'off' : on('serial') ? 'not available while the serial CAT source is on' : dev.serialBridge.reason;
      return ok(reboot);
    },
    // URL command for both bridges, as core/BridgeCommand.cpp parses it (no login on the device).
    'GET /api/bridge/set': q => {
      const given = v => typeof v === 'string' && v !== '';
      const count = ['band', 'hz', 'mhz'].filter(k => given(q[k])).length;
      if (count === 0) return fail('give band, hz or mhz');
      if (count > 1) return fail('give only one of band, hz or mhz');
      let hz, band = '';
      if (given(q.band)) {
        const b = BANDS.find(x => x.name === q.band.toLowerCase());
        if (!b) return fail('unknown band');
        const centre = b.minHz + Math.floor((b.maxHz - b.minHz) / 2);
        hz = centre - centre % 1000;
        band = b.name;
      } else if (given(q.hz)) {
        hz = /^\d{1,10}$/.test(q.hz) ? Number(q.hz) : 0;
        if (!(hz > 0 && hz <= 4294967295)) return fail('hz must be a whole number of Hz, e.g. 14074000');
      } else {
        const m = /^(\d*)(?:\.(\d*))?$/.exec(q.mhz);
        hz = m && (m[1] || m[2]) ? Number(m[1] || 0) * 1e6 + Number(((m[2] || '') + '000000').slice(0, 6)) : 0;
        if (!(hz > 0 && hz <= 4294967295)) return fail('mhz must be a frequency in MHz, e.g. 14.074');
      }
      let mode = '';
      if (given(q.mode)) {
        mode = q.mode.toUpperCase();
        const civ = [...fw.civModes.names, ...fw.civModes.aliases].find(x => x.name === mode);
        if (mode.length > 15 || (!civ && !fw.catModeNames.has(mode))) return fail('unknown mode');
        mode = fw.bridgeModeName(mode);
      }
      // Every running bridge takes it, each with its own mode name (none when its table lacks the mode).
      const civ = dev.bridge, serial = dev.serialBridge;
      if (!civ.running && !serial.running) {
        return { __error: 'no bridge running (CI-V: ' + civ.reason + ', serial: ' + serial.reason + ')', __status: 409 };
      }
      const bridges = [];
      if (civ.running) {
        const entry = [...fw.civModes.names, ...fw.civModes.aliases].find(x => x.name === mode);
        const civMode = entry ? fw.civModes.names.find(x => x.code === entry.code).name : '';
        Object.assign(civ, { hasFrequency: true, frequencyHz: hz, mode: civMode, urlCommand: true });
        bridges.push('civ');
      }
      if (serial.running) {
        Object.assign(serial, { hasFrequency: true, frequencyHz: hz, mode: mode ? fw.catModeName(serial.model, mode) : '', urlCommand: true });
        bridges.push('serial');
      }
      return { ok: true, frequencyHz: hz, mode, band, bridges };
    },
    'GET /api/settings': () => ({ ...dev.settings }),
    // Hostname as config/SettingsValidator.cpp validateHostname (optional: missing keeps the current name).
    'POST /api/network': body => {
      if (onTrial()) return onTrial();
      if (body.hostname !== undefined) {
        const name = String(body.hostname).trim();
        if (!/^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$/.test(name)) return fail(HOSTNAME_ERROR);
        dev.settings.hostname = name;
      }
      dev.settings.netConfig = { dhcp: body.dhcp, ip: body.ip, subnet: body.subnet, gateway: body.gateway, dns: body.dns };
      return ok(true);
    },
    'POST /api/options': body => {
      if (typeof body.hotSwitchProtect !== 'boolean') return fail('Expected "hotSwitchProtect": true or false');
      dev.settings.hotSwitchProtect = body.hotSwitchProtect; dev.hotSwitch.enabled = body.hotSwitchProtect;
      return ok();
    },
    'GET /api/beacon': () => ({ ...dev.beacon }),
    // As web/BeaconApi.cpp + config/SettingsValidator.cpp validateBeacon.
    'POST /api/beacon': body => {
      for (const key of ['enabled', 'band', 'antennas', 'tx', 'pttIsChange']) {
        if (typeof body[key] !== 'boolean') return fail('Expected "' + key + '": true or false');
      }
      const address = typeof body.address === 'string' ? body.address.trim() : '';
      const octets = address.split('.');
      if (octets.length !== 4 || octets.some(o => !/^\d{1,3}$/.test(o) || Number(o) > 255) || address === '0.0.0.0') {
        return fail('Beacon address must look like 255.255.255.255 or 192.168.1.255');
      }
      const int = v => (Number.isInteger(v) ? v : -1);
      if (!(int(body.port) >= 1 && body.port <= 65535)) return fail('Port must be 1-65535');
      if (!(int(body.cooldownS) >= 0 && body.cooldownS <= 60)) return fail('Cool-down must be 0-60 s');
      if (!(int(body.heartbeatS) >= 5 && body.heartbeatS <= 3600)) return fail('Heartbeat must be 5-3600 s');
      Object.assign(dev.beacon, {
        enabled: body.enabled, address, port: body.port, cooldownS: body.cooldownS, heartbeatS: body.heartbeatS,
        band: body.band, antennas: body.antennas, tx: body.tx, pttIsChange: body.pttIsChange,
      });
      return ok();
    },
    // As config/SettingsValidator.cpp validateAuth.
    'POST /api/auth': body => {
      const user = typeof body.user === 'string' ? body.user : '', password = typeof body.password === 'string' ? body.password : '';
      const ascii = text => /^[\x20-\x7e]*$/.test(text);
      if (user.length < 1 || user.length > 32) return fail(fw.auth.userLength);
      if (user.includes(':')) return fail(fw.auth.colon);
      if (password.length < 4 || password.length > 64) return fail(fw.auth.passwordLength);
      if (!ascii(user) || !ascii(password)) return fail(fw.auth.characters);
      dev.settings.authUser = user;
      return ok();
    },
    'POST /api/reboot': () => onTrial() || ok(true),
    'POST /api/factory-reset': body => (body.confirm !== fw.factoryResetWord ? fail('Confirmation missing') : onTrial() || ok(true)),
    'GET /api/backup': () => ({
      type: fw.backup.type, version: fw.backup.version, firmware: dev.settings.version,
      flex: { host: dev.connection.host, port: dev.connection.port }, tci: { ...dev.connection.tci },
      options: { hotSwitchProtect: dev.settings.hotSwitchProtect },
      placeholders: dev.placeholders, rules: dev.rules.map(withBand),
    }),
    'GET /api/update': () => {
      const u = dev.update;
      if (u.state === 'done' && dev.updateRebootPolls-- <= 0) dev.rebootIntoUpdate();
      return { ...dev.update };
    },
    // As core/FirmwareUpload::accept + loop: chunks in order, offset 0 starts over, marker checked after the last one.
    'POST /api/update': body => {
      const u = dev.update, data = body.data || Buffer.alloc(0);
      const offset = /^\d+$/.test(body.offset) ? Number(body.offset) : NaN, size = /^\d+$/.test(body.size) ? Number(body.size) : NaN;
      if (Number.isNaN(offset) || Number.isNaN(size)) return fail('Expected ?offset=<n>&size=<total>');
      if (data.length === 0 || data.length > fw.update.maxChunk) return fail('A chunk must have 1-' + fw.update.maxChunk + ' bytes');
      if (offset === 0) {
        // No new upload over the slot that boots next, or over the only confirmed image during the trial.
        if (u.state === 'done') return { __error: 'The update is complete: the device restarts', __status: 409 };
        if (u.pendingVerify) return { __error: 'The running firmware is still on trial (first minute after an update): try again in a minute', __status: 409 };
        Object.assign(u, { state: 'idle', received: 0, error: '', uploaded: '' });
        dev.updateChunks = [];
        if (!u.maxSize) return { __error: 'This device has no update partition: flash it once over USB with the update layout', __status: 409 };
        if (size === 0 || size > u.maxSize) return fail('Firmware size ' + size + ' bytes, allowed 1-' + u.maxSize);
        if (data[0] !== fw.update.magic) return fail('Not an ESP32 firmware image');
        Object.assign(u, { state: 'receiving', size });
      } else {
        if (u.state !== 'receiving') return { __error: 'No update running: start again at offset 0', __status: 409 };
        if (size !== u.size) return { __error: 'Size changed during the update', __status: 409 };
        if (offset !== u.received) return { __error: 'Expected offset ' + u.received, __status: 409 };
      }
      if (dev.updateBusy > 0) { dev.updateBusy--; return { __error: 'Busy writing, send the chunk again', __status: 503 }; }
      if (data.length > u.size - u.received) return fail('Chunk goes beyond the firmware size');
      dev.updateChunks.push(Buffer.from(data));
      u.received += data.length;
      if (u.received === u.size) {
        const info = firmwareInfoOf(Buffer.concat(dev.updateChunks));
        dev.updateChunks = [];
        if (info && dev.updateWriteError) Object.assign(u, { state: 'failed', uploaded: info, error: dev.updateWriteError });
        else if (info) Object.assign(u, { state: 'done', uploaded: info });
        else Object.assign(u, { state: 'failed', error: 'Not a Bumblebxx firmware' });
      }
      return { ok: true, received: u.received };
    },
    'POST /api/backup': body => {
      if (body.type !== fw.backup.type || !fw.backup.versions.includes(body.version)) return fail(fw.backup.error);
      if (!Array.isArray(body.rules)) return fail('Expected "rules":[...]');
      if (channelError(body.rules)) return fail(channelError(body.rules));
      if (tagError(body.rules)) return fail(tagError(body.rules));
      dev.rules = body.rules; dev.placeholders = body.placeholders || [];
      if (body.flex) { dev.connection.host = body.flex.host; dev.connection.port = body.flex.port; }
      if (body.tci) dev.connection.tci = { ...dev.connection.tci, ...body.tci };
      if (body.options && typeof body.options.hotSwitchProtect === 'boolean') dev.settings.hotSwitchProtect = dev.hotSwitch.enabled = body.options.hotSwitchProtect;
      return ok();
    },
  };
  if (dev.simBuild) {
    handlers['GET /api/sim'] = () => ({ ...dev.sim });
    handlers['POST /api/sim'] = body => {
      if (typeof body.enabled !== 'boolean') return fail('Expected "enabled": true or false');
      if (body.scenario && !dev.sim.scenarios.some(s => s.id === body.scenario)) return fail('Unknown scenario');
      if (body.enabled && body.fault !== undefined && !dev.sim.faults.some(f => f.id === body.fault)) return fail('Unknown fault');
      dev.sim.fault = !body.enabled ? 'none' : body.fault !== undefined ? body.fault : dev.sim.fault;
      dev.sim.enabled = body.enabled;
      if (!body.enabled || body.scenario !== undefined) dev.sim.scenario = body.enabled ? body.scenario : '';
      // Simulation::setEnabled swaps both ports: sources and bridges get the simulated rigs/PAs (or the hardware back).
      for (const key of ['civ', 'serial']) if (on(key)) dev.info[key] = makeInfo(key);
      const port = (bridge, blockedBy, blockedText, pa, none) => {
        bridge.interface = body.enabled ? pa : '';
        if (!bridge.enabled) return;
        bridge.reason = on(blockedBy) ? blockedText : body.enabled ? '' : none;
        bridge.running = bridge.reason === '';
      };
      port(dev.bridge, 'civ', 'not available while the CI-V source is on', 'simulated PA', 'no CI-V interface (hardware not configured yet)');
      port(dev.serialBridge, 'serial', 'not available while the serial CAT source is on', 'simulated PA (serial)', 'no serial interface (hardware not configured yet)');
      return ok();
    };
    // Planned low-memory restart (core/HeapGuard forced critical): the device restarts a few seconds later.
    handlers['POST /api/sim-restart'] = () => { dev.restartPlanned = true; return ok(true); };
  }
  dev.routes = Object.keys(handlers).sort();

  // The restart after an update: the uploaded firmware runs from the other slot, on trial until it is marked valid.
  dev.rebootIntoUpdate = () => {
    const u = dev.update;
    if (dev.updateRollback) {
      Object.assign(u, { rolledBack: true, pendingVerify: false, state: 'idle', received: 0, size: 0, uploaded: '', error: '' });
      return;
    }
    Object.assign(u, { running: u.uploaded, partition: u.partition === 'app0' ? 'app1' : 'app0', pendingVerify: true,
      state: 'idle', received: 0, size: 0, uploaded: '', error: '' });
  };

  // Answers like the device: {status, json} or null for an unknown route. Used by the route interceptor and
  // by the contract tests.
  dev.respond = (path, method, body) => {
    const failure = dev.fail[method + ' ' + path] ?? dev.fail[path];
    if (failure) return { status: 400, json: { ok: false, error: failure } };
    const handler = handlers[method + ' ' + path];
    if (!handler) return null;
    const json = handler(body || {});
    return json.__error ? { status: json.__status || 400, json: { ok: false, error: json.__error } } : { status: 200, json };
  };

  // What web/HttpServer answers before a handler runs: a request too large for the receive buffer (413), a POST
  // without a JSON or binary content type (415, so a page of another site cannot post with the stored login), a
  // large POST while the heap is low (503), a JSON body over the limit of web/JsonRoutes (413). null = handled.
  dev.refuse = (method, path, contentType, length) => {
    const error = (status, text) => ({ status, json: { ok: false, error: text } });
    if (length > fw.requestLimits.maxRequest) return error(413, fw.requestLimits.tooLarge);
    if (method !== 'POST') return null;
    const type = String(contentType || '').toLowerCase().split(';')[0].trim();
    if (!fw.requestLimits.postTypes.includes(type)) return error(415, fw.requestLimits.postTypeError);
    if (dev.shedding && length > fw.shedding.maxBody) return error(503, fw.shedding.error);
    if (path !== '/api/update' && length > fw.requestLimits.maxJsonBody) return error(413, fw.requestLimits.tooLarge);
    return null;
  };

  dev.install = async page => {
    await page.route('**/api/**', async route => {
      const req = route.request();
      const path = new URL(req.url()).pathname, method = req.method();
      let body;
      try { body = req.postData() ? JSON.parse(req.postData()) : undefined; } catch (e) { body = req.postData(); }
      // GET query parameters (URL commands) reach the handler like a body.
      const query = Object.fromEntries(new URL(req.url()).searchParams);
      if (body === undefined && method === 'GET' && Object.keys(query).length) body = query;
      // POST /api/update: query parameters plus the raw chunk (recorded without the bytes).
      if (method === 'POST' && path === '/api/update') body = { ...query, data: req.postDataBuffer() || Buffer.alloc(0) };
      dev.calls.push({ path, method, body: body && body.data ? { ...query, length: body.data.length } : body });
      const early = dev.refuse(method, path, req.headers()['content-type'], (req.postDataBuffer() || Buffer.alloc(0)).length);
      if (early) return route.fulfill(early);

      const answer = dev.respond(path, method, body);
      if (!answer) return route.fulfill({ status: 404, json: { ok: false, error: 'not found' } });
      if (method === 'GET' && path === '/api/backup' && answer.status === 200) {
        return route.fulfill({
          status: 200, contentType: 'application/json',
          headers: { 'content-disposition': 'attachment; filename="bumblebxx-backup.json"' },
          body: JSON.stringify(answer.json),
        });
      }
      return route.fulfill(answer);
    });

    await page.routeWebSocket(/\/ws$/, ws => {
      if (!dev.wsEnabled || dev.shedding) { ws.close(); return; }
      dev.sockets.push(ws);
      ws.send(JSON.stringify(dev.state()));
    });
  };

  return dev;
}

// "<version>:<variant>" after the firmware marker, skipping the bare marker constant (as core/FirmwareMarkerScanner).
function firmwareInfoOf(image) {
  const marker = Buffer.from(fw.update.marker, 'latin1');
  for (let at = image.indexOf(marker); at >= 0; at = image.indexOf(marker, at + 1)) {
    let end = image.indexOf(0, at + marker.length);
    if (end < 0) end = image.length;
    const info = image.subarray(at + marker.length, Math.min(end, at + marker.length + 40)).toString('latin1');
    if (info) return info;
  }
  return null;
}

// A fake update file: ESP32 magic byte, the bare marker constant (as the real image has it) and the marker with info.
function fakeFirmware(info = '1.5.0:normal', size = 20000) {
  const image = Buffer.alloc(size, 0x11);
  image[0] = fw.update.magic;
  const zero = String.fromCharCode(0);
  image.write(fw.update.marker + zero, 8, 'latin1');
  if (info) image.write(fw.update.marker + info + zero, Math.floor(size / 2), 'latin1');
  return image;
}

module.exports = { makeDevice, firmwareInfoOf, fakeFirmware, BANDS, RELAY, HOSTNAME_ERROR, fw };
