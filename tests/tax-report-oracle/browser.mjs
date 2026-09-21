import fs from 'node:fs';
import path from 'node:path';
import {pathToFileURL} from 'node:url';
import {chromium} from 'playwright';
import {parse} from 'acorn';
const root=path.resolve(process.argv[2]), output=path.resolve(process.argv[3]);
fs.mkdirSync(output,{recursive:true});
const files=fs.readdirSync(root).filter(n=>n.endsWith('.native.html')&&(!process.env.TAX_CASE_PREFIX||new RegExp(process.env.TAX_CASE_PREFIX).test(n))).sort();
if(files.length!==Number(process.env.TAX_EXPECTED_CASES||240))throw Error('Unexpected paired browser case count');
const browser=await chromium.launch({executablePath:process.env.BROWSER_EXECUTABLE||'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe',headless:true});
const rows=[],differences=[];
function normalize(value){
 if(Array.isArray(value))return value.map(normalize);
 if(value && typeof value==='object'){
  if(typeof value.__function==='string')return JSON.parse(JSON.stringify(parse('('+value.__function+')',{ecmaVersion:2020}),(k,v)=>['start','end','raw'].includes(k)?undefined:v));
  const out={};for(const key of Object.keys(value).sort())out[key]=normalize(value[key]);return out;
 }return value;
}
async function inspect(name){
 const page=await browser.newPage({viewport:{width:1440,height:1080},deviceScaleFactor:1});
 const errors=[],external=[],missing=[];
 page.on('pageerror',e=>errors.push(e.message));page.on('requestfailed',r=>missing.push(r.url().split('/').at(-1)));
 await page.route(/^https?:/,r=>{external.push(r.request().url());return r.abort();});
 await page.addInitScript(()=>{
  window.__chartInputs=[];
  let chart;
  Object.defineProperty(window,'Chart',{configurable:true,get:()=>chart,set:implementation=>{
   chart=new Proxy(implementation,{construct(target,args){
    const input=JSON.parse(JSON.stringify(args[1],(k,v)=>typeof v==='function'?{__function:v.toString()}:v instanceof CanvasGradient?{__gradient:true}:v));
    window.__chartInputs.push({canvas:typeof args[0]==='string'?args[0]:args[0]?.canvas?.id??args[0]?.id,config:input});
    return Reflect.construct(target,args);
   }});
  }});
 });
 await page.goto(pathToFileURL(path.join(root,name)).href,{waitUntil:'load'});
 await page.waitForFunction(()=>document.documentElement.dataset.reportChartsReady==='true',{},{timeout:10000});
 await page.evaluate(()=>{for(const c of Object.values(window.Chart?.instances||{}))c.stop();});
 const data=await page.evaluate(()=>({
  title:document.title,text:document.body.innerText.replace(/\s+/g,' ').trim(),
  tables:[...document.querySelectorAll('table')].map(t=>t.outerHTML),
  headings:[...document.querySelectorAll('h1,h2,h3')].map(e=>[e.tagName,e.textContent.trim()]),
  sections:document.querySelectorAll('.section').length,
  tableHeaders:[...document.querySelectorAll('table')].map(t=>[...t.querySelectorAll('th')].map(e=>e.textContent.trim())),
  styles:[...document.querySelectorAll('style')].map(e=>e.textContent),
  appearance:[...document.querySelectorAll('body,.section,th,#overallScore')].map(e=>{
   const s=getComputedStyle(e);return {color:s.color,background:s.backgroundColor,font:s.fontFamily,size:s.fontSize};
  }),
  inlineScripts:[...document.scripts].filter(s=>!s.src&&!s.textContent.includes('window.historicalReportCharts=')).map(s=>s.textContent),
  chartjs:window.__chartInputs,
  echarts:window.historicalReportCharts.map(c=>({width:c.getWidth(),height:c.getHeight(),series:c.getOption().series.map(s=>s.type)})),
  score:document.getElementById('overallScore')?.textContent.trim()
 }));
 if(name.startsWith('case-0-0-')){
  // Capture the completed animation state, not a partially drawn curve/ring.
  await page.evaluate(()=>{
   for(const c of window.historicalReportCharts)c.setOption({animation:false});
   for(const c of Object.values(window.Chart?.instances||{})){c.options.animation=false;c.update('none');c.stop();}
  });
  await page.waitForTimeout(100);
  await page.screenshot({path:path.join(output,name.replace('.html','-top.png'))});
  await page.locator('#overallScore').scrollIntoViewIfNeeded();
  await page.screenshot({path:path.join(output,name.replace('.html','-score.png'))});
 }
 await page.close();return {data,errors,external,missing};
}
try{
 for(const name of files){
  const reference=await inspect(name.replace('.native.html','.reference.html'));
  const native=await inspect(name);
  const meta=JSON.parse(fs.readFileSync(path.join(root,name.replace('.native.html','.meta.json')),'utf8'));
  if(Number(native.data.score)!==meta.score)differences.push({name,field:'displayed-score',expected:meta.score,actual:native.data.score});
  for(const field of Object.keys(reference.data)){
   if(JSON.stringify(normalize(reference.data[field]))!==JSON.stringify(normalize(native.data[field])))differences.push({name,field});
  }
  for(const [side,result] of [['reference',reference],['native',native]])if(result.errors.length||result.external.length||result.missing.length)differences.push({name,side,errors:result.errors,external:result.external,missing:result.missing});
  rows.push({name,score:native.data.score,echarts:native.data.echarts,chartjs:native.data.chartjs.map(c=>({canvas:c.canvas,type:c.config.type})),tableCount:native.data.tables.length});
  if(rows.length%24===0)console.log('Compared '+rows.length+'/'+files.length+' browser pairs; differences='+differences.length);
 }
}finally{await browser.close();}
fs.writeFileSync(path.join(output,'browser-comparison.json'),JSON.stringify({cases:rows.length,differences,rows},null,2));
console.log(JSON.stringify({cases:rows.length,differences:differences.length,examples:differences.slice(0,10)},null,2));
if(differences.length)process.exitCode=1;
