// HTTP target for the rule URLs: /<kind>/... decides the answer and every arrival is counted.
//   ok -> 200, slow/<ms> -> 200 after ms, err -> 500, drop -> connection reset, hang -> no answer
//   (the firmware gives up after its HTTP timeout).

const http = require('http');

class Sink {
  constructor() {
    this.counts = {};
    this.total = 0;
    this.paths = [];  // every arrival in order, e.g. '/ok/r20/on' (restart.js checks ON/OFF order)
    this.sockets = new Set();
    this.server = http.createServer((req, res) => this.handle(req, res));
    this.server.on('connection', socket => {
      this.sockets.add(socket);
      socket.on('close', () => this.sockets.delete(socket));
    });
  }

  listen(port, host = '0.0.0.0') {
    return new Promise((resolve, reject) => {
      this.server.once('error', reject);
      this.server.listen(port, host, () => resolve(this.server.address().port));
    });
  }

  close() {
    for (const socket of this.sockets) socket.destroy();
    return new Promise(resolve => this.server.close(() => resolve()));
  }

  handle(req, res) {
    const parts = req.url.split('/').filter(Boolean);
    const kind = parts[0] || 'ok';
    this.counts[kind] = (this.counts[kind] || 0) + 1;
    this.total++;
    if (this.paths.length < 10000) this.paths.push(req.url);
    switch (kind) {
      case 'slow':
        setTimeout(() => res.end('slow ok'), Math.min(Number(parts[1]) || 500, 30000));
        break;
      case 'err':
        res.statusCode = 500;
        res.end('error on purpose');
        break;
      case 'drop':
        req.socket.destroy();
        break;
      case 'hang':
        req.socket.setTimeout(60000, () => req.socket.destroy());
        break;
      default:
        res.end('ok');
    }
  }
}

module.exports = { Sink };
