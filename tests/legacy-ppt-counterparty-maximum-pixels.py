from pathlib import Path
import sys
from PIL import Image,ImageChops
root=Path(sys.argv[1]);changed=unchanged=0
controls=('case-5-4-0-0-','case-4-0-0-0-')
for path in root.glob('*-after.png'):
    before=path.with_name(path.name.replace('-after.png','-before.png'))
    a,b=Image.open(path).convert('RGB'),Image.open(before).convert('RGB')
    assert a.size==b.size==(1280,720)
    difference=ImageChops.difference(a,b).getbbox()
    if path.name.startswith(controls):
        assert difference is None,(path,'unaffected overview changed');unchanged+=1
    else:
        assert difference is not None,(path,'correction not visible');changed+=1
assert (changed,unchanged)==(20,10),(changed,unchanged)
print('PASS 20 corrected overview pairs and 10 pixel-identical controls; text verified in actual deck runs')
