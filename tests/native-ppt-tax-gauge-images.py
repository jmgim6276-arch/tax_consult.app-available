"""PNG validity and review previews; does not certify gauge raster parity."""
from pathlib import Path
import json
import sys
from PIL import Image

root=Path(sys.argv[1]).resolve()
records=[]
for case in sorted(root.glob("case-*")):
    for name,path in (("native",case/"gauge-native.png"),("original",case/"report/pic/fs.png")):
        with Image.open(path) as source:
            source.load()
            assert source.format=="PNG" and source.size==(640,480) and "A" in source.getbands(),path
            assert all(abs(v-100)<.1 for v in source.info['dpi']),path
            rgba=source.convert('RGBA');alpha=rgba.getchannel('A')
            assert alpha.getextrema()==(0,255),path
            bounds=alpha.getbbox();assert bounds and bounds[0]>0 and bounds[1]>0 and bounds[2]<640 and bounds[3]<480,(path,bounds)
            records.append({'case':case.name,'kind':name,'alphaBounds':list(bounds)})
            background=Image.new('RGBA',rgba.size,'white');background.alpha_composite(rgba)
            background.convert('RGB').save(case/(name+'-preview.png'))
assert len(records)==120,len(records)
(root/'gauge-image-evidence.json').write_text(json.dumps(records,indent=2),encoding='utf-8')
print('PASS 60 gauge PNG pairs: 640x480, alpha, DPI and visible margins; visual parity remains separate')
