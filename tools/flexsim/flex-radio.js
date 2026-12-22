// One simulated FlexRadio: SmartSDR TCP API as far as Bumblebxx uses it (src/radio/FlexRadioSource.cpp,
// FlexProtocol.cpp). Greets every client with V/H lines, answers "C<seq>|cmd" with "R<seq>|0|...",
// sends slice status after "sub slice all" and interlock status after "sub radio all", then on every change.
// Several clients may connect at once, like on a real radio.

'use strict';

const net = require('net');
const { NetFault } = require('./net-fault');

const API_VERSION = '1.4.0.0';  // as in web-tests/load/fake-flex.js
const LETTERS = 'ABCDEFGH';
const ANTENNAS = 'ANT1,ANT2';
// Interlock states the firmware evaluates (FlexProtocol.h, parseInterlockStatus).
const KEY_SEQUENCE = ['PTT_REQUESTED', 'TRANSMITTING'];
const UNKEY_SEQUENCE = ['UNKEY_REQUESTED', 'READY'];
const STEP_MS = 100;

function randomHandle() {
  return Math.floor(Math.random() * 0x100000000).toString(16).toUpperCase().padStart(8, '0');
}

class SimFlexRadio {
  constructor({ id, port, host = '0.0.0.0', log = () => {}, fault = new NetFault() }) {
    this.fault = fault;
    this.id = id;
    this.port = port;
    this.host = host;
    this.log = log;
    this.server = null;
    this.error = null;
    this.clients = new Set();
    this.slices = [];        // { band, hz, mode, antenna }
    this.txSlice = 0;
    this.interlock = 'READY';
    this.pttTimers = [];
    this.manualPtt = false;  // set by the GUI; random activity never unkeys it
  }

  get listening() { return this.server !== null && this.server.listening; }

  start() {
    if (this.server) return Promise.resolve();
    this.error = null;
    const server = net.createServer(socket => this.accept(socket));
    this.server = server;
    return new Promise(resolve => {
      server.once('error', err => {
        this.error = err.code === 'EADDRINUSE' ? `port ${this.port} already in use` : err.message;
        this.log(`Flex ${this.id}: ${this.error}`);
        this.server = null;
        resolve();
      });
      server.listen(this.port, this.host, () => {
        this.port = server.address().port;  // same value unless 0 (any free port, used by tests)
        this.log(`Flex ${this.id}: listening on port ${this.port}`);
        resolve();
      });
    });
  }

  stop() {
    this.cancelPtt();
    this.interlock = 'READY';
    for (const client of this.clients) client.socket.destroy();
    this.clients.clear();
    const server = this.server;
    this.server = null;
    if (!server) return Promise.resolve();
    return new Promise(resolve => server.close(() => resolve()));
  }

  accept(socket) {
    const client = {
      socket,
      handle: randomHandle(),
      address: `${socket.remoteAddress.replace(/^::ffff:/, '')}:${socket.remotePort}`,
      slices: false,
      radio: false,
    };
    this.clients.add(client);
    this.log(`Flex ${this.id}: client ${client.address} connected`);
    socket.setNoDelay(true);
    this.fault.opened(socket);
    let pending = '';
    socket.on('data', data => {
      pending += data.toString('latin1');
      let nl;
      while ((nl = pending.indexOf('\n')) >= 0) {
        this.command(client, pending.slice(0, nl).trim());
        pending = pending.slice(nl + 1);
      }
      if (pending.length > 4096) pending = '';
    });
    socket.on('error', () => {});
    socket.on('close', () => {
      if (this.clients.delete(client)) this.log(`Flex ${this.id}: client ${client.address} disconnected`);
    });
    this.write(client, `V${API_VERSION}`);
    this.write(client, `H${client.handle}`);
  }

  command(client, line) {
    const match = /^C(\d+)\|(.*)$/.exec(line);
    if (!match) return;
    const [, seq, cmd] = match;
    if (cmd === 'info') {
      this.write(client, `R${seq}|0|model="FLEX-SIM",chassis_serial="SIM-000${this.id}",callsign="SIM${this.id}"`);
      return;
    }
    this.write(client, `R${seq}|0|`);
    if (cmd === 'sub slice all') {
      client.slices = true;
      this.slices.forEach((_, i) => this.write(client, this.sliceStatus(client, i)));
    } else if (cmd === 'sub radio all') {
      client.radio = true;
      this.write(client, this.interlockStatus(client));
    }
  }

  write(client, line) {
    if (!client.socket.destroyed) this.fault.write(client.socket, line + '\n');
  }

  sliceStatus(client, index) {
    const s = this.slices[index];
    if (!s) return `S${client.handle}|slice ${index} in_use=0`;
    return `S${client.handle}|slice ${index} in_use=1 RF_frequency=${(s.hz / 1e6).toFixed(6)} mode=${s.mode} ` +
      `rxant=${s.antenna} txant=${s.antenna} tx=${index === this.txSlice ? 1 : 0} index_letter=${LETTERS[index]} ` +
      `ant_list=${ANTENNAS} tx_ant_list=${ANTENNAS}`;
  }

  interlockStatus(client) {
    return `S${client.handle}|interlock state=${this.interlock} tx_allowed=1`;
  }

  publishSlice(index) {
    for (const client of this.clients) if (client.slices) this.write(client, this.sliceStatus(client, index));
  }

  publishInterlock() {
    for (const client of this.clients) if (client.radio) this.write(client, this.interlockStatus(client));
  }

  // Replaces the slice list; removed slices are reported with in_use=0.
  setSlices(slices) {
    const old = this.slices.length;
    this.slices = slices.map(s => ({ ...s }));
    if (this.txSlice >= this.slices.length) this.txSlice = 0;
    for (let i = 0; i < Math.max(old, this.slices.length); ++i) this.publishSlice(i);
  }

  updateSlice(index, fields) {
    if (!this.slices[index]) return;
    Object.assign(this.slices[index], fields);
    this.publishSlice(index);
  }

  setTxSlice(index) {
    if (index === this.txSlice || !this.slices[index]) return;
    const previous = this.txSlice;
    this.txSlice = index;
    this.publishSlice(previous);
    this.publishSlice(index);
  }

  get transmitting() { return this.interlock !== 'READY'; }

  // Walks through the interlock states a real radio reports when keying/unkeying.
  setPtt(on) {
    if (on === (this.interlock === 'PTT_REQUESTED' || this.interlock === 'TRANSMITTING')) return;
    this.cancelPtt();
    (on ? KEY_SEQUENCE : UNKEY_SEQUENCE).forEach((state, i) => {
      const apply = () => { this.interlock = state; this.publishInterlock(); };
      if (i === 0) apply();
      else this.pttTimers.push(setTimeout(apply, i * STEP_MS));
    });
  }

  cancelPtt() {
    this.pttTimers.forEach(clearTimeout);
    this.pttTimers = [];
  }

  snapshot() {
    return {
      id: this.id,
      port: this.port,
      listening: this.listening,
      error: this.error,
      clients: [...this.clients].map(c => c.address),
      txSlice: this.txSlice,
      interlock: this.interlock,
      manualPtt: this.manualPtt,
      slices: this.slices.map((s, i) => ({ letter: LETTERS[i], ...s })),
    };
  }
}

module.exports = { SimFlexRadio, LETTERS };
