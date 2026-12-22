// Self-tests of the end-to-end load test tools (load/). They need no device; the load test itself
// runs by hand against real hardware (load/README.md).

const { test, expect } = require('@playwright/test');
const fs = require('fs');
const os = require('os');
const path = require('path');
const net = require('net');
const http = require('http');

const fw = require('../mock/firmware');
const { buildRules, parseMix, assignKinds } = require('../load/rules');
const { FakeFlex, sliceLine } = require('../load/fake-flex');
const { Sink } = require('../load/sink');
const { FrameReader, LiveClient } = require('../load/ws-client');
const { analyze, slope } = require('../load/analyze');
const { writeReport } = require('../load/report');
const { persisted, diff } = require('../load/snapshot');
const { parseArgs, parseDuration } = require('../load/common');

const expand = (url, placeholders) => url.replace(/\[(\w+)\]/g, (_, n) => placeholders.find(p => p.name === n).value);

for (const source of ['flex', 'civ']) {
  test(`load rules for ${source} stay within the firmware limits`, () => {
    const { rules, placeholders, channels } = buildRules({ source, sinkHost: '192.168.100.100:65535' });
    expect(rules.length).toBeLessThanOrEqual(fw.limits.maxRules);
    expect(placeholders.length).toBeLessThanOrEqual(fw.limits.maxPlaceholders);
    const allowed = channels.reduce((m, c) => m | (1 << c.bit), 0);
    for (const rule of rules) {
      expect(rule.minHz).toBeLessThan(rule.maxHz);
      expect(rule.sliceMask & ~allowed).toBe(0);
      for (const url of [rule.url, rule.offUrl]) {
        expect(url.length).toBeLessThanOrEqual(fw.limits.maxUrlLength);
        expect(expand(url, placeholders).length).toBeLessThanOrEqual(fw.limits.maxExpandedUrlLength);
        expect(expand(url, placeholders)).toMatch(/^http:\/\/[\d.]+(:\d+)?\//);
      }
    }
    // Rules sharing a channel must not overlap (RuleValidator).
    for (const a of rules) {
      for (const b of rules) {
        if (a !== b && (a.sliceMask & b.sliceMask)) expect(a.maxHz < b.minHz || b.maxHz < a.minHz).toBe(true);
      }
    }
  });
}

test('URL mix: weights are spread over the rules and bad entries are refused', () => {
  const kinds = assignKinds(32, { ok: 50, hole: 50 });
  expect(kinds.filter(k => k === 'ok').length).toBe(16);
  expect(kinds.slice(0, 4)).toEqual(['ok', 'hole', 'ok', 'hole']);
  expect(assignKinds(7, { ok: 1, err: 1, hang: 1 }).length).toBe(7);
  expect(() => parseMix('nope=3')).toThrow(/bad --mix/);
  expect(() => parseMix('ok=0')).toThrow(/at least one/);
  expect(parseMix('ok=1,drop=2')).toEqual({ ok: 1, drop: 2 });
});

test('fake FlexRadio greets, answers commands and formats slice lines like SmartSDR', async () => {
  const flex = new FakeFlex();
  const port = await flex.listen(0, '127.0.0.1');
  const socket = net.connect(port, '127.0.0.1');
  let received = '';
  socket.on('data', d => { received += d.toString(); });
  await expect.poll(() => received).toContain('\n', { timeout: 2000 });
  socket.write('C1|info\nC2|sub slice all\nC3|ping\n');
  await expect.poll(() => received.split('\n').length, { timeout: 2000 }).toBeGreaterThanOrEqual(6);
  const lines = received.trim().split('\n');
  expect(lines[0]).toMatch(/^V\d/);
  expect(lines[1]).toMatch(/^H[0-9A-F]{8}$/);
  expect(lines[2]).toMatch(/^R1\|0\|model=/);
  expect(lines[3]).toBe('R2|0|');
  expect(flex.stats.pings).toBe(1);
  socket.destroy();
  await flex.close();

  expect(sliceLine(1, { hz: 14074000, mode: 'DIGU' }))
    .toMatch(/^S[0-9A-F]{8}\|slice 1 in_use=1 RF_frequency=14\.074000 mode=DIGU .*tx=0 index_letter=B/);
});

test('URL sink answers per kind and counts arrivals', async () => {
  const sink = new Sink();
  const port = await sink.listen(0, '127.0.0.1');
  const get = p => new Promise(resolve => {
    http.get({ host: '127.0.0.1', port, path: p }, res => { res.resume(); resolve(res.statusCode); }).on('error', () => resolve('reset'));
  });
  expect(await get('/ok/r1')).toBe(200);
  expect(await get('/err/r2')).toBe(500);
  expect(await get('/slow/50/r3')).toBe(200);
  expect(await get('/drop/r4')).toBe('reset');
  expect(sink.total).toBe(4);
  expect(sink.counts).toEqual({ ok: 1, err: 1, slow: 1, drop: 1 });
  await sink.close();
});

test('WebSocket frames are reassembled across chunks, with 7 and 16 bit lengths', () => {
  const frames = [];
  const reader = new FrameReader((op, payload) => frames.push([op, payload.toString()]));
  const small = Buffer.concat([Buffer.from([0x81, 5]), Buffer.from('hello')]);
  const bigText = 'x'.repeat(300);
  const big = Buffer.concat([Buffer.from([0x81, 126, 1, 44]), Buffer.from(bigText)]);
  const all = Buffer.concat([small, big]);
  reader.push(all.subarray(0, 3));
  reader.push(all.subarray(3, 200));
  reader.push(all.subarray(200));
  expect(frames).toEqual([[1, 'hello'], [1, bigText]]);
});

test('live client upgrades with Basic auth and counts messages', async () => {
  let authSeen = '';
  const server = http.createServer();
  server.on('upgrade', (req, socket) => {
    authSeen = req.headers.authorization;
    socket.write('HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n\r\n');
    socket.write(Buffer.concat([Buffer.from([0x81, 2]), Buffer.from('{}')]));
  });
  await new Promise(r => server.listen(0, '127.0.0.1', r));
  const ws = new LiveClient({ host: '127.0.0.1', port: server.address().port, auth: 'Basic dGVzdDp0ZXN0' });
  expect(await ws.connect()).toBe(true);
  await expect.poll(() => ws.messages, { timeout: 2000 }).toBe(1);
  expect(authSeen).toBe('Basic dGVzdDp0ZXN0');
  ws.close();
  server.close();
});

function samples({ seconds, heap = () => 120000, every = 10 }) {
  const out = [];
  for (let t = 0; t <= seconds; t += every) {
    out.push({ t, ok: true, uptimeS: 100 + t, freeHeap: heap(t), minFreeHeap: heap(t) - 1000, maxFreeBlock: 60000,
      maxLoopMs: 12, link: 'connected', fireSeq: t, core0: 10, core1: 30 });
  }
  return out;
}

test('analysis passes a steady run and fails leaks, reboots and a low heap', () => {
  expect(slope([{ x: 0, y: 0 }, { x: 1, y: 2 }, { x: 2, y: 4 }])).toBeCloseTo(2);

  const steady = analyze(samples({ seconds: 3600 }), { sinkTotal: 10, wsClients: [{ messages: 5, status: 'open' }] });
  expect(steady.passed).toBe(true);

  const leak = analyze(samples({ seconds: 3600, heap: t => 120000 - t * 3 }), {});
  expect(leak.passed).toBe(false);
  expect(leak.checks.find(c => c.name === 'Heap trend').level).toBe('fail');

  const shortLeak = analyze(samples({ seconds: 600, heap: t => 120000 - t * 3 }), {});
  expect(shortLeak.checks.find(c => c.name === 'Heap trend').level).toBe('warn');

  expect(analyze(samples({ seconds: 600 }), { reboots: 1 }).passed).toBe(false);
  expect(analyze(samples({ seconds: 600, heap: () => 20000 }), {}).passed).toBe(false);

  const dead = samples({ seconds: 600 }).map(s => ({ ...s, fireSeq: 0 }));
  expect(analyze(dead, {}).checks.find(c => c.name === 'Rules fired').level).toBe('fail');
  const silentWs = analyze(samples({ seconds: 600 }), { wsClients: [{ messages: 0, status: 'refused (HTTP 503)' }] });
  expect(silentWs.passed).toBe(false);
});

test('report files are written and the password never appears in them', () => {
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'bbx-load-'));
  const s = samples({ seconds: 120 });
  const config = { started: 'now', device: '10.0.0.2', source: 'flex', limits: {} };
  const result = analyze(s, { wsClients: [] });
  const file = writeReport(dir, { config, result, samples: s, extra: { reboots: 0 } });
  const page = fs.readFileSync(file, 'utf8');
  expect(page).toContain('PASSED');
  expect(page).toContain('<svg');
  expect(fs.readFileSync(path.join(dir, 'samples.csv'), 'utf8').split('\n')[0]).toMatch(/^t,ok,uptimeS,freeHeap/);
  expect(fs.readFileSync(path.join(dir, 'summary.json'), 'utf8')).not.toMatch(/password/i);
  fs.rmSync(dir, { recursive: true, force: true });
});

test('restart test: stored data is compared without volatile fields', () => {
  const device = () => ({
    settings: { hostname: 'bb', netConfig: { dhcp: true }, authUser: 'admin', hotSwitchProtect: false, version: '1.0',
      system: { uptimeS: 10, freeHeap: 1 } },
    connection: { sources: [{ key: 'flex', enabled: true, link: 'connected', info: [['x', 'y']] }], civ: { model: 'ic7300', rigAddress: 0x94 } },
    backup: { tci: { host: '', port: 50001 }, rules: [{ minHz: 1, url: 'a' }], placeholders: [], flex: { host: 'h', port: 4992 }, options: {} },
    bridge: { enabled: false, source: 'flex', model: 'generic', address: 0x94, baud: 19200, intervalS: 1, framesSent: 3, running: false },
  });
  const a = device(), b = device();
  b.settings.system.uptimeS = 2;
  b.connection.sources[0].link = 'connecting';
  b.bridge.framesSent = 0;
  expect(diff(persisted(a), persisted(b))).toEqual([]);
  b.backup.rules[0].url = 'b';
  b.connection.civ.model = 'generic';
  b.backup.placeholders.push({ name: 'x', value: 'y' });
  expect(diff(persisted(a), persisted(b))).toEqual([
    'civ.model: "ic7300" -> "generic"',
    'placeholders.0: undefined -> {"name":"x","value":"y"}',
    'rules.0.url: "a" -> "b"',
  ]);
});

test('URL sink records every path in order', async () => {
  const sink = new Sink();
  const port = await sink.listen(0, '127.0.0.1');
  try {
    for (const p of ['/ok/r20/on', '/ok/r20/off', '/ok/r40/on']) await fetch(`http://127.0.0.1:${port}${p}`);
    expect(sink.paths).toEqual(['/ok/r20/on', '/ok/r20/off', '/ok/r40/on']);
  } finally { await sink.close(); }
});

test('shared helpers: arguments and durations', () => {
  expect(parseArgs(['--device', '1.2.3.4', '--keep'])).toEqual({ device: '1.2.3.4', keep: true });
  expect(parseDuration('2m')).toBe(120);
  expect(() => parseArgs(['x'])).toThrow();
});
