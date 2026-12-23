// Settings > Firmware update: status, client-side file check, chunked upload, restart into the new firmware.
const { test, expect, openTab, withDevice, fw } = require('./fixtures');
const { fakeFirmware } = require('../mock/device');

const choose = (page, buffer, name = 'bumblebxx-1.5.0-normal.bin') =>
  page.locator('#fwFile').setInputFiles({ name, mimeType: 'application/octet-stream', buffer });
const info = page => page.locator('#fwInfo');
const message = page => page.locator('#fwMsg');

test.describe('firmware update card', () => {
  test('shows the running firmware and its app slot', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await expect(info(page)).toContainText('1.4.2 (normal)');
    await expect(info(page)).toContainText('app0');
    await expect(info(page)).not.toContainText('trial');
    await expect(page.locator('#fwInstall')).toBeDisabled();
    await expect(page.locator('#fwChoose')).toBeEnabled();
  });

  test.describe('after an update', () => {
    test.use(withDevice(dev => Object.assign(dev.update, { pendingVerify: true, rolledBack: true, state: 'failed', error: 'Flash write failed' })));
    test('shows trial, rollback and the last error', async ({ app }) => {
      const { page } = app;
      await openTab(page, 'settings');
      await expect(info(page)).toContainText('on trial');
      await expect(info(page)).toContainText('did not start');
      await expect(info(page)).toContainText('failed: Flash write failed');
    });
  });

  test.describe('device without update slot', () => {
    test.use(withDevice(dev => { dev.update.maxSize = 0; }));
    test('says so and offers no upload', async ({ app }) => {
      const { page } = app;
      await openTab(page, 'settings');
      await expect(message(page)).toContainText('no update slot');
      await expect(message(page)).toHaveClass(/err/);
      await expect(page.locator('#fwChoose')).toBeDisabled();
    });
  });

  test('uploads in chunks, retries when busy and shows the new firmware after the restart', async ({ app }) => {
    const { page, dev } = app;
    dev.updateBusy = 2;
    await openTab(page, 'settings');
    const image = fakeFirmware('1.5.0:normal', fw.update.maxChunk * 3 + 100);
    await choose(page, image);
    await expect(page.locator('#fwFileInfo')).toContainText('1.5.0 (normal)');
    await expect(page.locator('#fwFileInfo')).toContainText(String(image.length));
    let text = '';
    page.once('dialog', d => { text = d.message(); d.accept(); });
    await page.locator('#fwInstall').click();
    await expect(message(page)).toHaveText('Bumblebxx runs 1.5.0 (normal) now. Reload the page to get its web pages.');
    await expect(message(page)).toHaveClass(/ok/);
    expect(text).toContain('Install 1.5.0 (normal)');
    expect(text).toContain('Running: 1.4.2 (normal)');
    const chunks = dev.callsTo('/api/update', 'POST');
    expect(chunks.length).toBe(4 + 2);  // 4 chunks, the first one sent three times
    expect(chunks.every(c => c.body.size === String(image.length))).toBe(true);
    expect(dev.update.running).toBe('1.5.0:normal');
    await expect(info(page)).toContainText('app1');
    await expect(info(page)).toContainText('on trial');
    await expect(page.locator('#fwBar')).toBeHidden();
    await expect(page.locator('#fwFileInfo')).toHaveText('');
    await expect(page.locator('#fwInstall')).toBeDisabled();
    // The open page is the old firmware's: the button loads the new one.
    const pageLoads = dev.callsTo('/api/rules', 'GET').length;
    await page.locator('#fwReload').click();
    await expect.poll(() => dev.callsTo('/api/rules', 'GET').length).toBeGreaterThan(pageLoads);
    await expect(page.locator('#fwReloadRow')).toBeHidden();
  });

  test('the reload button stays hidden when the update fails', async ({ app }) => {
    const { page, dev } = app;
    dev.updateWriteError = 'flash write error';
    await openTab(page, 'settings');
    await choose(page, fakeFirmware());
    page.once('dialog', d => d.accept());
    await page.locator('#fwInstall').click();
    await expect(message(page)).toHaveClass(/err/);
    await expect(page.locator('#fwReloadRow')).toBeHidden();
  });

  test('cancelling the confirmation sends nothing', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'settings');
    await choose(page, fakeFirmware());
    page.once('dialog', d => d.dismiss());
    await page.locator('#fwInstall').click();
    await expect(page.locator('#fwInstall')).toBeEnabled();
    expect(dev.callsTo('/api/update', 'POST')).toEqual([]);
  });

  test('refuses files that are no Bumblebxx firmware before sending', async ({ app }) => {
    const { page, dev } = app;
    dev.update.maxSize = 1000;  // read when the tab opens
    await openTab(page, 'settings');
    const notEsp = fakeFirmware();
    notEsp[0] = 0x50;
    await choose(page, notEsp, 'photo.bin');
    await expect(message(page)).toContainText('photo.bin is not a Bumblebxx firmware');
    await expect(page.locator('#fwInstall')).toBeDisabled();
    await choose(page, fakeFirmware(''), 'other.bin');  // ESP32 image with only the bare marker
    await expect(message(page)).toContainText('other.bin is not a Bumblebxx firmware');
    await expect(page.locator('#fwInstall')).toBeDisabled();
    await choose(page, fakeFirmware('1.5.0:normal', 2000), 'big.bin');
    await expect(message(page)).toContainText('big.bin is too big: 2000 bytes, the update slot takes 1000');
    await expect(page.locator('#fwInstall')).toBeDisabled();
    expect(dev.callsTo('/api/update', 'POST')).toEqual([]);
  });

  test('warns when the variant differs from the running one', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'settings');
    await choose(page, fakeFirmware('1.5.0:simulation'));
    await expect(message(page)).toContainText('this is the simulation firmware, running is the normal firmware');
    await expect(message(page)).toHaveClass(/warn/);
    await expect(page.locator('#fwInstall')).toBeEnabled();
  });

  test('shows a chunk the device refuses', async ({ app }) => {
    const { page, dev } = app;
    dev.fail['POST /api/update'] = 'Firmware size 5 bytes, allowed 1-10';
    await openTab(page, 'settings');
    await choose(page, fakeFirmware());
    page.once('dialog', d => d.accept());
    await page.locator('#fwInstall').click();
    await expect(message(page)).toHaveText('Update failed: Firmware size 5 bytes, allowed 1-10');
    await expect(page.locator('#fwInstall')).toBeEnabled();  // the file can be sent again
    await expect(page.locator('#fwBar')).toBeHidden();
  });

  test('an upload during the trial of the running firmware is refused with the reason', async ({ app }) => {
    const { page, dev } = app;
    dev.update.pendingVerify = true;
    await openTab(page, 'settings');
    await expect(info(page)).toContainText('on trial');
    await choose(page, fakeFirmware());
    page.once('dialog', d => d.accept());
    await page.locator('#fwInstall').click();
    await expect(message(page)).toContainText('still on trial');
    await expect(page.locator('#fwInstall')).toBeEnabled();
    expect(dev.update.state).toBe('idle');
  });

  test('shows an error the device finds after the last chunk', async ({ app }) => {
    const { page, dev } = app;
    dev.updateWriteError = 'Flash write failed';
    await openTab(page, 'settings');
    await choose(page, fakeFirmware());
    page.once('dialog', d => d.accept());
    await page.locator('#fwInstall').click();
    await expect(message(page)).toHaveText('Update failed: Flash write failed');
    await expect(info(page)).toContainText('failed: Flash write failed');
  });

  test('reports a firmware that did not start (rollback)', async ({ app }) => {
    const { page, dev } = app;
    dev.updateRollback = true;
    await openTab(page, 'settings');
    await choose(page, fakeFirmware());
    page.once('dialog', d => d.accept());
    await page.locator('#fwInstall').click();
    await expect(message(page)).toHaveText('Update failed: Bumblebxx still runs 1.4.2 (normal): the new firmware did not start');
    await expect(info(page)).toContainText('did not start');
  });
});
