const fs=require('fs'),path=require('path'),vm=require('vm'),assert=require('assert/strict');
const root=path.resolve(__dirname,'../..');
const {parse}=require(path.join(root,'tests/tax-report-oracle/node_modules/acorn'));
const {chromium}=require(path.join(root,'build/tooling/node_modules/playwright'));
const {pathToFileURL}=require('url');
const cases=JSON.parse(fs.readFileSync(path.join(__dirname,'cases.json'),'utf8'));
const original=process.env.SYY_REPORT_REFERENCE_PATH||path.join(root,'build/smart-tax-reports/original-output');
const native=process.env.SYY_REPORT_OUTPUT_PATH||path.join(root,'build/smart-tax-test/report-oracle-output');
const output=process.env.SYY_REPORT_BROWSER_OUTPUT_PATH||path.join(root,'build/smart-tax-reports/browser');fs.mkdirSync(output,{recursive:true});
function normalize(v){
 if(typeof v==='function')return normalize({__javascript:v.toString()});
 if(Array.isArray(v))return Array.from(v,normalize);
 if(v&&typeof v==='object'){
  if(typeof v.__javascript==='string')return JSON.parse(JSON.stringify(parse('('+v.__javascript.replace(/#[0-9a-f]{6}/gi,'#RANDOM')+')',{ecmaVersion:2020}),(k,v)=>['start','end','raw'].includes(k)?undefined:v));
  const out={};for(const k of Object.keys(v).sort())if(v[k]!==null)out[k]=normalize(v[k]);return out;
 }
 return typeof v==='string'?v.replace(/#[0-9a-f]{6}/gi,'#RANDOM'):v;
}
(async()=>{
 let charts=0;for(const c of cases){
  const actual=JSON.parse(fs.readFileSync(path.join(native,c.id+'.json'),'utf8'));
  const expected=JSON.parse(fs.readFileSync(path.join(original,c.id+'.reference.json'),'utf8'));
  assert.equal(actual.expandedTemplate.trim(),expected.html.trim(),c.id+' Python f-string HTML differs');
  const reference=vm.runInNewContext(fs.readFileSync(path.join(original,c.id+'.reference.js'),'utf8'),{},{timeout:3000});
  assert.deepEqual(normalize(actual.options),normalize(reference),c.id+' pyecharts option differs');charts+=reference.length;
 }
 const browser=await chromium.launch({channel:'msedge',headless:true});
 const context=await browser.newContext({viewport:{width:1280,height:900}});
 let rendered=0;const errors=[],requests=[];const page=await context.newPage();
 page.on('pageerror',e=>errors.push(e.message));page.on('requestfailed',r=>errors.push(r.url()));
 await context.route(/^https?:/,route=>{requests.push(route.request().url());return route.abort();});
 try { for(const c of cases){
  const file=path.join(native,c.id+'.html');if(!fs.existsSync(file))continue;
  await page.goto(pathToFileURL(file).href);
  try { await page.waitForFunction(()=>document.documentElement.dataset.reportChartsReady==='true',{},{timeout:5000}); }
  catch(e){throw Error(c.id+': '+e.message+'; page errors: '+JSON.stringify(errors));}
  const actual=JSON.parse(fs.readFileSync(path.join(native,c.id+'.json'),'utf8'));
  const counts=await page.evaluate(()=>({charts:window.historicalReportCharts.length,blank:window.historicalReportCharts.some(c=>c.getWidth()===0||c.getHeight()===0),context:!!document.getElementById('smart-tax-context')}));
  assert.equal(counts.charts,actual.options.length,c.id+' missing browser charts');assert.equal(counts.blank,false,c.id+' empty chart');assert.equal(counts.context,true);
  if(process.env.SYY_SKIP_CAPTURE!=='1' && ['equity-001','equity-004','equity-052','closure-065','closure-066'].includes(c.id)) {
   await page.waitForTimeout(1600); // ECharts entrance animation must finish for visual evidence.
   await page.screenshot({path:path.join(output,c.id+'.png'),fullPage:false});
  }
  ++rendered;
 } } finally { await browser.close(); }
 assert.deepEqual(errors,[]);assert.deepEqual(requests,[]);
 const summary={sourceCases:cases.length,echarts:charts,renderedReports:rendered,htmlDifferences:0,optionDifferences:0,browserErrors:errors.length,externalRequests:requests.length};
 fs.writeFileSync(path.join(output,'result.json'),JSON.stringify(summary,null,2));console.log(JSON.stringify(summary));
})().catch(e=>{console.error(e);process.exitCode=1;});
