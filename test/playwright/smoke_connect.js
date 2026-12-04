const { chromium } = require('playwright');

(async () => {
  const BASE = 'http://localhost:18000';
  const browser = await chromium.launch({ headless: true });
  const page = await browser.newPage();
  const errors = [];
  page.on('pageerror', err => errors.push('PAGE ERROR: ' + err.message));
  page.on('console', msg => { if (msg.type() === 'error') errors.push('CONSOLE: ' + msg.text()); });

  console.log('-> GET /status (JSON API)');
  const statusRes = await page.request.get(BASE + '/status');
  console.log('   status:', statusRes.status());
  const status = await statusRes.json();
  console.log('   pumpState:', status.pumpState, '| mock:', status.mock, '| tunnel:', status.tunnel, '| version:', status.version, '| voltage:', status.voltage, 'V current:', status.current, 'A');

  console.log('-> GET / (Control page)');
  const r1 = await page.request.get(BASE + '/');
  console.log('   status:', r1.status());

  console.log('-> Navigate browser to / and wait for statusBig');
  await page.goto(BASE + '/', { waitUntil: 'domcontentloaded', timeout: 30000 });
  await page.waitForFunction(() => {
    const el = document.getElementById('statusBig');
    return el && el.textContent.trim() !== '' && el.textContent.trim() !== 'Waiting for status…';
  }, { timeout: 15000 });
  const big = await page.textContent('#statusBig');
  console.log('   statusBig:', big.trim());

  console.log('\nERRORS:', errors.length ? errors.join('\n  ') : 'none');
  await browser.close();
  process.exit(errors.length ? 1 : 0);
})();
