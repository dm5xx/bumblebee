// Stateful mock of the Bumblebee device: REST API (/api/*) and the live WebSocket (/ws).
// Tests mutate `dev` (rules, radio, settings, ...) before the page loads, or afterwards followed by dev.push().

const fw = require('./firmware');

// Limits and the band plan come straight from the firmware sources, so the mock cannot drift from them.
const BANDS = fw.bands;
const bandName = hz => (BANDS.find(b => hz >= b.minHz && hz <= b.maxHz) || { name: '' }).name;

const RELAY = 'http://192.168.0.104:59';

function makeDevice() {
  const dev = {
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
    sliceCount: fw.limits.sliceCount,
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
    radio: {
      source: 'FlexRadio', tag: 'FLEX', link: 'connected', rxAntennas: 'ANT1,ANT2', txAntennas: 'ANT1,ANT2', ptt: false,
      slices: [
        { index: 0, name: 'A', tx: true, hasFrequency: true, frequencyHz: 14074000, mode: 'DIGU', rxAnt: 'ANT1', txAnt: 'ANT1', band: '20m', activeRule: 0 },
        { index: 1, name: 'B', tx: false, hasFrequency: true, frequencyHz: 7100000, mode: 'LSB', rxAnt: 'ANT2', txAnt: 'ANT2', band: '40m', activeRule: 1 },
      ],
    },
    hotSwitch: { enabled: true, holding: false },

    // /api/fires
    fires: { uptimeS: 1000, recent: [], urls: {} },

    // /api/connection
    connection: {
      source: 'FlexRadio', host: '192.168.0.118', port: 4992, link: 'connected',
      info: [['Radio', 'FLEX-6600'], ['Firmware', 'v3.5.9'], ['Slices', '2']],
    },

    // /api/settings
    settings: {
      version: '1.4.2', hostname: 'bumblebee', network: 'connected', link: '100 Mbps full duplex', ip: '192.168.1.50',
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
      sliceCount: dev.sliceCount, bands: dev.bands, placeholders: dev.placeholders, rules: dev.rules.map(withBand),
    }),
    'POST /api/rules': body => {
      if (!Array.isArray(body.rules)) return fail('Expected "rules":[...]');
      dev.rules = body.rules; dev.placeholders = body.placeholders || [];
      return ok();
    },
    'POST /api/fire': body => (/^http:\/\//i.test(body.url || '') ? ok() : fail('URL must start with http://')),
    'GET /api/connection': () => ({ ...dev.connection }),
    'POST /api/connection': body => { dev.connection.host = body.host; dev.connection.port = body.port; return ok(); },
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
      type: fw.backup.type, version: fw.backup.version, firmware: dev.settings.version,
      flex: { host: dev.connection.host, port: dev.connection.port },
      options: { hotSwitchProtect: dev.settings.hotSwitchProtect },
      placeholders: dev.placeholders, rules: dev.rules.map(withBand),
    }),
    'POST /api/backup': body => {
      if (body.type !== fw.backup.type || body.version !== fw.backup.version) return fail('Not a Bumblebee backup (version ' + fw.backup.version + ')');
      if (!Array.isArray(body.rules)) return fail('Expected "rules":[...]');
      dev.rules = body.rules; dev.placeholders = body.placeholders || [];
      if (body.flex) { dev.connection.host = body.flex.host; dev.connection.port = body.flex.port; }
      if (body.options && typeof body.options.hotSwitchProtect === 'boolean') dev.settings.hotSwitchProtect = dev.hotSwitch.enabled = body.options.hotSwitchProtect;
      return ok();
    },
  };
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
          headers: { 'content-disposition': 'attachment; filename="bumblebee-backup.json"' },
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
