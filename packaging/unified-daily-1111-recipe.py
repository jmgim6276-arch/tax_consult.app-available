"""One-time pinned 0.4.6.1111 assembly; no mutation of the delivered parent."""
import concurrent.futures,hashlib,importlib.util,json,shutil,subprocess
from pathlib import Path,PurePosixPath
REPO=Path(__file__).resolve().parents[1]
BASE=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261110_unified_reference_01')
DEST=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261111_unified_daily_02')
OUT=Path('C:/Users/22865/Documents/paseo/artifacts/unified-daily-delivery-1111-02')
SOURCE='430eb49d3fdc9dd67932c6211c5489989d93fa1e'
TAG='checkpoint/20261111-unified-daily-source'
BASE_HASH='66c15cf0df141dd19b35601812c62a7950fe0b7d1354817b47e15c0a9a41d393'
EXE='632f8397eb97210cfa513c7c7aea9e92182ea16d842a783ef84086e9913d1357'
LAUNCHER='cc4bad3d53687add91b9e59824a887d1a5e4708e5943e796fd0b55c64159a7b2'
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
exe=REPO/'build/account-client-production/release/caishui-ui-shell.exe';launcher=REPO/'build/unified-daily-launcher-1111/Caishui.exe'
assert sha(exe)==EXE and sha(launcher)==LAUNCHER
spec=importlib.util.spec_from_file_location('helper',REPO/'scripts/package-unified-tester.py');helper=importlib.util.module_from_spec(spec);spec.loader.exec_module(helper)
assert helper.VERSION==helper.executable_version(exe)==helper.executable_version(launcher)=='0.4.6.1111'
OUT.mkdir(parents=True)
guide=OUT/'测试说明.txt'
guide.write_text('财税专家客户验收版 0.4.6.1111\n\n完整解压ZIP后运行根目录“财税专家.exe”，或使用同版本Setup.exe安装到新空目录。\n需要64位Windows、网络及已开通对应模块的普通客户账号，连接正式 https://scm.uf-tree.com；客户无需配置SMTP，不含管理员凭据。\n\n入口：票据处理 → 发放工资条。导入.xls/.xlsx，首行标题、一行一人，包含姓名和邮箱。\n显示列与附件列使用同一选择和顺序；隐藏姓名/邮箱不改变收件绑定。至少保留一个显示列。\n编辑工资月份、标题和正文；发件显示名可选。公司名称直接在标题/正文编辑。\n新增发送状态说明及“刷新状态”：刷新不会清空导入表、列选择或标题正文，不发送邮件。\n日常发送已由服务端开通；账号对应模块使用资格即发送资格，无需另开MailGrant。\n发送前请核对收件人、工资内容及确认窗口。真实点击发送会实际投递，示例邮箱不可使用。\n结果未知时不要自行重复发送；保留任务记录并联系管理员核查。\n当前服务端限每批1000人、附件1MiB/件、总100MiB；内容保留7天。策略可由服务端独立更新。\n\n本版保留已整合桌面、报告及工资条功能，新发票/OFD链暂未纳入，并非所有待合并分支。\n普通账号Check仍可能清空已导入工资表；本页“刷新状态”不会。不要单独复制program内EXE。\n安装/卸载及干净Windows尚未实测；云CI未执行成功，未声称所有业务/报告格式均已验收。\n保留旧版；反馈版本、步骤和脱敏截图，不发送工资明细、客户资料或密码。\n',encoding='utf-8-sig')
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
manifest=dict(parent,version='0.4.6.1111',sourceCommit=SOURCE,executableSourceCommit=SOURCE,sourceCheckpoint=TAG,
    baseManifestSha256=BASE_HASH,launcherSha256=LAUNCHER,serviceCommit='7461314',serviceIdentityScope='Backend owner reported fixed candidate; exact remote identity recorded separately',
    expectedFilesSha256=sha(OUT/'expected-files.json'),recipeSha256=sha(Path(__file__)),mailServiceReady=True,
    files=[{k:e[k] for k in ('path','bytes','sha256')} for e in sorted(expected,key=lambda e:e['path'])])
# Only full service identities belong in the package. Keep the known deployed source snapshot;
# later compatible server updates are recorded separately, never by rewriting a sealed manifest.
manifest['serviceCommit']='a7bba0c5feacf81c33a47c9ca554cf32dff5367f'
manifest['distributionScope']='User-authorized manual customer handoff; daily mail sending enabled server-side; installer execution and full UI end-to-end acceptance remain unverified'
manifest['serviceIdentityScope']='Daily-enabled production snapshot; owner deployment and independent normal-client read-only status verified 2026-11-11; server may change independently'
write(DEST/'manifest.json',manifest);check(DEST,expected,True);check(BASE,parent['files'],True)
receipt=dict(package=str(DEST),source=SOURCE,files=5792,manifest=sha(DEST/'manifest.json'),executable=EXE,launcher=LAUNCHER,recipeSha256=sha(Path(__file__)))
write(OUT/'assembly.json',receipt);print(json.dumps(receipt))
