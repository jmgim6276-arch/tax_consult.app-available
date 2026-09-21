"""Inspect overview PNG structure and build a local original/candidate gallery.

Usage: python SCRIPT OUTPUT_ROOT
Pillow is a QA dependency only. Passing this script is not visual parity.
"""
import html
import json
from pathlib import Path
import sys
from PIL import Image

root = Path(sys.argv[1]).resolve()
rows = []
records = []
names = ("zzcbh.png", "zfzbh.png", "lrbwhole.png")
for case in sorted(root.glob("case-*")):
    for kind, original_name in enumerate(names):
        model = json.loads((case / f"native-{kind}.json").read_text(encoding="utf-8"))
        record = {"case": case.name, "kind": kind, "images": {}}
        previews = []
        for label, path in (("original", case / "report" / "pic" / original_name),
                            ("native", case / f"native-{kind}.png")):
            with Image.open(path) as source:
                source.load()
                assert source.format == "PNG" and "A" in source.getbands(), path
                dpi = source.info.get("dpi", ())
                assert len(dpi) == 2 and all(abs(value - 100) < 0.1 for value in dpi), (path, dpi)
                image = source.convert("RGBA")
                alpha = image.getchannel("A")
                assert alpha.getextrema() == (0, 255), path
                bounds = alpha.getbbox()
                assert bounds and bounds[0] > 0 and bounds[1] > 0, (path, bounds)
                assert bounds[2] < image.width and bounds[3] < image.height, (path, bounds)
                record["images"][label] = {"size": list(image.size), "alphaBounds": list(bounds), "dpi": list(dpi)}
                preview = Image.new("RGBA", image.size, "#273340" if model["dark"] else "white")
                preview.alpha_composite(image)
                output = case / f"{label}-{kind}-preview.png"
                preview.convert("RGB").save(output)
                previews.append(output.relative_to(root).as_posix())
        heading = html.escape(f"{case.name} / {kind}")
        rows.append(f'<section><h2>{heading}</h2><div class="pair">' + "".join(
            f'<figure><figcaption>{label}</figcaption><img src="{html.escape(path, quote=True)}"></figure>'
            for label, path in zip(("Original", "Native candidate"), previews)) + '</div></section>')
        records.append(record)
assert len(records) == 90, len(records)
(root / "image-evidence.json").write_text(json.dumps(records, indent=2), encoding="utf-8")
(root / "comparison.html").write_text('''<!doctype html><meta charset="utf-8">
<title>Native overview chart comparison</title>
<style>body{font:16px sans-serif;margin:24px;background:#eee;color:#222}
.pair{display:flex;gap:12px;align-items:start}figure{margin:0;width:50%;overflow:auto;background:white}
img{display:block;max-width:100%;height:auto}figcaption{padding:8px}section{margin:28px 0}</style>
<h1>Original / native overview charts</h1>
<p>90 structural PNG checks passed. This gallery does not assert visual parity.
Images are composited on a review background; report assets remain transparent.</p>
''' + "\n".join(rows), encoding="utf-8")
print("PASS 90 PNG pairs: decoding, alpha, DPI, visible border; visual acceptance remains separate")
print(root / "comparison.html")
