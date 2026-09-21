"""Compare new layout with the delivered PR #52 business content."""
from pathlib import Path
import copy,json,sys
from pptx import Presentation
before,after=map(Path,sys.argv[1:]);cases=wide=narrow=0
def canonical(n):return n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n]
def tables(prs):
    result=[]
    for slide in prs.slides:
        for shape in slide.shapes:
            if shape.has_table and shape.table.cell(0,3).text=='变动金额':
                assert shape.left>=0 and shape.left+shape.width<=prs.slide_width
                assert shape.top>=0 and shape.top+shape.height<=prs.slide_height
                result.extend([[cell.text for cell in row.cells] for row in list(shape.table.rows)[1:]])
    return result
def without_images(slide):
    root=copy.deepcopy(slide._element)
    for child in list(root.spTree):
        if child.tag.endswith('}pic'):root.spTree.remove(child)
    return canonical(root)
for path in sorted(after.glob('case-*/native.json')):
    old=json.loads((before/path.parent.name/'native.json').read_text(encoding='utf8'))
    new=json.loads(path.read_text(encoding='utf8'))
    for key in ('categories','deleted','title','axisTitle','line','labelOffsetX','labelOffsetPoints','labelOffsetsData','size','limits','ticks','tickLabels','plot'):
        assert old[key]==new[key],(path,key)
    for a,b in zip(old['series'],new['series']):
        assert a['values']==b['values'] and a['labels']==b['labels']
    a=Presentation(str(before/path.parent.name/'native.pptx'));b=Presentation(str(path.parent/'native.pptx'))
    assert tables(a)==tables(b),(path,'saved overview data')
    kept=[page for page in range(62,75) if page not in new['deleted']]
    assert [canonical(s._element) for s in list(a.slides)[-len(kept):]]==[canonical(s._element) for s in list(b.slides)[-len(kept):]],(path,'details and conclusions')
    if new['wideOverview']:
        assert len(b.slides)==len(a.slides)+1;wide+=1
    else:
        assert [without_images(s) for s in a.slides]==[without_images(s) for s in b.slides],(path,'unaffected narrow layout')
        narrow+=1
    cases+=1
assert cases==240 and wide>0 and narrow>0
print('PASS',cases,'unchanged business/chart cases;',wide,'wide layouts;',narrow,'unchanged narrow chapter layouts')
