"""Issue91 complete internal candidate, copied from a fixed verified manifest."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess

BASE_HASH = '5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3'
BASE_SOURCE = 'e3d688191af15bfe8bcf53f588d16a1a5405b8f5'
START_HASH = 'c87b08c2b07dddac7b4fbae8bea57b182221d1d1fc19b128290ab202d2b2649f'


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def inside(root, name):
    path = (root / name).resolve()
    if not path.is_relative_to(root.resolve()) or path == root.resolve():
        raise ValueError('Unsafe manifest path: '+name)
    return path


def write_launchers(base, output, source):
    launcher = base / 'START_ABSOLUTE.cmd'
    if sha(launcher) != START_HASH:
        raise ValueError('Unexpected absolute launcher')
    shutil.copy2(launcher, output / 'START_ABSOLUTE.cmd')
    # Baseline CHECK_COPY pins the baseline manifest and cannot check this candidate.
    check = ("$ErrorActionPreference='Stop'; try { $root=[IO.Path]::GetFullPath($env:CAISHUI_CHECK_ROOT); "
             "$data=Get-Content -LiteralPath (Join-Path $root 'manifest.json') -Raw -Encoding UTF8 | ConvertFrom-Json; "
             "if ($data.sourceCommit -ne '"+source+"') { throw 'Unexpected source identity' }; "
             "$prefix=$root.TrimEnd([char]92)+[char]92; $count=0; foreach ($entry in $data.files) { "
             "$path=[IO.Path]::GetFullPath((Join-Path $root $entry.path)); "
             "if (-not $path.StartsWith($prefix,[StringComparison]::OrdinalIgnoreCase)) { throw 'Invalid manifest path' }; "
             "if ((Get-Item -LiteralPath $path).Length -ne $entry.bytes -or "
             "(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash.ToLowerInvariant() -ne $entry.sha256) "
             "{ throw ('Changed file: '+$entry.path) }; $count++ }; Write-Host ('PASS: '+$count+' declared files match.'); "
             "exit 0 } catch { Write-Host $_.Exception.Message; exit 1 }")
    (output/'CHECK_COPY.cmd').write_text('@echo off\nsetlocal\nset "CAISHUI_CHECK_ROOT=%~dp0"\n'
        'powershell.exe -NoProfile -Command "'+check+'"\nset "CHECK_EXIT=%ERRORLEVEL%"\n'
        'if /i not "%~1"=="--no-pause" pause\nexit /b %CHECK_EXIT%\n',encoding='ascii')


def main():
    parser = argparse.ArgumentParser()
    for key in ('base', 'exe', 'output'):
        parser.add_argument('--'+key, type=Path, required=True)
    parser.add_argument('--source', required=True)
    parser.add_argument('--checkpoint', required=True)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[1]
    source = subprocess.check_output(['git','rev-parse',args.source+'^{commit}'], cwd=repo, text=True).strip()
    subprocess.run(['git','diff','--exit-code',source,'--','app'], cwd=repo, check=True)
    if subprocess.check_output(['git','ls-files','--others','--exclude-standard','app'],cwd=repo).strip():
        raise ValueError('Untracked application sources')
    if args.output.exists():
        raise ValueError('Candidate destination must be new')
    manifest_path = args.base / 'manifest.json'
    if sha(manifest_path) != BASE_HASH:
        raise ValueError('Unexpected base manifest')
    original = json.loads(manifest_path.read_text(encoding='utf-8-sig'))
    makefile = (args.exe.parent.parent / 'Makefile.Release').read_text()
    flags = next(line for line in makefile.splitlines() if line.startswith('CXXFLAGS '))
    defines = next(line for line in makefile.splitlines() if line.startswith('DEFINES '))
    if '-O2' not in flags or '-ffloat-store' in flags or '-DCAISHUI_BUSINESS_ENGINE' not in defines:
        raise ValueError('Expected business_engine Release -O2 without global -ffloat-store')
    entries = original['files'] + original.get('auxiliaryFiles', [])
    for entry in entries:
        path = inside(args.base, entry['path'])
        if path.stat().st_size != entry['bytes'] or sha(path) != entry['sha256']:
            raise ValueError('Baseline drift: '+entry['path'])
    args.output.mkdir(parents=True, exist_ok=False)
    for entry in entries:
        target = inside(args.output, entry['path']);target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(inside(args.base, entry['path']), target)
        if sha(target) != entry['sha256']:
            raise ValueError('Copy changed: '+entry['path'])
    shutil.copy2(args.exe, args.output / 'program/caishui-ui-shell.exe')
    write_launchers(args.base, args.output, source)
    (args.output / 'ISSUE91_README.txt').write_text(
        '开公司类型选择独立内部试用候选 / Issue91\n'
        '入口：START_ABSOLUTE.cmd → 智能算税 → 开公司类型选择。\n'
        '固定元、紧凑条件、完整原分析正文内联显示；保存保留完整测算单。\n'
        '补充修订：行业分组面板；正文18px；图片等比例适配结果栏宽度，上限原图有效像素，无需横向拖动看图。\n'
        '五项原讲解/动画缺少原素材，入口禁用；不算动画恢复完成。\n'
        '本包尚待用户试用，不是新的统一现役包；不合并、不客户发布。\n'
        '其他旧说明是继承历史记录，不能作为本模块验收结论。\n'
        '源码：'+source+'\n回退：'+str(args.base.resolve())+' 整目录。\n', encoding='utf-8-sig')
    files = [dict(path=path.relative_to(args.output).as_posix(), bytes=path.stat().st_size, sha256=sha(path))
             for path in sorted(args.output.rglob('*')) if path.is_file()]
    manifest = dict(schemaVersion=1, scope='Issue91 independent internal user trial; not the unified runtime',
                    sourceCommit=source, sourceCheckpoint=args.checkpoint, fixedModuleBase=BASE_SOURCE,
                    baseRuntimeSource=original['sourceCommit'], baseManifestSha256=BASE_HASH,
                    baseResourceManifestSha256=original.get('baseResourceManifestSha256'),
                    build=dict(configuration='Release business_engine', toolchain='Qt5.9/MinGW5.3 i686', flags=flags, defines=defines),
                    moduleUserAccepted=False, cleanWindowsTested=False, runtimeVerification='pending', files=files)
    (args.output/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')
    for entry in files:
        path = inside(args.output,entry['path'])
        if path.stat().st_size != entry['bytes'] or sha(path) != entry['sha256']:
            raise ValueError('Candidate verification failed: '+entry['path'])
    print(json.dumps(dict(source=source,files=len(files),manifest=sha(args.output/'manifest.json'),
                         exe=sha(args.output/'program/caishui-ui-shell.exe'),entry=str(args.output/'START_ABSOLUTE.cmd')),indent=2))


if __name__ == '__main__':
    main()
