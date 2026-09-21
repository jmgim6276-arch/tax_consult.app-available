"""Compare the selected financial sections rendered by PowerPoint (QA Pillow)."""
from pathlib import Path
import sys
from PIL import Image, ImageChops

root = Path(sys.argv[1])
count = 0
for theme in ("commercial","dark","red","green","white"):
    names = [f"summary_{theme}_{i}" for i in (1,7,9)]
    names += [f"table_{theme}_{cols}_{rows}" for cols,rows in ((4,9),(4,13),(6,11),(6,13))]
    for name in names:
        old = Image.open(root / f"{name}-original.png").convert("RGB")
        new = Image.open(root / f"{name}-native.png").convert("RGB")
        assert old.size == new.size == (1280,720), name
        diff = ImageChops.difference(old,new).getbbox()
        assert diff is None, (name,diff)
        count += 1
assert count == 35
print("PASS 35 original/native summary and indicator-table page pairs: pixel-identical")
