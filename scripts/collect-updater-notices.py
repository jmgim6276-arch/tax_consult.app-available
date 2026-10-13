"""Copy dependency license notices from a Cargo metadata snapshot, not source/data."""
import argparse
import json
from pathlib import Path
import shutil


def main(args):
    raw = args.metadata.read_bytes()
    metadata = json.loads(raw.decode('utf-16' if raw.startswith((b'\xff\xfe', b'\xfe\xff')) else 'utf-8-sig'))
    args.output.mkdir(parents=True, exist_ok=False)
    notices = ['Caishui independent updater: third-party dependency notices.',
               'Some listed dependencies are build-only or platform-specific.', '']
    for package in sorted(metadata['packages'], key=lambda p: p['name']):
        if package['source'] is None:
            continue
        name = package['name'] + '-' + package['version']
        root = Path(package['manifest_path']).parent
        notices += [name, 'License: ' + (package['license'] or 'see license file'),
                    'Source: ' + (package['repository'] or package['source'])]
        candidates = [p for p in root.iterdir() if p.is_file() and p.name.upper().startswith(('LICENSE', 'COPYING', 'NOTICE', 'COPYRIGHT'))]
        if package.get('license_file'):
            path = root / package['license_file']
            if path.is_file() and path not in candidates:
                candidates.append(path)
        for source in candidates:
            destination = args.output / name / source.name
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source, destination)
        notices.append('')
    (args.output / 'THIRD-PARTY-NOTICES.txt').write_text('\n'.join(notices), encoding='utf-8')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--metadata', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    main(parser.parse_args())
