// Simulation card on the Settings page. It exists only in the simulation firmware (env wt32_eth01_sim);
// the normal firmware page has neither the card nor the calls (tools/web_variant.py).
const { test, expect, openTab } = require('./fixtures');

test.describe('normal firmware', () => {
  test('has no simulation card and never calls /api/sim', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await expect(page.locator('#user')).toHaveValue('admin');
    await expect(page.locator('#simCard')).toHaveCount(0);
    expect(dev.callsTo('/api/sim')).toHaveLength(0);
    expect(dev.routes.some(r => r.endsWith('/api/sim'))).toBe(false);
  });
});

test.describe('simulation firmware', () => {
  test.use({ simBuild: true });

  test('shows the card with the scenarios of the device', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await expect(page.locator('#simState')).toHaveText('off');
    await expect(page.locator('#simSc option')).toHaveCount(2);
    await expect(page.locator('#simEn')).not.toBeChecked();
  });

  test('switching on and off', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await page.locator('#simEn').check();
    await expect(page.locator('#simMsg')).toHaveText('Simulation on');
    expect(dev.lastBody('/api/sim')).toEqual({ enabled: true });
    await expect(page.locator('#simState')).toHaveText('on, no scenario');
    await page.locator('#simEn').uncheck();
    await expect(page.locator('#simMsg')).toHaveText('Simulation off: CI-V and serial use the hardware again');
    await expect(page.locator('#simState')).toHaveText('off');
  });

  test('start and stop a scenario', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await page.locator('#simSc').selectOption('tune');
    await page.locator('#simStart').click();
    await expect(page.locator('#simMsg')).toHaveText('Scenario started');
    expect(dev.lastBody('/api/sim')).toEqual({ enabled: true, scenario: 'tune' });
    await expect(page.locator('#simState')).toHaveText('running: tune');
    await expect(page.locator('#simEn')).toBeChecked();
    await page.locator('#simStop').click();
    await expect(page.locator('#simMsg')).toHaveText('Scenario stopped');
    await expect(page.locator('#simState')).toHaveText('on, no scenario');
  });

  test('a line fault is applied at once and ends with the simulation', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await expect(page.locator('#simFault')).toBeDisabled();
    await page.locator('#simEn').check();
    Object.assign(dev.sim, { collisions: 3, damaged: 12, overruns: 0 });
    await page.locator('#simFault').selectOption('noise');
    await expect(page.locator('#simMsg')).toContainText('Line fault: Interference');
    expect(dev.lastBody('/api/sim')).toEqual({ enabled: true, fault: 'noise' });
    await expect(page.locator('#simStats')).toHaveText('Lines: 3 collisions, 12 damaged bytes, 0 lost in full buffers');
    await page.locator('#simEn').uncheck();
    await expect(page.locator('#simFault')).toHaveValue('none');
    await expect(page.locator('#simFault')).toBeDisabled();
  });

  test('both bridges run on the simulated amplifiers while the simulation is on (source Flex)', async ({ app, dev }) => {
    const { page } = app;
    Object.assign(dev.bridge, { enabled: true, reason: 'no CI-V interface (hardware not configured yet)' });
    Object.assign(dev.serialBridge, { enabled: true, reason: 'no serial interface (hardware not configured yet)' });
    await openTab(page, 'settings');
    await page.locator('#simEn').check();
    await expect(page.locator('#simMsg')).toHaveText('Simulation on');
    expect(dev.bridge).toMatchObject({ running: true, interface: 'simulated PA' });
    expect(dev.serialBridge).toMatchObject({ running: true, interface: 'simulated PA (serial)' });
    await openTab(page, 'connect');
    await expect(page.locator('#sbState')).toHaveText('running');
    await expect(page.locator('#sbInfo')).toContainText('simulated PA (serial)');
    await expect(page.locator('#bridgeState')).toHaveText('running');
  });

  test('the serial CAT source reads the simulated CAT rig; its bridge stays blocked', async ({ app, dev }) => {
    const { page } = app;
    dev.useSource('serial', 'ts590sg');
    dev.rules = [];
    dev.serialBridge.enabled = true;
    await openTab(page, 'settings');
    await page.locator('#simEn').check();
    await expect(page.locator('#simMsg')).toHaveText('Simulation on');
    expect(dev.serialBridge).toMatchObject({ running: false, reason: 'not available while the serial CAT source is on' });
    await openTab(page, 'connect');
    await expect(page.locator('#src-serial .inf')).toContainText('simulated CAT rig');
  });

  test('shows device errors', async ({ app, dev }) => {
    const { page } = app;
    dev.fail['POST /api/sim'] = 'Unknown scenario';
    await openTab(page, 'settings');
    await page.locator('#simStart').click();
    await expect(page.locator('#simMsg')).toHaveText('Unknown scenario');
    await expect(page.locator('#simMsg')).toHaveClass(/err/);
  });

  test('a loading error is displayed', async ({ app, dev }) => {
    dev.fail['/api/sim'] = 'busy';
    await openTab(app.page, 'settings');
    await expect(app.page.locator('#simMsg')).toHaveText('Loading simulation failed: busy');
  });
});
