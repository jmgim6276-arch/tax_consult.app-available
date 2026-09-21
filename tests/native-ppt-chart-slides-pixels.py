"""Same-image placement must render identically in actual PowerPoint exports."""
from pathlib import Path
import sys
from PIL import Image, ImageChops

root = Path(sys.argv[1]).resolve()
count = 0
for original in sorted(root.glob("*-placement-original-*.png")):
    native = original.with_name(original.name.replace("-original-", "-native-"))
    with Image.open(original) as a, Image.open(native) as b:
        assert a.size == b.size == (1280, 720), original
        diff = ImageChops.difference(a.convert("RGB"), b.convert("RGB"))
        assert diff.getbbox() is None, (original, diff.getbbox())
    count += 1
assert count == 18, count
print("PASS 18 same-image PowerPoint page pairs are pixel-identical; Qt chart raster parity is not asserted")
