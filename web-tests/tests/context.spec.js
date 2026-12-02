// The generated code index (.claude/context/code-index.md) must match the code base, so assistants can rely on it.
const { test, expect } = require('@playwright/test');
const { spawnSync } = require('child_process');
const path = require('path');

test('code index is up to date', () => {
  const script = path.resolve(__dirname, '../../tools/gen_context.py');
  const run = spawnSync('python', [script, '--check'], { encoding: 'utf8' });
  test.skip(run.error !== undefined, 'python not available');
  expect(run.stdout + run.stderr, 'run: python tools/gen_context.py').toBe('');
  expect(run.status).toBe(0);
});
