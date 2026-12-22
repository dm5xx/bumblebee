const base = require('@playwright/test');
const { makeDevice, fw } = require('../mock/device');

exports.test = base.test.extend({
  // Option {fn: dev => ...} run before the page loads, to customise the mock device. Use withDevice(fn).
// (A bare function would be mistaken for a fixture by Playwright.)
  deviceSetup: [null, { option: true }],
  // Option: install a fake clock so timers (poll, reconnect, refresh) can be fast-forwarded.
  useClock: [false, { option: true }],
  // Option: test the simulation firmware (env wt32_eth01_sim): page with simulation UI, device with /api/sim.
  simBuild: [false, { option: true }],

  dev: async ({ deviceSetup, simBuild }, use) => {
    const dev = makeDevice({ simulation: simBuild });
    if (deviceSetup) deviceSetup.fn(dev);
    await use(dev);
  },

  app: async ({ page, dev, useClock, simBuild }, use) => {
    const errors = [];
    page.on('pageerror', e => errors.push(e.message));
    if (useClock) await page.clock.install();
    await dev.install(page);
    await page.goto(simBuild ? '/?sim' : '/');
    // Wait until the page has opened its WebSocket, so dev.push() reaches it.
    if (dev.wsEnabled && !dev.shedding) await base.expect(page.locator('#live')).toHaveText('live');
    await use({ page, dev, calls: dev.calls, errors });
  },
});
exports.expect = base.expect;

// Helpers shared by the specs.
exports.openTab = (page, name) => page.locator(`nav button[data-tab="${name}"]`).click();
exports.ruleRows = page => page.locator('#rules tr:has(input.num)');
exports.hintOf = (page, i) => page.locator('#rules tr.hintrow').nth(i).locator('.hint');
exports.phRows = page => page.locator('#phs tr:has(input)');
// Connect page: ticks exactly these sources ('flex', 'civ', 'serial', 'logger', 'tci').
exports.tickSources = async (page, ...keys) => {
  for (const { key } of fw.sources) await page.locator(`#src-${key} .srcOn`).setChecked(keys.includes(key));
};
exports.sourceBox = (page, key) => page.locator(`#src-${key} .srcOn`);
exports.sourceLink = (page, key) => page.locator(`#src-${key} h3 .b`);
exports.sourceInfo = (page, key) => page.locator(`#src-${key} .inf tr`);
exports.withDevice = fn => ({ deviceSetup: { fn } });
exports.fw = fw;
// Same formatting as the page: MHz with at least 3 decimals, e.g. 1810000 -> '1.810'.
exports.fmtShort = hz => String(hz).padStart(7, '0').replace(/(\d{6})$/, '.$1').replace(/0{1,3}$/, '');
