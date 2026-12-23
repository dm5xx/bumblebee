const { test, expect, openTab, withDevice, ruleRows, fw } = require('./fixtures');

test.beforeEach(async ({ app }) => {
  await openTab(app.page, 'settings');
  await expect(app.page.locator('#dev tr').first()).toBeVisible();
});

const devRow = (page, label) => page.locator('#dev tr', { hasText: label });
// Heap, stack, CPU and reset reason sit in the folded "Diagnostics" part of the Device card.
const diagRow = (page, label) => page.locator('#diag tr', { hasText: label });

test.describe('device info', () => {
  test('lists firmware, network and system details', async ({ app }) => {
    const { page } = app;
    await expect(devRow(page, 'Firmware')).toContainText('1.4.2');
    await expect(devRow(page, 'Hostname')).toContainText('bbxx.local');
    await expect(devRow(page, 'Network')).toContainText('connected, 100 Mbps full duplex');
    await expect(devRow(page, 'Address mode')).toContainText('DHCP');
    await expect(devRow(page, 'IP address')).toContainText('192.168.1.50');
    await expect(devRow(page, 'DNS server')).toContainText('192.168.1.1');
    await expect(devRow(page, 'MAC address')).toContainText('AA:BB:CC:DD:EE:FF');
    await expect(devRow(page, 'Uptime')).toContainText('1 h 1 min');
    await expect(diagRow(page, 'Free heap')).toBeHidden();
    await page.locator('#tab-settings details summary', { hasText: 'Diagnostics' }).click();
    await expect(diagRow(page, 'Free heap')).toBeVisible();
    await expect(diagRow(page, 'Free heap')).toContainText('150000 bytes (min 120000, largest block 90000, outside the largest block 40 %; the heap consists of separate RAM regions, so this is never 0)');
    await expect(diagRow(page, 'Loop stack')).toHaveText(/5200 of 8192 bytes free at the lowest/);
    await expect(diagRow(page, 'CPU load')).toContainText('core 0: 12 %, core 1: 3 %');
    await expect(diagRow(page, 'CPU load')).toContainText('longest loop pass 7 ms');
    await expect(diagRow(page, 'Last reset')).toContainText('power on');
  });

  test.describe('minimal device', () => {
    test.use(withDevice(dev => {
      delete dev.settings.system.cpu;
      dev.settings.ip = ''; dev.settings.dnsServer = ''; dev.settings.mac = ''; dev.settings.link = '';
      dev.settings.netConfig = { dhcp: false, ip: '10.0.0.2', subnet: '255.255.255.0', gateway: '10.0.0.1', dns: '' };
    }));

    test('omits the CPU row and shows dashes for missing values', async ({ app }) => {
      const { page } = app;
      await expect(diagRow(page, 'Last reset')).toHaveCount(1);
      await expect(diagRow(page, 'CPU load')).toHaveCount(0);
      await expect(devRow(page, 'IP address')).toContainText('-');
      await expect(devRow(page, 'Network')).toHaveText(/^Network\s*connected$/);
      await expect(devRow(page, 'Address mode')).toContainText('static');
    });
  });

  test('a loading error is displayed', async ({ page, dev }) => {
    dev.fail['/api/settings'] = 'unavailable';
    await dev.install(page);
    await page.goto('/');
    await openTab(page, 'settings');
    await expect(page.locator('#netMsg')).toHaveText('Loading settings failed: unavailable');
    await expect(page.locator('#netMsg')).toHaveClass(/err/);
  });
});

test.describe('network', () => {
  test('DHCP disables the static address fields', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#dhcp')).toBeChecked();
    for (const id of ['nip', 'nmask', 'ngw', 'ndns']) await expect(page.locator('#' + id)).toBeDisabled();
    await page.locator('#dhcp').uncheck();
    for (const id of ['nip', 'nmask', 'ngw', 'ndns']) await expect(page.locator('#' + id)).toBeEnabled();
    await page.locator('#dhcp').check();
    await expect(page.locator('#nip')).toBeDisabled();
  });

  test('static configuration is saved and the reboot hint shown', async ({ app, dev }) => {
    const { page } = app;
    await page.locator('#dhcp').uncheck();
    await page.locator('#nip').fill('192.168.97.158');
    await page.locator('#nmask').fill('255.255.255.0');
    await page.locator('#ngw').fill('192.168.97.40');
    await page.locator('#ndns').fill('8.8.8.8');
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveText('Saved. Bumblebxx reboots; with a new address or hostname, open it under that one.');
    await expect(page.locator('#netMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/network')).toEqual({ hostname: 'bbxx', dhcp: false, ip: '192.168.97.158', subnet: '255.255.255.0', gateway: '192.168.97.40', dns: '8.8.8.8' });
  });

  test('shows the hostname from the device and saves a new one', async ({ app, dev }) => {
    const { page } = app;
    await expect(page.locator('#nhost')).toHaveValue('bbxx');
    await page.locator('#nhost').fill('  shack-1 ');
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/network').hostname).toBe('shack-1');
    expect(dev.settings.hostname).toBe('shack-1');
  });

  test('the hostname field stops at 63 characters; the device rejects 64', async ({ app, dev }) => {
    await expect(app.page.locator('#nhost')).toHaveAttribute('maxlength', '63');
    expect(dev.respond('/api/network', 'POST', { hostname: 'a'.repeat(63), dhcp: true }).json.ok).toBe(true);
    expect(dev.respond('/api/network', 'POST', { hostname: 'a'.repeat(64), dhcp: true }).json.error).toMatch(/^Hostname must be 1-63/);
  });

  for (const bad of ['', '-bbxx', 'bbxx-', 'bb.xx', 'bb xx']) {
    test(`hostname ${JSON.stringify(bad)} is rejected with the firmware text`, async ({ app, dev }) => {
      const { page } = app;
      await page.locator('#nhost').fill(bad);
      await page.locator('#saveNet').click();
      await expect(page.locator('#netMsg')).toHaveText("Hostname must be 1-63 letters, digits or '-', not starting or ending with '-'");
      await expect(page.locator('#netMsg')).toHaveClass(/err/);
      expect(dev.settings.hostname).toBe('bbxx');
    });
  }

  test('a rejected configuration shows the error', async ({ app, dev }) => {
    const { page } = app;
    dev.fail['POST /api/network'] = 'gateway not in subnet';
    await page.locator('#saveNet').click();
    await expect(page.locator('#netMsg')).toHaveText('gateway not in subnet');
    await expect(page.locator('#netMsg')).toHaveClass(/err/);
  });

  test.describe('static device', () => {
    test.use(withDevice(dev => {
      dev.settings.netConfig = { dhcp: false, ip: '10.0.0.2', subnet: '255.255.255.0', gateway: '10.0.0.1', dns: '10.0.0.9' };
    }));
    test('fills the form from the device', async ({ app }) => {
      const { page } = app;
      await expect(page.locator('#dhcp')).not.toBeChecked();
      await expect(page.locator('#nip')).toHaveValue('10.0.0.2');
      await expect(page.locator('#nmask')).toHaveValue('255.255.255.0');
      await expect(page.locator('#ngw')).toHaveValue('10.0.0.1');
      await expect(page.locator('#ndns')).toHaveValue('10.0.0.9');
      await expect(page.locator('#nip')).toBeEnabled();
    });
  });
});

test.describe('hotswitch protect', () => {
  test('reflects the device setting', async ({ app }) => {
    await expect(app.page.locator('#hsp')).toBeChecked();
  });

  test('switching off is sent and explained', async ({ app, dev }) => {
    const { page } = app;
    await page.locator('#hsp').uncheck();
    await expect(page.locator('#hspMsg')).toHaveText('Hotswitch protect is off: rules also fire while transmitting');
    await expect(page.locator('#hspMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/options')).toEqual({ hotSwitchProtect: false });
  });

  test('switching on is sent and confirmed', async ({ app, dev }) => {
    const { page } = app;
    await page.locator('#hsp').uncheck();
    await expect(page.locator('#hspMsg')).toContainText('is off');
    await page.locator('#hsp').check();
    await expect(page.locator('#hspMsg')).toHaveText('Hotswitch protect is on');
    expect(dev.lastBody('/api/options')).toEqual({ hotSwitchProtect: true });
  });

  test('the status tab follows the setting', async ({ app, dev }) => {
    const { page } = app;
    await page.locator('#hsp').uncheck();
    await expect(page.locator('#hspMsg')).toContainText('is off');
    await openTab(page, 'status');
    dev.push();
    await expect(page.locator('#slices .ptt').first()).toBeHidden();
  });

  test('a device error is shown', async ({ app, dev }) => {
    dev.fail['/api/options'] = 'flash write failed';
    await app.page.locator('#hsp').uncheck();
    await expect(app.page.locator('#hspMsg')).toHaveText('flash write failed');
    await expect(app.page.locator('#hspMsg')).toHaveClass(/err/);
  });
});

test.describe('web login', () => {
  test('shows the current user and saves a new login', async ({ app, dev }) => {
    const { page } = app;
    await expect(page.locator('#user')).toHaveValue('admin');
    await expect(page.locator('#user')).toHaveAttribute('maxlength', '32');
    await expect(page.locator('#apass')).toHaveAttribute('type', 'password');
    await expect(page.locator('#apass')).toHaveAttribute('maxlength', '64');
    await page.locator('#user').fill('op');
    await page.locator('#apass').fill('s3cret');
    await page.locator('#saveAuth').click();
    await expect(page.locator('#authMsg')).toHaveText('Saved. Your browser will ask for the new login.');
    await expect(page.locator('#authMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/auth')).toEqual({ user: 'op', password: 's3cret' });
  });

  test('a rejected login shows the error', async ({ app, dev }) => {
    dev.fail['/api/auth'] = 'password too short';
    await app.page.locator('#saveAuth').click();
    await expect(app.page.locator('#authMsg')).toHaveText('password too short');
    await expect(app.page.locator('#authMsg')).toHaveClass(/err/);
  });
});

test.describe('backup', () => {
  test('Download backup fetches the backup file', async ({ app, dev }) => {
    const { page } = app;
    const download = page.waitForEvent('download');
    await page.locator('#backup').click();
    const file = await download;
    expect(file.suggestedFilename()).toBe('bumblebxx-backup.json');
    expect(dev.callsTo('/api/backup', 'GET')).toHaveLength(1);
  });

  test('Restore opens the file chooser', async ({ app }) => {
    const { page } = app;
    const chooser = page.waitForEvent('filechooser');
    await page.locator('#restore').click();
    const c = await chooser;
    expect(c.isMultiple()).toBe(false);
  });

  const backup = rules => ({ type: fw.backup.type, version: fw.backup.version, rules, placeholders: [{ name: 'sw', value: 'http://10.0.0.9' }] });
  const oneRule = { minHz: 3500000, maxHz: 3800000, url: '[sw]/on', offUrl: '', sliceMask: 1, rxAnt: '', txAnt: '' };
  const upload = (page, content) => page.locator('#file').setInputFiles({ name: 'backup.json', mimeType: 'application/json', buffer: Buffer.from(content) });

  test('a confirmed restore replaces the rules and reloads them', async ({ app, dev }) => {
    const { page } = app;
    let message = '';
    page.once('dialog', d => { message = d.message(); d.accept(); });
    await upload(page, JSON.stringify(backup([oneRule])));
    await expect(page.locator('#backupMsg')).toHaveText('Backup restored');
    await expect(page.locator('#backupMsg')).toHaveClass(/ok/);
    expect(message).toBe('Replace all 2 rules with 1 rules from the backup?');
    expect(dev.lastBody('/api/backup')).toEqual(backup([oneRule]));
    await openTab(page, 'rules');
    await expect(ruleRows(page)).toHaveCount(1);
    await expect(page.locator('#phs input').first()).toHaveValue('sw');
  });

  test('declining the confirmation sends nothing', async ({ app, dev }) => {
    const { page } = app;
    page.once('dialog', d => d.dismiss());
    await upload(page, JSON.stringify(backup([oneRule])));
    await page.waitForTimeout(300);
    expect(dev.callsTo('/api/backup', 'POST')).toHaveLength(0);
    await expect(page.locator('#backupMsg')).toHaveText('');
  });

  test('a file that is not a Bumblebxx backup is rejected by the device', async ({ app }) => {
    const { page } = app;
    page.once('dialog', d => d.accept());
    await upload(page, JSON.stringify({ rules: [oneRule] }));
    await expect(page.locator('#backupMsg')).toContainText('Restore failed: Not a Bumblebxx backup');
  });

  test('invalid JSON is reported', async ({ app, dev }) => {
    const { page } = app;
    await upload(page, 'this is not json');
    await expect(page.locator('#backupMsg')).toContainText('Restore failed:');
    await expect(page.locator('#backupMsg')).toHaveClass(/err/);
    expect(dev.callsTo('/api/backup', 'POST')).toHaveLength(0);
  });

  test('a device error is reported', async ({ app, dev }) => {
    const { page } = app;
    dev.fail['POST /api/backup'] = 'unsupported backup version';
    page.once('dialog', d => d.accept());
    await upload(page, JSON.stringify(backup([oneRule])));
    await expect(page.locator('#backupMsg')).toHaveText('Restore failed: unsupported backup version');
  });

  test('the same file can be chosen twice', async ({ app, dev }) => {
    const { page } = app;
    page.on('dialog', d => d.accept());
    await upload(page, JSON.stringify(backup([oneRule])));
    await expect(page.locator('#backupMsg')).toHaveText('Backup restored');
    await upload(page, JSON.stringify(backup([oneRule])));
    await expect.poll(() => dev.callsTo('/api/backup', 'POST').length).toBe(2);
  });
});

test.describe('system', () => {
  test('Reboot asks for confirmation', async ({ app, dev }) => {
    const { page } = app;
    let message = '';
    page.once('dialog', d => { message = d.message(); d.dismiss(); });
    await page.locator('#reboot').click();
    expect(message).toBe('Reboot Bumblebxx?');
    expect(dev.callsTo('/api/reboot')).toHaveLength(0);

    page.once('dialog', d => d.accept());
    await page.locator('#reboot').click();
    await expect(page.locator('#sysMsg')).toHaveText('Rebooting...');
    await expect(page.locator('#sysMsg')).toHaveClass(/ok/);
    expect(dev.callsTo('/api/reboot', 'POST')).toHaveLength(1);
  });

  // User decision 2026-12-23: a restart in the first minute after an update would bring the previous firmware back.
  test('Reboot is refused while a new firmware is on trial, with the reason', async ({ app, dev }) => {
    const { page } = app;
    dev.update.pendingVerify = true;
    page.once('dialog', d => d.accept());
    await page.locator('#reboot').click();
    await expect(page.locator('#sysMsg')).toHaveText(fw.trialRestartError);
    await expect(page.locator('#sysMsg')).toHaveClass(/err/);
    dev.update.pendingVerify = false;
    page.once('dialog', d => d.accept());
    await page.locator('#reboot').click();
    await expect(page.locator('#sysMsg')).toHaveText('Rebooting...');
  });

  test('Factory reset needs the word RESET', async ({ app, dev }) => {
    const { page } = app;
    let message = '';
    page.once('dialog', d => { message = d.message(); d.accept('reset'); });
    await page.locator('#reset').click();
    expect(message).toContain('Type RESET to confirm');
    expect(dev.callsTo('/api/factory-reset')).toHaveLength(0);

    page.once('dialog', d => d.dismiss());
    await page.locator('#reset').click();
    expect(dev.callsTo('/api/factory-reset')).toHaveLength(0);

    page.once('dialog', d => d.accept('RESET'));
    await page.locator('#reset').click();
    await expect(page.locator('#sysMsg')).toHaveText('Resetting. Bumblebxx restarts with DHCP; login admin / bumblebxx.');
    expect(dev.lastBody('/api/factory-reset')).toEqual({ confirm: 'RESET' });
  });

  test('a failing reboot shows the error', async ({ app, dev }) => {
    dev.fail['/api/reboot'] = 'busy';
    app.page.once('dialog', d => d.accept());
    await app.page.locator('#reboot').click();
    await expect(app.page.locator('#sysMsg')).toHaveText('busy');
    await expect(app.page.locator('#sysMsg')).toHaveClass(/err/);
  });
});
