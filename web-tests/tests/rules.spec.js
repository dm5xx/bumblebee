const { test, expect, openTab, withDevice, ruleRows, hintOf, fw, fmtShort } = require('./fixtures');
const { RELAY } = require('../mock/device');

// Cells of rule row i.
const cell = (page, i) => {
  const row = ruleRows(page).nth(i);
  return {
    row,
    from: row.locator('input.num').nth(0),
    to: row.locator('input.num').nth(1),
    url: row.locator('td.wu input').nth(0),
    off: row.locator('td.wu input').nth(1),
    slice: s => row.locator('.sls input').nth(s),
    band: row.locator('td.bo select'),
    rx: row.locator('select.rxs'),
    tx: row.locator('select.txs'),
    onBtn: row.locator('button.f').nth(0),
    offBtn: row.locator('button.f').nth(1),
    del: row.locator('button.d').last(),
    info: row.locator('.info'),
  };
};

test.beforeEach(async ({ app }) => {
  await openTab(app.page, 'rules');
  await expect(app.page.locator('#count')).toHaveText(/\/ /);
});

test.describe('loading', () => {
  test('rules are listed with their values', async ({ app }) => {
    const { page } = app;
    await expect(ruleRows(page)).toHaveCount(2);
    const r1 = cell(page, 0), r2 = cell(page, 1);
    await expect(r1.from).toHaveValue('14.000');
    await expect(r1.to).toHaveValue('14.350');
    await expect(r1.url).toHaveValue('[relay]/set1/0/1');
    await expect(r1.off).toHaveValue('[relay]/set1/0/0');
    await expect(r1.slice(0)).toBeChecked();
    await expect(r1.slice(1)).not.toBeChecked();
    await expect(r2.from).toHaveValue('7.000');
    await expect(r2.slice(0)).toBeChecked();
    await expect(r2.slice(1)).toBeChecked();
    await expect(r2.slice(2)).not.toBeChecked();
    await expect(page.locator('#count')).toHaveText('2 / ' + fw.limits.maxRules);
  });

  test('one checkbox per slice', async ({ app }) => {
    await expect(cell(app.page, 0).row.locator('.sls input')).toHaveCount(fw.limits.sliceCount);
  });

  test('in frequency mode the band column is hidden and help explains ranges', async ({ app }) => {
    const { page } = app;
    await expect(cell(page, 0).band).toBeHidden();
    await expect(page.locator('#rulesHelp')).toContainText('Frequencies in MHz');
  });

  test('URL inputs are limited to the device maximum and show the expanded URL', async ({ app }) => {
    const r1 = cell(app.page, 0);
    await expect(r1.url).toHaveAttribute('maxlength', String(fw.limits.maxUrlLength));
    await expect(r1.url).toHaveAttribute('title', RELAY + '/set1/0/1');
    await expect(r1.off).toHaveAttribute('title', RELAY + '/set1/0/0');
  });

  test('antenna lists come from the radio', async ({ app }) => {
    const r2 = cell(app.page, 1);
    await expect(r2.rx.locator('option')).toHaveText(['Any', 'ANT1', 'ANT2']);
    await expect(r2.tx.locator('option')).toHaveText(['Any', 'ANT1', 'ANT2']);
    await expect(r2.rx).toHaveValue('ANT1');
    await expect(r2.tx).toHaveValue('');
  });

  test('a loading error is shown', async ({ page, dev }) => {
    dev.fail['/api/rules'] = 'flash busy';
    // No state either: the first state would re-render the table and clear the message.
    dev.fail['/api/state'] = 'down';
    dev.wsEnabled = false;
    await dev.install(page);
    await page.goto('/');
    await openTab(page, 'rules');
    await expect(page.locator('#rulesMsg')).toHaveText('Loading rules failed: flash busy');
    await expect(page.locator('#rulesMsg')).toHaveClass(/err/);
  });
});

test.describe('empty and limits', () => {
  test.describe('no rules', () => {
    test.use(withDevice(dev => { dev.rules = []; }));
    test('shows a hint, Clear is disabled', async ({ app }) => {
      const { page } = app;
      await expect(page.locator('#rules')).toContainText('No rules. Press Default');
      await expect(page.locator('#clear')).toBeDisabled();
      await expect(page.locator('#count')).toHaveText('0 / ' + fw.limits.maxRules);
    });
  });

  test.describe('rule limit reached', () => {
    test.use(withDevice(dev => { dev.maxRules = 2; }));
    test('Add is disabled', async ({ app }) => {
      await expect(app.page.locator('#add')).toBeDisabled();
      await expect(app.page.locator('#count')).toHaveText('2 / 2');
    });
  });
});

test.describe('editing', () => {
  test('Add rule appends an incomplete rule that blocks saving', async ({ app }) => {
    const { page } = app;
    await page.locator('#add').click();
    await expect(ruleRows(page)).toHaveCount(3);
    await expect(page.locator('#count')).toHaveText('3 / ' + fw.limits.maxRules);
    await expect(hintOf(page, 2)).toContainText('enter "from" frequency');
    await expect(hintOf(page, 2)).toContainText('enter "to" frequency');
    await expect(ruleRows(page).nth(2)).toHaveClass(/bad/);
    await expect(page.locator('#save')).toBeDisabled();
    await expect(page.locator('#rulesMsg')).toHaveText('1 rule has conflicts. Fix the marked rules to save.');
    await expect(page.locator('#rulesMsg')).toHaveClass(/err/);
  });

  test('a completed rule can be saved and shows "Unsaved changes"', async ({ app }) => {
    const { page } = app;
    await page.locator('#add').click();
    const r = cell(page, 2);
    await r.from.fill('3.5');
    await r.to.fill('3.8');
    await expect(page.locator('#save')).toBeEnabled();
    await expect(page.locator('#rulesMsg')).toHaveText('Unsaved changes');
    await expect(page.locator('#rulesMsg')).toHaveClass(/warn/);
  });

  test('comma works as decimal separator', async ({ app }) => {
    const { page } = app;
    await page.locator('#add').click();
    const r = cell(page, 2);
    await r.from.fill('3,5');
    await r.to.fill('3,8');
    await expect(r.from).not.toHaveClass(/bad-in/);
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('invalid frequency is marked', async ({ app }) => {
    const { page } = app;
    await cell(page, 0).from.fill('abc');
    await expect(hintOf(page, 0)).toContainText('invalid "from" frequency');
    await expect(cell(page, 0).from).toHaveClass(/bad-in/);
    await expect(page.locator('#save')).toBeDisabled();
  });

  test('"from" must be lower than "to"', async ({ app }) => {
    const { page } = app;
    await cell(page, 0).from.fill('15');
    await expect(hintOf(page, 0)).toContainText('"from" must be lower than "to"');
    await expect(cell(page, 0).from).toHaveClass(/bad-in/);
    await expect(cell(page, 0).to).toHaveClass(/bad-in/);
  });

  test('overlapping ranges on a shared slice are rejected on both rules', async ({ app }) => {
    const { page } = app;
    await cell(page, 1).from.fill('14.1');
    await cell(page, 1).to.fill('14.2');
    await expect(hintOf(page, 1)).toContainText('overlaps #1 on slice A');
    await expect(hintOf(page, 0)).toContainText('overlaps #2 on slice A');
    await expect(ruleRows(page).nth(0)).toHaveClass(/bad/);
    await expect(ruleRows(page).nth(1)).toHaveClass(/bad/);
    await expect(page.locator('#save')).toBeDisabled();
    await expect(page.locator('#rulesMsg')).toHaveText('2 rules have conflicts. Fix the marked rules to save.');
  });

  test('ranges may overlap on a shared slice when the antennas differ', async ({ app }) => {
    const { page } = app;
    // Rule 2 has RX ANT1 and TX "Any"; rule 1 has "Any" for both, which matches every antenna.
    await cell(page, 1).from.fill('14.1');
    await cell(page, 1).to.fill('14.2');
    await expect(hintOf(page, 0)).toContainText('overlaps #2 on slice A');
    await cell(page, 0).rx.selectOption('ANT2');
    await expect(hintOf(page, 0)).toBeHidden();
    await expect(hintOf(page, 1)).toBeHidden();
    await expect(page.locator('#save')).toBeEnabled();
    // Same RX antenna: both rules could match at once, also when only one of them names a TX antenna.
    await cell(page, 0).rx.selectOption('ANT1');
    await expect(hintOf(page, 0)).toContainText('overlaps #2 on slice A');
    await cell(page, 0).tx.selectOption('ANT1');
    await expect(hintOf(page, 0)).toContainText('overlaps #2 on slice A');
    await expect(page.locator('#save')).toBeDisabled();
    // Two different TX antennas alone are enough.
    await cell(page, 1).tx.selectOption('ANT2');
    await expect(hintOf(page, 0)).toBeHidden();
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('the explanation of the rules is folded until asked for', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#rulesHelp')).toBeHidden();
    await page.locator('details.help summary', { hasText: 'How rules work' }).click();
    await expect(page.locator('#rulesHelp')).toBeVisible();
    await expect(page.locator('#rulesHelp')).toContainText('ON URL');
  });

  test('unchecking the shared slice resolves the overlap', async ({ app }) => {
    const { page } = app;
    await cell(page, 1).from.fill('14.1');
    await cell(page, 1).to.fill('14.2');
    await expect(page.locator('#save')).toBeDisabled();
    await cell(page, 1).slice(0).uncheck();
    await expect(page.locator('#save')).toBeEnabled();
    await expect(hintOf(page, 0)).toBeHidden();
  });

  test('invalid ON URL is rejected', async ({ app }) => {
    const { page } = app;
    await cell(page, 1).url.fill('ftp://host/x');
    await expect(hintOf(page, 1)).toContainText('ON URL must look like http://host/path');
    await expect(page.locator('#save')).toBeDisabled();
  });

  test('invalid OFF URL mentions the expanded form', async ({ app, dev }) => {
    const { page } = app;
    dev.placeholders[0].value = 'ftp://h';
    await page.reload();
    await openTab(page, 'rules');
    await cell(page, 1).off.fill('[relay]/x');
    await expect(hintOf(page, 1)).toContainText('OFF URL must look like http://host/path (is ftp://h/x)');
  });

  test('unknown placeholder is rejected', async ({ app }) => {
    const { page } = app;
    await cell(page, 1).url.fill('[nope]/x');
    await expect(hintOf(page, 1)).toContainText('ON URL: unknown placeholder [nope]');
  });

  test('a lone "[" is rejected', async ({ app }) => {
    const { page } = app;
    await cell(page, 1).url.fill('http://a/[x');
    await expect(hintOf(page, 1)).toContainText('"[" without "]"');
  });

  test('too long expanded URL is rejected', async ({ app, dev }) => {
    const { page } = app;
    dev.placeholders[0].value = 'http://' + 'a'.repeat(95);
    await page.reload();
    await openTab(page, 'rules');
    await cell(page, 1).url.fill('[relay][relay][relay]');
    await expect(hintOf(page, 1)).toContainText('longer than ' + fw.limits.maxExpandedUrlLength + ' characters');
  });

  test('OFF URL without ON URL is only a warning', async ({ app }) => {
    const { page } = app;
    await cell(page, 1).url.fill('');
    await cell(page, 1).off.fill('http://x/off');
    await expect(hintOf(page, 1)).toContainText('OFF URL without ON URL is never called');
    await expect(hintOf(page, 1)).toHaveClass(/warn/);
    await expect(page.locator('#save')).toBeEnabled();
    await expect(page.locator('#rulesMsg')).toHaveText('Unsaved changes (1 with hints)');
  });

  test('a rule without slices warns that it never fires', async ({ app }) => {
    const { page } = app;
    await cell(page, 0).slice(0).uncheck();
    await expect(hintOf(page, 0)).toContainText('no slice checked, never fires');
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('delete removes the rule', async ({ app }) => {
    const { page } = app;
    await cell(page, 0).del.click();
    await expect(ruleRows(page)).toHaveCount(1);
    await expect(cell(page, 0).from).toHaveValue('7.000');
    await expect(page.locator('#count')).toHaveText('1 / ' + fw.limits.maxRules);
    await expect(page.locator('#rulesMsg')).toHaveText('Unsaved changes');
  });

  test('Clear removes all rules', async ({ app }) => {
    const { page } = app;
    await page.locator('#clear').click();
    await expect(ruleRows(page)).toHaveCount(0);
    await expect(page.locator('#rules')).toContainText('No rules.');
    await expect(page.locator('#clear')).toBeDisabled();
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('Default asks first and creates one rule per band', async ({ app }) => {
    const { page } = app;
    let message = '';
    page.once('dialog', d => { message = d.message(); d.dismiss(); });
    await page.locator('#defaults').click();
    await expect(ruleRows(page)).toHaveCount(2);
    expect(message).toBe('Replace the 2 rules with one rule per band?');

    page.once('dialog', d => d.accept());
    await page.locator('#defaults').click();
    const bands = fw.bands;
    await expect(ruleRows(page)).toHaveCount(bands.length);
    await expect(cell(page, 0).from).toHaveValue(fmtShort(bands[0].minHz));
    await expect(cell(page, 0).to).toHaveValue(fmtShort(bands[0].maxHz));
    await expect(cell(page, bands.length - 1).to).toHaveValue(fmtShort(bands[bands.length - 1].maxHz));
  });

  test('Default does not ask when there are no rules', async ({ app }) => {
    const { page } = app;
    await page.locator('#clear').click();
    let asked = false;
    page.on('dialog', d => { asked = true; d.dismiss(); });
    await page.locator('#defaults').click();
    await expect(ruleRows(page)).toHaveCount(fw.bands.length);
    expect(asked).toBe(false);
  });

  test('antenna selection marks the rules as changed', async ({ app }) => {
    const { page } = app;
    await cell(page, 0).tx.selectOption('ANT2');
    await expect(page.locator('#rulesMsg')).toHaveText('Unsaved changes');
  });

  test('an antenna the radio does not report stays selectable', async ({ app, dev }) => {
    const { page } = app;
    dev.rules[1].rxAnt = 'ANT9';
    await page.reload();
    await openTab(page, 'rules');
    await expect(cell(page, 1).rx.locator('option')).toHaveText(['Any', 'ANT1', 'ANT2', 'ANT9 (not reported)']);
    await expect(cell(page, 1).rx).toHaveValue('ANT9');
  });

  test('while there are unsaved edits the active rule is shown without details', async ({ app, dev }) => {
    const { page } = app;
    await cell(page, 0).url.fill('http://changed/');
    dev.push();
    await expect(page.locator('#actRule div').first()).toHaveText(/^Slice A:\s+#1$/);
    await expect(page.locator('#rules tr.act')).toHaveCount(0);
  });
});

test.describe('saving', () => {
  test('sends placeholders and rules in device format', async ({ app, dev }) => {
    const { page } = app;
    await cell(page, 1).slice(2).check();
    await cell(page, 1).tx.selectOption('ANT2');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    await expect(page.locator('#rulesMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/rules')).toEqual({
      placeholders: [{ name: 'relay', value: RELAY }],
      rules: [
        { minHz: 14000000, maxHz: 14350000, url: '[relay]/set1/0/1', offUrl: '[relay]/set1/0/0', sliceMask: 1, rxAnt: '', txAnt: '', run: '', role: '' },
        { minHz: 7000000, maxHz: 7200000, url: 'http://10.0.0.5/40m', offUrl: '', sliceMask: 7, rxAnt: 'ANT1', txAnt: 'ANT2', run: '', role: '' },
      ],
    });
  });

  test('reloads the rules afterwards', async ({ app, dev }) => {
    const { page } = app;
    const before = dev.callsTo('/api/rules', 'GET').length;
    await cell(page, 0).to.fill('14.3');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.callsTo('/api/rules', 'GET').length).toBeGreaterThan(before);
    await expect(cell(page, 0).to).toHaveValue('14.300');
  });

  test('a device error is displayed', async ({ app, dev }) => {
    const { page } = app;
    dev.fail['POST /api/rules'] = 'rule 2 conflicts';
    await cell(page, 0).to.fill('14.3');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('rule 2 conflicts');
    await expect(page.locator('#rulesMsg')).toHaveClass(/err/);
  });

  test('nothing is sent while the rules have errors', async ({ app, dev }) => {
    const { page } = app;
    await cell(page, 0).from.fill('x');
    await page.locator('#save').click({ force: true });
    expect(dev.callsTo('/api/rules', 'POST')).toHaveLength(0);
  });
});

test.describe('manual fire', () => {
  test('ON calls the expanded URL', async ({ app, dev }) => {
    const { page } = app;
    await cell(page, 0).onBtn.click();
    await expect(page.locator('#rulesMsg')).toHaveText('Fired ' + RELAY + '/set1/0/1');
    await expect(page.locator('#rulesMsg')).toHaveClass(/ok/);
    expect(dev.lastBody('/api/fire')).toEqual({ url: RELAY + '/set1/0/1' });
  });

  test('OFF calls the OFF URL', async ({ app, dev }) => {
    await cell(app.page, 0).offBtn.click();
    await expect(app.page.locator('#rulesMsg')).toHaveText('Fired ' + RELAY + '/set1/0/0');
    expect(dev.lastBody('/api/fire')).toEqual({ url: RELAY + '/set1/0/0' });
  });

  test('buttons are disabled for empty URLs and follow edits', async ({ app }) => {
    const { page } = app;
    await expect(cell(page, 1).offBtn).toBeDisabled();
    await expect(cell(page, 1).onBtn).toBeEnabled();
    await cell(page, 1).off.fill('http://x/off');
    await expect(cell(page, 1).offBtn).toBeEnabled();
    await cell(page, 1).url.fill('');
    await expect(cell(page, 1).onBtn).toBeDisabled();
  });

  test('device errors are shown', async ({ app, dev }) => {
    dev.fail['/api/fire'] = 'target unreachable';
    await cell(app.page, 0).onBtn.click();
    await expect(app.page.locator('#rulesMsg')).toHaveText('target unreachable');
    await expect(app.page.locator('#rulesMsg')).toHaveClass(/err/);
  });

  test('an unknown placeholder is reported without calling the device', async ({ app, dev }) => {
    const { page } = app;
    await cell(page, 1).url.fill('[zzz]/on');
    await cell(page, 1).onBtn.click();
    await expect(page.locator('#rulesMsg')).toContainText('unknown placeholder [zzz]');
    expect(dev.callsTo('/api/fire')).toHaveLength(0);
  });
});

test.describe('fire info icon', () => {
  test.use(withDevice(dev => {
    dev.fires.urls = {
      [RELAY + '/set1/0/1']: dev.makeFire(),
      [RELAY + '/set1/0/0']: dev.makeFire({ url: RELAY + '/set1/0/0', off: true, ok: false, code: 503, atUptimeS: 900, ms: 12 }),
    };
  }));

  test('is green when the last call worked, red when one failed, grey when never fired', async ({ app }) => {
    const { page } = app;
    // rule 1: ON ok but OFF failed -> bad; rule 2: nothing fired -> plain
    await expect(cell(page, 0).info).toHaveClass(/bad/);
    await expect(cell(page, 1).info).not.toHaveClass(/ok|bad/);
  });

  test('tooltip and detail text describe both URLs', async ({ app }) => {
    const { page } = app;
    const info = cell(page, 0).info;
    await expect(info).toHaveAttribute('title', /ON: last fired 30 s ago by slice A, HTTP 200, 35 ms/);
    await expect(info).toHaveAttribute('title', /OFF: last fired 1 min ago by slice A, failed: HTTP 503, 12 ms/);
    await expect(page.locator('#rules tr.hintrow').nth(0)).toBeHidden();
    await info.click();
    await expect(page.locator('#rules tr.hintrow').nth(0)).toBeVisible();
    await expect(page.locator('#rules tr.hintrow .fi').nth(0)).toContainText('ON: last fired 30 s ago');
    await info.click();
    await expect(page.locator('#rules tr.hintrow').nth(0)).toBeHidden();
  });

  test('rule without fires says so', async ({ app }) => {
    const { page } = app;
    await expect(cell(page, 1).info).toHaveAttribute('title', /ON: not fired since the device started\nOFF: no URL/);
  });

  test('an ok fire gives a green icon', async ({ app, dev }) => {
    const { page } = app;
    delete dev.fires.urls[RELAY + '/set1/0/0'];
    dev.fireSeq = 9;
    dev.push();
    await expect(cell(page, 0).info).toHaveClass(/ok/);
  });
});

test.describe('radio that only reports the band', () => {
  test.use(withDevice(dev => {
    dev.frequencyRules = false;
    dev.rules = [{ minHz: 14000000, maxHz: 14350000, url: 'http://10.0.0.5/20m', offUrl: '', sliceMask: 1, rxAnt: '', txAnt: '' }];
    dev.radio.slices.forEach(s => { s.hasFrequency = false; });
  }));

  test('hides frequency columns and shows the band column', async ({ app }) => {
    const { page } = app;
    await expect(page.locator('#rulesCard')).toHaveClass(/nofreq/);
    await expect(cell(page, 0).band).toBeVisible();
    await expect(cell(page, 0).from).toBeHidden();
    await expect(cell(page, 0).band).toHaveValue('20m');
    await expect(cell(page, 0).band.locator('option')).toHaveText(fw.bands.map(b => b.name));
    await expect(page.locator('#rulesHelp')).toContainText('only reports the band');
  });

  test('Add rule takes the first free band', async ({ app }) => {
    const { page } = app;
    await page.locator('#add').click();
    await expect(ruleRows(page)).toHaveCount(2);
    await expect(cell(page, 1).band).toHaveValue(fw.bands[0].name);
    await expect(page.locator('#save')).toBeEnabled();
  });

  test('Add is disabled when every band has a rule', async ({ app }) => {
    const { page } = app;
    page.once('dialog', d => d.accept());
    await page.locator('#defaults').click();
    await expect(ruleRows(page)).toHaveCount(fw.bands.length);
    await expect(page.locator('#add')).toBeDisabled();
  });

  test('choosing another band changes the range', async ({ app, dev }) => {
    const { page } = app;
    await cell(page, 0).band.selectOption('40m');
    await page.locator('#save').click();
    await expect(page.locator('#rulesMsg')).toHaveText('Rules saved');
    expect(dev.lastBody('/api/rules').rules[0]).toMatchObject({ minHz: 7000000, maxHz: 7200000 });
  });

  test('slice cards show no frequency', async ({ app }) => {
    await openTab(app.page, 'status');
    await expect(app.page.locator('#slices .sl').first().locator('.freq')).toContainText('-');
  });

  test.describe('rule that is not a band', () => {
    test.use(withDevice(dev => {
      dev.frequencyRules = false;
      dev.rules = [{ minHz: 14000000, maxHz: 14300000, url: '', offUrl: '', sliceMask: 1, rxAnt: '', txAnt: '' }];
    }));
    test('is flagged', async ({ app }) => {
      await expect(hintOf(app.page, 0)).toContainText('choose a band');
      await expect(app.page.locator('#save')).toBeDisabled();
    });
  });
});
