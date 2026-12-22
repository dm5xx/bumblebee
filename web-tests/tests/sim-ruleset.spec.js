// Simulation ruleset (simulation firmware only, Settings > Simulation): one rule per band for all channels of the
// active source, URLs to the URL sink of tools/flexsim, loaded into the Rules editor; fires of these rules are
// logged in the browser console.

const { test, expect, openTab, ruleRows, withDevice, fw } = require('./fixtures');

const SINK = 'http://192.168.0.118:14990';
const bandCount = fw.bands.length;

async function generate(page, { answer = true } = {}) {
  page.once('dialog', d => (answer ? d.accept() : d.dismiss()));
  await page.locator('#simRules').click();
}

test.describe('normal firmware', () => {
  test('has neither the generator nor the console logging', async ({ app, page }) => {
    await openTab(app.page, 'settings');
    await expect(page.locator('#simRules')).toHaveCount(0);
    const html = await (await page.request.get('/')).text();
    expect(html).not.toContain('Bumblebxx simulation');
    expect(html).not.toContain('14990');
  });
});

test.describe('simulation firmware', () => {
  test.use({ simBuild: true });

  test.beforeEach(async ({ app }) => {
    await openTab(app.page, 'settings');
    await expect(app.page.locator('#simState')).toHaveText('off');
  });

  test('prefills the URL sink from the radio host and generates one rule per band for all slices', async ({ app }) => {
    const { page, dev } = app;
    await expect(page.locator('#simBase')).toHaveValue(SINK);
    let question = '';
    page.once('dialog', d => { question = d.message(); d.accept(); });
    await page.locator('#simRules').click();
    expect(question).toBe(`Replace the 2 rules and 1 placeholders in the editor with ${bandCount} band rules for all slices of FlexRadio and the placeholder [sim]?\n` +
      'Press Save rules afterwards to apply them.');
    await expect(page.locator('#tab-rules')).toBeVisible();
    await expect(ruleRows(page)).toHaveCount(bandCount);
    await expect(page.locator('#rulesMsg')).toHaveText(`Simulation ruleset with ${bandCount} rules loaded into the editor. Press Save rules to apply.`);
    expect(dev.callsTo('/api/rules', 'POST')).toHaveLength(0);

    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    const body = dev.lastBody('/api/rules');
    expect(body.placeholders).toEqual([{ name: 'sim', value: SINK }]);
    expect(body.rules).toEqual(fw.bands.map(b => ({
      minHz: b.minHz, maxHz: b.maxHz, url: `[sim]/${b.name}/on`, offUrl: `[sim]/${b.name}/off`, sliceMask: 0b1111, rxAnt: '', txAnt: '', run: '', role: '',
    })));
  });

  test('cancelled confirmation keeps the editor', async ({ app }) => {
    const { page, dev } = app;
    await generate(page, { answer: false });
    await openTab(page, 'rules');
    await expect(ruleRows(page)).toHaveCount(dev.rules.length);
  });

  test('refuses an invalid URL sink', async ({ app }) => {
    const { page } = app;
    for (const bad of ['', '192.168.0.1:14990', 'http://a b:1', 'http://[x]:1']) {
      await page.locator('#simBase').fill(bad);
      await page.locator('#simRules').click();
      await expect(page.locator('#simMsg')).toHaveText('Enter the URL sink as http://host:port, e.g. http://192.168.1.20:14990');
    }
    await openTab(page, 'rules');
    await expect(ruleRows(page)).toHaveCount(2);
  });

  // Regression: the prefill answered after the user had emptied the field and filled it again (flaky under load).
  test('a value typed while the prefill is loading stays as typed', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'status');
    let release;
    const held = new Promise(r => { release = r; });
    await page.route('**/api/connection', async route => { await held; await route.fallback(); });
    await page.locator('#simBase').evaluate(e => { e.value = ''; });
    const requested = page.waitForRequest('**/api/connection');
    await openTab(page, 'settings');
    await requested;  // the prefill is waiting for the radio host
    await page.locator('#simBase').fill('x');
    await page.locator('#simBase').fill('');
    const answered = page.waitForResponse('**/api/connection');
    release();
    await answered;
    await page.waitForTimeout(100);
    await expect(page.locator('#simBase')).toHaveValue('');
    await page.locator('#simRules').click();
    await expect(page.locator('#simMsg')).toHaveText('Enter the URL sink as http://host:port, e.g. http://192.168.1.20:14990');
  });

  test('a trailing slash is dropped', async ({ app }) => {
    const { page, dev } = app;
    await page.locator('#simBase').fill('http://10.1.2.3:14990/');
    await generate(page);
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules').placeholders).toEqual([{ name: 'sim', value: 'http://10.1.2.3:14990' }]);
  });

  test('logs new fires of simulation rules to the browser console, other fires not', async ({ app }) => {
    const { page, dev } = app;
    const logs = [];
    page.on('console', m => { if (m.text().startsWith('[Bumblebxx simulation]')) logs.push(m.text()); });
    await generate(page);
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');

    const fire = o => { dev.fires.recent.unshift(dev.makeFire(o)); dev.fireSeq++; dev.push(); };
    fire({ rule: 5, slice: 'B', url: `${SINK}/20m/on`, atUptimeS: 1001, ms: 12 });
    await expect.poll(() => logs).toEqual([`[Bumblebxx simulation] rule #6 ON fired by Slice B: ${SINK}/20m/on -> HTTP 200, 12 ms`]);
    fire({ rule: 0, url: 'http://10.0.0.5/40m', atUptimeS: 1002 });
    fire({ rule: 5, slice: 'B', off: true, url: `${SINK}/20m/off`, ok: false, code: 0, error: 'timeout', atUptimeS: 1003, ms: 3000 });
    await expect.poll(() => logs).toHaveLength(2);
    expect(logs[1]).toBe(`[Bumblebxx simulation] rule #6 OFF fired by Slice B: ${SINK}/20m/off -> failed: timeout, 3000 ms`);
  });

  test.describe('with fires before the page loaded', () => {
    test.use(withDevice(dev => {
      dev.placeholders = [{ name: 'sim', value: SINK }];
      dev.fires.recent = [dev.makeFire({ url: `${SINK}/40m/on`, atUptimeS: 900 })];
    }));

    test('does not log them and prefills the URL sink from [sim]', async ({ app }) => {
      const { page, dev } = app;
      const logs = [];
      page.on('console', m => { if (m.text().startsWith('[Bumblebxx simulation]')) logs.push(m.text()); });
      await expect(page.locator('#simBase')).toHaveValue(SINK);
      dev.fires.recent.unshift(dev.makeFire({ url: `${SINK}/15m/on`, atUptimeS: 1001 }));
      dev.fireSeq++;
      dev.push();
      await expect.poll(() => logs).toHaveLength(1);
      expect(logs[0]).toContain('/15m/on');
    });
  });

  test.describe('CI-V source', () => {
    test.use(withDevice(dev => { dev.useSource('civ', 'ic7610'); dev.rules = []; dev.connection.host = ''; }));

    test('uses Main and Sub and needs the URL sink typed in', async ({ app }) => {
      const { page, dev } = app;
      await expect(page.locator('#simBase')).toHaveValue('');
      await page.locator('#simBase').fill(SINK);
      let question = '';
      page.once('dialog', d => { question = d.message(); d.accept(); });
      await page.locator('#simRules').click();
      expect(question).toContain('band rules for all VFOs');
      await page.locator('#save').click();
      await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
      const masks = new Set(dev.lastBody('/api/rules').rules.map(r => r.sliceMask));
      expect([...masks]).toEqual([fw.channels.civ.reduce((m, c) => m | (1 << c.bit), 0)]);
    });
  });
});
