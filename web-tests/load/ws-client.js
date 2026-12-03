// Minimal WebSocket client for the device's /ws live feed. Node's built-in WebSocket cannot send
// the Basic auth header the firmware requires on every route, so the upgrade is done by hand.
// Only receives: counts server frames (unmasked) and their payload bytes.

const http = require('http');
const crypto = require('crypto');

// Feeds raw bytes, calls onFrame(opcode, payload) for each complete frame. Exported for tests.
class FrameReader {
  constructor(onFrame) {
    this.buffer = Buffer.alloc(0);
    this.onFrame = onFrame;
  }

  push(chunk) {
    this.buffer = Buffer.concat([this.buffer, chunk]);
    for (;;) {
      if (this.buffer.length < 2) return;
      const opcode = this.buffer[0] & 0x0f;
      const masked = (this.buffer[1] & 0x80) !== 0;
      let length = this.buffer[1] & 0x7f;
      let offset = 2;
      if (length === 126) {
        if (this.buffer.length < 4) return;
        length = this.buffer.readUInt16BE(2);
        offset = 4;
      } else if (length === 127) {
        if (this.buffer.length < 10) return;
        length = Number(this.buffer.readBigUInt64BE(2));
        offset = 10;
      }
      if (masked) offset += 4;
      if (this.buffer.length < offset + length) return;
      this.onFrame(opcode, this.buffer.subarray(offset, offset + length));
      this.buffer = this.buffer.subarray(offset + length);
    }
  }
}

class LiveClient {
  constructor({ host, port = 80, auth }) {
    this.host = host;
    this.port = port;
    this.auth = auth;
    this.messages = 0;
    this.bytes = 0;
    this.lastState = null;
    this.status = 'connecting';
    this.socket = null;
  }

  connect() {
    return new Promise(resolve => {
      const req = http.request({
        host: this.host, port: this.port, path: '/ws',
        headers: {
          Authorization: this.auth, Connection: 'Upgrade', Upgrade: 'websocket',
          'Sec-WebSocket-Version': '13', 'Sec-WebSocket-Key': crypto.randomBytes(16).toString('base64'),
        },
      });
      req.on('upgrade', (res, socket, head) => {
        this.socket = socket;
        this.status = 'open';
        const reader = new FrameReader((opcode, payload) => {
          if (opcode === 0x8) return socket.destroy();
          if (opcode !== 0x1) return;
          this.messages++;
          this.bytes += payload.length;
          this.lastState = payload;
        });
        if (head.length) reader.push(head);
        socket.on('data', chunk => reader.push(chunk));
        socket.on('error', () => {});
        socket.on('close', () => { this.status = 'closed'; });
        resolve(true);
      });
      req.on('response', res => { this.status = `refused (HTTP ${res.statusCode})`; res.resume(); resolve(false); });
      req.on('error', err => { this.status = `error (${err.message})`; resolve(false); });
      req.setTimeout(5000, () => req.destroy(new Error('timeout')));
      req.end();
    });
  }

  close() { if (this.socket) this.socket.destroy(); }
}

module.exports = { LiveClient, FrameReader };
