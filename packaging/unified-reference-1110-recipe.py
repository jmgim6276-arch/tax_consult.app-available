"""One-time pinned 0.4.5.1110 assembly; no mutation of the delivered parent."""
import concurrent.futures,hashlib,importlib.util,json,shutil,subprocess
from pathlib import Path,PurePosixPath
REPO=Path(__file__).resolve().parents[1]
BASE=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_unified_test_02')
DEST=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_unified_reference_01')
OUT=Path('C:/Users/22865/Documents/paseo/artifacts/unified-reference-delivery-1110')
SOURCE='34712edb6584168c0580f47d9e1a4daa96df7d31'
TAG='checkpoint/20261110-unified-payslip-reference-source'
BASE_HASH='6ad8582e8d837ccac5fb5862b694ec149a6b19a460bf88482a7e9eb116ddde0d'
EXE='2e4e930ef5ea8615ff061914ca114fc60aaa901aa92296cd1cd93b810dcbcbf7'
LAUNCHER='354c9b1f455f19967409f962e3ec133df40ca502baaa8850687496a35e39ed32'
def sha(p):
    with Path(p).open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def write(p,v):
    with p.open('x',encoding='utf8') as f:json.dump(v,f,ensure_ascii=False,indent=2)
def inside(root,name):
    assert name and ':' not in name and '\\' not in name and not PurePosixPath(name).is_absolute() and '..' not in PurePosixPath(name).parts
    p=(root/name).resolve();p.relative_to(root.resolve());return p
def check(root,items,manifest=False):
    names={e['path'] for e in items};assert len(names)==len(items)==len({n.casefold() for n in names})
    def one(e):
        p=inside(root,e['path']);assert p.stat().st_size==e['bytes'] and sha(p)==e['sha256'],e['path']
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:list(pool.map(one,items))
    assert {p.relative_to(root).as_posix() for p in root.rglob('*') if p.is_file()}==names|({'manifest.json'} if manifest else set())
assert not DEST.exists() and not OUT.exists()
assert sha(BASE/'manifest.json')==BASE_HASH
parent=json.loads((BASE/'manifest.json').read_text(encoding='utf8'));assert len(parent['files'])==5792
check(BASE,parent['files'],True)
assert subprocess.check_output(['git','rev-parse',TAG+'^{commit}'],cwd=REPO,text=True).strip()==SOURCE
assert not subprocess.check_output(['git','diff','--name-only',SOURCE,'--','app','packaging/desktop-launcher.cpp'],cwd=REPO,text=True).strip()
exe=REPO/'build/account-client-production/release/caishui-ui-shell.exe';launcher=REPO/'build/unified-reference-launcher-1110/Caishui.exe'
assert sha(exe)==EXE and sha(launcher)==LAUNCHER
spec=importlib.util.spec_from_file_location('helper',REPO/'scripts/package-unified-tester.py');helper=importlib.util.module_from_spec(spec);spec.loader.exec_module(helper)
assert helper.VERSION==helper.executable_version(exe)==helper.executable_version(launcher)=='0.4.5.1110'
OUT.mkdir(parents=True)
guide=OUT/'测试说明.txt'
guide.write_text('''财税专家统一测试版 0.4.5.1110

完整解压ZIP后运行根目录“财税专家.exe”，或使用同版本Setup.exe安装到新空目录。
需要64位Windows、网络及普通客户账号，连接正式 https://scm.uf-tree.com；客户不用填写SMTP或管理员配置。

本次主要更新工资条页面，按已确认参考图精简；其他模块沿用0.4.4.1110。
入口：票据处理 → 发放工资条。导入原XLS/XLSX，显示列与邮件附件列使用同一选择和顺序。
填写工资月份、标题与正文；公司名称直接在标题/正文编辑。发件显示名在设置弹窗中可选，留空使用系统发件邮箱。
完全空白Sheet不阻断有效工资表。姓名和邮箱即使不显示，仍用于逐人收件绑定；至少选一个显示/附件列。
独立预览、导出和恢复等额外主页面按钮已按要求移除，发送前仍有逐人确认及任务状态保护。

包内匿名工资示例仅用于界面测试，示例邮箱不可用于真实投递。真实测试仅限另行核定的账号、收件人和轮次；不可自行补发未知结果。
服务器常态发送权限和调度仍受控；已有邮箱连接验证不等于所有客户均可发送。普通Check可能清空已导入工资表，需重新导入。
新票据/OFD链仍未纳入；报告、桌面等沿旧统一候选保留。不要单独复制program内EXE。

本版本为测试交付，安装/卸载与干净Windows尚未实测；CI没有通过结论，独立业务Spec和部分视觉角色限制仍披露。
请保留旧版本；反馈版本、操作步骤和脱敏截图，不发送工资明细、客户资料或密码/授权码。
''',encoding='utf-8-sig')
replacements={'program/caishui-ui-shell.exe':exe,'财税专家.exe':launcher,'测试说明.txt':guide}
expected=[]
for e in parent['files']:
    p=replacements.get(e['path'],inside(BASE,e['path']))
    expected.append(dict(path=e['path'],bytes=p.stat().st_size,sha256=sha(p),source=str(p)))
write(OUT/'expected-files.json',{'source':SOURCE,'files':expected})
DEST.mkdir()
for e in expected:
    src=Path(e['source']);assert sha(src)==e['sha256'];target=inside(DEST,e['path']);target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,target)
check(DEST,expected)
manifest=dict(parent,version='0.4.5.1110',sourceCommit=SOURCE,executableSourceCommit=SOURCE,sourceCheckpoint=TAG,
    baseManifestSha256=BASE_HASH,launcherSha256=LAUNCHER,serviceCommit='7461314',serviceIdentityScope='Backend owner reported fixed candidate; exact remote identity recorded separately',
    expectedFilesSha256=sha(OUT/'expected-files.json'),recipeSha256=sha(Path(__file__)),mailServiceReady=False,
    files=[{k:e[k] for k in ('path','bytes','sha256')} for e in sorted(expected,key=lambda e:e['path'])])
# Only full service identities belong in the package. Keep the known deployed source snapshot;
# later compatible server updates are recorded separately, never by rewriting a sealed manifest.
manifest['serviceCommit']='15ba0efdd19a149fbe5becd879bba70521ae5483'
manifest['serviceIdentityScope']='Previously verified production snapshot; server subsequently updated independently'
write(DEST/'manifest.json',manifest);check(DEST,expected,True);check(BASE,parent['files'],True)
receipt=dict(package=str(DEST),source=SOURCE,files=5792,manifest=sha(DEST/'manifest.json'),executable=EXE,launcher=LAUNCHER,recipeSha256=sha(Path(__file__)))
write(OUT/'assembly.json',receipt);print(json.dumps(receipt))
