"""Audit private portrait samples without rendering or changing their files.

Run in the existing development environment containing pypdfium2 when --pdf is
used. Exact DOCX cell equality is separate from the weaker PDF text preflight.
"""
import argparse
import hashlib
import json
import re
import xml.etree.ElementTree as ET
from pathlib import Path
from zipfile import ZipFile

W = '{http://schemas.openxmlformats.org/wordprocessingml/2006/main}'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def read_grid(path):
    with ZipFile(path) as package:
        doc = ET.fromstring(package.read('word/document.xml'))
    tables = doc.findall('.//' + W + 'tbl')
    assert len(tables) == 1, 'Expected a single native table'
    grid = []
    for row in tables[0].findall(W + 'tr'):
        values = []
        for cell in row.findall(W + 'tc'):
            values.append("".join((n.text or '') if n.tag == W + 't' else '\n'
                                  for n in cell.iter() if n.tag in (W + 't', W + 'br')))
            span = cell.find(W + 'tcPr/' + W + 'gridSpan')
            if span is not None:
                values.extend([''] * (int(span.get(W + 'val')) - 1))
        grid.append(values)
    for section in doc.findall('.//' + W + 'sectPr'):
        size = section.find(W + 'pgSz')
        assert size is not None and int(size.get(W + 'w')) < int(size.get(W + 'h'))
    return grid


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--input', type=Path, required=True)
    p.add_argument('--office', type=Path, required=True, help='Office QA result directory')
    p.add_argument('--output', type=Path, required=True, help='New JSON receipt, never overwritten')
    p.add_argument('--pdf', action='store_true')
    a = p.parse_args()
    if a.output.exists():
        raise ValueError('Evidence output exists')
    data = json.loads(a.input.read_text(encoding='utf8'))
    assert data.get('anonymized') is True
    office = json.loads((a.office / 'result.json').read_text(encoding='utf8'))
    assert office['passed']
    records = []
    for original in office['records']:
        kind = original['kind']
        path = Path(original['path'])
        assert sha(path) == original['docxSha256']
        grid = read_grid(path)
        assert grid == data[kind], 'Ordered source cells changed during native Office save'
        with ZipFile(path) as z:
            physical_cells = len(ET.fromstring(z.read('word/document.xml')).findall('.//' + W + 'tc'))
        record = dict(kind=kind, docxSha256=sha(path), rows=len(grid), columns=len(grid[0]),
                      virtualCells=sum(len(row) for row in grid), physicalCells=physical_cells, allVirtualCellsExact=True)
        if a.pdf:
            import pypdfium2 as pdfium
            path = Path(original['pdfPath'])
            assert sha(path) == original['pdfSha256']
            pdf = pdfium.PdfDocument(path)
            texts, pages = [], []
            normalize = lambda s: re.sub(r'\s+', '', s)
            financial = range(7, 10) if kind == 'invoice' else range(4, 10)
            values = {v for row in grid[1:] for c, v in enumerate(row)
                      if c in financial and re.fullmatch(r'[-+]?\d[\d,.]*(?:%)?', v.strip())}
            for i in range(len(pdf)):
                page = pdf[i]
                text = page.get_textpage()
                value = text.get_text_range()
                texts.append(value)
                width, height = page.get_size()
                assert abs(width - 595.3) < 1 and abs(height - 841.9) < 1, 'PDF not A4 portrait'
                outside = 0
                for c in range(text.count_chars()):
                    if not text.get_text_range(c, 1).strip():
                        continue
                    left, bottom, right, top = text.get_charbox(c)
                    outside += left < 54 or right > width - 54 or bottom < 35 or top > height - 35
                pages.append(dict(page=i + 1, size=[width, height], chars=text.count_chars(), outsideTextArea=outside))
                text.close()
                page.close()
            lines = [normalize(line) for value in texts for line in value.splitlines()]
            missing = [value for value in values if not any(value in line for line in lines)]
            record.update(pdfSha256=sha(path), pages=len(pdf), uniqueFinancialValues=len(values),
                          financialValuesNotFoundOnSingleTextLine=missing, pageMetrics=pages)
            assert len(pdf) == original['pages'], 'Native count and PDF count differ'
            assert not missing and not any(page['outsideTextArea'] for page in pages), 'PDF text preflight failed'
            pdf.close()
        records.append(record)
    result = dict(scope='Exact ordered DOCX cells and portrait sections; optional PDF text/charbox preflight, no raster or visual approval',
                  inputSha256=sha(a.input), officeResultSha256=sha(a.office / 'result.json'), records=records, passed=True)
    with a.output.open('x', encoding='utf8') as stream:
        json.dump(result, stream, ensure_ascii=False, indent=2)
    print(json.dumps([dict(kind=x['kind'], virtualCells=x['virtualCells'], physicalCells=x['physicalCells'], allVirtualCellsExact=x['allVirtualCellsExact'], pages=x.get('pages')) for x in records]))


if __name__ == '__main__':
    main()
