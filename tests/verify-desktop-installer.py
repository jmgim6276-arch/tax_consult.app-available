"""Verify the exact full Setup, preserving prior shortcuts and all user content."""
import argparse
import ctypes
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time
import winreg

parser=argparse.ArgumentParser()
for name in ('installer','identity','destination','evidence'):parser.add_argument('--'+name,type=Path,required=True)
args=parser.parse_args()
repo=Path(__file__).resolve().parents[1]
destination=args.destination.resolve();evidence=args.evidence.resolve()
if destination.exists() or evidence.exists():raise ValueError('Use new install and evidence directories')
identity=json.loads(args.identity.read_text(encoding='utf-8-sig'))
version=identity['version'];own_key='Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\CaishuiExpertTest-'+version
state_key='Software\\CaishuiAnalysis\\Desktop\\CaishuiExpertTest'

def value(key,name):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key) as opened:return winreg.QueryValueEx(opened,name)[0]
    except FileNotFoundError:return None

def require_unused_install_keys(registry, keys):
    # An empty/malformed registration is still somebody else's state. Refuse
    # before creating evidence, installing, or touching shared shortcuts.
    for key in keys:
        try:
            with registry.OpenKey(registry.HKEY_CURRENT_USER,key):
                raise ValueError('An install key already exists; use an isolated test profile')
        except FileNotFoundError:
            pass

require_unused_install_keys(winreg,(own_key,state_key))
evidence.mkdir(parents=True)

def sha(path):
    with path.open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()

def shell_folder(identifier):
    result=ctypes.create_unicode_buffer(32768)
    if ctypes.windll.shell32.SHGetFolderPathW(None,identifier,None,0,result)!=0:raise OSError('Cannot locate current-user shortcuts')
    return Path(result.value)

desktop=shell_folder(0x10);menu=shell_folder(2)/'财税专家'
shortcuts=[desktop/'财税专家.lnk',menu/'启动.lnk',menu/'测试说明.lnk',menu/'卸载.lnk']
previous={path:path.read_bytes() if path.is_file() else None for path in shortcuts}
owned_shortcuts={}
results=dict(source=identity['source'],manifest=identity['manifest'],exe=identity['exe'],version=version,
             installerSha256=sha(args.installer),checks=[],normalLoginAutomated=False,cleanWindowsMachine=False)

def execute(command,expected,label,environment=None):
    result=subprocess.run(command,env=environment,capture_output=True,timeout=180)
    (evidence/(label+'.log')).write_bytes(result.stdout+result.stderr)
    if result.returncode!=expected:raise AssertionError((label,result.returncode,expected))
    results['checks'].append(label)

def install(folder,expected,label):
    execute(subprocess.list2cmdline([str(args.installer.resolve()),'/S'])+' /D='+str(folder),expected,label)

def verify(label):
    execute([sys.executable,str(repo/'scripts/verify-runtime-package.py'),'--package',str(destination),'--repo',str(repo),
        '--expected-source',identity['source'],'--expected-manifest',identity['manifest'],'--expected-exe',identity['exe'],
        '--output',str(evidence/(label+'.json'))],0,label)

def normal_uninstall():
    uninstall=destination/'卸载测试版.exe'
    execute([str(uninstall),'/S'],0,'normal-uninstall-dispatch')
    deadline=time.monotonic()+180
    while time.monotonic()<deadline:
        if not value(own_key,'InstallLocation') and not (destination/'program/caishui-ui-shell.exe').exists() and not uninstall.exists():return
        time.sleep(0.1)
    raise AssertionError('Uninstaller did not complete payload/registration removal')

try:
    populated=evidence/'populated';populated.mkdir();(populated/'keep.txt').write_text('Keep existing files',encoding='utf-8')
    install(populated,12,'nonempty-rejected');assert (populated/'keep.txt').read_text()=='Keep existing files'
    too_long=evidence/('a'*140);install(too_long,17,'long-path-rejected');assert not too_long.exists()
    install(destination,0,'actual-full-install')
    assert value(own_key,'InstallLocation')==str(destination) and value(state_key,'DisplayVersion')==version
    for path in shortcuts:assert path.is_file();owned_shortcuts[path]=sha(path)
    verify('installed-before')
    env=dict(os.environ,PATH=os.environ['SystemRoot']+'\\System32;'+os.environ['SystemRoot'],QT_QPA_PLATFORM='windows',
        QT_PLUGIN_PATH=r'C:\foreign-qt-plugins',QT_QPA_PLATFORM_PLUGIN_PATH=r'C:\foreign-qt-plugins')
    for name in list(env):
        if name.startswith(('SYY_','PYTHON','QML')):env.pop(name)
    execute([str(destination/'财税专家.exe'),'--launcher-health-check'],0,'installed-native-health',env)
    verify('installed-after-health')
    install(evidence/'duplicate',11,'duplicate-rejected')
    kernel=ctypes.windll.kernel32
    kernel.CreateFileW.argtypes=[ctypes.c_wchar_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p]
    kernel.CreateFileW.restype=ctypes.c_void_p;kernel.CloseHandle.argtypes=[ctypes.c_void_p]
    handle=kernel.CreateFileW(str(destination/'program/caishui-ui-shell.exe'),0x80000000,1,None,3,0,None)
    assert handle not in (None,ctypes.c_void_p(-1).value)
    try:
        direct=subprocess.list2cmdline([str(destination/'卸载测试版.exe'),'/S'])+' _?='+str(destination)
        execute(direct,14,'busy-uninstall-rejected')
    finally:kernel.CloseHandle(handle)
    verify('installed-after-busy-refusal')
    sentinels=[destination/'用户报告.txt',destination/'program/用户报告.txt']
    for path in sentinels:path.write_text('User-owned synthetic report; preserve',encoding='utf-8')
    normal_uninstall()
    for path in sentinels:assert path.read_text(encoding='utf-8')=='User-owned synthetic report; preserve'
    assert not value(state_key,'InstallLocation')
    results['checks'].append('user-reports-preserved')
    results['passed']=True
finally:
    # Restore only the pre-test shortcut snapshots. Leave any concurrent change
    # whose bytes no longer match this test's own installed shortcuts untouched.
    for path,before in previous.items():
        if path.exists() and (path not in owned_shortcuts or sha(path)!=owned_shortcuts[path]):continue
        if before is not None:path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(before)
        elif path.exists():path.unlink()
    (evidence/'result.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(dict(passed=results.get('passed',False),checks=len(results['checks']),installerSha256=results['installerSha256'])))
