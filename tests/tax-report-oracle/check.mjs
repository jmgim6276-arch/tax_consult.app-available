import fs from 'node:fs';
import path from 'node:path';
import vm from 'node:vm';
import {spawnSync} from 'node:child_process';
import {parse} from 'acorn';
import crypto from 'node:crypto';

const compiler=path.resolve(process.argv[2]||'build/chart-compiler/release/historical-chart-compiler.exe');
const root=path.resolve(process.argv[3]||path.join(import.meta.dirname,'fixtures'));
const mode=process.argv[4]||'default';
if(!['default','focused','retained'].includes(mode))throw Error('Unknown check mode');
const focused=mode==='focused';
const full=Boolean(process.argv[3])&&mode!=='retained';
const manifest=full?null:JSON.parse(fs.readFileSync(path.join(root,'manifest.json'),'utf8'));
const files=fs.readdirSync(root).filter(name=>name.endsWith('.spec')).sort();
const expected=full?(focused?96:240):manifest.cases.length;
if(files.length!==expected||expected===0)throw Error('Unexpected tax oracle case count');
const repo=path.resolve(import.meta.dirname,'../..'),schema=path.join(repo,'app/historical-chart-schema.json');
const output=path.join(repo,'build/tax-chart-contract-'+Date.now());fs.mkdirSync(output,{recursive:true});
const types=new Set(),differences=[],scores=new Map();let charts=0;
function normalize(value){
 if(typeof value==='function')return normalize({__javascript:value.toString()});
 if(Array.isArray(value))return Array.from(value,normalize);
 if(value && typeof value==='object'){
  if(typeof value.__javascript==='string')return JSON.parse(JSON.stringify(parse('('+value.__javascript+')',{ecmaVersion:2020}),(k,v)=>['start','end','raw'].includes(k)?undefined:v));
  const out={};for(const key of Object.keys(value).sort())if(value[key]!==null)out[key]=normalize(value[key]);return out;
 }return value;
}
function diff(a,b,p){
 if(a && b && typeof a==='object' && typeof b==='object'){
  for(const key of new Set([...Object.keys(a),...Object.keys(b)]))diff(a[key],b[key],p+'/'+key);
 }else if(a!==b)differences.push({path:p,reference:a,native:b});
}
if(manifest)for(const item of manifest.cases)for(const [extension,hash] of Object.entries(item.sha256)){
 const actual=crypto.createHash('sha256').update(fs.readFileSync(path.join(root,item.name+extension))).digest('hex');
 if(actual!==hash)throw Error('Fixture capture changed: '+item.name+extension);
}
for(const file of files){
 const name=file.slice(0,-5),actualFile=path.join(output,name+'.json');
 const run=spawnSync(compiler,[path.join(root,file),schema,actualFile],{encoding:'utf8',windowsHide:true,timeout:10000});
 if(run.status!==0)throw Error(name+': '+(run.stderr||run.error));
 const capture=vm.runInNewContext(fs.readFileSync(path.join(root,name+'.reference.js'),'utf8'),{}, {timeout:3000});
 const reference=capture.map(c=>({...c.metadata,option:c.option}));
 const native=JSON.parse(fs.readFileSync(actualFile,'utf8'));
 for(const chart of native)for(const series of chart.option.series)types.add(series.type);
 charts+=native.length;diff(normalize(reference),normalize(native),name);
 const meta=JSON.parse(fs.readFileSync(path.join(root,name+'.meta.json'),'utf8'));
 scores.set(name,meta.score);
}
for(const type of ['bar','bar3D','line','pie'])if(!types.has(type))throw Error('Missing tax chart coverage: '+type);
if(full)for(let sample=0;sample<(focused?4:5);++sample)for(let seed=0;seed<(focused?4:8);++seed){
 const group=Array.from({length:6},(_,theme)=>scores.get(`case-${sample}-${seed}-${theme}`));
 if(group.some(score=>!Number.isFinite(score))||new Set(group).size!==1)throw Error('Theme score mismatch: '+sample+'/'+seed);
 if(!focused&&sample===4&&group[0]!==scores.get(`case-0-${seed}-0`))throw Error('Yuan/wan-yuan scoring mismatch: '+seed);
}
const summary={cases:files.length,charts,types:[...types].sort(),differences:differences.length,fullMatrix:full};
fs.writeFileSync(path.join(output,'result.json'),JSON.stringify({...summary,examples:differences.slice(0,50)},null,2));
console.log(JSON.stringify(summary,null,2));
if(differences.length)process.exitCode=1;
