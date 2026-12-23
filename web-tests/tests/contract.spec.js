// Contract tests: the mocks used by every other spec must match the real firmware.
// The firmware sources (C++) are parsed by mock/firmware.js; a changed JSON field, route, limit, band or serial
// command makes one of these tests fail until the mocks (mock/*.js) and, if needed, the UI are updated.
const fs = require('fs');
const path = require('path');
const { test, expect, openTab, fw, ruleRows } = require('./fixtures');
const { makeDevice, fakeFirmware } = require('../mock/device');
const { defaultSerialInfo, serialReboots } = require('../mock/serialInfo');
const installSerial = require('../mock/serial');
const { pageHtml } = require('../mock/page');

const root = path.resolve(__dirname, '../..');
// The page as the normal firmware serves it (simulation UI removed) and as the simulation firmware serves it.
const indexHtml = pageHtml(false);
const simHtml = pageHtml(true);
const serialHtml = fs.readFileSync(path.join(root, 'tools/serial-config.html'), 'utf8');
// '/api/x' or '/api/x/y?' + query.
const apiPaths = html => new Set([...html.matchAll(/'(\/api\/[\w\/-]+?)\??'/g)].map(m => m[1]));

// Flat set of field names used in a mock payload. Keys of "urls" are URLs (data), so only their values count.
function fields(value, out = new Set()) {
  if (Array.isArray(value)) value.forEach(v => fields(v, out));
  else if (value && typeof value === 'object') {
    for (const [key, v] of Object.entries(value)) {
      out.add(key);
      if (key === 'urls') Object.values(v).forEach(x => fields(x, out));
      else fields(v, out);
    }
  }
  return out;
}
const sorted = set => [...set].sort();
const sameFields = (actual, expected, what) => expect(sorted(actual), what + ' (mock vs firmware)').toEqual([...expected].sort());

// A device whose every collection has an entry, so all nested field names show up.
function fullDevice() {
  const dev = makeDevice();
  const fire = dev.makeFire();
  dev.fires.recent = [fire];
  dev.fires.urls = { [fire.url]: fire };
  return dev;
}
const get = (dev, p) => { const r = dev.respond(p, 'GET'); expect(r, p).not.toBeNull(); expect(r.status).toBe(200); return r.json; };

const rulesSource = (dev, key) => get(dev, '/api/rules').sources.find(x => x.key === key);

test.describe('responses: mock vs firmware JSON', () => {
  test('GET /api/state (also the WebSocket message)', () => {
    sameFields(fields(get(fullDevice(), '/api/state')), fw.response.state, 'state');
  });
  test('GET /api/rules', () => sameFields(fields(get(fullDevice(), '/api/rules')), fw.response.rules, 'rules'));
  test('GET /api/fires', () => sameFields(fields(get(fullDevice(), '/api/fires')), fw.response.fires, 'fires'));
  test('GET /api/connection', () => sameFields(fields(get(fullDevice(), '/api/connection')), fw.response.connection, 'connection'));
  test('GET /api/settings', () => sameFields(fields(get(fullDevice(), '/api/settings')), fw.response.settings, 'settings'));
  test('GET /api/backup', () => sameFields(fields(get(fullDevice(), '/api/backup')), fw.response.backup, 'backup'));
  test('GET /api/bridge', () => sameFields(fields(get(fullDevice(), '/api/bridge')), fw.response.bridge, 'bridge'));
  test('GET /api/beacon', () => sameFields(fields(get(fullDevice(), '/api/beacon')), fw.response.beacon, 'beacon'));
  test('POST /api/beacon checks like SettingsValidator validateBeacon', () => {
    const dev = makeDevice();
    const valid = { enabled: true, address: '255.255.255.255', port: 14555, cooldownS: 2, heartbeatS: 60, band: false, antennas: false, tx: false, pttIsChange: false };
    const post = body => dev.respond('/api/beacon', 'POST', { ...valid, ...body });
    for (const key of ['enabled', 'band', 'antennas', 'tx', 'pttIsChange']) {
      expect(post({ [key]: 'yes' }).json.error).toBe('Expected "' + key + '": true or false');
    }
    expect(post({ address: 'radio.local' }).json.error).toBe('Beacon address must look like 255.255.255.255 or 192.168.1.255');
    expect(post({ address: '0.0.0.0' }).json.error).toBe('Beacon address must look like 255.255.255.255 or 192.168.1.255');
    expect(post({ port: 0 }).json.error).toBe('Port must be 1-65535');
    expect(post({ cooldownS: 61 }).json.error).toBe('Cool-down must be 0-60 s');
    expect(post({ cooldownS: null }).json.error).toBe('Cool-down must be 0-60 s');
    expect(post({ heartbeatS: 4 }).json.error).toBe('Heartbeat must be 5-3600 s');
    expect(post({ heartbeatS: 3601 }).json.error).toBe('Heartbeat must be 5-3600 s');
    expect(post({ address: '192.168.97.255', port: 9000, cooldownS: 0, heartbeatS: 5, band: true, tx: true }).status).toBe(200);
    expect(get(dev, '/api/beacon')).toMatchObject({ enabled: true, address: '192.168.97.255', port: 9000, cooldownS: 0, heartbeatS: 5, band: true, tx: true });
    // The firmware error texts are the ones the mock gives.
    const validator = require('fs').readFileSync(require('path').join(__dirname, '../../src/config/SettingsValidator.cpp'), 'utf8');
    for (const text of [require('../mock/device').HOSTNAME_ERROR, 'Beacon address must look like 255.255.255.255 or 192.168.1.255', 'Cool-down must be 0-60 s', 'Heartbeat must be 5-3600 s']) {
      expect(validator).toContain(text);
    }
  });
  test('GET /api/serial-bridge', () => sameFields(fields(get(fullDevice(), '/api/serial-bridge')), fw.response.serialBridge, 'serial bridge'));
  test('POST /api/serial-bridge checks like SettingsValidator validateSerialBridge', () => {
    const dev = makeDevice();
    const post = body => dev.respond('/api/serial-bridge', 'POST', { enabled: true, model: 'ftdx10', baud: 9600, stopBits: 2, intervalS: 1, ...body });
    expect(post({ enabled: 'yes' }).json.error).toBe('Expected "enabled": true or false');
    expect(post({ model: 'xx' }).json.error).toBe('Unknown serial rig model');
    expect(post({ baud: 1200 }).json.error).toBe('Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200');
    expect(post({ baud: 57600 }).json.error).toBe('Yaesu FTDX10 supports up to 38400 baud');
    expect(post({ stopBits: 0 }).json.error).toBe('Stop bits must be 1 or 2');
    expect(post({ intervalS: 61 }).json.error).toBe('Repeat interval must be 1-60 s');
    expect(post({ model: 'k4', baud: 115200, stopBits: 1 }).status).toBe(200);
    expect(get(dev, '/api/serial-bridge')).toMatchObject({ enabled: true, model: 'k4', baud: 115200, stopBits: 1, intervalS: 1 });
  });
  test('GET /api/bridge/set (URL command)', () => {
    const dev = fullDevice();
    dev.bridge.running = true;
    const r = dev.respond('/api/bridge/set', 'GET', { band: '20m', mode: 'USB' });
    expect(r.status).toBe(200);
    sameFields(fields(r.json), fw.response.bridgeSet, 'bridge set');
    expect(fw.request.bridgeSet).toEqual(['band', 'hz', 'mhz', 'mode']);
    expect(fw.civModes.aliases.map(a => a.name)).toContain('DIGU');
  });
  test('GET /api/sim (simulation firmware)', () => {
    sameFields(fields(get(makeDevice({ simulation: true }), '/api/sim')), fw.response.sim, 'sim');
  });

  test('GET /api/update and the reply to an update chunk', () => {
    const dev = makeDevice();
    sameFields(fields(get(dev, '/api/update')), fw.response.update, 'update');
    const image = fakeFirmware('1.5.0:normal', 100);
    const r = dev.respond('/api/update', 'POST', { offset: '0', size: '100', data: image });
    expect(r.status).toBe(200);
    sameFields(fields(r.json), fw.response.updateChunk, 'update chunk');
    expect(get(dev, '/api/update')).toMatchObject({ state: 'done', uploaded: '1.5.0:normal' });
  });
  test('the mock refuses update chunks like core/FirmwareUpload', () => {
    const dev = makeDevice(), image = fakeFirmware('1.5.0:normal', 100);
    const post = (offset, size, data) => dev.respond('/api/update', 'POST', { offset: String(offset), size: String(size), data });
    expect(post(0, 100, Buffer.from([0x00, 1, 2])).json.error).toBe('Not an ESP32 firmware image');
    expect(post(0, dev.update.maxSize + 1, image.subarray(0, 10)).status).toBe(400);
    expect(post(0, 100, Buffer.alloc(fw.update.maxChunk + 1, fw.update.magic)).status).toBe(400);
    expect(post(10, 100, image.subarray(10, 20)).status).toBe(409);
    expect(post(0, 100, image.subarray(0, 10)).status).toBe(200);
    expect(post(20, 100, image.subarray(20, 30)).json.error).toBe('Expected offset 10');
    expect(post(10, 100, fakeFirmware('', 90)).status).toBe(200);
    expect(get(dev, '/api/update')).toMatchObject({ state: 'failed', error: 'Not a Bumblebxx firmware' });
    expect(dev.respond('/api/update', 'POST', { size: '100', data: image }).json.error).toMatch(/offset/);
    dev.update.maxSize = 0;
    expect(post(0, 100, image).status).toBe(409);
    // No new upload while the running firmware is on trial, nor after one is complete.
    const trial = makeDevice();
    trial.update.pendingVerify = true;
    expect(trial.respond('/api/update', 'POST', { offset: '0', size: '100', data: image })).toMatchObject({ status: 409, json: { error: expect.stringMatching(/on trial/) } });
    trial.update.pendingVerify = false;
    expect(trial.respond('/api/update', 'POST', { offset: '0', size: '100', data: image }).status).toBe(200);
    expect(trial.update.state).toBe('done');
    expect(trial.respond('/api/update', 'POST', { offset: '0', size: '100', data: image })).toMatchObject({ status: 409, json: { error: 'The update is complete: the device restarts' } });
  });

  // User decision 2026-12-23: a restart in the first minute after an update would bring the previous firmware back.
  test('requests that restart the device are refused while a new firmware is on trial', () => {
    expect(fw.trialRestartError).toMatch(/still on trial/);
    const refused = { status: 409, json: { error: fw.trialRestartError } };
    const dev = makeDevice();
    dev.update.pendingVerify = true;
    const bridge = { ...get(dev, '/api/bridge') };
    const serialBridge = { ...get(dev, '/api/serial-bridge') };
    expect(dev.respond('/api/reboot', 'POST', {})).toMatchObject(refused);
    expect(dev.respond('/api/network', 'POST', { hostname: 'bee2' })).toMatchObject(refused);
    expect(dev.respond('/api/factory-reset', 'POST', { confirm: fw.factoryResetWord })).toMatchObject(refused);
    expect(dev.respond('/api/factory-reset', 'POST', {}).json.error).toBe('Confirmation missing');
    const tciOn = get(dev, '/api/connection').sources.find(s => s.key === 'tci').enabled;
    expect(dev.respond('/api/connection', 'POST', { sources: { tci: !tciOn } })).toMatchObject(refused);
    expect(dev.respond('/api/bridge', 'POST', { ...bridge, enabled: !bridge.enabled })).toMatchObject(refused);
    // A refused request changes nothing, also not the fields that would have been taken live.
    const otherInterval = bridge.intervalS === 7 ? 8 : 7;
    expect(dev.respond('/api/bridge', 'POST', { ...bridge, enabled: !bridge.enabled, intervalS: otherInterval })).toMatchObject(refused);
    expect(get(dev, '/api/bridge')).toMatchObject({ enabled: bridge.enabled, intervalS: bridge.intervalS });
    // Wrong values are named first, as in the firmware (validation runs before the guard).
    expect(dev.respond('/api/bridge', 'POST', { ...bridge, enabled: !bridge.enabled, baud: 1234 }).json.error).toMatch(/^Baud rate must be/);
    expect(dev.respond('/api/bridge', 'POST', { ...bridge, baud: 1234 }).status).toBe(400);
    expect(dev.respond('/api/serial-bridge', 'POST', { ...serialBridge, enabled: !serialBridge.enabled })).toMatchObject(refused);
    // What does not restart is taken as always.
    expect(dev.respond('/api/connection', 'POST', {}).status).toBe(200);
    expect(dev.respond('/api/bridge', 'POST', bridge).status).toBe(200);
    expect(get(dev, '/api/bridge').enabled).toBe(bridge.enabled);
    // The firmware has the same guard in every handler that restarts.
    for (const [file, count] of [['src/web/RestApi.cpp', 3], ['src/web/BridgeApi.cpp', 2], ['src/web/ConnectionApi.cpp', 1]])
      expect((fs.readFileSync(path.join(root, file), 'utf8').match(/refusedOnTrial\(request, deps_\.system\)/g) || []).length, file).toBe(count);
    dev.update.pendingVerify = false;
    expect(dev.respond('/api/reboot', 'POST', {})).toMatchObject({ status: 200, json: { ok: true, reboot: true } });
  });

  test('CI-V source: state and rules carry the same fields as with Flex', () => {
    const dev = fullDevice();
    dev.useSource('civ');
    sameFields(fields(get(dev, '/api/state')), fw.response.state, 'state (civ)');
    sameFields(fields(get(dev, '/api/rules')), fw.response.rules, 'rules (civ)');
    sameFields(fields(get(dev, '/api/connection')), fw.response.connection, 'connection (civ)');
  });

  test('serial CAT source: state, rules and connection carry the same fields as with Flex', () => {
    const dev = fullDevice();
    dev.useSource('serial');
    sameFields(fields(get(dev, '/api/state')), fw.response.state, 'state (serial)');
    sameFields(fields(get(dev, '/api/rules')), fw.response.rules, 'rules (serial)');
    sameFields(fields(get(dev, '/api/connection')), fw.response.connection, 'connection (serial)');
    expect(rulesSource(dev, 'serial')).toMatchObject({ enabled: true, ...fw.view.serial, channels: fw.channels.serial });
  });

  test('logger source: state with stations, rules and connection carry the firmware fields', () => {
    const dev = fullDevice();
    dev.useSource('logger');
    sameFields(fields(get(dev, '/api/state')), fw.response.stateLogger, 'state (logger)');
    sameFields(fields(get(dev, '/api/rules')), fw.response.rules, 'rules (logger)');
    sameFields(fields(get(dev, '/api/connection')), fw.response.connection, 'connection (logger)');
    expect(rulesSource(dev, 'logger')).toMatchObject({ enabled: true, ...fw.view.logger, channels: fw.channels.logger });
    expect(fw.channels.logger.map(c => c.name)).toEqual(['1-R1', '1-R2', '1-TX', '2-R1', '2-R2', '2-TX']);
    expect(fw.view.logger).toEqual({ channelWord: 'Radio', antennaMode: 'single', tagConditions: true });
    const st = get(dev, '/api/state');
    for (const sl of st.radios[0].slices) expect(fw.channels.logger.map(c => c.name)).toContain(sl.name);
    for (const sl of st.radios[0].slices) {
      expect(['', 'run', 'sp']).toContain(sl.run);
      expect(['', 'R', 'M', 'R1', 'R2', 'R+']).toContain(sl.role);
    }
    for (const s of st.radios[0].stations) {
      expect([0, 1, 2]).toContain(s.slot);
      expect(s.ageS === null || Number.isInteger(s.ageS)).toBe(true);
      expect(typeof s.refused).toBe('boolean');
    }
    expect(get(makeDevice(), '/api/state').radios[0].stations).toBeUndefined();
  });

  test('TCI source: state, rules and connection carry the firmware fields, no antenna', () => {
    const dev = fullDevice();
    dev.useSource('tci');
    sameFields(fields(get(dev, '/api/state')), fw.response.state, 'state (tci)');
    sameFields(fields(get(dev, '/api/connection')), fw.response.connection, 'connection (tci)');
    expect(rulesSource(dev, 'tci')).toMatchObject({ enabled: true, ...fw.view.tci, channels: fw.channels.tci });
    expect(fw.view.tci).toEqual({ channelWord: 'VFO', antennaMode: 'none', tagConditions: false });
    expect(fw.channels.tci.map(c => c.name)).toEqual(['1-A', '1-B', '2-A', '2-B']);
    for (const sl of get(dev, '/api/state').radios[0].slices) expect(sl.name).toBe(fw.channels.tci[sl.index].name);
  });

  test('sources: every one is listed, only those that are on have a live state; all may be off', () => {
    const dev = fullDevice();
    dev.useSources(['flex', 'logger', 'tci']);
    expect(get(dev, '/api/state').radios.map(x => x.key)).toEqual(['flex', 'logger', 'tci']);
    const listed = get(dev, '/api/connection').sources;
    expect(listed.map(({ key, name }) => ({ key, name }))).toEqual(fw.sources);
    expect(listed.filter(x => x.enabled).map(x => x.key)).toEqual(['flex', 'logger', 'tci']);
    expect(listed.find(x => x.key === 'civ')).toMatchObject({ link: 'off', info: [] });
    // Channel numbers are fixed and unique over all sources.
    const bits = get(dev, '/api/rules').sources.flatMap(x => x.channels.map(c => c.bit));
    expect(bits).toEqual(bits.map((_, i) => i));
    dev.useSources([]);
    expect(get(dev, '/api/state').radios).toEqual([]);
  });

  test('switching sources: partial, reboots only on a change, keeps the rules', () => {
    const dev = fullDevice();
    const post = body => dev.respond('/api/connection', 'POST', { host: '', port: 4992, ...body });
    expect(post({ sources: { tci: true }, tci: { host: '192.168.1.60', port: 50001 } }).json).toEqual({ ok: true, reboot: true });
    expect(Object.keys(dev.radios)).toEqual(['flex', 'tci']);
    expect(post({ sources: { tci: true } }).json.reboot).toBe(false);
    // Without host and port the Flex address stays (readFlexRequest takes the current values as default).
    dev.respond('/api/connection', 'POST', { host: '192.168.0.118', port: 4992 });
    expect(dev.respond('/api/connection', 'POST', { sources: { tci: true } }).json.ok).toBe(true);
    expect(get(dev, '/api/connection')).toMatchObject({ host: '192.168.0.118', port: 4992 });
    expect(post({ sources: { tci: 'yes' } }).json.error).toBe('Expected "sources":{"flex":true or false, ...}');
    expect(post({ tci: { port: 0 } }).json.error).toBe('TCI: Port must be 1-65535');
    expect(dev.rules).toHaveLength(2);
    const rule = { minHz: 14000000, maxHz: 14350000, url: 'http://x/1', offUrl: '', rxAnt: '', txAnt: '' };
    const rules = o => dev.respond('/api/rules', 'POST', { rules: [{ ...rule, ...o }] }).json;
    const tci = 1 << fw.channels.tci[0].bit;
    expect(rules({ sliceMask: tci | 1 }).error).toBe('Rule 1: slices or VFOs of different sources');
    expect(rules({ sliceMask: tci, rxAnt: 'ANT1' }).error).toBe('Rule 1: TCI reports no antenna');
    expect(rules({ sliceMask: 1 << 18 }).error).toBe('Rule 1: slice or VFO not available');
    expect(rules({ sliceMask: 1 << fw.channels.serial[0].bit }).ok).toBe(true);  // off: stored, rests
    const src = ['src/core/RuleValidator.cpp', 'src/web/ConnectionApi.cpp', 'src/web/BridgeApi.cpp', 'src/config/SettingsRequests.cpp', 'src/config/SettingsValidator.cpp', 'src/app/CivBridge.cpp', 'src/app/CatBridge.cpp']
      .map(f => fs.readFileSync(path.join(root, f), 'utf8')).join('\n');
    for (const text of ['slices or VFOs of different sources', 'TCI reports no antenna', 'slice or VFO not available', 'Expected \\"sources\\":{\\"flex\\":true or false, ...}',
      '"TCI: "', 'Port must be 1-65535', 'Unknown source for this bridge', 'not available while the CI-V source is on', 'not available while the serial CAT source is on']) {
      expect(src, text).toContain(text);
    }
  });

  test('a bridge follows any source but the one on its own port', () => {
    const dev = fullDevice();
    const civ = source => dev.respond('/api/bridge', 'POST', { enabled: false, source, model: 'generic', address: 0x94, baud: 19200, intervalS: 1 });
    const cat = source => dev.respond('/api/serial-bridge', 'POST', { enabled: false, source, model: 'ftdx10', baud: 9600, stopBits: 2, intervalS: 1 });
    expect(civ('tci').status).toBe(200);
    expect(get(dev, '/api/bridge')).toMatchObject({ source: 'tci', sourceOn: false });
    expect(civ('civ').json.error).toBe('Unknown source for this bridge');
    expect(civ('x').json.error).toBe('Unknown source for this bridge');
    expect(cat('civ').status).toBe(200);
    expect(cat('serial').json.error).toBe('Unknown source for this bridge');
  });

  test('logger settings and rule conditions are checked like the firmware', () => {
    const dev = makeDevice();
    const post = logger => dev.respond('/api/connection', 'POST', { host: '', port: 4992, logger });
    expect(post({ port: 0 }).json.error).toBe('Logger port must be 1-65535');
    expect(post({ stations: ['A'] }).json.error).toBe('logger.stations must be a list of 2 station ids');
    expect(post({ stations: ['A', 3] }).json.error).toBe('logger.stations must be a list of 2 station ids');
    expect(post({ stations: ['x'.repeat(32), ''] }).json.error).toBe('Station 1: at most 31 printable characters');
    expect(post({ port: 12061, stations: [' PC1 ', 'STN2'] }).status).toBe(200);
    expect(get(dev, '/api/connection').logger).toEqual({ port: 12061, stations: ['PC1', 'STN2'] });
    const rule = { minHz: 14000000, maxHz: 14350000, url: 'http://x/1', offUrl: '', rxAnt: '', txAnt: '' };
    const rules = r => dev.respond('/api/rules', 'POST', { rules: [{ ...rule, ...r }] }).json;
    expect(rules({ sliceMask: 1, run: 'run' }).error).toBe('Rule 1: Run/S&P and role need the logger source');
    dev.useSource('logger');
    const r1 = 1 << fw.channels.logger[0].bit;
    expect(rules({ sliceMask: r1, role: 'X' }).error).toBe('Rule 1: invalid role (R, M, R1, R2 or R+)');
    expect(rules({ sliceMask: r1, run: 'cq' }).error).toBe('Rule 1: invalid entry');
    expect(rules({ sliceMask: r1, run: 'sp', role: 'R+' }).ok).toBe(true);
    // The firmware texts the mock repeats.
    const src = ['src/core/RuleValidator.cpp', 'src/config/SettingsValidator.cpp', 'src/config/SettingsRequests.cpp', 'src/web/ConnectionApi.cpp']
      .map(f => fs.readFileSync(path.join(root, f), 'utf8')).join('\n');
    for (const text of ['invalid role (R, M, R1, R2 or R+)', 'Run/S&P and role need the logger source', 'Logger port must be 1-65535',
      'logger.stations must be a list of 2 station ids', ' printable characters']) {
      expect(src, text).toContain(text);
    }
  });

  test('serial CAT models are the firmware table (core/CatModels.cpp)', () => {
    const models = get(makeDevice(), '/api/connection').serialModels;
    expect(models).toEqual(fw.catModels);
    expect(models.map(m => m.key)).toEqual(['ts480', 'ts590s', 'ts590sg', 'ts890s', 'ts990s', 'k3', 'k3s', 'k4', 'kx2', 'kx3',
      'ft710', 'ft891', 'ft991', 'ftdx10', 'ftdx101d', 'ftdx101mp']);
    for (const m of models) {
      expect(['kenwood', 'elecraft', 'yaesu'], m.key).toContain(m.family);
      expect([1, 2], m.key).toContain(m.stopBits);
      expect(m.antennas >= 0 && m.antennas <= 4, m.key).toBe(true);
    }
  });

  test('POST /api/connection checks the serial settings like SettingsValidator validateCat', () => {
    const dev = makeDevice();
    const post = serial => dev.respond('/api/connection', 'POST', { host: '', port: 4992, serial });
    expect(post({ model: 'xx' }).json.error).toBe('Unknown serial rig model');
    expect(post({ baud: 1200 }).json.error).toBe('Baud rate must be 4800, 9600, 19200, 38400, 57600 or 115200');
    expect(post({ model: 'k3', baud: 115200 }).json.error).toBe('Elecraft K3 supports up to 38400 baud');
    expect(post({ stopBits: 3 }).json.error).toBe('Stop bits must be 1 or 2');
    expect(post({ pollMs: 10 }).json.error).toBe('Poll interval must be 50-5000 ms');
    expect(post({ model: 'ts480', baud: 115200, stopBits: 1, pollMs: 100, autoInfo: true }).status).toBe(200);
    expect(get(dev, '/api/connection').serial).toEqual({ model: 'ts480', baud: 115200, stopBits: 1, pollMs: 100, autoInfo: true, available: true });
  });

  test('POST answers {ok, reboot}; errors answer {ok:false, error}', () => {
    const dev = fullDevice();
    sameFields(fields(dev.respond('/api/reboot', 'POST', {}).json), fw.response.ok, 'ok reply');
    const err = dev.respond('/api/factory-reset', 'POST', {});
    expect(err.status).toBe(400);
    expect(err.json).toEqual({ ok: false, error: expect.any(String) });
  });

  test('rebooting endpoints say so', () => {
    const dev = fullDevice();
    expect(dev.respond('/api/network', 'POST', {}).json.reboot).toBe(true);
    expect(dev.respond('/api/reboot', 'POST', {}).json.reboot).toBe(true);
    expect(dev.respond('/api/factory-reset', 'POST', { confirm: fw.factoryResetWord }).json.reboot).toBe(true);
    expect(dev.respond('/api/rules', 'POST', { rules: [] }).json.reboot).toBe(false);
  });

  test('bridges reboot when switched on or off, not on other changes', () => {
    expect(fw.bridgeRebootsOnToggle).toBe(true);
    const dev = fullDevice();
    const civ = enabled => dev.respond('/api/bridge', 'POST', { enabled, model: 'generic', address: 0x94, baud: 19200, intervalS: 1 }).json.reboot;
    const cat = enabled => dev.respond('/api/serial-bridge', 'POST', { enabled, model: 'ftdx10', baud: 9600, stopBits: 2, intervalS: 1 }).json.reboot;
    expect([civ(false), civ(true), civ(true), civ(false)]).toEqual([false, true, false, true]);
    expect([cat(false), cat(true), cat(true), cat(false)]).toEqual([false, true, false, true]);
  });

  test('field types of the live state match what the page reads', () => {
    const s = get(fullDevice(), '/api/state');
    expect(typeof s.uptimeS).toBe('number');
    expect(typeof s.radios[0].ptt).toBe('boolean');
    expect(typeof s.radios[0].rxAntennas).toBe('string');
    for (const [source, names] of [['flex', fw.channels.flex], ['civ', fw.channels.civ]]) {
      const dev = makeDevice();
      dev.useSource(source);
      const st = get(dev, '/api/state');
      expect(st.radios[0].channelWord).toBe(fw.view[source].channelWord);
      expect(st.radios[0].antennaMode).toBe(fw.view[source].antennaMode);
      for (const sl of st.radios[0].slices) {
        expect(names.map(c => c.name), source + ' channel name').toContain(sl.name);
        expect(typeof sl.frequencyHz).toBe('number');
        expect(Number.isInteger(sl.activeRule)).toBe(true);
      }
    }
    expect(typeof s.lastFire.slice).toBe('string');
  });
});

test.describe('routes, limits and constants', () => {
  test('the mock implements exactly the routes of the firmware', () => {
    expect(makeDevice().routes).toEqual(fw.routes);
    expect(makeDevice({ simulation: true }).routes).toEqual([...fw.routes, ...fw.simRoutes].sort());
    expect(fw.simRoutes).toEqual(['GET /api/sim', 'POST /api/sim', 'POST /api/sim-restart']);
  });

  test('only the bridge URL command answers without login', () => {
    expect(fw.publicRoutes).toEqual(['GET /api/bridge/set']);
  });

  test('every API path the pages call exists in the firmware', () => {
    const firmwarePaths = new Set(fw.routes.map(r => r.split(' ')[1]));
    const called = apiPaths(indexHtml);
    expect(called.size).toBeGreaterThan(5);
    for (const p of called) expect(firmwarePaths, p + ' is called by web/index.html').toContain(p);
    const simPaths = new Set([...fw.routes, ...fw.simRoutes].map(r => r.split(' ')[1]));
    for (const p of apiPaths(simHtml)) expect(simPaths, p + ' is called by the simulation page').toContain(p);
  });

  test('every firmware API path is used by the page (no dead endpoints)', () => {
    const called = apiPaths(indexHtml);
    for (const r of fw.routes) expect(called, r + ' is never called by web/index.html').toContain(r.split(' ')[1]);
    for (const r of fw.simRoutes) expect(apiPaths(simHtml), r + ' is never called by the simulation page').toContain(r.split(' ')[1]);
  });

  test('a normal firmware page contains no simulation code', () => {
    for (const r of fw.simRoutes) expect(indexHtml).not.toContain(r.split(' ')[1]);
    expect(indexHtml).not.toMatch(/simCard|loadSim|sim:begin|<!--\/?sim-->/);
    expect(simHtml).toContain('simCard');
    expect(simHtml).not.toMatch(/sim:begin|sim:end|<!--\/?sim-->/);
  });

  test('requests are refused before a handler runs like web/HttpServer does', () => {
    const dev = makeDevice();
    const L = fw.requestLimits;
    const refused = (status, error) => ({ status, json: { ok: false, error } });
    expect(dev.refuse('GET', '/api/state', undefined, 0)).toBeNull();
    expect(dev.refuse('POST', '/api/rules', 'application/json', 100)).toBeNull();
    expect(dev.refuse('POST', '/api/rules', 'Application/JSON; charset=utf-8', 100)).toBeNull();
    // A form of another site can only send these types: refused, so the stored login cannot be abused.
    for (const type of [undefined, '', 'text/plain', 'application/x-www-form-urlencoded', 'multipart/form-data']) {
      expect(dev.refuse('POST', '/api/reboot', type, 2)).toEqual(refused(415, L.postTypeError));
    }
    expect(dev.refuse('POST', '/api/rules', 'application/json', L.maxJsonBody)).toBeNull();
    expect(dev.refuse('POST', '/api/rules', 'application/json', L.maxJsonBody + 1)).toEqual(refused(413, L.tooLarge));
    expect(dev.refuse('POST', '/api/update', 'application/octet-stream', fw.update.maxChunk)).toBeNull();
    expect(dev.refuse('POST', '/api/update', 'application/octet-stream', L.maxRequest + 1)).toEqual(refused(413, L.tooLarge));
    expect(dev.refuse('GET', '/api/state', undefined, L.maxRequest + 1)).toEqual(refused(413, L.tooLarge));
    // A firmware chunk with its request head must fit into the receive buffer.
    expect(fw.update.maxChunk + 1024).toBeLessThanOrEqual(L.maxRequest);
  });

  test('POST /api/auth checks the login like SettingsValidator validateAuth', () => {
    const dev = makeDevice();
    const post = (user, password) => dev.respond('/api/auth', 'POST', { user, password });
    expect(post('', 'secret').json.error).toBe(fw.auth.userLength);
    expect(post('x'.repeat(33), 'secret').json.error).toBe(fw.auth.userLength);
    expect(post('a:b', 'secret').json.error).toBe(fw.auth.colon);
    expect(post('op', 'abc').json.error).toBe(fw.auth.passwordLength);
    expect(post('op', 'x'.repeat(65)).json.error).toBe(fw.auth.passwordLength);
    expect(post('m\u00fcller', 'secret').json.error).toBe(fw.auth.characters);
    expect(post('op', 'pa\u00dfwort').json.error).toBe(fw.auth.characters);
    expect(post('op', 'tab\there').json.error).toBe(fw.auth.characters);
    expect(post('op', 'a:b c!').status).toBe(200);
    expect(fw.auth.colon).toContain("':'");
  });

  test('limits and band plan are the firmware ones', () => {
    const rules = get(makeDevice(), '/api/rules');
    expect(rules.maxRules).toBe(fw.limits.maxRules);
    expect(rules.maxUrlLength).toBe(fw.limits.maxUrlLength);
    expect(rules.maxExpandedUrlLength).toBe(fw.limits.maxExpandedUrlLength);
    expect(rules.maxPlaceholders).toBe(fw.limits.maxPlaceholders);
    expect(rules.maxPlaceholderName).toBe(fw.limits.maxPlaceholderName);
    expect(rules.maxPlaceholderValue).toBe(fw.limits.maxPlaceholderValue);
    expect(rules.sources.map(x => x.key)).toEqual(fw.sources.map(x => x.key));
    expect(rules.sources[0].channels).toEqual(fw.channels.flex);
    expect(fw.channels.flex).toHaveLength(fw.limits.sliceCount);
    expect(fw.channels.civ.map(c => c.name)).toEqual(['Main', 'Sub']);
    expect(fw.channels.serial.map(c => c.name)).toEqual(['A', 'B']);
    // CI-V channels follow the rig model (CivRadioSource::channelCount): Sub only on Main/Sub rigs.
    const civ = makeDevice();
    civ.useSource('civ');
    expect(get(civ, '/api/connection').civ.model).toBe('generic');
    expect(rulesSource(civ, 'civ').channels).toEqual(fw.channels.civ.slice(0, 1));
    civ.useSource('civ', 'ic7610');
    expect(rulesSource(civ, 'civ').channels).toEqual(fw.channels.civ);
    expect(rules.bands).toEqual(fw.bands);
  });

  test('CI-V rig models are the firmware table (core/CivModels.cpp)', () => {
    const models = get(makeDevice(), '/api/connection').civModels;
    expect(models).toEqual(fw.civModels);
    expect(models[0].key).toBe('generic');
    expect(models.map(m => m.key)).toEqual(expect.arrayContaining(['ic7300', 'ic7300mk2', 'ic705', 'ic7610', 'ic7760', 'ic7800', 'ic785x']));
    for (const m of models) {
      expect(m.address >= 1 && m.address <= 0xEF, m.key).toBe(true);
      expect(m.antennas >= 0 && m.antennas <= 4, m.key).toBe(true);
    }
    expect(new Set(models.map(m => m.key)).size).toBe(models.length);
    expect(fw.bands.length).toBeGreaterThan(5);
  });

  test('rules in the mock carry the band the firmware would compute', () => {
    const rules = get(makeDevice(), '/api/rules').rules;
    expect(rules.map(r => r.band)).toEqual(['20m', '40m']);
  });

  test('the page does not hard-code a different slice count or band names', () => {
    // UI derives slices from the device; guard against a hard-coded copy of the band plan.
    for (const band of fw.bands) expect(indexHtml, band.name + ' hard-coded in web/index.html').not.toContain("'" + band.name + "'");
  });
});

test.describe('backup', () => {
  test('a downloaded backup restores cleanly (round trip)', () => {
    const dev = fullDevice();
    dev.rules.push({ minHz: 3500000, maxHz: 3800000, url: 'http://x/y', offUrl: '', sliceMask: 2, rxAnt: '', txAnt: '' });
    const file = get(dev, '/api/backup');
    expect(file.type).toBe(fw.backup.type);
    expect(file.version).toBe(fw.backup.version);
    const other = makeDevice();
    const res = other.respond('/api/backup', 'POST', JSON.parse(JSON.stringify(file)));
    expect(res.status).toBe(200);
    expect(other.rules.map(r => r.minHz)).toEqual(dev.rules.map(r => r.minHz));
  });

  test('the device refuses files that are not its backup', () => {
    const dev = makeDevice();
    expect(dev.respond('/api/backup', 'POST', { rules: [] }).status).toBe(400);
    expect(dev.respond('/api/backup', 'POST', { type: fw.backup.type, version: fw.backup.version + 1, rules: [] }).status).toBe(400);
  });

  test('old backups (version 1, one source) restore; rules of a source that is off rest', () => {
    expect(fw.backup.versions).toEqual([1, 2]);
    const { tci, ...file } = get(fullDevice(), '/api/backup');
    expect(tci).toEqual({ host: '', port: 50001 });
    const civ = makeDevice();
    civ.useSource('civ');
    civ.rules = [];
    expect(civ.respond('/api/backup', 'POST', { ...file, version: 1, source: 'flex' }).status).toBe(200);
    expect(civ.rules).toHaveLength(2);
    expect(Object.keys(civ.radios)).toEqual(['civ']);
  });
});

test.describe('requests: what the UI sends vs what the firmware reads', () => {
  const keysOf = obj => Object.keys(obj).sort();

  test('POST /api/rules: body, rules and placeholders', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'rules');
    await expect(ruleRows(page)).toHaveCount(2);
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    const body = dev.lastBody('/api/rules');
    expect(keysOf(body)).toEqual(['placeholders', 'rules']);
    for (const rule of body.rules) expect(keysOf(rule), 'rule').toEqual(fw.request.rule);
    for (const ph of body.placeholders) expect(keysOf(ph), 'placeholder').toEqual(fw.request.placeholder);
    for (const rule of body.rules) {
      expect(Number.isInteger(rule.minHz) && Number.isInteger(rule.maxHz) && Number.isInteger(rule.sliceMask)).toBe(true);
      expect(typeof rule.url).toBe('string');
    }
  });

  test('POST /api/connection', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#host')).toHaveValue(/./);
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved');
    const body = dev.lastBody('/api/connection');
    // "sources" holds one entry per source key (data, not field names).
    expect(keysOf(body.sources)).toEqual(fw.sources.map(x => x.key).sort());
    sameFields(fields({ ...body, sources: {} }), fw.request.connection, 'connection request');
    expect(typeof body.port).toBe('number');
    expect(typeof body.civ.rigAddress).toBe('number');
    expect(body.civ.model).toBe('generic');
  });

  test('POST /api/bridge', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#brAddr')).toHaveValue('94');
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('Saved');
    const body = dev.lastBody('/api/bridge');
    expect(keysOf(body)).toEqual(fw.request.bridge);
    expect(typeof body.enabled).toBe('boolean');
    expect(body.model).toBe('generic');
  });

  test('POST /api/beacon', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'settings');
    await expect(page.locator('#bcPort')).toHaveValue('14555');
    await page.locator('#saveBc').click();
    await expect(page.locator('#bcMsg')).toHaveText('Saved');
    const body = dev.lastBody('/api/beacon');
    expect(keysOf(body)).toEqual(fw.request.beacon);
    expect(body).toEqual({ enabled: false, address: '255.255.255.255', port: 14555, cooldownS: 2, heartbeatS: 60, band: false, antennas: false, tx: false, pttIsChange: false });
  });

  test('POST /api/serial-bridge', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#sbModel')).toHaveValue('ftdx10');
    await page.locator('#saveSb').click();
    await expect(page.locator('#sbMsg')).toHaveText('Saved');
    expect(keysOf(dev.lastBody('/api/serial-bridge'))).toEqual(fw.request.serialBridge);
  });

  test('POST /api/network, /api/auth, /api/options', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'settings');
    await expect(page.locator('#user')).toHaveValue(/./);
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveClass(/ok/);
    expect(keysOf(dev.lastBody('/api/network'))).toEqual(fw.request.network);
    await page.locator('#apass').fill('secret-1');
    await page.locator('#saveAuth').click();
    await expect(page.locator('#authMsg')).toHaveClass(/ok/);
    expect(keysOf(dev.lastBody('/api/auth'))).toEqual(fw.request.auth);
    await page.locator('#hsp').uncheck();
    await expect(page.locator('#hspMsg')).toHaveClass(/ok/);
    expect(keysOf(dev.lastBody('/api/options'))).toEqual(fw.request.options);
    expect(typeof dev.lastBody('/api/options').hotSwitchProtect).toBe('boolean');
  });

  test('POST /api/fire and /api/factory-reset', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'rules');
    await ruleRows(page).nth(0).locator('button.f').first().click();
    await expect(page.locator('#rulesMsg')).toHaveClass(/ok/);
    expect(keysOf(dev.lastBody('/api/fire'))).toEqual(fw.request.fire);

    await openTab(page, 'settings');
    page.once('dialog', d => d.accept(fw.factoryResetWord));
    await page.locator('#reset').click();
    await expect(page.locator('#sysMsg')).toHaveClass(/ok/);
    expect(keysOf(dev.lastBody('/api/factory-reset'))).toEqual(fw.request.factoryReset);
  });

  test('POST /api/update: query parameters and raw chunks', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'settings');
    const image = fakeFirmware('1.5.0:normal', fw.update.maxChunk * 2 + 5);
    await page.locator('#fwFile').setInputFiles({ name: 'b.bin', mimeType: 'application/octet-stream', buffer: image });
    page.once('dialog', d => d.accept());
    await page.locator('#fwInstall').click();
    await expect(page.locator('#fwMsg')).toHaveClass(/ok/);
    const chunks = dev.callsTo('/api/update', 'POST');
    for (const c of chunks) expect(Object.keys(c.body).filter(k => k !== 'length').sort()).toEqual(fw.request.update);
    expect(chunks.map(c => [c.body.offset, c.body.length])).toEqual([['0', fw.update.maxChunk], [String(fw.update.maxChunk), fw.update.maxChunk], [String(fw.update.maxChunk * 2), 5]]);
  });

  test('the UI uses the HTTP methods the firmware registers', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'rules');
    await openTab(page, 'connect');
    await openTab(page, 'settings');
    await page.locator('#hsp').uncheck();
    await expect(page.locator('#hspMsg')).toHaveClass(/ok/);
    const registered = new Set(fw.routes);
    for (const c of dev.calls) expect(registered, `${c.method} ${c.path}`).toContain(`${c.method} ${c.path}`);
  });
});

test.describe('serial: mock vs firmware', () => {
  test('info line has the same fields as SerialConfigService::sendInfo', () => {
    sameFields(fields(defaultSerialInfo), fw.response.serialInfo, 'serial info');
  });

  test('the page sends exactly the commands the firmware knows', () => {
    const sent = new Set([...serialHtml.matchAll(/cmd: '(\w+)'/g)].map(m => m[1]));
    expect(sorted(sent)).toEqual(fw.serialCommands);
  });

  test('every command that reboots is known to the mock', () => {
    expect(Object.keys(serialReboots).sort()).toEqual(fw.serialCommands.filter(c => c !== 'get'));
  });

  test('commands carry the fields the firmware reads', async ({ page }) => {
    await page.addInitScript(installSerial, { info: defaultSerialInfo, reboots: serialReboots });
    await page.goto('/serial-config.html');
    await page.locator('#connect').click();
    await expect(page.locator('#portBadge')).toHaveText('connected');
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveClass(/ok/);
    await page.locator('#saveFlex').click();
    await expect(page.locator('#flexMsg')).toHaveClass(/ok/);
    await page.locator('#saveAuth').click();
    await expect(page.locator('#authMsg')).toHaveClass(/ok/);
    const sent = await page.evaluate(() => window.__serial.sent);
    const body = name => { const { cmd, ...rest } = sent.find(c => c.cmd === name); return Object.keys(rest).sort(); };
    expect(body('setNetwork')).toEqual(fw.request.serialNetwork);
    expect(body('setFlex')).toEqual(fw.request.serialFlex);
    expect(body('setAuth')).toEqual(fw.request.serialAuth);
  });

  test('the page understands the firmware reply format', async ({ page }) => {
    // sendOk() -> {type:"ok", cmd, reboot}; sendError() -> {type:"error", message}
    await page.addInitScript(installSerial, { info: defaultSerialInfo, reboots: serialReboots });
    await page.goto('/serial-config.html');
    await page.locator('#connect').click();
    await expect(page.locator('#portBadge')).toHaveText('connected');
    await page.evaluate(() => { window.__serial.fail = { setAuth: 'invalid user' }; });
    await page.locator('#saveAuth').click();
    await expect(page.locator('#authMsg')).toHaveText('invalid user');
  });
});
