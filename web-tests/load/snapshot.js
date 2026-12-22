// What must come back unchanged after a restart: stored settings, rules and placeholders. Volatile fields
// (link, uptime, counters, heap, connection info) are left out.

function persisted({ settings, connection, backup, bridge }) {
  return {
    sources: Object.fromEntries(connection.sources.map(s => [s.key, s.enabled])),
    tci: backup.tci,
    rules: backup.rules,
    placeholders: backup.placeholders,
    flex: backup.flex,
    options: backup.options,
    hostname: settings.hostname,
    netConfig: settings.netConfig,
    authUser: settings.authUser,
    hotSwitchProtect: settings.hotSwitchProtect,
    firmware: settings.version,
    civ: connection.civ,
    bridge: { enabled: bridge.enabled, source: bridge.source, model: bridge.model, address: bridge.address, baud: bridge.baud, intervalS: bridge.intervalS },
  };
}

// Differences as "path: before -> after" lines; empty when equal.
function diff(before, after, at = '') {
  const isObject = v => v !== null && typeof v === 'object';
  if (!isObject(before) || !isObject(after)) {
    return JSON.stringify(before) === JSON.stringify(after) ? [] : [`${at || '(root)'}: ${JSON.stringify(before)} -> ${JSON.stringify(after)}`];
  }
  const keys = [...new Set([...Object.keys(before), ...Object.keys(after)])].sort();
  return keys.flatMap(k => diff(before[k], after[k], at ? `${at}.${k}` : k));
}

module.exports = { persisted, diff };
