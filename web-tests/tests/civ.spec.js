// Icom CI-V as the active source: switching on the Connect page, the CI-V settings, the TRX model, rules with
// Main/Sub and one antenna, the status view, and the bridge mode card.
const { test, expect, openTab, ruleRows, hintOf, withDevice, fw, tickSources, sourceBox } = require('./fixtures');

// IC-7610: Main and Sub receiver, ANT1/ANT2 (core/CivModels.cpp).
const civDevice = withDevice(dev => { dev.useSource('civ', 'ic7610'); dev.rules = []; });
const modelOf = key => fw.civModels.find(m => m.key === key);
const hex = n => n.toString(16).toUpperCase().padStart(2, '0');

test.describe('switching the source', () => {
  test('shows the fields of a source only while it is ticked', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(sourceBox(page, 'flex')).toBeChecked();
    await expect(page.locator('#flexForm')).toBeVisible();
    await expect(page.locator('#civForm')).toBeHidden();
    await tickSources(page, 'civ');
    await expect(page.locator('#civForm')).toBeVisible();
    await expect(page.locator('#flexForm')).toBeHidden();
    await expect(page.locator('#civRig')).toHaveValue('94');
    await expect(page.locator('#civOwn')).toHaveValue('E0');
    await expect(page.locator('#civBaud')).toHaveValue('19200');
  });

  test('asks before switching; cancel sends nothing', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await tickSources(page, 'civ');
    let text = '';
    page.once('dialog', d => { text = d.message(); d.dismiss(); });
    await page.locator('#saveConn').click();
    await expect.poll(() => text).toBe('Switch on: Icom CI-V.\nSwitch off: FlexRadio (its rules are kept and rest).\nBumblebxx reboots.');
    expect(dev.callsTo('/api/connection', 'POST')).toHaveLength(0);
  });

  test('switching reboots, the page follows the new source and the rules of the old one rest', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await tickSources(page, 'civ');
    await page.locator('#civRig').fill('a4');
    page.once('dialog', d => d.accept());
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved. Bumblebxx reboots to switch the sources.');
    expect(dev.lastBody('/api/connection')).toMatchObject({ sources: { flex: false, civ: true, serial: false, logger: false, tci: false }, civ: { rigAddress: 0xA4, controllerAddress: 0xE0 } });
    expect(dev.rules).toHaveLength(2);
    // The device is back with the CI-V source: the page reloads rules and shows the new channels.
    dev.push();
    await expect(page.locator('#srcTag')).toHaveText('CIV');
    await openTab(page, 'rules');
    await expect(page.locator('#thCh')).toHaveText('Channels');
    await expect(ruleRows(page)).toHaveCount(2);
    await expect(ruleRows(page).nth(0)).toHaveClass(/rest/);
    await expect(hintOf(page, 0)).toHaveText('FlexRadio is off: this rule rests');
    await page.locator('#newSrc').selectOption('civ');
    await page.locator('#add').click();
    await expect(ruleRows(page).nth(2).locator('.sls label')).toHaveText([fw.channels.civ[0].name]);
  });

  test('refuses an invalid CI-V address before sending', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await tickSources(page, 'civ');
    await page.locator('#civRig').fill('FF');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('CI-V addresses must be 01-EF (hex)');
    await expect(page.locator('#civRig')).toHaveClass(/bad-in/);
    expect(dev.callsTo('/api/connection', 'POST')).toHaveLength(0);
  });

  test('saving without a source change does not ask and does not reboot', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#host')).toHaveValue('192.168.0.118');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved');
    expect(dev.rules).toHaveLength(2);
  });
});

test.describe('CI-V source', () => {
  test.use(civDevice);

  test('rules offer Main and Sub and one antenna column', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await expect(page.locator('#thCh')).toHaveText('VFOs');
    await expect(page.locator('#thRx')).toHaveText('Antenna');
    await expect(page.locator('#rulesCard th.tx2')).toBeHidden();
    await page.locator('#add').click();
    const row = ruleRows(page).nth(0);
    await expect(row.locator('.sls label')).toHaveText(fw.channels.civ.map(c => c.name));
    // The first channel (Main) is checked by default.
    await expect(row.locator('.sls input').nth(0)).toBeChecked();
    await expect(row.locator('.sls input').nth(1)).not.toBeChecked();
  });

  test('saves the CI-V channel bits and the antenna as RX and TX antenna', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await page.locator('#add').click();
    const row = ruleRows(page).nth(0);
    await row.locator('input.num').nth(0).fill('14.000');
    await row.locator('input.num').nth(1).fill('14.350');
    await row.locator('.sls input').nth(1).check();
    await row.locator('td.wa').nth(0).locator('select').selectOption('ANT2');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    const saved = dev.lastBody('/api/rules').rules[0];
    expect(saved.sliceMask).toBe((1 << fw.channels.civ[0].bit) | (1 << fw.channels.civ[1].bit));
    expect(saved.rxAnt).toBe('ANT2');
    expect(saved.txAnt).toBe('ANT2');
  });

  test('overlap and missing-channel hints use the VFO names', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await page.locator('#add').click();
    await page.locator('#add').click();
    for (const i of [0, 1]) {
      await ruleRows(page).nth(i).locator('input.num').nth(0).fill('14.000');
      await ruleRows(page).nth(i).locator('input.num').nth(1).fill('14.100');
    }
    await expect(hintOf(page, 0)).toContainText('overlaps #2 on VFO Main');
    await ruleRows(page).nth(1).locator('.sls input').nth(0).uncheck();
    await expect(hintOf(page, 1)).toContainText('no VFO checked, never fires');
  });

  test('status shows VFO Main and Sub with one antenna tag', async ({ app }) => {
    const { page } = app;
    const cards = page.locator('#slices .card');
    await expect(cards).toHaveCount(2);
    await expect(cards.nth(0)).toContainText('VFO Main');
    await expect(cards.nth(1)).toContainText('VFO Sub');
    await expect(cards.nth(0).locator('.rxa')).toHaveText('ANT1');
    await expect(cards.nth(0).locator('.txa')).toBeHidden();
    await expect(page.locator('#actRule')).toContainText('VFO Main:');
    await expect(page.locator('#srcTag')).toHaveText('CIV');
  });

  test('connect page shows the CI-V interface info', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(sourceBox(page, 'civ')).toBeChecked();
    await expect(page.locator('#src-civ h3')).toContainText('Icom CI-V');
    await expect(page.locator('#src-civ .inf')).toContainText('CI-V hardware not configured yet');
  });

  test('a backup with Flex rules restores while only CI-V is on: the rules rest', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'settings');
    const file = { type: fw.backup.type, version: 1, source: 'flex', rules: [{ minHz: 14000000, maxHz: 14350000, url: 'http://x/1', offUrl: '', sliceMask: 1, rxAnt: 'ANT1', txAnt: '' }] };
    page.once('dialog', d => d.accept());
    await page.locator('#file').setInputFiles({ name: 'b.json', mimeType: 'application/json', buffer: Buffer.from(JSON.stringify(file)) });
    await expect(page.locator('#backupMsg')).toHaveText('Backup restored');
    expect(dev.source).toBe('civ');
    await openTab(page, 'rules');
    await expect(ruleRows(page).nth(0)).toHaveClass(/rest/);
  });
});

test.describe('TRX model', () => {
  test('lists the firmware models and presets the address; the address stays editable', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await tickSources(page, 'civ');
    await expect(page.locator('#civModel')).toBeVisible();
    await expect(page.locator('#civModel')).toHaveValue('generic');
    await expect(page.locator('#civModel option')).toHaveText(fw.civModels.map(m => m.name + ' (' + hex(m.address) + ')'));
    await expect(page.locator('#civCaps')).toHaveText('Main only (VFO A/B), no antenna selection');
    await page.locator('#civModel').selectOption('ic7610');
    await expect(page.locator('#civRig')).toHaveValue(hex(modelOf('ic7610').address));
    await expect(page.locator('#civCaps')).toHaveText('Main and Sub receiver, antennas ANT1-ANT2');
    await page.locator('#civModel').selectOption('ic705');
    await expect(page.locator('#civRig')).toHaveValue(hex(modelOf('ic705').address));
    await page.locator('#civRig').fill('5a');
    page.once('dialog', d => d.accept());
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved. Bumblebxx reboots to switch the sources.');
    expect(dev.lastBody('/api/connection').civ).toMatchObject({ model: 'ic705', rigAddress: 0x5A });
    expect(dev.connection.civ.model).toBe('ic705');
  });

  test('the TRX row is hidden with the Flex source', async ({ app }) => {
    await openTab(app.page, 'connect');
    await expect(app.page.locator('#civModel')).toBeHidden();
  });

  test.describe('rig without sub receiver', () => {
    test.use(withDevice(dev => { dev.useSource('civ', 'ic7300'); dev.rules = []; }));

    test('rules offer only Main; the status shows one VFO', async ({ app }) => {
      const { page } = app;
      await expect(page.locator('#slices .card')).toHaveCount(1);
      await expect(page.locator('#slices .card').nth(0)).toContainText('VFO Main');
      await openTab(page, 'rules');
      await page.locator('#add').click();
      await expect(ruleRows(page).nth(0).locator('.sls label')).toHaveText([fw.channels.civ[0].name]);
    });

    test('the connect page shows the saved model', async ({ app }) => {
      await openTab(app.page, 'connect');
      await expect(app.page.locator('#civModel')).toHaveValue('ic7300');
      await expect(app.page.locator('#civCaps')).toHaveText('Main only (VFO A/B), no antenna selection');
    });
  });

  test.describe('changing the model of the active CI-V source', () => {
    test.use(civDevice);

    test('switches without reboot; the rules get the new channels', async ({ app, dev }) => {
      const { page } = app;
      await openTab(page, 'connect');
      await expect(page.locator('#civModel')).toHaveValue('ic7610');
      await page.locator('#civModel').selectOption('ic7300');
      await page.locator('#saveConn').click();
      await expect(page.locator('#connMsg')).toHaveText('Saved');
      expect(dev.connection.civ).toMatchObject({ model: 'ic7300', rigAddress: modelOf('ic7300').address });
      await openTab(page, 'rules');
      await page.locator('#add').click();
      await expect(ruleRows(page).nth(0).locator('.sls label')).toHaveText([fw.channels.civ[0].name]);
    });

    test('asks before discarding unsaved rule edits; cancel sends nothing', async ({ app, dev }) => {
      const { page } = app;
      await openTab(page, 'rules');
      await page.locator('#add').click();
      await openTab(page, 'connect');
      await page.locator('#civModel').selectOption('ic7300');
      let text = '';
      page.once('dialog', d => { text = d.message(); d.dismiss(); });
      await page.locator('#saveConn').click();
      await expect.poll(() => text).toContain('Discard your unsaved rule changes?');
      expect(dev.callsTo('/api/connection', 'POST')).toHaveLength(0);
    });

    test('refuses a model without Sub while rules use Sub', async ({ app, dev }) => {
      const sub = 1 << fw.channels.civ[1].bit;
      dev.rules = [
        { minHz: 14000000, maxHz: 14350000, url: 'http://x/1', offUrl: '', sliceMask: sub, rxAnt: '', txAnt: '' },
        { minHz: 7000000, maxHz: 7200000, url: 'http://x/2', offUrl: '', sliceMask: 1 << fw.channels.civ[0].bit, rxAnt: '', txAnt: '' },
      ];
      const { page } = app;
      await openTab(page, 'connect');
      await page.locator('#civModel').selectOption('ic705');
      await page.locator('#saveConn').click();
      await expect(page.locator('#connMsg')).toHaveText('1 rule uses Sub, which the IC-705 does not have. Remove Sub from the rules first.');
      expect(dev.connection.civ.model).toBe('ic7610');
      expect(dev.rules).toHaveLength(2);
    });
  });

  test('the bridge model presets the bridge address and is saved', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#brModel')).toHaveValue('generic');
    await page.locator('#brModel').selectOption('ic7300');
    await expect(page.locator('#brAddr')).toHaveValue(hex(modelOf('ic7300').address));
    await page.locator('#brModel').selectOption('ic785x');
    await expect(page.locator('#brAddr')).toHaveValue(hex(modelOf('ic785x').address));
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('Saved');
    expect(dev.lastBody('/api/bridge')).toMatchObject({ model: 'ic785x', address: modelOf('ic785x').address });
    expect(dev.bridge.model).toBe('ic785x');
  });

  test('shows the error of an unknown model', async ({ app, dev }) => {
    dev.fail['POST /api/bridge'] = 'Unknown rig model';
    await openTab(app.page, 'connect');
    await app.page.locator('#saveBridge').click();
    await expect(app.page.locator('#bridgeMsg')).toHaveText('Unknown rig model');
  });
});

test.describe('bridge mode card', () => {
  test('loads and saves the bridge settings', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#brAddr')).toHaveValue('94');
    await expect(page.locator('#bridgeState')).toHaveText('off');
    await page.locator('#brEn').check();
    await page.locator('#brAddr').fill('98');
    await page.locator('#brBaud').selectOption('9600');
    await page.locator('#brInt').fill('5');
    await page.locator('#saveBridge').click();
    // Switching the bridge on reboots: the firmware creates the bridge only at boot.
    await expect(page.locator('#bridgeMsg')).toHaveText('Saved. Bumblebxx reboots to switch the bridge on or off.');
    expect(dev.lastBody('/api/bridge')).toEqual({ enabled: true, source: 'flex', model: 'generic', address: 0x98, baud: 9600, intervalS: 5 });
    expect(dev.callsTo('/api/bridge', 'GET')).toHaveLength(1);
  });

  test('saves without reboot while on/off stays the same, reboots when switched off', async ({ app, dev }) => {
    const { page } = app;
    dev.bridge.enabled = true;
    await openTab(page, 'connect');
    await expect(page.locator('#brEn')).toBeChecked();
    await page.locator('#brInt').fill('7');
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('Saved');
    expect(dev.lastBody('/api/bridge').intervalS).toBe(7);
    await page.locator('#brEn').uncheck();
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('Saved. Bumblebxx reboots to switch the bridge on or off.');
    expect(dev.bridge.enabled).toBe(false);
  });

  test('shows what the bridge sends while it runs', async ({ app, dev }) => {
    Object.assign(dev.bridge, { enabled: true, running: true, reason: '', interface: 'simulated PA', hasFrequency: true, frequencyHz: 14074000, mode: 'USB', framesSent: 12, pollsAnswered: 3 });
    await openTab(app.page, 'connect');
    await expect(app.page.locator('#bridgeState')).toHaveText('running');
    await expect(app.page.locator('#bridgeInfo')).toContainText('14.074000 MHz USB');
    await expect(app.page.locator('#bridgeInfo')).toContainText('simulated PA');
  });

  test('explains why it does not run with the CI-V source', async ({ app, dev }) => {
    dev.useSource('civ');
    Object.assign(dev.bridge, { enabled: true, reason: 'not available while the CI-V source is on' });
    await openTab(app.page, 'connect');
    await expect(app.page.locator('#bridgeState')).toHaveText('waiting');
    await expect(app.page.locator('#bridgeInfo')).toContainText('not available while the CI-V source is on');
  });

  test('refuses an invalid address and shows device errors', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#brAddr')).toHaveValue('94');
    await page.locator('#brAddr').fill('zz');
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('CI-V address must be 01-EF (hex)');
    expect(dev.callsTo('/api/bridge', 'POST')).toHaveLength(0);
    await page.locator('#brAddr').fill('94');
    await page.locator('#brInt').fill('99');
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('Repeat interval must be 1-60 s');
  });
});
