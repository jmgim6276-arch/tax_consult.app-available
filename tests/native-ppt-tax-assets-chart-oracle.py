"""Run actual GenZCPng Matplotlib programs and original GenZC PPT instructions."""
from pathlib import Path
from zipfile import ZipFile
import copy
import json
import math
import os
import posixpath
import re
import runpy
import sys
import textwrap
import xml.etree.ElementTree as ET
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.colors import to_hex
import numpy as np
from PIL import Image
from pptx import Presentation
from pptx.util import Pt, Cm, Inches
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml

root, templates = (Path(p).resolve() for p in sys.argv[1:])
helper = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'app/legacy-ppt/riskcontinuations.py'))
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(n):
    return n.tag, sorted(n.attrib.items()), n.text, n.tail, [canonical(c) for c in n]
def constant_lines(path, colors):
    with Image.open(path) as image:
        pixels = np.asarray(image.convert('RGBA'))
    for color in colors:
        rgb = [int(color[i:i+2], 16) for i in (1, 3, 5)]
        mask = np.all(pixels[:, :, :3] == rgb, axis=2) & (pixels[:, :, 3] == 255)
        line_y = int(np.argmax(mask.sum(axis=1))); row = mask[line_y]
        edges = np.diff(np.r_[False, row, False].astype(int))
        starts, ends = np.flatnonzero(edges == 1), np.flatnonzero(edges == -1)
        assert len(starts) and max(ends-starts) >= pixels.shape[1]*.6, (path, color, 'constant line interrupted')
        # Measure connected marker/line ink, not unrelated same-color label
        # pixels elsewhere in that column. Label/marker separation is checked below.
        height = 0
        for x in np.flatnonzero(row):
            top=bottom=line_y
            while top>0 and mask[top-1,x]:top-=1
            while bottom+1<len(mask) and mask[bottom+1,x]:bottom+=1
            height=max(height,bottom-top+1)
        assert 9 <= height <= 14, (path, color, 'eight-point marker with one-point edge', height)
def read(path, chart_pages):
    pages = []
    with ZipFile(path) as z:
        assert z.testzip() is None
        rels = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + rels[page.attrib['{' + ns['r'] + '}id']])
            tree = ET.fromstring(z.read(part)); chart = None
            if len(pages) in chart_pages:
                shapes = tree.find('p:cSld/p:spTree', ns); picture = list(shapes)[-1]
                assert picture.tag == '{' + ns['p'] + '}pic'
                geometry = {c.tag.split('}')[-1]: dict(c.attrib) for c in picture.find('p:spPr/a:xfrm', ns)}
                rid = picture.find('p:blipFill/a:blip', ns).attrib['{' + ns['r'] + '}embed']
                links = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(z.read(posixpath.dirname(part) + '/_rels/' + posixpath.basename(part) + '.rels'))}
                chart = geometry, z.read(posixpath.normpath(posixpath.dirname(part) + '/' + links[rid]))
                shapes.remove(picture)
            pages.append((canonical(tree), chart))
    return pages

close = plt.close; differences = []
def check_chart(model, case, group):
    records=[];raster_cases=0
    def inspect(figure=None):
        if plt.get_fignums() and plt.gcf().axes:
            fig = plt.gcf(); ax = fig.axes[0]; lines = bool(ax.lines)
            assert ax.get_legend() is None and ax.get_axisbelow() == 'line'
            record = {'line': lines, 'title': ax.get_title(), 'axisTitle': ax.get_ylabel(),
                      'categories': [t.get_text().replace('\n','') for t in ax.get_xticklabels()],
                      'limits': list(ax.get_ylim()), 'bounds': list(ax.get_position().bounds),
                      'size': list(fig.get_size_inches() * 100), 'series': []}
            visible = [(float(value), label.get_text()) for value, label in zip(ax.get_yticks(), ax.get_yticklabels())
                       if record['limits'][0]-1e-10 <= value <= record['limits'][1]+1e-10]
            record['ticks'] = [v for v, _ in visible]; record['tickLabels'] = [t for _, t in visible]
            assert [t.get_text() for t in ax.get_xticklabels()] == ['\n'.join(name[i:i+8] for i in range(0,len(name),8)) for name in model['categories']]
            n = len(record['categories'])
            fig.canvas.draw(); renderer=fig.canvas.get_renderer()
            overlap=[]
            for kind,labels in (('amount',ax.texts),('category',ax.get_xticklabels())):
                boxes=[label.get_window_extent(renderer) for label in labels]
                for i,box in enumerate(boxes):
                    for j in range(i+1,len(boxes)):
                        other=boxes[j]
                        width=min(box.x1,other.x1)-max(box.x0,other.x0)
                        height=min(box.y1,other.y1)-max(box.y0,other.y0)
                        if width>2 and height>2:overlap.append({'kind':kind,'first':i,'second':j,'width':width,'height':height})
            for label in ax.texts:
                box=label.get_window_extent(renderer)
                assert box.x0>=ax.bbox.x0-0.01 and box.x1<=ax.bbox.x1+0.01 and box.y0>=ax.bbox.y0-0.01 and box.y1<=fig.bbox.y1-9.99,(case,'amount outside chart')
            if lines:
                for i in range(n):
                    for line in ax.lines[:2]:
                        px,py=ax.transData.transform((i,line.get_ydata()[i]))
                        for label in (ax.texts[i],ax.texts[n+i]):
                            box=label.get_window_extent(renderer)
                            assert not (box.x0<px+9 and box.x1>px-9 and box.y0<py+9 and box.y1>py-9),(case,'amount overlaps marker')
                for label in ax.texts:
                    box=label.get_window_extent(renderer)
                    for line in ax.lines[:2]:
                        for segment in range(n-1):
                            x1,y1=ax.transData.transform((segment,line.get_ydata()[segment]))
                            x2,y2=ax.transData.transform((segment+1,line.get_ydata()[segment+1]))
                            left,right=max(x1,box.x0-2),min(x2,box.x1+2)
                            if right<=left:continue
                            a=y1+(y2-y1)*(left-x1)/(x2-x1);b=y1+(y2-y1)*(right-x1)/(x2-x1)
                            assert not (box.y0-2<max(a,b)+3 and box.y1+2>min(a,b)-3),(case,'amount overlaps line segment')
            record['labelBoxIntersections']=overlap
            assert len(ax.texts) == n*2
            for j in range(2):
                texts = ax.texts[j*n:(j+1)*n]
                if lines:
                    line = ax.lines[j]
                    assert line.get_linewidth() == 3.5 and line.get_markersize() == 8 and line.get_markeredgewidth() == 1
                    assert line.get_marker() == 'o' and line.get_zorder() == 2
                    values = list(line.get_ydata()); colors = [to_hex(line.get_color())]*n
                    for i, (value, label) in enumerate(zip(values, texts)):
                        zero_pair = model['series'][0]['values'][i] == model['series'][1]['values'][i] == 0
                        x, y = label.get_position()
                        assert math.isclose(x, i+(1 if j else -1)*model['labelOffsetX'], abs_tol=1e-10)
                        assert math.isclose(y, 0 if zero_pair else value+model['labelOffsetsData'][j], abs_tol=1e-10)
                        assert label.get_verticalalignment() == ('bottom' if zero_pair else 'baseline') and to_hex(label.get_color()) == colors[i]
                else:
                    group = ax.containers[j]; values = list(group.datavalues); colors = [to_hex(p.get_facecolor()) for p in group.patches]
                    for i, (p, label) in enumerate(zip(group.patches, texts)):
                        zero_pair = model['series'][0]['values'][i] == model['series'][1]['values'][i] == 0
                        assert math.isclose(p.get_width(), .25) and p.get_zorder() == 1
                        assert math.isclose(label.xy[0], i+(.125 if j else -.125), abs_tol=1e-10)
                        assert math.isclose(label.xy[1], values[i], abs_tol=1e-10)
                        assert label.get_verticalalignment() == 'bottom'
                        assert to_hex(label.get_color()) == ('#d9d9d9' if model['theme'] == 7 else '#1b2940')
                assert all(t.get_fontsize() == 10 for t in texts)
                record['series'].append({'values': values, 'colors': colors, 'labels': [t.get_text() for t in texts]})
            records.append(record)
        close(figure)
    plt.close = inspect
    try:
        runpy.run_path(model['script'], run_name='__main__')
    finally:
        plt.close = close
    assert len(records) == 1, (case, len(records))
    actual = records[0]
    for key in ('line', 'title', 'axisTitle', 'categories', 'series', 'tickLabels'):
        assert actual[key] == model[key], (case, key, actual[key], model[key])
    for key in ('limits', 'size', 'ticks'):
        assert len(actual[key]) == len(model[key]) and all(math.isclose(a, b, abs_tol=1e-10) for a, b in zip(actual[key], model[key])), (case, key, actual[key], model[key])
    if case.name.startswith('case-2-2-1-'):
        colors = [s['colors'][0] for s in model['series']]
        constant_lines(Path(model['script']).parent/'report/pic'/model['png'], colors)
        constant_lines(case/'report/pic'/model['png'], colors)
        raster_cases = 2
    left, bottom, width, height = actual['bounds']; w, h = model['size']
    actual['plot'] = [left*w, (1-bottom-height)*h, width*w, height*h]
    actual['nativePlotDifference'] = [a-b for a, b in zip(model['plot'], actual['plot'])]
    differences.append({'case': case.name, 'group': group, 'difference': actual['nativePlotDifference']})
    assert all(abs(delta) <= 2 for delta in actual['nativePlotDifference']), (case, 'axes geometry exceeds 2px', actual['nativePlotDifference'])
    return actual, raster_cases

count=chart_count=raster_cases=0
for case in sorted(root.glob('case-*')):
    report=json.loads((case/'native.json').read_text(encoding='utf8'));actual=[]
    assert len(report['groups'])==(len(report['categories'])+4)//5
    assert [name for model in report['groups'] for name in model['categories']]==report['categories']
    for group, chart in enumerate(report['groups']):
        model=dict(chart,theme=report['theme'])
        record,raster=check_chart(model,case,group);actual.append(record);raster_cases+=raster;chart_count+=1
    (case/'original.json').write_text(json.dumps({'groups':actual},ensure_ascii=False,indent=2),encoding='utf8')
    theme=('commercial','dark','red','green','white')[report['theme']-6]
    template=templates/('sw_'+theme+'.pptx');code=textwrap.dedent('\n'.join(report['lines']))
    chart_pages=[1+i*(2 if report['wideOverview'] else 1) for i in range(len(report['groups']))]
    for kind in ('original','same-image'):
        prs=Presentation(str(template))
        scope=dict(helper,prs=prs,input_ppt=str(template),os=os,Pt=Pt,Cm=Cm,Inches=Inches,copy=copy,RGBColor=RGBColor,parse_xml=parse_xml)
        exec((root/'table-helper.py').read_text(encoding='utf8'),scope)
        program=code if kind=='original' else re.sub(r'^zc_png_path = .*$',lambda _: 'zc_png_path = '+repr(str(case/'report/pic/zc.png')),code,flags=re.M)
        exec(program,scope)
        for index in sorted(set(report['deleted'])|set(range(1,61))|set(range(75,107)),reverse=True):
            page=prs.slides._sldIdLst[index];prs.part.drop_rel(page.rId);prs.slides._sldIdLst.remove(page)
        reference=case/(kind+'.pptx');helper['save_tax_presentation'](prs,str(reference))
        native,original=read(case/'native.pptx',chart_pages),read(reference,chart_pages)
        assert [p[0] for p in native]==[p[0] for p in original],(case,'editable chapter XML')
        for group,page in enumerate(chart_pages):
            a,b=native[page][1],original[page][1]
            assert a[0]['ext']['cy']==b[0]['ext']['cy'],(case,'image height')
            if report['wideOverview']:
                assert a[0]['off']['y']==b[0]['off']['y']
                for image in (a,b):assert int(image[0]['off']['x'])==(12192000-int(image[0]['ext']['cx']))//2,(case,'centered chart')
            else:assert a[0]['off']==b[0]['off'],(case,'image position')
            assert a[1]==(case/'report/pic'/report['groups'][group]['png']).read_bytes(),(case,'wrong group image')
            if kind=='same-image':assert a==b,(case,'same-image geometry/media')
            else:assert a[1]!=b[1],(case,'independent rendering')
    count+=1
    print('PASS original grouped charts and chapter:',case.name,flush=True)
assert count==240 and chart_count==400 and raster_cases==10,(count,chart_count,raster_cases)
(root/'layout-differences.json').write_text(json.dumps(differences,indent=2),encoding='utf8')
print('PASS 400 actual Matplotlib models, 480 chapter/reference pairs and 10 constant-line raster checks; axes within 2px')
