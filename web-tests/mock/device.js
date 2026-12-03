// Stateful mock of the Bumblebxx device: REST API (/api/*) and the live WebSocket (/ws).
// Tests mutate `dev` (rules, radio, settings, ...) before the page loads, or afterwards followed by dev.push().

const fw = require('./firmware');

// Limits and the band plan come straight from the firmware sources, so the mock cannot drift from them.
const BANDS = fw.bands;
const bandName = hz => (BANDS.find(b => hz >= b.minHz && hz <= b.maxHz) || { name: '' }).name;

const RELAY = 'http://192.168.0.104:59';

// Live radio state per source, as the firmware reports it.
const flexRadio = () => ({
  source: 'FlexRadio', tag: 'FLEX', ...fw.view.flex, link: 'connected', rxAntennas: 'ANT1,ANT2', txAntennas: 'ANT1,ANT2', ptt: false,
  slices: [
    { index: 0, name: 'A', tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'DIGU', rxAnt: 'ANT1', txAnt: 'ANT1', band: '20m', activeRule: 0 },
    { index: 1, name: 'B', tx: false, hasFrequency: true, frequencyHz: 7100000, mode: 'LSB', rxAnt: 'ANT2', txAnt: 'ANT2', band: '40m', activeRule: 1 },
  ],
});
const civRadio = () => ({
  source: 'Icom CI-V', tag: 'CIV', ...fw.view.civ, link: 'connected', rxAntennas: 'ANT1,ANT2', txAntennas: 'ANT1,ANT2', ptt: false,
  slices: [
    { index: 0, name: fw.channels.civ[0].name, tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'USB', rxAnt: 'ANT1', txAnt: 'ANT1', band: '20m', activeRule: -1 },
    { index: 1, name: fw.channels.civ[1].name, tx: false, hasFrequency: true, frequencyHz: 7074000, mode: 'LSB', rxAnt: 'ANT1', txAnt: 'ANT1', band: '40m', activeRule: -1 },
  ],
});
const SCENARIOS = [{ id: 'bands', name: 'Band change (next band every 3 s)' }, { id: 'tune', name: 'Tuning (5 kHz steps every 0.5 s)' }];

// options.simulation: the device runs the simulation firmware (env wt32_eth01_sim) and has /api/sim.
function makeDevice(options = {}) {
  const dev = {
    simBuild: !!options.simulation,
    source: 'flex',
    calls: [],          // every API call: {path, method, body}
    fail: {},           // '/api/x' or 'POST /api/x' -> error text (answers HTTP 400 {ok:false,error})
    sockets: [],
    wsEnabled: true,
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
      { minHz: 14000000, maxHz: 14350000, url: '[relay]/set1/0/1', offUrl: '[relay]/set1/0/0', sliceMask: 1, rxAnt: '', txAnt: '' },
      { minHz: 7000000, maxHz: 7200000, url: 'http://10.0.0.5/40m', offUrl: '', sliceMask: 3, rxAnt: 'ANT1', txAnt: '' },
    ],

    // /api/state
    network: { state: 'connected', ip: '192.168.1.50' },
    radio: flexRadio(),
    hotSwitch: { enabled: true, holding: false },

    // /api/fires
    fires: { uptimeS: 1000, recent: [], urls: {} },

    // /api/connection
    connection: {
      name: 'FlexRadio', host: '192.168.0.118', port: 4992, link: 'connected',
      civ: { rigAddress: 0x94, controllerAddress: 0xE0, baud: 19200, pollMs: 200 },
      info: [['Radio', 'FLEX-6600'], ['Firmware', 'v3.5.9'], ['Slices', '2']],
    },

    // /api/bridge
    bridge: {
      enabled: false, address: 0x94, baud: 19200, intervalS: 1, running: false, reason: 'off', interface: '',
      hasFrequency: false, frequencyHz: 0, mode: '', framesSent: 0, pollsAnswered: 0,
    },

    // /api/sim (simulation firmware only)
    sim: { enabled: false, scenario: '', scenarios: SCENARIOS },

    // /api/settings
    settings: {
      version: '1.4.2', hostname: 'bumblebxx', network: 'connected', link: '100 Mbps full duplex', ip: '192.168.1.50',
      dnsServer: '192.168.1.1', mac: 'AA:BB:CC:DD:EE:FF',
      netConfig: { dhcp: true, ip: '', subnet: '', gateway: '', dns: '' },
      hotSwitchProtect: true, authUser: 'admin',
      system: {
        uptimeS: 3700, freeHeap: 150000, minFreeHeap: 120000, maxFreeBlock: 90000, heapFragmentation: 40,
        cpu: { core0: 12, core1: 3, maxLoopMs: 7 }, resetReason: 'power on',
      },
    },
  };

  dev.callsTo = (path, method) => dev.calls.filter(c => c.path === path && (!method || c.method === method));
  dev.lastBody = (path, method = 'POST') => { const c = dev.callsTo(path, method); return c.length ? c[c.length - 1].body : undefined; };

  // Switch the device to a source, as after the reboot that follows switching on the Connect page.
  dev.useSource = source => {
    dev.source = source;
    dev.radio = source === 'civ' ? civRadio() : flexRadio();
    dev.connection.name = dev.radio.source;
    dev.connection.info = source === 'civ'
      ? [['Interface', dev.sim.enabled ? 'simulated Icom rig' : 'none (CI-V hardware not configured yet)'], ['Rig address', '94']]
      : [['Radio', 'FLEX-6600'], ['Firmware', 'v3.5.9'], ['Slices', '2']];
  };

  dev.state = () => ({
    uptimeS: dev.uptimeS, network: dev.network, radio: dev.radio, hotSwitch: dev.hotSwitch,
    lastFire: { ...dev.makeFire(), busy: false }, fireSeq: dev.fireSeq,
  });
  dev.push = () => dev.sockets.forEach(ws => ws.send(JSON.stringify(dev.state())));
  dev.closeSockets = () => { dev.sockets.forEach(ws => ws.close()); dev.sockets = []; };

  // A fire record as the device reports it.
  dev.makeFire = (o = {}) => ({
    seq: 1, url: RELAY + '/set1/0/1', manual: false, off: false, rule: 0, slice: 'A', ok: true, code: 200, error: '',
    atUptimeS: 970, ms: 35, ...o,
  });

  const withBand = r => ({ ...r, band: bandName(r.minHz) });
  const ok = (rebooting = false) => ({ ok: true, reboot: rebooting });
  const fail = message => ({ __error: message });

  // One handler per firmware route. Keep the response shapes in line with src/web/RestApi.cpp; the contract
  // tests compare them with the C++ sources.
  const handlers = {
    'GET /api/state': () => dev.state(),
    'GET /api/fires': () => ({ ...dev.fires }),
    'GET /api/rules': () => ({
      maxRules: dev.maxRules, maxUrlLength: dev.maxUrlLength, ...dev.limits, frequencyRules: dev.frequencyRules,
      source: dev.source, ...fw.view[dev.source], channels: fw.channels[dev.source],
      bands: dev.bands, placeholders: dev.placeholders, rules: dev.rules.map(withBand),
    }),
    'POST /api/rules': body => {
      if (!Array.isArray(body.rules)) return fail('Expected "rules":[...]');
      const allowed = fw.channels[dev.source].reduce((m, c) => m | (1 << c.bit), 0);
      const bad = body.rules.findIndex(r => (r.sliceMask & ~allowed) !== 0);
      if (bad >= 0) return fail('Rule ' + (bad + 1) + ': slice or VFO not available for the active source');
      dev.rules = body.rules; dev.placeholders = body.placeholders || [];
      return ok();
    },
    'POST /api/fire': body => (/^http:\/\//i.test(body.url || '') ? ok() : fail('URL must start with http://')),
    'GET /api/connection': () => ({ source: dev.source, ...dev.connection }),
    'POST /api/connection': body => {
      if (body.source !== undefined && !['flex', 'civ'].includes(body.source)) return fail('Source must be "flex" or "civ"');
      dev.connection.host = body.host; dev.connection.port = body.port;
      if (body.civ) dev.connection.civ = { ...body.civ };
      if (body.source === undefined || body.source === dev.source) return ok();
      dev.rules = [];
      dev.useSource(body.source);
      return ok(true);
    },
    'GET /api/bridge': () => ({ ...dev.bridge }),
    'POST /api/bridge': body => {
      if (typeof body.enabled !== 'boolean') return fail('Expected "enabled": true or false');
      if (!(body.address >= 1 && body.address <= 0xEF)) return fail('CI-V address must be 01-EF (hex)');
      if (!(body.intervalS >= 1 && body.intervalS <= 60)) return fail('Repeat interval must be 1-60 s');
      Object.assign(dev.bridge, { enabled: body.enabled, address: body.address, baud: body.baud, intervalS: body.intervalS });
      dev.bridge.reason = !body.enabled ? 'off' : dev.source === 'civ' ? 'not available while CI-V is the source' : dev.bridge.reason;
      return ok();
    },
    'GET /api/settings': () => ({ ...dev.settings }),
    'POST /api/network': body => {
      dev.settings.netConfig = { dhcp: body.dhcp, ip: body.ip, subnet: body.subnet, gateway: body.gateway, dns: body.dns };
      return ok(true);
    },
    'POST /api/options': body => {
      if (typeof body.hotSwitchProtect !== 'boolean') return fail('Expected "hotSwitchProtect": true or false');
      dev.settings.hotSwitchProtect = body.hotSwitchProtect; dev.hotSwitch.enabled = body.hotSwitchProtect;
      return ok();
    },
    'POST /api/auth': body => { dev.settings.authUser = body.user; return ok(); },
    'POST /api/reboot': () => ok(true),
    'POST /api/factory-reset': body => (body.confirm === fw.factoryResetWord ? ok(true) : fail('Confirmation missing')),
    'GET /api/backup': () => ({
      type: fw.backup.type, version: fw.backup.version, firmware: dev.settings.version, source: dev.source,
      flex: { host: dev.connection.host, port: dev.connection.port },
      options: { hotSwitchProtect: dev.settings.hotSwitchProtect },
      placeholders: dev.placeholders, rules: dev.rules.map(withBand),
    }),
    'POST /api/backup': body => {
      if (body.type !== fw.backup.type || body.version !== fw.backup.version) return fail('Not a Bumblebxx backup (version ' + fw.backup.version + ')');
      if ((body.source || 'flex') !== dev.source) return fail('The backup is for source ' + (body.source || 'flex') + ': choose that source on the Connect page first');
      if (!Array.isArray(body.rules)) return fail('Expected "rules":[...]');
      dev.rules = body.rules; dev.placeholders = body.placeholders || [];
      if (body.flex) { dev.connection.host = body.flex.host; dev.connection.port = body.flex.port; }
      if (body.options && typeof body.options.hotSwitchProtect === 'boolean') dev.settings.hotSwitchProtect = dev.hotSwitch.enabled = body.options.hotSwitchProtect;
      return ok();
    },
  };
  if (dev.simBuild) {
    handlers['GET /api/sim'] = () => ({ ...dev.sim });
    handlers['POST /api/sim'] = body => {
      if (typeof body.enabled !== 'boolean') return fail('Expected "enabled": true or false');
      if (body.scenario && !dev.sim.scenarios.some(s => s.id === body.scenario)) return fail('Unknown scenario');
      dev.sim.enabled = body.enabled;
      if (!body.enabled || body.scenario !== undefined) dev.sim.scenario = body.enabled ? body.scenario : '';
      return ok();
    };
  }
  dev.routes = Object.keys(handlers).sort();

  // Answers like the device: {status, json} or null for an unknown route. Used by the route interceptor and
  // by the contract tests.
  dev.respond = (path, method, body) => {
    const failure = dev.fail[method + ' ' + path] ?? dev.fail[path];
    if (failure) return { status: 400, json: { ok: false, error: failure } };
    const handler = handlers[method + ' ' + path];
    if (!handler) return null;
    const json = handler(body || {});
    return json.__error ? { status: 400, json: { ok: false, error: json.__error } } : { status: 200, json };
  };

  dev.install = async page => {
    await page.route('**/api/**', async route => {
      const req = route.request();
      const path = new URL(req.url()).pathname, method = req.method();
      let body;
      try { body = req.postData() ? JSON.parse(req.postData()) : undefined; } catch (e) { body = req.postData(); }
      dev.calls.push({ path, method, body });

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
      if (!dev.wsEnabled) { ws.close(); return; }
      dev.sockets.push(ws);
      ws.send(JSON.stringify(dev.state()));
    });
  };

  return dev;
}

module.exports = { makeDevice, BANDS, RELAY, fw };
