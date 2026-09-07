import fs from 'node:fs';
import path from 'node:path';
import vm from 'node:vm';
import {parse} from 'acorn';
import os from 'node:os';
import {spawnSync} from 'node:child_process';
const root=path.resolve(import.meta.dirname,'fixtures');
const compiler=path.resolve(process.argv[2]);
const schema=path.resolve(import.meta.dirname,'../../app/historical-chart-schema.json');
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'historical-chart-contract-'));
const types=new Set(), differences=[];
function ast(code) {
  const parsed=parse('('+code+')',{ecmaVersion:2020});
  return JSON.parse(JSON.stringify(parsed,(key,value)=>['start','end','raw'].includes(key)?undefined:value));
}
function normalize(value) {
 if(typeof value==='function')return {__functionAST:ast(value.toString())};
 if(Array.isArray(value))return Array.from(value,normalize);
 if(value && typeof value==='object') {
  if(Object.keys(value).length===1 && typeof value.__javascript==='string')return {__functionAST:ast(value.__javascript)};
  const result={};for(const key of Object.keys(value).sort())if(value[key]!==null)result[key]=normalize(value[key]);
  if(result.type==='wordCloud')for(const point of result.data) {
   const color=point.textStyle.color;
   if(!/^rgb\(\d+,\d+,\d+\)$/.test(color)||color.match(/\d+/g).some(c=>Number(c)>160))throw Error('Invalid historical random RGB '+color);
   point.textStyle.color='<original-random-rgb-0..160>';
  }
  return result;
 }
 return value;
}
function diff(a,b,p='') {
 if(a && b && typeof a==='object' && typeof b==='object') {
  for(const k of new Set([...Object.keys(a),...Object.keys(b)]))diff(a[k],b[k],p+'/'+k);
 }else if(a!==b)differences.push({path:p,reference:a,native:b});
}
let count=0;
for(const file of fs.readdirSync(root).filter(n=>n.endsWith('.txt'))) {
 const name=file.replace('.txt',''),out=path.join(temp,name+'.json');
 const run=spawnSync(compiler,[path.join(root,file),schema,out],{encoding:'utf8',windowsHide:true});
 if(run.status!==0)throw Error(name+': '+run.stderr);
 const expected=JSON.parse(fs.readFileSync(path.join(root,name+'.json'),'utf8'));
 const actual=JSON.parse(fs.readFileSync(out,'utf8'));
 for(const chart of actual)for(const series of chart.option.series)types.add(series.type);
 diff(normalize(expected),normalize(actual),name);count++;
}
for(const source of ["import os", "a=__import__('os')", "a=opts.LabelOpts(unknown=True)", "a=Bar().unknown()", "a='"]) {
 const input=path.join(temp,'invalid.txt');fs.writeFileSync(input,source);
 const run=spawnSync(compiler,[input,schema,path.join(temp,'invalid.json')],{encoding:'utf8',windowsHide:true});
 if(run.status!==3)throw Error('Unexpected acceptance/crash for restricted notation: '+source);
}
for(const type of ['bar','bar3D','gauge','line','liquidFill','pie','radar','scatter','tree','treemap','wordCloud'])if(!types.has(type))throw Error('Missing chart coverage: '+type);
fs.writeFileSync(path.join(temp,'chart-contract-differences.json'),JSON.stringify(differences,null,2));
console.log(JSON.stringify({cases:count,types:[...types].sort(),differences:differences.length,examples:differences.slice(0,12)},null,2));
if(differences.length)process.exitCode=1;
