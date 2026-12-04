const { chromium } = require('playwright');
const BASE = 'http://localhost:18000';
async function sleep(ms){return new Promise(r=>setTimeout(r,ms));}
async function fetchRaw(page,path){const res=await page.request.get(BASE+path);let text='';try{text=await res.text();}catch(e){text='<unreadable>';}return {status:res.status(),text};}
async function fetchJSON(page,path){const {status,text}=await fetchRaw(page,path);let json=null;try{json=JSON.parse(text);}catch(e){json={_parseError:e.message,_raw:text.slice(0,200)};}return {status,json,text,ok:status===200&&json!==null&&!json._parseError};}
async function reloadSettings(page){await page.goto(BASE+'/settings',{waitUntil:'domcontentloaded',timeout:30000});await sleep(1500);}

(async()=>{
  const browser=await chromium.launch({headless:true});
  const page=await browser.newPage();
  page.on('pageerror',err=>console.log('PAGE ERROR',err.message));
  page.on('console',msg=>{if(msg.type()==='error')console.log('CONSOLE',msg.text());});

  // --- mimic Sections A-D preamble ---
  console.log('A: GET /status', (await fetchRaw(page,'/status')).status);
  console.log('A: GET /data/api', (await fetchRaw(page,'/data/api?count=5')).status);
  console.log('A: GET /data/boots', (await fetchRaw(page,'/data/boots')).status);
  console.log('B pages');
  for(const p of ['/','/dashboard','/settings','/data','/sector_viewer']){await page.request.get(BASE+p);}
  console.log('C load control'); await page.goto(BASE+'/',{waitUntil:'domcontentloaded',timeout:30000}); await sleep(1500);
  console.log('D dashboard'); await page.goto(BASE+'/dashboard',{waitUntil:'domcontentloaded',timeout:30000}); await sleep(2500);

  // --- Section E ---
  console.log('\n## E');
  await reloadSettings(page);
  // s0
  await page.evaluate(()=>({cMock:!!document.getElementById('cMock'),cMockChecked:document.getElementById('cMock')?.checked||false,testBanner:document.getElementById('testBanner')?.classList?.contains('on')||false}));
  await page.request.post(BASE+'/settings/api?mock=1'); await sleep(800); await reloadSettings(page);
  const s1=await page.evaluate(()=>({cMockChecked:document.getElementById('cMock')?.checked||false,testBannerShown:document.getElementById('testBanner')?.style?.display!=='none'}));
  console.log('s1',JSON.stringify(s1));

  await page.request.post(BASE+'/settings/api?mockProfile=running'); await sleep(800); await reloadSettings(page);
  const s2shown=await page.evaluate(()=>document.getElementById('testBanner')?.style?.display!=='none');
  const stMock=await fetchJSON(page,'/status');
  console.log('s2shown',s2shown);
  console.log('stMock.ok',stMock.ok,'mock',stMock.json.mock,'current',stMock.json.current,'voltage',stMock.json.voltage);
  console.log('RAW /status:', stMock.text.slice(0,300));

  await browser.close();
})();
