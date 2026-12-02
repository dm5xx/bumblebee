const { test, expect, openTab, withDevice, ruleRows, phRows, fw } = require('./fixtures');
const { RELAY } = require('../mock/device');

const ph = (page, i) => {
  const row = phRows(page).nth(i);
  return { row, name: row.locator('input').nth(0), value: row.locator('input').nth(1), del: row.locator('button.d') };
};
const phHint = page => page.locator('#phs tr.hintrow:not([hidden]) .hint');

test.beforeEach(async ({ app }) => {
  await openTab(app.page, 'rules');
  await expect(app.page.locator('#phCount')).toHaveText(/\/ /);
});

test('lists the placeholders of the device', async ({ app }) => {
  const { page } = app;
  await expect(phRows(page)).toHaveCount(1);
  await expect(ph(page, 0).name).toHaveValue('relay');
  await expect(ph(page, 0).value).toHaveValue(RELAY);
  await expect(page.locator('#phCount')).toHaveText('1 / ' + fw.limits.maxPlaceholders);
});

test('name and value inputs are length limited by the device', async ({ app }) => {
  await expect(ph(app.page, 0).name).toHaveAttribute('maxlength', String(fw.limits.maxPlaceholderName));
  await expect(ph(app.page, 0).value).toHaveAttribute('maxlength', String(fw.limits.maxPlaceholderValue));
});

test.describe('no placeholders', () => {
  test.use(withDevice(dev => { dev.placeholders = []; dev.rules = []; }));
  test('shows a hint', async ({ app }) => {
    await expect(app.page.locator('#phs')).toContainText('No placeholders.');
    await expect(app.page.locator('#phCount')).toHaveText('0 / ' + fw.limits.maxPlaceholders);
  });
});

test.describe('limit', () => {
  test.use(withDevice(dev => { dev.limits.maxPlaceholders = 1; }));
  test('Add is disabled at the maximum', async ({ app }) => {
    await expect(app.page.locator('#addPh')).toBeDisabled();
    await expect(app.page.locator('#phCount')).toHaveText('1 / 1');
  });
});

test.describe('adding', () => {
  test('a new placeholder gets focus and blocks saving until complete', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await expect(phRows(page)).toHaveCount(2);
    await expect(ph(page, 1).name).toBeFocused();
    await expect(phHint(page)).toContainText('enter a name');
    await expect(phHint(page)).toContainText('enter a value');
    await expect(page.locator('#save')).toBeDisabled();
    await expect(page.locator('#rulesMsg')).toHaveText('1 placeholder has errors. Fix them to save.');
    await expect(page.locator('#phCount')).toHaveText('2 / ' + fw.limits.maxPlaceholders);
  });

  test('a valid placeholder enables saving', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill('relay2');
    await ph(page, 1).value.fill('http://10.0.0.9');
    await expect(phHint(page)).toHaveCount(0);
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('name allows only letters, digits, _ and -', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill('a b');
    await ph(page, 1).value.fill('x');
    await expect(phHint(page)).toContainText('name may only contain letters, digits, _ and -');
  });

  test('duplicate names are rejected case-insensitively', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill('RELAY');
    await ph(page, 1).value.fill('x');
    await expect(phHint(page)).toContainText('[RELAY] exists twice');
    await expect(page.locator('#save')).toBeDisabled();
  });

  test('values must not contain spaces or brackets', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill('x');
    await ph(page, 1).value.fill('a b');
    await expect(phHint(page)).toContainText('value must not contain spaces or brackets');
    await ph(page, 1).value.fill('a[b');
    await expect(phHint(page)).toContainText('value must not contain spaces or brackets');
  });

  test('placeholders can be used in rule URLs right away', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill('sw');
    await ph(page, 1).value.fill('http://10.0.0.9');
    const url = ruleRows(page).nth(1).locator('td.wu input').nth(1);
    await url.fill('[SW]/off');
    await expect(url).toHaveAttribute('title', 'http://10.0.0.9/off');
  });
});

test.describe('deleting', () => {
  test('a placeholder used by rules cannot be deleted', async ({ app }) => {
    const del = ph(app.page, 0).del;
    await expect(del).toBeDisabled();
    await expect(del).toHaveAttribute('title', 'Used by rule #1');
  });

  test('an unused placeholder can be deleted', async ({ app }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill('tmp');
    await ph(page, 1).value.fill('http://x');
    await expect(ph(page, 1).del).toBeEnabled();
    await expect(ph(page, 1).del).toHaveAttribute('title', 'Delete placeholder');
    await ph(page, 1).del.click();
    await expect(phRows(page)).toHaveCount(1);
    await expect(page.locator('#phCount')).toHaveText('1 / ' + fw.limits.maxPlaceholders);
  });

  test('a placeholder becomes deletable once no rule uses it', async ({ app }) => {
    const { page } = app;
    const r1 = ruleRows(page).nth(0);
    await r1.locator('td.wu input').nth(0).fill('http://10.0.0.5/on');
    await r1.locator('td.wu input').nth(1).fill('');
    await expect(ph(page, 0).del).toBeEnabled();
  });
});

test.describe('renaming', () => {
  test('rewrites the references in all rules', async ({ app }) => {
    const { page } = app;
    await ph(page, 0).name.fill('switch');
    await ph(page, 0).name.blur();
    const r1 = ruleRows(page).nth(0);
    await expect(r1.locator('td.wu input').nth(0)).toHaveValue('[switch]/set1/0/1');
    await expect(r1.locator('td.wu input').nth(1)).toHaveValue('[switch]/set1/0/0');
    await expect(r1.locator('td.wu input').nth(0)).toHaveAttribute('title', RELAY + '/set1/0/1');
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('changing only the case keeps the URLs', async ({ app }) => {
    const { page } = app;
    await ph(page, 0).name.fill('RELAY');
    await ph(page, 0).name.blur();
    await expect(ruleRows(page).nth(0).locator('td.wu input').nth(0)).toHaveValue('[relay]/set1/0/1');
  });

  test('an invalid new name does not touch the rules', async ({ app }) => {
    const { page } = app;
    await ph(page, 0).name.fill('bad name');
    await ph(page, 0).name.blur();
    await expect(ruleRows(page).nth(0).locator('td.wu input').nth(0)).toHaveValue('[relay]/set1/0/1');
    await expect(phHint(page)).toContainText('name may only contain');
  });
});

test.describe('saving', () => {
  test('placeholders are saved together with the rules (trimmed)', async ({ app, dev }) => {
    const { page } = app;
    await page.locator('#addPh').click();
    await ph(page, 1).name.fill(' sw ');
    await ph(page, 1).value.fill(' http://10.0.0.9 ');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules').placeholders).toEqual([
      { name: 'relay', value: RELAY },
      { name: 'sw', value: 'http://10.0.0.9' },
    ]);
    await expect(phRows(page)).toHaveCount(2);
  });
});
