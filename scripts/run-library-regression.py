"""Run library functional tests with capture explicitly disabled."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import xml.etree.ElementTree as ET

p=argparse.ArgumentParser()
for name in ('executable','qt','mingw','library','evidence'):
    p.add_argument('--'+name,type=Path,required=True)
a=p.parse_args()
if a.evidence.exists():p.error('Use a new evidence directory; existing evidence is retained')
executable=a.executable.resolve();library=a.library.resolve();evidence=a.evidence.resolve()
if not executable.is_file() or not (library/'index.json').is_file():p.error('Missing test executable/library')
evidence.mkdir(parents=True)
env=dict(os.environ)
for name in list(env):
    if name.startswith(('SYY_','QT_','QML','PYTHON')):env.pop(name)
env.update(SYY_SKIP_CAPTURE='1',SYY_LIBRARY_PATH=str(library),
    QT_QPA_PLATFORM='offscreen',QT_PLUGIN_PATH=str(a.qt.resolve()/'plugins'),
    PATH=str(a.qt.resolve()/'bin')+os.pathsep+str(a.mingw.resolve()/'bin')+os.pathsep+os.environ['PATH'])
r=subprocess.run([str(executable),'-o',str(evidence/'result.xml')+',xml'],
    cwd=evidence,env=env,capture_output=True,timeout=120)
(evidence/'stdout.log').write_bytes(r.stdout);(evidence/'stderr.log').write_bytes(r.stderr)
images=list(evidence.rglob('*.png'))
incidents=ET.parse(evidence/'result.xml').findall('.//Incident')
counts={kind:sum(i.get('type')==kind for i in incidents) for kind in ('pass','fail','skip')}
report=dict(exit=r.returncode,counts=counts,capturedImages=len(images),
    captureSuppression='SYY_SKIP_CAPTURE=1 forced in child; new evidence cwd; unexpected PNGs retained and fail',
    passed=r.returncode==0 and counts['pass']>0 and counts['fail']==0 and not images)
(evidence/'result.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print(json.dumps(report))
raise SystemExit(0 if report['passed'] else 1)
