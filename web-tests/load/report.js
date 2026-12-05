// Writes samples.csv, summary.json and a self-contained report.html (inline SVG charts).

const fs = require('fs');
const path = require('path');

const COLUMNS = ['t', 'ok', 'uptimeS', 'freeHeap', 'minFreeHeap', 'maxFreeBlock', 'heapOutsideLargestBlock', 'core0', 'core1',
  'maxLoopMs', 'link', 'fireSeq', 'sinkTotal', 'wsMessages', 'restOk', 'restErr', 'sourceEvents'];

function toCsv(samples) {
  const rows = samples.map(s => COLUMNS.map(c => (s[c] === undefined ? '' : s[c])).join(','));
  return [COLUMNS.join(','), ...rows].join('\n') + '\n';
}

const escapeHtml = text => String(text).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));

// series: [{ name, color, key | values }]; one value per sample, null = gap.
function chart(title, samples, series, unit) {
  const W = 900, H = 220, P = { l: 70, r: 10, t: 28, b: 26 };
  const tMax = Math.max(1, ...samples.map(s => s.t));
  const valuesOf = sr => samples.map((s, i) => (sr.values ? sr.values[i] : s.ok ? s[sr.key] : null));
  const all = series.flatMap(valuesOf).filter(v => v !== null && v !== undefined && !Number.isNaN(v));
  const yMax = all.length ? Math.max(...all) : 1;
  const yMin = all.length ? Math.min(0, ...all) : 0;
  const x = t => P.l + (t / tMax) * (W - P.l - P.r);
  const y = v => H - P.b - ((v - yMin) / (yMax - yMin || 1)) * (H - P.t - P.b);

  const lines = series.map(sr => {
    const vals = valuesOf(sr);
    let d = '', pen = false;
    vals.forEach((v, i) => {
      if (v === null || v === undefined || Number.isNaN(v)) { pen = false; return; }
      d += `${pen ? 'L' : 'M'}${x(samples[i].t).toFixed(1)},${y(v).toFixed(1)}`;
      pen = true;
    });
    return `<path d="${d}" fill="none" stroke="${sr.color}" stroke-width="1.5"/>`;
  }).join('');
  const legend = series.map((sr, i) =>
    `<text x="${P.l + 10 + i * 170}" y="18" fill="${sr.color}" font-size="12">■ ${escapeHtml(sr.name)}</text>`).join('');
  const axis = `<line x1="${P.l}" y1="${H - P.b}" x2="${W - P.r}" y2="${H - P.b}" stroke="#999"/>` +
    `<text x="${P.l - 6}" y="${y(yMax) + 4}" text-anchor="end" font-size="11">${Math.round(yMax)} ${unit}</text>` +
    `<text x="${P.l - 6}" y="${y(yMin) + 4}" text-anchor="end" font-size="11">${Math.round(yMin)} ${unit}</text>` +
    `<text x="${W - P.r}" y="${H - 6}" text-anchor="end" font-size="11">${Math.round(tMax)} s</text>`;
  return `<h3>${escapeHtml(title)}</h3><svg viewBox="0 0 ${W} ${H}" width="100%" style="max-width:${W}px;background:#fafafa">` +
    `${axis}${legend}${lines}</svg>`;
}

// Per-second rate of a counter column.
function rate(samples, key) {
  return samples.map((s, i) => {
    const p = samples[i - 1];
    if (!p || !s.ok || !p.ok || s[key] === undefined || s.t === p.t || s[key] < p[key]) return null;
    return (s[key] - p[key]) / (s.t - p.t);
  });
}

function html({ config, result, samples, extra }) {
  const colour = { pass: '#2e7d32', warn: '#ef6c00', fail: '#c62828' };
  const checks = result.checks.map(c =>
    `<tr><td style="color:${colour[c.level]};font-weight:bold">${c.level.toUpperCase()}</td>` +
    `<td>${escapeHtml(c.name)}</td><td>${escapeHtml(c.detail)}</td></tr>`).join('');
  const kv = obj => Object.entries(obj).map(([k, v]) =>
    `<tr><td>${escapeHtml(k)}</td><td>${escapeHtml(typeof v === 'object' ? JSON.stringify(v) : v)}</td></tr>`).join('');
  return `<!DOCTYPE html><html><head><meta charset="utf-8"><title>Bumblebxx load test</title>
<style>body{font:14px system-ui,sans-serif;margin:24px;max-width:960px}table{border-collapse:collapse;margin:8px 0}
td{border-bottom:1px solid #ddd;padding:3px 10px 3px 0;vertical-align:top}</style></head><body>
<h1>Bumblebxx load test: <span style="color:${result.passed ? colour.pass : colour.fail}">${result.passed ? 'PASSED' : 'FAILED'}</span></h1>
<p>${escapeHtml(config.started)} · source ${escapeHtml(config.source)} · ${Math.round(result.durationS)} s · device ${escapeHtml(config.device)}</p>
<h2>Checks</h2><table>${checks}</table>
${chart('Heap', samples, [{ name: 'free heap', key: 'freeHeap', color: '#1565c0' },
    { name: 'largest free block', key: 'maxFreeBlock', color: '#6a1b9a' }, { name: 'min free heap', key: 'minFreeHeap', color: '#c62828' }], 'B')}
${chart('CPU load', samples, [{ name: 'core 0', key: 'core0', color: '#2e7d32' }, { name: 'core 1', key: 'core1', color: '#ef6c00' }], '%')}
${chart('Longest loop pass (per poll window)', samples, [{ name: 'max loop', key: 'maxLoopMs', color: '#c62828' }], 'ms')}
${chart('URL calls per second', samples, [{ name: 'finished on device', values: rate(samples, 'fireSeq'), color: '#1565c0' },
    { name: 'arrived at sink', values: rate(samples, 'sinkTotal'), color: '#2e7d32' }], '/s')}
${chart('Other load per second', samples, [{ name: 'live messages', values: rate(samples, 'wsMessages'), color: '#6a1b9a' },
    { name: 'REST requests ok', values: rate(samples, 'restOk'), color: '#00838f' }, { name: 'source events', values: rate(samples, 'sourceEvents'), color: '#ef6c00' }], '/s')}
<h2>Counters</h2><table>${kv(extra)}</table>
<h2>Configuration</h2><table>${kv(config)}</table>
</body></html>`;
}

function writeReport(dir, run) {
  fs.mkdirSync(dir, { recursive: true });
  fs.writeFileSync(path.join(dir, 'samples.csv'), toCsv(run.samples));
  fs.writeFileSync(path.join(dir, 'summary.json'), JSON.stringify({ config: run.config, result: run.result, extra: run.extra }, null, 2));
  fs.writeFileSync(path.join(dir, 'report.html'), html(run));
  return path.join(dir, 'report.html');
}

module.exports = { writeReport, toCsv, html, rate };
