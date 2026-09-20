"""Verify a purpose-review ledger against pinned metadata and private originals.

Requires Pillow only on the evidence-review workstation. Never exports image
pixels, OCR text, private source contents, or changes an input file. Passing
these checks establishes evidence identity, not policy or UI acceptance.
"""
import argparse
import csv
import hashlib
import io
import json
import re
import subprocess
from pathlib import Path

from PIL import Image


ROOT = Path(__file__).resolve().parents[1]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def verify(args):
    review = json.loads(args.review.read_text(encoding='utf-8'))
    require(review['schema_version'] == 1, 'Unsupported review schema.')
    baseline = review['inventory_baseline']
    require(re.fullmatch(r'[0-9a-f]{40}', baseline), 'Invalid baseline commit.')
    original_csv = subprocess.run(
        ['git', 'show', baseline + ':docs/legacy-assets-20260920.csv'],
        cwd=ROOT, capture_output=True, check=True).stdout.decode('utf-8')
    pinned = list(csv.DictReader(io.StringIO(original_csv)))
    with args.inventory.open(encoding='utf-8', newline='') as stream:
        current = list(csv.DictReader(stream))
    require(len(pinned) == len(current) == 145, 'The inventory must retain 145 rows.')
    require(len({x['asset'] for x in current}) == 145, 'Duplicate inventory names.')
    start, count = review['start_row'], review['count']
    require(1 <= start <= 145 and 1 <= count <= 146-start, 'Invalid batch range.')
    items = review['items']
    require(len(items) == count, 'Incomplete batch.')
    require(len({x['evidence_id'] for x in items}) == count, 'Duplicate evidence IDs.')
    immutable = ('asset', 'sha256', 'bytes', 'format', 'duplicate_of', 'source_references')
    for index, (before, after) in enumerate(zip(pinned, current), 1):
        require(all(before[k] == after[k] for k in immutable),
                f'Pinned metadata changed at row {index}.')
        if not start <= index < start+count:
            require(before == after, f'Unreviewed row {index} changed.')

    registered = set()
    for name in ('smarttaxengine.cpp', 'smarttaxrestoration.cpp'):
        registered.update(re.findall(r'Scenario\("([^"\n]+)"',
                                    (ROOT/'app'/name).read_text(encoding='utf-8')))
    frame_total, sample_total = 0, 0
    for index, item in enumerate(items, start):
        row = pinned[index-1]
        name = item['asset']
        require(Path(name).name == name and '/' not in name and '\\' not in name,
                'Unsafe asset name.')
        require(item['row'] == index and name == row['asset'], 'Batch order changed.')
        require(item['sha256'] == row['sha256'], f'Ledger hash differs: {name}.')
        for key in ('purpose', 'observed_sequence', 'current_coverage', 'legacy_entry',
                    'semantic_group', 'disposition', 'rule_review'):
            require(bool(item[key]), f'Missing {key}: {name}.')
        require(set(item['current_scenarios']) <= registered,
                f'Unregistered current scenario: {name}.')
        require(current[index-1]['purpose'] == item['purpose'] and
                current[index-1]['destination'] == item['disposition'] and
                current[index-1]['evidence'].endswith('#'+item['evidence_id']),
                f'Inventory/review mapping differs: {name}.')
        path = args.assets/name
        raw = path.read_bytes()
        require(digest(raw) == row['sha256'], f'Original hash mismatch: {name}.')
        wrapped = raw.startswith(b'PPPPPP')
        expected_decode = 'replace-PPPPPP-with-GIF89a-in-memory' if wrapped else 'native'
        require(item['decode'] == expected_decode, f'Decode record differs: {name}.')
        frames, elapsed = [], 0
        with Image.open(io.BytesIO(b'GIF89a'+raw[6:] if wrapped else raw)) as image:
            require([image.width, image.height] == [item['width'], item['height']],
                    f'Dimensions differ: {name}.')
            require(image.format == item['decoded_format'], f'Format differs: {name}.')
            for frame in range(image.n_frames):
                image.seek(frame)
                duration = image.info.get('duration', 0)
                frames.append(dict(frame=frame, start_ms=elapsed, duration_ms=duration,
                                   pixel_sha256=digest(image.convert('RGB').tobytes())))
                elapsed += duration
        require(len(frames) == item['frame_count'] and elapsed == item['duration_ms'],
                f'Timeline length differs: {name}.')
        require(digest(json.dumps(frames, sort_keys=True, separators=(',', ':')).encode())
                == item['timeline_sha256'], f'Composited frames differ: {name}.')
        samples = item['reviewed_frames']
        expected_samples = sorted({round((len(frames)-1)*p/5) for p in range(6)})
        require([x['frame'] for x in samples] == expected_samples,
                f'Incomplete time samples: {name}.')
        require(all(frame == frames[frame['frame']] for frame in samples),
                f'Sample identity differs: {name}.')
        require(digest(path.read_bytes()) == row['sha256'], f'Original changed: {name}.')
        frame_total += len(frames)
        sample_total += len(samples)

    source_count = 0
    if args.source:
        for source in review['source_files']:
            relative = Path(source['path'])
            require(not relative.is_absolute() and '..' not in relative.parts,
                    'Unsafe source reference.')
            require(digest((args.source/relative).read_bytes()) == source['sha256'],
                    'Historical source hash mismatch: '+relative.name)
            source_count += 1
        source_root = args.source/'岁月财税专家算税代码'
        for missing in review['missing_sources']:
            require(not (source_root/missing).exists(), 'Previously missing source now exists: '+missing)
    return dict(reviewed_assets=count, preserved_rows=145-count,
                decoded_frames=frame_total, reviewed_samples=sample_total,
                historical_source_hashes=source_count,
                source_checks='checked' if args.source else 'not-requested',
                originals_unchanged=True, evidence_identity='PASS',
                old_runtime='not-verified-by-this-tool', policy='not-verified-by-this-tool')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', type=Path, required=True)
    parser.add_argument('--source', type=Path)
    parser.add_argument('--review', type=Path, default=ROOT/'docs/legacy-asset-purpose-batch-01-20260920.json')
    parser.add_argument('--inventory', type=Path, default=ROOT/'docs/legacy-assets-20260920.csv')
    args = parser.parse_args()
    try:
        result = verify(args)
    except (OSError, ValueError, KeyError, subprocess.CalledProcessError) as error:
        parser.exit(1, 'Evidence verification failed: '+str(error)+'\n')
    print(json.dumps(result, ensure_ascii=False))


if __name__ == '__main__':
    main()
