"""Stage a new internal v2 rehearsal; preserve report04 and all existing packages."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import shutil
import subprocess
import tarfile

SERVICE = 'e9096c61334915ad5bf082c4009741a53e9a8590'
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
    for name in ('base', 'executable', 'service-source', 'destination', 'python'):
        parser.add_argument('--'+name, type=Path, required=True)
    parser.add_argument('--source', required=True)
    parser.add_argument('--executable-source', required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    base, executable, destination, service = (x.resolve() for x in (args.base,args.executable,args.destination,args.service_source))
    source = subprocess.check_output(['git','rev-parse',args.source+'^{commit}'], cwd=repo, text=True).strip()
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
    (destination/'START_CUSTOMER_V2_LOCAL.cmd').write_text('@echo off\r\n'+command+' --state "%LOCALAPPDATA%\\CaishuiAnalysis\\customer-v2-rehearsal-20261030"\r\nif errorlevel 1 pause\r\n',encoding='utf-8')
    (destination/'VERIFY_CUSTOMER_V2.cmd').write_text('@echo off\r\n'+command+' --verify\r\npause\r\n',encoding='utf-8')
    (destination/'客户管理本机联调说明.txt').write_text(
        '客户管理v2 本机隔离联调，非正式客户安装包。\n运行START_CUSTOMER_V2_LOCAL.cmd。\n'
        '只连接127.0.0.1:18787，本机须有指定Python/Django环境；不能直接发往其他电脑。\n'
        '后台管理员凭据路径在启动窗口显示，凭据不在本包；请勿公开或放入GitHub。\n'
        '本机数据库与凭据在LocalAppData独立目录；重复启动保留数据，不重置试用和密码。\n'
        '关闭客户端停止本次独立服务；端口已占用会退出，不结束任何已有服务。\n'
        '注册可试用24小时，密码必填且确认一致；固定两台设备，换机由后台处理。\n'
        '忘记密码由后台删除登录账号后重注册并核实，原剩余权益保留且试用不重置。\n'
        '客户管理员只能管理客户；养老金草稿/发布仅授予数据权限的工作人员或负责人操作。\n'
        '养老金未导入种子或发布数据，社保后台尚待明确真实来源；现有本地资源保持报告04。\n'
        '财务文件和报告保存在本机；目标域名https://scm.uf-tree.com尚未部署本次服务。\n'
        '不含未整合的PR164年薪、报告统一方向等并行后续修改。\n'
        '源码：'+source+'\n服务：'+SERVICE+'\n旧报告04/年薪运行包保持不变。\n',encoding='utf-8-sig')
    files = [{'path':p.relative_to(destination).as_posix(),'bytes':p.stat().st_size,'sha256':sha(p)}
             for p in sorted(destination.rglob('*')) if p.is_file()]
    manifest = {'schemaVersion':1,'internalOnly':True,'sourceCommit':source,'executableSourceCommit':executable_source,'serviceCommit':SERVICE,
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
