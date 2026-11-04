"""Stage independent login/My rehearsal; preserve report04 and local03."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import shutil
import subprocess
import tarfile

SERVICE = '345314934a243a266889b0eebf2c71e75c5444f4'
BASE_MANIFEST = '810b52040003bb8b34990b1d1f44c7e3af8a00d6c7f8356a7bd8ef9efc20e6a0'


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def inside(root, name):
    path = (root / name).resolve()
    if root not in path.parents:
        raise RuntimeError('Path outside root: ' + name)
    return path


def main():
    parser = argparse.ArgumentParser()
    for name in ('base', 'executable', 'service-source', 'destination', 'python', 'asset-source'):
        parser.add_argument('--'+name, type=Path, required=True)
    parser.add_argument('--source', required=True)
    parser.add_argument('--executable-source', required=True)
    parser.add_argument('--checkpoint', required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    base, executable, destination, service = (x.resolve() for x in (args.base,args.executable,args.destination,args.service_source))
    source = subprocess.check_output(['git','rev-parse',args.source+'^{commit}'], cwd=repo, text=True).strip()
    if not args.checkpoint.startswith('checkpoint/') or subprocess.check_output(['git','rev-parse','refs/tags/'+args.checkpoint+'^{commit}'],cwd=repo,text=True).strip()!=source:
        raise RuntimeError('Source checkpoint does not resolve to the fixed package source')
    executable_source = subprocess.check_output(['git','rev-parse',args.executable_source+'^{commit}'], cwd=repo, text=True).strip()
    if subprocess.check_output(['git','diff','--name-only',executable_source,source,'--','app'],cwd=repo,text=True).strip():
        raise RuntimeError('Application source changed since the executable was built')
    if subprocess.check_output(['git','diff','--name-only',source],cwd=repo,text=True).strip():
        raise RuntimeError('Worktree differs from supplied fixed source')
    if destination.exists() or base==destination or base in destination.parents:
        raise RuntimeError('Use a new separate destination')
    if sha(base/'manifest.json') != BASE_MANIFEST:
        raise RuntimeError('Unexpected report04 manifest identity')
    makefile = (executable.parent.parent/'Makefile.Release').read_text(encoding='utf-8')
    for marker in ('-O2', 'CAISHUI_BUSINESS_ENGINE', 'CAISHUI_ACCOUNT_CLIENT', 'CAISHUI_ACCOUNT_LOCAL_REHEARSAL'):
        if marker not in makefile:
            raise RuntimeError('Missing actual build marker: '+marker)
    if '-ffloat-store' in makefile or 'QT_TESTLIB_LIB' in makefile or 'CAISHUI_REPORT_TEST_ENTRY' in makefile:
        raise RuntimeError('Actual internal application must not be a test-entry executable')
    endpoint = (executable.parent.parent/'account-endpoint.h').read_text(encoding='utf-8')
    if 'http://127.0.0.1:18787' not in endpoint:
        raise RuntimeError('Actual binary must use the isolated loopback origin')
    expected = json.loads((base/'manifest.json').read_text(encoding='utf-8-sig'))
    entries = expected['files'] + expected.get('auxiliaryFiles', [])
    for item in entries:
        path = inside(base,item['path'])
        if path.stat().st_size != item['bytes'] or sha(path) != item['sha256']:
            raise RuntimeError('Report04 differs: '+item['path'])
    destination.mkdir(parents=True)
    for item in entries:
        # Inherit only the recorded program runtime, never old launchers/reports.
        if not item['path'].startswith('program/'):
            continue
        path = inside(base,item['path']); target = inside(destination,item['path'])
        target.parent.mkdir(parents=True,exist_ok=True); shutil.copy2(path,target)
        if sha(target) != item['sha256']:
            raise RuntimeError('Copy changed concurrently')
    executable_sha = sha(executable)
    shutil.copy2(executable,destination/'program/caishui-ui-shell.exe')
    if sha(executable) != executable_sha or sha(destination/'program/caishui-ui-shell.exe') != executable_sha:
        raise RuntimeError('Executable changed during staging')
    scripts = destination/'scripts'; scripts.mkdir()
    (scripts/'customer-v2-launch.py').write_bytes(subprocess.check_output(['git','show',source+':scripts/customer-v2-launch.py'],cwd=repo))
    (scripts/'customer-login-prepare.py').write_bytes(subprocess.check_output(['git','show',source+':scripts/customer-login-prepare.py'],cwd=repo))
    assets = destination/'program/account-images'; assets.mkdir()
    for name in ('reference-login.png', 'reference-my.png', 'asset-provenance.json'):
        original = args.asset_source.resolve()/name
        if not original.is_file():
            raise RuntimeError('Private supplied image is missing: '+name)
        fixed = sha(original); shutil.copy2(original,assets/name)
        if sha(original) != fixed or sha(assets/name) != fixed:
            raise RuntimeError('Image changed while staging')
    archive = subprocess.check_output(['git','archive',SERVICE,'account-service'],cwd=service)
    with tarfile.open(fileobj=io.BytesIO(archive)) as bundle:
        for member in bundle.getmembers():
            if not member.isfile():
                continue
            target = inside(destination,'service/'+member.name)
            target.parent.mkdir(parents=True,exist_ok=True)
            target.write_bytes(bundle.extractfile(member).read())
    python = str(args.python.resolve())
    command = f'"{python}" "%~dp0scripts\\customer-v2-launch.py" --package "%~dp0."'
    prepare = f'"{python}" "%~dp0scripts\\customer-login-prepare.py" --package "%~dp0."'
    (destination/'START_CUSTOMER_LOGIN.cmd').write_text('@echo off\r\n'+prepare+'\r\nif errorlevel 1 goto failed\r\n'+command+' --state "%LOCALAPPDATA%\\CaishuiAnalysis\\customer-login-rehearsal-20261102"\r\nif errorlevel 1 goto failed\r\nexit /b 0\r\n:failed\r\npause\r\nexit /b 1\r\n',encoding='utf-8',newline='')
    (destination/'VERIFY_CUSTOMER_LOGIN.cmd').write_text('@echo off\r\n'+command+' --verify\r\npause\r\n',encoding='utf-8',newline='')
    (destination/'客户管理登录界面本机说明.txt').write_text(
        '客户管理登录界面与我的页面，本机内部验收版本。\n运行START_CUSTOMER_LOGIN.cmd。\n'
        '打开业务页面前先登录。记住密码勾选后下次自动验证，不保存明文密码。\n'
        '反馈最多200字，确认提交成功后可在后台查看和处理；到期账号仍可联系客服。\n'
        '固定两台设备，退出保留登记；换机与续期由后台处理。\n'
        '首次从旧03一致性快照继承账号与试用，在新state独立运行；重复启动不覆盖目标。\n'
        '原03、旧数据库及原DPAPI不变；两个本机包不可同时占用18787端口。\n'
        '仅当前Windows用户/当前电脑，依赖指定Python环境，不是跨电脑安装包。\n'
        '用户原始参考图片仅在本机私有包内，运行时只显示地球与客服二维码区域。\n'
        '替换图片：LocalAppData/CaishuiAnalysis/account-images/logo.png与support.png。\n'
        '财务文件留在本机。https://scm.uf-tree.com尚未部署此次服务。\n'
        '后台地址http://127.0.0.1:18787/admin/，凭据在外部新state/service.private.json。\n'
        '源码：'+source+'\n服务：'+SERVICE+'\n',encoding='utf-8-sig')
    files = [{'path':p.relative_to(destination).as_posix(),'bytes':p.stat().st_size,'sha256':sha(p)}
             for p in sorted(destination.rglob('*')) if p.is_file()]
    manifest = {'schemaVersion':1,'internalOnly':True,'sourceCommit':source,'sourceCheckpoint':args.checkpoint,'executableSourceCommit':executable_source,'serviceCommit':SERVICE,
                'baseManifestSha256':BASE_MANIFEST,'accountOrigin':'http://127.0.0.1:18787',
                'productionTarget':'https://scm.uf-tree.com','productionDeployed':False,
                'build':'Qt5.9 MinGW5.3 i686 Release-O2 business_engine account_client account_local_rehearsal; no test entry',
                'files':files}
    (destination/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')
    identity = {'source':source,'service':SERVICE,'manifestSha256':sha(destination/'manifest.json'),
                'executableSha256':sha(destination/'program/caishui-ui-shell.exe'),'fileCount':len(files)}
    (destination/'PACKAGE_IDENTITY.json').write_text(json.dumps(identity,indent=2),encoding='utf-8')
    print(json.dumps(identity,indent=2))


if __name__=='__main__':
    main()
