from pathlib import Path
import sys
from PIL import Image,ImageChops
root=Path(sys.argv[1]);changed=unchanged=0
for path in root.glob('*-after.png'):
    previous=path.with_name(path.name.replace('-after.png','-before.png'))
    a,b=Image.open(path).convert('RGB'),Image.open(previous).convert('RGB')
    assert a.size==b.size==(1280,720)
    difference=ImageChops.difference(a,b).getbbox()
    if path.name.startswith('case-0-'):
        assert difference is not None,(path,'zero revenue fix absent');changed+=1
    else:
        assert difference is None,(path,'nonzero control changed');unchanged+=1
assert changed==10 and unchanged==20,(changed,unchanged)
print('PASS 10 changed zero-revenue pages and 20 pixel-identical positive/negative revenue controls')
