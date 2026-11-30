"""Exercise the production installer twice with private shell folders and registry prefixes."""
import argparse
import ctypes
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import shutil
import subprocess
import uuid
import winreg

parser = argparse.ArgumentParser()
parser.add_argument('--makensis', type=Path, required=True)
parser.add_argument('--gxx', type=Path, required=True)
parser.add_argument('--evidence', type=Path, required=True)
parser.add_argument('--legacy-template', type=Path, help='Optional frozen, pre-repair NSIS template')
args = parser.parse_args()
root = args.evidence.resolve()
root.mkdir(exist_ok=False, parents=True)
repo = Path(__file__).resolve().parents[1]
scope = 'Software\\CaishuiShortcutFixture\\' + uuid.uuid4().hex
arp = scope + '\\Uninstall'
state = scope + '\\Desktop'
name = 'Shortcut fixture'
version = '2.0.0.1133'
desk, programs = root/'desktop', root/'menu'
desk.mkdir()
programs.mkdir()
menu = programs/name
launch, guide, remove = '税参谋2.0.exe', '测试说明.txt', '卸载测试版.exe'
common = [desk/(name+'.lnk'), menu/'启动.lnk', menu/'测试说明.lnk', menu/'卸载.lnk']
results = []
environment = dict(os.environ, PATH=str(args.gxx.resolve().parent)+';'+os.environ['PATH'])

def ensure(ok, label):
    if not ok:
        raise AssertionError(label)
    results.append(label)

def run(cmd, expected=0):
    result = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=150, env=environment)
    if result.returncode != expected:
        raise AssertionError((result.returncode, expected, cmd, result.stdout[-1200:]))
    return result.stdout

def regvals(key):
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER, key, 0, winreg.KEY_READ | winreg.KEY_WOW64_32KEY) as h:
            return {name: (value, kind) for name,value,kind in
                    (winreg.EnumValue(h, i) for i in range(winreg.QueryInfoKey(h)[1]))}
    except FileNotFoundError:
        return {}

def default(prod): return regvals(state+'\\'+prod)
def snapshot(paths): return [p.read_bytes() if p.exists() else None for p in paths]
def private(prod, copy=1):
    folder = menu/prod/(version if copy==1 else f'{version} 副本 {copy}')
    return [folder/'启动.lnk', folder/'卸载.lnk']

def link(path, target, arguments='', comment=''):
    ps = (root/'link.ps1')
    data=root/'link-input.json'
    data.write_text(json.dumps(dict(path=str(path),target=str(target),arguments=arguments,comment=comment)),encoding='utf8')
    ps.write_text("param($file)\n$ErrorActionPreference='Stop';$d=Get-Content -Raw -Encoding UTF8 -LiteralPath $file|ConvertFrom-Json;"
        "$s=New-Object -ComObject WScript.Shell;$l=$s.CreateShortcut($d.path);"
        "$l.TargetPath=$d.target;$l.Arguments=$d.arguments;$l.Description=$d.comment;$l.Save();"
        "$actual=$s.CreateShortcut($d.path);if($actual.Arguments -cne $d.arguments -or $actual.Description -cne $d.comment)"
        "{throw 'Fixture did not create the requested custom link'}\n",encoding='utf-8-sig')
    run(['powershell.exe','-NoProfile','-NonInteractive','-ExecutionPolicy','Bypass','-File',str(ps),str(data)])

def target(path):
    script=(root/'read.ps1')
    script.write_text("param($p)\n$s=New-Object -ComObject WScript.Shell;"
        "[Console]::OutputEncoding=[Text.UTF8Encoding]::new($false);"
        "[Console]::Write($s.CreateShortcut($p).TargetPath)\n",encoding='utf-8-sig')
    return Path(run(['powershell.exe','-NoProfile','-NonInteractive','-ExecutionPolicy','Bypass','-File',str(script),str(path)]).decode('utf8'))

package = root/'shadow'/'packaging'
package.mkdir(parents=True)
shutil.copyfile(repo/'packaging/installer-verifier.cpp', package/'installer-verifier.cpp')
def scope_source(text):
    text=text.replace('Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall',arp)
    text=text.replace('Software\\\\Microsoft\\\\Windows\\\\CurrentVersion\\\\Uninstall',arp.replace('\\','\\\\'))
    text=text.replace('Software\\CaishuiAnalysis\\Desktop',state)
    return text.replace('Software\\\\CaishuiAnalysis\\\\Desktop',state.replace('\\','\\\\'))

header = (repo/'packaging/installer-shell-links.h').read_text(encoding='utf8')
(package/'installer-shell-links.h').write_text(scope_source(header),encoding='utf8')
nsi = scope_source((repo/'packaging/unified-tester.nsi').read_text(encoding='utf-8-sig'))
assert 'Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall' not in nsi
assert 'Software\\\\Microsoft\\\\Windows\\\\CurrentVersion\\\\Uninstall' not in (package/'installer-shell-links.h').read_text(encoding='utf8')
assert '"' not in str(root) and '$' not in str(root)
nsi=nsi.replace('$DESKTOP',str(desk)).replace('$SMPROGRAMS',str(programs))
assert '$DESKTOP' not in nsi and '$SMPROGRAMS' not in nsi
template = package/'fixture.nsi';template.write_text(nsi,encoding='utf-8-sig')
payload = root/'payload'; payload.mkdir()
parts={launch:b'test only, no executable content',guide:b'fixture guide','program/caishui-ui-shell.exe':b'fixture business file'}
inc=root/'include';inc.mkdir()
files,removes=[],[]
for f, data in parts.items():
    p=payload/f;p.parent.mkdir(exist_ok=True);p.write_bytes(data)
    sub='\\program' if '/' in f else ''
    files += ['SetOutPath "$INSTDIR'+sub+'"','File "'+str(p)+'"']
    removes += ['Delete "$INSTDIR\\'+f.replace('/','\\')+'"']
(inc/'payload-files.nsh').write_text('\n'.join(files),encoding='utf-8-sig')
(inc/'payload-remove.nsh').write_text('\n'.join(removes+['RMDir "$INSTDIR\\program"']),encoding='utf-8-sig')
spec=importlib.util.spec_from_file_location('installer_verifier',repo/'scripts/installer_verifier.py')
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
os.environ['PATH']=environment['PATH']
module.build_verifier(package.parent,payload,[payload/name for name in parts],inc,args.gxx)
setups={}
def compile_setup(prod, source):
    exe=root/(prod+'-setup.exe')
    run([str(args.makensis.resolve()),'-V2','-INPUTCHARSET','UTF8','-DAppVersion='+version,'-DProductId='+prod,'-DAppName='+name,
         '-DIncludeDir='+str(inc),'-DMaxInstallDirLength=230','-DInstallerOutput='+str(exe),str(source)])
    setups[prod]=exe
for prod in ('ProductA','ProductB','ProductC'):
    compile_setup(prod,template)

def install(prod, folder, rc=0):
    run(subprocess.list2cmdline([str(setups[prod]),'/S'])+' /D='+str(folder),rc)

def uninstall(folder, rc=0):
    exe=folder/remove
    ensure(exe.is_file() and folder.parent==root,'owned fixture uninstall '+folder.name)
    # NSIS uninstaller normally copies itself into temp; _? controls only the
    # test process lifetime. The real GUI test exercises its normal self-copy.
    run(subprocess.list2cmdline([str(exe),'/S'])+' _?='+str(folder),rc)

a1,a2,b0,b1,b2,a3,b3,c1=[root/n for n in ('a1','a2','b0','b1','b2','a3','b3','c1')]
install('ProductB',b0);install('ProductA',a1);install('ProductA',a2)
baseline=default('ProductB');prior=snapshot(common);pc=snapshot(private('ProductA')+private('ProductB'))
ensure(target(common[0])==a2/launch and all(pc),'two products and same-version copies have independent entries')
install('ProductB',b1);ensure(target(common[0])==b1/launch and target(common[3])==b1/remove,'public entries switch to new product')
ensure(snapshot(private('ProductA')+private('ProductB'))==pc,'same-version same-copy private links preserved on install')
uninstall(b1)
ensure(snapshot(common)==prior and target(common[0])==a2/launch,'all four original cross-product links restored byte-for-byte')
ensure(default('ProductB')==baseline,'all predecessor default registry values and types restored')
ensure(snapshot(private('ProductA')+private('ProductB'))==pc,'both private link pairs preserved after uninstall')
user=root/'user-owned.txt';user.write_text('customer content',encoding='utf8')
link(common[0],user);link(common[1],a2/launch,'--user-option','user-chosen');common[2].unlink()
custom=snapshot(common)
install('ProductB',b2)
ensure(snapshot(common)[:2]==custom[:2] and common[2].is_file(),'external and same-target customized shortcuts preserved during install')
link(common[3],b2/remove,'--user-option','keep my link');changed=common[3].read_bytes()
uninstall(b2)
ensure(snapshot(common)[:3]==custom[:3] and common[3].read_bytes()==changed,'uninstall preserves modified links and restores originally empty slot')
common[0].write_bytes(prior[0]);common[1].write_bytes(prior[1]);common[2].write_bytes(prior[2]);common[3].write_bytes(prior[3])
install('ProductA',a3);install('ProductB',b3)
uninstall(a3);ensure(target(common[0])==b3/launch,'removing older copy cannot take over current entries')
uninstall(b3);ensure(snapshot(common)==prior,'out-of-order uninstall skips removed intermediate owner')
locked=root/'locked'
old_private=menu/'ProductB'/(version+' 副本 2')
old_private.mkdir(exist_ok=True)
mine=old_private/'启动.lnk';link(mine,user)
private_user_bytes=mine.read_bytes()
install('ProductB',locked)
alternate=menu/'ProductB'/(version+' 副本 2 (2)')
ensure(mine.read_bytes()==private_user_bytes and target(alternate/'启动.lnk')==locked/launch,
       'occupied private menu keeps user link and obtains a distinct working directory')
kernel=ctypes.WinDLL('kernel32',use_last_error=True)
kernel.CreateFileW.argtypes=[ctypes.c_wchar_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p,ctypes.c_uint32,ctypes.c_uint32,ctypes.c_void_p]
kernel.CreateFileW.restype=ctypes.c_void_p
kernel.CloseHandle.argtypes=[ctypes.c_void_p]
handle=kernel.CreateFileW(str(common[0]),0x80000000,1,None,3,0x80,None)
assert handle not in (None,ctypes.c_void_p(-1).value)
try:
    uninstall(locked,20)
    ensure((locked/remove).is_file() and (locked/'installation.ini').is_file(),'failed shell cleanup retains registered retry entry')
finally:
    kernel.CloseHandle(handle)
uninstall(locked)
ensure(snapshot(common)==prior and mine.read_bytes()==private_user_bytes and not alternate.exists(),
       'retry restores all public entries while preserving original private directory')
# Failure before the new private group is writable must preserve both defaults.
blocker=menu/'ProductC';blocker.write_text('mine',encoding='utf8')
install('ProductC',c1,20)
ensure(snapshot(common)==prior and blocker.read_text()=='mine' and not default('ProductC'),'collision with user-owned path has no partial default/shortcut takeover')
if args.legacy_template:
    frozen=scope_source(args.legacy_template.read_text(encoding='utf-8-sig'))
    ensure('Function CreateShortcuts' in frozen and '--install-links' not in frozen,'actual pre-repair NSIS source used for legacy links')
    legacy=package/'legacy.nsi'
    legacy.write_text(frozen.replace('$DESKTOP',str(desk)).replace('$SMPROGRAMS',str(programs)),encoding='utf-8-sig')
    compile_setup('Shuicanmou2Acceptance',legacy)
    old=root/'legacy';fixed=root/'fixed'
    install('Shuicanmou2Acceptance',old)
    legacy_private=[menu/version/'启动.lnk',menu/version/'卸载.lnk']
    old_state=snapshot(common+legacy_private)
    ensure(all(old_state) and target(common[0])==old/launch,'original NSIS produced six genuine links')
    install('ProductA',fixed)
    ensure(target(common[0])==fixed/launch and target(common[1])==fixed/launch,'fixed installer recognizes legacy NSIS public links')
    uninstall(fixed)
    ensure(snapshot(common+legacy_private)==old_state,'legacy four public and two private entries survive exact round trip')
output={'passed':True,'checks':results,'registry':scope,'shell':str(programs),'desktop':str(desk),
        'originalPublicSHA256':[hashlib.sha256(b).hexdigest() for b in prior]}
(root/'result.json').write_text(json.dumps(output,indent=2),encoding='utf8')
print(json.dumps(output))

