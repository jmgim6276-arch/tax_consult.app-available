"""Regenerate the caption-free artwork from the 1208 originals using Pillow."""
import argparse
from pathlib import Path
from PIL import Image, ImageChops, ImageSequence

ROOT = Path(__file__).resolve().parents[1] / "app/assets"
OUT = ROOT / "financial-motion"


def sheet(source, name, crop, check):
    with Image.open(ROOT / "original-help" / (source + ".gif")) as movie:
        atlas = None
        for i, frame in enumerate(ImageSequence.Iterator(movie)):
            tile = crop(frame.convert("RGB"), i)
            if atlas is None:
                atlas = Image.new("RGB", (tile.width * 8, tile.height * ((movie.n_frames + 7) // 8)))
            atlas.paste(tile, (i % 8 * tile.width, i // 8 * tile.height))
        target = OUT / (name + ".png")
        if check:
            with Image.open(target) as saved:
                if saved.size != atlas.size or ImageChops.difference(saved.convert("RGB"), atlas).getbbox():
                    raise ValueError(f"{name} differs from the original animation")
        else:
            atlas.save(target, optimize=True)


def shine(image, _):
    # The caption occupies the middle rows. Track the original diagonal beam
    # from the uninterrupted top scanline, extending the edge pixels at each end.
    w, h = image.size
    row = image.crop((5, 2, w - 5, 3))
    tile = Image.new("RGB", (w, h))
    for y in range(h):
        offset = round(0.8 * (y - 2))
        line = Image.new("RGB", (w, 1), row.getpixel((0, 0)))
        line.paste(row, (5 + offset, 0))
        right = min(w, max(0, w - 5 + offset))
        if right < w:
            line.paste(row.getpixel((row.width - 1, 0)), (right, 0, w, 1))
        tile.paste(line, (0, y))
    return tile


def arrow(image, i):
    # Original arrow is visible in frames 20..87. Outside this interval
    # the animated caption periodically moves into the same source rectangle.
    return image.crop((28, 3, 54, 27)) if 20 <= i <= 87 else Image.new("RGB", (26, 24), image.getpixel((17, 15)))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="compare every decoded tile without writing")
    check = parser.parse_args().check
    if not check:
        OUT.mkdir(exist_ok=True)
    for i, (wx, ix) in enumerate(zip((7, 260, 513, 766), (201, 455, 709, 963))):
        sheet("cwtj", f"wave-{i}", lambda im, _, x=wx: im.crop((x, 111, x + 243, 179)), check)
        sheet("cwtj", f"icon-{i}", lambda im, _, x=ix: im.crop((x, 4, x + 47, 41)), check)
    sheet("lrje", "profit", lambda im, _: im.crop((25, 58, 224, 151)), check)
    sheet("return", "back", arrow, check)
    for name in ("report", "dccwtj", "dcswtj"):
        sheet(name, name, shine, check)
    if check:
        print("Verified all 13 caption-free sheets against the original decoded frames.")
