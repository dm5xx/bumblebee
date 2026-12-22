const { test, expect, openTab, withDevice } = require('./fixtures');

test.describe('connect tab', () => {
  test('loads the radio address and connection info when opened', async ({ app, dev }) => {
    const { page } = app;
    expect(dev.callsTo('/api/connection')).toHaveLength(0);
    await openTab(page, 'connect');
    await expect(page.locator('#host')).toHaveValue('192.168.0.118');
    await expect(page.locator('#port')).toHaveValue('4992');
    await expect(page.locator('#connLink')).toHaveText('connected');
    await expect(page.locator('#connLink')).toHaveClass(/connected/);
    await expect(page.locator('#srcName')).toHaveText('FlexRadio');
    const rows = page.locator('#conn tr');
    await expect(rows).toHaveCount(3);
    await expect(rows.nth(0)).toContainText('Radio');
    await expect(rows.nth(0)).toContainText('FLEX-6600');
    await expect(rows.nth(2)).toContainText('Slices');
  });

  test('shows a disconnected radio', async ({ app, dev }) => {
    dev.connection.link = 'disconnected';
    await openTab(app.page, 'connect');
    await expect(app.page.locator('#connLink')).toHaveClass(/disconnected/);
  });

  test('Save & connect sends host and numeric port', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#host')).toHaveValue('192.168.0.118');
    await page.locator('#host').fill(' 192.168.0.200 ');
    await page.locator('#port').fill('5000');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved');
    await expect(page.locator('#connMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/connection')).toEqual({
      source: 'flex', host: '192.168.0.200', port: 5000,
      civ: { model: 'generic', rigAddress: 0x94, controllerAddress: 0xE0, baud: 19200, pollMs: 200 },
      serial: { model: 'ftdx10', baud: 9600, stopBits: 2, pollMs: 200, autoInfo: false },
      logger: { port: 12060, stations: ['', ''] },
    });
  });

  test('an empty host disables the radio connection', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#host').fill('');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved');
    expect(dev.lastBody('/api/connection').host).toBe('');
  });

  test('a rejected save shows the device error', async ({ app, dev }) => {
    const { page } = app;
    dev.fail['POST /api/connection'] = 'invalid IP address';
    await openTab(page, 'connect');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('invalid IP address');
    await expect(page.locator('#connMsg')).toHaveClass(/err/);
  });

  test('a loading error is displayed', async ({ app, dev }) => {
    dev.fail['/api/connection'] = 'busy';
    await openTab(app.page, 'connect');
    await expect(app.page.locator('#connMsg')).toHaveText('Loading connection failed: busy');
    await expect(app.page.locator('#connMsg')).toHaveClass(/err/);
  });

  test('the form keeps what the user typed when the page re-reads the connection', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#host')).toHaveValue('192.168.0.118');
    await page.locator('#host').fill('10.1.1.1');
    await page.locator('#saveConn').click();
    // the follow-up refresh after saving must not overwrite the input
    await page.waitForTimeout(1300);
    await expect(page.locator('#host')).toHaveValue('10.1.1.1');
  });

  test.describe('with fake clock', () => {
    test.use({ useClock: true });

    test('refreshes the info every 5 seconds while the tab is open', async ({ app, dev }) => {
      const { page } = app;
      await openTab(page, 'connect');
      await expect(page.locator('#conn tr')).toHaveCount(3);
      const before = dev.callsTo('/api/connection').length;
      dev.connection.info = [['Radio', 'FLEX-8600']];
      await page.clock.fastForward(5100);
      await expect(page.locator('#conn tr')).toHaveCount(1);
      expect(dev.callsTo('/api/connection').length).toBeGreaterThan(before);
    });

    test('does not poll the connection on other tabs', async ({ app, dev }) => {
      const { page } = app;
      await page.clock.fastForward(11000);
      expect(dev.callsTo('/api/connection')).toHaveLength(0);
    });

    test('re-reads the connection one second after saving', async ({ app, dev }) => {
      const { page } = app;
      await openTab(page, 'connect');
      await expect(page.locator('#host')).toHaveValue('192.168.0.118');
      const before = dev.callsTo('/api/connection', 'GET').length;
      await page.locator('#saveConn').click();
      await expect(page.locator('#connMsg')).toHaveText('Saved');
      await page.clock.fastForward(1100);
      await expect.poll(() => dev.callsTo('/api/connection', 'GET').length).toBeGreaterThan(before);
    });
  });
});
