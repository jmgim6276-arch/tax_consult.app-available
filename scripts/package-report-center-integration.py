"""Create a new complete candidate from the pinned invoice fix02 resources."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess

def sha(path):
    return hashlib.file_digest(path.open('rb'), 'sha256').hexdigest()

p = argparse.ArgumentParser()
p.add_argument('--base', type=Path, required=True)
p.add_argument('--destination', type=Path, required=True)
p.add_argument('--checkpoint', required=True)
a = p.parse_args()
repo = Path(__file__).resolve().parents[1]
base, target = a.base.resolve(), a.destination.resolve()
baseline = '124b8af79785b16c8d2ad9b5f907706c447130c2597c1684db472c35d09b0dd5'
assert sha(base / 'manifest.json') == baseline
assert not target.exists() and base not in target.parents
assert not subprocess.check_output(['git', 'status', '--porcelain'], cwd=repo, text=True).strip()
commit = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=repo, text=True).strip()
manifest = json.loads((base / 'manifest.json').read_text(encoding='utf-8-sig'))
exe = repo / 'build/business-engine/release/caishui-ui-shell.exe'
flags = next(x for x in (repo / 'build/business-engine/Makefile.Release').read_text().splitlines() if x.startswith('CXXFLAGS '))
assert '-O2' in flags and '-ffloat-store' not in flags
target.mkdir(parents=True)
for entry in manifest['files']:
    source = (base / entry['path']).resolve()
    dest = (target / entry['path']).resolve()
    assert base in source.parents and target in dest.parents
    assert source.stat().st_size == entry['bytes'] and sha(source) == entry['sha256'], entry['path']
    dest.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(exe if entry['path'] == 'program/caishui-ui-shell.exe' else source, dest)
    entry.update(bytes=dest.stat().st_size, sha256=sha(dest))
manifest.update(sourceCommit=commit, sourceCheckpoint=a.checkpoint,
    baseRuntimeSource='adea45c0a06a14f4080a6e23997d2deabb2f7974', baseManifestSha256=baseline,
    scope='Issue93 authorized PR142-145 integration; six existing report entries; video courses removed',
    runtimeVerification='Pending exact-candidate verification', userIntegrationAccepted=False,
    cleanWindowsTested=False)
manifest['build']['flags'] = flags
manifest['moduleSources'] = {
    '142': 'b69e3fb1cbc46336508bb4bbf545d52a260de741',
    '143': '517ef0d32943179c5a0f00182c94a51790f15d40',
    '144': 'b1310215d132dd0431c432e473ed7b2837a06401',
    '145': '7afb1fd530eb8bfd7496c8e92e96fcbffa74323c'}
(target / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
manifest_hash = sha(target / 'manifest.json')
shutil.copy2(base / 'START_ABSOLUTE.cmd', target / 'START_ABSOLUTE.cmd')
(target / 'CHECK_COPY.cmd').write_bytes((base / 'CHECK_COPY.cmd').read_bytes().replace(baseline.encode(), manifest_hash.encode()))
record = dict(package=str(target), sourceCommit=commit, checkpoint=a.checkpoint,
    manifestSha256=manifest_hash, exeSha256=sha(target / 'program/caishui-ui-shell.exe'), files=len(manifest['files']),
    resourceBase=str(base), baseManifestSha256=baseline)
(target / 'CANDIDATE_IDENTITY.json').write_text(json.dumps(record, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
print(json.dumps(record, ensure_ascii=False))
