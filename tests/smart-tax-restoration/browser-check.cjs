// Check the files actually saved by the native Qt workspace, with network disabled.
const {chromium}=require('../../build/tooling/node_modules/playwright');
const fs=require('fs');const path=require('path');const {pathToFileURL}=require('url');
(async()=>{
  const source=path.resolve(process.argv[2]||'build/smart-tax-test/capture');
  const output=path.resolve('build/smart-tax-detail-audit-20260908/browser');fs.mkdirSync(output,{recursive:true});
  const browser=await chromium.launch({channel:'msedge',headless:true});
  const context=await browser.newContext({viewport:{width:1360,height:900},offline:true});
  const results=[];
  for(const name of fs.readdirSync(source).filter(n=>n.endsWith('.html'))){
    const page=await context.newPage();const errors=[],external=[];
    page.on('pageerror',e=>errors.push(e.message));page.on('request',r=>{if(/^https?:/.test(r.url()))external.push(r.url());});
    await page.goto(pathToFileURL(path.join(source,name)).href);await page.evaluate(()=>document.fonts.ready);
    const state=await page.evaluate(()=>({title:document.title,text:document.body.innerText,images:[...document.images].map(i=>({ok:i.complete&&i.naturalWidth>0})),tables:document.querySelectorAll('table').length}));
    if(errors.length||external.length||state.text.includes('\uFFFD')||state.images.some(i=>!i.ok)||/\b(?:nan|inf)\b/i.test(state.text))throw Error(name+JSON.stringify({errors,external,state}));
    if(['procurement.html','capital-reduction.html','internet-labor.html','business-entity.html','people-planning.html','annual-planning.html'].includes(name))await page.screenshot({path:path.join(output,name+'.png'),fullPage:true});
    results.push({file:name,title:state.title,tables:state.tables,images:state.images.length,errors:0,externalRequests:0});await page.close();
  }
  await browser.close();fs.writeFileSync(path.join(output,'results.json'),JSON.stringify(results,null,2));console.log('Offline saved HTML checks:',results.length,'passed');
})().catch(e=>{console.error(e.message);process.exit(1)});
