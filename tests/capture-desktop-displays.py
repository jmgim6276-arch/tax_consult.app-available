"""Run only the six fixed Qt fixture states in a bound, approved capture plan."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess

parser=argparse.ArgumentParser()
parser.add_argument('--plan',type=Path,required=True)
parser.add_argument('--expected-plan',required=True)
parser.add_argument('--mode',choices=('preflight','capture'),required=True)
parser.add_argument('--receipts',type=Path,required=True)
args=parser.parse_args()

def sha(path):
    with Path(path).open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()

if sha(args.plan)!=args.expected_plan:raise ValueError('Capture plan identity mismatch')
plan=json.loads(args.plan.read_text(encoding='utf-8'))
if len(plan['frames'])!=6 or plan['captureBudget']!=6:raise ValueError('Use the fixed six-frame plan')
for item in plan['fixedFiles']:
    if sha(item['path'])!=item['sha256']:raise ValueError('A bound input drifted: '+item['name'])
for item in plan['frames']:
    if Path(item['output']).exists():raise ValueError('Existing image retained; no automatic capture retry')
if args.receipts.exists():raise ValueError('Use a new receipt directory')
args.receipts.mkdir(parents=True)
environment=json.loads(Path(plan['environmentFile']).read_text(encoding='utf-8'))
results=[]
for index,item in enumerate(plan['frames'],1):
    env=dict(os.environ)
    for name in list(env):
        if name.startswith(('QT_','SYY_','PYTHON','QML')):env.pop(name)
    env.update(environment['common'])
    # Fixed-density candidates deliberately normalize this inherited input;
    # record it separately from the expected effective rendering DPR.
    env['QT_SCALE_FACTOR']=str(item.get('inputScaleFactor',item['dpr']))
    command=[plan['helper'],str(item['workWidth']),str(item['workHeight']),
        '--capture-state',item['state'],'--capture-output',item['output']]
    if args.mode=='preflight':command.append('--preflight')
    result=subprocess.run(command,env=env,capture_output=True,timeout=60)
    (args.receipts/(str(index)+'.json')).write_bytes(result.stdout)
    (args.receipts/(str(index)+'.log')).write_bytes(result.stderr)
    data=json.loads(result.stdout);actual=data['capture']
    if result.returncode or not data['passed'] or actual['dpr']!=item['dpr'] or actual['logicalWidth']!=item['logicalWidth'] or actual['logicalHeight']!=item['logicalHeight']:
        raise AssertionError('Stop after the first differing frame; retain any generated image')
    if args.mode=='capture':
        if not actual['captured']:raise AssertionError('No image produced')
        results.append(dict(actual,sha256=sha(item['output'])))
    else:
        if actual['captured']:raise AssertionError('Preflight must not capture')
        results.append(actual)
    print(args.mode+' '+str(index)+' passed',flush=True)
(args.receipts/'result.json').write_text(json.dumps(dict(planSha256=args.expected_plan,mode=args.mode,
    scope=plan.get('scope','Windows Qt QWidget render with process-local DPR simulation; not production login automation'),frames=results),indent=2),encoding='utf-8')
