"""Stage Issue 67 from the pinned complete package without altering either source package.

The two previously drifted reimbursement templates are restored from the
verified rollback package only when their bytes match the current manifest.
"""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess


CORRECTED_TEMPLATES = {
    'program/library/templates/费用报销明细单（横版，3行）.xls',
    'program/library/templates/费用报销明细单（竖版，6行）.xls',
}
QT_PRINT_SUPPORT_SHA256 = '3a5f9067c61c019d6aa2089748df40d7e8720f464f525d255bbd63531323bcb3'


def digest(path):
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest()


def within(root, relative):
    path = PurePosixPath(relative)
    if path.is_absolute() or not path.parts or '..' in path.parts or ':' in relative or '\\' in relative:
        raise ValueError('Unsafe manifest path: ' + str(relative))
    result = root.joinpath(*path.parts).resolve()
    if not result.is_relative_to(root):
        raise ValueError('Manifest path leaves source: ' + str(relative))
    return result


def stage(args):
    root = Path(__file__).resolve().parents[1]
    base = args.base.resolve()
    rollback = args.rollback.resolve()
    output = args.output.resolve()
    application = args.application.resolve()
    qt_print_support = args.qt_print_support.resolve()
    assets = root / 'app/assets/intermediary'
    if output.exists():
        raise ValueError('Candidate destination exists; preserve it and choose a new name')
    if not re.fullmatch(r'[0-9a-f]{40}', args.source_commit):
        raise ValueError('Full source commit required')
    head = subprocess.check_output(['git', '-C', str(root), 'rev-parse', 'HEAD'], text=True).strip()
    if head != args.source_commit:
        raise ValueError('Source commit does not match checkout HEAD')
    if not application.is_file():
        raise ValueError('Business executable missing')
    if not qt_print_support.is_file() or digest(qt_print_support) != QT_PRINT_SUPPORT_SHA256:
        raise ValueError('Expected Qt 5.9 i686 PrintSupport runtime missing or changed')
    base_manifest = base / 'manifest.json'
    if digest(base_manifest) != 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5':
        raise ValueError('Unexpected base package manifest')
    recorded = json.loads(base_manifest.read_text(encoding='utf-8-sig'))
    replacements = {}
    entries = recorded['files']
    names = set()
    sources = []
    for entry in entries:
        name = entry['path']
        if name.lower() in names:
            raise ValueError('Duplicate base path: ' + name)
        names.add(name.lower())
        current = within(base, name)
        expected = entry['sha256'].lower()
        if not current.is_file():
            raise ValueError('Base file missing: ' + name)
        actual = digest(current)
        if actual != expected:
            if name not in CORRECTED_TEMPLATES:
                raise ValueError('Unexpected base hash mismatch: ' + name)
            previous = within(rollback, name)
            if not previous.is_file() or digest(previous) != expected:
                raise ValueError('Recorded template unavailable in rollback: ' + name)
            replacements[name] = {'observedBaseSha256': actual,
                                  'restoredSha256': expected,
                                  'source': 'verified rollback package'}
            current = previous
        if name == 'program/caishui-ui-shell.exe':
            current = application
        sources.append((name, current))
    auxiliary = recorded.get('auxiliaryFiles', [])
    for entry in auxiliary:
        name = entry['path']
        if name.lower() in names:
            raise ValueError('Duplicate auxiliary path: ' + name)
        names.add(name.lower())
        source = within(base, name)
        if not source.is_file() or digest(source) != entry['sha256'].lower():
            raise ValueError('Base auxiliary file missing or changed: ' + name)
        sources.append((name, source))
    if set(replacements) != CORRECTED_TEMPLATES:
        raise ValueError('The two recorded template discrepancies have changed; audit first')
    print_support_name = 'program/Qt5PrintSupport.dll'
    if print_support_name.lower() in names:
        raise ValueError('PrintSupport already exists in source manifest; audit package inputs')
    names.add(print_support_name.lower())
    sources.append((print_support_name, qt_print_support))
    provenance = json.loads((assets / 'provenance.json').read_text(encoding='utf-8'))
    for item in provenance['files']:
        path = assets / item['file']
        if digest(path) != item['sha256']:
            raise ValueError('Original report or help asset changed: ' + item['file'])
        name = 'program/intermediary-assets/' + item['file']
        if name.lower() in names:
            raise ValueError('Asset path collision: ' + name)
        names.add(name.lower())
        sources.append((name, path))
    sources.append(('program/intermediary-assets/provenance.json', assets / 'provenance.json'))
    output.mkdir(parents=True)
    (output / 'STAGING_INCOMPLETE.txt').write_text('Candidate staging incomplete. Preserve for diagnosis.\n', encoding='utf-8')
    result_files = []
    for name, source in sources:
        target = within(output, name)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        result_files.append({'path': name, 'bytes': target.stat().st_size, 'sha256': digest(target)})
    manifest = dict(recorded)
    manifest.update({
        'scope': 'Issue 67 intermediary calculation internal candidate; user acceptance pending',
        'sourceCommit': args.source_commit,
        'sourceCheckpoint': args.checkpoint,
        'baseSourceCommit': recorded['sourceCommit'],
        'baseManifestSha256': digest(base_manifest),
        'baseModuleUserAccepted': recorded['moduleUserAccepted'],
        'templateCorrections': replacements,
        'newRuntimeDependencies': [{'path': print_support_name,
                                    'sha256': QT_PRINT_SUPPORT_SHA256,
                                    'origin': 'Qt 5.9.0 mingw53_32 kit'}],
        'moduleUserAccepted': False,
        'intermediaryUserAccepted': False,
        'cleanWindowsTested': False,
        'userIntegrationAccepted': False,
        'runtimeVerification': {'status': 'pending-candidate-validation'},
        'files': [entry for entry in result_files if entry['path'] not in
                  {item['path'] for item in auxiliary}],
        'auxiliaryFiles': [entry for entry in result_files if entry['path'] in
                           {item['path'] for item in auxiliary}],
    })
    (output / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding='utf-8')
    (output / 'STAGING_INCOMPLETE.txt').unlink()
    print(json.dumps({'entry': str(output / 'START.cmd'), 'source': args.source_commit,
                      'files': len(result_files), 'manifestSha256': digest(output / 'manifest.json'),
                      'exeSha256': digest(output / 'program/caishui-ui-shell.exe'),
                      'restoredTemplates': replacements}, ensure_ascii=False, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--rollback', type=Path, required=True)
    parser.add_argument('--application', type=Path, required=True)
    parser.add_argument('--qt-print-support', type=Path, required=True)
    parser.add_argument('--source-commit', required=True)
    parser.add_argument('--checkpoint', required=True)
    parser.add_argument('--output', type=Path, required=True)
    stage(parser.parse_args())
