const { test, expect, openTab, withDevice, fw } = require('./fixtures');
const { RELAY } = require('../mock/device');

test.describe('navigation', () => {
  test('starts on the status tab and switches sections', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#tab-status')).toBeVisible();
    for (const name of ['rules', 'connect', 'settings', 'status']) {
      await openTab(page, name);
      await expect(page.locator('#tab-' + name)).toBeVisible();
      await expect(page.locator('nav button.on')).toHaveAttribute('data-tab', name);
      await expect(page.locator('section.on')).toHaveCount(1);
    }
  });

  test('page loads without JS errors', async ({ app }) => {
    await expect(app.page.locator('#count')).toHaveText('2 / ' + fw.limits.maxRules);
    expect(app.errors).toEqual([]);
  });
});

test.describe('status tab', () => {
  test('header shows source and link', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#hdrLink')).toHaveText('FlexRadio connected');
    await expect(page.locator('#hdrLink')).toHaveClass(/connected/);
    await expect(page.locator('#srcTag')).toHaveText('FLEX');
  });

  test('slice cards show frequency, band, mode and antennas', async ({ app }) => {
    const { page } = app;
    const cards = page.locator('#slices .sl');
    await expect(cards).toHaveCount(2);
    const a = cards.nth(0);
    await expect(a.locator('h2')).toContainText('Slice A');
    await expect(a.locator('.freq')).toContainText('14.074000');
    await expect(a.locator('.band')).toHaveText('20m');
    await expect(a.locator('.mode')).toHaveText('DIGU');
    await expect(a.locator('.rxa')).toHaveText('RX ANT1');
    await expect(a.locator('.txa')).toHaveText('TX ANT1');
    await expect(cards.nth(1).locator('.freq')).toContainText('7.100000');
    await expect(page.locator('#noSlice')).toBeHidden();
  });

  test('transmitting slice is highlighted', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#slices .sl').nth(0)).toHaveClass(/\btx\b/);
    await expect(page.locator('#slices .sl').nth(1)).not.toHaveClass(/\btx\b/);
  });

  test('out of band frequency is labelled', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.slices[0].frequencyHz = 12345678;
    dev.radio.slices[0].band = '';
    dev.push();
    await expect(page.locator('#slices .sl').nth(0).locator('.band')).toHaveText('out of band');
  });

  test('slice without frequency shows a dash and no band', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.slices[0].hasFrequency = false;
    dev.push();
    await expect(page.locator('#slices .sl').nth(0).locator('.freq')).toContainText('-');
    await expect(page.locator('#slices .sl').nth(0).locator('.band')).toBeHidden();
  });

  test('active rules list follows the radio', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#actRule')).toContainText(/Slice A:\s+#1\s+20m\s+14\.000 - 14\.350 MHz/);
    await expect(page.locator('#actRule')).toContainText(/Slice B:\s+#2\s+40m\s+7\.000 - 7\.200 MHz/);
  });

  test('slice without active rule shows "none"', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.slices[0].activeRule = -1;
    dev.push();
    await expect(page.locator('#actRule')).toContainText(/Slice A:\s+none/);
  });

  test('active rule row is highlighted on the rules tab', async ({ app }) => {
    const { page } = app;
    await openTab(page, 'rules');
    await expect(page.locator('#rules tr.act')).toHaveCount(2);
  });

  test('slice cards disappear when slices close', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.slices = [dev.radio.slices[0]];
    dev.push();
    await expect(page.locator('#slices .sl')).toHaveCount(1);
    dev.radio.slices = [];
    dev.push();
    await expect(page.locator('#slices .sl')).toHaveCount(0);
    await expect(page.locator('#noSlice')).toBeVisible();
    await expect(page.locator('#noSliceText')).toHaveText('No slice open');
    await expect(page.locator('#actRule')).toHaveText('none');
  });

  test('disconnected radio shows its link state', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.link = 'disconnected';
    dev.push();
    await expect(page.locator('#noSliceText')).toHaveText('FlexRadio disconnected');
    await expect(page.locator('#hdrLink')).toHaveClass(/disconnected/);
    await expect(page.locator('#slices .sl')).toHaveCount(0);
  });

  test('connecting radio gets the orange badge', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.link = 'connecting';
    dev.push();
    await expect(page.locator('#hdrLink')).toHaveClass(/connecting/);
  });

  test('a different radio source is displayed', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.source = 'Other';
    dev.radio.tag = 'OTH';
    dev.push();
    await expect(page.locator('#srcTag')).toHaveText('OTH');
    await expect(page.locator('#hdrLink')).toHaveText('Other connected');
  });
});

test.describe('hotswitch protect', () => {
  test('PTT dots are shown and light up while transmitting', async ({ app }) => {
    const { page, dev } = app;
    await expect(page.locator('#slices .ptt').first()).toBeVisible();
    await expect(page.locator('#slices .ptt.on')).toHaveCount(0);
    dev.radio.ptt = true;
    dev.push();
    await expect(page.locator('#slices .ptt.on')).toHaveCount(1);
  });

  test('PTT dots are hidden when protection is off', async ({ app }) => {
    const { page, dev } = app;
    dev.hotSwitch.enabled = false;
    dev.push();
    await expect(page.locator('#slices .ptt').first()).toBeHidden();
  });

  test('holding banner appears when a rule was held back', async ({ app }) => {
    const { page, dev } = app;
    await expect(page.locator('#hotSwitch')).toBeHidden();
    dev.hotSwitch.holding = true;
    dev.push();
    await expect(page.locator('#hotSwitch')).toBeVisible();
    await expect(page.locator('#hotSwitch')).toContainText('PTT is pressed');
  });

  test('holding banner stays hidden when protection is off', async ({ app }) => {
    const { page, dev } = app;
    dev.hotSwitch = { enabled: false, holding: true };
    dev.push();
    await expect(page.locator('#hotSwitch')).toBeHidden();
  });
});

test.describe('warnings', () => {
  test('no warning is shown in normal operation', async ({ app }) => {
    await expect(app.page.locator('#slices .ptt').first()).toBeVisible();
    await expect(app.page.locator('#switchFault')).toBeHidden();
    await expect(app.page.locator('#saveFailed')).toBeHidden();
  });

  test('a failed ON call is shown with rule, reason and URL', async ({ app }) => {
    const { page, dev } = app;
    dev.switchFault = dev.makeFire({ rule: 1, ok: false, code: 0, error: 'timeout', url: 'http://10.0.0.5/40m', tries: 2 });
    dev.push();
    await expect(page.locator('#switchFault')).toBeVisible();
    await expect(page.locator('#switchFaultText')).toContainText('Rule #2 ON was called twice without success (timeout): http://10.0.0.5/40m.');
    await expect(page.locator('#switchFaultText')).toContainText('probably not switched as the active rule says');
  });

  test('a failed OFF call says that the device is still switched as before', async ({ app }) => {
    const { page, dev } = app;
    dev.switchFault = dev.makeFire({ rule: 0, off: true, ok: false, code: 500, url: 'http://10.0.0.5/off', tries: 2 });
    dev.push();
    await expect(page.locator('#switchFaultText')).toContainText('Rule #1 OFF was called twice without success (HTTP 500): http://10.0.0.5/off.');
    await expect(page.locator('#switchFaultText')).toContainText('The ON URL of the new rule was not called');
  });

  test('a fault of a rule that was removed meanwhile is still shown', async ({ app }) => {
    const { page, dev } = app;
    dev.switchFault = dev.makeFire({ rule: -1, ok: false, code: 404, tries: 1 });
    dev.push();
    await expect(page.locator('#switchFaultText')).toContainText('A removed rule ON failed (HTTP 404)');
  });

  test('the warning goes when the next switch succeeds', async ({ app }) => {
    const { page, dev } = app;
    dev.switchFault = dev.makeFire({ ok: false, code: 0, error: 'timeout', tries: 2 });
    dev.push();
    await expect(page.locator('#switchFault')).toBeVisible();
    dev.switchFault = null;
    dev.push();
    await expect(page.locator('#switchFault')).toBeHidden();
  });

  test('a failed save is shown until saving works again', async ({ app }) => {
    const { page, dev } = app;
    dev.saveFailed = true;
    dev.push();
    await expect(page.locator('#saveFailed')).toBeVisible();
    await expect(page.locator('#saveFailed')).toContainText('could not write its settings or rules');
    dev.saveFailed = false;
    dev.push();
    await expect(page.locator('#saveFailed')).toBeHidden();
  });
});

test.describe('fired URLs', () => {
  test('shows "nothing fired yet" when the log is empty', async ({ app }) => {
    await expect(app.page.locator('#fires')).toHaveText('nothing fired yet');
  });

  test('a fire reported while the list is loading is not lost', async ({ app }) => {
    const { page, dev } = app;
    await expect(page.locator('#fires')).toHaveText('nothing fired yet');
    // Hold the first reload with the data of its request time, report a second fire meanwhile.
    let release;
    const gate = new Promise(r => { release = r; });
    let held = false;
    await page.route('**/api/fires', async route => {
      if (held) return route.fallback();
      held = true;
      const stale = JSON.stringify({ ...dev.fires });
      await gate;
      return route.fulfill({ contentType: 'application/json', body: stale });
    });
    const fire = url => { dev.fires.recent = [dev.makeFire({ url, atUptimeS: 990 + dev.fireSeq }), ...dev.fires.recent]; dev.fireSeq++; dev.push(); };
    fire('http://10.0.0.1/first');
    await expect.poll(() => held).toBe(true);
    fire('http://10.0.0.1/second');
    release();
    await expect(page.locator('#fires > div')).toHaveCount(2);
  });

  test.describe('with history', () => {
    test.use(withDevice(dev => {
        dev.fires.recent = [
          dev.makeFire({ atUptimeS: 970 }),
          dev.makeFire({ off: true, rule: 1, slice: 'B', url: 'http://10.0.0.5/off', ok: false, code: 500, atUptimeS: 400, ms: 80 }),
          dev.makeFire({ rule: 2, slice: 'A', url: 'http://x/y', ok: false, code: 0, error: 'timeout', atUptimeS: 0, ms: 3000 }),
          dev.makeFire({ rule: 0, ok: false, code: 0, error: 'skipped: hotswitch protect', atUptimeS: 999 }),
        ];
    }));

    test('lists recent fires with age, rule and result', async ({ app }) => {
      const rows = app.page.locator('#fires > div');
      await expect(rows).toHaveCount(4);
      await expect(rows.nth(0)).toContainText(/30 s ago\s+·\s+Slice A\s+·\s+#1 ON\s+·\s+HTTP 200, 35 ms/);
      await expect(rows.nth(0).locator('.u')).toHaveText(RELAY + '/set1/0/1');
      await expect(rows.nth(0).locator('.dot')).not.toHaveClass(/bad/);
    });

    test('failed fires are marked and described', async ({ app }) => {
      const rows = app.page.locator('#fires > div');
      await expect(rows.nth(1)).toContainText(/10 min ago\s+·\s+Slice B\s+·\s+#2 OFF\s+·\s+failed: HTTP 500, 80 ms/);
      await expect(rows.nth(1).locator('.dot')).toHaveClass(/bad/);
      await expect(rows.nth(2)).toContainText('16 min ago');
      await expect(rows.nth(2)).toContainText('failed: timeout, 3000 ms');
    });

    test('skipped fires show the reason only', async ({ app }) => {
      await expect(app.page.locator('#fires > div').nth(3)).toContainText('skipped: hotswitch protect');
    });

    test('a call that needed its repeat says so', async ({ app }) => {
      const { page, dev } = app;
      dev.fires.recent = [
        dev.makeFire({ tries: 2 }),
        dev.makeFire({ ok: false, code: 0, error: 'timeout', ms: 3000, tries: 2 }),
      ];
      dev.fireSeq = 2;
      dev.push();
      const rows = page.locator('#fires > div');
      await expect(rows).toHaveCount(2);
      await expect(rows.nth(0)).toContainText('HTTP 200, 35 ms, 2nd try');
      await expect(rows.nth(1)).toContainText('failed: timeout, 3000 ms, 2nd try');
    });

    test('a changed fire sequence reloads the history', async ({ app }) => {
      const { page, dev } = app;
      dev.fires.recent = [dev.makeFire({ rule: 1, slice: 'B', atUptimeS: 990 })];
      dev.fireSeq = 2;
      dev.push();
      await expect(page.locator('#fires > div')).toHaveCount(1);
      await expect(page.locator('#fires > div').first()).toContainText('Slice B');
    });
  });

  test('hours are shown for old entries', async ({ app }) => {
    const { page, dev } = app;
    dev.uptimeS = 10000;
    dev.fires.recent = [dev.makeFire({ atUptimeS: 100 })];
    dev.fireSeq = 5;
    dev.push();
    await expect(page.locator('#fires')).toContainText('2 h 45 min ago');
  });
});
