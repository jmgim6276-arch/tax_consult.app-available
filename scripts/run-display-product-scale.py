"""Exercise production objects; injected DPI is never real Windows acceptance."""
import argparse,json,os,subprocess
from pathlib import Path
p=argparse.ArgumentParser()
for name in ('executable','qt','mingw','output'):p.add_argument('--'+name,type=Path,required=True)
a=p.parse_args()
if a.output.exists():p.error('Use a new evidence directory')
out=a.output.resolve();out.mkdir(parents=True)
env=os.environ.copy()
for key in list(env):
    if key.startswith(('QT_','SYY_','PYTHON','QML')):env.pop(key)
env.update(PATH=str(a.qt.resolve()/'bin')+';'+str(a.mingw.resolve()/'bin')+';'+os.environ['PATH'],QT_PLUGIN_PATH=str(a.qt.resolve()/'plugins'),SYY_SKIP_CAPTURE='1')
rows=[]
for platform,dpi in (('windows',0),('windows',144),('windows',288),('windows',48),('windows',72),('offscreen',96)):
    cmd=[str(a.executable.resolve()),str(dpi)]
    if platform=='offscreen':cmd+=['--offscreen']
    r=subprocess.run(cmd,env=dict(env,QT_QPA_PLATFORM=platform),stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=90)
    label=f'{platform}-{dpi}';(out/(label+'.json')).write_bytes(r.stdout);(out/(label+'.log')).write_bytes(r.stderr)
    data=json.loads(r.stdout);rows.append(dict(label=label,exit=r.returncode,passed=data['passed'],S=data['S'],R=data['Rmax'],drift=data['drift'],reachable=data['all24SmallReachable'],clipped=data['clippedStatusActions']))
    print(rows[-1],flush=True)
    if r.returncode or not data['passed']:raise AssertionError('Actual-product window regression; evidence retained')
(out/'result.json').write_text(json.dumps(dict(passed=True,cases=rows,captures=0,realWindows150And300='UNKNOWN; host and synthetic cases separately labelled'),indent=2)+'\n',encoding='utf-8')
