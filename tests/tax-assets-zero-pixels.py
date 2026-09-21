from pathlib import Path
import sys
from PIL import Image, ImageChops
root=Path(sys.argv[1]);count=0
for path in root.glob('*-native.png'):
    reference=path.with_name(path.name.replace('-native.png','-same-image.png'))
    a,b=(Image.open(p).convert('RGB') for p in (path,reference))
    assert a.size==b.size==(1280,720)
    assert ImageChops.difference(a,b).getbbox() is None,(path,'same-image placement mismatch')
    original=Image.open(path.with_name(path.name.replace('-native.png','-original.png')))
    assert original.size==a.size
    count+=1
assert count==40,count
print('PASS 40 same-PNG original/native overview pairs; actual Qt/Matplotlib rasters are independent')
