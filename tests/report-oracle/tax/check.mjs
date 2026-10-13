import fs from 'node:fs';
import path from 'node:path';
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';
const root=path.resolve(import.meta.dirname,'../../..');
const fixtures=path.join(import.meta.dirname,'fixtures');
const generated=process.argv[3]&&path.resolve(process.argv[3]);
const manifest=JSON.parse(fs.readFileSync(path.join(fixtures,'manifest.json')));
assert.equal(manifest.cases.length,21,'Missing retained cases');
// Read enum names from the current domain declaration; never confuse yycbg with yycbgg.
const declaration=fs.readFileSync(path.join(root,'cwtjbase.h'),'utf8').match(/enum ENUM_SW_FX\s*\{([\s\S]*?)\};/)[1];
const names=declaration.replace(/\/\/[^\n]*/g,'').split(',').map(x=>x.trim().split(/\s*=/)[0]).filter(Boolean);
const required=['eswfx_gmll_dfyl_gsfl','eswfx_dmll_gfyl_dsfl','eswfx_yysris0_yycbg'];
for(const name of required)assert(names.includes(name),`Missing enum ${name}`);
const seen=new Set(),states=new Set(),themes=new Set();
for(const entry of manifest.cases){
 const meta=JSON.parse(fs.readFileSync(path.join(fixtures,entry.name+'.meta.json')));
 assert.equal(meta.publicRenderer,true);states.add(meta.risk);themes.add(meta.theme);
 if(meta.sample===0){assert.equal(meta.score,100);assert.equal(meta.risk,false);assert.deepEqual(meta.enums,[]);}
 else {assert.equal(meta.risk,true);assert(meta.score<100);assert(meta.enums.includes(names.indexOf(required[meta.sample-1])));seen.add(required[meta.sample-1]);}
 if(generated)for(const ext of ['.template','.spec','.meta.json']){
  assert.equal(fs.readFileSync(path.join(generated,entry.name+ext),'utf8'),fs.readFileSync(path.join(fixtures,entry.name+ext),'utf8'),`Live renderer changed: ${entry.name+ext}`);
 }
}
assert.equal(seen.size,3);assert.equal(states.size,2);assert.equal(themes.size,6);
const result=spawnSync(process.execPath,[path.join(root,'tests/tax-report-oracle/check.mjs'),process.argv[2]||path.join(root,'build/chart-compiler/release/historical-chart-compiler.exe'),fixtures,'retained'],{stdio:'inherit',windowsHide:true});
if(result.error)throw result.error;
if(result.status!==0)process.exit(result.status||1);
console.log(`PASS: 21 pinned fixtures, three required enums, both states, six themes${generated?', live renderer templates/data/metadata unchanged':''}`);
