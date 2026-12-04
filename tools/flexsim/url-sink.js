// URL sink: target of the simulation ruleset that the Bumblebxx simulation firmware generates
// (Settings > Simulation, placeholder [sim] = http://<PC-IP>:14990). Answers every request with 200 and keeps the
// last hits so the GUI can show which rule URLs the device called.

'use strict';

const http = require('http');

const MAX_HITS = 50;

class UrlSink {
  constructor({ port, host = '0.0.0.0', log = () => {} }) {
    this.port = port;
    this.host = host;
    this.log = log;
    this.server = null;
    this.error = null;
    this.count = 0;
    this.hits = [];  // newest first: { at, from, method, path }
  }

  get listening() { return this.server !== null && this.server.listening; }

  start() {
    if (this.server) return Promise.resolve();
    const server = http.createServer((req, res) => this.handle(req, res));
    this.server = server;
    return new Promise(resolve => {
      server.once('error', err => {
        this.error = err.code === 'EADDRINUSE' ? `port ${this.port} already in use` : err.message;
        this.log(`URL sink: ${this.error}`);
        this.server = null;
        resolve();
      });
      server.listen(this.port, this.host, () => {
        this.port = server.address().port;  // same value unless 0 (any free port, used by tests)
        this.log(`URL sink: listening on port ${this.port}`);
        resolve();
      });
    });
  }

  stop() {
    const server = this.server;
    this.server = null;
    if (!server) return Promise.resolve();
    return new Promise(resolve => { server.closeAllConnections(); server.close(() => resolve()); });
  }

  handle(req, res) {
    const hit = { at: new Date().toISOString(), from: req.socket.remoteAddress.replace(/^::ffff:/, ''), method: req.method, path: req.url };
    this.count++;
    this.hits.unshift(hit);
    this.hits.length = Math.min(this.hits.length, MAX_HITS);
    this.log(`URL sink: ${hit.method} ${hit.path} from ${hit.from}`);
    req.resume();
    res.writeHead(200, { 'Content-Type': 'text/plain', Connection: 'close' });
    res.end('ok\n');
  }

  clear() {
    this.count = 0;
    this.hits = [];
  }

  snapshot() {
    return { port: this.port, listening: this.listening, error: this.error, count: this.count, hits: this.hits.slice(0, 20) };
  }
}

module.exports = { UrlSink };
