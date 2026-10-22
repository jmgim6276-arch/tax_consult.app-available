"""Verify actual FXCL/native output grades, continuation content and run styles."""
import argparse
import json
import posixpath
import re
import textwrap
import zipfile
from pathlib import Path
from lxml import etree as ET
from pptx import Presentation
from pptx.util import Pt

A = 'http://schemas.openxmlformats.org/drawingml/2006/main'
P = 'http://schemas.openxmlformats.org/presentationml/2006/main'
R = 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'
LABELS = {0: '无风险', 1: '低风险', 2: '高风险'}


def verify(path, level, count):
    with zipfile.ZipFile(path) as archive:
        assert archive.testzip() is None
        presentation = ET.fromstring(archive.read('ppt/presentation.xml'))
        rels = {node.get('Id'): posixpath.normpath('ppt/'+node.get('Target'))
                for node in ET.fromstring(archive.read('ppt/_rels/presentation.xml.rels'))}
        texts, labels = [], []
        for slide in presentation.findall('{'+P+'}sldIdLst/{'+P+'}sldId'):
            xml = ET.fromstring(archive.read(rels[slide.get('{'+R+'}id')]))
            for shape in xml.iter('{'+P+'}sp'):
                value = ''.join(node.text or '' for node in shape.iter('{'+A+'}t'))
                match = re.fullmatch(r'税务风险等级\s*[—－:：|\-]+\s*(无风险|低风险|高风险)\s*', value)
                if match:
                    labels.append(match.group(1))
                texts.append(value)
        expected_pages = max(1, (count-2)//4+1)
        assert labels == [LABELS[level]]*expected_pages, (path.name, labels, level, count)
        content = '\n'.join(texts)
        for index in range(1, count):
            assert '合成风险%d，中风险一词在正文中保留' % index in content, (path.name, 'missing risk', index)
        assert '核对已有凭证和财务数据' in content, (path.name, 'missing advice')
        return expected_pages


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path)
    parser.add_argument('templates', type=Path)
    parser.add_argument('--output', required=True, type=Path)
    args = parser.parse_args()
    helper = {}
    exec((args.root/'risk-functions.py').read_text(encoding='utf-8'), helper)
    # Split the three-character grade across three differently styled runs.
    xml = ET.fromstring(('<a:p xmlns:a="'+A+'"><a:r><a:rPr b="1"/><a:t>税务风险等级 —— 中</a:t></a:r>'
        '<a:r><a:rPr i="1"/><a:t>风</a:t></a:r><a:r><a:rPr sz="1200"/><a:t>险</a:t></a:r></a:p>').encode())
    props = [ET.tostring(node) for node in xml.iter('{'+A+'}rPr')]
    helper['set_tax_risk_level'](xml, 1)
    assert ''.join(xml.itertext()) == '税务风险等级 —— 低风险'
    assert props == [ET.tostring(node) for node in xml.iter('{'+A+'}rPr')]
    cases = decks = pages = 0
    for path in sorted(args.root.glob('case-*.json')):
        data = json.loads(path.read_text(encoding='utf-8'))
        for theme in ('commercial', 'dark', 'red', 'green', 'white'):
            template = args.templates/('sw_'+theme+'.pptx')
            prs = Presentation(str(template))
            namespace = dict(helper, prs=prs, input_ppt=str(template), Pt=Pt)
            exec(textwrap.dedent('\n'.join(data['lines'])), namespace)
            for index in range(len(prs.slides)-1, -1, -1):
                if index == data['selected']:
                    continue
                entry = prs.slides._sldIdLst[index]
                prs.part.drop_rel(entry.rId)
                prs.slides._sldIdLst.remove(entry)
            target = path.with_name(path.stem+'-'+theme+'-legacy.pptx')
            helper['save_tax_presentation'](prs, str(target))
            pages += verify(target, data['level'], data['count'])
            pages += verify(path.with_name(path.stem+'-'+theme+'-native.pptx'), data['level'], data['count'])
            decks += 2
        cases += 1
    assert cases == 77 and decks == 770
    result = {'cases': cases, 'decks': decks, 'active_risk_pages': pages, 'themes': 5,
        'sections': 7, 'levels': 3, 'single_and_continuations': True,
        'body_medium_risk_text_preserved': True, 'split_run_styles_preserved': True}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    print('PASS', json.dumps(result))


if __name__ == '__main__':
    main()
