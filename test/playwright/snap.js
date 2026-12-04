const { chromium } = require('playwright');
const BASE = process.argv[2] || 'http://localhost:18000';
(async () => {
  const browser = await chromium.launch({ headless: true });
  const page = await browser.newPage({ viewport: { width: 390, height: 844 } });
  await page.request.post(BASE + '/settings/api?mock=0');
  await page.request.post(BASE + '/control?action=reset');
  await page.waitForTimeout(1500);
  const pages = ['/', '/dashboard', '/settings', '/data'];
  for (const p of pages) {
    await page.goto(BASE + p, { timeout: 30000, waitUntil: 'domcontentloaded' });
    await page.waitForTimeout(3000);
    await page.screenshot({ path: '/tmp/opencode/snap_' + p.replace('/', '') + '.png', fullPage: true });
    console.log('saved ' + p);
  }
  await browser.close();
})().catch(e => { console.error('FATAL', e.message); process.exit(1); });
