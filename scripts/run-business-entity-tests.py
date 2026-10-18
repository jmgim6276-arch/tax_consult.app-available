"""Issue91 bounded Qt test runner; captures are explicit and never overwritten."""
import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import subprocess
import time


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--qt', type=Path, required=True)
    parser.add_argument('--native', action='store_true')
    parser.add_argument('--capture-dir', type=Path)
    parser.add_argument('--timeout', type=float, default=60)
    parser.add_argument('slots', nargs='*')
    args = parser.parse_args()
    if args.output.exists() or args.output.with_suffix('.json').exists():
        raise ValueError('Evidence output already exists')
    if args.capture_dir and (not args.native or args.capture_dir.exists()):
        raise ValueError('Captures require native mode and a new directory')
    env = os.environ.copy()
    env['QT_QPA_PLATFORM'] = 'windows' if args.native else 'offscreen'
    env['QT_PLUGIN_PATH'] = str(args.qt / 'plugins')
    env['QT_QPA_PLATFORM_PLUGIN_PATH'] = str(args.qt / 'plugins/platforms')
    env['QT_QPA_FONTDIR'] = 'C:/Windows/Fonts'
    env.pop('QT_DEBUG_PLUGINS', None)
    env.pop('ENTITY_CAPTURE_DIR', None)
    if args.capture_dir:
        env['ENTITY_CAPTURE_DIR'] = str(args.capture_dir.resolve())
    exe = args.exe.resolve()
    command = [str(exe)] + args.slots
    record = dict(command=command, platform=env['QT_QPA_PLATFORM'],
                  exeSha256=hashlib.sha256(exe.read_bytes()).hexdigest(),
                  startedUtc=datetime.now(timezone.utc).isoformat(),
                  captureDirectory=str(args.capture_dir) if args.capture_dir else None)
    start = time.monotonic()
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env)
    record['pid'] = process.pid
    try:
        stdout, stderr = process.communicate(timeout=args.timeout)
        record['forcedTermination'] = False
    except subprocess.TimeoutExpired:
        process.kill()
        stdout, stderr = process.communicate(timeout=10)
        record['forcedTermination'] = True
    record.update(exitCode=process.returncode, elapsedSeconds=time.monotonic()-start,
                  endedUtc=datetime.now(timezone.utc).isoformat(), processReleased=process.poll() is not None)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(stdout+stderr)
    record['logSha256'] = hashlib.sha256(args.output.read_bytes()).hexdigest()
    record['captures'] = [dict(path=str(p), sha256=hashlib.sha256(p.read_bytes()).hexdigest())
                          for p in sorted(args.capture_dir.glob('*.png'))] if args.capture_dir else []
    args.output.with_suffix('.json').write_text(json.dumps(record, indent=2), encoding='utf-8')
    for line in (stdout+stderr).decode('utf-8', errors='replace').splitlines():
        if any(word in line for word in ('PASS', 'FAIL', 'Totals', 'QINFO', 'Actual ', 'Expected ', 'failure location')):
            print(line)
    print(json.dumps({key: record[key] for key in ('exitCode','elapsedSeconds','pid','processReleased')}))
    raise SystemExit(process.returncode or int(record['forcedTermination']))


if __name__ == '__main__':
    main()
