"""Report asset tables outside slide bounds; a match to legacy is not visual acceptance."""
from pathlib import Path
import json,sys
from pptx import Presentation
root=Path(sys.argv[1]);findings=[];files=0
for theme in ('commercial','dark','red','green','white'):
    for kind in ('native','reference'):
        path=root/('case-15-0-0-0-%s-%s.pptx'%(theme,kind));prs=Presentation(str(path));files+=1
        for page,slide in enumerate(prs.slides,1):
            for shape in slide.shapes:
                if shape.has_table and (shape.left<0 or shape.top<0 or shape.left+shape.width>prs.slide_width or shape.top+shape.height>prs.slide_height):
                    findings.append({'file':path.name,'page':page,'rows':len(shape.table.rows),
                        'bottom':shape.top+shape.height,'slideHeight':prs.slide_height})
(root/'table-bounds.json').write_text(json.dumps({'files':files,'findings':findings},ensure_ascii=False,indent=2),encoding='utf8')
print('Checked',files,'15-asset original/native chapters;',len(findings),'tables outside slide bounds')
sys.exit(1 if findings else 0)
