// The web page as a firmware build ships it: tools/web_variant.py removes the simulation UI unless the build
// defines BUMBLEBXX_SIMULATION. Tests and the test server use the same script, so they see what the device serves.
const { spawnSync } = require('child_process');
const fs = require('fs');
const path = require('path');

const root = path.resolve(__dirname, '../..');
const source = path.join(root, 'web/index.html');
const script = path.join(root, 'tools/web_variant.py');
const cache = new Map();

// simulation: true = test firmware (env wt32_eth01_sim), false = normal firmware.
function pageHtml(simulation) {
  const key = simulation + ':' + fs.statSync(source).mtimeMs;
  if (!cache.has(key)) {
    const run = spawnSync('python', [script, ...(simulation ? ['--sim'] : []), source], { encoding: 'utf8' });
    if (run.error || run.status !== 0) throw new Error('tools/web_variant.py failed: ' + (run.error || run.stderr));
    cache.set(key, run.stdout);
  }
  return cache.get(key);
}

module.exports = { pageHtml };
