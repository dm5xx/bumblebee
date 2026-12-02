const { defineConfig } = require('@playwright/test');
module.exports = defineConfig({
  testDir: './tests',
  fullyParallel: true,
  use: { browserName: 'chromium', viewport: { width: 1400, height: 900 }, baseURL: 'http://127.0.0.1:4173' },
  webServer: { command: 'node serve.js', url: 'http://127.0.0.1:4173', reuseExistingServer: true },
  reporter: 'dot',
});
