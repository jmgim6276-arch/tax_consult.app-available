"""Stage a new isolated internal candidate from declared, verified files only."""
import argparse, hashlib, io, json, pathlib, shutil, subprocess, zipfile

def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()

def copy(source, target):
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, target)

parser = argparse.ArgumentParser()
parser.add_argument('source_commit')
parser.add_argument('output', type=pathlib.Path)
parser.add_argument('--checkpoint', default='checkpoint/20261014-retirement-pension-source')
args = parser.parse_args()
repo = pathlib.Path(__file__).resolve().parents[1]
base = pathlib.Path('C:/Users/10255/Documents/财税分析工具验收/财税工资_全模块整合_20261013_01')
rollback = base.parent / '财税工资_统一整合_20261010_02'
subprocess.run(['git','diff','--exit-code',args.source_commit,'--','app'], cwd=repo, check=True, stdout=subprocess.DEVNULL)
assert not subprocess.check_output(['git','status','--porcelain','--','app'], cwd=repo).strip()
manifest = json.loads((base / 'manifest.json').read_text('utf-8'))
assert sha(base / 'manifest.json') == 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5'
drift_names = {'program/library/templates/费用报销明细单（横版，3行）.xls', 'program/library/templates/费用报销明细单（竖版，6行）.xls'}
output = args.output.resolve()
output.mkdir(parents=True, exist_ok=False)
restored = []
for record in manifest['files'] + manifest['auxiliaryFiles']:
    name = record['path']
    assert not pathlib.PurePosixPath(name).is_absolute() and '..' not in pathlib.PurePosixPath(name).parts
    source = base / name
    actual = sha(source)
    if actual != record['sha256']:
        assert name in drift_names, name
        source = rollback / name
        assert sha(source) == record['sha256'] and source.stat().st_size == record['bytes']
        restored.append({'path': name, 'baseActualSha256': actual, 'restoredFrom': str(source), 'candidateSha256': record['sha256']})
    else:
        assert source.stat().st_size == record['bytes']
    copy(source, output / name)
assert len(restored) == 2
for name in ('全模块整合说明.txt', '试用说明.txt'):
    historical = (output / name).read_text('utf-8-sig')
    (output / name).write_text('以下为218e旧统一包的历史说明，不代表本候选退休/养老金任务已验收。\n'
        '本任务请先看“退休养老金试用说明.txt”；源码评审为PR122及后台PR121。\n\n' + historical, encoding='utf-8-sig')
copy(repo / 'build/business-engine/release/caishui-ui-shell.exe', output / 'program/caishui-ui-shell.exe')
copy(repo / 'app/assets/retirement-pension/initial.json', output / 'program/pension-data/initial.json')
(output / 'program/pension-data/source.json').write_text(json.dumps({'origin': 'http://127.0.0.1:18772'}, indent=2)+'\n', encoding='utf-8')
backend_sha = '079fa46db04b01d59ec6e62939b8537979a7084c'
archive = subprocess.check_output(['git','archive','--format=zip',backend_sha,'backend'], cwd=repo)
with zipfile.ZipFile(io.BytesIO(archive)) as bundle:
    for member in bundle.infolist():
        assert member.filename.startswith('backend/') and '..' not in pathlib.PurePosixPath(member.filename).parts
        if not member.is_dir():
            target = output / 'backend-source' / member.filename
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(bundle.read(member))
(output / 'PENSION_BACKEND.cmd').write_text('@echo off\n'
    'powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0backend-source\\backend\\pensiondata\\start-trial.ps1" -Python "C:\\Users\\Public\\syycszj\\.scratch\\original-tax-20260907\\build\\backend-venv\\Scripts\\python.exe"\n'
    'pause\n', encoding='ascii')
(output / '退休养老金试用说明.txt').write_text('退休年龄/养老金内部候选，用户尚未验收。\n'
    '双击START.cmd，进入智能算税→退休年龄/养老金。选择地区后，测算日期2026年对应的2025年计发基数为2025元。\n'
    '此值来自用户2026-10-14核对原版显示数据，非官方时效核验；其他年度无数据时手工填写已核实值。\n'
    '铅笔社保弹窗确认回填所选地区最低缴费基数，可按个人实际调整。清空只清结果。\n'
    '本机后台：双击PENSION_BACKEND.cmd，窗口保持打开。浏览器访问http://127.0.0.1:18772/admin/。\n'
    '随机试用凭证位置由启动窗口提示，仅当前Windows用户可读。37条初始草稿未发布；核对后确认发布。\n'
    '客户端点击更新地区数据；断网使用已有数据。后台窗口Ctrl+C停止，保留试用数据。\n'
    '后台入口依赖此电脑已有锁定Python环境，不代表可在干净Windows直接运行；正式服务未部署。\n'
    '现役旧包不变。候选两份报销模板取自20261010_02已核对原文件，旧包差异保留。\n'
    '原报告等价、生产账号、干净Windows及用户验收未完成；奖金39px历史压力失败保留。\n'
    f'客户端源码：{args.source_commit}\n后台源码：{backend_sha}\n', encoding='utf-8-sig')
def record(path):
    return {'path': path.relative_to(output).as_posix(), 'bytes': path.stat().st_size, 'sha256': sha(path)}
files = sorted(path for path in output.rglob('*') if path.is_file())
candidate = {
    'schemaVersion': 1, 'scope': 'internal Issue70 retirement/pension candidate with separate Issue72 local backend trial',
    'sourceCommit': args.source_commit, 'sourceCheckpoint': args.checkpoint,
    'fixedModuleBase': '11d49319e2e39cd6be86ecff55def5d5366aa50e',
    'backendSourceCommit': backend_sha, 'baseRuntimeSource': manifest['sourceCommit'],
    'baseManifestSha256': sha(base / 'manifest.json'), 'baseResourceManifestSha256': manifest['baseResourceManifestSha256'],
    'baseModuleSources': manifest['moduleSources'], 'build': manifest['build'],
    'baseModuleUserAccepted': True, 'moduleUserAccepted': False, 'userIntegrationAccepted': False, 'cleanWindowsTested': False,
    'runtimeVerification': {'status': 'pending'}, 'templateRestorations': restored,
    'files': [record(path) for path in files if path.relative_to(output).parts[0] == 'program' or path.name == 'START.cmd'],
    'auxiliaryFiles': [record(path) for path in files if path.relative_to(output).parts[0] != 'program' and path.name != 'START.cmd'],
}
(output / 'manifest.json').write_text(json.dumps(candidate, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
print(json.dumps({'output': str(output), 'runtimeFiles': len(candidate['files']), 'auxiliaryFiles': len(candidate['auxiliaryFiles']),
    'manifestSha256': sha(output / 'manifest.json'), 'exeSha256': sha(output / 'program/caishui-ui-shell.exe')}, ensure_ascii=False))
