// Serial CAT (Yaesu / Kenwood / Elecraft) as the active source: the Connect form (model, baud, data format, poll,
// auto information, handshake hint), switching to it, rules with VFO A/B and one antenna, and the status view.
const { test, expect, openTab, ruleRows, withDevice, fw } = require('./fixtures');

const modelOf = key => fw.catModels.find(m => m.key === key);
const options = page => page.locator('#catBaud option').evaluateAll(list => list.map(o => Number(o.value)));
// FTDX101D: VFO A/B, antennas ANT1-ANT3 (core/CatModels.cpp).
const serialDevice = withDevice(dev => { dev.useSource('serial', 'ftdx101d'); dev.rules = []; });

test.describe('serial CAT settings', () => {
  test('shows the serial fields only for the serial source, with the firmware defaults', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#catForm')).toBeHidden();
    await page.locator('#src').selectOption('serial');
    await expect(page.locator('#catForm')).toBeVisible();
    await expect(page.locator('#flexForm')).toBeHidden();
    await expect(page.locator('#civForm')).toBeHidden();
    await expect(page.locator('#catModel')).toHaveValue('ftdx10');
    await expect(page.locator('#catBaud')).toHaveValue('9600');
    await expect(page.locator('#catStop')).toHaveValue('2');
    await expect(page.locator('#catPoll')).toHaveValue('200');
    await expect(page.locator('#catAuto')).not.toBeChecked();
    await expect(page.locator('#catHint')).toHaveText('Wiring: TX, RX and GND only (no RTS/CTS). On the rig: ' + modelOf('ftdx10').handshakeMenu + '.');
    await expect(page.locator('#catCaps')).toHaveText('VFO A and B, no antenna reading');
  });

  test('lists every firmware model', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#catModel option')).toHaveText(fw.catModels.map(m => m.name));
  });

  test('a model limits the baud rates and presets its data format', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#src').selectOption('serial');
    await page.locator('#catModel').selectOption('ts480');
    expect(await options(page)).toEqual([4800, 9600, 19200, 38400, 57600, 115200]);
    await expect(page.locator('#catStop')).toHaveValue(String(modelOf('ts480').stopBits));
    await page.locator('#catBaud').selectOption('115200');
    // The K3 goes up to 38400 baud: a rate above falls back to 9600.
    await page.locator('#catModel').selectOption('k3');
    expect(await options(page)).toEqual([4800, 9600, 19200, 38400]);
    await expect(page.locator('#catBaud')).toHaveValue('9600');
    await page.locator('#catBaud').selectOption('38400');
    await page.locator('#catModel').selectOption('kx3');
    await expect(page.locator('#catBaud')).toHaveValue('38400');
  });

  test('shows what the model reports and how to set up the handshake', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#src').selectOption('serial');
    await page.locator('#catModel').selectOption('ts990s');
    await expect(page.locator('#catCaps')).toHaveText('VFO A and B, antennas ANT1-ANT4, transmit state not readable');
    await expect(page.locator('#catHint')).toContainText('may expect RTS/CTS');
    await page.locator('#catModel').selectOption('ts480');
    await expect(page.locator('#catHint')).toHaveText('Wiring: TX, RX and GND only (no RTS/CTS).');
    await page.locator('#catModel').selectOption('ft991');
    await expect(page.locator('#catHint')).toContainText(modelOf('ft991').handshakeMenu);
  });

  test('switching to serial sends the serial settings, deletes the rules and reboots', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#src').selectOption('serial');
    await page.locator('#catModel').selectOption('k4');
    await page.locator('#catBaud').selectOption('38400');
    await page.locator('#catPoll').fill('500');
    await page.locator('#catAuto').check();
    let text = '';
    page.once('dialog', d => { text = d.message(); d.accept(); });
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toContainText('reboots with the new source');
    expect(text).toContain('Yaesu / Kenwood / Elecraft (serial CAT)');
    expect(dev.lastBody('/api/connection')).toMatchObject({
      source: 'serial', serial: { model: 'k4', baud: 38400, stopBits: modelOf('k4').stopBits, pollMs: 500, autoInfo: true },
    });
    expect(dev.rules).toEqual([]);
    dev.push();
    await expect(page.locator('#srcTag')).toHaveText('CAT');
    await openTab(page, 'rules');
    await expect(page.locator('#thCh')).toHaveText('VFOs');
  });

  test('the serial settings are saved with the Flex source too, without reboot', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved');
    expect(dev.lastBody('/api/connection').serial).toEqual({ model: 'ftdx10', baud: 9600, stopBits: 2, pollMs: 200, autoInfo: false });
    expect(dev.rules).toHaveLength(2);
  });

  test('shows the device error of an invalid poll interval', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#src').selectOption('serial');
    await page.locator('#catPoll').fill('10');
    page.once('dialog', d => d.accept());
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Poll interval must be 50-5000 ms');
    expect(dev.source).toBe('flex');
  });
});

test.describe('serial CAT source', () => {
  test.use(serialDevice);

  test('the connect page shows the saved model and the interface info', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#src')).toHaveValue('serial');
    await expect(page.locator('#catForm')).toBeVisible();
    await expect(page.locator('#catModel')).toHaveValue('ftdx101d');
    await expect(page.locator('#srcName')).toHaveText('Serial CAT');
    await expect(page.locator('#conn')).toContainText('serial hardware not configured yet');
  });

  test('rules offer VFO A and B and one antenna column', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await expect(page.locator('#thRx')).toHaveText('Antenna');
    await expect(page.locator('#rulesCard th.tx2')).toBeHidden();
    await page.locator('#add').click();
    const row = ruleRows(page).nth(0);
    await expect(row.locator('.sls label')).toHaveText(fw.channels.serial.map(c => c.name));
    await row.locator('input.num').nth(0).fill('14.000');
    await row.locator('input.num').nth(1).fill('14.350');
    await row.locator('.sls input').nth(1).check();
    await row.locator('td.wa').nth(0).locator('select').selectOption('ANT3');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    const saved = dev.lastBody('/api/rules').rules[0];
    expect(saved.sliceMask).toBe((1 << fw.channels.serial[0].bit) | (1 << fw.channels.serial[1].bit));
    expect(saved.rxAnt).toBe('ANT3');
    expect(saved.txAnt).toBe('ANT3');
  });

  test('status shows VFO A and B with one antenna tag', async ({ app }) => {
    const { page } = app;
    const cards = page.locator('#slices .card');
    await expect(cards).toHaveCount(2);
    await expect(cards.nth(0)).toContainText('VFO A');
    await expect(cards.nth(1)).toContainText('VFO B');
    await expect(cards.nth(0).locator('.rxa')).toHaveText('ANT1');
    await expect(cards.nth(0).locator('.txa')).toBeHidden();
    await expect(page.locator('#srcTag')).toHaveText('CAT');
  });
});
