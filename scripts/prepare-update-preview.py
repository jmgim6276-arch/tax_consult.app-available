"""Issue #10: create an isolated local-source update rehearsal from curated assets.

The secret signing file is outside the repository and is never copied into output.
Only the previous approved inventory is read; installed/customer data is not scanned.
"""
import argparse
import base64
import hashlib
import json
from pathlib import Path
import shutil
import subprocess


def digest(path):
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest()


def run(*args):
    subprocess.run([str(arg) for arg in args], check=True)


def main(args):
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=False)
    receipt = json.loads((args.baseline / 'package-manifest.json').read_text(encoding='utf-8-sig'))
    payload = output / 'payload'
    payload.mkdir()
    for name, expected in receipt['files'].items():
        relative = Path(name)
        if relative.is_absolute() or '..' in relative.parts or ':' in name or '\\' in name:
            raise ValueError('Invalid curated path')
        source = args.baseline / relative
        if source.is_symlink() or digest(source) != expected:
            raise ValueError('Baseline verification failed: ' + name)
        target = payload / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
    ini = '[runtime]\npythonPath=runtime/python/python.exe\ntemplateDirectory=templates/ppt\ntimeoutMs=120000\n[themes]\nfinancial=commercial\ntax=commercial\n'
    (payload / 'legacy-ppt.ini').write_text(ini, encoding='ascii')
    receipt['files']['legacy-ppt.ini'] = digest(payload / 'legacy-ppt.ini')
    # The updater probes QApplication without opening a window. windeployqt's
    # default GUI deployment includes qwindows only; explicitly ship this plugin.
    offscreen = args.qt_platforms / 'qoffscreen.dll'
    shutil.copy2(offscreen, payload / 'platforms/qoffscreen.dll')
    receipt['files']['platforms/qoffscreen.dll'] = digest(payload / 'platforms/qoffscreen.dll')
    install = output / 'install'
    (install / 'versions').mkdir(parents=True)
    (install / 'manifests').mkdir()
    (install / 'state').mkdir()
    shutil.copy2(args.launcher, install / 'Launcher.exe')
    # Publisher does not accept arbitrary trees: it rechecks this curated manifest.
    for sequence, version, executable in [(1, '0.2.0.914', args.v1), (2, '0.2.1.914', args.v2)]:
        shutil.copy2(executable, payload / 'caishui-ui-shell.exe')
        receipt['files']['caishui-ui-shell.exe'] = digest(payload / 'caishui-ui-shell.exe')
        (payload / 'package-manifest.json').write_text(json.dumps(receipt, ensure_ascii=False), encoding='utf-8')
        feed = output / ('feed-v' + str(sequence))
        run(args.publisher, 'publish', payload, feed, args.secret, 'local-preview-20260914', sequence,
            'preview-' + str(sequence), version, 'local-preview')
        if sequence == 1:
            version_dir = install / 'versions/preview-1'
            shutil.copytree(payload, version_dir, ignore=shutil.ignore_patterns('package-manifest.json'))
            shutil.copy2(feed / 'feed.json', install / 'manifests/preview-1.json')
            shutil.copy2(feed / 'initial-state.json', install / 'state/current.json')
            config = json.loads((feed / 'update-config.json').read_text(encoding='utf-8'))
            config['feed'] = 'local:preview-feed'
            (install / 'update-config.json').write_text(json.dumps(config, indent=2), encoding='utf-8')
    # A complete production feed is retained above. The self-contained rehearsal
    # includes changed blobs only; its one supported baseline is the packaged V1.
    local_feed = install / 'preview-feed'
    (local_feed / 'blobs').mkdir(parents=True)
    old = json.loads(base64.b64decode(json.loads((output / 'feed-v1/feed.json').read_text())['payload']))
    new = json.loads(base64.b64decode(json.loads((output / 'feed-v2/feed.json').read_text())['payload']))
    previous = {f['sha256'] for f in old['files']}
    changes = [f for f in new['files'] if f['sha256'] not in previous]
    for asset in changes:
        shutil.copy2(output / 'feed-v2/blobs' / asset['sha256'], local_feed / 'blobs' / asset['sha256'])
    shutil.copy2(output / 'feed-v2/feed.json', local_feed / 'feed.json')
    # Add a deliberately unhealthy but correctly signed version for developer
    # rollback tests. It is excluded from the customer's installer.
    run(args.publisher, 'publish', payload, output / 'feed-bad', args.secret, 'local-preview-20260914',
        3, 'preview-bad', '9.9.9.9', 'local-preview')
    result = {'initialVersion': '0.2.0.914', 'updatedVersion': '0.2.1.914',
              'fileCount': len(new['files']), 'changedFiles': len(changes),
              'downloadBytes': sum(f['size'] for f in changes), 'productionFeedConnected': False}
    (output / 'preview-receipt.json').write_text(json.dumps(result, indent=2), encoding='utf-8')
    print(json.dumps(result))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('baseline', 'v1', 'v2', 'launcher', 'publisher', 'secret', 'output', 'qt-platforms'):
        parser.add_argument('--' + name, required=True, type=Path)
    main(parser.parse_args())
