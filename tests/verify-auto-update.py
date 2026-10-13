"""Issue #10: real Windows installation, Qt update/locking/PPT/rollback rehearsal.

Only synthetic fixtures are used. The install directory must be new. Test reports
use the product's configured local output path; their paths remain in local evidence.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import time


def read(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def execute(command, log, environment, expected=0, timeout=300):
    result = subprocess.run([str(p) for p in command], env=environment, capture_output=True, timeout=timeout)
    log.write_bytes(result.stdout + result.stderr)
    if result.returncode != expected:
        raise AssertionError(f'{log.name}: expected exit {expected}, actual {result.returncode}')
    return result


def main(args):
    root = args.install.resolve()
    evidence = args.evidence.resolve()
    workbook = args.workbook.resolve()
    if root.exists() or evidence.exists():
        raise ValueError('Install and evidence directories must both be new')
    evidence.mkdir(parents=True)
    environment = os.environ.copy()
    environment['PATH'] = os.environ['SystemRoot'] + '\\System32;' + os.environ['SystemRoot']
    environment['QT_QPA_PLATFORM'] = 'offscreen'
    for name in list(environment):
        if name.startswith(('SYY_', 'PYTHON', 'QT_PLUGIN', 'QML')):
            environment.pop(name, None)
    outcome = {'cleanWindowsMachineTested': False, 'developmentToolsRemovedFromPath': True,
               'productionFeedConnected': False, 'status': 'running'}

    def record(step):
        outcome[step] = 'passed'
        (evidence / 'result.json').write_text(json.dumps(outcome, indent=2), encoding='utf-8')
        print(step + ': passed', flush=True)

    execute([args.installer, '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', '/DIR=' + str(root),
             '/LOG=' + str(evidence / 'install.log')], evidence / 'installer-process.log', environment)
    launcher = root / 'Launcher.exe'
    state_file = root / 'state/current.json'
    assert read(state_file)['active']['version'] == '0.2.0.914'
    record('installation')
    sentinel = root / '客户保留文件.txt'
    sentinel.write_text('Synthetic local customer-owned content; never uploaded.', encoding='utf-8')
    original_hash = hashlib.sha256(sentinel.read_bytes()).hexdigest()
    v1 = root / 'versions/preview-1/caishui-ui-shell.exe'
    execute([v1, '--update-health-check', '0.2.0.914'], evidence / 'health-v1.log', environment, timeout=45)
    execute([v1, '--verify-install', workbook, evidence / 'reports-v1.json'], evidence / 'verify-v1.log', environment)
    assert read(evidence / 'reports-v1.json')['status'] == 'passed'
    record('v1_analysis_and_four_reports')

    # Run the real GUI offscreen. Its own UpdateClient must stage V2 without a
    # test calling stage. The direct application lock must refuse activation.
    with (evidence / 'ui.log').open('wb') as log:
        app = subprocess.Popen([str(v1)], env=environment, stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 180
            while time.monotonic() < deadline:
                assert app.poll() is None, 'Qt application exited during update'
                if read(state_file)['staged'] is not None:
                    break
                time.sleep(0.25)
            else:
                raise AssertionError('Qt did not automatically stage the update')
            assert read(state_file)['active']['version'] == '0.2.0.914'
            execute([launcher, 'apply'], evidence / 'apply-while-running.log', environment, expected=1)
            record('gui_background_download_and_running_lock')
        finally:
            # This is our idle synthetic/offscreen application, with no report job.
            app.terminate()
            app.wait(timeout=10)

    execute([launcher, 'launch', '--verify-install', workbook, evidence / 'reports-v2.json'],
            evidence / 'launcher-v2.log', environment)
    assert read(state_file)['active']['version'] == '0.2.1.914'
    assert read(state_file)['previous']['version'] == '0.2.0.914'
    assert read(evidence / 'reports-v2.json')['status'] == 'passed'
    record('next_launch_upgrades_and_exports_four_reports')
    shutil.copy2(args.bad_feed / 'feed.json', root / 'preview-feed/feed.json')
    execute([launcher, 'stage'], evidence / 'bad-stage.log', environment)
    execute([launcher, 'apply'], evidence / 'bad-apply.log', environment, expected=1)
    state = read(state_file)
    assert state['active']['version'] == '0.2.1.914'
    assert state['pending'] is None and state['staged'] is None
    assert 'preview-bad' in state['rejected']
    record('signed_but_unhealthy_release_recovers')
    execute([launcher, 'rollback'], evidence / 'rollback.log', environment)
    assert read(state_file)['active']['version'] == '0.2.0.914'
    assert read(state_file)['highest_sequence'] == 3
    assert hashlib.sha256(sentinel.read_bytes()).hexdigest() == original_hash
    record('manual_rollback_and_customer_file_preservation')

    # Real installer uninstall must remove downloaded official files as well.
    execute([root / 'unins000.exe', '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART',
             '/LOG=' + str(evidence / 'uninstall.log')], evidence / 'uninstall-process.log', environment)
    assert not launcher.exists()
    assert not (root / 'versions/preview-2/caishui-ui-shell.exe').exists()
    assert not (root / 'versions/preview-bad/caishui-ui-shell.exe').exists()
    assert hashlib.sha256(sentinel.read_bytes()).hexdigest() == original_hash
    for name in ('reports-v1.json', 'reports-v2.json'):
        for report in read(evidence / name)['reports']:
            assert Path(report['path']).is_file(), 'Uninstall removed an exported customer report'
    record('uninstall_preserves_customer_files_and_reports')
    outcome['status'] = 'passed'
    (evidence / 'result.json').write_text(json.dumps(outcome, indent=2), encoding='utf-8')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('installer', 'install', 'evidence', 'workbook', 'bad-feed'):
        parser.add_argument('--' + name, type=Path, required=True)
    main(parser.parse_args())
