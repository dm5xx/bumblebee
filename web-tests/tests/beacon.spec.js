// UDP beacon: settings card (GET/POST /api/beacon) and the neon blue dot right of "live" in the header, which is
// hidden while the beacon is off and flashes for 1 s whenever the live state's beacon.sent grows.
const { test, expect, openTab } = require('./fixtures');

test('loads the firmware defaults: off, 255.255.255.255:14555, cool-down 2 s, heartbeat 60 s, extras off', async ({ app }) => {
  const { page } = app;
  await openTab(page, 'settings');
  await expect(page.locator('#bcEn')).not.toBeChecked();
  await expect(page.locator('#bcAddr')).toHaveValue('255.255.255.255');
  await expect(page.locator('#bcPort')).toHaveValue('14555');
  await expect(page.locator('#bcCool')).toHaveValue('2');
  await expect(page.locator('#bcBeat')).toHaveValue('60');
  for (const id of ['#bcBand', '#bcAnt', '#bcTx', '#bcPtt']) await expect(page.locator(id)).not.toBeChecked();
});

test('saves every setting', async ({ app, dev }) => {
  const { page } = app;
  await openTab(page, 'settings');
  await page.locator('#bcEn').check();
  await page.locator('#bcAddr').fill(' 192.168.97.255 ');
  await page.locator('#bcPort').fill('9000');
  await page.locator('#bcCool').fill('0');
  await page.locator('#bcBeat').fill('30');
  await page.locator('#bcBand').check();
  await page.locator('#bcAnt').check();
  await page.locator('#bcTx').check();
  await page.locator('#bcPtt').check();
  await page.locator('#saveBc').click();
  await expect(page.locator('#bcMsg')).toHaveText('Saved');
  expect(dev.lastBody('/api/beacon')).toEqual({
    enabled: true, address: '192.168.97.255', port: 9000, cooldownS: 0, heartbeatS: 30, band: true, antennas: true, tx: true, pttIsChange: true,
  });
});

test('shows device errors; an empty number is not sent as 0', async ({ app, dev }) => {
  const { page } = app;
  await openTab(page, 'settings');
  await page.locator('#bcAddr').fill('radio.local');
  await page.locator('#saveBc').click();
  await expect(page.locator('#bcMsg')).toHaveText('Beacon address must look like 255.255.255.255 or 192.168.1.255');
  await expect(page.locator('#bcMsg')).toHaveClass(/err/);
  await page.locator('#bcAddr').fill('255.255.255.255');
  await page.locator('#bcCool').fill('');
  await page.locator('#saveBc').click();
  await expect(page.locator('#bcMsg')).toHaveText('Cool-down must be 0-60 s');
  expect(dev.lastBody('/api/beacon').cooldownS).toBeNull();
  await page.locator('#bcCool').fill('2');
  await page.locator('#bcBeat').fill('4');
  await page.locator('#saveBc').click();
  await expect(page.locator('#bcMsg')).toHaveText('Heartbeat must be 5-3600 s');
  expect(dev.beacon.enabled).toBe(false);
});

test('reports a failed load', async ({ app, dev }) => {
  dev.fail['/api/beacon'] = 'boom';
  await openTab(app.page, 'settings');
  await expect(app.page.locator('#bcMsg')).toContainText('Loading beacon failed');
});

test.describe('header indicator', () => {
  test('hidden while the beacon is off', async ({ app }) => {
    await expect(app.page.locator('#live')).toHaveText('live');
    await expect(app.page.locator('#bcn')).toBeHidden();
  });

  test('visible right of "live" while on; flashes neon blue for each packet', async ({ app, dev }) => {
    const { page } = app;
    dev.beacon.enabled = true;
    dev.push();
    const dot = page.locator('#bcn');
    await expect(dot).toBeVisible();
    await expect(dot).not.toHaveClass(/\bon\b/);
    // Right next to "live" in the header.
    expect(await page.locator('header > *').evaluateAll(list => list.map(e => e.id).slice(-2))).toEqual(['live', 'bcn']);
    dev.beaconSent += 1;
    dev.push();
    await expect(dot).toHaveClass(/\bon\b/);
    expect(await dot.evaluate(e => getComputedStyle(e).backgroundColor)).toBe('rgb(31, 81, 255)');
    await expect(dot).not.toHaveClass(/\bon\b/, { timeout: 3000 });
    // Switched off: hidden again.
    dev.beacon.enabled = false;
    dev.push();
    await expect(dot).toBeHidden();
  });

  test('no flash for the first state after loading the page', async ({ app, dev }) => {
    dev.beacon.enabled = true;
    dev.beaconSent = 42;
    dev.push();
    await expect(app.page.locator('#bcn')).toBeVisible();
    await expect(app.page.locator('#bcn')).not.toHaveClass(/\bon\b/);
  });
});
