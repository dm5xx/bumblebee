// A FlexRadio stand-in for the SmartSDR TCP API, as far as the firmware uses it
// (src/radio/FlexProtocol.cpp, FlexRadioSource.cpp): greets with V/H lines, answers every
// "C<seq>|cmd" with "R<seq>|0|...", and sends slice status lines on request.

const net = require('net');

const HANDLE = '4C0AD5E1';
const LETTERS = 'ABCDEFGH';

function sliceLine(index, { hz, mode = 'USB', tx = index === 0, antenna = 'ANT1' }) {
  return `S${HANDLE}|slice ${index} in_use=1 RF_frequency=${(hz / 1e6).toFixed(6)} mode=${mode} rxant=${antenna} ` +
    `txant=${antenna} tx=${tx ? 1 : 0} index_letter=${LETTERS[index]} ant_list=ANT1,ANT2 tx_ant_list=ANT1,ANT2`;
}

class FakeFlex {
  constructor() {
    this.socket = null;
    this.stats = { connections: 0, commands: 0, pings: 0, linesSent: 0, bytesSent: 0 };
    this.server = net.createServer(socket => this.accept(socket));
  }

  listen(port, host = '0.0.0.0') {
    return new Promise((resolve, reject) => {
      this.server.once('error', reject);
      this.server.listen(port, host, () => resolve(this.server.address().port));
    });
  }

  close() {
    if (this.socket) this.socket.destroy();
    return new Promise(resolve => this.server.close(() => resolve()));
  }

  get connected() { return this.socket !== null && !this.socket.destroyed; }

  accept(socket) {
    // The firmware keeps one connection; a new one replaces the old.
    if (this.socket) this.socket.destroy();
    this.socket = socket;
    this.stats.connections++;
    socket.setNoDelay(true);
    let pending = '';
    socket.on('data', data => {
      pending += data.toString('latin1');
      let nl;
      while ((nl = pending.indexOf('\n')) >= 0) {
        this.command(pending.slice(0, nl).trim());
        pending = pending.slice(nl + 1);
      }
    });
    socket.on('error', () => {});
    socket.on('close', () => { if (this.socket === socket) this.socket = null; });
    this.send('V1.4.0.0');
    this.send(`H${HANDLE}`);
  }

  command(line) {
    const match = /^C(\d+)\|(.*)$/.exec(line);
    if (!match) return;
    this.stats.commands++;
    const [, seq, cmd] = match;
    if (cmd === 'ping') this.stats.pings++;
    this.send(cmd === 'info' ? `R${seq}|0|model="FLEX-LOADTEST",chassis_serial="0000",callsign="TEST"` : `R${seq}|0|`);
  }

  send(line) {
    if (!this.connected) return false;
    this.socket.write(line + '\n');
    this.stats.linesSent++;
    this.stats.bytesSent += line.length + 1;
    return true;
  }

  slice(index, state) { return this.send(sliceLine(index, state)); }

  // Status lines the firmware must parse and ignore (not slice, not interlock).
  noise(count) {
    for (let i = 0; i < count; ++i) this.send(`S${HANDLE}|meter ${i % 40}=${(Math.random() * 100).toFixed(1)} level=-73`);
  }

  // Longer than the firmware's line buffer (1536): must be dropped, not crash.
  overlong(length = 2000) { return this.send(`S${HANDLE}|slice 0 ` + 'x'.repeat(length)); }
}

module.exports = { FakeFlex, sliceLine, HANDLE };
