const { test, expect, withDevice } = require('./fixtures');

test.describe('live connection', () => {
  test('WebSocket connects and the badge says live', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#live')).toHaveText('live');
    await expect(page.locator('#live')).toHaveClass(/connected/);
  });

  test('state pushed over the WebSocket updates the page', async ({ app }) => {
    const { page, dev } = app;
    dev.radio.slices[0].frequencyHz = 14200000;
    dev.push();
    await expect(page.locator('#slices .sl').nth(0).locator('.freq')).toContainText('14.200000');
  });

  test('malformed WebSocket messages are ignored', async ({ app }) => {
    const { page, dev } = app;
    dev.sockets[0].send('not json');
    dev.radio.slices[0].mode = 'CW';
    dev.push();
    await expect(page.locator('#slices .sl').nth(0).locator('.mode')).toHaveText('CW');
    expect(app.errors).toEqual([]);
  });

  test.describe('WebSocket unavailable', () => {
    test.use({ useClock: true, ...withDevice(dev => { dev.wsEnabled = false; }) });

    // The socket is refused first, then the 1 s poll takes over.
    const polling = page => expect(async () => {
      await page.clock.fastForward(1000);
      await expect(page.locator('#live')).toHaveText('polling', { timeout: 500 });
    }).toPass();

    test('falls back to polling /api/state', async ({ app }) => {
      const { page, dev } = app;
      await polling(page);
      await expect(page.locator('#live')).toHaveClass(/connecting/);
      const before = dev.callsTo('/api/state').length;
      dev.radio.slices[0].mode = 'USB';
      await page.clock.fastForward(1100);
      await expect.poll(() => dev.callsTo('/api/state').length).toBeGreaterThan(before);
      await expect(page.locator('#slices .sl').nth(0).locator('.mode')).toHaveText('USB');
    });

    test('shows offline when polling fails', async ({ app }) => {
      const { page, dev } = app;
      await polling(page);
      dev.fail['/api/state'] = 'down';
      await page.clock.fastForward(1100);
      await expect(page.locator('#live')).toHaveText('offline');
      await expect(page.locator('#live')).toHaveClass(/disconnected/);
    });

    // Regression: a poll answer that arrived after the socket reopened switched the badge back to "polling"
    // and overwrote the live state with an older one (flaky "reconnects" tests under load).
    test('a late poll answer does not switch a live socket back to polling', async ({ app }) => {
      const { page, dev } = app;
      await polling(page);
      let release;
      const held = new Promise(r => { release = r; });
      await page.route('**/api/state', async route => {
        const stale = { ...dev.state(), radios: [{ ...dev.state().radios[0], slices: [{ ...dev.radio.slices[0], mode: 'STALE' }] }] };
        await held;
        await route.fulfill({ json: stale });
      });
      dev.wsEnabled = true;
      await page.clock.fastForward(5100);  // polls go out and are held; the socket reconnects
      await expect(page.locator('#live')).toHaveText('live');
      dev.radio.slices[0].mode = 'CW';
      dev.push();
      await expect(page.locator('#slices .sl').nth(0).locator('.mode')).toHaveText('CW');
      const answered = page.waitForResponse('**/api/state');
      release();
      await answered;
      await page.waitForTimeout(300);
      await expect(page.locator('#live')).toHaveText('live');
      await expect(page.locator('#slices .sl').nth(0).locator('.mode')).toHaveText('CW');
    });

    test('reconnects the WebSocket after 5 seconds', async ({ app }) => {
      const { page, dev } = app;
      await polling(page);
      dev.wsEnabled = true;
      await page.clock.fastForward(5100);
      await expect(page.locator('#live')).toHaveText('live');
    });
  });

  test.describe('dropping connection', () => {
    test.use({ useClock: true });

    test('closing the socket switches to polling and later reconnects', async ({ app }) => {
      const { page, dev } = app;
      await expect(page.locator('#live')).toHaveText('live');
      dev.closeSockets();
      await page.clock.fastForward(1100);
      await expect(page.locator('#live')).toHaveText('polling');
      await page.clock.fastForward(5100);
      await expect(page.locator('#live')).toHaveText('live');
    });

    test('a silent socket is closed after 5 seconds', async ({ app }) => {
      const { page } = app;
      await expect(page.locator('#live')).toHaveText('live');
      await page.clock.fastForward(5100);
      await expect(page.locator('#live')).not.toHaveText('live');
    });

    test('a silent socket is left at once: the page polls and reconnects', async ({ app }) => {
      const { page, dev } = app;
      await expect(page.locator('#live')).toHaveText('live');
      const polls = dev.callsTo('/api/state').length;
      await page.clock.fastForward(5100);
      await expect(page.locator('#live')).toHaveText(/^(reconnecting|polling)$/);
      await page.clock.fastForward(1100);
      await expect(page.locator('#live')).toHaveText('polling');
      expect(dev.callsTo('/api/state').length).toBeGreaterThan(polls);
      await page.clock.fastForward(4000);
      await expect(page.locator('#live')).toHaveText('live');
    });
  });
});
