from pathlib import Path
from datetime import datetime, timezone
import hashlib, json, os, subprocess, time
root=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261017_business_entity_01')
out=Path('docs/ui-redesign/evidence/business-entity-20261017/package-health.json')
if out.exists(): raise ValueError('Evidence exists')
def sha(p): return hashlib.file_digest(p.open('rb'),'sha256').hexdigest()
manifest=json.loads((root/'manifest.json').read_text(encoding='utf-8'))
env=os.environ.copy()
env.update(PATH='C:/Windows/System32;C:/Windows', QT_QPA_PLATFORM='offscreen', QT_PLUGIN_PATH=str(root/'program'), QT_QPA_PLATFORM_PLUGIN_PATH=str(root/'program/platforms'), QT_QPA_FONTDIR='C:/Windows/Fonts')
env.pop('SYY_LIBRARY_PATH',None)
exe=root/'program/caishui-ui-shell.exe'
record=dict(source=manifest['sourceCommit'], manifestSha256=sha(root/'manifest.json'),exeSha256=sha(exe),startedUtc=datetime.now(timezone.utc).isoformat(),captureCount=0)
start=time.monotonic()
proc=subprocess.Popen([str(exe),'--update-health-check','0.2.0.914'],cwd=exe.parent,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
record['pid']=proc.pid
try: stdout,stderr=proc.communicate(timeout=45)
except subprocess.TimeoutExpired:
    proc.kill();stdout,stderr=proc.communicate();record['forcedTermination']=True
record.update(exitCode=proc.returncode,processReleased=proc.poll() is not None,elapsedSeconds=time.monotonic()-start,endedUtc=datetime.now(timezone.utc).isoformat())
out.with_suffix('.log').write_bytes(stdout+stderr)
verified=0
for entry in manifest['files']:
    p=root/entry['path']
    if p.stat().st_size!=entry['bytes'] or sha(p)!=entry['sha256']: raise ValueError('Package drift: '+entry['path'])
    verified+=1
record['verifiedFilesAfterHealth']=verified
out.write_text(json.dumps(record,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(record,ensure_ascii=False))
raise SystemExit(proc.returncode or int(record.get('forcedTermination',False)))
