// Several sources at once (Flex, TCI, logger, ...): switching each on and off, the status view, rules per source and
// the source of a bridge.
const { test, expect, openTab, ruleRows, hintOf, withDevice, tickSources, sourceBox, sourceLink, sourceInfo, fw } = require('./fixtures');

const bit = (source, i = 0) => 1 << fw.channels[source][i].bit;
const rule = (source, extra = {}) => ({ minHz: 14000000, maxHz: 14350000, url: 'http://10.0.0.9/' + source, offUrl: '', sliceMask: bit(source), rxAnt: '', txAnt: '', run: '', role: '', ...extra });
const several = withDevice(dev => {
  dev.useSources(['flex', 'logger', 'tci']);
  dev.rules = [rule('flex'), rule('logger'), rule('tci')];
});

test.describe('switching sources', () => {
  test('a source is switched on next to the running one', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(sourceBox(page, 'flex')).toBeChecked();
    await expect(page.locator('#tciForm')).toBeHidden();
    await sourceBox(page, 'tci').check();
    await expect(page.locator('#tciForm')).toBeVisible();
    await expect(page.locator('#flexForm')).toBeVisible();
    await expect(page.locator('#tciPort')).toHaveValue('50001');
    await expect(page.locator('#tciForm')).toContainText('127.0.0.1');
    await page.locator('#tciHost').fill(' 192.168.1.60 ');
    let text = '';
    page.once('dialog', d => { text = d.message(); d.accept(); });
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved. Bumblebxx reboots to switch the sources.');
    expect(text).toBe('Switch on: TCI.\nBumblebxx reboots.');
    expect(dev.lastBody('/api/connection')).toMatchObject({
      sources: { flex: true, civ: false, serial: false, logger: false, tci: true }, tci: { host: '192.168.1.60', port: 50001 },
    });
    dev.push();
    await expect(page.locator('#srcTag')).toHaveText('MULTI');
    await expect(sourceLink(page, 'tci')).toHaveText('connected');
  });

  test('all sources can be off: the page says so and offers no new rule', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(sourceBox(page, 'flex')).toBeChecked();
    await tickSources(page);
    page.once('dialog', d => d.accept());
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toContainText('reboots');
    dev.rules = [];
    dev.push();
    await expect(page.locator('#srcTag')).toHaveText('OFF');
    await expect(page.locator('#hdrLink')).toHaveText('no source on');
    await openTab(page, 'status');
    await expect(page.locator('#noSliceText')).toHaveText('No source is on: switch one on on the Connect page');
    await openTab(page, 'rules');
    await expect(page.locator('#rules')).toContainText('No source is on');
    await expect(page.locator('#add')).toBeDisabled();
    await expect(page.locator('#defaults')).toBeDisabled();
  });

  test('unsaved rule changes are mentioned before the reboot', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await page.locator('#add').click();
    await openTab(page, 'connect');
    await expect(sourceBox(page, 'flex')).toBeChecked();
    await sourceBox(page, 'logger').check();
    let text = '';
    page.once('dialog', d => { text = d.message(); d.dismiss(); });
    await page.locator('#saveConn').click();
    await expect.poll(() => text).toContain('Your unsaved rule changes are lost.');
  });
});

test.describe('several sources', () => {
  test.use(several);

  test('status groups the slices per source, each with its link', async ({ app, dev }) => {
    const { page } = app;
    const groups = page.locator('#slices .radio');
    await expect(groups).toHaveCount(3);
    await expect(groups.nth(0)).toContainText('FlexRadio');
    await expect(groups.nth(2).locator('.rh')).toContainText('TCI');
    await expect(groups.nth(2).locator('.sl').first()).toContainText('VFO 1-A');
    await expect(groups.nth(2).locator('.rxa').first()).toBeHidden();
    await expect(page.locator('#hdrLinks .b')).toHaveText(['FLEX', 'LOG', 'TCI']);
    await expect(page.locator('#actRule')).toContainText('TCI VFO 1-A:');
    dev.radios.tci.link = 'disconnected';
    dev.push();
    await expect(groups.nth(2).locator('.sl')).toHaveCount(0);
    await expect(groups.nth(2).locator('.rh')).toContainText('disconnected');
    await expect(groups.nth(0).locator('.sl')).toHaveCount(2);
    await expect(page.locator('#noSlice')).toBeHidden();
    await expect(page.locator('#hdrLinks .b').nth(2)).toHaveClass(/disconnected/);
  });

  test('PTT lights only on the slices of the source that transmits', async ({ app, dev }) => {
    dev.radios.tci.ptt = true;
    dev.push();
    await expect(app.page.locator('#slices .ptt.on')).toHaveCount(1);
    await expect(app.page.locator('[data-key="tci"] .ptt.on')).toHaveCount(1);
  });

  test('each rule offers the channels and conditions of its own source', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    const rows = ruleRows(page);
    await expect(rows).toHaveCount(3);
    await expect(page.locator('#thCh')).toHaveText('Channels');
    for (const [i, key] of ['flex', 'logger', 'tci'].entries()) await expect(rows.nth(i).locator('.sls label')).toHaveText(fw.channels[key].map(c => c.name));
    await expect(rows.nth(0).locator('td.an select')).toHaveCount(2);
    await expect(rows.nth(1).locator('td.an select')).toHaveCount(1);
    await expect(rows.nth(2).locator('td.an select')).toHaveCount(0);
    await expect(rows.nth(1).locator('td.tg select')).toHaveCount(2);
    await expect(rows.nth(0).locator('td.tg select')).toHaveCount(0);
    // The same band on three sources is no conflict.
    await expect(page.locator('#rulesMsg')).toHaveText('');
    await expect(page.locator('#rulesHelp')).toContainText('the last one wins');
  });

  test('a rule moves to another source: band and URL stay, channels start over', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await ruleRows(page).nth(0).locator('td.so select').selectOption('tci');
    await expect(ruleRows(page).nth(0).locator('.sls label')).toHaveText(fw.channels.tci.map(c => c.name));
    await expect(hintOf(page, 0)).toContainText('overlaps #3 on VFO 1-A');
    await ruleRows(page).nth(0).locator('.sls input').nth(0).uncheck();
    await ruleRows(page).nth(0).locator('.sls input').nth(2).check();
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules').rules[0]).toMatchObject({ url: 'http://10.0.0.9/flex', sliceMask: bit('tci', 2), minHz: 14000000 });
  });

  test('Default and Clear touch only the rules of the chosen source', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await page.locator('#newSrc').selectOption('tci');
    let text = '';
    page.once('dialog', d => { text = d.message(); d.accept(); });
    await page.locator('#defaults').click();
    await expect(ruleRows(page)).toHaveCount(2 + fw.bands.length);
    expect(text).toBe('Replace the 1 TCI rules with one rule per band?');
    await expect(page.locator('#newSrc')).toHaveValue('tci');
    await page.locator('#clear').click();
    await expect(ruleRows(page)).toHaveCount(2);
  });

  test('fired URLs name the source', async ({ app, dev }) => {
    const { page } = app;
    dev.fires.recent = [dev.makeFire({ slice: '1-A', source: 'tci', rule: 2 })];
    dev.fireSeq = 7;
    dev.push();
    await expect(page.locator('#fires')).toContainText('TCI VFO 1-A');
  });

  test('the ruleset file names all sources of its rules', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    const download = page.waitForEvent('download');
    await page.locator('#rsSave').click();
    expect((await download).suggestedFilename()).toMatch(/^bumblebxx-ruleset-flex-logger-tci-\d{4}/);
  });

  test('connection details are shown per source', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(sourceInfo(page, 'tci')).toHaveCount(6);
    await expect(sourceInfo(page, 'logger')).toHaveCount(3);
    await expect(sourceLink(page, 'civ')).toHaveText('off');
  });
});

test.describe('bridge source', () => {
  test.use(withDevice(dev => { dev.useSources(['flex', 'tci']); Object.assign(dev.bridge, { enabled: true, running: true, reason: '' }); }));

  test('the CI-V bridge follows TCI; the source on its own port is not offered', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#brSrc')).toHaveValue('flex');
    await expect(page.locator('#brSrc option')).toHaveText(['FlexRadio', 'Serial CAT (off)', 'Contest logger (off)', 'TCI']);
    await expect(page.locator('#sbSrc option')).toHaveText(['FlexRadio', 'Icom CI-V (off)', 'Contest logger (off)', 'TCI']);
    await page.locator('#brSrc').selectOption('tci');
    await page.locator('#saveBridge').click();
    await expect(page.locator('#bridgeMsg')).toHaveText('Saved');
    expect(dev.lastBody('/api/bridge')).toMatchObject({ enabled: true, source: 'tci' });
    expect(dev.bridge.source).toBe('tci');
  });

  test('a bridge whose source is off says so', async ({ app, dev }) => {
    dev.bridge.source = 'logger';
    await openTab(app.page, 'connect');
    await expect(app.page.locator('#brSrc')).toHaveValue('logger');
    await expect(app.page.locator('#bridgeInfo')).toContainText('nothing (the source Contest logger is off: switch it on above)');
  });
});
