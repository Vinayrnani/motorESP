#!/usr/bin/env node
/**
 * motorESP — comprehensive Playwright functional test suite.
 * Runs against the live device via the reverse-tunnel relay:
 *   node test_all_functionalities.js [BASE_URL]
 * Default BASE_URL = http://localhost:18000 (tunnel relay).
 *
 * Covers: all pages (HTTP 200 + DOM), /status & JSON APIs, control UI,
 * settings + mock mode, protection trips via mock (OC bit 0x02, dry-run bit 0x04),
 * reset, start/stop control, mode switching.
 *
 * NOTE: start/stop physically pulses the relay contactor. The device under
 * test currently reads 0.0 A (no pump load), so no pump moves. Results are
 * reported explicitly so you can confirm nothing unexpected happened.
 */

const { chromium } = require('playwright');

const BASE = process.argv[2] || 'http://localhost:18000';

let pass = 0, fail = 0;
function check(name, cond, detail = '') {
  if (cond) { pass++; console.log('  PASS - ' + name + (detail ? ' :: ' + detail : '')); }
  else { fail++; console.log('  FAIL - ' + name + (detail ? ' :: ' + detail : '')); }
}
async function sleep(ms) { return new Promise(r => setTimeout(r, ms)); }

// Fetch via Playwright APIRequestContext (same relay the browser uses).
async function fetchRaw(page, path) {
  const res = await page.request.get(BASE + path);
  let text = '';
  try { text = await res.text(); } catch (e) { text = '<unreadable: ' + e.message + '>'; }
  return { status: res.status(), text };
}
async function fetchJSON(page, path) {
  const { status, text } = await fetchRaw(page, path);
  let json = null;
  try { json = JSON.parse(text); } catch (e) { json = { _parseError: e.message, _raw: text.slice(0, 200) }; }
  return { status, json, text, ok: status === 200 && json !== null && !json._parseError };
}

// Reload the settings page and wait for it to hydrate from /settings/api.
async function reloadSettings(page) {
  await page.goto(BASE + '/settings', { waitUntil: 'domcontentloaded', timeout: 30000 });
  await sleep(1500);
}

// Load control page and wait for first status poll.
async function loadControl(page) {
  await page.goto(BASE + '/', { waitUntil: 'domcontentloaded', timeout: 30000 });
  await page.waitForFunction(() => {
    const el = document.getElementById('statusBig');
    return el && el.textContent.trim() !== '' && el.textContent.trim() !== 'Waiting for status…';
  }, { timeout: 15000 }).catch(() => {});
  await sleep(1500);
}

(async () => {
  const browser = await chromium.launch({ headless: true });
  const page = await browser.newPage();
  const jsErrors = [];
  page.on('pageerror', err => jsErrors.push('PAGE ERROR: ' + err.message));
  page.on('console', msg => { if (msg.type() === 'error') jsErrors.push('CONSOLE: ' + msg.text()); });

  console.log('BASE URL:', BASE);
  console.log('='.repeat(60));

  // =======================================================================
  // SECTION A — JSON API endpoints (read-only, safe)
  // =======================================================================
  console.log('\n## A. JSON API endpoints');

  const st = await fetchJSON(page, '/status');
  check('/status HTTP 200 + JSON', st.ok, 'status=' + st.status);
  const requiredStatusFields = [
    'pumpState','pumpStateRaw','voltage','current','power','energyKwh','frequency','pf',
    'pzemValid','trips','tripNames','permanentLockout','powerRestored','retryCount',
    'fastFaultCount','maxRetries','maxFastFaults','voltageStatus','version','mock',
    'tunnel','bootId','uptimeSec'
  ];
  const missing = requiredStatusFields.filter(f => !(f in st.json));
  check('/status has all expected fields', missing.length === 0, 'missing: ' + JSON.stringify(missing));
  console.log('   pumpState=' + st.json.pumpState + ' mock=' + st.json.mock + ' tunnel=' + st.json.tunnel
    + ' V=' + st.json.voltage + ' A=' + st.json.current + ' W=' + st.json.power
    + ' trips=' + st.json.trips + ' mode=' + st.json.pumpMode + ' bootId=' + st.json.bootId);

  const da = await fetchJSON(page, '/data/api?count=5');
  check('/data/api HTTP 200 + JSON', da.ok, 'status=' + da.status);
  if (da.ok) console.log('   /data/api keys:', Object.keys(da.json).join(', '), '| logs present:', !!da.json.logs);

  const db = await fetchJSON(page, '/data/boots');
  check('/data/boots HTTP 200 + JSON', db.ok, 'status=' + db.status);

  const tsRaw = await fetchRaw(page, '/timestamps');
  check('/timestamps HTTP 200', tsRaw.status === 200, 'status=' + tsRaw.status);

  const shRaw = await fetchRaw(page, '/api/sector_hex?sector=0');
  check('/api/sector_hex HTTP 200 (HTML hex editor)', shRaw.status === 200, 'status=' + shRaw.status);

  const otRaw = await fetchRaw(page, '/ota/check');
  check('/ota/check HTTP 200', otRaw.status === 200, 'status=' + otRaw.status);

  // =======================================================================
  // SECTION B — All pages load (HTTP 200)
  // =======================================================================
  console.log('\n## B. Page loads (HTTP 200)');
  for (const p of ['/', '/dashboard', '/settings', '/data', '/sector_viewer']) {
    const r = await page.request.get(BASE + p);
    check('GET ' + p + ' HTTP 200', r.status() === 200, 'status=' + r.status());
  }

  // =======================================================================
  // SECTION C — Control page UI
  // =======================================================================
  console.log('\n## C. Control page UI');
  await loadControl(page);
  const ctrl = await page.evaluate(() => ({
    statusBig: document.getElementById('statusBig')?.textContent?.trim() || '',
    statusPlain: document.getElementById('statusPlain')?.textContent?.trim() || '',
    heroClass: document.getElementById('heroWrap')?.className || '',
    icon: document.getElementById('statusIcon')?.textContent?.trim() || '',
    gvVolt: document.getElementById('gvVolt')?.textContent?.trim() || '',
    gvCurr: document.getElementById('gvCurr')?.textContent?.trim() || '',
    gvPwr: document.getElementById('gvPwr')?.textContent?.trim() || '',
    gvPf: document.getElementById('gvPf')?.textContent?.trim() || '',
    btnStartDisabled: document.getElementById('btnStart')?.disabled || false,
    btnStopDisabled: document.getElementById('btnStop')?.disabled || false,
    btnResetDisabled: document.getElementById('btnReset')?.disabled || false,
    btnStartText: document.getElementById('btnStart')?.textContent?.trim() || '',
    btnStopText: document.getElementById('btnStop')?.textContent?.trim() || '',
    testBanner: document.getElementById('testBanner')?.classList?.contains('on') || false,
    modeActive: document.querySelector('.mode-btn.active')?.dataset?.mode ?? '?',
  }));
  console.log('   UI:', JSON.stringify(ctrl));
  check('control: statusBig non-empty', ctrl.statusBig.length > 0, ctrl.statusBig);
  check('control: voltage pill numeric or --', /^[0-9.\-]+$|--/.test(ctrl.gvVolt), ctrl.gvVolt);
  check('control: current pill numeric or --', /^[0-9.\-]+$|--/.test(ctrl.gvCurr), ctrl.gvCurr);
  check('control: power pill numeric or --', /^[0-9.\-]+$|--/.test(ctrl.gvPwr), ctrl.gvPwr);
  check('control: PF pill numeric or --', /^[0-9.\-]+$|--/.test(ctrl.gvPf), ctrl.gvPf);
  check('control: btnStart present', typeof ctrl.btnStartDisabled === 'boolean');
  check('control: btnStop present', typeof ctrl.btnStopDisabled === 'boolean');
  check('control: btnReset present', typeof ctrl.btnResetDisabled === 'boolean');
  check('control: testBanner hidden (mock off)', ctrl.testBanner === false);

  // =======================================================================
  // SECTION D — Dashboard page UI
  // =======================================================================
  console.log('\n## D. Dashboard page UI');
  await page.goto(BASE + '/dashboard', { waitUntil: 'domcontentloaded', timeout: 30000 });
  await sleep(2500); // let dashboard fetch + chart render
  const dash = await page.evaluate(() => ({
    nVolt: document.getElementById('nVolt')?.textContent?.trim() || '',
    nCur: document.getElementById('nCur')?.textContent?.trim() || '',
    nPow: document.getElementById('nPow')?.textContent?.trim() || '',
    nEn: document.getElementById('nEn')?.textContent?.trim() || '',
    nHz: document.getElementById('nHz')?.textContent?.trim() || '',
    nPF: document.getElementById('nPF')?.textContent?.trim() || '',
    stateBadge: document.getElementById('stateBadge')?.textContent?.trim() || '',
    chartCanvas: !!document.getElementById('chartMain'),
    testBanner: document.getElementById('testBanner')?.style?.display !== 'none',
  }));
  console.log('   Dashboard:', JSON.stringify(dash));
  check('dashboard: numerics present', dash.nVolt.length > 0 && dash.nCur.length > 0 && dash.nPow.length > 0);
  check('dashboard: chart canvas present', dash.chartCanvas === true);
  check('dashboard: stateBadge non-empty', dash.stateBadge.length > 0, dash.stateBadge);

  // =======================================================================
  // SECTION E — Settings page + mock mode
  // =======================================================================
  console.log('\n## E. Settings page + mock mode');
  await reloadSettings(page);
  const s0 = await page.evaluate(() => ({
    cMock: !!document.getElementById('cMock'),
    cMockChecked: document.getElementById('cMock')?.checked || false,
    testBanner: document.getElementById('testBanner')?.classList?.contains('on') || false,
  }));
  check('settings: cMock checkbox present', s0.cMock === true);
  check('settings: cMock unchecked by default', s0.cMockChecked === false);
  check('settings: testBanner hidden by default', s0.testBanner === false);

  // Enable mock on the server, then RELOAD the page so its DOM hydrates from /settings/api.
  // NOTE: settings page TEST MODE banner uses style.display (not a class).
  await page.request.post(BASE + '/settings/api?mock=1');
  await sleep(800);
  await reloadSettings(page);
  const s1 = await page.evaluate(() => ({
    cMockChecked: document.getElementById('cMock')?.checked || false,
    testBannerShown: document.getElementById('testBanner')?.style?.display !== 'none',
  }));
  check('settings: enabling mock shows TEST MODE banner (after reload)', s1.testBannerShown === true);
  check('settings: cMock checked after mock=1', s1.cMockChecked === true);

  // Apply running profile on server, verify server-side effect + banner stays on.
  // NOTE: server persists raw mock V/A/W, not a "profile" name, so check /status.
  await page.request.post(BASE + '/settings/api?mockProfile=running');
  await sleep(800);
  await reloadSettings(page);
  const s2shown = await page.evaluate(() => document.getElementById('testBanner')?.style?.display !== 'none');
  // Retry once: single-stream tunnel + slow ESP8266 can return stale reading.
  let stMock = await fetchJSON(page, '/status');
  if (!(stMock.ok && Math.abs(stMock.json.current - 9.6) < 0.5)) { await sleep(1200); stMock = await fetchJSON(page, '/status'); }
  check('settings: mockProfile running applied (mock current≈9.6A, V≈240, mock=1)',
    stMock.ok && stMock.json.mock === 1 && Math.abs(stMock.json.current - 9.6) < 0.5 && Math.abs(stMock.json.voltage - 240) < 5,
    'mock=' + (stMock.ok ? stMock.json.mock : 'ERR') + ' current=' + (stMock.ok ? stMock.json.current : 'ERR') + ' V=' + (stMock.ok ? stMock.json.voltage : 'ERR'));
  check('settings: banner still on with running profile', s2shown === true);

  // Disable mock, reload, confirm banner hidden.
  await page.request.post(BASE + '/settings/api?mock=0');
  await sleep(800);
  await reloadSettings(page);
  const s3 = await page.evaluate(() => ({
    cMockChecked: document.getElementById('cMock')?.checked || false,
    testBannerShown: document.getElementById('testBanner')?.style?.display !== 'none',
  }));
  check('settings: disabling mock hides TEST MODE banner', s3.testBannerShown === false);
  check('settings: cMock unchecked after mock=0', s3.cMockChecked === false);

  // =======================================================================
  // SECTION F — Protection trips via mock PZEM (safe: no relay is pulsed)
  // =======================================================================
  console.log('\n## F. Protection trips via mock PZEM');

  // Short protection timing so tests finish quickly. Require MANUAL mode (1)
  // so external-manual-start can take the pump to RUNNING.
  await page.request.post(BASE + '/settings/api?pumpMode=1');
  await page.request.post(BASE + '/settings/api?dryRunActivation=5&dryRunDelay=5&ocDelay=2');
  await sleep(600);

  // Helper: reset trips and wait.
  async function resetTrip() {
    await page.request.post(BASE + '/control?action=reset');
    await sleep(800);
  }

  // --- F1: DRY-RUN trip (bit 0x04) ---
  await resetTrip();
  await page.request.post(BASE + '/settings/api?mock=1&mockProfile=running');
  await sleep(7000); // external-manual-start settles + dry-run arming (5s)
  let stF = await fetchJSON(page, '/status');
  check('F1: mock running -> pump RUNNING', stF.ok && stF.json.pumpState === 'RUNNING',
    stF.ok ? stF.json.pumpState : 'ERR');

  await page.request.post(BASE + '/settings/api?mockProfile=dryrun');
  await sleep(9000); // dryRunDelay(5s) + margin
  stF = await fetchJSON(page, '/status');
  const dryTripped = stF.ok && (stF.json.trips & 0x04) !== 0;
  check('F1: dry-run trip fires (trips bit 0x04)', dryTripped,
    'trips=' + (stF.ok ? stF.json.trips : 'ERR') + ' state=' + (stF.ok ? stF.json.pumpState : 'ERR'));

  await resetTrip();

  // --- F2: OVERCURRENT trip (bit 0x02) ---
  await page.request.post(BASE + '/settings/api?mockProfile=oc');
  await sleep(6000); // ocDelay(2s) + margin
  stF = await fetchJSON(page, '/status');
  const ocTripped = stF.ok && (stF.json.trips & 0x02) !== 0;
  check('F2: overcurrent trip fires (trips bit 0x02)', ocTripped,
    'trips=' + (stF.ok ? stF.json.trips : 'ERR') + ' state=' + (stF.ok ? stF.json.pumpState : 'ERR'));

  await resetTrip();
  await page.request.post(BASE + '/settings/api?mock=0');
  await sleep(600);

  // =======================================================================
  // SECTION G — Control: mode switch + start/stop (physically pulses contactor)
  // =======================================================================
  console.log('\n## G. Control: mode switch + start/stop');

  await loadControl(page);
  await page.request.post(BASE + '/control?action=mode&mode=1');
  await sleep(600);
  const afterMode = await fetchJSON(page, '/status');
  check('G: set mode MANUAL(1)', afterMode.ok && afterMode.json.pumpMode === 1,
    'mode=' + (afterMode.ok ? afterMode.json.pumpMode : 'ERR'));

  // Start attempt. With 0.0 A load the contactor pulses but no pump moves.
  // Result is either RUNNING (load present) or correctly BLOCKED/tripped
  // (e.g. voltage lockout since V~250V >= critical, or min-off window).
  const beforeStart = await fetchJSON(page, '/status');
  await page.request.post(BASE + '/control?action=power&state=1');
  await sleep(5000); // start pulse + verify window
  const afterStart = await fetchJSON(page, '/status');
  const started = afterStart.ok && afterStart.json.pumpState === 'RUNNING';
  const blocked = afterStart.ok && afterStart.json.pumpState === 'OFF' && afterStart.json.trips === 0;
  const startFailTripped = afterStart.ok && afterStart.json.pumpState === 'TRIPPED' && (afterStart.json.trips & 0x80) !== 0;
  console.log('   start result: state=' + (afterStart.ok ? afterStart.json.pumpState : 'ERR')
    + ' trips=' + (afterStart.ok ? afterStart.json.trips : 'ERR')
    + ' current=' + (afterStart.ok ? afterStart.json.current : 'ERR') + 'A');
  check('G: start returns a defined outcome (RUNNING / blocked-OFF / start-fail TRIPPED)',
    started || blocked || startFailTripped,
    'state=' + (afterStart.ok ? afterStart.json.pumpState : 'ERR') + ' trips=' + (afterStart.ok ? afterStart.json.trips : 'ERR'));

  // Stop
  await page.request.post(BASE + '/control?action=power&state=0');
  await sleep(3000);
  const afterStop = await fetchJSON(page, '/status');
  const stopped = afterStop.ok && (afterStop.json.pumpState === 'OFF' || afterStop.json.pumpState === 'STOPPED');
  check('G: stop returns pump to OFF/STOPPED', stopped, 'state=' + (afterStop.ok ? afterStop.json.pumpState : 'ERR'));

  // Leave device clean: reset any trip, mock off, manual mode.
  await page.request.post(BASE + '/control?action=reset');
  await page.request.post(BASE + '/settings/api?mock=0');
  await sleep(600);

  // =======================================================================
  // Summary
  // =======================================================================
  console.log('\n' + '='.repeat(60));
  console.log('JS errors captured:', jsErrors.length ? jsErrors.join(' | ') : 'none');
  console.log('=== RESULTS: ' + pass + ' passed, ' + fail + ' failed ===');
  await browser.close();
  process.exit(fail > 0 ? 1 : 0);
})();
