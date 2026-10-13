"""Execute original income/expense Matplotlib and PPT instructions; compare native output."""
from pathlib import Path
from zipfile import ZipFile
import copy,json,math,os,posixpath,runpy,sys,textwrap,xml.etree.ElementTree as ET
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.colors import to_hex
from PIL import Image
from pptx import Presentation
from pptx.util import Pt,Cm,Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
root,templates=(Path(p).resolve() for p in sys.argv[1:])
helper=runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))
ns={'p':'http://schemas.openxmlformats.org/presentationml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(n):return n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n]
def read(path):
    pages=[]
    with ZipFile(path) as z:
        assert z.testzip() is None
        rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId',ns):
            part=posixpath.normpath('ppt/'+rels[page.attrib['{'+ns['r']+'}id']]);tree=ET.fromstring(z.read(part));chart=None
            if len(pages) in (1,2):
                shapes=tree.find('p:cSld/p:spTree',ns);pic=list(shapes)[-1];assert pic.tag=='{'+ns['p']+'}pic'
                geometry={c.tag.split('}')[-1]:dict(c.attrib) for c in pic.find('p:spPr/a:xfrm',ns)}
                rid=pic.find('p:blipFill/a:blip',ns).attrib['{'+ns['r']+'}embed']
                links={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(z.read(posixpath.dirname(part)+'/_rels/'+posixpath.basename(part)+'.rels'))}
                chart=geometry,z.read(posixpath.normpath(posixpath.dirname(part)+'/'+links[rid]));shapes.remove(pic)
            pages.append((canonical(tree),chart))
    return pages
count=0;differences=[]
for case in sorted(root.glob('case-*')):
    model=json.loads((case/'native.json').read_text(encoding='utf8'))
    for part,data in enumerate(model['models']):
        close=plt.close;records=[]
        def inspect(figure=None):
            if plt.get_fignums() and plt.gcf().axes:
                fig=plt.gcf();ax=fig.axes[0];n=len(data['categories']);series=[]
                if not n:
                    assert not ax.axison and [t.get_text() for t in ax.texts]==['当前展示条件下无费用明细']
                    assert all(not len(line.get_xdata()) for line in ax.lines)
                else:
                    for j in range(len(data['series'])):
                        labels=ax.texts[j*n:(j+1)*n]
                        assert all(t.get_fontsize()==8 for t in labels)
                        if part:
                            line=ax.lines[j];values=list(line.get_ydata());colors=[to_hex(line.get_color())]*n
                            assert line.get_linewidth()==1.5 and line.get_markersize()==8 and line.get_markeredgewidth()==1
                            for i,t in enumerate(labels):
                                assert math.isclose(t.get_position()[0],i+(1 if j else -1)*data['offsetX'])
                                assert math.isclose(t.get_position()[1],values[i]+data['offsets'][j],abs_tol=1e-10)
                        else:
                            group=ax.containers[j];values=list(group.datavalues);colors=[to_hex(p.get_facecolor()) for p in group.patches]
                            for i,(bar,t) in enumerate(zip(group.patches,labels)):
                                assert math.isclose(bar.get_width(),.25)
                                assert math.isclose(t.xy[0],i+(0 if len(data['series'])==1 else (.125 if j else -.125)),abs_tol=1e-10)
                                assert t.get_position()==(0,0) and t.get_verticalalignment()=='bottom'
                        series.append({'values':values,'colors':colors,'labels':[t.get_text() for t in labels]})
                    assert series==data['series'],(case,part,'series',series,data['series'])
                    assert [t.get_text() for t in ax.get_xticklabels()]==data['categories']
                    assert ax.get_ylabel()==data['axisTitle']
                    limits=list(ax.get_ylim());assert all(math.isclose(a,b,abs_tol=1e-10) for a,b in zip(limits,data['limits'])),(case,part,'limits',limits,data['limits'])
                    visible=[(float(v),t.get_text()) for v,t in zip(ax.get_yticks(),ax.get_yticklabels()) if limits[0]-1e-10<=v<=limits[1]+1e-10]
                    assert len(visible)==len(data['ticks']) and all(math.isclose(v,b,abs_tol=1e-10) for (v,t),b in zip(visible,data['ticks'])),(case,part,'ticks',visible,data['ticks'])
                    assert [t for v,t in visible]==data['tickLabels'],(case,part,'tick labels')
                    x,y,w,h=ax.get_position().bounds;actual=[x*600,(1-y-h)*370,w*600,h*370]
                    delta=[a-b for a,b in zip(data['plot'],actual)];differences.append({'case':case.name,'part':part,'difference':delta})
                assert ax.get_title(loc='center' if part else 'left')==data['title']
                records.append(1)
            close(figure)
        plt.close=inspect
        try:runpy.run_path(model['scripts'][part],run_name='__main__')
        finally:plt.close=close
        assert len(records)==1
        if not data['categories']:
            assert Image.open(case/('native-%d.png'%part)).size==Image.open(case/('report/pic/srcbfy%d.png'%(part+1))).size,(case,'empty chart crop')
    theme=('commercial','dark','red','green','white')[model['theme']-6];template=templates/('sw_'+theme+'.pptx')
    code=textwrap.dedent('\n'.join(model['lines']))
    for same in (False,True):
        if same:
            for part in range(2):(case/('report/pic/srcbfy%d.png'%(part+1))).write_bytes((case/('native-%d.png'%part)).read_bytes())
        prs=Presentation(str(template));scope=dict(helper,prs=prs,input_ppt=str(template),os=os,Pt=Pt,Cm=Cm,Inches=Inches,copy=copy,RGBColor=RGBColor,parse_xml=parse_xml)
        exec((root/'table-helper.py').read_text(encoding='utf8'),scope);exec(code,scope)
        deleted=set(model['deleted'])|set(range(1,32))|set(range(45,107))
        for index in sorted(deleted,reverse=True):
            entry=prs.slides._sldIdLst[index];prs.part.drop_rel(entry.rId);prs.slides._sldIdLst.remove(entry)
        path=case/('same-image.pptx' if same else 'reference.pptx');helper['save_tax_presentation'](prs,str(path))
        actual,candidate=read(path),read(case/'native.pptx');assert len(actual)==len(candidate)
        for (a,ai),(b,bi) in zip(actual,candidate):
            assert a==b,(case,'chapter XML')
            if ai:
                assert ai[0]['off']==bi[0]['off'] and ai[0]['ext']['cy']==bi[0]['ext']['cy']
                if same:assert ai==bi,(case,'same-image placement/media')
        count+=1
    print('PASS',case.name,flush=True)
(root/'geometry-differences.json').write_text(json.dumps(differences,indent=2))
maximum=max(abs(d) for item in differences for d in item['difference'])
print('Maximum geometry difference:',maximum)
assert maximum<=2,maximum
assert count==480,count
print('PASS 480 chart models; 480 chapter pairs')
