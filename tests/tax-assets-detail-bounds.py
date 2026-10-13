from pathlib import Path
import json
import sys

root = Path(sys.argv[1])
cells = json.loads((root / 'table-layout.json').read_text(encoding='utf-8-sig'))
if (root / 'table-ink-layout.json').exists():
    refined = json.loads((root / 'table-ink-layout.json').read_text(encoding='utf-8-sig'))
    assert len(refined['records']) == len(cells['records'])
    for old, new in zip(cells['records'], refined['records']):
        assert all(new[key] == value for key, value in old.items()), 'raw measurement must remain intact'
    cells = refined
frames = json.loads((root / 'table-frames.json').read_text(encoding='utf-8-sig'))
expected_reports = int(sys.argv[2]) if len(sys.argv) > 2 else 20
assert frames['reports'] == expected_reports and frames['tables'] == len(frames['records'])
assert cells['cells'] == len(cells['records']) and cells['cells'] > 0
if expected_reports == 20:
    assert cells['cells'] >= 6775  # complete-report baseline; chapter-only corpus differs
bad_cells = [r for r in cells['records'] if r.get('inkWidth', r['width']) > r['availableWidth'] + .5 or r['height'] > r['availableHeight'] + .5]
bad_frames = [r for r in frames['records'] if r['left'] < -.5 or r['top'] < -.5 or r['right'] > r['pageWidth'] + .5 or r['bottom'] > r['pageHeight'] + .5]
print(f'{len(bad_cells)} text-bound failures / {cells["cells"]} cells; {len(bad_frames)} off-page tables / {frames["tables"]} tables')
assert not bad_cells and not bad_frames, 'asset detail readability remains incomplete'
