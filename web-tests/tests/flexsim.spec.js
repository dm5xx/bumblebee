// Self-tests of the FlexRadio simulator (tools/flexsim/): protocol as the firmware uses it
// (src/radio/FlexRadioSource.cpp, FlexProtocol.cpp), random activity, config validation, the GUI, and the contest
// logger sender (logger-sender.js) against what core/LoggerPacket.cpp parses.

const { test, expect } = require('@playwright/test');
const fs = require('fs');
const os = require('os');
const path = require('path');
const net = require('net');

const { Simulator, createGuiServer, loadBands, sanitize, KNOWN_MODES } = require('../../tools/flexsim/flexsim');
const { randomFrequency } = require('../../tools/flexsim/activity');

const bands = loadBands();
const band = name => bands.find(b => b.name === name);

function tempConfig() {
  return path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'flexsim-')), 'config.json');
}

async function startSim(radio1) {
  const sim = new Simulator({ bands, configFile: tempConfig(), log: () => {}, portFor: () => 0 });
  await sim.startAll();
  if (radio1) await sim.apply(0, radio1);
  return sim;
}

// Line-based client like the firmware's: collects lines, waits for a matching one.
function connect(port) {
  return new Promise((resolve, reject) => {
    const lines = [];
    const waiters = [];
    let pending = '';
    const socket = net.connect(port, '127.0.0.1', () => resolve({
      lines,
      send: line => socket.write(line + '\n'),
      waitFor(pattern, timeoutMs = 3000) {
        const found = lines.find(l => pattern.test(l));
        if (found) return Promise.resolve(found);
        return new Promise((ok, fail) => {
          const timer = setTimeout(() => fail(new Error(`timeout waiting for ${pattern}`)), timeoutMs);
          waiters.push({ pattern, ok: l => { clearTimeout(timer); ok(l); } });
        });
      },
      close: () => socket.destroy(),
    }));
    socket.on('error', reject);
    socket.on('data', data => {
      pending += data.toString('latin1');
      let nl;
      while ((nl = pending.indexOf('\n')) >= 0) {
        const line = pending.slice(0, nl);
        pending = pending.slice(nl + 1);
        lines.push(line);
        for (let i = waiters.length - 1; i >= 0; --i) {
          if (waiters[i].pattern.test(line)) waiters.splice(i, 1)[0].ok(line);
        }
      }
    });
  });
}

const quiet = { freqMaxS: 0, modeMaxS: 0, pttMaxS: 0 };

test('flexsim reads the band plan from the firmware source', () => {
  expect(band('20m')).toEqual({ name: '20m', minHz: 14000000, maxHz: 14350000 });
  expect(band('60m')).toBeTruthy();
  for (let i = 0; i < 200; ++i) {
    const hz = randomFrequency(band('60m'), Math.random);
    expect(hz).toBeGreaterThanOrEqual(band('60m').minHz);
    expect(hz).toBeLessThanOrEqual(band('60m').maxHz);
  }
});

test('flexsim config is clamped and falls back on bad input', () => {
  const previous = sanitize({}, { enabled: false, slices: [{ band: '20m' }], txSlice: 0, freqMaxS: 5, modeMaxS: 5,
    pttMaxS: 5, pttHoldMaxS: 3, modes: ['USB'] }, bands);
  const out = sanitize({ enabled: true, slices: new Array(6).fill({ band: '40m' }).concat(), txSlice: 9,
    freqMaxS: -3, modeMaxS: 99999, pttMaxS: 'x', pttHoldMaxS: 0, modes: ['CW', 'BOGUS'] }, previous, bands);
  expect(out.slices).toHaveLength(4);
  expect(out.txSlice).toBe(3);
  expect(out).toMatchObject({ enabled: true, freqMaxS: 0, modeMaxS: 3600, pttMaxS: 5, pttHoldMaxS: 1, modes: ['CW'] });
  expect(sanitize({ slices: [{ band: 'nope' }], modes: ['BOGUS'] }, previous, bands))
    .toMatchObject({ slices: [{ band: '20m' }], modes: ['USB'] });
  expect(KNOWN_MODES).toContain('DIGU');
});

test('flexsim speaks the handshake, info and subscriptions like the firmware expects', async () => {
  const sim = await startSim({ enabled: true, slices: [{ band: '20m' }, { band: '40m' }], txSlice: 1, ...quiet });
  const port = sim.radios[0].radio.port;
  expect(port).toBeGreaterThan(0);
  const c = await connect(port);
  try {
    await c.waitFor(/^V\d+\.\d+/);
    const handle = (await c.waitFor(/^H[0-9A-F]{8}$/)).slice(1);
    c.send('C1|info');
    expect(await c.waitFor(/^R1\|/)).toMatch(/^R1\|0\|model="FLEX-SIM",chassis_serial="SIM-0001"/);
    c.send('C2|sub slice all');
    await c.waitFor(/^R2\|0\|/);
    const a = await c.waitFor(/\|slice 0 /);
    const b = await c.waitFor(/\|slice 1 /);
    expect(a.startsWith(`S${handle}|`)).toBe(true);
    const hzA = Number(/RF_frequency=([\d.]+)/.exec(a)[1]) * 1e6;
    expect(hzA).toBeGreaterThanOrEqual(band('20m').minHz);
    expect(hzA).toBeLessThanOrEqual(band('20m').maxHz);
    expect(a).toMatch(/in_use=1 .*tx=0 index_letter=A/);
    expect(b).toMatch(/tx=1 index_letter=B/);
    c.send('C3|sub radio all');
    await c.waitFor(/^R3\|0\|/);
    await c.waitFor(/\|interlock state=READY/);
    c.send('C4|ping');
    await c.waitFor(/^R4\|0\|/);

    // Fewer slices: the dropped one is reported as not in use.
    await sim.apply(0, { slices: [{ band: '20m' }] });
    await c.waitFor(/\|slice 1 in_use=0/);

    // Manual PTT walks through the interlock states.
    sim.setManualPtt(0, true);
    await c.waitFor(/interlock state=PTT_REQUESTED/);
    await c.waitFor(/interlock state=TRANSMITTING/);
    sim.setManualPtt(0, false);
    await c.waitFor(/interlock state=UNKEY_REQUESTED/);
    await c.waitFor(/interlock state=READY/);
  } finally {
    c.close();
    await sim.stopAll();
  }
});

test('flexsim serves several clients and changes frequency and mode at random', async () => {
  const sim = await startSim({ enabled: true, slices: [{ band: '15m' }], freqMaxS: 1, modeMaxS: 1, pttMaxS: 0,
    modes: ['USB', 'CW'] });
  const port = sim.radios[0].radio.port;
  const [c1, c2] = await Promise.all([connect(port), connect(port)]);
  try {
    for (const c of [c1, c2]) { await c.waitFor(/^H/); c.send('C1|sub slice all'); await c.waitFor(/\|slice 0 /); }
    expect(sim.radios[0].radio.snapshot().clients).toHaveLength(2);
    const first = c1.lines.filter(l => /\|slice 0 /.test(l)).length;
    await expect.poll(() => c1.lines.filter(l => /\|slice 0 /.test(l)).length, { timeout: 4000 }).toBeGreaterThan(first + 1);
    const sliceLines = c2.lines.filter(l => /\|slice 0 /.test(l));
    for (const line of sliceLines) {
      const hz = Number(/RF_frequency=([\d.]+)/.exec(line)[1]) * 1e6;
      expect(hz).toBeGreaterThanOrEqual(band('15m').minHz);
      expect(hz).toBeLessThanOrEqual(band('15m').maxHz);
      expect(line).toMatch(/mode=(USB|CW) /);
    }
  } finally {
    c1.close();
    c2.close();
    await sim.stopAll();
  }
});

test('flexsim reports a busy port instead of crashing', async () => {
  const blocker = net.createServer();
  await new Promise(r => blocker.listen(0, '0.0.0.0', r));
  const busy = blocker.address().port;
  const sim = new Simulator({ bands, configFile: tempConfig(), log: () => {}, portFor: () => busy });
  try {
    await sim.apply(0, { enabled: true });
    expect(sim.radios[0].radio.snapshot()).toMatchObject({ listening: false, error: `port ${busy} already in use` });
  } finally {
    await sim.stopAll();
    blocker.close();
  }
});

test('flexsim GUI switches radios on, edits slices and keys PTT', async ({ page }) => {
  const configFile = tempConfig();
  const sim = new Simulator({ bands, configFile, log: () => {}, portFor: () => 0 });
  await sim.startAll();
  const gui = createGuiServer(sim);
  await new Promise(r => gui.listen(0, '127.0.0.1', r));
  try {
    await page.goto(`http://127.0.0.1:${gui.address().port}/`);
    const cards = page.locator('#radios section.card');
    await expect(cards).toHaveCount(8);
    const second = cards.nth(1);
    await expect(second.locator('[data-live=status]')).toHaveText('off');

    await second.locator('[data-key=enabled]').check();
    await expect(second.locator('[data-live=status]')).toHaveText('waiting');
    await expect(second.locator('[data-live=addr]')).toHaveText(/:\d+$/);

    await second.locator('[data-key=count]').selectOption('3');
    await expect(second.locator('tr[data-slice]')).toHaveCount(3);
    await second.locator('[data-band="2"]').selectOption('6m');
    await expect(second.locator('tr[data-slice="2"] [data-live=hz]')).toHaveText(/^5[01]\.\d{6}$/);

    await second.locator('[data-ptt]').click();
    await expect(second).toHaveClass(/(^| )tx( |$)/);
    await expect(second.locator('[data-live=ptt]')).toHaveAttribute('title', 'TRANSMITTING');
    await second.locator('[data-ptt]').click();
    await expect(second).not.toHaveClass(/(^| )tx( |$)/);
    await expect(second.locator('[data-live=ptt]')).toHaveAttribute('title', 'READY');

    // Settings survive a restart (saved next to the script).
    const saved = JSON.parse(fs.readFileSync(configFile, 'utf8')).radios[1];
    expect(saved).toMatchObject({ enabled: true, slices: [{ band: '20m' }, { band: '40m' }, { band: '6m' }] });
  } finally {
    gui.close();
    await sim.stopAll();
  }
});

test('flexsim ports stay outside the ports the tests and load test use', () => {
  const { BASE_PORT, RADIO_COUNT } = require('../../tools/flexsim/flexsim');
  const ports = Array.from({ length: RADIO_COUNT }, (_, i) => BASE_PORT + i);
  for (const used of [4173, 4992, 8089]) expect(ports).not.toContain(used);
});

test('flexsim URL sink answers every URL with 200 and lists the hits', async ({ page }) => {
  const http = require('http');
  const { UrlSink } = require('../../tools/flexsim/url-sink');
  const { SINK_PORT } = require('../../tools/flexsim/flexsim');
  expect([4173, 4992, 8089]).not.toContain(SINK_PORT);
  const sink = new UrlSink({ port: 0 });
  const sim = new Simulator({ bands, configFile: tempConfig(), log: () => {}, portFor: () => 0, sink });
  await sim.startAll();
  const gui = createGuiServer(sim);
  await new Promise(r => gui.listen(0, '127.0.0.1', r));
  const get = path => new Promise((resolve, reject) => {
    http.get({ host: '127.0.0.1', port: sink.port, path }, res => {
      let body = '';
      res.on('data', c => { body += c; });
      res.on('end', () => resolve({ status: res.statusCode, body }));
    }).on('error', reject);
  });
  try {
    expect(await get('/20m/on')).toEqual({ status: 200, body: 'ok\n' });
    expect(await get('/20m/off?x=1')).toMatchObject({ status: 200 });
    expect(sink.snapshot()).toMatchObject({ listening: true, count: 2, hits: [{ method: 'GET', path: '/20m/off?x=1' }, { path: '/20m/on' }] });

    await page.goto(`http://127.0.0.1:${gui.address().port}/`);
    await expect(page.locator('[data-sink=status]')).toHaveText('2 hits');
    await expect(page.locator('[data-sink=addr]')).toHaveText(new RegExp(`:${sink.port}$`));
    await expect(page.locator('[data-sink=hits] > div').first()).toContainText('GET /20m/off?x=1');
    await page.locator('[data-sink=clear]').click();
    await expect(page.locator('[data-sink=status]')).toHaveText('0 hits');
    await expect(page.locator('[data-sink=hits]')).toHaveText('No URL called yet');
  } finally {
    gui.close();
    await sim.stopAll();
  }
});

// ---- contest logger sender (logger-sender.js) ----
const dgram = require('dgram');
const { SimLogger, sanitizeLogger, defaultLogger, radioInfoXml, parseTarget } = require('../../tools/flexsim/logger-sender');

// UDP receiver on loopback; collects RadioInfo packets as text.
function udpReceiver() {
  return new Promise(resolve => {
    const socket = dgram.createSocket('udp4');
    const packets = [];
    socket.on('message', m => packets.push(m.toString('utf8')));
    socket.bind(0, '127.0.0.1', () => resolve({ packets, port: socket.address().port, close: () => new Promise(r => socket.close(r)) }));
  });
}
// The tags core/LoggerPacket.cpp reads.
const tag = (xml, name) => { const m = new RegExp(`<${name}>([^<]*)</${name}>`).exec(xml); return m ? m[1] : undefined; };

test('logger config is clamped and falls back on bad input', () => {
  const base = defaultLogger(0);
  expect(sanitizeLogger({ app: 'WinTest', target: 'nonsense', role: 'X', activeRadio: 9, bandMaxS: -5 }, base, bands))
    .toMatchObject({ app: 'N1MM', target: base.target, role: '', activeRadio: 2, bandMaxS: 0 });
  expect(sanitizeLogger({ station: '  ' + 'Y'.repeat(40) + ' ' }, base, bands).station).toBe('Y'.repeat(31));
  expect(sanitizeLogger({ station: 'A<b>&c' }, base, bands).station).toBe('Abc');
  // OpsLog reports radio 1 only.
  expect(sanitizeLogger({ app: 'OpsLog', radios: [{ band: '20m' }, { band: '40m' }], activeRadio: 2 }, base, bands))
    .toMatchObject({ radios: [{ band: '20m' }], activeRadio: 1 });
  expect(sanitizeLogger({ radios: [{ band: 'nope' }] }, base, bands).radios).toEqual([{ band: '20m' }]);
  expect(parseTarget('192.168.1.255:12060')).toEqual({ host: '192.168.1.255', port: 12060 });
  for (const bad of ['192.168.1.256:12060', '10.0.0.1', '10.0.0.1:0', 'host:12060']) expect(parseTarget(bad), bad).toBeNull();
});

test('logger packets carry the fields of N1MM, DXLog and OpsLog', () => {
  const radio = { nr: 2, hz: 21025000, mode: 'CW' };
  const n1mm = radioInfoXml({ ...defaultLogger(0), activeRadio: 2 }, radio, 2);
  expect(n1mm).toMatch(/^<\?xml[^>]*\?>\r\n<RadioInfo>/);
  expect(n1mm.trim().endsWith('</RadioInfo>')).toBe(true);
  expect([tag(n1mm, 'app'), tag(n1mm, 'StationName'), tag(n1mm, 'RadioNr'), tag(n1mm, 'TXFreq'), tag(n1mm, 'ActiveRadioNr'), tag(n1mm, 'IsRunning')])
    .toEqual(['N1MM', 'CONTEST-PC1', '2', '2102500', '2', 'True']);
  expect(tag(n1mm, 'Station')).toBeUndefined();

  const dxlog = radioInfoXml({ ...defaultLogger(1), running: false }, { nr: 1, hz: 7010000, mode: 'CW' }, 1);
  expect([tag(dxlog, 'app'), tag(dxlog, 'Station'), tag(dxlog, 'StationType'), tag(dxlog, 'Technique'), tag(dxlog, 'IsRunning'), tag(dxlog, 'Freq')])
    .toEqual(['DXLog', 'STN2', 'M', 'SO1R', 'False', '701000']);
  expect(tag(dxlog, 'StationName')).toBeUndefined();
  expect(radioInfoXml({ ...defaultLogger(1), role: '' }, { nr: 1, hz: 7010000, mode: 'CW' }, 1)).not.toContain('StationType');

  const ops = radioInfoXml({ ...defaultLogger(0), app: 'OpsLog', station: 'F4BPO', radios: [{ band: '20m' }], activeRadio: 1 }, { nr: 1, hz: 14025000, mode: 'CW' }, 1);
  expect(ops).not.toMatch(/[\r\n]/);
  expect(ops).not.toContain('<app>');
  expect([tag(ops, 'StationName'), tag(ops, 'RadioNr'), tag(ops, 'TXFreq'), tag(ops, 'ActiveRadioNr')]).toEqual(['F4BPO', '1', '1402500', '1']);
  // Below the firmware's packet limit (core/LoggerPacket.h kMaxLoggerPacket = 2048, Mongoose buffer 1460).
  for (const p of [n1mm, dxlog, ops]) expect(Buffer.byteLength(p)).toBeLessThan(1460);
});

test('logger sends one packet per radio and again when the TX radio swaps', async () => {
  const rx = await udpReceiver();
  const logger = new SimLogger({ id: 1, bands });
  try {
    await logger.apply({ enabled: true, app: 'N1MM', target: `127.0.0.1:${rx.port}`, radios: [{ band: '20m' }, { band: '15m' }], activeRadio: 1, bandMaxS: 0, swapMaxS: 0, runMaxS: 0 });
    await expect.poll(() => rx.packets.length).toBe(2);
    expect(rx.packets.map(p => tag(p, 'RadioNr'))).toEqual(['1', '2']);
    expect(rx.packets.map(p => tag(p, 'ActiveRadioNr'))).toEqual(['1', '1']);
    const hz20 = Number(tag(rx.packets[0], 'Freq')) * 10;
    expect(hz20 >= band('20m').minHz && hz20 <= band('20m').maxHz).toBe(true);
    logger.swap();
    await expect.poll(() => rx.packets.length).toBe(4);
    expect(rx.packets.slice(2).map(p => tag(p, 'ActiveRadioNr'))).toEqual(['2', '2']);
    logger.bandChange(0);
    await expect.poll(() => rx.packets.length).toBe(6);
    expect(tag(rx.packets[4], 'Freq')).not.toBe(tag(rx.packets[0], 'Freq'));
    expect(logger.snapshot()).toMatchObject({ sending: true, sent: 6, activeRadio: 2 });
    await logger.apply({ enabled: false });
    expect(logger.snapshot()).toMatchObject({ sending: false, radios: [] });
  } finally {
    await logger.stop();
    await rx.close();
  }
});

test('flexsim GUI configures a contest logger and saves it', async ({ page }) => {
  const rx = await udpReceiver();
  const configFile = tempConfig();
  const sim = new Simulator({ bands, configFile, log: () => {}, portFor: () => 0 });
  await sim.startAll();
  const gui = createGuiServer(sim);
  await new Promise(r => gui.listen(0, '127.0.0.1', r));
  try {
    await page.goto(`http://127.0.0.1:${gui.address().port}/`);
    const cards = page.locator('#loggers section.card');
    await expect(cards).toHaveCount(2);
    const second = cards.nth(1);
    await expect(second.locator('[data-live=status]')).toHaveText('off');
    await second.locator('[data-key=target]').fill(`127.0.0.1:${rx.port}`);
    await second.locator('[data-key=bandMaxS]').fill('0');
    await second.locator('[data-key=runMaxS]').fill('0');
    await second.locator('[data-key=enabled]').check();
    await expect(second.locator('[data-live=status]')).toHaveText(/^\d+ sent$/);
    await expect.poll(() => rx.packets.length).toBeGreaterThan(0);
    expect(tag(rx.packets[0], 'Station')).toBe('STN2');
    await expect(second.locator('[data-key=role]')).toBeEnabled();
    await second.locator('[data-key=app]').selectOption('OpsLog');
    await expect(second.locator('[data-key=role]')).toBeDisabled();
    await expect(second.locator('[data-key=count]')).toBeDisabled();
    await expect.poll(() => rx.packets.some(p => !p.includes('<app>'))).toBe(true);
    const saved = JSON.parse(fs.readFileSync(configFile, 'utf8')).loggers[1];
    expect(saved).toMatchObject({ enabled: true, app: 'OpsLog', target: `127.0.0.1:${rx.port}` });
  } finally {
    gui.close();
    await sim.stopAll();
    await rx.close();
  }
});

// ---- TCI server (tci-server.js) ----
// WebSocket client (Node's own, so the hand-written server side is tested against a real one).
async function tciClient(port) {
  const received = [];
  const ws = new WebSocket(`ws://127.0.0.1:${port}/`);
  ws.onmessage = e => received.push(...String(e.data).split(';').filter(Boolean));
  await new Promise((resolve, reject) => { ws.onopen = resolve; ws.onerror = reject; });
  const has = async command => expect.poll(() => received).toContain(command);
  return { received, has, send: text => ws.send(text), close: () => ws.close() };
}
async function startTci(config) {
  const sim = new Simulator({ bands, configFile: tempConfig(), log: () => {}, portFor: () => 0, tciPort: 0 });
  await sim.applyTci({ enabled: true, slices: [{ band: '20m' }, { band: '40m' }], freqMaxS: 0, modeMaxS: 0, pttMaxS: 0, modes: ['CW'], ...config });
  return sim;
}

test('TCI simulator as Thetis: greeting, reads, receivers off while transmitting', async () => {
  const sim = await startTci({ profile: 'thetis' });
  const c = await tciClient(sim.tci.radio.port);
  try {
    await c.has('ready');
    expect(c.received[0]).toMatch(/^protocol:/);
    expect(c.received).toEqual(expect.arrayContaining(['device:HERMESLITE', 'trx_count:2', 'channels_count:2', 'modulation:0,CWU', 'modulation:1,CWL', 'rx_enable:0,true']));
    const hz = Number(c.received.find(l => l.startsWith('vfo:0,0,')).split(',')[2]);
    expect(hz >= band('20m').minHz && hz <= band('20m').maxHz).toBe(true);
    // The reads and the keep-alive of the firmware (core/TciRigState readRequests).
    c.received.length = 0;
    c.send('vfo:0,0;rx_channel_enable:0,1;RX_ENABLE:1;');
    await c.has(`vfo:0,0,${hz}`);
    await c.has('rx_channel_enable:0,1,false');
    await c.has('rx_enable:1,true');
    expect(sim.tci.radio.writes).toBe(0);
    c.send('vfo:0,0,14100000;');
    await expect.poll(() => sim.tci.radio.writes).toBe(1);
    c.received.length = 0;
    sim.keyManually(sim.tci.radio, true);
    await c.has('trx:0,true');
    expect(c.received.indexOf('rx_enable:0,false')).toBeLessThan(c.received.indexOf('trx:0,true'));
    sim.keyManually(sim.tci.radio, false);
    await c.has('trx:0,false');
    await c.has('rx_enable:0,true');
  } finally { c.close(); await sim.stopAll(); }
});

test('TCI simulator as ExpertSDR3: lower-case modes, split sends the VFO B frequency, receivers stay on', async () => {
  const sim = await startTci({ profile: 'expertsdr3', split: true });
  const c = await tciClient(sim.tci.radio.port);
  try {
    await c.has('ready');
    expect(c.received).toEqual(expect.arrayContaining(['device:SunSDR2PRO', 'modulation:0,cw', 'split_enable:0,true', 'rx_channel_enable:0,1,false']));
    const vfoB = c.received.find(l => l.startsWith('vfo:0,1,')).split(',')[2];
    expect(c.received).toContain(`tx_frequency:${vfoB}`);
    c.received.length = 0;
    sim.keyManually(sim.tci.radio, true);
    await c.has('trx:0,true');
    expect(c.received.some(l => l.startsWith('rx_enable'))).toBe(false);
  } finally { c.close(); await sim.stopAll(); }
});

test('network faults: pieces keep every message intact and in order, silence and reset reach the client', async () => {
  const sim = await startTci({ profile: 'thetis' });
  sim.fault.set('split');
  sim.fault.dropMs = 300;
  const c = await tciClient(sim.tci.radio.port);
  try {
    await c.has('ready');
    expect(c.received).toEqual(sim.tci.radio.greeting());
    c.received.length = 0;
    sim.keyManually(sim.tci.radio, true);
    sim.fault.set('none');
    sim.keyManually(sim.tci.radio, false);  // written without fault, but after the pieces still on the way
    await c.has('trx:0,false');
    expect(c.received.indexOf('trx:0,true')).toBeLessThan(c.received.indexOf('trx:0,false'));
    sim.fault.set('mute');
    c.received.length = 0;
    c.send('vfo:0,0;');
    await new Promise(r => setTimeout(r, 200));
    expect(c.received).toEqual([]);
    expect(sim.tci.radio.snapshot().clients).toHaveLength(1);
    sim.fault.set('drop');
    await expect.poll(() => sim.tci.radio.snapshot().clients).toHaveLength(0);
    expect(() => sim.fault.set('nonsense')).toThrow();
  } finally { c.close(); await sim.stopAll(); }
});

test('network fault of the GUI applies to the running simulator', async ({ page }) => {
  const sim = new Simulator({ bands, configFile: tempConfig(), log: () => {}, portFor: () => 0, tciPort: 0 });
  await sim.startAll();
  const gui = createGuiServer(sim);
  await new Promise(r => gui.listen(0, '127.0.0.1', r));
  try {
    await page.goto(`http://127.0.0.1:${gui.address().port}/`);
    await expect(page.locator('#fault')).toHaveValue('none');
    await page.locator('#fault').selectOption('mute');
    await expect.poll(() => sim.fault.mode).toBe('mute');
  } finally { gui.close(); await sim.stopAll(); }
});

test('TCI simulator card switches it on and keeps the settings', async ({ page }) => {
  const configFile = tempConfig();
  const sim = new Simulator({ bands, configFile, log: () => {}, portFor: () => 0, tciPort: 0 });
  await sim.startAll();
  const gui = createGuiServer(sim);
  await new Promise(r => gui.listen(0, '127.0.0.1', r));
  try {
    await page.goto(`http://127.0.0.1:${gui.address().port}/`);
    const card = page.locator('#tci section.card');
    await expect(card.locator('[data-live=status]')).toHaveText('off');
    await card.locator('[data-key=enabled]').check();
    await expect(card.locator('[data-live=status]')).toHaveText('waiting');
    await card.locator('[data-key=profile]').selectOption('expertsdr3');
    await card.locator('[data-key=split]').check();
    await card.locator('[data-ptt]').click();
    await expect(card).toHaveClass(/(^| )tx( |$)/);
    await expect.poll(() => JSON.parse(fs.readFileSync(configFile, 'utf8')).tci).toMatchObject({ enabled: true, profile: 'expertsdr3', split: true });
  } finally { gui.close(); await sim.stopAll(); }
});
