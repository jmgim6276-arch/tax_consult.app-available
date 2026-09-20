"""Read-only evidence inventory. Never copy private assets or source contents."""
import argparse
import csv
import hashlib
import json
import re
from pathlib import Path


def inventory(assets, source):
    paths = sorted(p for p in assets.iterdir() if p.is_file())
    references_by_asset = {p.name: [] for p in paths}
    pattern = re.compile(r'(?<![A-Za-z0-9_])(' + '|'.join(re.escape(p.name) for p in paths)
                         + r')(?![A-Za-z0-9_])')
    for path in sorted(source.rglob('*')):
        if path.suffix.lower() in {'.cpp', '.h', '.ui', '.qrc'}:
            raw = path.read_bytes()
            try:
                content = raw.decode('utf-8-sig')
            except UnicodeDecodeError:
                content = raw.decode('gb18030', errors='replace')
            for index, line in enumerate(content.splitlines(), 1):
                for name in set(pattern.findall(line)):
                    references_by_asset[name].append(f'{path.relative_to(source).as_posix()}:{index}')
    rows, hashes = [], {}
    for path in paths:
        data = path.read_bytes()
        digest = hashlib.sha256(data).hexdigest()
        fmt = ('PNG' if data.startswith(b'\x89PNG\r\n\x1a\n') else
               'GIF' if data.startswith((b'GIF87a', b'GIF89a')) else
               'PPPPPP-header' if data.startswith(b'PPPPPP') else 'unrecognized')
        references = references_by_asset[path.name]
        embedded = path.name in {'hdgth', 'czgth', 'grdzqy', 'hhqy', '1ryxgs', 'xgmyxgs', 'ybryxgs'}
        rows.append(dict(asset=path.name, sha256=digest, bytes=len(data), format=fmt,
                         duplicate_of=hashes.get(digest, ''), source_references=';'.join(references),
                         feature='business-type-comparison' if embedded else 'pending-content-review',
                         purpose='创业主体类型说明图' if embedded else '待逐项核对画面与原操作入口',
                         destination='P5/P7: searchable help' if embedded else 'P0: classify before migration',
                         status='embedded; semantic/visual acceptance pending' if embedded else 'inventoried; not accepted',
                         evidence='docs/smart-tax-source-inventory-20260908.md' if embedded else 'file hash and source-reference scan only'))
        hashes.setdefault(digest, path.name)
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--assets', type=Path, required=True)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--expected-count', type=int, default=145)
    args = parser.parse_args()
    if not args.assets.is_dir() or not args.source.is_dir():
        parser.error('Both input directories must exist.')
    rows = inventory(args.assets, args.source)
    if len(rows) != args.expected_count:
        parser.error(f'Expected {args.expected_count} assets; found {len(rows)}. No output written.')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open('w', encoding='utf-8', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    print(json.dumps({'assets': len(rows), 'unique_hashes': len({r['sha256'] for r in rows}),
                      'source_linked': sum(bool(r['source_references']) for r in rows),
                      'accepted': 0}, ensure_ascii=False))


if __name__ == '__main__':
    main()
