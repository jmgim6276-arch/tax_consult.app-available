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
parser.add_argument('--preserve-existing-install',type=Path,
                    help='Explicitly pinned older install; never uninstall or modify its files')
parser.add_argument('--expected-existing-version')
parser.add_argument('--expected-existing-exe')
parser.add_argument('--expected-existing-launcher')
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

def snapshot(key):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key) as opened:
            children,count,_=winreg.QueryInfoKey(opened)
            if children:raise ValueError('Unexpected registry subkeys; no mutation permitted')
            return {name:(data,kind) for name,data,kind in (winreg.EnumValue(opened,n) for n in range(count))}
    except FileNotFoundError:return None

before_state=snapshot(state_key)
before_old_key=None
old_root=None
old_files=None
if snapshot(own_key) is not None:
    raise ValueError('The target version already exists; it will not be changed')
if before_state:
    if not args.preserve_existing_install:
        raise ValueError('An installation already owns this product key; it will not be changed by this test')
    old_root=args.preserve_existing_install.resolve()
    expected_version=args.expected_existing_version or ''
    parts=expected_version.split('.')
    if len(parts)!=4 or not all(x.isdigit() and int(x)<=65535 for x in parts):
        raise ValueError('Pin the previous four-part version')
    if tuple(map(int,parts))>=tuple(map(int,version.split('.'))):
        raise ValueError('Only a strictly older existing install may be preserved')
    if (value(state_key,'InstallLocation')!=str(old_root) or
            value(state_key,'DisplayVersion')!=expected_version or
            old_root==destination or old_root in destination.parents or destination in old_root.parents):
        raise ValueError('Previous install identity/path differs from the explicit pin')
    old_key='Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\CaishuiExpertTest-'+expected_version
    before_old_key=snapshot(old_key)
    if not before_old_key or value(old_key,'InstallLocation')!=str(old_root):
        raise ValueError('Previous version uninstall registration does not match')
    for name,expected in [('program/caishui-ui-shell.exe',args.expected_existing_exe),
                          ('财税专家.exe',args.expected_existing_launcher)]:
        if not expected or hashlib.sha256((old_root/name).read_bytes()).hexdigest()!=expected:
            raise ValueError('Previous executable/launcher differs from its fixed identity')
    old_files={str(path.relative_to(old_root)):(path.stat().st_size,path.stat().st_mtime_ns)
               for path in old_root.rglob('*') if path.is_file()}
elif args.preserve_existing_install:
    raise ValueError('No previous state exists to preserve')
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
shortcuts_removed_by_test=set()
state_removed_by_test=False
if old_root:
    # Durable recovery evidence is written before the first installation action.
    def serialized(values):
        return {name:{'type':kind,'value':data.hex() if isinstance(data,bytes) else data,
                      'encoding':'hex' if isinstance(data,bytes) else 'native'}
                for name,(data,kind) in (values or {}).items()}
    (evidence/'previous-registry.json').write_text(json.dumps(dict(state=serialized(before_state),
        uninstall=serialized(before_old_key),location=str(old_root)),ensure_ascii=False,indent=2),encoding='utf-8')
    (evidence/'previous-directory-metadata.json').write_text(json.dumps(old_files,ensure_ascii=False,indent=2),encoding='utf-8')
    script='''[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
$shell=New-Object -ComObject WScript.Shell
$rows=@(foreach($p in ($env:CAISHUI_TEST_SHORTCUT_PATHS | ConvertFrom-Json)) {
  $exists=Test-Path -LiteralPath $p
  $target=if($exists){$shell.CreateShortcut($p).TargetPath}else{$null}
  [pscustomobject]@{path=$p;exists=$exists;target=$target}
})
ConvertTo-Json -InputObject $rows -Compress'''
    target_read=subprocess.run(['powershell.exe','-NoProfile','-Command',script],capture_output=True,
        env=dict(os.environ,CAISHUI_TEST_SHORTCUT_PATHS=json.dumps([str(p) for p in shortcuts])),timeout=30,check=True)
    targets=json.loads(target_read.stdout.decode('utf-8-sig'))
    assert all((row['exists'] and previous[Path(row['path'])] is not None) or
               (not row['exists'] and previous[Path(row['path'])] is None) for row in targets)
    (evidence/'previous-shortcut-targets.json').write_text(json.dumps(targets,ensure_ascii=False,indent=2),encoding='utf-8')
    recovery=evidence/'previous-shortcuts';recovery.mkdir()
    for index,(path,data) in enumerate(previous.items()):
        if data is not None:(recovery/(str(index)+'.lnk')).write_bytes(data)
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
    global state_removed_by_test
    uninstall=destination/'卸载测试版.exe'
    owned_before={path for path in shortcuts if path.is_file() and sha(path)==owned_shortcuts.get(path)}
    if len(owned_before)!=len(shortcuts):raise ValueError('Shortcut changed before uninstall; no forced cleanup')
    execute([str(uninstall),'/S'],0,'normal-uninstall-dispatch')
    deadline=time.monotonic()+180
    while time.monotonic()<deadline:
        if not value(own_key,'InstallLocation') and not (destination/'program/caishui-ui-shell.exe').exists() and not uninstall.exists():
            if snapshot(state_key) is not None:raise ValueError('Install state changed during uninstall')
            state_removed_by_test=True
            shortcuts_removed_by_test.update(path for path in owned_before if not path.exists())
            return
        time.sleep(0.1)
    raise AssertionError('Uninstaller did not complete payload/registration removal')

def restore_previous_install():
    if not old_root:return
    # The old install is read-only. Refuse to overwrite a concurrent change.
    if snapshot(old_key)!=before_old_key:raise ValueError('Previous uninstall key changed concurrently')
    for name,expected in [('program/caishui-ui-shell.exe',args.expected_existing_exe),
                          ('财税专家.exe',args.expected_existing_launcher)]:
        if sha(old_root/name)!=expected:raise ValueError('Previous install changed during the test')
    current=snapshot(state_key)
    expected_ours=dict(before_state)
    expected_ours.update({
        'InstallLocation':(str(destination),winreg.REG_SZ),
        'DisplayVersion':(version,winreg.REG_SZ),
        'PreviousInstallLocation':(str(old_root),winreg.REG_SZ),
        'PreviousVersion':(args.expected_existing_version,winreg.REG_SZ)})
    if current==before_state:
        pass
    elif (current is None and state_removed_by_test) or current==expected_ours:
        if current is not None:winreg.DeleteKey(winreg.HKEY_CURRENT_USER,state_key)
        with winreg.CreateKey(winreg.HKEY_CURRENT_USER,state_key) as opened:
            for name,(data,kind) in before_state.items():winreg.SetValueEx(opened,name,0,kind,data)
    else:raise ValueError('Current install state changed concurrently; left untouched')
    if snapshot(state_key)!=before_state:raise ValueError('Previous state restoration differs')
    results['previousInstallPreserved']=True
    after_files={str(path.relative_to(old_root)):(path.stat().st_size,path.stat().st_mtime_ns)
                 for path in old_root.rglob('*') if path.is_file()}
    if after_files!=old_files:raise ValueError('Previous directory metadata changed; no file restoration attempted')
    results['previousDirectoryMetadataUnchanged']=True

def restore_previous_shortcuts():
    conflicts=[]
    for path,before in previous.items():
        current=path.read_bytes() if path.is_file() else None
        if current==before:continue
        if (current is not None and hashlib.sha256(current).hexdigest()==owned_shortcuts.get(path)) or (current is None and path in shortcuts_removed_by_test):
            if before is not None:path.parent.mkdir(parents=True,exist_ok=True);path.write_bytes(before)
            elif path.exists():path.unlink()
        else:conflicts.append(str(path))
    return conflicts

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
    conflicts=restore_previous_shortcuts()
    try:
        restore_previous_install()
        if conflicts:raise ValueError('Concurrent shortcut changes retained: '+repr(conflicts))
        results['previousShortcutBytesRestored']=all((path.read_bytes() if path.is_file() else None)==data for path,data in previous.items())
    except Exception as error:
        results['passed']=False;results['restorationError']=str(error)
        (evidence/'result.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf-8')
        raise
    (evidence/'result.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(dict(passed=results.get('passed',False),checks=len(results['checks']),installerSha256=results['installerSha256'])))
