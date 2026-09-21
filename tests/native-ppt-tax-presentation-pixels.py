from pathlib import Path
import json
import sys
from PIL import Image, ImageChops

reports, root = map(Path, sys.argv[1:])
cases = json.loads((reports / 'composition.json').read_text(encoding='utf8'))
count = 0
differences = []
for case in cases:
    for page in range(1, case['pages'] + 1):
        stem = case['case']
        a = Image.open(root / f'{stem}-native-{page}.png').convert('RGB')
        b = Image.open(root / f'{stem}-reference-{page}.png').convert('RGB')
        assert a.size == b.size == (1280, 720)
        difference = ImageChops.difference(a, b)
        if difference.getbbox() is not None:
            differences.append({'case': stem, 'page': page, 'bounds': difference.getbbox(),
                                'pixels': sum(pixel != (0, 0, 0) for pixel in difference.getdata())})
        count += 1
assert len(cases) == 20
layout = json.loads((root / 'table-layout.json').read_text(encoding='utf-8-sig'))
assert layout['screens'] == count * 2
(root / 'pixel-differences.json').write_text(json.dumps(differences, indent=2), encoding='utf8')
assert not differences, (len(differences), 'full page pixel mismatches', differences[:3])
print(f'PASS {count} full-report same-PNG page pairs; {layout["failures"]} separate table-bound findings')
