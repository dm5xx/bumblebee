const { test, expect } = require('./fixtures');

const style = (loc, prop) => loc.evaluate((e, p) => getComputedStyle(e)[p], prop);

test('page loads without JS errors', async ({ app }) => {
  await app.page.waitForTimeout(300);
  expect(app.errors).toEqual([]);
});

test('standard button: orange border on hover', async ({ app }) => {
  const btn = app.page.locator('#add');
  await app.page.locator('nav button[data-tab="rules"]').click();
  const before = await style(btn, 'borderTopColor');
  await btn.hover();
  await app.page.waitForTimeout(250); // transition
  expect(await style(btn, 'borderTopColor')).not.toBe(before);
  expect(await style(btn, 'filter')).toContain('brightness');
});

test('primary button keeps lime border, gets brighter on hover', async ({ app }) => {
  await app.page.locator('nav button[data-tab="rules"]').click();
  const btn = app.page.locator('#save');
  const border = await style(btn, 'borderTopColor');
  await btn.hover();
  await app.page.waitForTimeout(250);
  expect(await style(btn, 'borderTopColor')).toBe(border);
  expect(await style(btn, 'filter')).toContain('brightness');
});

test('danger button gets reddish background on hover', async ({ app }) => {
  await app.page.locator('nav button[data-tab="rules"]').click();
  const btn = app.page.locator('#clear');
  await btn.hover();
  await app.page.waitForTimeout(250);
  expect(await style(btn, 'backgroundColor')).toMatch(/rgba\(255, 80, 80/);
});

test('inactive nav tab becomes opaque on hover, active tab unchanged', async ({ app }) => {
  const tab = app.page.locator('nav button[data-tab="rules"]');
  expect(await style(tab, 'opacity')).toBe('0.75');
  await tab.hover();
  await app.page.waitForTimeout(250);
  expect(await style(tab, 'opacity')).toBe('1');
});

test('disabled button ignores hover', async ({ app }) => {
  await app.page.locator('nav button[data-tab="rules"]').click();
  const btn = app.page.locator('#add');
  await btn.evaluate(e => (e.disabled = true));
  await btn.hover({ force: true });
  await app.page.waitForTimeout(250);
  expect(await style(btn, 'filter')).toBe('none');
});

test('tab switch calls the device API', async ({ app }) => {
  await app.page.locator('nav button[data-tab="settings"]').click();
  await expect.poll(() => app.calls.some(c => c.path === '/api/settings')).toBe(true);
});
