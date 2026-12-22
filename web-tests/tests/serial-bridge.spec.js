// Serial bridge card on the Connect page (GET/POST /api/serial-bridge): emulated Kenwood/Elecraft/Yaesu rig over
// serial CAT, next to the CI-V bridge; blocked while serial CAT is the source.
const { test, expect, openTab, withDevice, fw } = require('./fixtures');

const modelOf = key => fw.catModels.find(m => m.key === key);
const bauds = page => page.locator('#sbBaud option').evaluateAll(list => list.map(o => Number(o.value)));

test('loads the firmware defaults (FTDX10, 9600, 8N2) and the OM4000A hint', async ({ app }) => {
  const { page } = app;
  await openTab(page, 'connect');
  await expect(page.locator('#sbEn')).not.toBeChecked();
  await expect(page.locator('#sbModel')).toHaveValue('ftdx10');
  await expect(page.locator('#sbBaud')).toHaveValue('9600');
  await expect(page.locator('#sbStop')).toHaveValue('2');
  await expect(page.locator('#sbInt')).toHaveValue('1');
  await expect(page.locator('#sbState')).toHaveText('off');
  await expect(page.locator('#sbHint')).toContainText(modelOf('ftdx10').handshakeMenu);
  await expect(page.locator('#sbHint')).toContainText('same TRX, baud rate and stop bits');
  await expect(page.locator('#sbHint')).toContainText('CI-V cable disables its RS-232 port');
  await expect(page.locator('#sbModel option')).toHaveText(fw.catModels.map(m => m.name));
  await expect(page.locator('#sbInfo')).toContainText('Messages sent');
});

test('a model limits the baud rates and presets the data format; Kenwood hint without stop bits', async ({ app }) => {
  const { page } = app;
  await openTab(page, 'connect');
  await expect(page.locator('#sbModel')).toHaveValue('ftdx10');
  await page.locator('#sbModel').selectOption('ts590sg');
  expect(await bauds(page)).toEqual([4800, 9600, 19200, 38400, 57600, 115200]);
  await expect(page.locator('#sbStop')).toHaveValue(String(modelOf('ts590sg').stopBits));
  await expect(page.locator('#sbHint')).toContainText('same TRX and baud rate.');
  await page.locator('#sbBaud').selectOption('57600');
  await page.locator('#sbModel').selectOption('kx2');
  expect(await bauds(page)).toEqual([4800, 9600, 19200, 38400]);
  await expect(page.locator('#sbBaud')).toHaveValue('9600');
});

test('saves the serial bridge settings', async ({ app, dev }) => {
  const { page } = app;
  await openTab(page, 'connect');
  await expect(page.locator('#sbModel')).toHaveValue('ftdx10');
  await page.locator('#sbEn').check();
  await page.locator('#sbModel').selectOption('ft991');
  await page.locator('#sbBaud').selectOption('38400');
  await page.locator('#sbInt').fill('5');
  await page.locator('#saveSb').click();
  // Switching the bridge on reboots: the firmware creates the bridge only at boot.
  await expect(page.locator('#sbMsg')).toHaveText('Saved. Bumblebxx reboots to switch the bridge on or off.');
  expect(dev.lastBody('/api/serial-bridge')).toEqual({ enabled: true, source: 'flex', model: 'ft991', baud: 38400, stopBits: 2, intervalS: 5 });
  // Saved again while on: no reboot, the card reloads.
  await page.locator('#sbInt').fill('6');
  await page.locator('#saveSb').click();
  await expect(page.locator('#sbMsg')).toHaveText('Saved');
  await expect(page.locator('#sbState')).toHaveText('waiting');
});

test('shows device errors', async ({ app }) => {
  const { page } = app;
  await openTab(page, 'connect');
  await expect(page.locator('#sbModel')).toHaveValue('ftdx10');
  await page.locator('#sbInt').fill('0');
  await page.locator('#saveSb').click();
  await expect(page.locator('#sbMsg')).toHaveText('Repeat interval must be 1-60 s');
  await expect(page.locator('#sbMsg')).toHaveClass(/err/);
});

test('a loading error is displayed', async ({ app, dev }) => {
  dev.fail['/api/serial-bridge'] = 'boom';
  const { page } = app;
  await openTab(page, 'connect');
  await expect(page.locator('#sbMsg')).toContainText('Loading serial bridge failed');
});

test.describe('running', () => {
  test.use(withDevice(dev => Object.assign(dev.serialBridge, {
    enabled: true, running: true, reason: '', interface: 'UART1', hasFrequency: true, frequencyHz: 14074000, mode: 'DATA-U',
    messagesSent: 12, pollsAnswered: 3,
  })));

  test('shows what the bridge sends', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'connect');
    await expect(page.locator('#sbState')).toHaveText('running');
    await expect(page.locator('#sbInfo')).toContainText('UART1');
    await expect(page.locator('#sbInfo')).toContainText('14.074000 MHz DATA-U');
    await expect(page.locator('#sbInfo')).toContainText('12');
  });
});

test.describe('serial CAT source', () => {
  test.use(withDevice(dev => { dev.useSource('serial'); dev.rules = []; }));

  test('explains why the serial bridge does not run', async ({ app, dev }) => {
    const { page } = app;
    dev.serialBridge.enabled = true;  // switched on before the reboot
    await openTab(page, 'connect');
    await expect(page.locator('#sbModel')).toHaveValue('ftdx10');
    await expect(page.locator('#sbEn')).toBeChecked();
    await page.locator('#saveSb').click();
    await expect(page.locator('#sbMsg')).toHaveText('Saved');
    expect(dev.serialBridge.reason).toBe('not available while the serial CAT source is on');
    await expect(page.locator('#sbInfo')).toContainText('not available while the serial CAT source is on');
  });
});
