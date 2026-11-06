"""Extract the fixed pure-Python payslip dependencies into a new component directory."""
import argparse
import hashlib
import json
import zipfile
from pathlib import Path

p = argparse.ArgumentParser()
p.add_argument('--wheels', required=True)
p.add_argument('--destination', required=True)
a = p.parse_args()
repo = Path(__file__).resolve().parents[1]
lock = json.loads((repo / 'app/payslip-dependencies.lock.json').read_text(encoding='utf8'))
target = Path(a.destination).resolve()
if target.exists():
    raise ValueError('Use a new component directory')
wheels = []
for entry in lock:
    path = Path(a.wheels) / entry['url'].split('/')[-1]
    if hashlib.sha256(path.read_bytes()).hexdigest() != entry['sha256']:
        raise ValueError('Wheel identity mismatch: ' + entry['name'])
    wheels.append(path)
target.mkdir(parents=True)
for wheel in wheels:
    with zipfile.ZipFile(wheel) as z:
        for entry in z.infolist():
            output = (target / entry.filename).resolve()
            output.relative_to(target)
        z.extractall(target)
entries = [dict(path=str(f.relative_to(target)).replace('\\', '/'), bytes=f.stat().st_size,
                sha256=hashlib.sha256(f.read_bytes()).hexdigest()) for f in sorted(target.rglob('*')) if f.is_file()]
(target.parent / (target.name + '-manifest.json')).write_text(json.dumps({'files': entries}, indent=2), encoding='utf8')
print(json.dumps({'files': len(entries), 'destination': str(target)}))
