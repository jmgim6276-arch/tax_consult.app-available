"""Compile and test system DPI mapping; simulated observations are labelled."""
import argparse,json,os,subprocess
from pathlib import Path
p=argparse.ArgumentParser()
for name in ('qt','mingw','output'):p.add_argument('--'+name,type=Path,required=True)
a=p.parse_args();repo=Path(__file__).resolve().parents[1]
if a.output.exists():p.error('Use a new evidence directory')
out=a.output.resolve();out.mkdir(parents=True);qt=a.qt.resolve();mingw=a.mingw.resolve()
env=os.environ.copy();env['PATH']=str(mingw/'bin')+';'+str(qt/'bin')+';'+env['PATH'];env['QT_QPA_PLATFORM_PLUGIN_PATH']=str(qt/'plugins/platforms')
env['QT_QPA_PLATFORM']='windows'
args=[str(mingw/'bin/g++.exe'),'-std=gnu++11','-DUNICODE','-D_UNICODE','-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(repo/'app')]
for module in ('','QtCore','QtGui','QtWidgets'):args+=['-I'+str(qt/'include'/module)]
exe=out/'system-scale-probe.exe'
args += [str(repo/'tests/desktop-system-scale-probe.cpp'),'-o',str(exe),'-L'+str(qt/'lib'),'-lQt5Widgets','-lQt5Gui','-lQt5Core','-luser32']
with (out/'build.log').open('wb') as log:subprocess.run(args,env=env,stdout=log,stderr=subprocess.STDOUT,check=True)
rows=[]
for dpi,font_dpi in ((0,96),(144,96),(288,96),(144,144),(288,288),(-1,96)):
    label=f'dpi-{dpi}-font-{font_dpi}'
    case=dict(env,QT_FONT_DPI=str(font_dpi),QT_SCALE_FACTOR='9',QT_AUTO_SCREEN_SCALE_FACTOR='1',QT_SCREEN_SCALE_FACTORS='9',QT_DEVICE_PIXEL_RATIO='9')
    r=subprocess.run([str(exe),str(dpi)],env=case,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=20)
    (out/(label+'.json')).write_bytes(r.stdout);(out/(label+'.log')).write_bytes(r.stderr)
    data=json.loads(r.stdout);rows.append(dict(label=label,exit=r.returncode,passed=data['passed'],dpr=data['effectiveDpr']))
    print(rows[-1],flush=True)
    if r.returncode or not data['passed']:raise AssertionError('System-map regression; failed evidence retained')
    if dpi>0 and abs(data['effectiveDpr']-dpi/96)>0.02:raise AssertionError('DPI applied more than once')
(out/'result.json').write_text(json.dumps(dict(passed=True,cases=rows,captures=0,realWindows150And300='UNKNOWN; synthetic observations only'),indent=2)+'\n',encoding='utf-8')
