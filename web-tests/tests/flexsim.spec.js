// Self-tests of the FlexRadio simulator (tools/flexsim/): protocol as the firmware uses it
// (src/radio/FlexRadioSource.cpp, FlexProtocol.cpp), random activity, config validation and the GUI.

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
    const cards = page.locator('section.card');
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
