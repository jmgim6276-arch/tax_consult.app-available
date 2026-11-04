"""Issue121: stage only pinned runtime files and build an offline test installer."""
import argparse
import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess

BASE_SHA = '6d661fbe4ee39322b5e193b32e42f1cab2a9619ac79e39d356f0d2ddf607a282'
SOURCE = '9bd2876d1a47378ca1816c61d9fc931765371662'
CHECKPOINT = 'checkpoint/20261104-accepted-three-main-final'
VERSION = '0.4.2.1104'


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def checked_path(root, name):
    parts = PurePosixPath(name).parts
    if not name or '\\' in name or ':' in name or name.startswith('/') or '..' in parts:
        raise ValueError('Unsafe payload path')
    target = (root / name).resolve()
    target.relative_to(root)
    return target


def nsis(value):
    return str(value).replace('$', '$$').replace('"', '$\\"')


def entry(root, path):
    return dict(path=path.relative_to(root).as_posix(), bytes=path.stat().st_size, sha256=sha(path))


def stage(args, repo):
    base, dest, exe = args.base.resolve(), args.destination.resolve(), args.executable.resolve()
    if dest.exists() or base == dest or base in dest.parents or dest in base.parents:
        raise ValueError('Use a new destination outside the base package')
    if sha(base / 'manifest.json') != BASE_SHA:
        raise ValueError('Unexpected base manifest')
    if sha(exe) != args.expected_exe:
        raise ValueError('Unexpected executable')
    if subprocess.check_output(['git', 'rev-parse', CHECKPOINT + '^{commit}'], cwd=repo, text=True).strip() != SOURCE:
        raise ValueError('Unexpected source checkpoint')
    if subprocess.check_output(['git', 'diff', '--name-only', SOURCE, '--', 'app'], cwd=repo, text=True).strip():
        raise ValueError('Product source differs from the pinned build')
    manifest = json.loads((base / 'manifest.json').read_text(encoding='utf-8-sig'))
    seen = set()
    for f in manifest['files']:
        path = checked_path(base, f['path'])
        if f['path'].casefold() in seen:
            raise ValueError('Duplicate base path')
        seen.add(f['path'].casefold())
        if not path.is_file() or path.stat().st_size != f['bytes'] or sha(path) != f['sha256']:
            raise ValueError('Base package drift: ' + f['path'])
    dest.mkdir(parents=True)
    for f in manifest['files']:
        if not f['path'].startswith('program/'):
            continue
        src = checked_path(base, f['path'])
        out = checked_path(dest, f['path'])
        out.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(src, out)
    shutil.copyfile(exe, dest / 'program/caishui-ui-shell.exe')
    if sha(dest / 'program/caishui-ui-shell.exe') != args.expected_exe:
        raise ValueError('Executable changed during copy')
    for f in manifest['files']:
        if f['path'].startswith('program/') and f['path'] != 'program/caishui-ui-shell.exe':
            if sha(checked_path(dest, f['path'])) != f['sha256']:
                raise ValueError('Copied runtime drift: ' + f['path'])
    for path in dest.rglob('*'):
        if path.is_file() and (path.name.lower().endswith(('.sqlite3', '.dpapi', '.pem', '.key')) or
                               path.name.lower() in ('.env', 'service.private.json', 'synthetic.private.json')):
            raise ValueError('Private state must not be distributed: ' + path.name)
    (dest / '开始使用.cmd').write_text('@echo off\r\nsetlocal\r\ncd /d "%~dp0program"\r\n'
        'set "QT_PLUGIN_PATH="\r\nset "QT_QPA_PLATFORM_PLUGIN_PATH="\r\n'
        'start "" "%~dp0program\\caishui-ui-shell.exe"\r\n', encoding='utf-8')
    guide = (repo / 'packaging/unified-tester-guide.txt').read_text(encoding='utf-8-sig')
    (dest / '测试说明.txt').write_text(guide, encoding='utf-8-sig')
    if args.samples:
        for name in ('财报.xlsx', '财报.pdf', '进项.xlsx', '销项.xlsx'):
            src = args.samples / name
            if not src.is_file():
                raise ValueError('Missing synthetic sample: ' + name)
            out = dest / '匿名测试资料' / name
            out.parent.mkdir(exist_ok=True)
            shutil.copyfile(src, out)
    files = [entry(dest, p) for p in sorted(dest.rglob('*')) if p.is_file()]
    output = dict(schemaVersion=1, version=VERSION, sourceCommit=SOURCE,
        executableSourceCommit=SOURCE, sourceCheckpoint=CHECKPOINT,
        serviceCommit='30f8b056a95cc033254ba83db13b8333996e1917',
        accountOrigin='https://scm.uf-tree.com', internalOnly=False,
        distributionScope='User-authorized external testing; OFD and unmerged invoice work excluded',
        baseManifestSha256=BASE_SHA, build='Qt5.9 MinGW5.3 i686 Release-O2 business_engine account_client; no test/local server entry',
        files=files)
    # Recheck the replacement against its independently supplied identity before sealing.
    if sha(dest / 'program/caishui-ui-shell.exe') != args.expected_exe:
        raise ValueError('Executable drift before manifest')
    (dest / 'manifest.json').write_text(json.dumps(output, ensure_ascii=False, indent=2), encoding='utf-8')
    print(json.dumps(dict(package=str(dest), count=len(files), manifest=sha(dest / 'manifest.json'),
                          executable=args.expected_exe), ensure_ascii=False))


def installer(args, repo):
    root = args.package.resolve()
    if sha(root / 'manifest.json') != args.expected_manifest:
        raise ValueError('Unexpected installer manifest')
    manifest = json.loads((root / 'manifest.json').read_text(encoding='utf-8'))
    if manifest['sourceCommit'] != SOURCE or manifest['version'] != VERSION:
        raise ValueError('Unexpected installer source')
    paths, names = [], set()
    for f in manifest['files']:
        p = checked_path(root, f['path'])
        if f['path'].casefold() in names:
            raise ValueError('Duplicate installer path')
        names.add(f['path'].casefold())
        if not p.is_file() or p.stat().st_size != f['bytes'] or sha(p) != f['sha256']:
            raise ValueError('Installer payload drift: ' + f['path'])
        paths.append(p)
    paths.append(root / 'manifest.json')
    args.output.mkdir(parents=True, exist_ok=True)
    target = args.output / 'Caishui-Unified-Test-0.4.2.1104-Setup.exe'
    if target.exists():
        raise ValueError('Do not overwrite an existing installer')
    build = args.output / 'installer-build'
    build.mkdir()
    install, delete = [], []
    directories = set()
    max_relative = max(len(str(p.relative_to(root)).encode('utf-16-le')) // 2 for p in paths)
    for p in paths:
        relative = p.relative_to(root)
        sub = str(relative.parent)
        install.append('ClearErrors')
        install.append('SetOutPath "$INSTDIR' + ('\\' + nsis(sub) if sub != '.' else '') + '"')
        install.append('File "' + nsis(p) + '"')
        install.extend(['${If} ${Errors}',
                        'MessageBox MB_ICONSTOP "文件解压失败，请选择较短的空目录后重试。未登记为安装成功。" /SD IDOK',
                        'SetErrorLevel 16', 'Abort', '${EndIf}'])
        delete.extend(['IfFileExists "$INSTDIR\\' + nsis(relative) + '" 0 +5',
                       'ClearErrors', 'Delete "$INSTDIR\\' + nsis(relative) + '"',
                       'IfErrors 0 +2', 'StrCpy $R9 "1"'])
        directories.update(parent for parent in relative.parents if str(parent) != '.')
    # Delete only package files. User-created reports and AppData are never recursively removed.
    for directory in sorted(directories, key=lambda p: (len(p.parts), str(p)), reverse=True):
        delete.append('RMDir "$INSTDIR\\' + nsis(directory) + '"')
    (build / 'payload-files.nsh').write_text('\n'.join(install), encoding='utf-8-sig')
    (build / 'payload-remove.nsh').write_text('\n'.join(delete), encoding='utf-8-sig')
    command = [str(args.compiler), '-V2', '-INPUTCHARSET', 'UTF8',
               '-DMaxInstallDirLength=' + str(249 - max_relative), '-DIncludeDir=' + str(build.resolve()),
               '-DInstallerOutput=' + str(target.resolve()), str(repo / 'packaging/unified-tester.nsi')]
    log = build / 'compiler.log'
    with log.open('wb') as stream:
        subprocess.run(command, check=True, stdout=stream, stderr=subprocess.STDOUT)
    if sha(root / 'manifest.json') != args.expected_manifest:
        raise ValueError('Manifest changed during installer build')
    for f in manifest['files']:
        if sha(checked_path(root, f['path'])) != f['sha256']:
            raise ValueError('Payload changed during installer build')
    print(json.dumps(dict(installer=str(target), bytes=target.stat().st_size, sha256=sha(target))))


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest='command', required=True)
    stage_parser = commands.add_parser('stage')
    for name in ('base', 'destination', 'executable'):
        stage_parser.add_argument('--' + name, type=Path, required=True)
    stage_parser.add_argument('--expected-exe', required=True)
    stage_parser.add_argument('--samples', type=Path)
    install_parser = commands.add_parser('installer')
    for name in ('package', 'output', 'compiler'):
        install_parser.add_argument('--' + name, type=Path, required=True)
    install_parser.add_argument('--expected-manifest', required=True)
    args = parser.parse_args()
    expected = args.expected_exe if args.command == 'stage' else args.expected_manifest
    if not re.fullmatch('[0-9a-f]{64}', expected):
        parser.error('Expected SHA256 must be 64 lowercase hex characters')
    repo = Path(__file__).resolve().parent.parent
    (stage if args.command == 'stage' else installer)(args, repo)


if __name__ == '__main__':
    main()
