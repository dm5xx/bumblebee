// Simulated contest logger for the Bumblebxx logger source (radio/LoggerSource, core/LoggerPacket): sends
// N1MM-compatible RadioInfo over UDP the way N1MM Logger+, DXLog.net and OpsLog do (knowledge base
// proto/logger-udp-n1mm-dxlog.md). One packet per radio; frequencies in units of 10 Hz.
//   N1MM   - <app>N1MM, <StationName>, every 10 s and on change, SO2R = radios 1 and 2.
//   DXLog  - <app>DXLog, <logger>, <Station> instead of StationName, StationType (role), Technique, InactiveFreq.
//   OpsLog - no <app>, one line, radio 1 only, sends on frequency or mode change only (no heartbeat).
// Random activity: band change of a radio, swap of the TX radio (SO2R), Run <-> S&P.

'use strict';

const dgram = require('dgram');
const { randomFrequency, randomDelay, pick } = require('./activity');

const APPS = ['N1MM', 'DXLog', 'OpsLog'];
const ROLES = ['', 'R', 'M', 'R1', 'R2', 'R+'];  // DXLog StationType ('' = not sent)
const LOGGER_MODES = ['CW', 'USB', 'LSB', 'RTTY'];
const HEARTBEAT_MS = 10000;  // N1MM: "every 10 seconds and on change"; DXLog's interval is not documented
const DEFAULT_TARGET = '255.255.255.255:12060';
const MAX_STATION = 31;  // core/LoggerPacket.h kMaxLoggerStationId

function defaultLogger(index) {
  return {
    enabled: false,
    app: index === 0 ? 'N1MM' : 'DXLog',
    station: index === 0 ? 'CONTEST-PC1' : 'STN2',
    target: DEFAULT_TARGET,
    radios: index === 0 ? [{ band: '20m' }, { band: '15m' }] : [{ band: '40m' }],
    activeRadio: 1,
    running: index === 0,
    role: index === 0 ? '' : 'M',
    bandMaxS: 30,
    swapMaxS: index === 0 ? 8 : 0,
    runMaxS: 60,
  };
}

const clampInt = (v, min, max, fallback) => {
  const n = Math.round(Number(v));
  return Number.isFinite(n) ? Math.min(max, Math.max(min, n)) : fallback;
};

// "host:port" with an IPv4 address (unicast, subnet broadcast x.x.x.255 or 255.255.255.255).
function parseTarget(text) {
  const m = /^\s*(\d{1,3}(?:\.\d{1,3}){3}):(\d{1,5})\s*$/.exec(String(text || ''));
  if (!m || m[1].split('.').some(o => Number(o) > 255)) return null;
  const port = Number(m[2]);
  return port >= 1 && port <= 65535 ? { host: m[1], port } : null;
}

function sanitizeLogger(input, previous, bands) {
  const out = { ...previous, radios: previous.radios.map(r => ({ ...r })) };
  if (!input || typeof input !== 'object') return out;
  if (typeof input.enabled === 'boolean') out.enabled = input.enabled;
  if (APPS.includes(input.app)) out.app = input.app;
  if (typeof input.station === 'string') out.station = input.station.trim().slice(0, MAX_STATION).replace(/[<>&\x00-\x1f\x7f]/g, '');
  if (typeof input.target === 'string' && parseTarget(input.target)) out.target = input.target.trim();
  if (Array.isArray(input.radios) && input.radios.length >= 1) {
    out.radios = input.radios.slice(0, 2).map((r, i) => ({
      band: bands.some(b => b.name === (r && r.band)) ? r.band : (previous.radios[i] || previous.radios[0]).band,
    }));
  }
  if (out.app === 'OpsLog') out.radios = out.radios.slice(0, 1);  // OpsLog reports RadioNr 1 only
  out.activeRadio = clampInt(input.activeRadio, 1, out.radios.length, Math.min(previous.activeRadio, out.radios.length));
  if (typeof input.running === 'boolean') out.running = input.running;
  if (ROLES.includes(input.role)) out.role = input.role;
  for (const key of ['bandMaxS', 'swapMaxS', 'runMaxS']) out[key] = clampInt(input[key], 0, 3600, previous[key]);
  return out;
}

const bool = b => (b ? 'True' : 'False');
const tenHz = hz => String(Math.round(hz / 10));

// One RadioInfo packet as the logger sends it. radio: {nr, hz, mode}; other: the other radio (DXLog InactiveFreq).
function radioInfoXml(config, radio, focusRadio) {
  const active = config.activeRadio;
  if (config.app === 'OpsLog') {
    // Wiki example: one line, StationName, no app, no IsSplit/IsTransmitting.
    return '<?xml version="1.0" encoding="utf-8"?><RadioInfo>'
      + `<StationName>${config.station}</StationName><RadioNr>${radio.nr}</RadioNr>`
      + `<Freq>${tenHz(radio.hz)}</Freq><TXFreq>${tenHz(radio.hz)}</TXFreq><Mode>${radio.mode}</Mode>`
      + `<OpCall>N0CALL</OpCall><IsRunning>${bool(config.running)}</IsRunning><FocusEntry>0</FocusEntry>`
      + `<Antenna>${radio.nr}</Antenna><Rotors></Rotors><FocusRadioNr>${focusRadio}</FocusRadioNr>`
      + `<IsStereo>False</IsStereo><ActiveRadioNr>${active}</ActiveRadioNr></RadioInfo>`;
  }
  const dxlog = config.app === 'DXLog';
  const lines = [
    '<?xml version="1.0" encoding="utf-8"?>',
    '<RadioInfo>',
    `  <app>${config.app}</app>`,
    ...dxlog ? ['  <logger>DXLog v2.x</logger>', `  <Station>${config.station}</Station>`] : [`  <StationName>${config.station}</StationName>`],
    `  <RadioNr>${radio.nr}</RadioNr>`,
    `  <Freq>${tenHz(radio.hz)}</Freq>`,
    `  <TXFreq>${tenHz(radio.hz)}</TXFreq>`,
    ...dxlog ? [`  <InactiveFreq>${tenHz(radio.hz)}</InactiveFreq>`] : [],
    `  <Mode>${radio.mode}</Mode>`,
    '  <OpCall>N0CALL</OpCall>',
    '  <mycall>N0CALL</mycall>',
    `  <IsRunning>${bool(config.running)}</IsRunning>`,
    `  <Antenna>${radio.nr}</Antenna>`,
    `  <FocusRadioNr>${focusRadio}</FocusRadioNr>`,
    '  <IsStereo>False</IsStereo>',
    '  <IsSplit>False</IsSplit>',
    `  <ActiveRadioNr>${active}</ActiveRadioNr>`,
    ...dxlog ? [`  <Technique>${config.radios.length > 1 ? 'SO2R' : 'SO1R'}</Technique>`] : [],
    ...dxlog && config.role ? [`  <StationType>${config.role}</StationType>`] : [],
    '  <IsTransmitting>False</IsTransmitting>',
    '</RadioInfo>',
  ];
  return lines.join('\r\n');
}

class SimLogger {
  constructor({ id, bands, log = () => {}, random = Math.random }) {
    this.id = id;
    this.bands = bands;
    this.log = log;
    this.random = random;
    this.config = defaultLogger(id - 1);
    this.radios = [];  // live: {nr, band, hz, mode}
    this.timers = new Set();
    this.socket = null;
    this.sent = 0;
    this.lastSentAt = 0;
    this.error = '';
  }

  // Applies a config; keeps frequency and mode of radios whose band did not change.
  async apply(input) {
    this.config = sanitizeLogger(input, this.config, this.bands);
    this.stopTimers();
    if (!this.config.enabled) {
      await this.close();
      return;
    }
    this.radios = this.config.radios.map((r, i) => {
      const old = this.radios[i];
      return old && old.band === r.band ? old : this.tune({ nr: i + 1 }, r.band);
    });
    await this.open();
    this.send();
    const c = this.config;
    if (c.app !== 'OpsLog') this.every(HEARTBEAT_MS, () => this.send());
    this.repeat(c.bandMaxS, () => this.bandChange(Math.floor(this.random() * this.radios.length)));
    if (this.radios.length > 1) this.repeat(c.swapMaxS, () => this.swap());
    // OpsLog sends on frequency or mode change only: Run/S&P alone is not announced.
    this.repeat(c.runMaxS, () => { this.config.running = !this.config.running; if (c.app !== 'OpsLog') this.send(); });
  }

  tune(radio, bandName) {
    const band = this.bands.find(b => b.name === bandName) || this.bands[0];
    return { ...radio, band: band.name, hz: randomFrequency(band, this.random), mode: pick(LOGGER_MODES, this.random) };
  }

  bandChange(index) {
    const others = this.bands.filter(b => b.name !== this.radios[index].band && b.maxHz < 60000000);
    const band = pick(others, this.random);
    this.radios[index] = this.tune(this.radios[index], band.name);
    this.config.radios[index] = { band: band.name };
    this.send();
  }

  swap() {
    this.config.activeRadio = this.config.activeRadio === 1 ? 2 : 1;
    this.send();
  }

  // One packet per radio (N1MM SO2R sends RadioNr 1 and 2).
  send() {
    if (!this.socket) return;
    const target = parseTarget(this.config.target);
    for (const radio of this.radios) {
      const packet = Buffer.from(radioInfoXml(this.config, radio, this.config.activeRadio), 'utf8');
      this.socket.send(packet, target.port, target.host, err => {
        if (err) { this.error = err.message; return; }
        this.error = '';
        this.sent++;
        this.lastSentAt = Date.now();
      });
    }
  }

  open() {
    if (this.socket) return Promise.resolve();
    return new Promise(resolve => {
      const socket = dgram.createSocket('udp4');
      socket.on('error', e => { this.error = e.message; });
      socket.bind(0, () => {
        socket.setBroadcast(true);
        this.socket = socket;
        resolve();
      });
    });
  }

  close() {
    const socket = this.socket;
    this.socket = null;
    return socket ? new Promise(resolve => socket.close(resolve)) : Promise.resolve();
  }

  every(ms, action) {
    const timer = setInterval(action, ms);
    this.timers.add(timer);
  }

  repeat(maxS, action) {
    if (!(maxS > 0)) return;
    const schedule = () => {
      const timer = setTimeout(() => { this.timers.delete(timer); action(); schedule(); }, randomDelay(maxS, this.random));
      this.timers.add(timer);
    };
    schedule();
  }

  stopTimers() {
    this.timers.forEach(t => { clearTimeout(t); clearInterval(t); });
    this.timers.clear();
  }

  async stop() {
    this.stopTimers();
    await this.close();
  }

  snapshot() {
    return {
      sending: !!this.socket, sent: this.sent, lastSentAt: this.lastSentAt, error: this.error,
      activeRadio: this.config.activeRadio, running: this.config.running,
      radios: this.socket ? this.radios.map(r => ({ nr: r.nr, band: r.band, hz: r.hz, mode: r.mode })) : [],
    };
  }
}

module.exports = { SimLogger, sanitizeLogger, defaultLogger, radioInfoXml, parseTarget, APPS, ROLES, HEARTBEAT_MS, DEFAULT_TARGET };
