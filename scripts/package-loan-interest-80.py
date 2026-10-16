"""Stage an internal Issue80 candidate without changing any existing package.

Only manifest-declared baseline payloads are copied. The two already recorded
reimbursement template discrepancies are disclosed, never silently repaired.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def stage(args):
    repo = Path(__file__).resolve().parents[1]
    commit = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=repo, text=True).strip()
    runtime = subprocess.check_output(['git', 'rev-parse', args.runtime_source + '^{commit}'], cwd=repo, text=True).strip()
    subprocess.run(['git', 'diff', '--exit-code', runtime, commit, '--', 'app', '*.cpp', '*.h', '*.pro'], cwd=repo, check=True)
    if subprocess.check_output(['git', 'status', '--porcelain', '--untracked-files=normal'], cwd=repo, text=True).strip():
        raise ValueError('Commit the verified source before packaging')
    source = args.baseline.resolve()
    manifest_path = source / 'manifest.json'
    if sha(manifest_path) != 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5':
        raise ValueError('Baseline manifest identity changed')
    manifest = json.loads(manifest_path.read_text(encoding='utf-8-sig'))
    expected_drift = {
        'program/library/templates/费用报销明细单（横版，3行）.xls': '48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736',
        'program/library/templates/费用报销明细单（竖版，6行）.xls': 'dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73',
    }
    drift, payload = [], []
    for item in manifest['files'] + manifest.get('auxiliaryFiles', []):
        relative = Path(item['path'])
        original = (source / relative).resolve()
        if relative.is_absolute() or not original.is_relative_to(source) or original.is_symlink():
            raise ValueError('Invalid baseline path')
        actual = sha(original)
        if actual != item['sha256'] or original.stat().st_size != item['bytes']:
            if expected_drift.get(relative.as_posix()) != actual:
                raise ValueError('Unrecognized baseline drift: ' + relative.as_posix())
            drift.append({'path': relative.as_posix(), 'baselineExpectedSha256': item['sha256'],
                          'inheritedActualSha256': actual, 'status': 'inherited-unresolved; not accepted by Issue80'})
        if relative.parts[0] == 'program' or relative.name == '匿名示例.xlsx':
            payload.append((original, relative))
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=False)
    for original, relative in payload:
        target = output / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(args.exe if relative.as_posix() == 'program/caishui-ui-shell.exe' else original, target)
    (output / 'START.cmd').write_bytes(b'@echo off\r\ncd /d "%~dp0program"\r\nstart "" "caishui-ui-shell.exe"\r\n')
    (output / '借款利息试用说明.txt').write_text(
        'Issue80 借款利息页面候选，仅内部试用，用户尚未验收。\n'
        '入口：START.cmd → 智能算税 → 借款利息算税。个人和企业借款同页，金额固定元。\n'
        '沿用原算法和完整结果正文；无需另开完整报告。\n'
        '两个年利率及三个风险入口采用本轮新制作的分步动画，附依据链接，可暂停和重播；不是恢复的原版动画。\n'
        '合同使用包内原借款合同与现有填写工具，原专用预填弹窗源码缺失。\n'
        '继承限制：两份报销模板与原manifest不符（详见本包manifest的inheritedDrift）；'
        '奖金额外压缩39px历史失败；干净Windows、生产账号、全部原报告等价未验。\n'
        '本包不代表其他本轮模块已经合入，不替换统一整合包。\n'
        '回退：保留的财税工资_统一整合_20261010_02整目录；不要只替换EXE。\n'
        '任务：https://github.com/jmgim6276-arch/caishui-suiyue/issues/80\n'
        '运行源码：' + runtime + '\n交付记录：' + commit + '\n', encoding='utf-8-sig')
    files = [{'path': p.relative_to(output).as_posix(), 'bytes': p.stat().st_size, 'sha256': sha(p)}
             for p in sorted(output.rglob('*')) if p.is_file()]
    receipt = {'schemaVersion': 1, 'scope': 'internal Issue80 loan-interest candidate; user acceptance pending',
               'sourceCommit': runtime, 'sourceCheckpoint': args.checkpoint, 'deliveryCommit': commit,
               'fixedModuleBase': '11d49319e2e39cd6be86ecff55def5d5366aa50e',
               'baseRuntimeSource': manifest['sourceCommit'], 'baseManifestSha256': sha(manifest_path),
               'build': manifest['build'], 'userAccepted': False, 'cleanWindowsTested': False,
               'inheritedDrift': drift, 'files': files}
    (output / 'manifest.json').write_text(json.dumps(receipt, ensure_ascii=False, indent=2), encoding='utf-8')
    for item in files:
        target = output / item['path']
        if target.stat().st_size != item['bytes'] or sha(target) != item['sha256']:
            raise ValueError('Candidate verification failed: ' + item['path'])
    print(json.dumps({'sourceCommit': runtime, 'deliveryCommit': commit, 'entry': str(output / 'START.cmd'),
                      'exeSha256': sha(output / 'program/caishui-ui-shell.exe'),
                      'manifestSha256': sha(output / 'manifest.json'), 'verifiedFiles': len(files),
                      'inheritedDrift': drift}, ensure_ascii=False, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('baseline', 'exe', 'output'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--checkpoint', required=True)
    parser.add_argument('--runtime-source', required=True)
    stage(parser.parse_args())
