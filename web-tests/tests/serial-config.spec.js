const { test, expect } = require('@playwright/test');
const installSerial = require('../mock/serial');
const { defaultSerialInfo, serialReboots } = require('../mock/serialInfo');

// tools/serial-config.html talks to the device over Web Serial; navigator.serial is replaced by mock/serial.js.
async function open(page, opts = {}) {
  if (opts.clock) await page.clock.install();
  const info = { ...defaultSerialInfo, ...opts.info };
  await page.addInitScript(installSerial, { ...opts, info, reboots: serialReboots });
  await page.goto('/serial-config.html');
}
const sent = page => page.evaluate(() => window.__serial.sent);
const connect = async page => {
  await page.locator('#connect').click();
  await expect(page.locator('#portBadge')).toHaveText('connected');
};
const cells = (page, label) => page.locator('#info tr', { hasText: label });

test.describe('without Web Serial', () => {
  test('shows a hint and disables the connect button', async ({ page }) => {
    await page.addInitScript(() => { delete Navigator.prototype.serial; });
    await page.goto('/serial-config.html');
    await expect(page.locator('#unsupported')).toBeVisible();
    await expect(page.locator('#unsupported')).toContainText('Web Serial API');
    await expect(page.locator('#connect')).toBeDisabled();
  });
});

test.describe('before connecting', () => {
  test('controls are disabled and the badge is idle', async ({ page }) => {
    await open(page);
    await expect(page.locator('#unsupported')).toBeHidden();
    await expect(page.locator('#portBadge')).toHaveText('not connected');
    await expect(page.locator('#portBadge')).toHaveClass(/idle/);
    for (const id of ['saveNet', 'saveFlex', 'saveAuth', 'reboot', 'reset']) await expect(page.locator('#' + id)).toBeDisabled();
    await expect(page.locator('#info')).toContainText('press "Connect via COM port"');
  });

  test('DHCP disables the static fields', async ({ page }) => {
    await open(page);
    for (const id of ['ip', 'subnet', 'gateway', 'dns']) await expect(page.locator('#' + id)).toBeDisabled();
    await page.locator('#dhcp').uncheck();
    for (const id of ['ip', 'subnet', 'gateway', 'dns']) await expect(page.locator('#' + id)).toBeEnabled();
  });
});

test.describe('connecting', () => {
  test('opens the port, keeps DTR/RTS low and asks for the device info', async ({ page }) => {
    await open(page);
    await page.locator('#connect').click();
    await expect(page.locator('#portBadge')).toHaveText('connected');
    await expect(page.locator('#portBadge')).toHaveClass(/ok/);
    await expect(page.locator('#connect')).toHaveText('Disconnect');
    expect(await page.evaluate(() => window.__serial.signals)).toEqual({ dataTerminalReady: false, requestToSend: false });
    expect((await sent(page))[0]).toEqual({ cmd: 'get' });
  });

  test('shows the device info and enables the controls', async ({ page }) => {
    await open(page);
    await connect(page);
    await expect(cells(page, 'Firmware')).toContainText('1.4.2');
    await expect(cells(page, 'Hostname')).toContainText('bbxx.local');
    await expect(cells(page, 'Network')).toContainText('connected, 100 Mbps');
    await expect(cells(page, 'Address mode')).toContainText('DHCP');
    await expect(cells(page, 'MAC address')).toContainText('AA:BB:CC:DD:EE:FF');
    await expect(cells(page, 'FlexRadio')).toContainText('192.168.0.118:4992');
    await expect(cells(page, 'Web user')).toContainText('admin');
    for (const id of ['saveNet', 'saveFlex', 'saveAuth', 'reboot', 'reset']) await expect(page.locator('#' + id)).toBeEnabled();
  });

  test('fills the forms from the device', async ({ page }) => {
    await open(page, { info: { netConfig: { dhcp: false, ip: '10.0.0.2', subnet: '255.255.255.0', gateway: '10.0.0.1', dns: '10.0.0.9' }, flex: { host: '10.0.0.50', port: 4993 }, authUser: 'op' } });
    await connect(page);
    await expect(page.locator('#dhcp')).not.toBeChecked();
    await expect(page.locator('#ip')).toHaveValue('10.0.0.2');
    await expect(page.locator('#subnet')).toHaveValue('255.255.255.0');
    await expect(page.locator('#gateway')).toHaveValue('10.0.0.1');
    await expect(page.locator('#dns')).toHaveValue('10.0.0.9');
    await expect(page.locator('#flexHost')).toHaveValue('10.0.0.50');
    await expect(page.locator('#flexPort')).toHaveValue('4993');
    await expect(page.locator('#user')).toHaveValue('op');
    await expect(page.locator('#ip')).toBeEnabled();
  });

  test('offers links to the web UI when the network is up', async ({ page }) => {
    await open(page);
    await connect(page);
    const links = page.locator('#openRow a');
    await expect(links).toHaveText(['Open http://192.168.1.50/', 'Open http://bbxx.local/']);
    await expect(links.nth(0)).toHaveAttribute('href', 'http://192.168.1.50/');
    await expect(links.nth(0)).toHaveAttribute('target', '_blank');
  });

  test('tells about a missing Ethernet link', async ({ page }) => {
    await open(page, { info: { network: 'no link', ip: '' } });
    await connect(page);
    await expect(page.locator('#openRow')).toHaveText('No Ethernet link. Check the network cable.');
  });

  test('tells that it waits for DHCP', async ({ page }) => {
    await open(page, { info: { network: 'waiting for address', ip: '' } });
    await connect(page);
    await expect(page.locator('#openRow')).toHaveText('Waiting for an address from DHCP...');
  });

  test('tells that it waits for the network with a static address', async ({ page }) => {
    await open(page, { info: { network: 'waiting for address', ip: '', netConfig: { dhcp: false, ip: '1.1.1.1', subnet: '', gateway: '', dns: '' } } });
    await connect(page);
    await expect(page.locator('#openRow')).toHaveText('Waiting for the network...');
  });

  test('no flex host shows "not configured"', async ({ page }) => {
    await open(page, { info: { flex: { host: '', port: 4992 } } });
    await connect(page);
    await expect(cells(page, 'FlexRadio')).toContainText('not configured');
  });

  test('a refused port is logged', async ({ page }) => {
    await open(page, { openError: 'Port busy' });
    await page.locator('#connect').click();
    await expect(page.locator('#log')).toContainText('Cannot open port: Port busy');
    await expect(page.locator('#portBadge')).toHaveText('error');
    await expect(page.locator('#connect')).toHaveText('Connect via COM port');
  });

  test('cancelling the port chooser is handled', async ({ page }) => {
    await open(page, { requestError: 'No port selected by the user.' });
    await page.locator('#connect').click();
    await expect(page.locator('#log')).toContainText('Cannot open port: No port selected by the user.');
    await expect(page.locator('#portBadge')).toHaveClass(/idle/);
  });

  test('non-JSON lines from the device go to the log', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.evaluate(() => window.__serial.emit('boot: hello\n{broken\n'));
    await expect(page.locator('#log')).toContainText('boot: hello');
    await expect(page.locator('#log')).toContainText('{broken');
  });

  test('an error without pending command is logged', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.evaluate(() => window.__serial.emit('{"type":"error","message":"spontaneous"}\n'));
    await expect(page.locator('#log')).toContainText('Error: spontaneous');
  });
});

test.describe('periodic refresh', () => {
  test('asks for the info every 3 seconds without overwriting typed values', async ({ page }) => {
    await open(page, { clock: true });
    await connect(page);
    await page.locator('#flexHost').fill('1.2.3.4');
    const before = (await sent(page)).filter(c => c.cmd === 'get').length;
    await page.clock.fastForward(3100);
    await expect.poll(async () => (await sent(page)).filter(c => c.cmd === 'get').length).toBeGreaterThan(before);
    await expect(page.locator('#flexHost')).toHaveValue('1.2.3.4');
  });
});

test.describe('commands', () => {
  test('Save & reboot sends the network settings', async ({ page }) => {
    await open(page);
    await connect(page);
    await expect(page.locator('#hostname')).toHaveValue('bbxx');
    await page.locator('#hostname').fill(' shack-1 ');
    await page.locator('#dhcp').uncheck();
    await page.locator('#ip').fill('192.168.97.158');
    await page.locator('#subnet').fill('255.255.255.0');
    await page.locator('#gateway').fill('192.168.97.40');
    await page.locator('#dns').fill('8.8.8.8');
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveText('Saved. Bumblebxx reboots, the link to the web UI appears above.');
    await expect(page.locator('#netMsg')).toHaveClass(/ok/);
    await expect(page.locator('#portBadge')).toHaveText('rebooting...');
    expect((await sent(page)).find(c => c.cmd === 'setNetwork')).toEqual({
      cmd: 'setNetwork', hostname: 'shack-1', dhcp: false, ip: '192.168.97.158', subnet: '255.255.255.0', gateway: '192.168.97.40', dns: '8.8.8.8',
    });
  });

  test('Save & connect sends host and numeric port', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.locator('#flexHost').fill(' 192.168.0.200 ');
    await page.locator('#flexPort').fill('4999');
    await page.locator('#saveFlex').click();
    await expect(page.locator('#flexMsg')).toHaveText('Saved. Bumblebxx connects to the radio.');
    expect((await sent(page)).find(c => c.cmd === 'setFlex')).toEqual({ cmd: 'setFlex', host: '192.168.0.200', port: 4999 });
  });

  test('Save sends the web login', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.locator('#user').fill('op');
    await page.locator('#authPass').fill('s3cret');
    await page.locator('#saveAuth').click();
    await expect(page.locator('#authMsg')).toHaveText('Login saved.');
    expect((await sent(page)).find(c => c.cmd === 'setAuth')).toEqual({ cmd: 'setAuth', user: 'op', password: 's3cret' });
  });

  test('Reboot sends the command', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.locator('#reboot').click();
    await expect(page.locator('#authMsg')).toHaveText('Rebooting...');
    expect((await sent(page)).some(c => c.cmd === 'reboot')).toBe(true);
  });

  test('Factory reset needs the word RESET', async ({ page }) => {
    await open(page);
    await connect(page);
    page.once('dialog', d => d.accept('nope'));
    await page.locator('#reset').click();
    expect((await sent(page)).some(c => c.cmd === 'factoryReset')).toBe(false);

    page.once('dialog', d => d.accept('RESET'));
    await page.locator('#reset').click();
    await expect(page.locator('#authMsg')).toHaveText('Resetting. Bumblebxx restarts with DHCP; login admin / bumblebxx.');
    expect((await sent(page)).some(c => c.cmd === 'factoryReset')).toBe(true);
  });

  test('device errors are shown next to the form', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.evaluate(() => { window.__serial.fail = { setNetwork: 'bad subnet', setFlex: 'bad host', setAuth: 'weak password', reboot: 'cannot reboot' }; });
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveText('bad subnet');
    await expect(page.locator('#netMsg')).toHaveClass(/bad/);
    await page.locator('#saveFlex').click();
    await expect(page.locator('#flexMsg')).toHaveText('bad host');
    await page.locator('#saveAuth').click();
    await expect(page.locator('#authMsg')).toHaveText('weak password');
    await page.locator('#reboot').click();
    await expect(page.locator('#authMsg')).toHaveText('cannot reboot');
  });

  test('a second command waits for the reply to the first', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.evaluate(() => { window.__serial.noReply = true; });
    await page.locator('#saveFlex').click();
    await page.locator('#saveAuth').click();
    await expect.poll(async () => (await sent(page)).filter(c => c.cmd === 'setFlex').length).toBe(1);
    expect((await sent(page)).filter(c => c.cmd === 'setAuth')).toHaveLength(0);
    // The reply to the first command belongs to it alone; the second one is sent only then.
    await page.evaluate(() => {
      window.__serial.noReply = false;
      window.__serial.emit(JSON.stringify({ type: 'error', message: 'bad host' }) + '\n');
    });
    await expect(page.locator('#flexMsg')).toHaveText('bad host');
    await expect(page.locator('#authMsg')).toHaveText('Login saved.');
    expect((await sent(page)).filter(c => c.cmd === 'setAuth')).toHaveLength(1);
  });

  test('a missing reply times out after 4 seconds', async ({ page }) => {
    await open(page, { clock: true });
    await connect(page);
    await page.evaluate(() => { window.__serial.noReply = true; });
    await page.locator('#saveAuth').click();
    await page.clock.fastForward(4100);
    await expect(page.locator('#authMsg')).toHaveText('No reply from Bumblebxx');
    await expect(page.locator('#authMsg')).toHaveClass(/bad/);
  });
});

test.describe('disconnecting', () => {
  test('the Disconnect button releases the port', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.locator('#connect').click();
    await expect(page.locator('#portBadge')).toHaveText('not connected');
    await expect(page.locator('#connect')).toHaveText('Connect via COM port');
    await expect(page.locator('#log')).toContainText('COM port released');
    for (const id of ['saveNet', 'saveFlex', 'saveAuth', 'reboot', 'reset']) await expect(page.locator('#' + id)).toBeDisabled();
  });

  test('can reconnect afterwards and refills the form', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.locator('#user').fill('changed');
    await page.locator('#connect').click();
    await expect(page.locator('#portBadge')).toHaveText('not connected');
    await connect(page);
    await expect(page.locator('#user')).toHaveValue('admin');
  });

  test('unplugging the USB cable is detected', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.evaluate(() => window.__serial.unplug());
    await expect(page.locator('#portBadge')).toHaveText('USB unplugged');
    await expect(page.locator('#connect')).toHaveText('Connect via COM port');
  });

  test('a closed stream means the connection was lost', async ({ page }) => {
    await open(page);
    await connect(page);
    await page.evaluate(() => window.__serial.end());
    await expect(page.locator('#portBadge')).toHaveText('connection lost');
    await expect(page.locator('#log')).toContainText('COM port released');
  });
});
