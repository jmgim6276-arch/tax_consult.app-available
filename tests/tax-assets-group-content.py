"""Grouping must preserve every asset amount, label, table row and risk paragraph."""
from pathlib import Path
from zipfile import ZipFile
import json
import posixpath
import sys
import xml.etree.ElementTree as ET

before, after = map(Path, sys.argv[1:])
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}

def canonical(node):
    return node.tag, sorted(node.attrib.items()), node.text, node.tail, [canonical(c) for c in node]

def text_pages(path):
    pages = []
    with ZipFile(path) as package:
        assert package.testzip() is None
        links = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(package.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(package.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + links[page.attrib['{' + ns['r'] + '}id']])
            tree = ET.fromstring(package.read(part))
            shapes = tree.find('p:cSld/p:spTree', ns)
            for picture in shapes.findall('p:pic', ns):
                shapes.remove(picture)
            pages.append(canonical(tree))
    return pages

cases=groups=0
for path in sorted(after.glob('case-*/native.json')):
    prior=before/path.parent.name
    old,new=(json.loads(p.read_text(encoding='utf8')) for p in (prior/'native.json',path))
    for key in ('theme','categories','deleted','wideOverview'):
        assert old[key]==new[key],(path,key)
    charts=new['groups'];assert len(charts)==(len(old['categories'])+4)//5
    for group,chart in enumerate(charts):
        assert chart['categories']==old['categories'][group*5:group*5+5],(path,'group subjects')
        for key in ('line','title','axisTitle'):assert old[key]==chart[key],(path,key)
        assert chart['size']==([1200,600] if new['wideOverview'] else [700,600])
        for period in range(2):
            assert chart['series'][period]['colors']==[charts[0]['series'][period]['colors'][0]]*len(chart['categories']),(path,'group palette changed')
    for period in range(2):
        for key in ('values','labels'):
            assert [v for chart in charts for v in chart['series'][period][key]]==old['series'][period][key],(path,key)
    previous=text_pages(prior/'native.pptx');current=text_pages(path.parent/'native.pptx')
    extra={1+2*i for i in range(1,len(charts))} if new['wideOverview'] else set()
    assert len(current)==len(previous)+len(extra),(path,'page count')
    assert [page for i,page in enumerate(current) if i not in extra]==previous,(path,'editable chapter changed')
    for i in extra:assert current[i]==current[1],(path,'group chart layout changed')
    cases+=1;groups+=len(charts)
assert cases==240 and groups==400,(cases,groups)
print('PASS 240 chapters / 400 groups: all amounts, labels, editable tables and risk text preserved')
