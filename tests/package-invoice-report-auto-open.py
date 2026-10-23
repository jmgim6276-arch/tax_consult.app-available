"""Stage the Issue97 candidate from the verified 02 package; preserve the base."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
from concurrent.futures import ThreadPoolExecutor

def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()

def inside(root, relative):
    path = (root / relative).resolve()
    if root not in path.parents:
        raise ValueError('Path outside package: ' + relative)
    return path

p = argparse.ArgumentParser()
p.add_argument('--base', type=Path, required=True)
p.add_argument('--destination', type=Path, required=True)
p.add_argument('--checkpoint', required=True)
a = p.parse_args()
repo = Path(__file__).resolve().parents[1]
base, target = a.base.resolve(), a.destination.resolve()
baseline = 'bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03'
assert sha(base / 'manifest.json') == baseline
assert not target.exists() and base not in target.parents
assert not subprocess.check_output(['git', 'status', '--porcelain'], cwd=repo, text=True).strip()
commit = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=repo, text=True).strip()
assert subprocess.check_output(['git', 'rev-parse', a.checkpoint+'^{commit}'], cwd=repo, text=True).strip() == commit
manifest = json.loads((base / 'manifest.json').read_text(encoding='utf-8-sig'))
assert manifest['sourceCommit'] == '33b6de3b8532541433c8d59cef46ad1b3ce77f72'
exe = repo / 'build/business-engine/release/caishui-ui-shell.exe'
makefile = (exe.parent.parent / 'Makefile.Release').read_text()
flags = next(x for x in makefile.splitlines() if x.startswith('CXXFLAGS '))
assert '-O2' in flags and '-ffloat-store' not in flags and 'CAISHUI_BUSINESS_ENGINE' in makefile
target.mkdir(parents=True)
jobs = []
for entry in manifest['files']:
    original, dest = inside(base, entry['path']), inside(target, entry['path'])
    dest.parent.mkdir(parents=True, exist_ok=True)
    jobs.append((entry, original, dest))

def transfer(job):
    entry, original, dest = job
    if original.stat().st_size != entry['bytes'] or sha(original) != entry['sha256']:
        raise ValueError('Base drift: ' + entry['path'])
    source = exe if entry['path'] == 'program/caishui-ui-shell.exe' else original
    shutil.copy2(source, dest)
    entry.update(bytes=dest.stat().st_size, sha256=sha(dest))
    assert entry['sha256'] == sha(source)

with ThreadPoolExecutor(max_workers=8) as pool:
    list(pool.map(transfer, jobs))
manifest.update(sourceCommit=commit, sourceCheckpoint=a.checkpoint,
    baseRuntimeSource=manifest['sourceCommit'], baseManifestSha256=baseline,
    scope='Issue97: automatically open generated invoice HTML; remove redundant viewer',
    runtimeVerification='Pending exact-candidate verification; recorded separately',
    moduleUserAccepted=False, userIntegrationAccepted=False, cleanWindowsTested=False)
manifest['build']['flags'] = flags
(target/'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
manifest_hash = sha(target/'manifest.json')
shutil.copy2(base/'START_ABSOLUTE.cmd', target/'START_ABSOLUTE.cmd')
(target/'CHECK_COPY.cmd').write_bytes((base/'CHECK_COPY.cmd').read_bytes().replace(baseline.encode(), manifest_hash.encode()))
identity = dict(package=str(target), sourceCommit=commit, checkpoint=a.checkpoint,
    manifestSha256=manifest_hash, exeSha256=sha(target/'program/caishui-ui-shell.exe'),
    files=len(manifest['files']), resourceBase=str(base), baseManifestSha256=baseline)
(target/'CANDIDATE_IDENTITY.json').write_text(json.dumps(identity, indent=2)+'\n', encoding='utf-8')
print(json.dumps(identity))
