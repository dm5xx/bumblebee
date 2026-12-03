// Builds the rule set for a load run: one rule per (channel, band), so every band change of a
// slice/VFO settles in a rule. ON URLs go to the URL kinds of the mix, OFF URLs to the sink ("ok").
// Limits, bands and channels come from the firmware sources (mock/firmware.js).

const fw = require('../mock/firmware');

const BLACK_HOLE = '192.0.2.1';  // RFC 5737 TEST-NET-1: never answers
const KINDS = ['ok', 'slow', 'err', 'drop', 'hang', 'hole'];
const DEFAULT_MIX = { ok: 50, slow: 15, err: 10, drop: 10, hang: 5, hole: 10 };

// "ok=50,hole=10" -> { ok: 50, hole: 10 }
function parseMix(text) {
  if (!text) return { ...DEFAULT_MIX };
  const mix = {};
  for (const part of text.split(',')) {
    const [kind, weight] = part.split('=');
    if (!KINDS.includes(kind) || !(Number(weight) >= 0)) throw new Error(`bad --mix entry "${part}" (kinds: ${KINDS.join(', ')})`);
    mix[kind] = Number(weight);
  }
  if (Object.values(mix).every(w => w === 0)) throw new Error('--mix needs at least one weight > 0');
  return mix;
}

// Spreads `count` slots over the kinds by weight (largest remainder), interleaved.
function assignKinds(count, mix) {
  const kinds = Object.keys(mix).filter(k => mix[k] > 0);
  const total = kinds.reduce((s, k) => s + mix[k], 0);
  const exact = kinds.map(k => (mix[k] / total) * count);
  const slots = exact.map(Math.floor);
  const order = exact.map((e, i) => [e - slots[i], i]).sort((a, b) => b[0] - a[0]);
  for (let i = 0; slots.reduce((s, n) => s + n, 0) < count; ++i) slots[order[i % order.length][1]]++;
  const out = [];
  while (out.length < count) {
    kinds.forEach((k, i) => { if (slots[i]-- > 0) out.push(k); });
  }
  return out;
}

function onUrl(kind, n, slowMs) {
  if (kind === 'hole') return `http://[hole]/r${n}`;
  if (kind === 'slow') return `http://[sink]/slow/${slowMs}/r${n}`;
  return `http://[sink]/${kind}/r${n}`;
}

// source: 'flex' | 'civ'. Returns rules, placeholders and per channel the band list the driver hops over.
function buildRules({ source, sinkHost, mix = DEFAULT_MIX, slowMs = 800 }) {
  const channels = fw.channels[source];
  if (!channels) throw new Error(`unknown source ${source}`);
  const perChannel = Math.min(fw.bands.length, Math.floor(fw.limits.maxRules / channels.length));
  const bands = fw.bands.slice(0, perChannel);
  const kinds = assignKinds(channels.length * bands.length, mix);

  const rules = [];
  channels.forEach(channel => {
    bands.forEach(band => {
      const n = rules.length + 1;
      rules.push({
        minHz: band.minHz, maxHz: band.maxHz, sliceMask: 1 << channel.bit, rxAnt: '', txAnt: '',
        url: onUrl(kinds[n - 1], n, slowMs), offUrl: `http://[sink]/ok/off${n}`,
      });
    });
  });
  const placeholders = [{ name: 'sink', value: sinkHost }, { name: 'hole', value: BLACK_HOLE }];
  return { rules, placeholders, bands, channels, kinds };
}

module.exports = { buildRules, parseMix, assignKinds, KINDS, DEFAULT_MIX, BLACK_HOLE };
