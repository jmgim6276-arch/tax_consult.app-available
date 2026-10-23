"""Check the synthetic --coverage-data financial PPT's visible content/bounds."""
import argparse
import json
import posixpath
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path

NS = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main'}
R = '{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id'


def check(path):
    failures, pages, overflow = [], [], []
    with zipfile.ZipFile(path) as archive:
        assert archive.testzip() is None
        presentation = ET.fromstring(archive.read('ppt/presentation.xml'))
        height = int(presentation.find('p:sldSz', NS).get('cy'))
        rels = {node.get('Id'): posixpath.normpath('ppt/'+node.get('Target'))
                for node in ET.fromstring(archive.read('ppt/_rels/presentation.xml.rels'))}
        for index, slide in enumerate(presentation.findall('p:sldIdLst/p:sldId', NS), 1):
            xml = ET.fromstring(archive.read(rels[slide.get(R)]))
            pages.append(''.join(node.text or '' for node in xml.findall('.//a:t', NS)))
            for frame in xml.findall('.//p:graphicFrame', NS):
                table = frame.find('.//a:tbl', NS)
                if table is None:
                    continue
                top = int(frame.find('p:xfrm/a:off', NS).get('y'))
                bottom = top + sum(int(row.get('h')) for row in table.findall('a:tr', NS))
                if bottom > height:
                    overflow.append({'page': index, 'bottom': bottom, 'slide_height': height})
    text = '\n'.join(pages)
    for value in ('-12.34', '投资性房地产', '7.38'):
        if value not in text:
            failures.append('Missing parsed financial detail: '+value)
    if not any('应付账款' in page and '0.00万' in page for page in pages):
        failures.append('Missing parsed zero liability in financial detail')
    if overflow:
        failures.append('Financial tables extend below slide bounds')
    return {'active_pages': len(pages), 'overflow': overflow, 'failures': failures}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    files = list(args.root.rglob('财务状况分析报告.pptx'))
    if len(files) != 1:
        raise ValueError('Expected one synthetic financial PPT')
    result = check(files[0])
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print('Financial detail coverage:', 'FAIL' if result['failures'] else 'PASS', result)
    return bool(result['failures'])


if __name__ == '__main__':
    raise SystemExit(main())
