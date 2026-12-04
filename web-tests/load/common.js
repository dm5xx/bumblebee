// Helpers shared by the hardware tests in load/ (run.js: load test, restart.js: restart test).

const os = require('os');

function parseArgs(argv) {
  const args = {};
  for (let i = 0; i < argv.length; ++i) {
    const a = argv[i];
    if (!a.startsWith('--')) throw new Error(`unexpected argument ${a}`);
    const key = a.slice(2);
    if (key === 'help' || key === 'keep') args[key] = true;
    else args[key] = argv[++i];
  }
  return args;
}

function parseDuration(text) {
  const m = /^(\d+(?:\.\d+)?)(s|m|h)?$/.exec(String(text));
  if (!m) throw new Error(`bad duration "${text}"`);
  return Number(m[1]) * { s: 1, m: 60, h: 3600 }[m[2] || 's'];
}

const ipToInt = ip => ip.split('.').reduce((n, o) => (n << 8) + Number(o), 0) >>> 0;

function localAddressFor(deviceIp) {
  for (const list of Object.values(os.networkInterfaces())) {
    for (const nic of list || []) {
      if (nic.family !== 'IPv4' || nic.internal) continue;
      const mask = ipToInt(nic.netmask);
      if (((ipToInt(nic.address) & mask) >>> 0) === ((ipToInt(deviceIp) & mask) >>> 0)) return nic.address;
    }
  }
  return null;
}

const sleep = ms => new Promise(r => setTimeout(r, ms));
const log = (...a) => console.log(new Date().toISOString().slice(11, 19), ...a);

async function waitFor(what, predicate, timeoutMs) {
  const end = Date.now() + timeoutMs;
  while (Date.now() < end) {
    try { if (await predicate()) return; } catch { /* retry */ }
    await sleep(1000);
  }
  throw new Error(`timeout waiting for ${what}`);
}

// Switches the active source (firmware clears rules and reboots) and waits for the device.
async function switchSource(client, source, connection) {
  log(`switching source to ${source} (device clears rules and reboots)`);
  const reply = await client.post('/api/connection', { source, host: connection.host, port: connection.port, civ: connection.civ });
  if (reply.reboot) {
    await sleep(4000);
    await client.waitReachable(90000);
  }
}

async function restoreDevice(client, source, before) {
  if (source === 'civ') await client.post('/api/sim', { enabled: false }).catch(() => {});
  const c = before.connection;
  if (c.source !== source) {
    await switchSource(client, c.source, c);
  } else {
    await client.post('/api/connection', { source: c.source, host: c.host, port: c.port, civ: c.civ });
  }
  // Rules, placeholders, Flex address and hotswitch protect come back with the backup.
  await client.post('/api/backup', before.backup);
}

// Everything the restore needs, read before anything is changed on the device.
async function readDevice(client) {
  return {
    settings: await client.get('/api/settings'),
    connection: await client.get('/api/connection'),
    backup: await client.get('/api/backup'),
    bridge: await client.get('/api/bridge'),
  };
}

module.exports = { parseArgs, parseDuration, localAddressFor, sleep, log, waitFor, switchSource, restoreDevice, readDevice };
