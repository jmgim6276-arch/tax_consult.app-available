"""Optional PowerPoint visual oracle, requiring Pillow only on the QA machine.

Run native-ppt-sections-render.ps1 first. Usage: SCRIPT VISUAL_DIRECTORY
"""
from pathlib import Path
import sys
from PIL import Image, ImageChops

root = Path(sys.argv[1])
count = 0
for kind in ("cw", "sw"):
    for theme in ("commercial", "dark", "red", "green", "white"):
        for sample in (1, 4):
            name = f"{kind}_{theme}_{sample}"
            for page in range(1, 4):
                old = Image.open(root / f"{name}-original" / f"page-{page}.png").convert("RGB")
                new = Image.open(root / f"{name}-native" / f"page-{page}.png").convert("RGB")
                assert old.size == new.size == (1280, 720), name
                diff = ImageChops.difference(old, new).getbbox()
                assert diff is None, (name, page, diff)
                count += 1
assert count == 60
print("PASS 60 original/native PowerPoint page pairs: pixel-identical at 1280x720")
