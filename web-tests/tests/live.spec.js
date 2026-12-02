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
  });
});
