"""Issue #39: verify a staged internal program with bundled dependencies.

Use only an anonymized synthetic financial workbook. This is a local host check,
not a clean-Windows, production account, or business-rule approval certificate.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess


def digest(path):
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest()


def verify(args):
    root = args.package.resolve()
    evidence = args.evidence.resolve()
    workbook = args.workbook.resolve()
    if evidence.exists() or not workbook.is_file():
        raise ValueError('Require a new evidence directory and an existing synthetic workbook')
    if (root / 'STAGING_INCOMPLETE.txt').exists():
        raise ValueError('Package staging is incomplete')
    manifest = json.loads((root / 'manifest.json').read_text(encoding='utf-8'))
    for entry in manifest['files']:
        relative = Path(entry['path'])
        path = root / relative
        if relative.is_absolute() or not path.resolve().is_relative_to(root):
            raise ValueError('Manifest path escapes package')
        if not path.is_file() or digest(path).lower() != entry['sha256'].lower():
            raise ValueError('Package file missing or changed: ' + entry['path'])
    evidence.mkdir(parents=True)
    outcome = {'sourceCommit': manifest['sourceCommit'], 'graphicsProfile': manifest['graphicsProfile'],
               'manifestSha256': digest(root / 'manifest.json'), 'fileHashes': 'passed',
               'cleanWindowsTested': False, 'developmentToolsRemovedFromPath': True,
               'qtPlatform': args.platform,
               'productionAccountTested': False, 'networkDisconnected': False, 'status': 'running'}

    def save():
        (evidence / 'result.json').write_text(json.dumps(outcome, indent=2), encoding='utf-8')

    environment = os.environ.copy()
    for name in list(environment):
        if name.upper().startswith(('SYY_', 'PYTHON', 'QT_', 'QML')):
            environment.pop(name)
    environment['PATH'] = os.environ['SystemRoot'] + '\\System32;' + os.environ['SystemRoot']
    environment['QT_QPA_PLATFORM'] = args.platform
    environment['QT_DEBUG_PLUGINS'] = '1'
    environment['QT_LOGGING_TO_CONSOLE'] = '1'
    environment['QT_FORCE_STDERR_LOGGING'] = '1'
    application = root / 'program/caishui-ui-shell.exe'
    steps = [('health', [str(application), '--update-health-check', '0.2.0.914'])]
    if not args.account_gated:
        steps.append(('four-reports', [str(application), '--verify-install', str(workbook),
                                       str(evidence / 'reports.json')]))
    save()
    for step, command in steps:
        result = subprocess.run(command, cwd=evidence, env=environment, capture_output=True,
                                timeout=600, creationflags=subprocess.CREATE_NO_WINDOW)
        (evidence / (step + '.log')).write_bytes(result.stdout + result.stderr)
        outcome[step + 'ExitCode'] = result.returncode
        if result.returncode != 0:
            outcome['status'] = 'failed'
            outcome['failedStep'] = step
            save()
            raise RuntimeError(f'{step} failed with exit {result.returncode}; see local evidence')
        if step == 'health':
            log = (result.stdout + result.stderr).lower()
            plugin = ('q' + args.platform + '.dll').encode('ascii')
            if not any(b'loaded library' in line and plugin in line for line in log.splitlines()):
                outcome['status'] = 'failed'
                outcome['failedStep'] = 'platform-plugin-evidence'
                save()
                raise AssertionError('Expected Qt platform plugin load was not recorded')
        print(step + ': passed', flush=True)
        save()
    if args.account_gated:
        outcome['reportOutputs'] = 'not_run_account_gate_requires_approved_login'
        outcome['status'] = 'passed_hash_and_health_only'
        save()
        print('Account-gated package hashes and health passed; reports and login are untested.', flush=True)
        return
    reports = json.loads((evidence / 'reports.json').read_text(encoding='utf-8'))
    expected = {(kind, format_) for kind in ('financial', 'tax') for format_ in ('html', 'pptx')}
    if reports['status'] != 'passed' or {(r['type'], r['format']) for r in reports['reports']} != expected:
        raise AssertionError('Four required report outputs were not verified')
    outcome['articles'] = reports['articles']
    outcome['contracts'] = reports['contracts']
    outcome['status'] = 'passed'
    save()
    print('Bundled program verification passed; clean Windows and production scope remain separate.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('package', 'evidence', 'workbook'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--platform', choices=('windows', 'offscreen'), default='windows')
    parser.add_argument('--account-gated', action='store_true',
                        help='Check hashes and headless health; do not run the unauthenticated report command')
    verify(parser.parse_args())
