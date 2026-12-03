// Pass/fail evaluation of a load run. Pure functions over the samples, so they are unit tested.

// Least squares slope of y over x; 0 with fewer than 2 points.
function slope(points) {
  const n = points.length;
  if (n < 2) return 0;
  const mx = points.reduce((s, p) => s + p.x, 0) / n;
  const my = points.reduce((s, p) => s + p.y, 0) / n;
  let num = 0, den = 0;
  for (const p of points) {
    num += (p.x - mx) * (p.y - my);
    den += (p.x - mx) ** 2;
  }
  return den === 0 ? 0 : num / den;
}

const DEFAULT_LIMITS = {
  warmupS: 60,          // ignored for trend and link checks
  minHeap: 32768,       // lowest acceptable free heap (firmware reboots below 16384 after 5 s)
  leakPerHour: 4096,    // free heap may shrink at most this much per hour (judged on runs >= 30 min)
  warnLoopMs: 200,
  failLoopMs: 1000,
  maxSampleLoss: 0.05,  // share of monitor polls that may fail
  minLinkShare: 0.95,   // share of samples after warmup with the source connected
};

// samples: [{ t, ok, uptimeS, freeHeap, minFreeHeap, maxFreeBlock, maxLoopMs, link, fireSeq, ... }]
// extra: { reboots, sinkTotal, wsClients: [{messages, status}] }
function analyze(samples, extra = {}, limits = {}) {
  const L = { ...DEFAULT_LIMITS, ...limits };
  const checks = [];
  const add = (name, level, detail) => checks.push({ name, level, detail });
  const ok = samples.filter(s => s.ok);
  const durationS = samples.length ? samples[samples.length - 1].t : 0;
  const warmupS = Math.min(L.warmupS, durationS / 5);
  const steady = ok.filter(s => s.t >= warmupS);

  const loss = samples.length ? 1 - ok.length / samples.length : 1;
  add('Device reachable', loss <= L.maxSampleLoss ? 'pass' : 'fail',
    `${(loss * 100).toFixed(1)} % of ${samples.length} monitor polls failed (limit ${L.maxSampleLoss * 100} %)`);

  const reboots = extra.reboots || 0;
  add('No reboot', reboots === 0 ? 'pass' : 'fail', `${reboots} reboot(s) seen (uptime went back)`);

  const minHeap = ok.length ? Math.min(...ok.map(s => Math.min(s.freeHeap, s.minFreeHeap))) : 0;
  add('Free heap floor', minHeap >= L.minHeap ? 'pass' : 'fail', `lowest ${minHeap} B (limit ${L.minHeap} B)`);

  const perHour = slope(steady.map(s => ({ x: s.t, y: s.freeHeap }))) * 3600;
  const longRun = durationS >= 1800;
  const leaking = -perHour > L.leakPerHour;
  add('Heap trend', !leaking ? 'pass' : longRun ? 'fail' : 'warn',
    `${perHour >= 0 ? '+' : ''}${Math.round(perHour)} B/h after warmup (limit -${L.leakPerHour} B/h` +
    `${longRun ? '' : ', run < 30 min: only a warning'})`);

  const blockPerHour = slope(steady.map(s => ({ x: s.t, y: s.maxFreeBlock }))) * 3600;
  add('Largest free block trend', -blockPerHour > L.leakPerHour ? 'warn' : 'pass',
    `${blockPerHour >= 0 ? '+' : ''}${Math.round(blockPerHour)} B/h (fragmentation indicator)`);

  const maxLoop = ok.length ? Math.max(...ok.map(s => s.maxLoopMs)) : 0;
  add('Loop pass time', maxLoop > L.failLoopMs ? 'fail' : maxLoop > L.warnLoopMs ? 'warn' : 'pass',
    `longest loop pass ${maxLoop} ms (warn > ${L.warnLoopMs}, fail > ${L.failLoopMs})`);

  const linked = steady.filter(s => s.link === 'connected').length;
  const share = steady.length ? linked / steady.length : 0;
  add('Source connected', share >= L.minLinkShare ? 'pass' : 'fail',
    `${(share * 100).toFixed(1)} % of samples after warmup (limit ${L.minLinkShare * 100} %)`);

  const fires = ok.length >= 2 ? ok[ok.length - 1].fireSeq - ok[0].fireSeq : 0;
  add('Rules fired', fires > 0 ? 'pass' : 'fail',
    `${fires} URL calls finished on the device, ${extra.sinkTotal || 0} arrived at the sink`);

  for (const [i, ws] of (extra.wsClients || []).entries()) {
    add(`Live client ${i + 1}`, ws.messages > 0 ? 'pass' : 'fail', `${ws.messages} messages, ${ws.status}`);
  }

  const passed = checks.every(c => c.level !== 'fail');
  return { passed, checks, durationS, minHeap, heapPerHour: perHour, maxLoop, fires };
}

module.exports = { analyze, slope, DEFAULT_LIMITS };
