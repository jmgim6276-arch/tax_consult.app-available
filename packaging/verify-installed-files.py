"""Runs with the bundled Python; checks the installed manifest and real reports."""
import argparse
import ctypes
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import zipfile
import xml.etree.ElementTree as ET


parser = argparse.ArgumentParser()
parser.add_argument('--program', type=Path, required=True)
parser.add_argument('--reports', type=Path)
parser.add_argument('--result', type=Path, required=True)
args = parser.parse_args()
root = args.program.resolve()
manifest = json.loads((root / 'package-manifest.json').read_text(encoding='utf-8'))
result = {'manifestFiles': 0, 'pptx': [], 'html': [], 'pdfWorker': False}
import contourpy, kiwisolver, matplotlib
kernel = ctypes.WinDLL('kernel32', use_last_error=True)
kernel.GetModuleHandleW.argtypes = [ctypes.c_wchar_p]
kernel.GetModuleHandleW.restype = ctypes.c_void_p
kernel.GetModuleFileNameW.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_uint]
for name in ('msvcp140.dll', 'vcruntime140.dll'):
    handle = kernel.GetModuleHandleW(name)
    assert handle, 'PPT native runtime not loaded: ' + name
    buffer = ctypes.create_unicode_buffer(32768)
    assert kernel.GetModuleFileNameW(handle, buffer, len(buffer))
    assert Path(buffer.value).resolve() == (root / 'runtime/python' / name).resolve(), 'PPT runtime loaded outside package: ' + name
result['bundledMicrosoftRuntime'] = True
for relative, expected in manifest['files'].items():
    path = (root / relative).resolve()
    path.relative_to(root)  # Raises for a manifest path outside the installation.
    assert path.is_file(), 'Missing installed file: ' + relative
    actual = hashlib.sha256(path.read_bytes()).hexdigest()
    assert actual == expected, 'Changed installed file: ' + relative
    result['manifestFiles'] += 1
# An actual PDFium worker round-trip with a synthetic one-page PDF.
pdf = args.result.parent / 'synthetic-worker.pdf'
objects = [b'<< /Type /Catalog /Pages 2 0 R >>',
           b'<< /Type /Pages /Kids [3 0 R] /Count 1 >>',
           b'<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F1 4 0 R >> >> /Contents 5 0 R >>',
           b'<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>']
stream = b'BT /F1 16 Tf 72 700 Td (CAISHUI_INSTALL_CHECK) Tj ET'
objects.append(b'<< /Length ' + str(len(stream)).encode() + b' >>\nstream\n' + stream + b'\nendstream')
data = bytearray(b'%PDF-1.4\n'); offsets = [0]
for index, obj in enumerate(objects, 1):
    offsets.append(len(data)); data.extend(str(index).encode() + b' 0 obj\n' + obj + b'\nendobj\n')
xref = len(data); data.extend(b'xref\n0 6\n0000000000 65535 f \n')
for offset in offsets[1:]:
    data.extend(('%010d 00000 n \n' % offset).encode())
data.extend(b'trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n' + str(xref).encode() + b'\n%%EOF\n')
pdf.write_bytes(data)
request = {'schemaVersion': 1, 'requestId': 'installer-verification', 'path': str(pdf)}
native = root / 'runtime' / 'native64'
parser = (native if native.is_dir() else root) / 'pdf-parser.exe'
worker = subprocess.run([str(parser)], input=json.dumps(request).encode(),
                        stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=30,
                        cwd=str(args.result.parent))
assert worker.returncode == 0, 'PDF worker failed'
response = json.loads(worker.stdout)
assert 'CAISHUI_INSTALL_CHECK' in json.dumps(response), 'PDF text was not extracted'
result['pdfWorker'] = True
if args.reports:
    report_result = json.loads(args.reports.read_text(encoding='utf-8'))
    assert report_result['status'] == 'passed'
    assert len(report_result['reports']) == 4
    for report in report_result['reports']:
        path = Path(report['path'])
        if report['format'] == 'pptx':
            from pptx import Presentation
            presentation = Presentation(str(path))
            assert len(presentation.slides) >= 10
            with zipfile.ZipFile(path) as archive:
                assert archive.testzip() is None
                for name in archive.namelist():
                    if name.endswith(('.xml', '.rels')):
                        ET.fromstring(archive.read(name))
            result['pptx'].append({'type': report['type'], 'slides': len(presentation.slides)})
        else:
            text = path.read_text(encoding='utf-8')
            assert '<html' in text.lower() and (path.parent / 'assets').is_dir()
            assert len(list((path.parent / 'assets').rglob('*'))) > 10
            result['html'].append(report['type'])
result['status'] = 'passed'
args.result.write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
print(json.dumps(result, ensure_ascii=True))
