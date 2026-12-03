// REST client for a real Bumblebxx device (Basic auth on every route).

class DeviceError extends Error {}

class DeviceClient {
  constructor({ host, user, password, timeoutMs = 5000 }) {
    this.base = `http://${host}`;
    this.auth = 'Basic ' + Buffer.from(`${user}:${password}`).toString('base64');
    this.timeoutMs = timeoutMs;
  }

  async request(method, path, body) {
    const response = await fetch(this.base + path, {
      method,
      headers: { Authorization: this.auth, ...(body !== undefined ? { 'Content-Type': 'application/json' } : {}) },
      body: body !== undefined ? JSON.stringify(body) : undefined,
      signal: AbortSignal.timeout(this.timeoutMs),
    });
    const text = await response.text();
    let json = null;
    try { json = JSON.parse(text); } catch { /* not JSON */ }
    return { status: response.status, json, text };
  }

  async get(path) {
    const r = await this.request('GET', path);
    if (r.status === 401) throw new DeviceError('401 Unauthorized: check --user / password');
    if (r.status !== 200 || r.json === null) throw new DeviceError(`GET ${path}: HTTP ${r.status}`);
    return r.json;
  }

  // Throws with the firmware's error text when it refuses the request.
  async post(path, body) {
    const r = await this.request('POST', path, body);
    if (r.status === 401) throw new DeviceError('401 Unauthorized: check --user / password');
    if (r.status !== 200 || !r.json || r.json.ok !== true) {
      throw new DeviceError(`POST ${path}: ${(r.json && r.json.error) || 'HTTP ' + r.status}`);
    }
    return r.json;
  }

  // Waits until the device answers again, e.g. after a reboot.
  async waitReachable(timeoutMs = 60000, minUptimeBelowS = Infinity) {
    const end = Date.now() + timeoutMs;
    while (Date.now() < end) {
      try {
        const settings = await this.get('/api/settings');
        if (settings.system.uptimeS < minUptimeBelowS) return settings;
      } catch { /* still booting */ }
      await new Promise(r => setTimeout(r, 1000));
    }
    throw new DeviceError(`device not reachable within ${timeoutMs / 1000} s`);
  }
}

module.exports = { DeviceClient, DeviceError };
