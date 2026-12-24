"""Exercise real NSIS upgrade/uninstall with tiny synthetic files and isolated keys."""
import argparse
import sys
import os
sys.dont_write_bytecode=True
from installer_fixture import InstallerSandbox
import ctypes
import json
from pathlib import Path
import subprocess
import uuid
import winreg
import shutil

parser=argparse.ArgumentParser()
parser.add_argument('--compiler',type=Path,required=True)
parser.add_argument('--evidence',type=Path,required=True)
parser.add_argument('--recovery',action='store_true')
parser.add_argument('--gxx',type=Path,help='MinGW g++ executable, defaults to g++ on PATH')
parser.add_argument('--candidate-ref',help='Test an exact commit instead of the current worktree')
args=parser.parse_args()
sandbox=InstallerSandbox(args.evidence,args.candidate_ref)
root=sandbox.root
source_tree=sandbox.source()
compiler=args.gxx or shutil.which('g++.exe')
if not compiler:
    raise ValueError('Supply MinGW g++ via --gxx or PATH')
compiler=Path(compiler).resolve()
os.environ['PATH']=str(compiler.parent)+';'+os.environ['PATH']
product='CaishuiVerification'+uuid.uuid4().hex[:10]
brand='Caishui Verification '+uuid.uuid4().hex[:8]
state=sandbox.state+'\\'+product
rows=[]
shortcut=sandbox.desktop/(brand+'.lnk')
(root/'fixture-identity.json').write_text(json.dumps(dict(productId=product,shortcutName=brand),indent=2),encoding='utf-8')

def read(name):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,state,0,winreg.KEY_READ|winreg.KEY_WOW64_32KEY) as key:return winreg.QueryValueEx(key,name)[0]
    except FileNotFoundError:return ''

def execute(command,expected=0):
    result=subprocess.run(command,capture_output=True,timeout=60)
    assert result.returncode==expected,(command,result.returncode,result.stdout,result.stderr)

def compile_fixture(version,fail=False):
    folder=root/('build-'+version);folder.mkdir()
    payload=folder/'payload';payload.mkdir()
    entries={'program/caishui-ui-shell.exe':b'Synthetic owned program file',
             '税参谋2.0.exe':b'Synthetic owned entry', '测试说明.txt':b'Synthetic guide'}
    install=[];remove=[]
    for name,content in entries.items():
        source=payload/name;source.parent.mkdir(exist_ok=True);source.write_bytes(content)
        parent=str(Path(name).parent).replace('/','\\');leaf=Path(name).name
        install+=['SetOutPath "$INSTDIR'+('\\'+parent if parent!='.' else '')+'"','File "'+str(source)+'"']
        remove+=['Delete "$INSTDIR\\'+name.replace('/','\\')+'"']
    remove+=['RMDir "$INSTDIR\\program"']
    if fail:install+=['SetErrorLevel 19','Abort']
    (folder/'payload-files.nsh').write_text('\n'.join(install),encoding='utf-8-sig')
    (folder/'payload-remove.nsh').write_text('\n'.join(remove),encoding='utf-8-sig')
    sandbox.build_verifier(source_tree,payload,[payload/name for name in entries],folder,compiler)
    output=folder/'fixture-setup.exe'
    command=[str(args.compiler.resolve()),'-V2','-INPUTCHARSET','UTF8','-DAppVersion='+version,
        '-DProductId='+product,'-DAppName='+brand,'-DDefaultInstallDir='+str(root/('default-'+version)),'-DIncludeDir='+str(folder),
        '-DMaxInstallDirLength=200','-DInstallerOutput='+str(output),str(source_tree/'packaging/unified-tester.nsi')]
    result=subprocess.run(command,capture_output=True)
    (folder/'compiler.log').write_bytes(result.stdout+result.stderr)
    assert result.returncode==0, result.stdout+result.stderr
    return output

def install(executable,folder,expected=0):
    # NSIS consumes the entire unquoted /D= tail, including spaces.
    execute(subprocess.list2cmdline([str(executable),'/S'])+' /D='+str(folder),expected)

def uninstall(folder,expected=0):
    # _?= makes this owned synthetic uninstaller run in place, so the awaited
    # process covers registry/shortcut removal rather than only the temp copier.
    execute(subprocess.list2cmdline([str(folder/'卸载测试版.exe'),'/S'])+' _?='+str(folder),expected)


def repair(folder,expected):
    execute(subprocess.list2cmdline([str(folder/'卸载测试版.exe'),'/S','/REPAIRSHORTCUTS'])+' _?='+str(folder),expected)

def target_of(file):
    script=root/'inspect-shortcut.ps1'
    script.write_text("param($path)\n[Console]::OutputEncoding=[Text.UTF8Encoding]::new($false);"
        "$s=New-Object -ComObject WScript.Shell;[Console]::Write($s.CreateShortcut($path).TargetPath)",encoding='utf-8-sig')
    result=subprocess.check_output(['powershell.exe','-NoProfile','-NonInteractive','-ExecutionPolicy','Bypass',
                                    '-File',str(script),str(file)])
    return Path(result.decode('utf-8'))

old=compile_fixture('0.4.3.1105');new=compile_fixture('0.4.4.1106');broken=compile_fixture('0.4.5.1107',True)
v1=root/'installed old';v2=root/'installed new';v3=root/'failed new'
install(old,v1);assert read('InstallLocation')==str(v1)
assert shortcut.is_file();first_shortcut=shortcut.read_bytes()
sentinel=v1/'用户报告.txt';sentinel.write_text('User-owned synthetic report',encoding='utf-8')
rows.append('first-install')
install(new,v2);assert read('InstallLocation')==str(v2) and read('PreviousInstallLocation')==str(v1)
assert sentinel.read_text(encoding='utf-8')=='User-owned synthetic report'
assert shortcut.is_file() and shortcut.read_bytes()!=first_shortcut
active_shortcut=shortcut.read_bytes();shutil.copyfile(shortcut,root/'active-shortcut.lnk')
rows.append('upgrade-retains-old-files-and-report')
if args.recovery:
    shortcut.unlink()
    damaged = v2/'program/caishui-ui-shell.exe'
    original = damaged.read_bytes()
    damaged.write_bytes(b'X'*len(original))
    verifier = root/'build-0.4.4.1106'/'installer-verify.exe'
    check = subprocess.run([verifier, v2], capture_output=True)
    assert check.returncode != 0 and check.stdout == b'file-mismatch' and not check.stderr
    rows.append('same-size-corruption-safe-category')
# Reuse an occupied destination. The installer allocates a sibling while
# preserving the prior registration, uninstaller and test report.
install(new,v2)
copy=Path(read('InstallLocation'))
assert copy!=v2 and copy.parent==v2.parent and copy.is_dir()
rows.append('same-build-independent-copy')
install(old,v1)
downgrade=Path(read('InstallLocation'))
assert downgrade!=v1 and downgrade.parent==v1.parent and sentinel.is_file()
rows.append('manual-older-version-side-by-side')
uninstall(downgrade)
assert read('InstallLocation')==str(copy) and shortcut.exists()
uninstall(copy)
assert v2.is_dir() and (v2/'卸载测试版.exe').is_file()
# Older copies remain installed and are still individually addressable.
install(broken,v3,19);assert read('InstallLocation')==str(v2);rows.append('failed-upgrade-retains-active-version')
uninstall(v1);assert read('InstallLocation')==str(v2) and sentinel.exists()
if args.recovery:
    assert not shortcut.exists(), 'ordinary uninstall must preserve the original missing desktop slot'
    rows.append('ordinary-uninstall-preserves-original-absence')
    repair(v2,21)
    assert not shortcut.exists(), 'unhealthy current root must not acquire a new desktop entry'
    rows.append('repair-refuses-unhealthy-root')
    damaged.write_bytes(original)
    menu=sandbox.programs/brand
    external=menu/'启动.lnk'
    # A user replaced the start item with a valid shortcut to a different target.
    shutil.copyfile(menu/'卸载.lnk',external)
    custom_bytes=external.read_bytes()
    current_registry=read('InstallLocation')
    copy_row=sandbox.arp+'\\'+product+'-0.4.4.1106'
    with winreg.OpenKey(winreg.HKEY_CURRENT_USER,copy_row,0,winreg.KEY_READ|winreg.KEY_WOW64_32KEY) as key:
        modify=winreg.QueryValueEx(key,'ModifyPath')[0]
    assert '/REPAIRSHORTCUTS' in modify.upper() and str(v2/'卸载测试版.exe').lower() in modify.lower()
    repair(v2,0)
    assert shortcut.is_file() and target_of(shortcut)==v2/'税参谋2.0.exe'
    assert external.read_bytes()==custom_bytes and read('InstallLocation')==current_registry
    rows.append('explicit-repair-restores-healthy-desktop-preserves-custom-slot-and-registration')
else:
    assert shortcut.is_file()
rows.append('old-uninstall-preserves-current-entry-and-user-report')
kernel=ctypes.windll.kernel32
kernel.CreateFileW.argtypes=[ctypes.c_wchar_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p]
kernel.CreateFileW.restype=ctypes.c_void_p
kernel.CloseHandle.argtypes=[ctypes.c_void_p]
handle=kernel.CreateFileW(str(v2/'program/caishui-ui-shell.exe'),0x80000000,1,None,3,0,None)
assert handle not in (None,ctypes.c_void_p(-1).value)
try:uninstall(v2,14)
finally:kernel.CloseHandle(handle)
assert read('InstallLocation')==str(v2);rows.append('busy-file-refuses-uninstall')
report=v2/'用户报告.txt';report.write_text('Keep this report too',encoding='utf-8')
uninstall(v2);assert not read('InstallLocation') and report.exists() and not shortcut.exists();rows.append('current-uninstall-preserves-user-report')
sandbox.verify_receipts()
result=dict(passed=True,hive=str(sandbox.hive),scope='Synthetic fixture installers only; isolated registry and shortcuts',checks=rows,productId=product,shortcutName=brand,root=str(root))
(root/'result.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(dict(passed=True,checks=len(rows),result=str(root/'result.json'))))
