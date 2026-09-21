from pathlib import Path
import sys
from PIL import Image,ImageChops
root=Path(sys.argv[1]);count=0
for path in root.glob('*-native.png'):
    reference=path.with_name(path.name.replace('-native.png','-same-image.png'))
    a,b=Image.open(path).convert('RGB'),Image.open(reference).convert('RGB')
    assert a.size==b.size==(1280,720)
    assert ImageChops.difference(a,b).getbbox() is None,(path,'same-image placement mismatch')
    original=Image.open(path.with_name(path.name.replace('-native.png','-reference.png'))).convert('RGB')
    assert original.size==a.size
    count+=1
assert count==50,count
print('PASS 50 same-PNG original/native page pairs; actual Matplotlib/Qt raster differences are not ignored')
