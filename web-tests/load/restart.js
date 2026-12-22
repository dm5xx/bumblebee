#!/usr/bin/env node
// Restart test against a real Bumblebxx device. See load/README.md ("Restart test").
//   node load/restart.js --device 192.168.1.60
// Password: --password or env BUMBLEBXX_PASSWORD (never written to the result files).
//
// 1. Planned low-memory restart (simulation firmware only, POST /api/sim-restart): after the restart the same rule
//    must NOT fire again, the next band change must send OFF of the old rule before ON of the new one, the UI flag
//    and the reset reason must say why. Skipped with the normal firmware.
// 2. Normal reboot (POST /api/reboot): by design the active rule fires its ON URL once more; no low-memory flag.
// After each restart everything stored (rules, placeholders, settings, CI-V, bridge) must be unchanged.

const fs = require('fs');
const dns = require('dns').promises;
const path = require('path');
const net = require('net');

const { DeviceClient } = require('./device-client');
const { parseArgs, localAddressFor, sleep, log, waitFor, isOnly, onlySource, radioOf, sourceNames, switchSources, restoreDevice, readDevice } = require('./common');
const { FakeFlex } = require('./fake-flex');
const { Sink } = require('./sink');
const { persisted, diff } = require('./snapshot');

const HELP = `Bumblebxx restart test (changes the device; restores it afterwards)

  --device <ip>        device address (required)
  --user <name>        login user (default admin); password: --password or env BUMBLEBXX_PASSWORD
  --host-ip <ip>       this PC's address as the device sees it (default: auto, same subnet)
  --flex-port <n>      fake FlexRadio port (default 4992)
  --sink-port <n>      URL sink port (default 8089)
  --out <dir>          result folder (default load-results/restart-<timestamp>)
  --keep               do not restore the device afterwards`;

const BAND_20M = { minHz: 14000000, maxHz: 14350000, hz: 14074000 };
const BAND_40M = { minHz: 7000000, maxHz: 7300000, hz: 7074000 };
// Debounce 500 ms + HTTP call + margin: a rule that fires has reached the sink by then.
const SETTLE_MS = 4000;

function testRules(sink) {
  return {
    placeholders: [{ name: 'sink', value: sink }],
    rules: [
      { minHz: BAND_20M.minHz, maxHz: BAND_20M.maxHz, url: '[sink]/ok/r20/on', offUrl: '[sink]/ok/r20/off', sliceMask: 1, rxAnt: '', txAnt: '' },
      { minHz: BAND_40M.minHz, maxHz: BAND_40M.maxHz, url: '[sink]/ok/r40/on', offUrl: '[sink]/ok/r40/off', sliceMask: 1, rxAnt: '', txAnt: '' },
    ],
  };
}

class Checks {
  constructor() { this.list = []; }
  add(name, passed, detail = '') {
    this.list.push({ name, level: passed ? 'pass' : 'fail', detail });
    log(`${passed ? 'PASS' : 'FAIL'} ${name}${detail ? ': ' + detail : ''}`);
  }
  skip(name, detail) {
    this.list.push({ name, level: 'skip', detail });
    log(`SKIP ${name}: ${detail}`);
  }
  get passed() { return this.list.every(c => c.level !== 'fail'); }
}

// Waits until the uptime went back (the device restarted) and it answers again.
async function waitRestart(client, uptimeBeforeS, timeoutMs) {
  const end = Date.now() + timeoutMs;
  let last = uptimeBeforeS;
  while (Date.now() < end) {
    try {
      const settings = await client.get('/api/settings');
      if (settings.system.uptimeS < last) return settings;
      last = settings.system.uptimeS;
    } catch { /* restarting */ }
    await sleep(1000);
  }
  throw new Error(`no restart within ${timeoutMs / 1000} s`);
}

async function main() {
  const args = parseArgs(process.argv.slice(2));
  if (args.help || !args.device) {
    console.log(HELP);
    process.exit(args.help ? 0 : 2);
  }
  const password = args.password || process.env.BUMBLEBXX_PASSWORD;
  if (!password) throw new Error('password missing: --password or env BUMBLEBXX_PASSWORD');
  const deviceIp = net.isIP(args.device) ? args.device : (await dns.lookup(args.device, { family: 4 })).address;
  const hostIp = args['host-ip'] || localAddressFor(deviceIp);
  if (!hostIp) throw new Error(`no local IPv4 address in the subnet of ${deviceIp}: pass --host-ip`);
  const flexPort = Number(args['flex-port'] || 4992);
  const sinkPort = Number(args['sink-port'] || 8089);
  const started = new Date();
  const outDir = path.resolve(args.out || path.join(__dirname, '..', 'load-results', 'restart-' + started.toISOString().replace(/[:.]/g, '-')));
  fs.mkdirSync(outDir, { recursive: true });

  const client = new DeviceClient({ host: deviceIp, user: args.user || 'admin', password });
  const checks = new Checks();
  const sink = new Sink();
  const flex = new FakeFlex();
  let sliceHz = BAND_20M.hz;
  let restoreNeeded = false;

  log(`device ${deviceIp}, this PC ${hostIp}, results in ${outDir}`);
  const before = await readDevice(client);
  for (const [name, data] of Object.entries(before)) {
    fs.writeFileSync(path.join(outDir, `before-${name}.json`), JSON.stringify(data, null, 2));
  }
  const hasSim = (await client.request('GET', '/api/sim')).status === 200;
  log(`firmware ${before.settings.version}${hasSim ? ' (simulation build)' : ''}, sources ${sourceNames(before.connection)}`);

  // The fake FlexRadio reports slice A on every (re)connect, like a real radio after the subscription.
  let seenConnections = 0;
  const driver = setInterval(() => {
    if (flex.connected && flex.stats.connections !== seenConnections) {
      seenConnections = flex.stats.connections;
      setTimeout(() => flex.slice(0, { hz: sliceHz }), 300);
    }
  }, 100);
  const tune = hz => { sliceHz = hz; flex.slice(0, { hz }); };
  const arrivals = from => sink.paths.slice(from);
  const sourceUp = () => waitFor('the FlexRadio link', async () => (radioOf(await client.get('/api/state'), 'flex') || {}).link === 'connected', 60000);
  const comparePersisted = async (label, reference) => {
    const now = persisted(await readDevice(client));
    const changes = diff(reference, now);
    checks.add(`${label}: stored data unchanged`, changes.length === 0, changes.slice(0, 5).join('; '));
  };

  try {
    await sink.listen(sinkPort);
    await flex.listen(flexPort);

    // ---- Setup ----
    restoreNeeded = true;
    if (!isOnly(before.connection, 'flex')) await switchSources(client, onlySource(before.connection, 'flex'), before.connection);
    await client.post('/api/options', { hotSwitchProtect: false });
    await client.post('/api/rules', testRules(`http://${hostIp}:${sinkPort}`));
    await client.post('/api/connection', { host: hostIp, port: flexPort, civ: before.connection.civ });
    await waitFor('the device to connect to the fake FlexRadio (firewall? see README)', async () => flex.connected, 30000);
    await sourceUp();
    await waitFor('rule 20m to fire ON', async () => sink.paths.includes('/ok/r20/on'), 15000);
    log('setup done: slice A on 20 m, rule 20m is on');
    const reference = persisted(await readDevice(client));
    fs.writeFileSync(path.join(outDir, 'reference.json'), JSON.stringify(reference, null, 2));

    // ---- 1. Planned low-memory restart ----
    if (!hasSim) {
      checks.skip('planned low-memory restart', 'needs the simulation firmware (env wt32_eth01_sim)');
    } else {
      const uptime = (await client.get('/api/settings')).system.uptimeS;
      const mark = sink.paths.length;
      const reply = await client.post('/api/sim-restart', {});
      checks.add('restart trigger accepted', reply.reboot === true);
      log('waiting for the planned restart (5-50 s)');
      const settings = await waitRestart(client, uptime, 120000);
      checks.add('reset reason says low memory', settings.system.resetReason === 'low memory (planned restart)', settings.system.resetReason);
      checks.add('state flag for the UI notice', (await client.get('/api/state')).lowMemoryRestart === true);
      await sourceUp();
      await sleep(SETTLE_MS);
      const state = await client.get('/api/state');
      const slice = radioOf(state, 'flex').slices.find(s => s.index === 0);
      checks.add('rule 20m active again', slice && slice.activeRule === 0, `activeRule ${slice && slice.activeRule}`);
      const refired = arrivals(mark).filter(p => p === '/ok/r20/on').length;
      checks.add('rule 20m did not fire again', refired === 0, `${refired} ON calls after the restart`);
      await comparePersisted('after the low-memory restart', reference);

      const mark2 = sink.paths.length;
      tune(BAND_40M.hz);
      await sleep(SETTLE_MS);
      const order = arrivals(mark2);
      checks.add('band change: OFF of 20m, then ON of 40m', JSON.stringify(order) === JSON.stringify(['/ok/r20/off', '/ok/r40/on']), order.join(', ') || 'nothing');
      tune(BAND_20M.hz);
      await waitFor('rule 20m to switch on again', async () => arrivals(mark2).includes('/ok/r20/on'), 15000);
    }

    // ---- 2. Normal reboot ----
    const uptime = (await client.get('/api/settings')).system.uptimeS;
    const mark = sink.paths.length;
    await client.post('/api/reboot', {});
    const settings = await waitRestart(client, uptime, 90000);
    checks.add('normal reboot: reset reason', settings.system.resetReason === 'software restart', settings.system.resetReason);
    checks.add('normal reboot: no low-memory notice', (await client.get('/api/state')).lowMemoryRestart === false);
    await sourceUp();
    await sleep(SETTLE_MS);
    const fired = arrivals(mark).filter(p => p === '/ok/r20/on').length;
    checks.add('normal reboot: rule 20m fires ON once (by design)', fired === 1, `${fired} ON calls`);
    await comparePersisted('after the normal reboot', reference);
  } catch (err) {
    checks.add('test run', false, err.message);
  } finally {
    clearInterval(driver);
    if (restoreNeeded && !args.keep) {
      try {
        await restoreDevice(client, 'flex', before);
        log('device restored (rules, placeholders, options, source, Flex address, CI-V settings)');
      } catch (err) {
        log(`RESTORE FAILED: ${err.message}. Backup files are in ${outDir} (before-backup.json: upload it in the UI).`);
      }
    }
    await flex.close().catch(() => {});
    await sink.close().catch(() => {});
  }

  fs.writeFileSync(path.join(outDir, 'summary.json'), JSON.stringify({
    started: started.toISOString(), device: deviceIp, hostIp, simulationFirmware: hasSim, passed: checks.passed,
    checks: checks.list, sinkPaths: sink.paths,
  }, null, 2));
  console.log(`\n${checks.passed ? 'PASSED' : 'FAILED'} - ${outDir}`);
  process.exitCode = checks.passed ? 0 : 1;
}

main().catch(err => {
  console.error(`ERROR: ${err.message}`);
  process.exitCode = 2;
});
