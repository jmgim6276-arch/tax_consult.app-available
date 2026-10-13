// Explicit baseline capture, never invoked by check.mjs. Review diffs before committing.
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
const input=path.resolve(process.argv[2]||'');
if(!process.argv[2])throw Error('Pass the verified 96-case focused output directory');
const output=path.join(import.meta.dirname,'fixtures');
fs.mkdirSync(output,{recursive:true});
const names=[];
for(let sample=0;sample<4;sample++)for(let seed=0;seed<4;seed++)names.push(`case-${sample}-${seed}-0`);
for(let theme=1;theme<6;theme++)names.push(`case-0-0-${theme}`);
const manifest={issue:13,reference:'archived cwtjdcsw.cpp + pyecharts 2.0.8',cases:[]};
for(const name of names){
 const entry={name,sha256:{}};
 for(const ext of ['.spec','.reference.js','.meta.json','.template']){
  const bytes=fs.readFileSync(path.join(input,name+ext));
  fs.writeFileSync(path.join(output,name+ext),bytes);
  entry.sha256[ext]=crypto.createHash('sha256').update(bytes).digest('hex');
 }
 manifest.cases.push(entry);
}
fs.writeFileSync(path.join(output,'manifest.json'),JSON.stringify(manifest,null,2)+'\n');
console.log(`Retained ${names.length} synthetic tax cases; review and run check.mjs.`);
