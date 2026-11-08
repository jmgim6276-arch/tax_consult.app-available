"""Measure actual native maximize/restore with inherited scale-factor stress."""
import argparse
import json
import os
from pathlib import Path
import subprocess

p=argparse.ArgumentParser()
for name in ('executable','qt','mingw','output'):p.add_argument('--'+name,type=Path,required=True)
a=p.parse_args()
if a.output.exists():p.error('Use a new evidence file')
rows=[]
for factor in (1,1.5,2):
    env=dict(os.environ)
    for key in list(env):
        if key.startswith(('QT_','SYY_','PYTHON','QML')):env.pop(key)
    env.update(QT_QPA_PLATFORM='windows',QT_SCALE_FACTOR=str(factor),QT_SCREEN_SCALE_FACTORS=str(factor),
        QT_PLUGIN_PATH=str(a.qt.resolve()/'plugins'),SYY_SKIP_CAPTURE='1',
        PATH=str(a.qt.resolve()/'bin')+os.pathsep+str(a.mingw.resolve()/'bin')+os.pathsep+os.environ['PATH'])
    r=subprocess.run([str(a.executable.resolve())],env=env,capture_output=True,timeout=60)
    data=json.loads(r.stdout);data.update(inheritedFactor=factor,exit=r.returncode)
    rows.append(data)
    print(f'inherited{factor}: exit={r.returncode}, passed={data["passed"]}',flush=True)
report=dict(scope='Native Qt MainWindow/prod objects; synthetic material fixtures, native maximize/restore and small800x540; inherited factors, not actual OS-DPI changes or real login',
    cases=rows,passed=all(x['exit']==0 and x['passed'] for x in rows),capturedImages=0)
a.output.parent.mkdir(parents=True,exist_ok=True)
a.output.write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
raise SystemExit(0 if report['passed'] else 1)
