"""Pinned one-time unified test assembly; preserves all existing packages."""
import concurrent.futures, hashlib, importlib.util, json, shutil, subprocess
from pathlib import Path, PurePosixPath

REPO=Path(__file__).resolve().parents[1]
BASE=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_window_assets_01')
DEPS=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_payslip_local_02')
SAMPLE=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_payslip_v2_candidate_02')
OUT=Path('C:/Users/22865/Documents/paseo/artifacts/unified-delivery-1110')
DEST=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_unified_test_01')
SOURCE='d77f2a893cc3be9cf738193d44806ab34943737c'
TAG='checkpoint/20261110-unified-test-version'
EXE='160bafd5f7f828b7c7f453c3e1fa49a2f8362dd1211f04c17ec9fb25b0ce8df8'
LAUNCHER='cc5cba55c53335caed41bdbec3652f489dff6cdadc0171b00c73e80cd56ee4e8'
BASE_HASH='446c30aca98a6c780928eaa53262076cda6e8e06e3480cee4294943cf8d277d9'
DEPS_HASH='7e1c3a77f7430ca1bacd5fe7b9c1330795e4973f606231ecf7bf22e1721c832d'
SAMPLE_HASH='a9644e273688d73999bb0f59a28fee07b635fd254bc1e19d19ff3aad9b534e19'
def sha(p):
    with Path(p).open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def new(p,obj):
    with p.open('x',encoding='utf8') as f:json.dump(obj,f,ensure_ascii=False,indent=2)
def inside(root,name):
    assert name and '\\' not in name and ':' not in name and not PurePosixPath(name).is_absolute()
    assert '..' not in PurePosixPath(name).parts
    p=(root/name).resolve();p.relative_to(root.resolve());return p
def check(root,entries):
    assert len(entries)==len({e['path'].casefold() for e in entries})
    def one(e):
        p=inside(root,e['path']);assert p.is_file() and p.stat().st_size==e['bytes'] and sha(p)==e['sha256'],e['path']
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:list(pool.map(one,entries))
def manifest(root,expected):
    assert sha(root/'manifest.json')==expected
    return json.loads((root/'manifest.json').read_text(encoding='utf-8-sig'))

assert not OUT.exists() and not DEST.exists()
assert subprocess.check_output(['git','rev-parse',TAG+'^{commit}'],cwd=REPO,text=True).strip()==SOURCE
assert not subprocess.check_output(['git','diff','--name-only',SOURCE,'--','app','packaging/desktop-launcher.cpp'],cwd=REPO,text=True).strip()
base=manifest(BASE,BASE_HASH);deps=manifest(DEPS,DEPS_HASH);sample=manifest(SAMPLE,SAMPLE_HASH)
selected=[e for e in deps['files'] if e['path'].startswith('program/payslip-deps/')]
samples=[e for e in sample['files'] if e['path']=='匿名测试资料/工资条.xlsx']
assert len(base['files'])==5570 and len(selected)==221 and len(samples)==1
check(BASE,base['files']);check(DEPS,selected);check(SAMPLE,samples)
exe=REPO/'build/account-client-production/release/caishui-ui-shell.exe'
launcher=REPO/'build/unified-launcher-1110/Caishui.exe'
assert sha(exe)==EXE and sha(launcher)==LAUNCHER
spec=importlib.util.spec_from_file_location('packager',REPO/'scripts/package-unified-tester.py')
helper=importlib.util.module_from_spec(spec);spec.loader.exec_module(helper)
assert helper.VERSION==helper.executable_version(exe)==helper.executable_version(launcher)=='0.4.4.1110'
OUT.mkdir(parents=True)
guide=OUT/'测试说明.txt'
guide.write_text('''财税专家统一测试版 0.4.4.1110

使用方式：解压完整ZIP后双击“财税专家.exe”，或运行同版本Setup.exe安装到新的空目录。
需要64位Windows和网络；使用发行方提供的普通客户账号登录正式服务 https://scm.uf-tree.com。
测试者无需安装Python或Qt，无需填写SMTP、授权码或后台管理员账号。

本版包含：桌面显示优化、报告中心上传/核对/下拉选择优化、工资条导入/字段选择/逐人预览/本地导出。
工资条入口：票据处理 → 发放工资条。匿名测试资料/工资条.xlsx为两人示例，邮箱是示例地址，不可用于实际投递。
报告中心可使用包内匿名财报和进销项资料测试。报告输出需要的Office/浏览器环境差异请记录反馈。

邮件发送尚未启用：正式后台模块已部署，但发行方配置、权限、调度与受控实际投递验证尚待完成。
请先测工资条导入、预览和导出；不要把按钮不可发送当作已验证真实投递。客户无需自行配置邮箱。
普通账号Check更新可能使已导入工资表失效，需重新导入；该限制尚未修复。
票据沿用旧统一版本；本轮未加入待选的新票据/OFD链。

本包供测试，不是全功能正式发布。云端检查未记为通过，部分独立审查仍有既有缺口；未完成另一台干净Windows及本版本实际安装/卸载验证。
请保留完整目录，不要单独复制program内主EXE。旧版本无需删除，安装请使用新空目录。
反馈请附版本号、操作步骤和脱敏截图；不要发送工资明细、客户资料或任何密码/授权码。
''',encoding='utf-8-sig')
replacements={'program/caishui-ui-shell.exe':exe,'财税专家.exe':launcher,'测试说明.txt':guide}
entries=[]
for e in base['files']:
    p=replacements.get(e['path'],inside(BASE,e['path']))
    entries.append(dict(path=e['path'],bytes=p.stat().st_size,sha256=sha(p),source=str(p)))
for root,files in [(DEPS,selected),(SAMPLE,samples)]:
    entries.extend(dict(e,source=str(inside(root,e['path']))) for e in files)
assert len(entries)==5792 and len({e['path'].casefold() for e in entries})==5792
new(OUT/'expected-files.json',{'sourceCommit':SOURCE,'files':entries})
expected_hash=sha(OUT/'expected-files.json')
DEST.mkdir()
for e in entries:
    p=Path(e['source']);assert sha(p)==e['sha256'] and p.stat().st_size==e['bytes']
    target=inside(DEST,e['path']);target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(p,target)
check(DEST,entries)
actual={p.relative_to(DEST).as_posix() for p in DEST.rglob('*') if p.is_file()}
assert actual=={e['path'] for e in entries}
assert not any(Path(p).suffix.lower() in ('.sqlite3','.dpapi','.pem','.key') or Path(p).name in ('.env','service.private.json','synthetic.private.json') for p in actual)
payload=dict(schemaVersion=1,version='0.4.4.1110',channel='test',sourceCommit=SOURCE,executableSourceCommit=SOURCE,sourceCheckpoint=TAG,
    serviceCommit='43ad48661b897c051b9962824b4863c6a67e8eae',accountOrigin='https://scm.uf-tree.com',internalOnly=False,
    distributionScope='User-authorized external testing; mail delivery disabled and not validated',baseManifestSha256=BASE_HASH,
    launcherSha256=LAUNCHER,updateMode='notify and user installs; feed not configured',
    build='Qt5.9 MinGW5.3 i686 Release-O2 business_engine account_client; no local rehearsal or float-store',
    dependenciesParentManifestSha256=DEPS_HASH,expectedFilesSha256=expected_hash,recipeSha256=sha(Path(__file__)),mailServiceReady=False,
    files=[{k:e[k] for k in ('path','bytes','sha256')} for e in sorted(entries,key=lambda e:e['path'])])
new(DEST/'manifest.json',payload)
receipt=dict(package=str(DEST),source=SOURCE,files=len(entries),manifest=sha(DEST/'manifest.json'),executable=EXE,launcher=LAUNCHER,
    expectedFilesSha256=expected_hash,recipeSha256=sha(Path(__file__)),runtimeVerificationPending=True)
new(OUT/'assembly.json',receipt)
check(BASE,base['files']);check(DEPS,selected)
print(json.dumps(receipt))
