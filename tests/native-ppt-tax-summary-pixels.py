from pathlib import Path
import sys
from PIL import Image,ImageChops

root=Path(sys.argv[1]).resolve()
count=0
for original in sorted(root.glob("*-original-*.png")):
    native=original.with_name(original.name.replace("-original-","-native-"))
    with Image.open(original) as a,Image.open(native) as b:
        assert a.size==b.size==(1280,720),original
        assert ImageChops.difference(a.convert("RGB"),b.convert("RGB")).getbbox() is None,original
    count+=1
assert count==30,count
print("PASS 30 tax summary PowerPoint page pairs are pixel-identical; gauge/radar images excluded")
