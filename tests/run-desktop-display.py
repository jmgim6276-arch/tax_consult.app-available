"""Exercise real Qt pages in injected logical work areas, not real OS settings."""
import argparse
import json
import os
from pathlib import Path
import subprocess

parser=argparse.ArgumentParser()
parser.add_argument('--executable',type=Path,required=True)
parser.add_argument('--qt',type=Path,required=True)
parser.add_argument('--output',type=Path,required=True)
args=parser.parse_args()
if args.output.exists():
    parser.error('Use a new evidence file')
cases=[(1366,768,1),(1920,1080,1),(1920,1080,1.25),(1920,1080,1.5),
       (1920,1080,1.75),(1920,1080,2),(1920,1080,2.5),(1920,1080,3),
       (1920,1080,4),(1920,1080,5),(2560,1440,1.5),(3840,2160,2),
       (3840,2160,3),(3840,2160,4),(3440,1440,1.25),(1080,1920,1.5),
       (800,600,1.25),(480,360,1)]
rows=[]
for width,height,scale in cases:
    env=dict(os.environ,QT_QPA_PLATFORM='offscreen',QT_PLUGIN_PATH=str(args.qt/'plugins'),
             QT_SCALE_FACTOR=str(scale),QT_DEBUG_PLUGINS='0',
             PATH=str(args.qt/'bin')+os.pathsep+os.environ['PATH'])
    # Work-area containment only: the ratio is a fixture input, not a Windows
    # setting or a second product zoom. Native S/maximized R have separate tests.
    logical=(max(160,int(width/scale)),max(160,int(height/scale)-60))
    result=subprocess.run([str(args.executable.resolve()),*map(str,logical)],env=env,capture_output=True,timeout=60)
    try: data=json.loads(result.stdout.decode('utf-8'))
    except (ValueError,UnicodeError): data={'passed':False,'stderr':result.stderr.decode('utf-8',errors='replace')[-2000:]}
    rows.append(dict(physicalScreen=[width,height],scale=scale,logicalWorkArea=logical,exit=result.returncode,**data))
    print(f'{width}x{height} @{scale}: exit={result.returncode}, passed={data["passed"]}',flush=True)
args.output.parent.mkdir(parents=True,exist_ok=True)
args.output.write_text(json.dumps(dict(scope='Injected logical-work-area containment on offscreen Qt; not actual Windows DPI or native fractional scale validation',cases=rows),ensure_ascii=False,indent=2),encoding='utf-8')
raise SystemExit(0 if all(r['exit']==0 and r['passed'] for r in rows) else 1)
