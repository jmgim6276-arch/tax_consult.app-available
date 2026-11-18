"""Exercise real NSIS upgrade/uninstall with tiny synthetic files and isolated keys."""
import argparse
import importlib.util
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
args=parser.parse_args()
root=args.evidence.resolve()
if root.exists():raise ValueError('Use a new evidence directory; failed runs are retained')
root.mkdir(parents=True)
repo=Path(__file__).resolve().parents[1]
product='CaishuiVerification'+uuid.uuid4().hex[:10]
brand='Caishui Verification '+uuid.uuid4().hex[:8]
state='Software\\CaishuiAnalysis\\Desktop\\'+product
rows=[]
desktop=ctypes.create_unicode_buffer(32768)
assert ctypes.windll.shell32.SHGetFolderPathW(None,0x10,None,0,desktop)==0
shortcut=Path(desktop.value)/(brand+'.lnk')
(root/'fixture-identity.json').write_text(json.dumps(dict(productId=product,shortcutName=brand),indent=2),encoding='utf-8')

def read(name):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,state) as key:return winreg.QueryValueEx(key,name)[0]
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
    spec=importlib.util.spec_from_file_location('verifier',repo/'scripts/installer_verifier.py')
    verifier=importlib.util.module_from_spec(spec);spec.loader.exec_module(verifier)
    verifier.build_verifier(repo,payload,[payload/name for name in entries],folder)
    output=folder/'fixture-setup.exe'
    command=[str(args.compiler.resolve()),'-V2','-INPUTCHARSET','UTF8','-DAppVersion='+version,
        '-DProductId='+product,'-DAppName='+brand,'-DDefaultInstallDir='+str(root/('default-'+version)),'-DIncludeDir='+str(folder),
        '-DMaxInstallDirLength=200','-DInstallerOutput='+str(output),str(repo/'packaging/unified-tester.nsi')]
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
    install(new,root/'unused healthy target')
    assert read('InstallLocation')==str(v2) and shortcut.is_file()
    rows.append('missing-shortcut-restored-without-reinstall')
    shortcut.unlink();shortcut.mkdir()
    install(new,root/'unused shortcut failure',20)
    assert read('InstallLocation')==str(v2)
    shortcut.rmdir();install(new,root/'retry shortcut')
    assert shortcut.is_file();rows.append('shortcut-write-failure-explicit-and-retryable')
    report=v2/'用户报告.txt';report.write_text('Preserve through repair',encoding='utf-8')
    main=v2/'program/caishui-ui-shell.exe';main.write_bytes(b'X'*len(main.read_bytes()))
    replacement=root/'repair same-size corruption';install(new,replacement)
    assert read('InstallLocation')==str(replacement) and report.exists()
    assert (replacement/'program/caishui-ui-shell.exe').read_bytes()==b'Synthetic owned program file'
    rows.append('same-size-corruption-detected-and-repaired')
    uninstall(v2,13);assert report.exists();rows.append('old-uninstaller-cannot-unregister-repaired-copy')
    (replacement/'program/caishui-ui-shell.exe').unlink();shortcut.unlink()
    missing=root/'repair missing files';install(new,missing)
    assert read('InstallLocation')==str(missing) and shortcut.is_file()
    rows.append('missing-program-plus-shortcut-recovers')
    forced=root/'explicit repair'
    execute(subprocess.list2cmdline([str(new),'/S','/REPAIR'])+' /D='+str(forced))
    assert read('InstallLocation')==str(forced)
    assert (missing/'program/caishui-ui-shell.exe').exists()
    rows.append('explicit-repair-preserves-previous-copy')
    # Registry points to a missing directory, not merely one missing executable.
    key='Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\'+product+'-0.4.4.1106'
    with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key,0,winreg.KEY_SET_VALUE) as k:
        winreg.SetValueEx(k,'InstallLocation',0,winreg.REG_SZ,str(root/'absent installation'))
    recovered=root/'repair stale registration';install(new,recovered)
    assert read('InstallLocation')==str(recovered);rows.append('registration-only-recovers')
    # A failed extraction is not registered as the active installation.
    install(broken,root/'broken recovery',19)
    assert read('InstallLocation')==str(recovered);rows.append('failed-recovery-retains-active-registration')
    # No /D: the usual customer double-click path must choose a fresh directory.
    default=root/'default-0.4.4.1106';default.mkdir();(default/'user.txt').write_text('Keep interrupted folder')
    with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key,0,winreg.KEY_SET_VALUE) as k:
        winreg.SetValueEx(k,'InstallLocation',0,winreg.REG_SZ,str(root/'missing again'))
    execute([str(new),'/S'])
    auto=Path(read('InstallLocation'));auto.relative_to(root)
    assert auto!=default and (default/'user.txt').read_text()=='Keep interrupted folder'
    assert (auto/'program/caishui-ui-shell.exe').exists();rows.append('automatic-empty-repair-directory')
    uninstall(auto);assert not shortcut.exists() and report.exists()
    rows.append('repaired-uninstall-retains-original-user-report')
    result=dict(passed=True,checks=rows,root=str(root),productId=product,shortcutName=brand)
    (root/'result.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
    print(json.dumps(dict(passed=True,checks=len(rows))))
    raise SystemExit(0)
install(new,root/'same-version');assert read('InstallLocation')==str(v2);rows.append('same-version-restores-entry');active_shortcut=shortcut.read_bytes()
install(old,root/'downgrade',18);rows.append('downgrade-rejected')
install(broken,v3,19);assert read('InstallLocation')==str(v2);rows.append('failed-upgrade-retains-active-version')
uninstall(v1);assert read('InstallLocation')==str(v2) and sentinel.exists()
assert shortcut.is_file() and shortcut.read_bytes()==active_shortcut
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
result=dict(passed=True,scope='Synthetic fixture installers only; isolated registry and shortcuts',checks=rows,productId=product,shortcutName=brand,root=str(root))
(root/'result.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(dict(passed=True,checks=len(rows),result=str(root/'result.json'))))
