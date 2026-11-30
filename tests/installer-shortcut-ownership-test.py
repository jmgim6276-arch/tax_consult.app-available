"""Exercise the production installer twice with private shell folders and registry prefixes."""
import argparse
import ctypes
import sys
sys.dont_write_bytecode = True
from installer_fixture import InstallerSandbox, RELEASE_1126, PRE_JOURNAL, evidence_path
import json
import os
from pathlib import Path
import shutil
import subprocess
import winreg

parser = argparse.ArgumentParser()
parser.add_argument('--makensis', type=Path, required=True)
parser.add_argument('--gxx', type=Path, required=True)
parser.add_argument('--evidence', type=Path, required=True)
parser.add_argument('--legacy-template', type=Path, help='Optional copy of one of the two pinned historical templates')
parser.add_argument('--candidate-ref', help='Test an exact Git revision instead of the current worktree')
cases = ('basic', 'old-first', 'new-first', 'occupied-protection', 'legacy-chain', 'missing-launcher', 'missing-guide', 'missing-custom',
         'failed-install', 'concurrent', 'settings')
parser.add_argument('--case', choices=cases, help='Run one scenario; the default runs and records all')
args = parser.parse_args()
if args.legacy_template:
    supplied = args.legacy_template.read_bytes().decode('utf-8-sig').splitlines()
    if not any(supplied == InstallerSandbox.read_source('packaging/unified-tester.nsi', sha).decode('utf-8-sig').splitlines()
               for sha in (RELEASE_1126, PRE_JOURNAL)):
        parser.error('--legacy-template must match the pinned 1126 or pre-journal source')
if not args.case:
    output = evidence_path(args.evidence)
    output.mkdir(exist_ok=False, parents=True)
    summaries = {}
    for case in cases:
        cmd = [sys.executable, '-B', str(Path(__file__).resolve()), '--makensis', str(args.makensis),
               '--gxx', str(args.gxx), '--evidence', str(output/case), '--case', case]
        if args.candidate_ref:
            cmd += ['--candidate-ref', args.candidate_ref]
        with (output/(case+'.log')).open('wb') as log:
            result = subprocess.run(cmd, stdout=log, stderr=subprocess.STDOUT)
        entry = {'exitCode': result.returncode, 'passed': result.returncode == 0}
        if result.returncode == 0:
            case_result = json.loads((output/case/'result.json').read_text(encoding='utf8'))
            entry['checks'] = len(case_result['checks'])
        summaries[case] = entry
    passed = all(s['passed'] for s in summaries.values())
    total = sum(case.get('checks',0) for case in summaries.values())
    (output/'result.json').write_text(json.dumps({'passed': passed, 'cases': summaries, 'completedChecks': total},
                                                indent=2), encoding='utf8')
    print(json.dumps(summaries))
    sys.exit(0 if passed else 1)
sandbox = InstallerSandbox(args.evidence, args.candidate_ref)
root = sandbox.root
scope, arp, state = sandbox.registry, sandbox.arp, sandbox.state
name = 'Shortcut fixture '+sandbox.id[:8]
version = '2.0.0.1133'
desk, programs = sandbox.desktop, sandbox.programs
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

candidate = sandbox.source()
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
os.environ['PATH']=environment['PATH']
sandbox.build_verifier(candidate,payload,[payload/f for f in parts],inc,args.gxx)
setups={}
def compile_setup(prod, source=None, version_tag=version, channel='test'):
    base = source or candidate
    includes = inc
    if base != candidate:
        includes = base/'include'
        includes.mkdir(exist_ok=True)
        for leaf in ('payload-files.nsh','payload-remove.nsh'):
            shutil.copyfile(inc/leaf,includes/leaf)
        sandbox.build_verifier(base,payload,[payload/f for f in parts],includes,args.gxx)
    exe=root/(prod+'-'+version_tag+'-setup.exe')
    run([str(args.makensis.resolve()),'-V2','-INPUTCHARSET','UTF8','-DAppVersion='+version_tag,
         '-DProductId='+prod,'-DAppName='+name,'-DAppChannel='+channel,
         '-DDefaultInstallDir='+str(root/('default-'+prod)), '-DIncludeDir='+str(includes),
         '-DMaxInstallDirLength=240','-DInstallerOutput='+str(exe),str(base/'packaging/unified-tester.nsi')])
    setups[prod]=exe

def install(prod, folder, rc=0):
    run(subprocess.list2cmdline([str(setups[prod]),'/S'])+' /D='+str(folder),rc)

def uninstall(folder, rc=0):
    exe=folder/remove
    ensure(exe.is_file() and folder.parent==root,'owned fixture uninstall '+folder.name)
    # NSIS uninstaller normally copies itself into temp; _? controls only the
    # test process lifetime. The real GUI test exercises its normal self-copy.
    run(subprocess.list2cmdline([str(exe),'/S'])+' _?='+str(folder),rc)

def basic():
    for prod in ('ProductA','ProductB','ProductC'):
        compile_setup(prod)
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


legacy_product = 'Shuicanmou2Acceptance'
current_product = 'CaishuiUpdateC161Test'


def points_to(paths, folder, names):
    return all(p.is_file() and target(p) == folder/n and (folder/n).is_file() for p,n in zip(paths,names))


def four_links(brand):
    group = programs/brand
    return [desk/(brand+'.lnk'), group/'启动.lnk', group/'测试说明.lnk', group/'卸载.lnk']


def mixed_1126(case):
    compile_setup(legacy_product, sandbox.source(RELEASE_1126), '2.0.0.1126', 'stable')
    compile_setup(current_product)
    old, fixed = root/'old1126', root/'fixed'
    install(legacy_product, old)
    old_private = [menu/'2.0.0.1126'/'启动.lnk', menu/'2.0.0.1126'/'卸载.lnk']
    before = snapshot(common+old_private)
    ensure(all(before), '1126 created its genuine six links')
    protected = four_links(name+'（新版）')
    user_bytes = None
    if case == 'occupied-protection':
        protected[1].parent.mkdir()
        user_file = root/'user.txt'
        user_file.write_bytes(b'customer')
        link(protected[0], user_file, '--user', 'owned by user')
        link(protected[1], user_file, '--user', 'owned by user')
        user_bytes = snapshot(protected)
        protected = four_links(name+'（新版） (2)')
    install(current_product, fixed)
    target_names = [launch,launch,guide,remove]
    ensure(points_to(common,fixed,target_names), 'shared entries initially lead to current copy')
    initial_protection = points_to(protected,fixed,target_names)
    if case == 'new-first':
        uninstall(fixed)
        ensure(snapshot(common+old_private)==before and not any(snapshot(protected)),
               'new-first restores six exact 1126 links and clears the four owned alternates')
        ensure(initial_protection, 'all four protected entries were usable while 1126 and current coexisted')
        return
    uninstall(old)
    ensure(points_to(protected,fixed,target_names), 'uninstalling 1126 first leaves four usable current entries')
    ensure(initial_protection, 'all four protected entries were usable before the legacy uninstall')
    if user_bytes is not None:
        ensure(snapshot(four_links(name+'（新版）')) == user_bytes, 'user-owned aliases survive the old uninstaller')
    # This copy is installed after the sole legacy ARP entry is gone. It still needs the same alias set.
    newer=root/'next-copy'
    install(current_product,newer)
    ensure(points_to(protected,newer,target_names), 'next current copy inherits the working protected slots')
    uninstall(newer)
    ensure(points_to(protected,fixed,target_names), 'protected slots fall back to remaining current copy')
    uninstall(fixed)
    ensure(not any(snapshot(protected)), 'last current copy removes its owned fallback entries')
    if user_bytes is not None:
        ensure(snapshot(four_links(name+'（新版）')) == user_bytes, 'last uninstall preserves occupied aliases exactly')


def legacy_chain():
    compile_setup(legacy_product,sandbox.source(PRE_JOURNAL),'2.0.0.1130','stable')
    compile_setup(current_product)
    a1,a2,b=root/'old1',root/'old2',root/'new'
    install(legacy_product,a1)
    install(legacy_product,a2)
    prior=snapshot(common)
    install(current_product,b)
    uninstall(b)
    ensure(snapshot(common)==prior, 'pre-journal template restores exact directly preceding four slots')
    second=root/'new2'
    install(current_product,second)
    uninstall(a2)
    ensure(points_to(common,second,[launch,launch,guide,remove]), 'later historical uninstaller preserves new entries')
    uninstall(second)
    ensure(points_to(common,a1,[launch,launch,guide,remove]), 'after losing historical middle owner, four entries lead to oldest healthy owner')


def damaged_previous(lost, custom=False):
    compile_setup('ProductA')
    compile_setup('ProductB')
    old,new=root/'old',root/'new'
    install('ProductA',old)
    if custom:
        link(common[0],old/launch,'--custom-option','customer edit')
        user_link=common[0].read_bytes()
    (old/lost).unlink()
    install('ProductB',new)
    if custom:
        ensure(common[0].read_bytes()==user_link,'customer changes to a now-broken link remain intact')
    start_index=1 if custom else 0
    ensure(points_to(common[start_index:],new,[launch,launch,guide,remove][start_index:]),
           'new install owns all four previously unmodified slots despite missing predecessor target')
    uninstall(new)


def failed_candidate():
    compile_setup('ProductC')
    menu.mkdir()
    blocked=menu/'ProductC'
    blocked.write_bytes(b'user setting')
    failed,ok=root/'rejected',root/'good'
    install('ProductC',failed,20)
    failed_row=arp+'\\ProductC-'+version
    ensure(not default('ProductC') and not any(snapshot(common)), 'failed install does not become the active public copy')
    pending_row=arp+'\\PendingShell-ProductC-'+version
    ensure(not regvals(failed_row), 'failed copy cannot occupy a normal product registry entry')
    registered=regvals(pending_row)
    ensure(bool(registered), 'failed copy retains a separately addressable cleanup registration')
    if registered:
        ensure(registered.get('ShellInstallState',('',''))[0]=='pending' and (failed/remove).is_file(),
               'retained failed registration is cleanup-only')
    saved=menu/'saved-user-file'
    blocked.rename(saved)
    install('ProductC',ok)
    uninstall(ok)
    ensure(default('ProductC').get('InstallLocation',('',))[0] != str(failed),
           'removing success cannot elect a rejected install')
    ensure(saved.read_bytes()==b'user setting' and not any(snapshot(common)), 'failed copy has no public slot ownership')
    healthy=root/'healthy-during-cleanup'
    install('ProductC',healthy)
    before=snapshot(common)
    uninstall(failed)
    ensure(not regvals(pending_row) and saved.read_bytes()==b'user setting', 'failed install cleanup preserves user data')
    ensure(snapshot(common)==before and default('ProductC').get('InstallLocation',('',))[0]==str(healthy),
           'cleaning a pending root preserves the later successful copy and its links')
    uninstall(healthy)


def simultaneous():
    prods=['ProductA','ProductB']; folders=[root/'one',root/'two']
    for prod in prods:
        compile_setup(prod)
    jobs=[subprocess.Popen(subprocess.list2cmdline([str(setups[prod]),'/S'])+' /D='+str(folder),
                          env=environment) for prod, folder in zip(prods, folders)]
    codes=[job.wait(timeout=150) for job in jobs]
    ensure(sorted(codes)==[0,19], 'two overlapping installers serialize, one returns busy')
    winner,loser=codes.index(0),codes.index(19)
    prior=snapshot(common)
    ensure(points_to(common,folders[winner],[launch,launch,guide,remove]) and not default(prods[loser]),
           'only the winning process changed defaults and links')
    install(prods[loser],folders[loser])
    uninstall(folders[loser])
    ensure(snapshot(common)==prior, 'retry after concurrent install restores the winner exactly')


def user_settings():
    compile_setup('ProductA')
    compile_setup('ProductB')
    old,new=root/'old',root/'new'
    install('ProductA',old)
    ensure(not any(snapshot(four_links(name+'（新版）'))), 'fresh install has no unnecessary alias set')
    common[0].unlink()
    config_a=old/'settings.ini';config_a.write_bytes(b'A')
    with winreg.CreateKeyEx(winreg.HKEY_CURRENT_USER, state+'\\ProductB', 0,
                            winreg.KEY_SET_VALUE|winreg.KEY_WOW64_32KEY) as key:
        winreg.SetValueEx(key,'UserPreference',0,winreg.REG_SZ,'keep')
    install('ProductB',new)
    config_b=new/'customer-report.pdf';config_b.write_bytes(b'B')
    common[2].unlink()
    uninstall(new)
    ensure(not common[0].exists() and not common[2].exists(), 'prior absence and user removal survive ordinary uninstall')
    ensure(config_a.read_bytes()==b'A' and config_b.read_bytes()==b'B'
           and default('ProductB')['UserPreference'][0]=='keep', 'customer files and unrelated preferences survive')


if args.case == 'basic':
    basic()
elif args.case in ('old-first','new-first','occupied-protection'):
    mixed_1126(args.case)
elif args.case == 'legacy-chain':
    legacy_chain()
elif args.case in ('missing-launcher','missing-guide','missing-custom'):
    damaged_previous(guide if args.case=='missing-guide' else launch, args.case=='missing-custom')
elif args.case == 'failed-install':
    failed_candidate()
elif args.case == 'concurrent':
    simultaneous()
else:
    user_settings()

sandbox.verify_receipts()
output = {'hive': str(sandbox.hive), 'passed': True, 'case': args.case, 'checks': results, 'registry': scope, 'shell': str(programs),
          'desktop': str(desk), 'candidate': args.candidate_ref or 'worktree'}
(root/'result.json').write_text(json.dumps(output,indent=2,ensure_ascii=False),encoding='utf8')
print(json.dumps({'passed':True,'case':args.case,'checks':len(results)}))
