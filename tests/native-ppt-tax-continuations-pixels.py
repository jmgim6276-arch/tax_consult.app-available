from pathlib import Path
import sys
from PIL import Image,ImageChops
root=Path(sys.argv[1]);count=0
for candidate in root.glob('*-native-*.png'):
    reference=candidate.with_name(candidate.name.replace('-native-','-reference-'))
    a,b=Image.open(candidate).convert('RGB'),Image.open(reference).convert('RGB')
    assert a.size==b.size==(1280,720)
    assert ImageChops.difference(a,b).getbbox() is None,(candidate,'continuation visual mismatch')
    count+=1
assert count==75,count
print('PASS 75 pixel-identical continuation/reference pairs; software identity is recorded separately')
