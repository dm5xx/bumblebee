// One simulated TCI server (WebSocket, text commands "name:arg,arg;"), as Thetis (Hermes Lite 2) or ExpertSDR3
// (SunSDR2 Pro) runs it on the PC: greeting up to "ready;", then every change is pushed; a command with a missing
// argument is a read. Bumblebxx only reads, so commands that would set something are ignored and counted ("writes").
//
// The profiles differ where it matters for the firmware (core/TciRigState):
//   thetis      reports rx_enable:<n>,false while transmitting, upper-case modes with CWL/CWU
//   expertsdr3  leaves rx_enable alone, sends rx_channel_enable for VFO B, lower-case modes
// No dependencies: the WebSocket side is as much of RFC 6455 as a TCI client needs.

'use strict';

const crypto = require('crypto');
const http = require('http');
const { NetFault } = require('./net-fault');

const TCI_PORT = 50001;
const PROFILES = ['thetis', 'expertsdr3'];
const MODES = ['LSB', 'USB', 'AM', 'CW', 'NFM', 'DIGL', 'DIGU', 'SAM'];
const VFO_B_OFFSET_HZ = 5000;
const WS_GUID = '258EAFA5-E914-47DA-95CA-C5AB0DC85B11';
const OP = { text: 1, close: 8, ping: 9, pong: 10 };

function frame(opcode, payload) {
  const length = payload.length;
  const head = length < 126 ? Buffer.from([0x80 | opcode, length]) : Buffer.from([0x80 | opcode, 126, length >> 8, length & 0xff]);
  return Buffer.concat([head, payload]);
}

// Takes complete frames off the front of `data`: { frames: [{opcode, payload}], rest }.
function unframe(data) {
  const frames = [];
  for (;;) {
    if (data.length < 2) break;
    let length = data[1] & 0x7f, at = 2;
    if (length === 126) { if (data.length < 4) break; length = data.readUInt16BE(2); at = 4; }
    else if (length === 127) throw new Error('frame too long');
    const masked = (data[1] & 0x80) !== 0, mask = data.subarray(at, at + 4);
    if (masked) at += 4;
    if (data.length < at + length) break;
    const payload = Buffer.from(data.subarray(at, at + length));
    if (masked) for (let i = 0; i < length; ++i) payload[i] ^= mask[i % 4];
    frames.push({ opcode: data[0] & 0x0f, payload });
    data = data.subarray(at + length);
  }
  return { frames, rest: data };
}

// Same interface as SimFlexRadio where RandomActivity uses it: slices[i] = VFO A of receiver i + 1.
class SimTciServer {
  constructor({ port = TCI_PORT, host = '0.0.0.0', log = () => {}, fault = new NetFault() } = {}) {
    this.fault = fault;
    this.port = port;
    this.host = host;
    this.log = log;
    this.server = null;
    this.error = null;
    this.clients = new Set();
    this.profile = 'thetis';
    this.slices = [];      // { band, hz, mode }
    this.txSlice = 0;
    this.split = false;    // transmit on VFO B of the TX receiver
    this.transmitting = false;
    this.manualPtt = false;
    this.writes = 0;
  }

  get listening() { return this.server !== null && this.server.listening; }

  start() {
    if (this.server) return Promise.resolve();
    this.error = null;
    const server = http.createServer((_, res) => { res.writeHead(426); res.end('TCI: WebSocket only\n'); });
    server.on('upgrade', (req, socket) => this.accept(req, socket));
    this.server = server;
    return new Promise(resolve => {
      server.once('error', err => {
        this.error = err.code === 'EADDRINUSE' ? `port ${this.port} already in use` : err.message;
        this.log(`TCI: ${this.error}`);
        this.server = null;
        resolve();
      });
      server.listen(this.port, this.host, () => {
        this.port = server.address().port;
        this.log(`TCI: listening on port ${this.port}`);
        resolve();
      });
    });
  }

  stop() {
    this.transmitting = false;
    for (const client of this.clients) client.socket.destroy();
    this.clients.clear();
    const server = this.server;
    this.server = null;
    return server ? new Promise(resolve => server.close(() => resolve())) : Promise.resolve();
  }

  accept(req, socket) {
    const key = req.headers['sec-websocket-key'];
    if (!key) { socket.destroy(); return; }
    const accept = crypto.createHash('sha1').update(key + WS_GUID).digest('base64');
    this.fault.write(socket, `HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ${accept}\r\n\r\n`);
    socket.setNoDelay(true);
    this.fault.opened(socket);
    const client = { socket, address: `${socket.remoteAddress.replace(/^::ffff:/, '')}:${socket.remotePort}` };
    this.clients.add(client);
    this.log(`TCI: client ${client.address} connected`);
    let pending = Buffer.alloc(0);
    socket.on('data', data => {
      try {
        const { frames, rest } = unframe(Buffer.concat([pending, data]));
        pending = rest;
        frames.forEach(f => this.received(client, f));
      } catch (_) { socket.destroy(); }
    });
    socket.on('error', () => {});
    socket.on('close', () => { if (this.clients.delete(client)) this.log(`TCI: client ${client.address} disconnected`); });
    for (const command of this.greeting()) this.send(client, command);
  }

  received(client, { opcode, payload }) {
    if (opcode === OP.close) { client.socket.end(frame(OP.close, payload)); return; }
    if (opcode === OP.ping) { this.fault.write(client.socket, frame(OP.pong, payload)); return; }
    if (opcode !== OP.text) return;
    for (const command of payload.toString('latin1').split(';')) {
      const [name, rest = ''] = command.trim().toLowerCase().split(':');
      if (!name) continue;
      const args = rest.split(',').filter(a => a !== '');
      const answer = this.read(name, args);
      if (answer) this.send(client, answer);
      else this.writes++;
    }
  }

  // The answer to a read, null when the command is not one.
  read(name, args) {
    const rx = Number(args[0]);
    if (!this.slices[rx]) return null;
    if (name === 'vfo' && args.length === 2) return this.vfo(rx, Number(args[1]));
    if (name === 'rx_channel_enable' && args.length === 2) return `rx_channel_enable:${rx},${args[1]},${args[1] === '0'}`;
    if (args.length !== 1) return null;
    if (name === 'modulation') return this.modulation(rx);
    if (name === 'split_enable') return `split_enable:${rx},${this.split && rx === this.txSlice}`;
    if (name === 'rx_enable') return `rx_enable:${rx},true`;
    if (name === 'trx') return `trx:${rx},${this.transmitting && rx === this.txSlice}`;
    return null;
  }

  vfo(rx, channel) { return `vfo:${rx},${channel},${this.slices[rx].hz + (channel ? VFO_B_OFFSET_HZ : 0)}`; }

  modulation(rx) {
    const { mode, hz } = this.slices[rx];
    if (this.profile === 'expertsdr3') return `modulation:${rx},${mode.toLowerCase()}`;
    return `modulation:${rx},${mode === 'CW' ? (hz < 10000000 ? 'CWL' : 'CWU') : mode}`;
  }

  txFrequency() { return `tx_frequency:${this.slices[this.txSlice].hz + (this.split ? VFO_B_OFFSET_HZ : 0)}`; }

  greeting() {
    const thetis = this.profile === 'thetis', receivers = this.slices.map((_, i) => i);
    const out = [
      thetis ? 'protocol:Thetis,2.0' : 'protocol:ExpertSDR3,2.1', thetis ? 'device:HERMESLITE' : 'device:SunSDR2PRO', 'receive_only:false',
      `trx_count:${this.slices.length}`, 'channels_count:2', 'vfo_limits:10000,160000000', 'if_limits:-48000,48000',
      `modulations_list:${thetis ? 'LSB,USB,AM,SAM,CWL,CWU,NFM,DIGL,DIGU' : 'am,sam,lsb,usb,cw,nfm,digl,digu'}`,
    ];
    for (const rx of receivers) {
      out.push(this.vfo(rx, 0), this.vfo(rx, 1), this.modulation(rx), `rx_enable:${rx},true`, `split_enable:${rx},${this.split && rx === this.txSlice}`, `trx:${rx},false`, `tune:${rx},false`);
      if (!thetis) out.push(`rx_channel_enable:${rx},1,false`);
    }
    if (this.transmitting) out.push(...this.keying());
    return [...out, this.txFrequency(), 'ready'];
  }

  // Thetis disables its receivers while it transmits; Bumblebxx must not take that for a closed receiver.
  keying() {
    const trx = `trx:${this.txSlice},${this.transmitting}`;
    return this.profile === 'thetis' ? [...this.slices.map((_, rx) => `rx_enable:${rx},${!this.transmitting}`), trx] : [trx];
  }

  send(client, command) { if (!client.socket.destroyed) this.fault.write(client.socket, frame(OP.text, Buffer.from(command + ';', 'latin1'))); }
  publish(...commands) { for (const client of this.clients) for (const command of commands) this.send(client, command); }

  // Another profile or receiver count needs a new greeting: the clients are dropped and connect again.
  configure({ profile, slices, txSlice, split }) {
    const restart = profile !== this.profile || slices.length !== this.slices.length;
    this.profile = profile;
    this.slices = slices.map(s => ({ ...s }));
    this.txSlice = txSlice;
    this.split = split;
    if (restart) { for (const client of this.clients) client.socket.destroy(); return; }
    this.slices.forEach((_, rx) => this.publish(this.vfo(rx, 0), this.vfo(rx, 1), this.modulation(rx), `split_enable:${rx},${split && rx === txSlice}`));
    this.publish(this.txFrequency());
  }

  updateSlice(index, fields) {
    if (!this.slices[index]) return;
    Object.assign(this.slices[index], fields);
    if ('hz' in fields) this.publish(this.vfo(index, 0), this.vfo(index, 1));
    if ('mode' in fields) this.publish(this.modulation(index));
    if ('hz' in fields && index === this.txSlice) this.publish(this.txFrequency());
  }

  setPtt(on) {
    if (on === this.transmitting) return;
    this.transmitting = on;
    this.publish(...this.keying());
  }

  snapshot() {
    return {
      port: this.port, listening: this.listening, error: this.error, clients: [...this.clients].map(c => c.address), writes: this.writes,
      txSlice: this.txSlice, split: this.split, transmitting: this.transmitting, manualPtt: this.manualPtt, slices: this.slices.map(s => ({ ...s })),
    };
  }
}

module.exports = { SimTciServer, TCI_PORT, PROFILES, MODES, frame, unframe };
