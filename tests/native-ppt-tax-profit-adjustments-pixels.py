"""Require every selected text page; pixel parity does not waive overflow findings."""
from pathlib import Path
import json
import sys
from PIL import Image, ImageChops

reports, root = map(Path, sys.argv[1:])
cases = ['case-0-0-0-0', 'case-1-0-0-0', 'case-7-0-0-0', 'case-15-0-0-0',
         'case-63-0-0-0', 'case-127-0-0-0', 'case-127-1-0-0', 'case-127-0-1-0']
count = 0
for case in cases:
    metadata = json.loads((reports / (case + '.json')).read_text(encoding='utf8'))
    pages = 1 + len(set(range(88, 101)) - set(metadata['deleted'])) + len(metadata['continuations'])
    for theme in ('commercial', 'dark', 'red', 'green', 'white'):
        for page in range(1 if pages == 1 else 2, pages + 1):
            name = case + '-' + theme
            a = Image.open(root / f'{name}-native-{page}.png').convert('RGB')
            b = Image.open(root / f'{name}-reference-{page}.png').convert('RGB')
            assert a.size == b.size == (1280, 720)
            assert ImageChops.difference(a, b).getbbox() is None, (name, page)
            count += 1
layout = json.loads((root / 'table-layout.json').read_text(encoding='utf-8-sig'))
assert layout['screens'] == count * 2
assert layout['cells'] == len(layout['records'])
assert layout['failures'] == sum(record['failed'] for record in layout['records'])
print(f'PASS {count} text page pixel pairs; {layout["failures"]} cell overflow findings remain separate')
