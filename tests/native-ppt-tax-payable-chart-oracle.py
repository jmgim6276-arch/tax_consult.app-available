"""Actual Matplotlib data oracle and original instructions for payable chapters."""
from pathlib import Path
from zipfile import ZipFile
import json
import math
import os
import posixpath
import runpy
import sys
import textwrap
import xml.etree.ElementTree as ET
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.colors import to_hex
from pptx import Presentation
from pptx.util import Pt,Cm

root,templates=(Path(p).resolve() for p in sys.argv[1:]);close=plt.close;count=0;deltas=[]
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(n):return(n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n])
def read(path):
    result=[]
    with ZipFile(path) as z:
        assert z.testzip() is None
        rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns):
            part=posixpath.normpath('ppt/'+rels[page.attrib['{'+ns['r']+'}id']]);tree=ET.fromstring(z.read(part));chart=None
            shapes=tree.find('p:cSld/p:spTree',ns)
            # Only the overview page has a final inserted chart. Keep all other
            # template shapes byte-semantically visible to the comparison.
            if len(result)==1:
                picture=list(shapes)[-1];assert picture.tag=='{'+ns['p']+'}pic'
                transform=picture.find('p:spPr/a:xfrm',ns)
                geometry={c.tag.split('}')[-1]:dict(c.attrib) for c in transform}
                rid=picture.find('p:blipFill/a:blip',ns).attrib['{'+ns['r']+'}embed']
                links={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read(posixpath.dirname(part)+'/_rels/'+posixpath.basename(part)+'.rels'))}
                blob=z.read(posixpath.normpath(posixpath.dirname(part)+'/'+links[rid]));chart=(geometry,blob)
                shapes.remove(picture)
            result.append((canonical(tree),chart))
    assert 3<=len(result)<=4,(path,len(result));return result

for case in sorted(root.glob('case-*'),reverse=True):
    model=json.loads((case/'native.json').read_text(encoding='utf8'));records=[]
    def inspect(figure=None):
        if plt.get_fignums():
            fig=plt.gcf()
            if fig.axes:
                panels=[]
                for ax in fig.axes:
                    panels.append({'title':ax.get_title(),'ylabel':ax.get_ylabel(),
                        'categories':[t.get_text() for t in ax.get_xticklabels()],
                        'series':[{'name':g.get_label(),'values':list(g.datavalues),
                                   'colors':[to_hex(p.get_facecolor()) for p in g.patches]} for g in ax.containers],
                        'labels':[t.get_text() for t in ax.texts],
                        'ylim':list(ax.get_ylim()),'bounds':list(ax.get_position().bounds),
                        'legend':[t.get_text() for t in ax.get_legend().get_texts()]})
                records.append(panels)
        close(figure)
    plt.close=inspect
    try:runpy.run_path(str(case/'chart-1.py'),run_name='__main__')
    finally:plt.close=close
    assert len(records)==1 and len(records[0])==2
    actual=records[0]
    for original,candidate in zip(actual,model['panels']):
        for key in ('title','ylabel','categories'):assert original[key]==candidate[key],(case,key,original[key],candidate[key])
        assert len(original['series'])==len(candidate['series'])
        for a,b in zip(original['series'],candidate['series']):
            for key in ('name','values','colors'):assert a[key]==b[key],(case,key,a[key],b[key])
        assert original['labels']==sum([s['labels'] for s in candidate['series']],[]),(case,'annotations',original['labels'],candidate['series'])
        assert original['legend']==[s['name'] for s in candidate['series']],(case,'legend')
        assert all(math.isclose(a,b,abs_tol=1e-10) for a,b in zip(original['ylim'],candidate['ylim'])),(case,'axis range',original['ylim'],candidate['ylim'])
        left,bottom,width,height=original['bounds'];rect=[left*1300,(1-bottom-height)*450,width*1300,height*450]
        delta=[a-b for a,b in zip(candidate['plot'],rect)];deltas.append(delta)
        assert all(abs(value)<=2 for value in delta),(case,'axes rectangle',delta)
        original['plot']=rect;original['nativePlotDifference']=delta
    (case/'original.json').write_text(json.dumps(actual,ensure_ascii=False,indent=2),encoding='utf8')
    theme=('commercial','dark','red','green','white')[model['theme']-6]
    code=textwrap.dedent('\n'.join(model['lines']))
    for kind in ('original','same-image'):
        prs=Presentation(str(templates/('sw_'+theme+'.pptx')))
        exec(code if kind=='original' else code.replace('yjsf.png','native.png'),{'prs':prs,'os':os,'Pt':Pt,'Cm':Cm})
        for index in sorted(set(model['deleted'])|set(range(1,75))|set(range(88,107)),reverse=True):
            page=prs.slides._sldIdLst[index];prs.part.drop_rel(page.rId);prs.slides._sldIdLst.remove(page)
        reference=case/(kind+'.pptx');prs.save(str(reference))
        candidate=read(case/'native.pptx');baseline=read(reference)
        assert [p[0] for p in candidate]==[p[0] for p in baseline],(case,'paragraph/layout XML')
        a,b=candidate[1][1],baseline[1][1]
        assert a[0]['off']==b[0]['off'] and a[0]['ext']['cy']==b[0]['ext']['cy'],(case,'position/height')
        if kind=='same-image':assert a==b,(case,'same-PNG placement/media')
        else:assert a[1]!=b[1],(case,'native PNG must be independently rendered')
    count+=1
    print('PASS chart and chapter:',case.name,flush=True)
assert count==80,count
(root/'layout-differences.json').write_text(json.dumps(deltas,indent=2),encoding='utf8')
print('PASS 80 actual chart data and 160 chapter/reference pairs; maximum axes rectangle difference:',max(abs(v) for row in deltas for v in row))
