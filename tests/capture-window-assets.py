"""Execute only four fixed normal/maximized fixture frames in an approved plan."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess

p=argparse.ArgumentParser()
p.add_argument('--plan',type=Path,required=True)
p.add_argument('--expected-plan',required=True)
p.add_argument('--mode',choices=('preflight','capture'),required=True)
p.add_argument('--receipts',type=Path,required=True)
a=p.parse_args()
def sha(path):
    with Path(path).open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()
if sha(a.plan)!=a.expected_plan:raise ValueError('Plan drift')
plan=json.loads(a.plan.read_text(encoding='utf-8'))
if len(plan['frames'])!=4 or plan['newCaptureBudget']!=4 or plan['priorCaptures']!=5 or plan['totalAfterCapture']!=9:
    raise ValueError('Use the declared five prior + four new frame budget')
for item in plan['fixedFiles']:
    if sha(item['path'])!=item['sha256']:raise ValueError('Fixed input drift: '+item['name'])
for item in json.loads(Path(plan['inputInventory']).read_text(encoding='utf-8'))['inputs']:
    if sha(item['path'])!=item['sha256']:raise ValueError('Runtime/link/material input drift: '+item['name'])
prior=json.loads(Path(plan['priorCaptureRecord']).read_text(encoding='utf-8'))
if len(prior['images'])!=5:raise ValueError('Prior capture count changed')
for item in prior['images']:
    if sha(item['path'])!=item['sha256']:raise ValueError('Retain the prior capture evidence')
for item in plan['frames']:
    if Path(item['output']).exists():raise ValueError('Keep existing PNG; no automatic retry')
if a.receipts.exists():raise ValueError('Use a new receipt directory')
a.receipts.mkdir(parents=True)
environment=json.loads(Path(plan['environmentFile']).read_text(encoding='utf-8'))
frames=[]
for index,item in enumerate(plan['frames'],1):
    env=dict(os.environ)
    for key in list(env):
        if key.startswith(('SYY_','QT_','PYTHON','QML')):env.pop(key)
    env.update(environment['common']);env['SYY_SKIP_CAPTURE']='1'
    command=[plan['helper'],'--capture-state',item['state'],'--capture-output',item['output'],'--visual-library',plan['library']]
    if a.mode=='preflight':command.append('--preflight')
    r=subprocess.run(command,cwd=plan['workingDirectory'],env=env,capture_output=True,timeout=60)
    (a.receipts/(str(index)+'.json')).write_bytes(r.stdout)
    (a.receipts/(str(index)+'.log')).write_bytes(r.stderr)
    data=json.loads(r.stdout);actual=data['capture']
    if r.returncode or not data['passed'] or actual['width']!=item['width'] or actual['height']!=item['height'] or actual['dpr']!=1:
        raise AssertionError('Stop at first mismatch; retain any generated image')
    if a.mode=='capture':
        if not actual['captured']:raise AssertionError('No image produced')
        actual['sha256']=sha(item['output'])
    elif actual['captured']:raise AssertionError('Preflight captured an image')
    frames.append(actual);print(a.mode+' '+item['state']+' passed',flush=True)
(a.receipts/'result.json').write_text(json.dumps(dict(planSha256=a.expected_plan,mode=a.mode,
    scope=plan['scope'],priorCaptures=5,newCaptures=4 if a.mode=='capture' else 0,frames=frames),indent=2)+'\n',encoding='utf-8')
