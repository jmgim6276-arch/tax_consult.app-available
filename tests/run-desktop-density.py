"""Check the real catalog's columns and user-selected fixed 100% density."""
import argparse
import json
import os
from pathlib import Path
import subprocess

p=argparse.ArgumentParser()
p.add_argument('--executable',type=Path,required=True)
p.add_argument('--qt',type=Path,required=True)
p.add_argument('--mingw',type=Path,required=True)
p.add_argument('--output',type=Path,required=True)
a=p.parse_args()
if a.output.exists():
    p.error('Use a new evidence file')
rows=[]
for platform in ('offscreen','windows'):
    for factor in (1,1.5,2):
        for width,height in ((1248,828),(1280,660),(800,540)):
            env=dict(os.environ,QT_QPA_PLATFORM=platform,QT_SCALE_FACTOR=str(factor),
                QT_AUTO_SCREEN_SCALE_FACTOR='1',QT_SCREEN_SCALE_FACTORS=str(factor),
                QT_DEVICE_PIXEL_RATIO=str(factor),QT_PLUGIN_PATH=str(a.qt/'plugins'),
                PATH=str(a.qt/'bin')+os.pathsep+str(a.mingw/'bin')+os.pathsep+os.environ['PATH'])
            r=subprocess.run([str(a.executable.resolve()),str(width),str(height),'4','76'],
                env=env,capture_output=True,timeout=30)
            try:
                data=json.loads(r.stdout)
            except (ValueError,UnicodeError):
                data={'passed':False,'stderr':r.stderr.decode('utf-8',errors='replace')[-1000:]}
            data.update(requestedPlatform=platform,inheritedFactor=factor,exit=r.returncode)
            data['contractPassed']=(r.returncode==0 and data['passed'] and
                data.get('columns')==4 and data.get('dpr')==1 and
                data.get('applicationFontPixels')==13 and
                all(c['height']==76 and c['physicalHeight']==76 for c in data.get('cards',[])) and
                (platform!='windows' or data.get('nativeDpiAwareness')==2))
            rows.append(data)
            print(f'{platform} inherited={factor} {width}x{height}: {data["contractPassed"]}',flush=True)
report={'scope':'Actual MainWindow/catalog and shared production startup policy; inherited-factor stress and native windows. No OS DPI-setting change, actual mixed-DPI drag or cross-machine claim.',
    'contract':'User explicitly selected fixed 100% font/icon size and four catalog columns on 2026-11-06',
    'passed':all(r['contractPassed'] for r in rows),'cases':rows}
a.output.parent.mkdir(parents=True,exist_ok=True)
a.output.write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
raise SystemExit(0 if report['passed'] else 1)
