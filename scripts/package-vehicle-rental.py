"""Issue81: create a new complete internal candidate without changing old packages."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def source_file(root, relative):
    target = (root / relative).resolve()
    if not target.is_relative_to(root.resolve()) or not target.is_file():
        raise ValueError('Missing or escaping manifest path: ' + relative)
    return target


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('baseline', 'rollback', 'exe', 'output'):
        parser.add_argument('--' + name, required=True, type=Path)
    parser.add_argument('--checkpoint', required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    source = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=repo, text=True).strip()
    checkpoint_source = subprocess.check_output(
        ['git', 'rev-parse', args.checkpoint + '^{commit}'], cwd=repo, text=True).strip()
    if checkpoint_source != source:
        raise ValueError('Checkpoint does not identify the current source commit')
    subprocess.run(['git', 'diff', '--exit-code', 'HEAD', '--', 'app'], cwd=repo, check=True)
    if subprocess.check_output(['git', 'ls-files', '--others', '--exclude-standard', 'app'], cwd=repo):
        raise ValueError('Uncommitted application source cannot identify a candidate')
    old = json.loads((args.baseline / 'manifest.json').read_text(encoding='utf-8-sig'))
    expected_baseline = 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5'
    if sha(args.baseline / 'manifest.json') != expected_baseline:
        raise ValueError('Unexpected baseline manifest')
    entries = old['files'] + old['auxiliaryFiles']
    selected, provenance = [], []
    for entry in entries:
        relative = entry['path']
        candidate = source_file(args.baseline, relative)
        actual = sha(candidate)
        if actual != entry['sha256'] or candidate.stat().st_size != entry['bytes']:
            if relative not in (
                'program/library/templates/费用报销明细单（横版，3行）.xls',
                'program/library/templates/费用报销明细单（竖版，6行）.xls',
            ):
                raise ValueError('Unrecognized baseline drift: ' + relative)
            replacement = source_file(args.rollback, relative)
            if sha(replacement) != entry['sha256'] or replacement.stat().st_size != entry['bytes']:
                raise ValueError('Rollback template is not the declared original: ' + relative)
            provenance.append({'path': relative, 'baselineActual': actual,
                               'declaredAndRestored': entry['sha256'],
                               'restoredFrom': str(replacement), 'oldPackageUnchanged': True})
            candidate = replacement
        selected.append((relative, candidate))
    # Validate first; the output must be a new directory and is never removed.
    args.output.mkdir(parents=True, exist_ok=False)
    for relative, candidate in selected:
        target = args.output / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(args.exe if relative == 'program/caishui-ui-shell.exe' else candidate, target)
    (args.output / '租车模块试用说明.txt').write_text(
        'Issue81 租车租金算税内部候选。用户验收待进行；不代表全模块或生产环境验收。\n'
        '从START.cmd启动，进入租车租金算税。旧包保持原状。\n'
        '两份历史报销模板仅在本候选恢复为原清单哈希，来源见manifest。\n'
        '源码：' + source + '\n', encoding='utf-8')
    files = []
    for path in sorted(args.output.rglob('*')):
        if path.is_file():
            files.append({'path': path.relative_to(args.output).as_posix(),
                          'bytes': path.stat().st_size, 'sha256': sha(path)})
    manifest = {'schemaVersion': 1, 'scope': 'Issue81 vehicle-rental internal candidate',
                'sourceCommit': source, 'sourceCheckpoint': args.checkpoint,
                'fixedModuleBase': '11d49319e2e39cd6be86ecff55def5d5366aa50e',
                'baseRuntimeSource': old['sourceCommit'], 'baseManifestSha256': expected_baseline,
                'build': old['build'], 'graphicsProfile': old['graphicsProfile'],
                'moduleUserAccepted': False, 'userIntegrationAccepted': False,
                'cleanWindowsTested': False, 'runtimeVerification': 'pending',
                'templateRestoration': provenance, 'files': files}
    (args.output / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding='utf-8')
    for entry in files:
        path = args.output / entry['path']
        assert path.stat().st_size == entry['bytes'] and sha(path) == entry['sha256']
    print(json.dumps({'source': source, 'files': len(files),
                      'exeSha256': sha(args.output / 'program/caishui-ui-shell.exe'),
                      'manifestSha256': sha(args.output / 'manifest.json')}, indent=2))


if __name__ == '__main__':
    main()
