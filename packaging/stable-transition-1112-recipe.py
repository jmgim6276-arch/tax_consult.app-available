"""Pinned stable transition; never modify the accepted parent package."""
import concurrent.futures,hashlib,importlib.util,json,shutil,subprocess
from pathlib import Path,PurePosixPath
REPO=Path(__file__).resolve().parents[1]
BASE=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261111_complete_display_01')
DEST=Path('C:/Users/22865/Documents/CaishuiDev/packages/Caishui_20261112_stable_transition_01')
OUT=Path('C:/Users/22865/Documents/paseo/artifacts/stable-transition-delivery-1112-01')
LIVE=Path('C:/Users/22865/Documents/paseo/artifacts/stable-transition-live-1112')
SOURCE='133ce194645c2f6ecfda2b5c85c5433d593bc432'
TAG='checkpoint/20261112-stable-transition-source'
BASE_HASH='cdcb7f3089ec72623e6960a166f948f83345ae85cf68d22f591ac5b2a1075c25'
EXE='128b84cb6a6faa7b79f27b98b4b1834db1a7b3c8b2a8f9167bd5b2b330beaf08'
LAUNCHER='e3b75ec66e3003ad0cdb127e8667bb6d8e6da55444d32ca0ef5412caba1e53a9'
SERVICE='67de7e3b871228a5521d7bda3c9776248d46d253'
FEED='https://scm.uf-tree.com/api/v2/updates/stable/latest.json'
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
parent=json.loads((BASE/'manifest.json').read_text(encoding='utf8'));assert len(parent['files'])==6399
check(BASE,parent['files'],True)
assert subprocess.check_output(['git','rev-parse',TAG+'^{commit}'],cwd=REPO,text=True).strip()==SOURCE
assert not subprocess.check_output(['git','diff','--name-only',SOURCE,'--','app','packaging/desktop-launcher.cpp'],cwd=REPO,text=True).strip()
exe=REPO/'build/account-client-production/release/caishui-ui-shell.exe';launcher=REPO/'build/stable-transition-launcher-1112/Caishui.exe'
assert sha(exe)==EXE and sha(launcher)==LAUNCHER
spec=importlib.util.spec_from_file_location('helper',REPO/'scripts/package-unified-tester.py');helper=importlib.util.module_from_spec(spec);spec.loader.exec_module(helper)
assert helper.VERSION==helper.executable_version(exe)==helper.executable_version(launcher)=='0.4.8.1112' and helper.CHANNEL=='stable'
# Require independent live Windows transport and actual UpdateClient observations.
transport=json.loads((LIVE/'stable-transport.json').read_text(encoding='utf8'))
ui=json.loads((LIVE/'client-status-verified.json').read_text(encoding='utf8'))
assert transport['passed'] and transport['status']==204 and transport['channel']=='stable'
assert ui['passed'] and ui['version']=='0.4.8.1112' and ui['channel']=='stable'
https=json.loads((LIVE/'https.json').read_text(encoding='utf8'))
assert https['passed'] and https['stableFeed']==FEED
OUT.mkdir(parents=True)
config=OUT/'desktop-update.json'
write(config,dict(schemaVersion=1,product='caishui-expert',channel='stable',feedUrl=FEED))
guide=OUT/'测试说明.txt'
guide.write_text('财税专家 0.4.8.1112 — 更新服务过渡版\n\n首次请手动安装本版本，或完整解压ZIP后运行根目录“财税专家.exe”。不要单独复制program内EXE。请退出旧版并选新的空目录，保留旧版及自行保存的报告。\n本版保留报告、工资条、新版发票/OFD和自动显示适配，新增正式更新渠道。\n\n软件启动后会检查更新，也可点击底部“检查更新”。没有发布时显示“此渠道暂无已发布版本”，不代表连接失败。有新版时点击“下载新版”查看说明，再点“前往下载”，由浏览器下载，退出软件后安装。不会静默安装或在工作中替换程序。\n管理员在后台上传安装包和说明保存草稿，再核对并确认发布到正式渠道；上传草稿不会通知用户。撤回后停止推荐并拒绝新下载，已经下载的文件无法远程收回。\n\n连接正式 https://scm.uf-tree.com，需要网络和相应模块的客户账号。更新检查不发送账号、设备或财务资料；客户无需配置SMTP。工资邮件点击发送会真实投递，结果未知时不要重复发送。\n安装包未做代码签名；文件完整性验证不等于代码签名。当前包未在干净电脑执行安装卸载，请保留旧版并反馈版本、步骤和脱敏信息。\n',encoding='utf-8-sig')
replacements={'program/caishui-ui-shell.exe':exe,'财税专家.exe':launcher,'program/desktop-update.json':config,'测试说明.txt':guide}
assert set(replacements)<=set(e['path'] for e in parent['files'])
expected=[]
for e in parent['files']:
    p=replacements.get(e['path'],inside(BASE,e['path']))
    expected.append(dict(path=e['path'],bytes=p.stat().st_size,sha256=sha(p),source=str(p)))
write(OUT/'expected-files.json',{'source':SOURCE,'files':expected})
DEST.mkdir()
for e in expected:
    src=Path(e['source']);assert sha(src)==e['sha256'];target=inside(DEST,e['path']);target.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,target)
check(DEST,expected)
manifest=dict(parent,version='0.4.8.1112',channel='stable',sourceCommit=SOURCE,executableSourceCommit=SOURCE,sourceCheckpoint=TAG,
    baseManifestSha256=BASE_HASH,launcherSha256=LAUNCHER,serviceCommit=SERVICE,updateFeed=FEED,
    serviceIdentityScope='Fixed runtime integration preserving deployed payroll; live HTTPS independently verified; server may update separately',
    expectedFilesSha256=sha(OUT/'expected-files.json'),recipeSha256=sha(Path(__file__)),
    distributionScope='User-authorized manual transition delivery; production stable update feed configured; administrator must separately publish a release',
    updateMode='notify-and-user-installs',liveEvidence={'transport':sha(LIVE/'stable-transport.json'),'clientStatus':sha(LIVE/'client-status-verified.json'),'https':sha(LIVE/'https.json'),'firstUnavailableObservation':sha(LIVE/'client-status-first-failure.json')},
    files=[{k:e[k] for k in ('path','bytes','sha256')} for e in sorted(expected,key=lambda e:e['path'])])
write(DEST/'manifest.json',manifest);check(DEST,expected,True);check(BASE,parent['files'],True)
receipt=dict(package=str(DEST),source=SOURCE,files=6399,manifest=sha(DEST/'manifest.json'),executable=EXE,launcher=LAUNCHER,recipeSha256=sha(Path(__file__)),feed=FEED)
write(OUT/'assembly.json',receipt);print(json.dumps(receipt))
