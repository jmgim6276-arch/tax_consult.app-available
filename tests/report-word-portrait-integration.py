"""Exercise actual appendix presentation -> native writer, including blank formulas."""
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET
from zipfile import ZipFile

root = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('appendix', root / 'app/report-center-appendix.py')
appendix = importlib.util.module_from_spec(spec)
spec.loader.exec_module(appendix)
writer = Path(sys.argv[1]).resolve()
w = '{http://schemas.openxmlformats.org/wordprocessingml/2006/main}'
cases = 0
with tempfile.TemporaryDirectory() as directory:
    folder = Path(directory)
    for title in ['余额表', '账套名称:测试', '编制单位：测试', '业务科目余额表', '普通账套名称:测试']:
        for origin in ['blank', 'metadata-formula', 'worker-formula', 'nonempty']:
            cells = [dict(row=1, column=1, text=title), dict(row=1, column=2, text='0' if origin == 'nonempty' else '')]
            sheet = dict(name='测试', lastRow=1, lastColumn=2, cells=cells)
            metadata = {}
            if origin == 'metadata-formula':
                metadata = {'测试': dict(cells={'B1': dict(formula='""', cached=True)})}
            if origin == 'worker-formula':
                sheet['presentation'] = dict(formulas=[dict(row=1, column=2, formula='""', cached=True)])
            blocks = []
            html, _ = appendix.render(dict(sheets=[sheet]), metadata, native=blocks)
            snapshot = dict(schemaVersion=1, cover={}, sections=[dict(id='appendix', title='附件', blocks=blocks)])
            source, target = folder / f'{cases}.json', folder / f'{cases}.docx'
            source.write_text(json.dumps(snapshot, ensure_ascii=False), encoding='utf-8')
            subprocess.run([str(writer), str(source), str(target)], check=True, capture_output=True)
            document = ET.fromstring(ZipFile(target).read('word/document.xml'))
            table = document.find('.//' + w + 'tbl')
            rows = table.findall(w + 'tr')
            expected_merge = origin == 'blank' and title in ['余额表', '账套名称:测试', '编制单位：测试']
            assert len(rows[1].findall(w + 'tc')) == (2 if expected_merge else 3), (title, origin)
            # All original values including each blank coordinate are recoverable.
            actual = []
            for cell in rows[1].findall(w + 'tc'):
                actual.append(''.join(n.text or '' for n in cell.iter(w + 't')))
                span = cell.find(w + 'tcPr/' + w + 'gridSpan')
                if span is not None:
                    actual.extend([''] * (int(span.get(w + 'val')) - 1))
            assert actual == ['1', title, '0' if origin == 'nonempty' else '']
            if 'formula' in origin:
                native = next(b for b in blocks if b['kind'] == 'table')
                assert native['rows'][1][2]['mergeProtected'] is True
                assert 'mergeProtected' not in html
            cases += 1
print(json.dumps(dict(passed=True, cases=cases, scope='Actual render/native writer; metadata and worker blank-formula protection, business-label negative cases and exact virtual cells')))
