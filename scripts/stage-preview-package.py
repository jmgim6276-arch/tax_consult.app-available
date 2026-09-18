"""Issue #10: stage only approved program, runtime, template and library files.

No reports, account state, logs, source snapshots or legacy installation trees
are copied. A new output directory is required; this script never deletes one.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess


def digest(path):
    return hashlib.file_digest(path.open('rb'), 'sha256').hexdigest()


def relative_file(root, name):
    path = Path(name)
    if path.is_absolute() or '..' in path.parts or ':' in name or '\\' in name:
        raise ValueError('Invalid relative asset path')
    resolved = (root / path).resolve()
    if not resolved.is_relative_to(root.resolve()) or not resolved.is_file():
        raise ValueError('Missing or escaping asset: ' + name)
    return resolved


def copy(source, destination):
    if source.is_symlink() or not source.is_file():
        raise ValueError('Only regular files may be packaged: ' + source.name)
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, destination)


def stage(args):
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=False)
    for name in ('caishui-ui-shell.exe', 'excel-parser.exe', 'pdf-parser.exe', 'pdfium.dll'):
        copy(args.program / name, output / name)
    environment = os.environ.copy()
    environment['PATH'] = str(args.mingw / 'bin') + os.pathsep + str(args.qt / 'bin') + os.pathsep + environment['PATH']
    subprocess.run([str(args.qt / 'bin/windeployqt.exe'), '--release', '--compiler-runtime',
                    '--no-translations', str(output / 'caishui-ui-shell.exe')], env=environment, check=True)
    # Matplotlib, python-pptx and their pinned binary dependencies are installed
    # from public wheels in a fresh official embeddable Python distribution.
    for source in args.runtime.rglob('*'):
        if not source.is_file():
            continue
        relative = source.relative_to(args.runtime)
        if '__pycache__' in relative.parts or 'bin' in relative.parts or source.suffix == '.pyc':
            continue
        if source.name in ('uv_cache.json', 'uv_build.json', 'uv_install.json', 'direct_url.json'):
            continue
        copy(source, output / 'runtime/python' / relative)
    for name in ('msvcp140.dll', 'vcruntime140.dll'):
        if not (output / 'runtime/python' / name).is_file():
            raise ValueError('PPT runtime requires an app-local x86 Microsoft C++ runtime: ' + name)
    for component in json.loads((args.repo / 'packaging/msvc-runtime-files.json').read_text(encoding='utf-8')):
        if digest(output / 'runtime/python' / component['name']) != component['sha256']:
            raise ValueError('Microsoft runtime differs from the verified distribution manifest')
    for kind in ('cw', 'sw'):
        for theme in ('commercial', 'dark', 'red', 'green', 'white'):
            name = kind + '_' + theme + '.pptx'
            copy(args.templates / name, output / 'templates/ppt' / name)
    # Embedded Python does not need to write bytecode into the installed tree.
    (output / 'runtime/python/Lib/site-packages/sitecustomize.py').write_text(
        'import sys\nsys.dont_write_bytecode = True\n', encoding='ascii')
    original = json.loads((args.library / 'index.json').read_text(encoding='utf-8-sig'))
    fields = ('id', 'title', 'collection', 'group', 'category', 'path', 'preview', 'format', 'status', 'scenarios', 'note')
    entries = [{key: entry[key] for key in fields if key in entry} for entry in original['entries']]
    files = {}
    for entry in entries:
        if entry['status'] != 'ready':
            raise ValueError('This preview requires a complete readable library')
        for field in ('path', 'preview'):
            name = entry.get(field)
            if not name or name in files:
                continue
            source = relative_file(args.library, name)
            actual = digest(source)
            if original['files'].get(name) != actual:
                raise ValueError('Library asset differs from approved hash manifest: ' + name)
            copy(source, output / 'library' / name)
            files[name] = actual
    index = {'schemaVersion': 1, 'entries': entries,
             'relatedCategories': original.get('relatedCategories', {}), 'files': files}
    (output / 'library/index.json').write_text(json.dumps(index, ensure_ascii=False, indent=2), encoding='utf-8')
    assert sum(e['collection'] == 'articles' for e in entries) == 149
    assert sum(e['collection'] == 'contracts' for e in entries) == 1506
    # PDFium notices were obtained with the exact deployed binary distribution.
    for source in args.pdf_notices.rglob('*'):
        if source.is_file():
            copy(source, output / 'third-party/pdfium' / source.relative_to(args.pdf_notices))
    for source in args.notices.rglob('*'):
        if source.is_file():
            copy(source, output / 'third-party' / source.relative_to(args.notices))
    copy(args.repo / 'packaging/preview-user-guide.txt', output / '使用说明.txt')
    copy(args.repo / 'packaging/ppt-requirements.txt', output / 'third-party/ppt-requirements.txt')
    copy(args.repo / 'packaging/msvc-runtime-notice.txt', output / 'third-party/msvc/NOTICE.txt')
    copy(args.repo / 'packaging/msvc-runtime-files.json', output / 'third-party/msvc/runtime-files.json')
    # The installer writes ASCII relative runtime paths; moving the install is safe.
    (output / 'qt.conf').write_text('[Paths]\nPrefix=.\nPlugins=.\n', encoding='ascii')
    forbidden = {'syylog', '.git', '.scratch', 'libxl.dll', 'legacy-ppt.ini'}
    for source in output.rglob('*'):
        if any(part.lower() in forbidden for part in source.relative_to(output).parts):
            raise ValueError('Excluded file in payload: ' + source.name)
    manifest = {p.relative_to(output).as_posix(): digest(p) for p in sorted(output.rglob('*')) if p.is_file()}
    receipt = {'schemaVersion': 1, 'version': '0.1.1-preview.20260914',
               'articles': 149, 'contracts': 1506, 'libraryFiles': len(files),
               'fileCount': len(manifest), 'files': manifest}
    (output / 'package-manifest.json').write_text(json.dumps(receipt, ensure_ascii=False, indent=2), encoding='utf-8')
    print(json.dumps({key: value for key, value in receipt.items() if key != 'files'}, ensure_ascii=False))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('repo', 'program', 'runtime', 'templates', 'library', 'output', 'qt', 'mingw', 'pdf-notices', 'notices'):
        parser.add_argument('--' + name, type=Path, required=True)
    stage(parser.parse_args())
