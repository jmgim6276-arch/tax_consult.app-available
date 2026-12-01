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
         'failed-install', 'concurrent', 'settings', 'mixed-seven', 'mixed-seven-custom', 'classic-fallback', 'branded', 'branded-transition', 'branded-seven', 'branded-seven-custom')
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
if args.case.startswith('branded'):
    parts['使用说明.txt'] = b'customer guide'
if args.case in ('mixed-seven','mixed-seven-custom','branded-seven','branded-seven-custom'):
    probe = root/'health-fixture.cpp'
    probe.write_text('#include <cstring>\nint main(int n,char** a){return n==2 && '
                     'std::strcmp(a[1],"--launcher-health-check")==0 ? 0 : 91;}\n',encoding='ascii')
    binary = root/'fixture-health.exe'
    run([str(args.gxx.resolve()),'-s','-static',str(probe),'-o',str(binary)])
    parts[launch] = binary.read_bytes()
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
def compile_setup(prod, source=None, version_tag=version, channel='test', branded=False):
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
         *(['-DModernShellNames'] if branded else []),
         '-DDefaultInstallDir='+str(root/('default-'+prod)), '-DIncludeDir='+str(includes),
         '-DMaxInstallDirLength=240','-DInstallerOutput='+str(exe),str(base/'packaging/unified-tester.nsi')])
    setups[prod]=exe

def install(prod, folder, rc=0):
    run(subprocess.list2cmdline([str(setups[prod]),'/S'])+' /D='+str(folder),rc)

def uninstall(folder, rc=0):
    exe=folder/'卸载税参谋2.0.exe'
    if not exe.is_file():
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


RELEASE_1125 = '1b0f2e6aa94a64ef4b3e150f61ca8266bca58611'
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


def classic_fallback():
    """An installed frozen version remains the default if no safer predecessor is eligible."""
    old = sandbox.source(RELEASE_1125)
    compile_setup(legacy_product,old,'2.0.0.1125','stable')
    classic_exe = setups[legacy_product]
    compile_setup(legacy_product,version_tag='2.0.0.1134',channel='stable')
    bridge_exe = setups[legacy_product]
    for prefix,revision,tag in (('single',None,None),('both',RELEASE_1126,'2.0.0.1126'),
                                ('damaged',PRE_JOURNAL,'2.0.0.1130')):
        ancestor,classic,bridge = [root/(prefix+'-'+label) for label in ('ancestor','classic','bridge')]
        if revision:
            compile_setup(legacy_product,sandbox.source(revision),tag,'stable')
            install(legacy_product,ancestor)
        setups[legacy_product]=classic_exe
        install(legacy_product,classic)
        expected_default, expected_links = default(legacy_product), snapshot(common)
        setups[legacy_product]=bridge_exe
        install(legacy_product,bridge)
        if prefix=='damaged':
            (ancestor/launch).rename(ancestor/'saved-fixture-launcher')
        uninstall(bridge)
        ensure(default(legacy_product)==expected_default,prefix+' restores complete direct-classic typed default')
        ensure(snapshot(common)==expected_links,prefix+' restores direct-classic bytes in all four slots')
        if prefix=='damaged':
            (ancestor/'saved-fixture-launcher').rename(ancestor/launch)
        uninstall(classic)
        if revision:
            uninstall(ancestor)


def mixed_seven(custom=False):
    """Recorded November 30 order; every state is written even if the final assertion fails."""
    import hashlib
    import time
    # NSIS copies each native uninstaller to a temporary executable. Give independently
    # running matrices separate temp namespaces as well as separate hives and Shells.
    uninstall_temp = root/'native-tmp'
    uninstall_temp.mkdir()
    native_env = dict(environment,TEMP=str(uninstall_temp),TMP=str(uninstall_temp),TMPDIR=str(uninstall_temp))
    roots = {k: root/k for k in ('test-prev','test-start','stable-prev','stable-start',
                                 'A','B','C','old1125','full1125','old1126','full1126')}
    test33 = '13d910aad44d7d63073ac84a9c70ebfff7ca735c'
    stable30 = '5fc62e958b23e0ebe8a90a20a0170c294b5322f1'
    products = [legacy_product, current_product]
    built = {}
    def setup(product, sha, release):
        key = product,sha,release
        if key not in built:
            compile_setup(product, sandbox.source(sha) if sha else candidate, '2.0.0.'+release,
                          'stable' if product == legacy_product else 'test')
            built[key] = setups[product]
        return built[key]

    def put(label, prod, sha, ver, auto=False):
        executable = setup(prod,sha,ver)
        command = subprocess.list2cmdline([str(executable),'/S'] + (['/AUTOUPDATE'] if auto else []))
        run(command+' /D='+str(roots[label]))

    def rows():
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,arp,0,winreg.KEY_READ|winreg.KEY_WOW64_32KEY) as parent:
            count = winreg.QueryInfoKey(parent)[0]
            keys = [winreg.EnumKey(parent,i) for i in range(count)]
        return {k:regvals(arp+'\\'+k) for k in keys}
    def registration_digest(path):
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,path,0,winreg.KEY_READ|winreg.KEY_WOW64_32KEY) as h:
            children=[winreg.EnumKey(h,i) for i in range(winreg.QueryInfoKey(h)[0])]
        values={}
        for field,(data,kind) in regvals(path).items():
            values[field] = (kind, data.hex() if isinstance(data,bytes) else data)
        image={'values':values,'children':{n:registration_digest(path+'\\'+n) for n in children}}
        return hashlib.sha256(json.dumps(image,sort_keys=True,ensure_ascii=False).encode('utf8')).hexdigest()
    inspector = root/'inspect-four.ps1'
    inspector.write_text(
        "param([string]$paths)\n$s=New-Object -ComObject WScript.Shell\n"
        "$data=foreach($p in (Get-Content -Raw -Encoding UTF8 -LiteralPath $paths|ConvertFrom-Json)){"
        "if(Test-Path -LiteralPath $p){$l=$s.CreateShortcut($p);[pscustomobject]@{"
        "target=$l.TargetPath;workingDirectory=$l.WorkingDirectory;arguments=$l.Arguments;description=$l.Description;"
        "targetExists=(Test-Path -LiteralPath $l.TargetPath);workingDirectoryExists=(Test-Path -LiteralPath $l.WorkingDirectory)}}"
        "else{[pscustomobject]@{missing=$true}}};[Console]::OutputEncoding=[Text.UTF8Encoding]::new($false);"
        "[Console]::Write((ConvertTo-Json -InputObject @($data) -Compress))\n",encoding='utf-8-sig')
    input_file=root/'inspect-four.json'
    input_file.write_text(json.dumps([str(p) for p in common]),encoding='utf8')
    states = []
    def observe(label):
        images = snapshot(common)
        observed = json.loads(run(['powershell.exe','-NoProfile','-NonInteractive','-ExecutionPolicy',
                                   'RemoteSigned','-File',str(inspector),str(input_file)]).decode('utf8'))
        for entry, image in zip(observed,images):
            entry['rawSha256'] = hashlib.sha256(image).hexdigest() if image is not None else None
        state = dict(step=label,links=observed,default={p:default(p) for p in products},registrations=rows())
        state['registrationDigests']={k:registration_digest(arp+'\\'+k) for k in state['registrations']}
        states.append(state)
        (root/'mixed-seven-states.json').write_text(json.dumps(states,ensure_ascii=False,indent=2),encoding='utf8')
        return state

    put('test-prev',current_product,stable30,'1130')
    put('test-start',current_product,test33,'1133')
    put('stable-prev',legacy_product,RELEASE_1126,'1126')
    put('stable-start',legacy_product,stable30,'1130')
    if custom:
        # Registry values can exist with empty data or be altogether absent.
        # Preserve both forms and a non-ownership setting through the handoff.
        previous_key = next(k for k,v in rows().items() if v['InstallLocation'][0] == str(roots['stable-start']))
        for key in (arp+'\\'+previous_key,state+'\\'+legacy_product):
            with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key,0,winreg.KEY_SET_VALUE|winreg.KEY_WOW64_32KEY) as h:
                winreg.DeleteValue(h,'PreviousInstallLocation')
                winreg.SetValueEx(h,'PreviousVersion',0,winreg.REG_SZ,'')
        for prod in products:
            with winreg.OpenKey(winreg.HKEY_CURRENT_USER,state+'\\'+prod,0,winreg.KEY_SET_VALUE|winreg.KEY_WOW64_32KEY) as h:
                winreg.SetValueEx(h,'FixtureUserPreference',0,winreg.REG_MULTI_SZ,['customer','preference'])
    prior = observe('baseline')
    original = snapshot(common)
    ensure(all(original),'retained official history populated all four shell slots')
    for i,image in enumerate(original): (root/f'baseline-{i}.lnk').write_bytes(image)
    sequence = [('A',current_product,None,'1134'),('B',current_product,None,'1134'),
                ('C',current_product,None,'1134'),('old1125',legacy_product,RELEASE_1125,'1125'),
                ('full1125',legacy_product,None,'1134'),('old1126',legacy_product,RELEASE_1126,'1126'),
                ('full1126',legacy_product,None,'1134')]
    for label,prod,sha,ver in sequence:
        put(label,prod,sha,ver,label.startswith('full'))
        observe('install-'+label)
    custom_image = None
    if custom:
        user_target = root/'user-guide.txt'
        user_target.write_bytes(b'customer resource')
        link(common[2],user_target,'--user','customer changed this link')
        custom_image = common[2].read_bytes()
        observe('user-changed-guide')
    for label,_,_,_ in reversed(sequence):
        folder = roots[label]
        ensure(folder.parent == root and (folder/remove).is_file(), 'owned native uninstall '+label)
        if custom and label=='full1125':
            # A normal open Windows file handle permits reads but prevents atomic
            # replacement. Exercise a real, partially applied Shell handoff.
            with common[1].open('rb'):
                uninstall(folder,20)
                partial=observe('interrupted-'+label)
            ensure(partial['links'][0]['rawSha256'] == prior['links'][0]['rawSha256'] and
                   partial['links'][1]['rawSha256'] != prior['links'][1]['rawSha256'] and
                   partial['default'][legacy_product] == prior['default'][legacy_product],
                   'first attempt committed the default and desktop but retained the locked menu slot')
        command = subprocess.run([str(folder/remove),'/S'],cwd=folder,env=native_env,timeout=150)
        ensure(command.returncode == 0,f'native uninstaller {label}, exit {command.returncode}')
        deadline = time.monotonic()+150
        while any(v.get('InstallLocation',('',))[0] == str(folder) for v in rows().values()):
            if time.monotonic() > deadline:
                raise AssertionError('timed out waiting for native copy uninstaller '+label)
            time.sleep(.1)
        observe('uninstall-'+label)
    final = states[-1]
    checks = {
        'exactOriginalLinks':snapshot(common) == [original[0],original[1],custom_image or original[2],original[3]],
        'completeTypedDefaults':final['default'] == prior['default'],
        'originalRegisteredCopies':final['registrationDigests'] == prior['registrationDigests'],
        'workingDirectoryRestored':final['links'][0]['workingDirectory'] == prior['links'][0]['workingDirectory'],
        'allTargetsUsableAfterEachSuccessfulAction':all(all(e.get('targetExists') and
                 (e.get('workingDirectoryExists') or not e.get('workingDirectory')) for e in s['links'])
                 for s in states if not s['step'].startswith('interrupted-')),
        'customBytesUntouched':not custom or all(s['links'][2]['rawSha256'] == hashlib.sha256(custom_image).hexdigest()
                                for s in states[8:]),
    }
    if custom:
        pairs=final['default'][legacy_product]
        checks['absentPredecessorValueStillAbsent'] = 'PreviousInstallLocation' not in pairs
        checks['presentEmptyPredecessorStillPresent'] = pairs.get('PreviousVersion') == ('',winreg.REG_SZ)
        checks['unrelatedTypedUserPreferencesKept'] = all(
            final['default'][p].get('FixtureUserPreference') == (['customer','preference'],winreg.REG_MULTI_SZ) for p in products)
    sandbox.verify_receipts()
    by_step = {s['step']:s for s in states}
    for index,(label,product,_,_) in enumerate(sequence):
        at_install = by_step['install-'+label]
        installed = {v['InstallLocation'][0] for v in at_install['registrations'].values()}
        expected = {str(roots[n]) for n in ('stable-start','stable-prev','test-start','test-prev')}
        expected.update(str(roots[n]) for n,_,_,_ in sequence[:index+1])
        checks['install-'+label+'-complete-registration-set'] = expected == installed
        checks['install-'+label+'-current-default'] = at_install['default'][product]['InstallLocation'][0] == str(roots[label])
        previous = states[states.index(at_install)-1]['default']
        other = next(p for p in products if p!=product)
        values=at_install['default'][product]
        checks['install-'+label+'-both-defaults-and-previous'] = (
            values.get('PreviousInstallLocation') == previous[product]['InstallLocation'] and
            values.get('PreviousVersion') == previous[product]['DisplayVersion'] and
            at_install['default'][other] == previous[other])
        checks['install-'+label+'-four-target-paths'] = all(
            e.get('target') == str(roots[label]/n) for e,n in zip(at_install['links'],(launch,launch,guide,remove)))
        checks['install-'+label+'-four-working-directories'] = all(
            e.get('workingDirectory') == str(roots[label]) for e in at_install['links'])
    for index,(label,_,_,_) in enumerate(reversed(sequence)):
        at_remove = by_step['uninstall-'+label]
        keep = sequence[:len(sequence)-1-index]
        installed = {v['InstallLocation'][0] for v in at_remove['registrations'].values()}
        expected = {str(roots[n]) for n in ('stable-start','stable-prev','test-start','test-prev')}
        expected.update(str(roots[n]) for n,_,_,_ in keep)
        checks['remove-'+label+'-complete-registration-set'] = expected == installed
        reference = by_step['install-full1125'] if label in ('full1126','old1126') else prior
        checks['remove-'+label+'-exact-shell-and-working-directory'] = all(
            entry == (by_step['user-changed-guide']['links'][i] if custom and i==2 else reference['links'][i])
            for i,entry in enumerate(at_remove['links']))
        latest_test = next((n for n,p,_,_ in reversed(keep) if p==current_product),None)
        expect_test = by_step['install-'+latest_test] if latest_test else prior
        checks['remove-'+label+'-full-product-defaults'] = (
            at_remove['default'][legacy_product] == reference['default'][legacy_product] and
            at_remove['default'][current_product] == expect_test['default'][current_product])
    (root/'mixed-checks.json').write_text(json.dumps(checks,indent=2),encoding='utf8')
    for k,v in checks.items(): ensure(v,k)


def branded_shell():
    """Real modern NSIS and the frozen 1126 uninstaller operate on a file-backed test HKCU."""
    official_guide, official_remove = '使用说明.txt', '卸载税参谋2.0.exe'
    old = root/'1126'
    a, b = root/'new-1', root/'new-2'
    protected = desk/(name+'（新版）.lnk')
    compile_setup(legacy_product, sandbox.source(RELEASE_1126), '2.0.0.1126', 'stable')
    compile_setup(current_product, version_tag='2.0.0.1201', channel='stable', branded=True)

    def only(shortcut, owner, message):
        ensure([p for p in desk.glob('*.lnk')] == [shortcut] and target(shortcut) == owner/launch, message)

    install(current_product, a)
    only(common[0], a, 'first install creates one standard brand entry')
    ensure(target(menu/'使用说明.lnk') == a/official_guide and target(menu/'卸载税参谋2.0.lnk') == a/official_remove,
           'customer menu opens the actual guide and named uninstaller')
    row = regvals(arp+'\\\\'+current_product+'-2.0.0.1201')
    ensure(row['DisplayIcon'] == ('"'+str(a/launch)+'",0',winreg.REG_SZ)
           and row['UninstallString'] == ('"'+str(a/official_remove)+'"',winreg.REG_SZ),
           'ARP icon and uninstaller point to this install')
    uninstall(a)
    ensure(not list(desk.glob('*.lnk')), 'last clean copy removes only its entry')

    for first in ('new','old','middle'):
        old, a, b = (root/(first+'-'+part) for part in ('1126', 'a', 'b'))
        install(legacy_product,old)
        baseline = snapshot(common)
        install(current_product,a)
        only(protected,a,'old+new exposes one protected entry: '+first)
        ensure(not any(snapshot(common[2:])), 'proven legacy menu captions retire while current is installed')
        install(current_product,b)
        only(protected,b,'same-version copies share the protected desktop: '+first)
        if first == 'old':
            uninstall(old)
            only(protected,b,'old-first uninstallation leaves the current launcher usable')
            uninstall(b)
            only(protected,a,'uninstalling second current copy restores first')
            uninstall(a)
        elif first == 'middle':
            uninstall(a)
            only(protected,b,'removing intermediate modern owner leaves latest visible')
            uninstall(b)
            ensure(snapshot(common)==baseline,'last modern removal restores four exact old entries after middle removal')
            uninstall(old)
        else:
            uninstall(b)
            only(protected,a,'new-first restores remaining protected owner without recreating duplicate')
            uninstall(a)
            ensure(snapshot(common)==baseline,'old four entries return with their exact byte identities')
            uninstall(old)
        ensure(not list(desk.glob('*.lnk')), 'cycle ends without product desktop links: '+first)

    old, a = root/'custom-old', root/'custom-new'
    install(legacy_product,old)
    link(common[0],old/launch,'--user','customer customization')
    edited = common[0].read_bytes()
    install(current_product,a)
    ensure(common[0].read_bytes()==edited and target(protected)==a/launch,'custom old desktop is preserved alongside the protected current entry')
    uninstall(a)
    ensure(common[0].read_bytes()==edited and not protected.exists(),'modern uninstall preserves customization')
    uninstall(old)

def branded_transition():
    # A deployed 1134 used both desktop slots when an earlier classic was installed.
    frozen = '99ef843b9f3cbf8e770d8e5c0de2385936e607e1'
    compile_setup(legacy_product, sandbox.source(RELEASE_1126), '2.0.0.1126', 'stable')
    compile_setup(current_product, sandbox.source(frozen), '2.0.0.1134', 'test')
    earlier = setups[current_product]
    compile_setup(current_product, version_tag='2.0.0.1201', channel='test', branded=True)
    current = setups[current_product]
    protected = desk/(name+'（新版）.lnk')
    for order in ('current-first','classic-first'):
        classic, dual, new = [root/(order+'-'+x) for x in ('1126','1134','1201')]
        install(legacy_product,classic)
        classic_links=snapshot(common)
        setups[current_product]=earlier
        install(current_product,dual)
        ensure(points_to([common[0],protected],dual,[launch,launch]), 'frozen 1134 really wrote two desktop links')
        both=snapshot([common[0],protected])
        setups[current_product]=current
        install(current_product,new)
        ensure(not common[0].exists() and list(desk.glob('*.lnk'))==[protected] and target(protected)==new/launch,
               'new installation collapses both proven 1134 desktop slots into one')
        if order=='current-first':
            uninstall(new)
            ensure(snapshot([common[0],protected])==both,'removing new copy restores exactly the original 1134 pair')
            uninstall(dual)
            ensure(snapshot(common)==classic_links,'removing 1134 restores its four original classic entries')
            uninstall(classic)
        else:
            uninstall(classic)
            uninstall(dual)
            ensure(not common[0].exists() and protected.is_file() and target(protected)==new/launch,
                   'removing classic and dual copies leaves current protected launcher')
            uninstall(new)
        ensure(not list(desk.glob('*.lnk')), 'last uninstaller leaves no product desktop entries: '+order)

def branded_seven(custom):
    """Cross-channel legacy installs can republish either obsolete menu name between modern copies."""
    import hashlib
    builds, observations = {}, []
    stable30 = '5fc62e958b23e0ebe8a90a20a0170c294b5322f1'
    test33 = '13d910aad44d7d63073ac84a9c70ebfff7ca735c'
    retained = [('test-prev',current_product,stable30,'1130'), ('test-start',current_product,test33,'1133'),
                ('stable-prev',legacy_product,RELEASE_1126,'1126'), ('stable-start',legacy_product,stable30,'1130')]
    added = [('A',current_product,None,'1201'), ('B',current_product,None,'1201'), ('C',current_product,None,'1201'),
             ('old1125',legacy_product,RELEASE_1125,'1125'), ('full1125',legacy_product,None,'1201'),
             ('old1126',legacy_product,RELEASE_1126,'1126'), ('full1126',legacy_product,None,'1201')]

    def put(label, product, revision, number):
        identity = (product, revision, number)
        if identity not in builds:
            compile_setup(product, sandbox.source(revision) if revision else candidate, '2.0.0.'+number,
                          'stable' if product == legacy_product else 'test', branded=revision is None)
            builds[identity] = setups[product]
        args = [str(builds[identity]), '/S'] + (['/AUTOUPDATE'] if label.startswith('full') else [])
        run(subprocess.list2cmdline(args)+' /D='+str(root/label))

    def observe(label):
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,arp,0,winreg.KEY_READ|winreg.KEY_WOW64_32KEY) as h:
            keys = [winreg.EnumKey(h,i) for i in range(winreg.QueryInfoKey(h)[0])]
        record = {'step':label,
                  'entries':{str(p.relative_to(root)):hashlib.sha256(p.read_bytes()).hexdigest()
                             for folder in (desk, programs) for p in folder.rglob('*.lnk')},
                  'defaults':{p:default(p) for p in (current_product, legacy_product)},
                  'copies':{key:regvals(arp+'\\\\'+key)['InstallLocation'][0] for key in keys}}
        observations.append(record)
        (root/'branded-seven-steps.json').write_text(json.dumps(observations,ensure_ascii=False,indent=2),encoding='utf8')
        return record

    for item in retained:
        put(*item)
    baseline = observe('baseline')
    for label,product,revision,number in added:
        put(label,product,revision,number)
        row = observe('install-'+label)
        ensure(row['defaults'][product]['InstallLocation'][0]==str(root/label), 'active product default '+label)
        if revision is None:
            owned = list(desk.glob('*.lnk'))
            ensure(len(owned)==1 and target(owned[0])==root/label/launch, 'one protected current desktop '+label)
    expected = dict(baseline['entries'])
    if custom:
        owned = menu/'使用说明.lnk'
        document = root/'customer-guide.txt'
        document.write_bytes(b'customer')
        link(owned,document,'--user','my guide')
        expected[str(owned.relative_to(root))] = hashlib.sha256(owned.read_bytes()).hexdigest()
        observe('customer-edited-guide')
    for label,_,_,_ in reversed(added):
        uninstall(root/label)
        row = observe('uninstall-'+label)
        ensure(str(root/label) not in row['copies'].values(), 'removed registered copy '+label)
        if custom:
            key = str(owned.relative_to(root))
            ensure(row['entries'].get(key)==expected[key], 'customer guide survives '+label)
    ensure(row['defaults']==baseline['defaults'], 'both product defaults and typed predecessors restored')
    ensure(row['copies']==baseline['copies'], 'four retained registrations restored')
    ensure(row['entries']==expected, 'all shared, protected and private links returned with exact owned bytes')

if args.case in ('branded-seven','branded-seven-custom'):
    branded_seven(args.case=='branded-seven-custom')
elif args.case == 'branded-transition':
    branded_transition()
elif args.case == 'branded':
    branded_shell()
elif args.case in ('mixed-seven','mixed-seven-custom'):
    mixed_seven(args.case=='mixed-seven-custom')
elif args.case=='classic-fallback':
    classic_fallback()
elif args.case == 'basic':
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
