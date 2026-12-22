#!/usr/bin/env node
// FlexRadio simulator for Bumblebxx: 1-8 simulated radios on this PC, Flex n on TCP port 14991 + n
// (Flex 1 = 14992 ... Flex 8 = 14999, outside the ports the tests use: 4173, 4992, 8089), a URL sink on 14990 for
// the simulation ruleset of the Bumblebxx simulation firmware, two simulated contest loggers (N1MM / DXLog / OpsLog
// RadioInfo over UDP, for the logger source), a TCI server (Thetis / ExpertSDR3, port 50001) and a small GUI in the
// browser. No dependencies besides Node.
//
//   node tools/flexsim/flexsim.js [--gui-port 8099] [--sink-port 14990] [--no-open] [--config <file>]
//
// Settings are kept in flexsim.config.json next to this file (checked in).

'use strict';

const fs = require('fs');
const os = require('os');
const path = require('path');
const http = require('http');
const { spawn } = require('child_process');

const { SimFlexRadio } = require('./flex-radio');
const { RandomActivity, randomFrequency, pick } = require('./activity');
const { UrlSink } = require('./url-sink');
const { NetFault, FAULTS } = require('./net-fault');
const { SimTciServer, TCI_PORT, PROFILES, MODES: TCI_MODES } = require('./tci-server');
const { SimLogger, sanitizeLogger, APPS, ROLES } = require('./logger-sender');

const RADIO_COUNT = 8;
const LOGGER_COUNT = 2;  // Bumblebxx follows two logger stations (core/Channels.h kLoggerStations)
const BASE_PORT = 14992;
const SINK_PORT = 14990;  // also in web/index.html (simulation ruleset)
const TCI_RECEIVERS = 2;  // core/Channels.h kTciReceivers
const MAX_SLICES = 4;  // Bumblebxx maps slices A-D (core/Channels.h)
// FlexRadio mode names known to the firmware (core/CivProtocol.cpp).
const KNOWN_MODES = ['LSB', 'USB', 'AM', 'CW', 'FM', 'DIGL', 'DIGU', 'SAM', 'NFM', 'DFM'];
const DEFAULT_MODES = ['USB', 'LSB', 'CW', 'DIGU', 'DIGL', 'AM', 'FM'];
const BAND_PLAN = path.join(__dirname, '..', '..', 'src', 'core', 'BandPlan.cpp');

// The firmware's band plan is the single source of truth: parse it instead of copying it.
function loadBands(file = BAND_PLAN) {
  const text = fs.readFileSync(file, 'utf8');
  const bands = [...text.matchAll(/\{"(\w+)",\s*(\d+),\s*(\d+)\}/g)]
    .map(m => ({ name: m[1], minHz: Number(m[2]), maxHz: Number(m[3]) }));
  if (!bands.length) throw new Error(`no bands found in ${file}`);
  return bands;
}

function defaultRadio(index) {
  return {
    enabled: index === 0,
    slices: [{ band: '20m' }, { band: '40m' }],
    txSlice: 0,
    freqMaxS: 20,
    modeMaxS: 60,
    pttMaxS: 90,
    pttHoldMaxS: 8,
    modes: DEFAULT_MODES.slice(),
  };
}

function defaultTci() {
  return { ...defaultRadio(1), profile: 'thetis', split: false, modes: ['USB', 'LSB', 'CW', 'DIGU'] };
}

const clampInt = (v, min, max, fallback) => {
  const n = Math.round(Number(v));
  return Number.isFinite(n) ? Math.min(max, Math.max(min, n)) : fallback;
};

// Returns a valid radio config; unknown or broken fields fall back to the previous value.
function sanitize(input, previous, bands, { maxSlices = MAX_SLICES, knownModes = KNOWN_MODES } = {}) {
  const out = { ...previous };
  if (!input || typeof input !== 'object') return out;
  if (typeof input.enabled === 'boolean') out.enabled = input.enabled;
  if (Array.isArray(input.slices) && input.slices.length >= 1) {
    out.slices = input.slices.slice(0, maxSlices).map((s, i) => ({
      band: bands.some(b => b.name === (s && s.band)) ? s.band : (previous.slices[i] || previous.slices[0]).band,
    }));
  }
  for (const key of ['freqMaxS', 'modeMaxS', 'pttMaxS']) out[key] = clampInt(input[key], 0, 3600, previous[key]);
  out.pttHoldMaxS = clampInt(input.pttHoldMaxS, 1, 600, previous.pttHoldMaxS);
  out.txSlice = clampInt(input.txSlice, 0, out.slices.length - 1, Math.min(previous.txSlice, out.slices.length - 1));
  if (Array.isArray(input.modes)) {
    const modes = knownModes.filter(m => input.modes.includes(m));
    if (modes.length) out.modes = modes;
  }
  return out;
}

function sanitizeTci(input, previous, bands) {
  const out = sanitize(input, previous, bands, { maxSlices: TCI_RECEIVERS, knownModes: TCI_MODES });
  if (!input || typeof input !== 'object') return out;
  if (PROFILES.includes(input.profile)) out.profile = input.profile;
  if (typeof input.split === 'boolean') out.split = input.split;
  return out;
}

class Simulator {
  constructor({ bands, configFile, log = console.log, portFor = i => BASE_PORT + i, tciPort = TCI_PORT, sink = null }) {
    this.sink = sink;
    this.bands = bands;
    this.configFile = configFile;
    this.log = log;
    this.fault = new NetFault();
    this.radios = [];
    for (let i = 0; i < RADIO_COUNT; ++i) {
      const radio = new SimFlexRadio({ id: i + 1, port: portFor(i), log, fault: this.fault });
      this.radios.push({ radio, activity: new RandomActivity(radio, bands), config: defaultRadio(i) });
    }
    const tci = new SimTciServer({ port: tciPort, log, fault: this.fault });
    this.tci = { radio: tci, activity: new RandomActivity(tci, bands), config: defaultTci() };
    this.loggers = Array.from({ length: LOGGER_COUNT }, (_, i) => new SimLogger({ id: i + 1, bands, log }));
  }

  load() {
    let saved = [];
    let savedLoggers = [];
    let savedTci = null;
    try {
      const data = JSON.parse(fs.readFileSync(this.configFile, 'utf8'));
      saved = data.radios || [];
      savedLoggers = data.loggers || [];
      savedTci = data.tci;
    } catch (_) { /* first start */ }
    this.radios.forEach((entry, i) => { entry.config = sanitize(saved[i], entry.config, this.bands); });
    this.tci.config = sanitizeTci(savedTci, this.tci.config, this.bands);
    this.loggers.forEach((logger, i) => { logger.config = sanitizeLogger(savedLoggers[i], logger.config, this.bands); });
  }

  save() {
    const data = { radios: this.radios.map(e => e.config), loggers: this.loggers.map(l => l.config), tci: this.tci.config };
    fs.writeFileSync(this.configFile, JSON.stringify(data, null, 2) + '\n');
  }

  async startAll() {
    if (this.sink) await this.sink.start();
    for (let i = 0; i < this.radios.length; ++i) await this.apply(i, this.radios[i].config);
    await this.applyTci(this.tci.config);
    for (const logger of this.loggers) await logger.apply(logger.config);
  }

  async stopAll() {
    if (this.sink) await this.sink.stop();
    for (const logger of this.loggers) await logger.stop();
    for (const { radio, activity } of [...this.radios, this.tci]) {
      activity.stop();
      await radio.stop();
    }
  }

  // Applies a (partial) config to radio i: keeps frequencies/modes of slices whose band did not change.
  async apply(index, input) {
    const entry = this.radios[index];
    const config = sanitize(input, entry.config, this.bands);
    entry.config = config;
    const { radio, activity } = entry;
    activity.stop();
    if (!radio.manualPtt) radio.setPtt(false);

    if (!config.enabled) {
      radio.manualPtt = false;
      await radio.stop();
      return;
    }
    const slices = this.slicesFor(config, radio);
    const changed = slices.length !== radio.slices.length || slices.some((s, i) => s !== radio.slices[i]);
    if (changed) radio.setSlices(slices);
    radio.setTxSlice(config.txSlice);
    await radio.start();
    activity.start(config);
  }

  slicesFor(config, radio) {
    return config.slices.map((s, i) => {
      const old = radio.slices[i];
      if (old && old.band === s.band) return old;
      const band = this.bands.find(b => b.name === s.band);
      return { band: s.band, hz: randomFrequency(band, Math.random), mode: pick(config.modes, Math.random), antenna: 'ANT1' };
    });
  }

  async applyTci(input) {
    const { radio, activity } = this.tci;
    const config = this.tci.config = sanitizeTci(input, this.tci.config, this.bands);
    activity.stop();
    if (!radio.manualPtt) radio.setPtt(false);
    if (!config.enabled) {
      radio.manualPtt = false;
      await radio.stop();
      return;
    }
    radio.configure({ profile: config.profile, slices: this.slicesFor(config, radio), txSlice: config.txSlice, split: config.split });
    await radio.start();
    activity.start(config);
  }

  setManualPtt(index, on) { this.keyManually(this.radios[index].radio, on); }

  keyManually(radio, on) {
    if (!radio.listening) return;
    radio.manualPtt = on;
    radio.setPtt(on);
  }

  state() {
    return {
      addresses: localAddresses(),
      bands: this.bands,
      modes: KNOWN_MODES,
      radios: this.radios.map(e => ({ config: e.config, live: e.radio.snapshot() })),
      faults: FAULTS,
      fault: this.fault.mode,
      tciModes: TCI_MODES,
      tciProfiles: PROFILES,
      tci: { config: this.tci.config, live: this.tci.radio.snapshot() },
      sink: this.sink ? this.sink.snapshot() : null,
      loggerApps: APPS,
      loggerRoles: ROLES,
      loggers: this.loggers.map(l => ({ config: l.config, live: l.snapshot() })),
    };
  }
}

function localAddresses() {
  const out = [];
  for (const [name, list] of Object.entries(os.networkInterfaces())) {
    for (const a of list || []) if (a.family === 'IPv4' && !a.internal) out.push({ name, address: a.address });
  }
  return out;
}

function readBody(req) {
  return new Promise((resolve, reject) => {
    let body = '';
    req.on('data', chunk => { body += chunk; if (body.length > 65536) req.destroy(); });
    req.on('end', () => { try { resolve(body ? JSON.parse(body) : {}); } catch (e) { reject(e); } });
    req.on('error', reject);
  });
}

function createGuiServer(sim) {
  const page = path.join(__dirname, 'gui.html');
  return http.createServer(async (req, res) => {
    const json = (status, data) => {
      res.writeHead(status, { 'Content-Type': 'application/json', 'Cache-Control': 'no-store' });
      res.end(JSON.stringify(data));
    };
    try {
      const url = new URL(req.url, 'http://localhost');
      const radioMatch = /^\/api\/radio\/(\d+)(\/ptt)?$/.exec(url.pathname);
      const loggerMatch = /^\/api\/logger\/(\d+)$/.exec(url.pathname);
      if (req.method === 'GET' && url.pathname === '/') {
        res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8', 'Cache-Control': 'no-store' });
        res.end(fs.readFileSync(page));
      } else if (req.method === 'GET' && url.pathname === '/api/state') {
        json(200, sim.state());
      } else if (req.method === 'POST' && url.pathname === '/api/sink/clear' && sim.sink) {
        sim.sink.clear();
        json(200, sim.state());
      } else if (req.method === 'POST' && url.pathname === '/api/fault') {
        const { fault } = await readBody(req);
        if (!FAULTS.some(f => f.id === fault)) return json(400, { error: 'unknown fault' });
        sim.fault.set(fault);
        json(200, sim.state());
      } else if (req.method === 'POST' && url.pathname === '/api/tci') {
        await sim.applyTci(await readBody(req));
        sim.save();
        json(200, sim.state());
      } else if (req.method === 'POST' && url.pathname === '/api/tci/ptt') {
        sim.keyManually(sim.tci.radio, (await readBody(req)).on === true);
        json(200, sim.state());
      } else if (req.method === 'POST' && loggerMatch) {
        const logger = sim.loggers[Number(loggerMatch[1]) - 1];
        if (!logger) return json(404, { error: 'no such logger' });
        await logger.apply(await readBody(req));
        sim.save();
        json(200, sim.state());
      } else if (req.method === 'POST' && radioMatch) {
        const index = Number(radioMatch[1]) - 1;
        if (index < 0 || index >= sim.radios.length) return json(404, { error: 'no such radio' });
        const body = await readBody(req);
        if (radioMatch[2]) {
          sim.setManualPtt(index, body.on === true);
        } else {
          await sim.apply(index, body);
          sim.save();
        }
        json(200, sim.state());
      } else {
        json(404, { error: 'not found' });
      }
    } catch (e) {
      json(400, { error: e.message });
    }
  });
}

function openBrowser(url) {
  const [cmd, args] = process.platform === 'win32' ? ['cmd', ['/c', 'start', '', url]]
    : process.platform === 'darwin' ? ['open', [url]] : ['xdg-open', [url]];
  try { spawn(cmd, args, { detached: true, stdio: 'ignore' }).on('error', () => {}).unref(); } catch (_) { /* no browser */ }
}

function parseArgs(argv) {
  const args = { guiPort: 8099, sinkPort: SINK_PORT, open: true, config: path.join(__dirname, 'flexsim.config.json') };
  for (let i = 0; i < argv.length; ++i) {
    if (argv[i] === '--gui-port') args.guiPort = Number(argv[++i]);
    else if (argv[i] === '--sink-port') args.sinkPort = Number(argv[++i]);
    else if (argv[i] === '--no-open') args.open = false;
    else if (argv[i] === '--config') args.config = path.resolve(argv[++i]);
    else if (argv[i] === '--help' || argv[i] === '-h') args.help = true;
  }
  return args;
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  if (args.help) {
    console.log('usage: node tools/flexsim/flexsim.js [--gui-port 8099] [--sink-port 14990] [--no-open] [--config <file>]');
    return;
  }
  const sink = new UrlSink({ port: args.sinkPort, log: console.log });
  const sim = new Simulator({ bands: loadBands(), configFile: args.config, sink });
  sim.load();
  await sim.startAll();
  sim.save();

  const gui = createGuiServer(sim);
  gui.on('error', e => { console.error(`GUI port ${args.guiPort}: ${e.message}`); process.exit(1); });
  gui.listen(args.guiPort, '127.0.0.1', () => {
    const url = `http://127.0.0.1:${args.guiPort}/`;
    console.log(`FlexRadio simulator GUI: ${url}`);
    console.log(`Radios on: ${localAddresses().map(a => a.address).join(', ') || '(no network)'}, ` +
      `ports ${BASE_PORT}-${BASE_PORT + RADIO_COUNT - 1}, URL sink port ${sink.port}, TCI port ${sim.tci.radio.port}. Stop with Ctrl+C.`);
    if (args.open) openBrowser(url);
  });

  const shutdown = async () => {
    await sim.stopAll();
    gui.close();
    process.exit(0);
  };
  process.on('SIGINT', shutdown);
  process.on('SIGTERM', shutdown);
}

if (require.main === module) {
  main().catch(e => { console.error(e.message); process.exit(1); });
}

module.exports = { Simulator, createGuiServer, loadBands, sanitize, BASE_PORT, SINK_PORT, TCI_PORT, RADIO_COUNT, LOGGER_COUNT, KNOWN_MODES };
