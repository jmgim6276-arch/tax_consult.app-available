from pathlib import Path
import sys
from PIL import Image,ImageChops
root=Path(sys.argv[1]);count=0
for path in root.glob('*-native-*.png'):
    reference=path.with_name(path.name.replace('-native-','-reference-'))
    a,b=Image.open(path).convert('RGB'),Image.open(reference).convert('RGB')
    assert a.size==b.size==(1280,720)
    assert ImageChops.difference(a,b).getbbox() is None,(path,'owners-equity text page mismatch')
    count+=1
assert count==145,count
print('PASS 145 identical text/reference pages; charts and full reports are not covered')
