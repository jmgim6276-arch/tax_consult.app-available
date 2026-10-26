"""Create an isolated Issue101 data-only candidate from a pinned complete package."""
import argparse
import copy
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--expected-source', required=True)
    parser.add_argument('--expected-manifest', required=True)
    parser.add_argument('--expected-exe', required=True)
    parser.add_argument('--data-commit', required=True)
    parser.add_argument('--data-checkpoint', required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    spec = importlib.util.spec_from_file_location('package_check', repo/'scripts/verify-runtime-package.py')
    checks = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(checks)
    verified = checks.verify_package(args.base, args.expected_source, args.expected_manifest, args.expected_exe, repo)
    if not verified['passed']:
        raise ValueError(json.dumps(verified['errors']))
    if subprocess.check_output(['git', 'rev-parse', args.data_checkpoint+'^{commit}'], cwd=repo, text=True).strip() != args.data_commit:
        raise ValueError('Data checkpoint does not identify the data commit')
    replacements = {}
    for filename in ('initial.json', 'provenance.json'):
        source = repo/'app/assets/retirement-pension'/filename
        frozen = subprocess.check_output(['git', 'show', args.data_commit+':app/assets/retirement-pension/'+filename], cwd=repo)
        if source.read_bytes() != frozen:
            raise ValueError('Working data differs from its checkpoint')
        replacements['program/pension-data/'+filename] = source
    output = args.output.resolve()
    base = args.base.resolve()
    if output == base or output in base.parents or base in output.parents:
        raise ValueError('Candidate must be separate from its source package')
    output.mkdir(parents=True, exist_ok=False)
    manifest = json.loads((base/'manifest.json').read_text(encoding='utf-8-sig'))
    records = manifest['files'] + manifest.get('auxiliaryFiles', [])
    for record in records:
        target = checks.inside(output, record['path'])
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(checks.inside(base, record['path']), target)
    for name, source in replacements.items():
        target = checks.inside(output, name)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
    candidate = copy.deepcopy(manifest)
    candidate.update(scope='Issue101 internal pension wage data correction; executable remains the accepted report-center build',
                     parentPackageManifestSha256=args.expected_manifest,
                     dataSourceCommit=args.data_commit, dataSourceCheckpoint=args.data_checkpoint,
                     pensionUserAccepted=False, runtimeVerification='Pending external fixed-identity verification')
    candidate['dataReplacements'] = []
    for name in replacements:
        path = checks.inside(output, name)
        record = {'path': name, 'bytes': path.stat().st_size, 'sha256': checks.sha(path)}
        candidate['files'] = [r for r in candidate['files'] if r['path'] != name] + [record]
        candidate['dataReplacements'].append(record)
    candidate['files'].sort(key=lambda r: r['path'])
    (output/'manifest.json').write_text(json.dumps(candidate, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print(json.dumps({'package': str(output), 'runtimeSource': args.expected_source,
                      'dataSource': args.data_commit, 'manifestSha256': checks.sha(output/'manifest.json'),
                      'exeSha256': checks.sha(output/'program/caishui-ui-shell.exe'),
                      'dataReplacements': candidate['dataReplacements']}, ensure_ascii=True))


if __name__ == '__main__':
    main()
