"""Stage the Issue66 aggregate in a new directory; never alter inherited packages."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def sha(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def inside(root, relative):
    path = (root / relative).resolve()
    if root not in path.parents:
        raise ValueError('Path escapes package: ' + relative)
    return path


def stage(args):
    repo = Path(__file__).resolve().parent.parent
    base, rollback, help_package, destination, executable = (
        Path(value).resolve() for value in
        (args.base, args.rollback, args.help_package, args.destination, args.executable))
    source = subprocess.check_output(['git', 'rev-parse', args.source + '^{commit}'], cwd=repo, text=True).strip()
    changed = subprocess.check_output(['git', 'diff', '--name-only', source], cwd=repo, text=True).splitlines()
    if any(name.startswith('app/') or name.endswith(('.cpp', '.h', '.pro', '.pri', '.qrc')) for name in changed):
        raise ValueError('Compiled source differs from supplied source commit')
    if destination.exists() or destination == base or base in destination.parents:
        raise ValueError('Destination must be a new, separate directory')
    makefile = (executable.parent.parent / 'Makefile.Release').read_text()
    flags = next(line for line in makefile.splitlines() if line.startswith('CXXFLAGS '))
    if '-O2' not in flags or '-ffloat-store' in flags or 'CAISHUI_BUSINESS_ENGINE' not in makefile:
        raise ValueError('Expected Release business_engine -O2 without global -ffloat-store')
    manifest_path = base / 'manifest.json'
    if sha(manifest_path) != 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5':
        raise ValueError('Unexpected base manifest')
    manifest = json.loads(manifest_path.read_text(encoding='utf-8-sig'))
    drift = {
        'program/library/templates/费用报销明细单（横版，3行）.xls': '48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736',
        'program/library/templates/费用报销明细单（竖版，6行）.xls': 'dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73',
    }
    copies, repaired = [], []
    for entry in manifest['files'] + manifest.get('auxiliaryFiles', []):
        current = inside(base, entry['path'])
        actual = sha(current)
        if actual != entry['sha256'] or current.stat().st_size != entry['bytes']:
            if drift.get(entry['path']) != actual or current.stat().st_size != entry['bytes']:
                raise ValueError('Unexpected base drift: ' + entry['path'])
            restored = inside(rollback, entry['path'])
            if sha(restored) != entry['sha256'] or restored.stat().st_size != entry['bytes']:
                raise ValueError('Rollback template does not match original manifest')
            repaired.append(dict(path=entry['path'], inheritedActualSha256=actual,
                                 restoredSha256=entry['sha256'], source=str(restored),
                                 action='restore in new aggregate only; original directories unchanged'))
            current = restored
        copies.append((current, entry))
    help_manifest = json.loads((help_package / 'manifest.json').read_text(encoding='utf-8-sig'))
    help_files = []
    for name in ('zzssfl.gif', 'zzssflyc.gif'):
        relative = 'program/tax-burden-help/' + name
        entry = next(row for row in help_manifest['files'] if row['path'] == relative)
        path = inside(help_package, relative)
        if sha(path) != entry['sha256'] or path.stat().st_size != entry['bytes']:
            raise ValueError('Tax burden resource differs from accepted manifest')
        help_files.append((path, relative))
    destination.mkdir(parents=True, exist_ok=False)
    for path, entry in copies:
        target = inside(destination, entry['path'])
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(path, target)
        if sha(target) != entry['sha256']:
            raise ValueError('Copy changed concurrently: ' + entry['path'])
    shutil.copy2(executable, destination / 'program/caishui-ui-shell.exe')
    assets = [(path, 'program/intermediary-assets/' + path.relative_to(repo / 'app/assets/intermediary').as_posix())
              for path in (repo / 'app/assets/intermediary').rglob('*') if path.is_file()]
    assets += help_files
    # The combined executable now imports Qt printing directly; the old runtime
    # did not contain this DLL. Copy from the same Qt installation used to build.
    qt = Path(args.qt).resolve()
    assets += [(qt / 'bin/Qt5PrintSupport.dll', 'program/Qt5PrintSupport.dll'),
               (qt / 'plugins/printsupport/windowsprintersupport.dll', 'program/printsupport/windowsprintersupport.dll')]
    assets.append((repo / 'app/assets/retirement-pension/initial.json', 'program/pension-data/initial.json'))
    for path, relative in assets:
        target = inside(destination, relative)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(path, target)
        if sha(target) != sha(path):
            raise ValueError('Resource copy failed: ' + relative)
    (destination / '本轮20模块整合说明.txt').write_text(
        '20个已验收模块统一内部开发包 / Issue66\n入口：START.cmd。\n'
        '用户已验收各模块并授权合并；新统一包的用户试用另行记录。\n'
        '养老金地区初始数据随包提供；后台维护PR121未纳入本轮授权，不启动或部署服务。\n'
        '养老金在线更新需要另行配置有效服务；没有服务时保留初始数据/手工填写。\n'
        '保留已知限制：个体户清除状态测试、买卖车特定输入3px滚动及奖金额外压缩39px压力失败；\n'
        '旧跨模块用例与新固定单位/私有控件约定存在差异，原失败证据保留。\n'
        '干净Windows、生产账号及全部原报告视觉/内容等价未验。\n'
        '两份历史报销模板仅在本新目录恢复为基线清单原hash，原包不变。\n'
        '旧目录说明是历史资料，以本说明及manifest.json为准。\n'
        '运行回退：财税工资_统一整合_20261010_02整目录；保留所有旧包。\n'
        '源码：' + source + '\n', encoding='utf-8-sig')
    entries = [dict(path=path.relative_to(destination).as_posix(), bytes=path.stat().st_size, sha256=sha(path))
               for path in sorted(destination.rglob('*')) if path.is_file()]
    modules = json.loads((repo / 'docs/ui-redesign/integration-20261016/module-sources.json').read_text())
    output = dict(schemaVersion=1, scope='Issue66 internal aggregate of 20 user-accepted modules',
                  sourceCommit=source, sourceCheckpoint=args.checkpoint,
                  fixedModuleBase='11d49319e2e39cd6be86ecff55def5d5366aa50e', moduleSources=modules,
                  baseRuntimeSource=manifest['sourceCommit'], baseManifestSha256=sha(manifest_path),
                  baseResourceManifestSha256=manifest['baseResourceManifestSha256'],
                  build=dict(compiler='Qt5.9 / MinGW5.3 i686', configuration='Release business_engine', flags=flags),
                  graphicsProfile=manifest['graphicsProfile'], moduleUserAccepted=True, userIntegrationAccepted=False,
                  cleanWindowsTested=False, runtimeVerification='recorded separately after running this exact manifest',
                  restoredInheritedTemplates=repaired, files=entries)
    (destination / 'manifest.json').write_text(json.dumps(output, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(dict(entry=str(destination / 'START.cmd'), sourceCommit=source,
                          manifestSha256=sha(destination / 'manifest.json'), exeSha256=sha(destination / 'program/caishui-ui-shell.exe'),
                          startSha256=sha(destination / 'START.cmd'), declaredFiles=len(entries), restoredTemplates=repaired),
                     ensure_ascii=False, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--qt', default='C:/Users/10255/Qt/5.9/mingw53_32')
    for name in ('base', 'rollback', 'help-package', 'destination', 'executable', 'source', 'checkpoint'):
        parser.add_argument('--' + name, required=True)
    stage(parser.parse_args())
