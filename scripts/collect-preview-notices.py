"""Collect public dependency notices without embedding developer paths."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import urllib.request


parser = argparse.ArgumentParser()
parser.add_argument('--repo', type=Path, required=True)
parser.add_argument('--output', type=Path, required=True)
args = parser.parse_args()
args.output.mkdir(parents=True, exist_ok=True)
urls = {
    'qt/LICENSE.LGPLv3': 'https://raw.githubusercontent.com/qt/qtbase/v5.9.0/LICENSE.LGPLv3',
    'qt/LICENSE.GPLv3': 'https://raw.githubusercontent.com/qt/qtbase/v5.9.0/LICENSE.GPLv3',
    'qt/LICENSE.FDL': 'https://raw.githubusercontent.com/qt/qtbase/v5.9.0/LICENSE.FDL',
    'gcc/COPYING.RUNTIME': 'https://raw.githubusercontent.com/gcc-mirror/gcc/releases/gcc-5.3.0/COPYING.RUNTIME',
    'gcc/COPYING3': 'https://raw.githubusercontent.com/gcc-mirror/gcc/releases/gcc-5.3.0/COPYING3',
}
for relative, url in urls.items():
    output = args.output / relative
    output.parent.mkdir(parents=True, exist_ok=True)
    if not output.exists():
        with urllib.request.urlopen(url, timeout=60) as response:
            output.write_bytes(response.read())
metadata = json.loads(subprocess.check_output(
    ['cargo', 'metadata', '--locked', '--offline', '--format-version', '1',
     '--filter-platform', 'x86_64-pc-windows-msvc'], cwd=args.repo / 'excel-parser', text=True))
packages = []
for package in metadata['packages']:
    if not package.get('source'):
        continue
    root = Path(package['manifest_path']).parent
    target = args.output / 'excel-parser' / (package['name'] + '-' + package['version'])
    candidates = [p for p in root.iterdir() if p.is_file() and p.name.upper().startswith(('LICENSE', 'COPYING', 'COPYRIGHT', 'UNLICENSE'))]
    if package.get('license_file'):
        candidates.append(root / package['license_file'])
    if not candidates:
        raise RuntimeError('Missing dependency notice: ' + package['name'])
    for source in candidates:
        target.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target / source.name)
    packages.append({'name': package['name'], 'version': package['version'],
                     'license': package.get('license'), 'repository': package.get('repository')})
(args.output / 'excel-parser-dependencies.json').write_text(json.dumps(packages, indent=2), encoding='utf-8')
(args.output / 'README.txt').write_text(
    'Third-party components for the customer validation build\n\n'
    'Qt 5.9.0: dynamically linked, unmodified deployed DLLs and plugins.\n'
    'Qt source: https://download.qt.io/archive/qt/5.9/5.9.0/single/\n'
    'Qt build instructions: https://doc.qt.io/archives/qt-5.9/windows-building.html\n'
    'The application loads adjacent Qt DLLs; no installer hash check prevents replacement.\n'
    'MinGW GCC 5.3 runtime sources: https://ftp.gnu.org/gnu/gcc/gcc-5.3.0/\n'
    'PDFium and bundled third-party notices: pdfium/\n'
    'Calamine worker dependency notices: excel-parser/\n'
    'CPython 3.8.10: runtime/python/LICENSE.txt and its official embedded distribution.\n'
    'https://www.python.org/ftp/python/3.8.10/python-3.8.10-embed-win32.zip\n'
    'PPT dependency notices: runtime/python/Lib/site-packages/*.dist-info\n'
    'Versions: ppt-requirements.txt. Packages obtained from https://pypi.org/simple\n'
    'HTML chart/font/style licenses are also exported beside each generated report.\n', encoding='utf-8')
print(json.dumps({'cargoPackagesWithNotices': len(packages), 'upstreamLicenseTexts': len(urls)}))
