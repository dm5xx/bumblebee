// Low heap (core/HeapGuard, user decision 2026-12-04): the device sheds web load (large POSTs answer 503, no new
// live connections) and, after a planned restart, the page says once why the device restarted.
const { test, expect, openTab, withDevice, fw } = require('./fixtures');

test.describe('planned low-memory restart', () => {
  test('no notice after a normal boot', async ({ app }) => {
    await expect(app.page.locator('#live')).toHaveText('live');
    await expect(app.page.locator('#memRestart')).toBeHidden();
  });

  test.describe('after the restart', () => {
    test.use(withDevice(dev => { dev.lowMemoryRestart = true; }));

    test('says so on every tab until confirmed, and stays confirmed for this boot', async ({ app }) => {
      const { page } = app;
      await expect(page.locator('#memRestart')).toBeVisible();
      await expect(page.locator('#memRestart')).toContainText('memory ran low');
      await openTab(page, 'rules');
      await expect(page.locator('#memRestart')).toBeVisible();
      await page.locator('#memRestartOk').click();
      await expect(page.locator('#memRestart')).toBeHidden();
      await page.reload();
      await expect(page.locator('#live')).toHaveText('live');
      await expect(page.locator('#memRestart')).toBeHidden();
    });

    test('a later restart of the same kind shows the notice again', async ({ app, dev }) => {
      const { page } = app;
      await page.locator('#memRestartOk').click();
      dev.uptimeS = 5;  // booted again, a few minutes later than the confirmed boot
      await page.reload();
      await expect(page.locator('#memRestart')).toBeVisible();
    });
  });
});

test.describe('load shedding', () => {
  const longRules = dev => {
    dev.rules = Array.from({ length: 12 }, (_, i) => ({
      minHz: 1000000 + i * 1000000, maxHz: 1000000 + i * 1000000 + 500000, url: 'http://10.0.0.5/' + 'x'.repeat(60) + i,
      offUrl: '', sliceMask: 1, rxAnt: '', txAnt: '',
    }));
  };

  // The heap runs low while the page is open (its live connection stays).
  test.describe('heap low', () => {
    test.use(withDevice(longRules));
    test.beforeEach(({ app }) => { app.dev.shedding = true; });

    test('saving large rules says the device is busy; nothing is lost in the editor', async ({ app, dev }) => {
      const { page } = app;
      await openTab(page, 'rules');
      await page.locator('#rules input.num').first().fill('1.100');
      await page.locator('#save').click();
      await expect(page.locator('#rulesMsg')).toContainText(fw.shedding.error);
      expect(dev.rules[0].minHz).toBe(1000000);
      await expect(page.locator('#rules input.num').first()).toHaveValue('1.100');
      // Once the heap recovered, the same save goes through.
      dev.shedding = false;
      await page.locator('#save').click();
      await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
      expect(dev.rules[0].minHz).toBe(1100000);
    });

    test('small requests still work', async ({ app }) => {
      const { page } = app;
      await openTab(page, 'connect');
      await page.locator('#saveConn').click();
      await expect(page.locator('#connMsg')).toHaveText('Saved');
    });
  });

  test.describe('heap low at page load', () => {
    test.use({ useClock: true, ...withDevice(dev => { dev.shedding = true; }) });

    test('no live connection: the page polls instead', async ({ app }) => {
      const { page, dev } = app;
      await expect(async () => {
        await page.clock.fastForward(1000);
        await expect(page.locator('#live')).toHaveText('polling', { timeout: 500 });
      }).toPass();
      const before = dev.callsTo('/api/state').length;
      await page.clock.fastForward(1100);
      await expect.poll(() => dev.callsTo('/api/state').length).toBeGreaterThan(before);
    });
  });
});

test.describe('simulation firmware', () => {
  test.use({ simBuild: true });

  test('the low-memory restart can be simulated after a confirmation', async ({ app }) => {
    const { page, dev } = app;
    await openTab(page, 'settings');
    page.once('dialog', d => d.dismiss());
    await page.locator('#simRestart').click();
    expect(dev.callsTo('/api/sim-restart', 'POST')).toHaveLength(0);
    page.once('dialog', d => d.accept());
    await page.locator('#simRestart').click();
    await expect(page.locator('#simMsg')).toHaveText('Restart planned: Bumblebxx restarts at the next quiet moment (5-50 s).');
    expect(dev.restartPlanned).toBe(true);
  });
});

test('a normal firmware page has no restart button', async ({ app }) => {
  await expect(app.page.locator('#simRestart')).toHaveCount(0);
  const html = await (await app.page.request.get('/')).text();
  expect(html).not.toContain('sim-restart');
});
