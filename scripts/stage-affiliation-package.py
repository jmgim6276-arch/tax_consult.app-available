"""Issue85: stage a new complete internal candidate, retaining inherited drift evidence."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def digest(path):
    value = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            value.update(block)
    return value.hexdigest()


def inside(root, relative):
    path = (root / relative).resolve()
    if root not in path.parents:
        raise ValueError('Manifest path escapes package: ' + relative)
    return path


def stage(args):
    base, destination, executable = (Path(value).resolve() for value in (args.base, args.destination, args.executable))
    repo = Path(__file__).resolve().parent.parent
    source = subprocess.check_output(['git', 'rev-parse', args.source + '^{commit}'], cwd=repo, text=True).strip()
    # Packaging/docs may follow the compiled source; no compiled files may differ.
    changes = subprocess.check_output(['git', 'diff', '--name-only', source], cwd=repo, text=True).splitlines()
    if any(name.startswith('app/') or name.endswith(('.cpp', '.h', '.pro', '.pri', '.qrc')) for name in changes):
        raise ValueError('Compiled source differs from the supplied source commit')
    if destination.exists() or base == destination or base in destination.parents:
        raise ValueError('Destination must be a new, separate directory; existing packages are preserved')
    makefile = executable.parent.parent / 'Makefile.Release'
    flags = next(line for line in makefile.read_text().splitlines() if line.startswith('CXXFLAGS '))
    if '-O2' not in flags or '-ffloat-store' in flags or 'CAISHUI_BUSINESS_ENGINE' not in makefile.read_text():
        raise ValueError('Expected Release -O2 business_engine without global -ffloat-store')
    manifest_path = base / 'manifest.json'
    manifest = json.loads(manifest_path.read_text(encoding='utf-8-sig'))
    if digest(manifest_path) != 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5':
        raise ValueError('Unexpected unified base manifest')
    known_drift = {
        'program/library/templates/费用报销明细单（横版，3行）.xls': '48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736',
        'program/library/templates/费用报销明细单（竖版，6行）.xls': 'dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73',
    }
    inherited, observed = [], []
    for entry in manifest['files'] + manifest.get('auxiliaryFiles', []):
        path = inside(base, entry['path'])
        current = dict(path=entry['path'], bytes=path.stat().st_size, sha256=digest(path))
        if current['sha256'] != entry['sha256'] or current['bytes'] != entry['bytes']:
            if known_drift.get(entry['path']) != current['sha256'] or current['bytes'] != entry['bytes']:
                raise ValueError('Unexpected base drift; investigate without altering original: ' + entry['path'])
            inherited.append(dict(path=entry['path'], expected=entry, actual=current, status='inherited-unresolved'))
        observed.append(current)
    destination.mkdir(parents=True, exist_ok=False)
    for entry in observed:
        target = inside(destination, entry['path'])
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(inside(base, entry['path']), target)
        if digest(target) != entry['sha256']:
            raise ValueError('Copy changed or base changed concurrently: ' + entry['path'])
    target_exe = destination / 'program/caishui-ui-shell.exe'
    shutil.copy2(executable, target_exe)
    notes = destination / '建筑业挂靠试用说明.txt'
    notes.write_text('建筑业挂靠算税独立内部候选 / Issue85\n入口：START.cmd → 开票与税负 → 工程合同费用测算（建筑业挂靠算税）。\n'
                     '原引擎与默认值保留；固定万元，双栏24项同屏，帮助文字来自原版，分步高亮为新增效果。\n'
                     '本候选原生GUI及用户验收待完成；共享离屏工资12px失败在原基线同样复现，不代表回归通过或其他新模块已整合；旧全模块整合说明仅作继承资料。\n'
                     '保留限制：继承两份费用报销模板哈希差异，详情见manifest inheritedDeviations。\n'
                     '奖金额外压缩39px历史失败；干净Windows、生产账号、全部原报告等价未验。\n'
                     '回退：选择财税工资_统一整合_20261010_02整目录，不替换单个EXE。\n'
                     '源码：' + source + '\n', encoding='utf-8-sig')
    entries = []
    for path in sorted(destination.rglob('*')):
        if path.is_file():
            entries.append(dict(path=path.relative_to(destination).as_posix(), bytes=path.stat().st_size, sha256=digest(path)))
    output = dict(schemaVersion=1, scope='Issue85 standalone internal candidate; user acceptance pending',
                  sourceCommit=source, sourceCheckpoint=args.checkpoint,
                  fixedModuleBase='11d49319e2e39cd6be86ecff55def5d5366aa50e',
                  baseRuntimeSource=manifest['sourceCommit'], baseManifestSha256=digest(manifest_path),
                  baseResourceManifestSha256=manifest['baseResourceManifestSha256'],
                  build=dict(compiler='Qt5.9 / MinGW5.3 i686', configuration='Release business_engine', flags=flags),
                  graphicsProfile=manifest['graphicsProfile'], userAccepted=False, cleanWindowsTested=False,
                  runtimeVerification='pending; recorded separately after running this candidate',
                  inheritedDeviations=inherited, files=entries)
    (destination / 'manifest.json').write_text(json.dumps(output, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(dict(entry=str(destination / 'START.cmd'), sourceCommit=source,
                          manifestSha256=digest(destination / 'manifest.json'), exeSha256=digest(target_exe),
                          declaredFiles=len(entries), inheritedDeviations=inherited), ensure_ascii=False, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('base', 'destination', 'executable', 'source', 'checkpoint'):
        parser.add_argument('--' + name, required=True)
    stage(parser.parse_args())
