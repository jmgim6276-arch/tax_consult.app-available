"""Check both actual radar rasters; write contact sheets for visual review.

This checks image integrity and layout bounds, not pixel-identical typography.
"""
from pathlib import Path
import json
import sys
from PIL import Image, ImageDraw

root=Path(sys.argv[1]).resolve()
records=[]
for case in sorted(p for p in root.glob('case-*') if p.is_dir()):
    images=[]
    sizes=[]
    for name in ('report/pic/radar.png','radar-native.png'):
        with Image.open(case/name) as source:
            source.load()
            assert source.format=='PNG' and source.mode=='RGBA'
            assert 400<=source.width<=650 and 400<=source.height<=550
            assert all(abs(dpi-100)<.1 for dpi in source.info['dpi'])
            alpha=source.getchannel('A')
            assert alpha.getextrema()==(0,255)
            bbox=alpha.getbbox()
            assert bbox[0]>=7 and bbox[1]>=7 and source.width-bbox[2]>=7 and source.height-bbox[3]>=7,(case,name,'clipped edge',bbox)
            bg=Image.new('RGBA',source.size,'#252525' if case.name.endswith('-7') else 'white')
            bg.alpha_composite(source)
            images.append(bg.convert('RGB'));sizes.append(list(source.size))
    assert all(abs(a-b)<=5 for a,b in zip(*sizes)),(case,'tight layout dimensions differ',sizes)
    sheet=Image.new('RGB',(1300,600),'white');draw=ImageDraw.Draw(sheet)
    for i,im in enumerate(images):
        sheet.paste(im,(650*i,40));draw.text((650*i+10,10),case.name+(' corrected reference' if i==0 else ' native candidate'),fill='black')
    sheet.save(case/'radar-comparison.png')
    records.append({'case':case.name,'referenceSize':sizes[0],'nativeSize':sizes[1]})
assert len(records)==60,len(records)
(root/'radar-image-evidence.json').write_text(json.dumps(records,indent=2),encoding='utf-8')
print('PASS 60 radar PNG pairs: dimensions within 5 pixels, transparency, DPI, content margins; visual review remains separate')
