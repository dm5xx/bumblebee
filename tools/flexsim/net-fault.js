// Network faults for the simulated FlexRadios and the TCI server, chosen in the GUI for all connections at once. What
// a client must survive in a real network and with a real PC at the other end:
//   none   as fast as the network
//   split  every message arrives in pieces of 1-7 bytes (TCP has no message borders)
//   slow   every message is SLOW_MS late (Wi-Fi, VPN, busy PC)
//   mute   the connection stays open but nothing arrives any more (PC asleep, cable pulled behind a switch)
//   drop   every connection is reset DROP_MS after it was opened
// Not saved: off after every start.

'use strict';

const FAULTS = [
  { id: 'none', name: 'None' },
  { id: 'split', name: 'Messages in pieces of 1-7 bytes' },
  { id: 'slow', name: 'Slow network (every message 800 ms late)' },
  { id: 'mute', name: 'Connection open, but silent' },
  { id: 'drop', name: 'Connection reset 20 s after connecting' },
];
const SLOW_MS = 800;
const PIECE_MS = 2;

const sleep = ms => new Promise(resolve => setTimeout(resolve, ms));

class NetFault {
  constructor({ dropMs = 20000 } = {}) {
    this.mode = 'none';
    this.dropMs = dropMs;
    this.queues = new WeakMap();  // socket -> promise of its last write: the order is kept
  }

  set(mode) {
    if (!FAULTS.some(f => f.id === mode)) throw new Error('unknown fault');
    this.mode = mode;
  }

  // Call once for every new connection.
  opened(socket) {
    const timer = setInterval(() => { if (this.mode === 'drop') socket.resetAndDestroy(); }, this.dropMs);
    socket.on('close', () => clearInterval(timer));
  }

  write(socket, data) {
    if (this.mode === 'mute') return;
    const waiting = this.queues.get(socket);
    if (!waiting && (this.mode === 'none' || this.mode === 'drop')) { if (!socket.destroyed) socket.write(data); return; }
    const mode = this.mode, due = Date.now() + SLOW_MS;
    const done = (waiting || Promise.resolve()).then(() => this.deliver(socket, Buffer.from(data), mode, due)).then(() => {
      if (this.queues.get(socket) === done) this.queues.delete(socket);
    });
    this.queues.set(socket, done);
  }

  async deliver(socket, data, mode, due) {
    if (mode === 'slow') await sleep(Math.max(0, due - Date.now()));
    if (mode !== 'split') { if (!socket.destroyed) socket.write(data); return; }
    for (let at = 0; at < data.length && !socket.destroyed;) {
      const size = 1 + Math.floor(Math.random() * 7);
      socket.write(data.subarray(at, at + size));
      at += size;
      await sleep(PIECE_MS);
    }
  }
}

module.exports = { NetFault, FAULTS };
