// Run native-report-smoke.exe OUTPUT first, then:
// node tests/tax-report-oracle/text.mjs OUTPUT [SCREENSHOT_DIRECTORY]
import fs from 'node:fs';
import path from 'node:path';
import {pathToFileURL} from 'node:url';
import {chromium} from 'playwright';

function findReports(root) {
 return fs.readdirSync(root,{withFileTypes:true}).flatMap(entry=>{
  const file=path.join(root,entry.name);
  return entry.isDirectory()?findReports(file):entry.name==='税务风险评估报告.html'?[file]:[];
 });
}
const files=findReports(path.resolve(process.argv[2]));
if(files.length!==1)throw Error('Expected exactly one synthetic tax report');
const browser=await chromium.launch({executablePath:process.env.BROWSER_EXECUTABLE||'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',headless:true});
try {
 const page=await browser.newPage({viewport:{width:1440,height:1080}}), errors=[];
 page.on('pageerror',e=>errors.push(e.message));
 page.on('requestfailed',r=>errors.push('Failed resource: '+path.basename(r.url())));
 await page.route(/^https?:/,r=>{errors.push('Unexpected external request');return r.abort();});
 await page.goto(pathToFileURL(files[0]).href,{waitUntil:'load'});
 await page.waitForFunction(()=>document.documentElement.dataset.reportChartsReady==='true');
 const actual=await page.evaluate(()=>({
  literal:document.body.innerText.includes('<script>window.reportTextExecuted=true</script> & {value} \\n'),
  executed:window.reportTextExecuted===true,
  radar:!!window.Chart?.getChart('radarChart'),
  score:!!window.Chart?.getChart('overallScoreChart'),
  charts:window.historicalReportCharts?.length||0,
 }));
 if(!actual.literal||actual.executed||!actual.radar||!actual.score||!actual.charts||errors.length)
  throw Error(JSON.stringify({actual,errors}));
 if(process.argv[3]){
  fs.mkdirSync(process.argv[3],{recursive:true});
  await page.locator('#overallScore').scrollIntoViewIfNeeded();
  await page.evaluate(()=>{for(const c of window.historicalReportCharts)c.setOption({animation:false});for(const c of Object.values(window.Chart.instances)){c.options.animation=false;c.update('none');c.stop();}});
  await page.screenshot({path:path.join(process.argv[3],'tax-literal-text.png')});
 }
 console.log('PASS literal tax narrative, no execution/errors/network, score and radar charts intact');
} finally { await browser.close(); }
