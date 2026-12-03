#!/usr/bin/env node
// End-to-end load test against a real Bumblebxx device. See load/README.md.
//   node load/run.js --device 192.168.1.60 --source flex --duration 5m
// Password: --password or env BUMBLEBXX_PASSWORD (never written to the report).

const fs = require('fs');
const os = require('os');
const dns = require('dns').promises;
const path = require('path');
const net = require('net');

const { DeviceClient } = require('./device-client');
const { buildRules, parseMix } = require('./rules');
const { FakeFlex } = require('./fake-flex');
const { Sink } = require('./sink');
const { LiveClient } = require('./ws-client');
const { analyze, DEFAULT_LIMITS } = require('./analyze');
const { writeReport } = require('./report');

const MODES = ['USB', 'LSB', 'CW', 'DIGU', 'DIGL', 'AM', 'FM'];
const REST_PATHS = ['/api/state', '/api/rules', '/api/fires', '/api/connection', '/api/settings'];

const HELP = `Bumblebxx end-to-end load test (changes the device; restores it afterwards)

  --device <ip>        device address (required)
  --user <name>        login user (default admin); password: --password or env BUMBLEBXX_PASSWORD
  --source flex|civ    flex: fake FlexRadio on this PC (normal firmware)
                       civ: CI-V simulation on the device (needs the wt32_eth01_sim firmware)
  --duration <t>       e.g. 90s, 5m, 2h (default 5m)
  --host-ip <ip>       this PC's address as the device sees it (default: auto, same subnet)
  --flex-port <n>      fake FlexRadio port (default 4992)
  --sink-port <n>      URL sink port (default 8089)
  --mix <list>         ON URL kinds, e.g. ok=50,slow=15,err=10,drop=10,hang=5,hole=10
  --hop-ms <n>         flex: mean time between band changes per slice (default 700; debounce is 500)
  --noise <n>          flex: ignored status lines per second (default 20)
  --scenario <id>      civ: simulation scenario (default random)
  --ws <n>             live WebSocket clients (default 2; firmware allows 3)
  --rest <n>           parallel REST pollers (default 2), --rest-pause-ms <n> (default 250)
  --interval-ms <n>    monitor poll interval (default 1000)
  --min-heap, --leak-per-hour, --warn-loop-ms, --fail-loop-ms, --warmup-s   pass/fail limits
  --out <dir>          result folder (default load-results/<timestamp>)
  --keep               do not restore the device afterwards`;

function parseArgs(argv) {
  const args = {};
  for (let i = 0; i < argv.length; ++i) {
    const a = argv[i];
    if (!a.startsWith('--')) throw new Error(`unexpected argument ${a}`);
    const key = a.slice(2);
    if (key === 'help' || key === 'keep') args[key] = true;
    else args[key] = argv[++i];
  }
  return args;
}

function parseDuration(text) {
  const m = /^(\d+(?:\.\d+)?)(s|m|h)?$/.exec(String(text));
  if (!m) throw new Error(`bad duration "${text}"`);
  return Number(m[1]) * { s: 1, m: 60, h: 3600 }[m[2] || 's'];
}

const ipToInt = ip => ip.split('.').reduce((n, o) => (n << 8) + Number(o), 0) >>> 0;

function localAddressFor(deviceIp) {
  for (const list of Object.values(os.networkInterfaces())) {
    for (const nic of list || []) {
      if (nic.family !== 'IPv4' || nic.internal) continue;
      const mask = ipToInt(nic.netmask);
      if (((ipToInt(nic.address) & mask) >>> 0) === ((ipToInt(deviceIp) & mask) >>> 0)) return nic.address;
    }
  }
  return null;
}

const sleep = ms => new Promise(r => setTimeout(r, ms));
const log = (...a) => console.log(new Date().toISOString().slice(11, 19), ...a);

async function waitFor(what, predicate, timeoutMs) {
  const end = Date.now() + timeoutMs;
  while (Date.now() < end) {
    try { if (await predicate()) return; } catch { /* retry */ }
    await sleep(1000);
  }
  throw new Error(`timeout waiting for ${what}`);
}

// Switches the active source (firmware clears rules and reboots) and waits for the device.
async function switchSource(client, source, connection) {
  log(`switching source to ${source} (device clears rules and reboots)`);
  const reply = await client.post('/api/connection', { source, host: connection.host, port: connection.port, civ: connection.civ });
  if (reply.reboot) {
    await sleep(4000);
    await client.waitReachable(90000);
  }
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  if (args.help || !args.device) {
    console.log(HELP);
    process.exit(args.help ? 0 : 2);
  }
  const source = args.source || 'flex';
  if (!['flex', 'civ'].includes(source)) throw new Error('--source must be flex or civ');
  const password = args.password || process.env.BUMBLEBXX_PASSWORD;
  if (!password) throw new Error('password missing: --password or env BUMBLEBXX_PASSWORD');

  const deviceIp = net.isIP(args.device) ? args.device : (await dns.lookup(args.device, { family: 4 })).address;
  const hostIp = args['host-ip'] || localAddressFor(deviceIp);
  if (!hostIp) throw new Error(`no local IPv4 address in the subnet of ${deviceIp}: pass --host-ip`);
  const durationS = parseDuration(args.duration || '5m');
  const flexPort = Number(args['flex-port'] || 4992);
  const sinkPort = Number(args['sink-port'] || 8089);
  const intervalMs = Number(args['interval-ms'] || 1000);
  const mix = parseMix(args.mix);
  const limits = {};
  for (const [arg, key] of [['min-heap', 'minHeap'], ['leak-per-hour', 'leakPerHour'], ['warn-loop-ms', 'warnLoopMs'],
    ['fail-loop-ms', 'failLoopMs'], ['warmup-s', 'warmupS']]) {
    if (args[arg] !== undefined) limits[key] = Number(args[arg]);
  }
  const started = new Date();
  const outDir = path.resolve(args.out || path.join(__dirname, '..', 'load-results', started.toISOString().replace(/[:.]/g, '-')));
  fs.mkdirSync(outDir, { recursive: true });

  const user = args.user || 'admin';
  const client = new DeviceClient({ host: deviceIp, user, password });
  const config = {
    started: started.toISOString(), device: deviceIp, hostIp, source, durationS, flexPort, sinkPort, mix,
    hopMs: Number(args['hop-ms'] || 700), noisePerS: Number(args.noise || 20), scenario: args.scenario || 'random',
    ws: Number(args.ws || 2), rest: Number(args.rest || 2), restPauseMs: Number(args['rest-pause-ms'] || 250),
    intervalMs, limits: { ...DEFAULT_LIMITS, ...limits },
  };

  // ---- Preflight and backup (nothing changed on the device yet) ----
  log(`device ${deviceIp}, this PC ${hostIp}, results in ${outDir}`);
  const before = {
    settings: await client.get('/api/settings'),
    connection: await client.get('/api/connection'),
    backup: await client.get('/api/backup'),
    bridge: await client.get('/api/bridge'),
  };
  for (const [name, data] of Object.entries(before)) {
    fs.writeFileSync(path.join(outDir, `before-${name}.json`), JSON.stringify(data, null, 2));
  }
  log(`firmware ${before.settings.version}, active source ${before.connection.source}, ${before.backup.rules.length} rules backed up`);
  if (source === 'civ') {
    const sim = await client.request('GET', '/api/sim');
    if (sim.status !== 200) throw new Error('no /api/sim: flash the simulation firmware (env wt32_eth01_sim) for --source civ');
  }

  const sink = new Sink();
  const flex = new FakeFlex();
  const live = [];
  const rest = { ok: 0, err: 0, stop: false };
  let stopRequested = false;
  let restoreNeeded = false;
  const timers = [];
  const samples = [];
  let reboots = 0;

  process.on('SIGINT', () => {
    if (stopRequested) process.exit(130);
    log('stopping early (Ctrl+C again to abort without restoring the device)');
    stopRequested = true;
  });

  try {
    await sink.listen(sinkPort);
    if (source === 'flex') await flex.listen(flexPort);

    // ---- Setup ----
    restoreNeeded = true;
    if (before.connection.source !== source) await switchSource(client, source, before.connection);
    await client.post('/api/options', { hotSwitchProtect: false });
    const plan = buildRules({ source, sinkHost: `${hostIp}:${sinkPort}`, mix });
    await client.post('/api/rules', { rules: plan.rules, placeholders: plan.placeholders });
    log(`${plan.rules.length} rules loaded (${plan.channels.length} channels x ${plan.bands.length} bands)`);

    if (source === 'flex') {
      await client.post('/api/connection', { source, host: hostIp, port: flexPort, civ: before.connection.civ });
      await waitFor('the device to connect to the fake FlexRadio (firewall? see README)', async () => flex.connected, 30000);
      timers.push(...startFlexDriver(flex, plan, config));
    } else {
      await client.post('/api/sim', { enabled: true, scenario: config.scenario });
    }
    await waitFor('the source link', async () => (await client.get('/api/state')).radio.link === 'connected', 30000);
    log('source connected, load starts');

    // ---- Load ----
    const auth = client.auth;
    for (let i = 0; i < config.ws; ++i) {
      const ws = new LiveClient({ host: deviceIp, auth });
      await ws.connect();
      live.push(ws);
    }
    const restWorkers = Array.from({ length: config.rest }, (_, w) => (async () => {
      for (let i = w; !rest.stop; ++i) {
        try {
          const r = await client.request('GET', REST_PATHS[i % REST_PATHS.length]);
          r.status === 200 ? rest.ok++ : rest.err++;
        } catch { rest.err++; }
        await sleep(config.restPauseMs);
      }
    })());

    // ---- Monitor ----
    const t0 = Date.now();
    let lastUptime = -1;
    while (!stopRequested && (Date.now() - t0) / 1000 < durationS) {
      const t = (Date.now() - t0) / 1000;
      const sample = { t: Math.round(t * 10) / 10, ok: false, sinkTotal: sink.total, restOk: rest.ok, restErr: rest.err,
        wsMessages: live.reduce((s, ws) => s + ws.messages, 0), sourceEvents: source === 'flex' ? flex.stats.linesSent : undefined };
      try {
        const [settings, state] = await Promise.all([client.get('/api/settings'), client.get('/api/state')]);
        const sys = settings.system;
        if (lastUptime >= 0 && sys.uptimeS < lastUptime) {
          reboots++;
          log(`REBOOT detected (uptime ${lastUptime} -> ${sys.uptimeS}, reason: ${sys.resetReason})`);
        }
        lastUptime = sys.uptimeS;
        Object.assign(sample, {
          ok: true, uptimeS: sys.uptimeS, freeHeap: sys.freeHeap, minFreeHeap: sys.minFreeHeap,
          maxFreeBlock: sys.maxFreeBlock, heapFragmentation: sys.heapFragmentation,
          core0: sys.cpu.core0, core1: sys.cpu.core1, maxLoopMs: sys.cpu.maxLoopMs,
          link: state.radio.link, fireSeq: state.fireSeq,
        });
      } catch { /* counted as a failed poll */ }
      samples.push(sample);
      if (samples.length % 30 === 0 && sample.ok) {
        log(`${Math.round(t)} s: heap ${sample.freeHeap} (block ${sample.maxFreeBlock}), cpu ${sample.core0}/${sample.core1} %, ` +
          `loop ${sample.maxLoopMs} ms, fires ${sample.fireSeq}, sink ${sink.total}, link ${sample.link}`);
      }
      await sleep(Math.max(0, intervalMs - ((Date.now() - t0) % intervalMs)));
    }

    rest.stop = true;
    await Promise.all(restWorkers);
  } finally {
    // ---- Teardown and restore ----
    timers.forEach(clearInterval);
    rest.stop = true;
    live.forEach(ws => ws.close());
    if (restoreNeeded && !args.keep) {
      try {
        await restoreDevice(client, source, before);
        log('device restored (rules, placeholders, options, source, Flex address, CI-V settings)');
      } catch (err) {
        log(`RESTORE FAILED: ${err.message}. Backup files are in ${outDir} (before-backup.json: upload it in the UI).`);
      }
    }
    await flex.close().catch(() => {});
    await sink.close().catch(() => {});
  }

  // ---- Report ----
  const extra = {
    reboots, sinkTotal: sink.total, sinkByKind: sink.counts, restOk: rest.ok, restErr: rest.err,
    wsClients: live.map(ws => ({ messages: ws.messages, bytes: ws.bytes, status: ws.status })),
    flex: source === 'flex' ? flex.stats : undefined,
  };
  const result = analyze(samples, extra, limits);
  const report = writeReport(outDir, { config, result, samples, extra });
  console.log('');
  for (const c of result.checks) console.log(`${c.level.toUpperCase().padEnd(5)} ${c.name}: ${c.detail}`);
  console.log(`\n${result.passed ? 'PASSED' : 'FAILED'} - report: ${report}`);
  process.exitCode = result.passed ? 0 : 1;
}

// Every slice hops between the bands of its rules; some hops come as a burst of short-lived
// frequencies first (they must not fire: debounce). Plus ignored status lines and, every 30 s,
// a line longer than the firmware's line buffer.
function startFlexDriver(flex, plan, config) {
  const slices = plan.channels.map((_, i) => ({ index: i, next: Date.now() + i * 150, pos: i }));
  let lastConnections = -1;
  const sendAll = () => slices.forEach(s => {
    const band = plan.bands[s.pos % plan.bands.length];
    flex.slice(s.index, { hz: band.minHz + 1000, mode: 'USB' });
  });
  const hop = setInterval(() => {
    if (!flex.connected) return;
    if (flex.stats.connections !== lastConnections) {  // (re)connected: report all slices at once
      lastConnections = flex.stats.connections;
      sendAll();
    }
    const now = Date.now();
    for (const s of slices) {
      if (now < s.next) continue;
      s.next = now + config.hopMs * (0.7 + Math.random() * 0.6);
      s.pos++;
      const band = plan.bands[s.pos % plan.bands.length];
      const hz = band.minHz + Math.floor(Math.random() * (band.maxHz - band.minHz));
      const mode = MODES[Math.floor(Math.random() * MODES.length)];
      if (Math.random() < 0.15) {
        for (let k = 0; k < 4; ++k) {
          const other = plan.bands[Math.floor(Math.random() * plan.bands.length)];
          setTimeout(() => flex.slice(s.index, { hz: other.minHz + 500, mode }), k * 40);
        }
        setTimeout(() => flex.slice(s.index, { hz, mode }), 200);
      } else {
        flex.slice(s.index, { hz, mode });
      }
    }
  }, 20);
  const noise = setInterval(() => flex.noise(Math.max(0, Math.round(config.noisePerS / 10))), 100);
  const overlong = setInterval(() => flex.overlong(), 30000);
  return [hop, noise, overlong];
}

async function restoreDevice(client, source, before) {
  if (source === 'civ') await client.post('/api/sim', { enabled: false }).catch(() => {});
  const c = before.connection;
  if (c.source !== source) {
    await switchSource(client, c.source, c);
  } else {
    await client.post('/api/connection', { source: c.source, host: c.host, port: c.port, civ: c.civ });
  }
  // Rules, placeholders, Flex address and hotswitch protect come back with the backup.
  await client.post('/api/backup', before.backup);
}

main().catch(err => {
  console.error(`ERROR: ${err.message}`);
  process.exitCode = 2;
});
