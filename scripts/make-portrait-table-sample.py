"""Build editable A4 portrait table samples from a pre-anonymized JSON grid.

This is an offline design experiment, not a product export path. Input grids,
generated documents and private source mappings must stay outside version control.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import xml.etree.ElementTree as ET
from pathlib import Path
from xml.sax.saxutils import escape
from zipfile import ZipFile, ZIP_DEFLATED

W = "http://schemas.openxmlformats.org/wordprocessingml/2006/main"
NS = "{" + W + "}"
PROFILES = {
    "invoice": {"title": "发票表竖版样稿", "widths": [6, 10, 13, 18, 16, 22, 18, 18, 18, 18, 13]},
    "ledger": {"title": "科目余额表竖版样稿", "widths": [6, 6, 14, 24, 20, 20, 20, 20, 20, 20]},
}


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def text_run(value: str, bold: bool = False) -> str:
    props = "<w:b/>" if bold else ""
    lines = value.replace("\r\n", "\n").replace("\r", "\n").split("\n")
    return '<w:r><w:rPr>' + props + '</w:rPr>' + '<w:br/>'.join(
        '<w:t xml:space="preserve">' + escape(line) + '</w:t>' for line in lines
    ) + '</w:r>'


def para(value: str, style: str = "Normal", align: str = "left", bold: bool = False) -> str:
    return f'<w:p><w:pPr><w:pStyle w:val="{style}"/><w:jc w:val="{align}"/></w:pPr>{text_run(value, bold)}</w:p>'


def grid_from_xml(data: bytes) -> list[list[str]]:
    table = ET.fromstring(data).find('.//' + NS + 'tbl')
    if table is None:
        raise ValueError("Missing native table")
    result = []
    for row in table.findall(NS + 'tr'):
        values = []
        for cell in row.findall(NS + 'tc'):
            values.append("".join((n.text or "") if n.tag == NS + 't' else '\n'
                                  for n in cell.iter() if n.tag in (NS + 't', NS + 'br')))
            span = cell.find(NS + 'tcPr/' + NS + 'gridSpan')
            values.extend([''] * (int(span.get(NS + 'val')) - 1) if span is not None else [])
        result.append(values)
    return result


def build(kind: str, rows: list[list[str]], output: Path, merge_ledger_prefix: bool = False) -> dict:
    profile = PROFILES[kind]
    columns = len(profile['widths'])
    if len(rows) < 3 or any(len(row) != columns for row in rows):
        raise ValueError(f"{kind}: expected a rectangular {columns}-column grid with header and body")
    if any(not isinstance(cell, str) for row in rows for cell in row):
        raise ValueError("All cells must be strings, including blank cells")
    if any(re.search(r'[\x00-\x08\x0b\x0c\x0e-\x1f]', cell) for row in rows for cell in row):
        raise ValueError("Invalid XML text")
    merged_rows = [1, 2, 3] if kind == 'ledger' and merge_ledger_prefix else []
    for r in merged_rows:
        if rows[r][0] != str(r) or not rows[r][1] or rows[r][1].startswith('=') or any(rows[r][2:]):
            raise ValueError('Only the three proven metadata rows with empty adjacent cells may be merged')
    # Existing report paper and margins: A4, 20 mm all around, 170 mm table.
    page_width, page_height, margin, table_width = 11906, 16838, 1134, 9638
    widths = [round(mm / 170 * table_width) for mm in profile['widths']]
    widths[-1] = table_width - sum(widths[:-1])
    assert sum(profile['widths']) == 170 and sum(widths) == table_width
    borders = ''.join(f'<w:{name} w:val="single" w:sz="4" w:color="D9D9D9"/>'
                      for name in ('top', 'left', 'bottom', 'right', 'insideH', 'insideV'))
    table = f'<w:tbl><w:tblPr><w:tblW w:w="{table_width}" w:type="dxa"/><w:jc w:val="center"/>'
    table += '<w:tblLayout w:type="fixed"/><w:tblBorders>' + borders + '</w:tblBorders>'
    table += '<w:tblCellMar><w:top w:w="45" w:type="dxa"/><w:left w:w="24" w:type="dxa"/>'
    table += '<w:bottom w:w="45" w:type="dxa"/><w:right w:w="24" w:type="dxa"/></w:tblCellMar></w:tblPr>'
    table += '<w:tblGrid>' + ''.join(f'<w:gridCol w:w="{v}"/>' for v in widths) + '</w:tblGrid>'
    for r, row in enumerate(rows):
        table += '<w:tr><w:trPr><w:cantSplit/>' + ('<w:tblHeader/>' if r == 0 else '') + '</w:trPr>'
        for c, value in enumerate(row):
            if r in merged_rows and c > 1:
                continue
            fill = 'DBEAF4' if r == 0 else ('F5F8FA' if r % 2 == 0 else 'FFFFFF')
            numeric = bool(re.fullmatch(r'[-+]?\d[\d,.]*(?:%)?', value.strip()))
            money = c >= (7 if kind == 'invoice' else 4) and c < (10 if kind == 'invoice' else 10)
            align = 'center' if r == 0 or c in (0, 1) else ('right' if numeric and money else 'left')
            span = columns - 1 if r in merged_rows and c == 1 else 1
            cell_width = sum(widths[c:c + span])
            table += f'<w:tc><w:tcPr><w:tcW w:w="{cell_width}" w:type="dxa"/>'
            if span > 1:
                table += f'<w:gridSpan w:val="{span}"/>'
            table += f'<w:shd w:fill="{fill}"/>'
            table += '<w:vAlign w:val="center"/></w:tcPr>' + para(value, 'TableText', align, r == 0) + '</w:tc>'
        table += '</w:tr>'
    table += '</w:tbl>'
    body = para(profile['title'], 'Title')
    body += para('A4 竖版  全部展示列  可编辑表格', 'Subtitle')
    body += para('匿名排版样例。保留全部行和空白单元格，长表纵向分页，续页重复表头。', 'Intro')
    body += table + '<w:p/>'
    body += f'<w:sectPr><w:pgSz w:w="{page_width}" w:h="{page_height}"/>'
    body += f'<w:pgMar w:top="{margin}" w:right="{margin}" w:bottom="{margin}" w:left="{margin}" w:header="567" w:footer="567"/>'
    body += '</w:sectPr>'
    document = f'<?xml version="1.0" encoding="UTF-8" standalone="yes"?><w:document xmlns:w="{W}"><w:body>{body}</w:body></w:document>'
    styles = f'''<?xml version="1.0" encoding="UTF-8" standalone="yes"?><w:styles xmlns:w="{W}">
<w:docDefaults><w:rPrDefault><w:rPr><w:rFonts w:ascii="Times New Roman" w:hAnsi="Times New Roman" w:eastAsia="宋体"/><w:sz w:val="22"/><w:szCs w:val="22"/><w:color w:val="000000"/><w:lang w:val="en-US" w:eastAsia="zh-CN"/></w:rPr></w:rPrDefault><w:pPrDefault><w:pPr><w:spacing w:after="120"/></w:pPr></w:pPrDefault></w:docDefaults>
<w:style w:type="paragraph" w:default="1" w:styleId="Normal"><w:name w:val="Normal"/></w:style>
<w:style w:type="paragraph" w:styleId="Title"><w:name w:val="Title"/><w:basedOn w:val="Normal"/><w:pPr><w:keepNext/><w:spacing w:after="140"/></w:pPr><w:rPr><w:b/><w:sz w:val="36"/></w:rPr></w:style>
<w:style w:type="paragraph" w:styleId="Subtitle"><w:name w:val="Subtitle"/><w:basedOn w:val="Normal"/><w:pPr><w:keepNext/><w:spacing w:after="100"/></w:pPr><w:rPr><w:sz w:val="21"/></w:rPr></w:style>
<w:style w:type="paragraph" w:styleId="Intro"><w:name w:val="Intro"/><w:basedOn w:val="Normal"/><w:pPr><w:keepNext/><w:spacing w:after="180"/></w:pPr><w:rPr><w:sz w:val="20"/></w:rPr></w:style>
<w:style w:type="paragraph" w:styleId="TableText"><w:name w:val="TableText"/><w:basedOn w:val="Normal"/><w:pPr><w:spacing w:before="0" w:after="0" w:line="240" w:lineRule="auto"/></w:pPr><w:rPr><w:sz w:val="19"/><w:szCs w:val="19"/></w:rPr></w:style></w:styles>'''
    types = '''<?xml version="1.0" encoding="UTF-8"?><Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="xml" ContentType="application/xml"/><Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/><Override PartName="/word/styles.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.styles+xml"/></Types>'''
    rels = '''<?xml version="1.0" encoding="UTF-8"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rDoc" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/></Relationships>'''
    docrels = '''<?xml version="1.0" encoding="UTF-8"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rStyles" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles" Target="styles.xml"/></Relationships>'''
    with ZipFile(output, 'x', ZIP_DEFLATED) as z:
        for name, value in {'[Content_Types].xml': types, '_rels/.rels': rels, 'word/_rels/document.xml.rels': docrels,
                            'word/document.xml': document, 'word/styles.xml': styles}.items():
            z.writestr(name, value.encode('utf-8'))
    assert grid_from_xml(ZipFile(output).read('word/document.xml')) == rows
    return {'kind': kind, 'file': output.name, 'sha256': sha(output), 'rows': len(rows), 'columns': columns,
            'cells': len(rows) * columns, 'widthsMm': profile['widths'], 'fontPt': 9.5,
            'paper': 'A4 portrait', 'marginMm': 20, 'editableNativeTable': True,
            'allVirtualCellsExact': True, 'physicalCells': len(rows) * columns - len(merged_rows) * (columns - 2),
            'mergedSourceRows': merged_rows, 'mergeMapping': [{'row': r, 'originColumn': 1, 'span': columns - 1} for r in merged_rows],
            'images': 0, 'repeatHeaderRows': 1, 'horizontalColumnSplit': False}


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--input', type=Path, required=True, help='Private anonymized JSON with invoice and ledger string grids')
    p.add_argument('--output', type=Path, required=True, help='New output directory; never overwrite a prior candidate')
    p.add_argument('--kind', choices=list(PROFILES), help='Generate only this table; leave the other artifact unchanged')
    p.add_argument('--merge-ledger-prefix', action='store_true', help='Merge only three validated single-value metadata rows over adjacent blanks')
    a = p.parse_args()
    data = json.loads(a.input.read_text(encoding='utf-8'))
    if data.get('anonymized') is not True:
        raise ValueError('Input must explicitly be marked anonymized')
    a.output.mkdir(parents=True, exist_ok=False)
    kinds = [a.kind] if a.kind else list(PROFILES)
    records = [build(kind, data[kind], a.output / (PROFILES[kind]['title'] + '.docx'), a.merge_ledger_prefix) for kind in kinds]
    receipt = {'scope': 'Offline portrait table sample only; product export unchanged', 'inputSha256': sha(a.input), 'samples': records}
    (a.output / 'sample-manifest.json').write_text(json.dumps(receipt, ensure_ascii=False, indent=2), encoding='utf-8')
    print(json.dumps(receipt, ensure_ascii=False))


if __name__ == '__main__':
    main()
