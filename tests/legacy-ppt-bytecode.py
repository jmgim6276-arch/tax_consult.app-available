"""Exercise the real PPT worker with a stale, isolated sitecustomize cache."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import struct
import subprocess


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--python', required=True, type=Path)
    parser.add_argument('--runner', required=True, type=Path)
    parser.add_argument('--work-dir', required=True, type=Path)
    args = parser.parse_args()
    python = args.python.resolve()
    original = python.parent
    source_site = original / 'Lib/site-packages'
    cache_files = list((source_site / '__pycache__').glob('sitecustomize.cpython-*.pyc'))
    if len(cache_files) != 1:
        raise RuntimeError('Expected one bundled sitecustomize bytecode cache')
    source_cache = cache_files[0]
    original_hash = sha(source_cache)
    work = args.work_dir.resolve()
    if work.exists() or original == work or original in work.parents:
        raise RuntimeError('Use a new work directory outside the supplied runtime')
    runtime = work / 'runtime'
    runtime.mkdir(parents=True)
    # The real third-party modules are read from their supplied location. Only
    # the interpreter files and the intentionally stale cache need private copies.
    for file in original.iterdir():
        if file.is_file():
            shutil.copy2(file, runtime / file.name)
    site = runtime / 'Lib/site-packages'
    (site / '__pycache__').mkdir(parents=True)
    customization = site / 'sitecustomize.py'
    shutil.copy2(source_site / 'sitecustomize.py', customization)
    cache = site / '__pycache__' / source_cache.name
    shutil.copy2(source_cache, cache)
    stamp = 978307200
    if struct.unpack_from('<I', cache.read_bytes(), 8)[0] == stamp:
        raise RuntimeError('Fixture timestamp unexpectedly matches the cache')
    os.utime(customization, (stamp, stamp))
    path_config = next(runtime.glob('python*._pth'))
    stdlib = next(runtime.glob('python*.zip')).name
    path_config.write_text('\n'.join((stdlib, '.', 'Lib/site-packages', source_site.as_posix(), 'import site', '')), encoding='utf-8')
    environment = os.environ.copy()
    environment['PYTHONDONTWRITEBYTECODE'] = '1'
    result = subprocess.run([str(args.runner.resolve()), str(runtime / python.name), str(cache)],
                            capture_output=True, text=True, timeout=45, env=environment)
    evidence = {'exitCode': result.returncode, 'stdout': result.stdout.strip(),
                'stderr': result.stderr.strip(), 'beforeSha256': original_hash,
                'afterSha256': sha(cache), 'originalRuntimeCacheUnchanged': sha(source_cache) == original_hash}
    (work / 'result.json').write_text(json.dumps(evidence, indent=2), encoding='utf-8')
    print(json.dumps(evidence))
    if not evidence['originalRuntimeCacheUnchanged']:
        raise RuntimeError('The supplied runtime was modified')
    return result.returncode


if __name__ == '__main__':
    raise SystemExit(main())
