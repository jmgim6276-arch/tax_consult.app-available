"""Issue #39: stage a new internal candidate from hashed delivery dependencies."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import shutil


LAUNCHER = b'@echo off\r\ncd /d "%~dp0program"\r\nstart "" "caishui-ui-shell.exe"\r\n'


def digest(path):
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest()


def stage(args):
    base = args.base.resolve()
    output = args.output.resolve()
    if output.exists():
        raise ValueError('Output must be a new directory')
    if not re.fullmatch('[0-9a-f]{40}', args.source_commit):
        raise ValueError('A full source commit is required')
    manifest = json.loads((base / 'manifest.json').read_text(encoding='utf-8-sig'))
    sources = {}
    names = set()
    excluded = []
    # Qt 5.9 windeployqt supports --no-angle --no-opengl-sw
    # --no-system-d3d-compiler. Current QWidget surfaces use raster painting.
    optional_graphics = {'program/d3dcompiler_47.dll', 'program/libegl.dll',
                        'program/libglesv2.dll', 'program/opengl32sw.dll'}
    for entry in manifest['files']:
        name = entry['path']
        relative = Path(name)
        if relative.is_absolute() or '..' in relative.parts or ':' in name or '\\' in name:
            raise ValueError('Unsafe manifest path')
        if not relative.parts or relative.parts[0] != 'program':
            continue
        if name.lower() in names:
            raise ValueError('Duplicate manifest path')
        names.add(name.lower())
        source = base / relative
        if name == 'program/caishui-ui-shell.exe':
            source = args.application.resolve()
        else:
            if name == 'program/excel-parser.exe' and not source.is_file():
                source = args.excel_worker.resolve()
            elif not source.resolve().is_relative_to(base):
                raise ValueError('Dependency escapes base directory')
            if digest(source).lower() != entry['sha256'].lower():
                raise ValueError('Dependency hash mismatch: ' + name)
        if not source.is_file() or source.is_symlink():
            raise ValueError('Regular file required: ' + name)
        if args.raster_widgets and name.lower() in optional_graphics:
            excluded.append({'path': name, 'reason': 'Unused optional OpenGL/ANGLE runtime'})
            continue
        sources[name] = source
    for name in ('caishui-ui-shell.exe', 'excel-parser.exe', 'pdf-parser.exe', 'pdfium.dll',
                 'library/index.json', 'runtime/python/python.exe', 'legacy-ppt.ini'):
        if 'program/' + name not in sources:
            raise ValueError('Required dependency absent: ' + name)
    output.mkdir(parents=True)
    incomplete = output / 'STAGING_INCOMPLETE.txt'
    incomplete.write_text('Staging has not completed. Do not distribute or use as a verified package.\n', encoding='utf-8')
    files = []
    for name, source in sources.items():
        target = output / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        files.append({'path': name, 'bytes': target.stat().st_size, 'sha256': digest(target)})
    launcher = output / 'START.cmd'
    launcher.write_bytes(LAUNCHER)
    files.append({'path': 'START.cmd', 'bytes': launcher.stat().st_size,
                  'sha256': digest(launcher)})
    result = {'schemaVersion': 1, 'scope': 'internal validation only',
              'sourceCommit': args.source_commit, 'baseSourceCommit': manifest['sourceCommit'],
              'baseManifestSha256': digest(base / 'manifest.json'),
              'graphicsProfile': 'raster-widgets' if args.raster_widgets else 'original-delivery',
              'excludedOptionalFiles': excluded,
              'cleanWindowsTested': False, 'files': files}
    (output / 'manifest.json').write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
    incomplete.unlink()
    print(f'Staged {len(files)} verified files in {output}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', type=Path, required=True)
    parser.add_argument('--application', type=Path, required=True)
    parser.add_argument('--excel-worker', type=Path, required=True)
    parser.add_argument('--source-commit', required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--raster-widgets', action='store_true',
                        help='Omit optional OpenGL/ANGLE libraries for this QWidget-only application')
    stage(parser.parse_args())
