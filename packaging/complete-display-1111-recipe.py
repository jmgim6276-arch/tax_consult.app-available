"""One-time pinned 0.4.7.1111 assembly; no mutation of the delivered parent."""
import concurrent.futures,hashlib,importlib.util,json,shutil,subprocess
from pathlib import Path,PurePosixPath
REPO=Path(__file__).resolve().parents[1]
BASE=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261111_unified_daily_02')
DEST=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261111_complete_display_01')
OUT=Path('C:/Users/22865/Documents/paseo/artifacts/complete-display-delivery-1111-01')
SOURCE='7f2d94f8c2ed3497b58a71f517a51d0a53abc287'
TAG='checkpoint/20261111-complete-display-source'
BASE_HASH='434c1d353a4e7d5f5abea6400e4907f2e24a7af4bf087169ca13c439d42ccbc7'
EXE='411137f98fd13a7d9ae5f7068b895ac19a8c0efb2befd514b893029579241358'
LAUNCHER='8c9deedf5cbbcde6f0eabd30bb33d33d781b5465d3b7c2515f1fd93a675e3747'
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
exe=REPO/'build/account-client-production/release/caishui-ui-shell.exe';launcher=REPO/'build/complete-display-launcher-1111/Caishui.exe'
assert sha(exe)==EXE and sha(launcher)==LAUNCHER
spec=importlib.util.spec_from_file_location('helper',REPO/'scripts/package-unified-tester.py');helper=importlib.util.module_from_spec(spec);spec.loader.exec_module(helper)
assert helper.VERSION==helper.executable_version(exe)==helper.executable_version(launcher)=='0.4.7.1111'
OUT.mkdir(parents=True)
guide=OUT/'测试说明.txt'
guide.write_text('财税专家客户验收版 0.4.7.1111\n\n完整解压ZIP后运行根目录“财税专家.exe”，或使用同版本Setup.exe安装到新空目录。\n需要64位Windows、网络及已开通对应模块的普通客户账号，连接正式 https://scm.uf-tree.com；客户无需配置SMTP，不含管理员凭据。\n\n入口：票据处理 → 发放工资条。导入.xls/.xlsx，首行标题、一行一人，包含姓名和邮箱。\n显示列与附件列使用同一选择和顺序；隐藏姓名/邮箱不改变收件绑定。至少保留一个显示列。\n编辑工资月份、标题和正文；发件显示名可选。公司名称直接在标题/正文编辑。\n新增发送状态说明及“刷新状态”：刷新不会清空导入表、列选择或标题正文，不发送邮件。\n日常发送已由服务端开通；账号对应模块使用资格即发送资格，无需另开MailGrant。\n发送前请核对收件人、工资内容及确认窗口。真实点击发送会实际投递，示例邮箱不可使用。\n结果未知时不要自行重复发送；保留任务记录并联系管理员核查。\n当前服务端限每批1000人、附件1MiB/件、总100MiB；内容保留7天。策略可由服务端独立更新。\n\n本版包含已验收整合的桌面、报告、工资条及新版发票/OFD功能。界面自动跟随系统缩放；最大化时字体、图标及支持的控件适度放大，恢复窗口后还原，无需手动选择缩放。150%与300%模拟检查已通过，真实4K电脑对应系统缩放及真实输入法仍待试用；显示诊断警告出现时请保留脱敏诊断并反馈。\n普通账号Check仍可能清空已导入工资表；本页“刷新状态”不会。不要单独复制program内EXE。\n安装/卸载及干净Windows尚未实测；云CI未执行成功，未声称所有业务/报告格式均已验收。\n保留旧版；反馈版本、步骤和脱敏截图，不发送工资明细、客户资料或密码。\n',encoding='utf-8-sig')
replacements={'program/caishui-ui-shell.exe':exe,'财税专家.exe':launcher,'测试说明.txt':guide}
donor=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261106_invoice_portrait_wrap_02')
components=Path('C:/Users/22865/Documents/paseo/artifacts/invoice-batch-finish-20261104/components-manifest-v2.json')
assert sha(donor/'manifest.json')=='87c0f0c3e7ed841e12b3ed5d70bf76085a72980327be7640ddeb5a8a104d4b76'
assert sha(components)=='23ad5176ec1b93b3f64a58e7c82e5ef977e64d036e491bd0269d694d38b56293'
extra=json.loads(components.read_text(encoding='utf8'))['files'];assert len(extra)==607
worker=REPO/'build/worker/release/invoice-processing-pdf-worker.exe'
assert sha(worker)=='b14f6c344e0edd47e60cdaa4d4a30ec41b1f70d9acb5dce1ce27a2d0336f5cc3'
replacements['program/invoice-processing-pdf-worker.exe']=worker
expected=[]
for e in parent['files']:
    p=replacements.get(e['path'],inside(BASE,e['path']))
    expected.append(dict(path=e['path'],bytes=p.stat().st_size,sha256=sha(p),source=str(p)))
for e in extra:
    assert e['path'].startswith(('invoicebatch-deps/','invoicebatch-ofd/'))
    name='program/'+e['path'];p=inside(donor,name)
    assert not any(x['path'].casefold()==name.casefold() for x in expected)
    assert p.stat().st_size==e['bytes'] and sha(p)==e['sha256']
    expected.append(dict(path=name,bytes=e['bytes'],sha256=e['sha256'],source=str(p)))
assert len(expected)==6399
write(OUT/'expected-files.json' ,{'source':SOURCE,'files':expected})
DEST.mkdir()
for e in expected:
    src=Path(e['source']);assert sha(src)==e['sha256'];target=inside(DEST,e['path']);target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,target)
check(DEST,expected)
manifest=dict(parent,version='0.4.7.1111',sourceCommit=SOURCE,executableSourceCommit=SOURCE,sourceCheckpoint=TAG,
    baseManifestSha256=BASE_HASH,launcherSha256=LAUNCHER,serviceCommit='7461314',serviceIdentityScope='Backend owner reported fixed candidate; exact remote identity recorded separately',
    expectedFilesSha256=sha(OUT/'expected-files.json'),recipeSha256=sha(Path(__file__)),mailServiceReady=True,
    files=[{k:e[k] for k in ('path','bytes','sha256')} for e in sorted(expected,key=lambda e:e['path'])])
# Only full service identities belong in the package. Keep the known deployed source snapshot;
# later compatible server updates are recorded separately, never by rewriting a sealed manifest.
manifest['serviceCommit']='a7bba0c5feacf81c33a47c9ca554cf32dff5367f'
manifest['distributionScope']='User-authorized manual customer handoff; daily mail sending enabled server-side; installer execution and full UI end-to-end acceptance remain unverified'
manifest['serviceIdentityScope']='Daily-enabled production snapshot; owner deployment and independent normal-client read-only status verified 2026-11-11; server may change independently'
manifest['invoiceComponentsSha256']=sha(components);manifest['invoiceDonorManifestSha256']=sha(donor/'manifest.json');manifest['invoiceWorkerSha256']=sha(worker)
write(DEST/'manifest.json',manifest);check(DEST,expected,True);check(BASE,parent['files'],True)
receipt=dict(package=str(DEST),source=SOURCE,files=6399,manifest=sha(DEST/'manifest.json'),executable=EXE,launcher=LAUNCHER,recipeSha256=sha(Path(__file__)))
write(OUT/'assembly.json',receipt);print(json.dumps(receipt))
