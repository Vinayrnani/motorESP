const { chromium } = require('playwright');
const BASE = 'http://localhost:18000';
async function sleep(ms){return new Promise(r=>setTimeout(r,ms));}
(async()=>{
  const browser=await chromium.launch({headless:true});
  const page=await browser.newPage();
  async function reloadSettings(page){
    await page.goto(BASE+'/settings',{waitUntil:'domcontentloaded',timeout:30000});
    await sleep(1500);
  }
  async function fetchJSON(page,path){
    const res=await page.request.get(BASE+path);
    const text=await res.text(); let json=null; try{json=JSON.parse(text);}catch(e){json=null;}
    return {status:res.status(),json,text,ok:res.status()===200&&json!==null};
  }
  async function dump(label){
    const st=await fetchJSON(page,'/status');
    console.log(label, 'mock='+(st.ok?st.json.mock:'ERR'), 'V='+(st.ok?st.json.voltage:'ERR'), 'A='+(st.ok?st.json.current:'ERR'), 'state='+(st.ok?st.json.pumpState:'ERR'));
  }

  console.log('POST mock=1'); await page.request.post(BASE+'/settings/api?mock=1'); await sleep(800);
  await reloadSettings(page);
  const s1=await page.evaluate(()=>({cMockChecked:document.getElementById('cMock')?.checked||false, testBannerShown:document.getElementById('testBanner')?.style?.display!=='none'}));
  console.log('s1', JSON.stringify(s1));
  await dump('after mock=1 + reload:');

  console.log('POST mockProfile=running'); await page.request.post(BASE+'/settings/api?mockProfile=running'); await sleep(800);
  await dump('immediately after POST + sleep800:');

  await reloadSettings(page);
  const s2shown=await page.evaluate(()=>document.getElementById('testBanner')?.style?.display!=='none');
  const stMock=await fetchJSON(page,'/status');
  console.log('s2shown', s2shown, '| raw status keys ok=', stMock.ok, 'mock=', stMock.ok?stMock.json.mock:'ERR', 'current=', stMock.ok?stMock.json.current:'ERR', 'voltage=', stMock.ok?stMock.json.voltage:'ERR');
  await dump('final:');

  await browser.close();
})();
