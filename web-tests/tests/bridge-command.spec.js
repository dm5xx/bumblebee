// URL command of the bridges (GET /api/bridge/set, no login on the device): example URL and manual send in the
// URL command card on the Connect page. Every running bridge (CI-V, serial) takes the value.

const { test, expect, openTab, withDevice, fw } = require('./fixtures');

const running = withDevice(dev => Object.assign(dev.bridge, { enabled: true, running: true, reason: '', interface: 'UART2' }));
const setCalls = dev => dev.callsTo('/api/bridge/set', 'GET');

test.beforeEach(async ({ app }) => {
  await openTab(app.page, 'connect');
  await expect(app.page.locator('#bridgeInfo')).toContainText('Messages sent');
});

test('shows an example URL that follows the inputs', async ({ app }) => {
  const { page } = app;
  const origin = new URL(page.url()).origin;
  await expect(page.locator('#brUrl')).toHaveText(origin + '/api/bridge/set?band=20m&mode=USB');
  await expect(page.locator('#brBand option')).toHaveCount(fw.bands.length + 1);
  await page.locator('#brBand').selectOption('40m');
  await expect(page.locator('#brUrl')).toHaveText(origin + '/api/bridge/set?band=40m');
  await page.locator('#brMode').fill('CW');
  await expect(page.locator('#brUrl')).toHaveText(origin + '/api/bridge/set?band=40m&mode=CW');
  await page.locator('#brMhz').fill('7,1');
  await expect(page.locator('#brUrl')).toHaveText(origin + '/api/bridge/set?mhz=7.1&mode=CW');
});

test('needs a band or a frequency', async ({ app }) => {
  const { page, dev } = app;
  await page.locator('#brMode').fill('USB');
  await page.locator('#brSend').click();
  await expect(page.locator('#brSendMsg')).toHaveText('Choose a band or enter a frequency');
  expect(setCalls(dev)).toHaveLength(0);
});

test('reports that the bridge is not running', async ({ app }) => {
  const { page } = app;
  await page.locator('#brBand').selectOption('20m');
  await page.locator('#brSend').click();
  await expect(page.locator('#brSendMsg')).toHaveText('no bridge running (CI-V: off, serial: off)');
  await expect(page.locator('#brSendMsg')).toHaveClass(/err/);
});

test.describe('bridge running', () => {
  test.use(running);

  test('sends a band with mode and shows the URL command as source', async ({ app }) => {
    const { page, dev } = app;
    await page.locator('#brBand').selectOption('20m');
    await page.locator('#brMode').fill('usb');
    await page.locator('#brSend').click();
    await expect(page.locator('#brSendMsg')).toHaveText('Sending 14.175000 MHz USB (20m centre) via CI-V');
    expect(setCalls(dev)[0].body).toEqual({ band: '20m', mode: 'usb' });
    await expect(page.locator('#bridgeInfo')).toContainText('14.175000 MHz USB (URL command)');
    for (const call of setCalls(dev)) for (const key of Object.keys(call.body)) expect(fw.request.bridgeSet).toContain(key);
  });

  test('a frequency wins over the band; the CI-V bridge maps FlexRadio mode names to the Icom mode', async ({ app }) => {
    const { page, dev } = app;
    await page.locator('#brBand').selectOption('20m');
    await page.locator('#brMhz').fill('21.074');
    await page.locator('#brMode').fill('DIGU');
    await page.locator('#brSend').click();
    await expect(page.locator('#brSendMsg')).toHaveText('Sending 21.074000 MHz DIGU via CI-V');
    expect(setCalls(dev)[0].body).toEqual({ mhz: '21.074', mode: 'DIGU' });
    await expect(page.locator('#bridgeInfo')).toContainText('21.074000 MHz USB (URL command)');
  });

  for (const [what, fill, error] of [
    ['an unknown mode', { band: '20m', mode: 'XYZ' }, 'unknown mode'],
    ['a bad frequency', { mhz: 'abc' }, 'mhz must be a frequency in MHz, e.g. 14.074'],
  ]) {
    test(`shows the device error for ${what}`, async ({ app }) => {
      const { page } = app;
      if (fill.band) await page.locator('#brBand').selectOption(fill.band);
      if (fill.mhz) await page.locator('#brMhz').fill(fill.mhz);
      if (fill.mode) await page.locator('#brMode').fill(fill.mode);
      await page.locator('#brSend').click();
      await expect(page.locator('#brSendMsg')).toHaveText(error);
    });
  }
});

test.describe('mock follows the firmware parser', () => {
  test('band centre, hz, mhz and errors', ({ dev }) => {
    dev.bridge.running = true;
    const set = q => dev.respond('/api/bridge/set', 'GET', q);
    expect(set({ band: '60M' }).json).toEqual({ ok: true, frequencyHz: 5359000, mode: '', band: '60m', bridges: ['civ'] });
    expect(set({ hz: '14074000', mode: 'cw' }).json).toEqual({ ok: true, frequencyHz: 14074000, mode: 'CW', band: '', bridges: ['civ'] });
    // Names only a serial CAT table knows are accepted (the CI-V bridge then sends no mode).
    expect(set({ hz: '14074000', mode: 'data-u' }).json.mode).toBe('DATA-U');
    expect(dev.bridge.mode).toBe('');
    // Every RTTY variant is one RTTY (core/BridgeCommand bridgeModeName).
    expect(set({ band: '20m', mode: 'fsk-r' }).json.mode).toBe('RTTY');
    expect(dev.bridge.mode).toBe('RTTY');
    expect(set({}).json.error).toBe('give band, hz or mhz');
    expect(set({ band: '20m', hz: '1' }).json.error).toBe('give only one of band, hz or mhz');
    expect(set({ hz: '0' }).json.error).toBe('hz must be a whole number of Hz, e.g. 14074000');
    expect(set({ band: '2m' }).json.error).toBe('unknown band');
    dev.bridge.running = false;
    expect(set({ band: '20m' })).toEqual({ status: 409, json: { ok: false, error: 'no bridge running (CI-V: off, serial: off)' } });
  });
});

test.describe('both bridges running', () => {
  test.use(withDevice(dev => {
    Object.assign(dev.bridge, { enabled: true, running: true, reason: '' });
    Object.assign(dev.serialBridge, { enabled: true, running: true, reason: '', model: 'ftdx10' });
  }));

  test('both take the URL command, each with its own mode name', async ({ app }) => {
    const { page, dev } = app;
    await page.locator('#brBand').selectOption('40m');
    await page.locator('#brMode').fill('DIGU');
    await page.locator('#brSend').click();
    await expect(page.locator('#brSendMsg')).toContainText('via CI-V and serial');
    await expect(page.locator('#bridgeInfo')).toContainText('MHz USB (URL command)');
    await expect(page.locator('#sbInfo')).toContainText('MHz DATA-U (URL command)');
    expect(dev.serialBridge.mode).toBe(fw.catModeName('ftdx10', 'DIGU'));
  });

  test('only the serial bridge runs: it alone takes the command', ({ dev }) => {
    Object.assign(dev.bridge, { running: false, reason: 'not available while the CI-V source is on' });
    const r = dev.respond('/api/bridge/set', 'GET', { band: '20m', mode: 'CW' });
    expect(r.json.bridges).toEqual(['serial']);
    expect(dev.serialBridge.mode).toBe('CW-U');
    expect(dev.respond('/api/bridge/set', 'GET', { band: '20m', mode: 'RTTY-R' }).json.mode).toBe('RTTY');
    expect(dev.serialBridge.mode).toBe('RTTY-L');  // FTDX10's normal RTTY mode
  });
});
