"""Execute actual GenWLPng scripts and GenWL instructions; no synthetic oracle."""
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
from pptx.util import Pt, Cm
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml

root, templates = (Path(p).resolve() for p in sys.argv[1:])
helper = runpy.run_path(str(Path(__file__).resolve().parents[1] / 'app/legacy-ppt/riskcontinuations.py'))
ns = {'p': 'http://schemas.openxmlformats.org/presentationml/2006/main',
      'a': 'http://schemas.openxmlformats.org/drawingml/2006/main',
      'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
def canonical(n):
    return n.tag, sorted(n.attrib.items()), n.text, n.tail, [canonical(c) for c in n]
def inspect_constant_line(path, color):
    with Image.open(path) as image:
        pixels = np.asarray(image.convert('RGBA'))
    rgb = [int(color[i:i+2], 16) for i in (1, 3, 5)]
    mask = np.all(pixels[:, :, :3] == rgb, axis=2) & (pixels[:, :, 3] == 255)
    row = mask[np.argmax(mask.sum(axis=1))]
    edges = np.diff(np.r_[False, row, False].astype(int))
    starts, ends = np.flatnonzero(edges == 1), np.flatnonzero(edges == -1)
    longest = max(ends-starts) if len(starts) else 0
    assert longest >= pixels.shape[1] * .6, (path, 'grid painted over constant line', longest)
    height = int(mask.sum(axis=0).max())
    # Count fully opaque pixels only; each rasterizer has different edge AA.
    assert 6 <= height <= 10, (path, 'six-point marker with one-point edge', height)
def read(path):
    pages = []
    with ZipFile(path) as z:
        assert z.testzip() is None
        rels = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(z.read('ppt/_rels/presentation.xml.rels'))}
        for page in ET.fromstring(z.read('ppt/presentation.xml')).findall('p:sldIdLst/p:sldId', ns):
            part = posixpath.normpath('ppt/' + rels[page.attrib['{' + ns['r'] + '}id']])
            tree = ET.fromstring(z.read(part)); chart = None
            if len(pages) == 1:
                shapes = tree.find('p:cSld/p:spTree', ns); picture = list(shapes)[-1]
                assert picture.tag == '{' + ns['p'] + '}pic'
                geometry = {c.tag.split('}')[-1]: dict(c.attrib) for c in picture.find('p:spPr/a:xfrm', ns)}
                rid = picture.find('p:blipFill/a:blip', ns).attrib['{' + ns['r'] + '}embed']
                links = {r.attrib['Id']: r.attrib['Target'] for r in ET.fromstring(z.read(posixpath.dirname(part) + '/_rels/' + posixpath.basename(part) + '.rels'))}
                chart = geometry, z.read(posixpath.normpath(posixpath.dirname(part) + '/' + links[rid]))
                shapes.remove(picture)
            pages.append((canonical(tree), chart))
    return pages

close = plt.close; count = 0; raster_cases = 0; differences = []
for case in sorted(root.glob('case-*')):
    model = json.loads((case / 'native.json').read_text(encoding='utf8')); records = []
    def inspect(figure=None):
        if plt.get_fignums() and plt.gcf().axes:
            fig = plt.gcf(); ax = fig.axes[0]; horizontal = model['horizontal']
            lines = bool(ax.lines)
            assert ax.get_axisbelow() == 'line' and ax.xaxis.get_zorder() == ax.yaxis.get_zorder() == 1.5
            categories = [t.get_text() for t in (ax.get_yticklabels() if horizontal else ax.get_xticklabels())]
            record = {'line': lines, 'title': ax.get_title(),
                      'axisTitle': ax.get_xlabel() if horizontal else ax.get_ylabel(),
                      'categories': categories, 'limits': list(ax.get_xlim() if horizontal else ax.get_ylim()),
                      'labels': [t.get_text() for t in ax.texts],
                      'labelPositions': [list(t.get_position()) for t in ax.texts],
                      'bounds': list(ax.get_position().bounds), 'size': list(fig.get_size_inches() * 100)}
            ticks = ax.get_xticks() if horizontal else ax.get_yticks()
            ticklabels = ax.get_xticklabels() if horizontal else ax.get_yticklabels()
            visible = [(float(value), label.get_text()) for value, label in zip(ticks, ticklabels)
                       if record['limits'][0] - 1e-10 <= value <= record['limits'][1] + 1e-10]
            record['ticks'] = [value for value, _ in visible]
            record['tickLabels'] = [label for _, label in visible]
            if lines:
                record.update(values=list(ax.lines[0].get_ydata()), lineColor=to_hex(ax.lines[0].get_color()))
                assert ax.lines[0].get_marker() == 'o' and ax.lines[0].get_linewidth() == 3.5
                assert ax.lines[0].get_markersize() == 6 and ax.lines[0].get_markeredgewidth() == 1
                assert ax.lines[0].get_zorder() == 2
            else:
                group = ax.containers[0]
                assert group.orientation == ('horizontal' if horizontal else 'vertical')
                assert all(p.get_zorder() == 1 for p in group.patches)
                record.update(values=list(group.datavalues), colors=[to_hex(p.get_facecolor()) for p in group.patches])
                assert all(math.isclose(p.get_height() if horizontal else p.get_width(), .3) for p in group.patches)
            records.append(record)
        close(figure)
    plt.close = inspect
    try:
        runpy.run_path(model['script'], run_name='__main__')
    finally:
        plt.close = close
    assert len(records) == 1, (case, len(records))
    actual = records[0]
    for key in ('line', 'title', 'axisTitle', 'categories', 'values', 'labels', 'lineColor' if model['line'] else 'colors'):
        assert actual[key] == model[key], (case, key, actual[key], model[key])
    for key in ('limits', 'size'):
        assert all(math.isclose(a, b, abs_tol=1e-10) for a, b in zip(actual[key], model[key])), (case, key, actual[key], model[key])
    assert actual['tickLabels'] == model['tickLabels'], (case, 'visible tick labels', actual['tickLabels'], model['tickLabels'])
    assert len(actual['ticks']) == len(model['ticks']) and all(math.isclose(a, b, abs_tol=1e-10) for a, b in zip(actual['ticks'], model['ticks'])), (case, 'visible ticks')
    if model['line'] and len(model['values']) == 2 and model['values'][0] == model['values'][1]:
        inspect_constant_line(Path(model['script']).parent / 'report/pic/wl.png', model['lineColor'])
        inspect_constant_line(case / 'report/pic/native.png', model['lineColor'])
        raster_cases += 2
    for value, position in zip(model['values'], actual['labelPositions']):
        expected = value + model['labelOffset'] if model['line'] else value if model['horizontal'] else max(0, value)
        assert math.isclose(position[0 if model['horizontal'] else 1], expected, abs_tol=1e-10), (case, 'label position')
    left, bottom, width, height = actual['bounds']; w, h = model['size']
    actual['plot'] = [left*w, (1-bottom-height)*h, width*w, height*h]
    actual['nativePlotDifference'] = [a-b for a, b in zip(model['plot'], actual['plot'])]
    assert all(abs(delta) <= 2 for delta in actual['nativePlotDifference']), (case, 'axes geometry exceeds 2px', actual['nativePlotDifference'])
    differences.append({'case': case.name, 'difference': actual['nativePlotDifference']})
    (case / 'original.json').write_text(json.dumps(actual, ensure_ascii=False, indent=2), encoding='utf8')
    theme = ('commercial', 'dark', 'red', 'green', 'white')[model['theme'] - 6]
    template = templates / ('sw_' + theme + '.pptx'); code = textwrap.dedent('\n'.join(model['lines']))
    for kind in ('original', 'same-image'):
        prs = Presentation(str(template))
        scope = dict(helper, prs=prs, input_ppt=str(template), os=os, Pt=Pt, Cm=Cm, copy=copy, RGBColor=RGBColor, parse_xml=parse_xml)
        exec((root / 'table-helper.py').read_text(encoding='utf8'), scope)
        program = code if kind == 'original' else re.sub(r'^wl_png_path = .*$', lambda _: 'wl_png_path = ' + repr(str(case / 'report/pic/native.png')), code, flags=re.M)
        exec(program, scope)
        for index in sorted(set(model['deleted']) | set(range(1, 14)) | set(range(32, 107)), reverse=True):
            page = prs.slides._sldIdLst[index]; prs.part.drop_rel(page.rId); prs.slides._sldIdLst.remove(page)
        reference = case / (kind + '.pptx'); helper['save_tax_presentation'](prs, str(reference))
        native, original = read(case / 'native.pptx'), read(reference)
        assert [p[0] for p in native] == [p[0] for p in original], (case, 'editable chapter XML')
        a, b = native[1][1], original[1][1]
        assert a[0]['off'] == b[0]['off'] and a[0]['ext']['cy'] == b[0]['ext']['cy'], (case, 'image position/height', a[0], b[0])
        if kind == 'same-image':
            assert a == b, (case, 'same-image dimensions/media')
        else:
            assert a[1] != b[1], (case, 'independent rendering')
    count += 1
    print('PASS original chart and chapter:', case.name, flush=True)
assert count == 180 and raster_cases == 10, (count, raster_cases)
(root / 'layout-differences.json').write_text(json.dumps(differences, indent=2), encoding='utf8')
print('PASS 180 actual Matplotlib models, 360 chapter/reference pairs and 10 constant-line raster checks; axes within 2px, not full pixel parity')
