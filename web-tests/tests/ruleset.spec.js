// Ruleset = rules + placeholders of the editor, saved as a file on the PC and loaded back into the editor
// (applied to the device only with "Save rules").

const fs = require('fs');
const { test, expect, openTab, ruleRows, hintOf, withDevice, fw } = require('./fixtures');
const { RELAY } = require('../mock/device');

const RULES = [
  { minHz: 21000000, maxHz: 21450000, url: '[pa]/band/15', offUrl: '', sliceMask: 2, rxAnt: 'ANT2', txAnt: 'ANT1' },
  { minHz: 3500000, maxHz: 3800000, url: 'http://10.0.0.9/80m', offUrl: 'http://10.0.0.9/off', sliceMask: 1, rxAnt: '', txAnt: '' },
];
const PLACEHOLDERS = [{ name: 'pa', value: 'http://10.0.0.7' }];
const ruleset = (extra = {}) => ({ format: 'bumblebxx-ruleset', version: 1, source: 'flex', placeholders: PLACEHOLDERS, rules: RULES, ...extra });
const file = (data, name = 'my.json') =>
  ({ name, mimeType: 'application/json', buffer: Buffer.from(typeof data === 'string' ? data : JSON.stringify(data)) });

async function load(page, data, answer = true, name) {
  page.once('dialog', d => (answer ? d.accept() : d.dismiss()));
  await page.locator('#rsFile').setInputFiles(file(data, name));
}

async function save(page) {
  const download = page.waitForEvent('download');
  await page.locator('#rsSave').click();
  const d = await download;
  return { name: d.suggestedFilename(), data: JSON.parse(fs.readFileSync(await d.path(), 'utf8')) };
}

const urlInput = (page, i) => ruleRows(page).nth(i).locator('td.wu input').first();
const sliceBox = (page, i, s) => ruleRows(page).nth(i).locator('.sls input').nth(s);

test.beforeEach(async ({ app }) => {
  await openTab(app.page, 'rules');
  await expect(ruleRows(app.page)).toHaveCount(2);
});

test.describe('save ruleset', () => {
  test('downloads rules and placeholders as on the device', async ({ app }) => {
    const { page, dev } = app;
    const { name, data } = await save(page);
    expect(name).toMatch(/^bumblebxx-ruleset-flex-\d{4}-\d{2}-\d{2}-\d{6}\.json$/);
    expect(data).toMatchObject({ format: 'bumblebxx-ruleset', version: 2, sources: ['flex'], placeholders: dev.placeholders, rules: dev.rules });
    expect(Date.parse(data.savedAt)).not.toBeNaN();
    await expect(page.locator('#rulesMsg')).toHaveText(`Ruleset exported: ${name}`);
    expect(dev.callsTo('/api/rules', 'POST')).toHaveLength(0);
  });

  test('takes unsaved editor changes and says they are not on the device', async ({ app }) => {
    const { page } = app;
    await urlInput(page, 1).fill('http://10.0.0.5/new');
    const { name, data } = await save(page);
    expect(data.rules[1].url).toBe('http://10.0.0.5/new');
    await expect(page.locator('#rulesMsg')).toHaveText(`Ruleset exported: ${name} (not yet saved on the device)`);
  });

  test('is refused while the editor has errors', async ({ app }) => {
    const { page } = app;
    await ruleRows(page).nth(0).locator('input.num').nth(0).fill('abc');
    let downloaded = false;
    page.on('download', () => { downloaded = true; });
    await page.locator('#rsSave').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Fix the marked errors before exporting the ruleset.');
    await expect(page.locator('#rulesMsg')).toHaveClass(/err/);
    expect(downloaded).toBe(false);
  });
});

test.describe('load ruleset', () => {
  test('replaces the editor content and applies it only with Save rules', async ({ app }) => {
    const { page, dev } = app;
    let question = '';
    page.once('dialog', d => { question = d.message(); d.accept(); });
    await page.locator('#rsFile').setInputFiles(file(ruleset(), 'band.json'));
    await expect(ruleRows(page)).toHaveCount(2);
    expect(question).toBe('Replace the 2 rules and 1 placeholders in the editor with 2 rules and 1 placeholders from band.json?\n' +
      'Press Save rules afterwards to apply them.');
    await expect(urlInput(page, 0)).toHaveValue('[pa]/band/15');
    await expect(sliceBox(page, 0, 0)).not.toBeChecked();
    await expect(sliceBox(page, 0, 1)).toBeChecked();
    await expect(ruleRows(page).nth(0).locator('select.rxs')).toHaveValue('ANT2');
    await expect(page.locator('#phs tr:has(input) input').first()).toHaveValue('pa');
    await expect(page.locator('#rulesMsg')).toHaveText('Ruleset band.json loaded into the editor. Check it and press Save rules to apply.');
    expect(dev.callsTo('/api/rules', 'POST')).toHaveLength(0);

    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules')).toEqual({ placeholders: PLACEHOLDERS, rules: RULES.map(r => ({ ...r, run: '', role: '' })) });
  });

  test('round trip: a saved ruleset loads back unchanged', async ({ app }) => {
    const { page, dev } = app;
    const { data } = await save(page);
    await page.locator('#clear').click();
    await expect(ruleRows(page)).toHaveCount(0);
    await load(page, data);
    await expect(ruleRows(page)).toHaveCount(2);
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules')).toEqual({ placeholders: [{ name: 'relay', value: RELAY }], rules: data.rules });
  });

  test('cancelled confirmation keeps the editor', async ({ app }) => {
    const { page, dev } = app;
    await load(page, ruleset(), false);
    await expect(urlInput(page, 0)).toHaveValue(dev.rules[0].url);
    await expect(page.locator('#rulesMsg')).toHaveText('');
  });

  test('a version 1 ruleset of a source that is off loads complete and its rules rest', async ({ app }) => {
    const { page, dev } = app;
    let question = '';
    page.once('dialog', d => { question = d.message(); d.accept(); });
    const rules = RULES.map(r => ({ ...r, sliceMask: 1 << fw.channels.civ[1].bit }));
    await page.locator('#rsFile').setInputFiles(file(ruleset({ source: 'civ', rules })));
    await expect(urlInput(page, 0)).toHaveValue('[pa]/band/15');
    expect(question).toContain('Rules for a source that is off (Icom CI-V) rest until it is switched on.');
    for (const i of [0, 1]) {
      await expect(ruleRows(page).nth(i)).toHaveClass(/rest/);
      await expect(sliceBox(page, i, 1)).toBeChecked();
      await expect(hintOf(page, i)).toContainText('Icom CI-V is off: this rule rests');
    }
    await expect(page.locator('#rulesMsg')).toHaveText('Ruleset my.json loaded into the editor. Check it and press Save rules to apply. Rules for Icom CI-V rest: the source is off.');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules').rules.map(r => r.sliceMask)).toEqual(rules.map(r => r.sliceMask));
  });

  test('slice bits of a second source are dropped', async ({ app }) => {
    const { page } = app;
    await load(page, ruleset({ rules: [{ ...RULES[1], sliceMask: 1 | (1 << 4) }] }));
    await expect(ruleRows(page)).toHaveCount(1);
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(app.dev.lastBody('/api/rules').rules[0].sliceMask).toBe(1);
  });

  const broken = [
    ['not JSON', '{oops', 'not a JSON file'],
    ['another file', { rules: [] }, 'not a Bumblebxx ruleset file'],
    ['a backup', { source: 'flex', rules: RULES, placeholders: PLACEHOLDERS }, 'not a Bumblebxx ruleset file'],
    ['a broken rule', ruleset({ rules: [{ minHz: '1', maxHz: 2 }] }), 'broken rule entry'],
    ['a broken placeholder', ruleset({ placeholders: [{ name: 'x' }] }), 'broken placeholder entry'],
  ];
  for (const [what, data, error] of broken) {
    test(`refuses ${what}`, async ({ app }) => {
      const { page, dev } = app;
      await page.locator('#rsFile').setInputFiles(file(data));
      await expect(page.locator('#rulesMsg')).toHaveText('Loading ruleset failed: ' + error);
      await expect(page.locator('#rulesMsg')).toHaveClass(/err/);
      await expect(urlInput(page, 0)).toHaveValue(dev.rules[0].url);
    });
  }

  test('refuses more rules or placeholders than the device allows', async ({ app }) => {
    const { page } = app;
    const rules = Array.from({ length: 33 }, () => RULES[1]);
    await page.locator('#rsFile').setInputFiles(file(ruleset({ rules })));
    await expect(page.locator('#rulesMsg')).toHaveText(/^Loading ruleset failed: 33 rules, at most \d+ allowed$/);
    const placeholders = Array.from({ length: 21 }, (_, i) => ({ name: 'p' + i, value: 'http://x' }));
    await page.locator('#rsFile').setInputFiles(file(ruleset({ placeholders }), 'p.json'));
    await expect(page.locator('#rulesMsg')).toHaveText(/^Loading ruleset failed: 21 placeholders, at most \d+ allowed$/);
  });
});

test.describe('CI-V source', () => {
  test.use(withDevice(dev => { dev.useSource('civ'); dev.rules.forEach(r => { r.sliceMask = 1 << fw.channels.civ[0].bit; r.rxAnt = ''; }); }));

  test('names the sources of its rules; a Flex ruleset loads and rests', async ({ app }) => {
    const { page } = app;
    const { name, data } = await save(page);
    expect(name).toMatch(/^bumblebxx-ruleset-civ-/);
    expect(data.sources).toEqual(['civ']);
    await load(page, ruleset());
    await expect(ruleRows(page).nth(0)).toHaveClass(/rest/);
    await expect(sliceBox(page, 0, 1)).toBeChecked();
    await expect(hintOf(page, 0)).toHaveText('FlexRadio is off: this rule rests');
  });
});
