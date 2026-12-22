// Contest logger (N1MM Logger+, DXLog.net, OpsLog RadioInfo over UDP) as the active source: switching on the Connect
// page, the UDP port and the two station slots, stations heard, the status view, and rules with Run/S&P and role.
const { test, expect, openTab, ruleRows, hintOf, withDevice, fw, tickSources, sourceBox } = require('./fixtures');

const loggerDevice = withDevice(dev => { dev.useSource('logger'); dev.rules = []; });
const bit = name => 1 << fw.channels.logger.find(c => c.name === name).bit;
const loggerRule = o => ({ minHz: 14000000, maxHz: 14350000, url: 'http://10.0.0.9/a', offUrl: '', sliceMask: bit('1-TX'), rxAnt: '', txAnt: '', run: '', role: '', ...o });

test.describe('switching to the logger', () => {
  test('shows the logger fields only for the logger source', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#logForm')).toBeHidden();
    await tickSources(page, 'logger');
    await expect(page.locator('#logForm')).toBeVisible();
    await expect(page.locator('#flexForm')).toBeHidden();
    await expect(page.locator('#logPort')).toHaveValue('12060');
    await expect(page.locator('#logSt1')).toHaveValue('');
    // Stations heard are only listed while the logger is the active source.
    await expect(page.locator('#logHeard')).toBeHidden();
  });

  test('switching reboots, keeps the rules and the page shows the logger channels', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await tickSources(page, 'logger');
    await page.locator('#logPort').fill('12061');
    await page.locator('#logSt1').fill('  CONTEST-PC1 ');
    page.once('dialog', d => d.accept());
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved. Bumblebxx reboots to switch the sources.');
    expect(dev.lastBody('/api/connection')).toMatchObject({ sources: { flex: false, logger: true }, logger: { port: 12061, stations: ['CONTEST-PC1', ''] } });
    expect(dev.rules).toHaveLength(2);
    dev.push();
    await expect(page.locator('#srcTag')).toHaveText('LOG');
    await openTab(page, 'rules');
    await expect(ruleRows(page)).toHaveCount(2);
    await page.locator('#newSrc').selectOption('logger');
    await page.locator('#add').click();
    await expect(ruleRows(page).nth(2).locator('.sls label')).toHaveText(fw.channels.logger.map(c => c.name));
  });
});

test.describe('logger source', () => {
  test.use(loggerDevice);

  test('status lists both station slots and the station not followed', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#stCard')).toBeVisible();
    const rows = page.locator('#stList tr');
    await expect(rows).toHaveCount(3);
    await expect(rows.nth(0)).toContainText('Station 1');
    await expect(rows.nth(0)).toContainText('CONTEST-PC1  192.168.1.21  N1MM  heard 2 s ago  R1, R2 (TX)');
    await expect(rows.nth(1)).toContainText('STN2  192.168.1.22  DXLog  heard 5 s ago  R1 (TX)');
    await expect(rows.nth(2)).toContainText('Not followed');
    await expect(rows.nth(2)).toContainText('STN3');
  });

  test('a free slot says it takes the next station', async ({ app, dev }) => {
    const { page } = app;
    dev.radio.stations = [
      { slot: 1, id: 'CONTEST-PC1', ip: '192.168.1.21', app: 'N1MM', ageS: 75, activeRadio: 1, radios: [75, null], refused: false },
      { slot: 2, id: '', ip: '', app: '', ageS: null, activeRadio: 0, radios: [null, null], refused: false },
    ];
    dev.push();
    const rows = page.locator('#stList tr');
    await expect(rows).toHaveCount(2);
    await expect(rows.nth(0)).toContainText('heard 1 min ago');
    await expect(rows.nth(1)).toContainText('free (takes the next station)');
    await expect(rows.nth(1)).toContainText('not heard yet');
  });

  test('radio cards show channel, antenna number, Run/S&P and role', async ({ app }) => {
    const { page } = app;
    const cards = page.locator('#slices .sl');
    await expect(cards).toHaveCount(5);  // radio 2 of station 2 is closed
    await expect(cards.first()).toContainText('Radio 1-R1');
    await expect(cards.first()).toContainText('Run');
    await expect(page.locator('#slices')).toContainText('Radio 2-TX');
    await expect(page.locator('#slices')).toContainText('S&P M');
    await expect(page.locator('#slices')).not.toContainText('Radio 2-R2');
  });

  test('a station heard is taken into a slot with the arrow buttons', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(sourceBox(page, 'logger')).toBeChecked();
    await expect(page.locator('#logHeard')).toBeVisible();
    const third = page.locator('#logStations tr').nth(2);
    await third.locator('button', { hasText: '2' }).click();
    await expect(page.locator('#logSt2')).toHaveValue('STN3');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Saved');
    expect(dev.lastBody('/api/connection').logger).toEqual({ port: 12060, stations: ['', 'STN3'] });
  });

  test('an invalid port is refused by the device', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#logPort').fill('70000');
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Logger port must be 1-65535');
    await expect(page.locator('#connMsg')).toHaveClass(/err/);
  });

  test('a station id that is too long is refused', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await page.locator('#logSt1').evaluate(e => { e.removeAttribute('maxlength'); });
    await page.locator('#logSt1').fill('X'.repeat(32));
    await page.locator('#saveConn').click();
    await expect(page.locator('#connMsg')).toHaveText('Station 1: at most 31 printable characters');
  });

  test('rules have a Run / role column, antennas 0-63 and save both conditions', async ({ app, dev }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await expect(page.locator('#rulesCard')).toHaveClass(/tags/);
    await page.locator('#add').click();
    const row = ruleRows(page).nth(0);
    await row.locator('input.num').nth(0).fill('14.0');
    await row.locator('input.num').nth(1).fill('14.35');
    await row.locator('td.wu input').nth(0).fill('http://10.0.0.9/a');
    await row.locator('.sls input').nth(2).check();  // a new rule starts on the first channel (1-R1)
    await expect(row.locator('td.fq.wa select').first().locator('option')).toHaveCount(65);
    await row.locator('td.fq.wa select').first().selectOption('3');
    const tags = row.locator('td.tg select');
    await tags.nth(0).selectOption('sp');
    await tags.nth(1).selectOption('R+');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules').rules).toEqual([
      loggerRule({ sliceMask: bit('1-R1') | bit('1-TX'), rxAnt: '3', txAnt: '3', run: 'sp', role: 'R+' }),
    ]);
  });

  test('ranges may overlap when Run/S&P or roles exclude each other', async ({ app, dev }) => {
    const { page } = app;
    dev.rules = [loggerRule({ run: 'run' }), loggerRule({ url: 'http://10.0.0.9/b', run: 'sp' })];
    await openTab(page, 'rules');
    await page.reload();
    await openTab(page, 'rules');
    await expect(ruleRows(page)).toHaveCount(2);
    await expect(ruleRows(page).nth(0).locator('td.tg select').nth(0)).toHaveValue('run');
    await expect(hintOf(page, 0)).not.toContainText('overlaps');
    // Same Run condition: the ranges collide on radio 1-TX.
    await ruleRows(page).nth(1).locator('td.tg select').nth(0).selectOption('run');
    await expect(hintOf(page, 0)).toContainText('overlaps #2 on Radio 1-TX');
    // Two different roles exclude each other again.
    await ruleRows(page).nth(0).locator('td.tg select').nth(1).selectOption('R');
    await ruleRows(page).nth(1).locator('td.tg select').nth(1).selectOption('M');
    await expect(hintOf(page, 0)).not.toContainText('overlaps');
    // One role empty ("any role") overlaps every role.
    await ruleRows(page).nth(1).locator('td.tg select').nth(1).selectOption('');
    await expect(hintOf(page, 0)).toContainText('overlaps #2');
  });
});

test.describe('other sources', () => {
  test('hide the Run / role column and the station status', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#stCard')).toBeHidden();
    await openTab(page, 'rules');
    await expect(page.locator('#rulesCard')).not.toHaveClass(/tags/);
    await expect(ruleRows(page).first().locator('td.tg')).toBeHidden();
  });
});
