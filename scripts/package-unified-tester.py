"""Issue121: stage only pinned runtime files and build an offline test installer."""
import argparse
import sys
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess
import ctypes
import importlib.util
from urllib.parse import urlsplit

REPO = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('release_version', REPO / 'scripts/release-version.py')
release_module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(release_module)
VERSION, CHANNEL = release_module.release_version(REPO)


def executable_version(path):
    """Read the PE fixed version, independent of filenames or a window title."""
    api = ctypes.windll.version
    api.GetFileVersionInfoSizeW.argtypes = [ctypes.c_wchar_p, ctypes.c_void_p]
    api.GetFileVersionInfoW.argtypes = [ctypes.c_wchar_p, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_void_p]
    api.VerQueryValueW.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_void_p, ctypes.c_void_p]
    length = api.GetFileVersionInfoSizeW(str(path), None)
    if not length:
        raise ValueError('Missing executable version')
    buffer = ctypes.create_string_buffer(length)
    pointer, size = ctypes.c_void_p(), ctypes.c_uint()
    if not api.GetFileVersionInfoW(str(path), 0, length, buffer) or not api.VerQueryValueW(buffer, '\\', ctypes.byref(pointer), ctypes.byref(size)):
        raise ValueError('Invalid executable version')
    data = ctypes.cast(pointer, ctypes.POINTER(ctypes.c_uint32))
    return '.'.join(map(str, (data[2] >> 16, data[2] & 65535, data[3] >> 16, data[3] & 65535)))


def https_url(value):
    url = urlsplit(value)
    return url.scheme == 'https' and bool(url.hostname) and not (url.username or url.password or url.query or url.fragment) and url.port in (None, 443)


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
    if sha(base / 'manifest.json') != args.base_manifest:
        raise ValueError('Unexpected base manifest')
    if sha(exe) != args.expected_exe:
        raise ValueError('Unexpected executable')
    if executable_version(exe) != VERSION or executable_version(args.launcher.resolve()) != VERSION:
        raise ValueError('Executable/launcher version differs from the product release')
    if sha(args.launcher) != args.expected_launcher:
        raise ValueError('Unexpected native launcher')
    if args.update_feed and not https_url(args.update_feed):
        raise ValueError('Use an approved public HTTPS release feed without credentials or query parameters')
    if subprocess.check_output(['git', 'rev-parse', args.checkpoint + '^{commit}'], cwd=repo, text=True).strip() != args.source:
        raise ValueError('Unexpected source checkpoint')
    if subprocess.check_output(['git', 'diff', '--name-only', args.source, '--', 'app'], cwd=repo, text=True).strip():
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
        if not f['path'].startswith(('program/', '匿名测试资料/')):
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
    shutil.copyfile(args.launcher, dest / '税参谋2.0.exe')
    if sha(dest / '税参谋2.0.exe') != args.expected_launcher:
        raise ValueError('Native launcher changed during copy')
    (dest / 'program/desktop-update.json').write_text(json.dumps(dict(schemaVersion=1,
        product='caishui-expert', channel=CHANNEL, feedUrl=args.update_feed or ''), ensure_ascii=False, indent=2), encoding='utf-8')
    guide = (repo / 'packaging/unified-tester-guide.txt').read_text(encoding='utf-8-sig')
    (dest / '测试说明.txt').write_text(guide.replace('@VERSION@', VERSION), encoding='utf-8-sig')
    if args.samples:
        for name in ('财报.xlsx', '财报.pdf', '进项.xlsx', '销项.xlsx'):
            src = args.samples / name
            if not src.is_file():
                raise ValueError('Missing synthetic sample: ' + name)
            out = dest / '匿名测试资料' / name
            out.parent.mkdir(exist_ok=True)
            shutil.copyfile(src, out)
    files = [entry(dest, p) for p in sorted(dest.rglob('*')) if p.is_file()]
    output = dict(schemaVersion=1, version=VERSION, channel=CHANNEL, sourceCommit=args.source,
        executableSourceCommit=args.source, sourceCheckpoint=args.checkpoint,
        serviceCommit='30f8b056a95cc033254ba83db13b8333996e1917',
        accountOrigin='https://scm.uf-tree.com', internalOnly=not args.external_test,
        distributionScope='User-authorized external testing' if args.external_test else 'Issue123 internal acceptance candidate; existing external release preserved',
        baseManifestSha256=args.base_manifest, launcherSha256=args.expected_launcher,
        updateMode='notify and user installs; production feed configured' if args.update_feed else 'notify and user installs; feed not configured',
        build='Qt5.9 MinGW5.3 i686 Release-O2 business_engine account_client; no test/local server entry',
        files=files)
    # Recheck the replacement against its independently supplied identity before sealing.
    if sha(dest / 'program/caishui-ui-shell.exe') != args.expected_exe:
        raise ValueError('Executable drift before manifest')
    if sha(dest / '税参谋2.0.exe') != args.expected_launcher:
        raise ValueError('Native launcher drift before manifest')
    (dest / 'manifest.json').write_text(json.dumps(output, ensure_ascii=False, indent=2), encoding='utf-8')
    print(json.dumps(dict(package=str(dest), count=len(files), manifest=sha(dest / 'manifest.json'),
                          executable=args.expected_exe), ensure_ascii=False))


def installer(args, repo):
    if not re.fullmatch(r'[A-Za-z0-9_-]+', args.product_id) or any(c in args.app_name for c in '\\/:*?"<>|$\r\n') or not args.app_name.strip():
        raise ValueError('Invalid installer identity')
    root = args.package.resolve()
    if sha(root / 'manifest.json') != args.expected_manifest:
        raise ValueError('Unexpected installer manifest')
    manifest = json.loads((root / 'manifest.json').read_text(encoding='utf-8'))
    if not re.fullmatch('[0-9a-f]{40}', manifest.get('sourceCommit', '')) or manifest['version'] != VERSION:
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
    managed = manifest.get('managedReleaseId')
    if managed is not None:
        if not isinstance(managed, str) or not re.fullmatch(r'[A-Za-z0-9_-]{1,48}', managed):
            raise ValueError('Invalid managed install release id')
        app_path = 'versions/' + managed + '/program/caishui-ui-shell.exe'
        required = {'update-config.json', ('manifests/' + managed + '.json').casefold(), app_path.casefold()}
        if not required <= names or executable_version(root / app_path) != VERSION:
            raise ValueError('Missing or mismatched signed application layout')
        if any(name.startswith('state/') for name in names):
            raise ValueError('Managed install state must be created locally')
    launcher = root / '税参谋2.0.exe'
    launcher_version = executable_version(launcher) if launcher.name.casefold() in names else None
    allowed_versions = {'2.0.0.1', '2.0.0.2', '2.0.0.3'} if managed is not None else {VERSION}
    if managed is not None and tuple(map(int, VERSION.split('.'))) >= (2, 0, 0, 1210):
        allowed_versions = {'2.0.0.4'}
    if launcher_version not in allowed_versions:
        raise ValueError('Missing or mismatched native program entry')
    args.output.mkdir(parents=True, exist_ok=True)
    filename = f'税参谋2.0-{VERSION}-完整安装包.exe' if CHANNEL == 'stable' else f'Caishui-Test-{VERSION}-Setup.exe'
    target = args.output / filename
    if target.exists():
        raise ValueError('Do not overwrite an existing installer')
    build = args.output / 'installer-build'
    build.mkdir()
    verifier_spec=importlib.util.spec_from_file_location('installer_verifier', repo/'scripts/installer_verifier.py')
    verifier_module=importlib.util.module_from_spec(verifier_spec);verifier_spec.loader.exec_module(verifier_module)
    verifier_module.build_verifier(repo,root,paths,build,args.verifier_compiler)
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
        if managed is not None and relative.parts[0].casefold() in {'versions', 'manifests'}:
            # The managed uninstaller verifies retained bytes before removal.
            continue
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
               '-DAppVersion=' + VERSION, '-DAppChannel=' + CHANNEL,
               '-DProductId=' + args.product_id, '-DAppName=' + args.app_name,
               '-DMaxInstallDirLength=' + str(249 - max_relative), '-DIncludeDir=' + str(build.resolve()),
               '-DInstallerOutput=' + str(target.resolve()), str(repo / 'packaging/unified-tester.nsi')]
    # NSIS 3.11 quotes the full command itself. Quote each operand, including %1.
    python = str(Path(sys.executable).resolve())
    signer = str((repo / 'scripts/sign_pe.py').resolve())
    if any(c in python + signer for c in '%!"\r\n'):
        raise ValueError('Unsupported characters in NSIS signing tool path')
    command.insert(-1, '-DUninstSignCommand="' + python + '" -B "' + signer + '" uninstaller "%1"')
    log = build / 'compiler.log'
    if managed is not None:
        command.insert(-1, '-DManagedReleaseId=' + managed)
        supports_guide = launcher_version in {'2.0.0.2', '2.0.0.3', '2.0.0.4'}
        if supports_guide:
            command.insert(-1, '-DManagedBootstrapFile=' + str(launcher))
        branded = launcher_version in {'2.0.0.3', '2.0.0.4'}
        guide_name = '使用说明.txt' if branded else '测试说明.txt'
        guide = f'versions/{managed}/{guide_name}'
        if branded:
            if guide.casefold() not in names:
                raise ValueError('Missing signed customer guide for branded launcher')
            command.insert(-1, '-DModernShellNames')
        if guide.casefold() in names:
            command.insert(-1, '-DManagedGuideFile=' + str(checked_path(root, guide)))
            if supports_guide:
                command.insert(-1, '-DManagedGuideSha256=' + sha(checked_path(root, guide)))
    with log.open('wb') as stream:
        nsis_tmp = (build / "nsis-temp").resolve()
        nsis_tmp.mkdir()
        env = {**os.environ, "TEMP": str(nsis_tmp), "TMP": str(nsis_tmp), "CAISHUI_NSIS_SIGN_TMP": str(nsis_tmp)}
        subprocess.run(command, check=True, stdout=stream, stderr=subprocess.STDOUT, env=env)
    if sha(root / 'manifest.json') != args.expected_manifest:
        raise ValueError('Manifest changed during installer build')
    for f in manifest['files']:
        if sha(checked_path(root, f['path'])) != f['sha256']:
            raise ValueError('Payload changed during installer build')
    subprocess.run([sys.executable, '-B', str(repo / 'scripts/sign_pe.py'), 'installer', str(target)], check=True)
    print(json.dumps(dict(installer=str(target), bytes=target.stat().st_size, sha256=sha(target))))


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest='command', required=True)
    stage_parser = commands.add_parser('stage')
    for name in ('base', 'destination', 'executable'):
        stage_parser.add_argument('--' + name, type=Path, required=True)
    stage_parser.add_argument('--expected-exe', required=True)
    stage_parser.add_argument('--launcher', type=Path, required=True)
    stage_parser.add_argument('--expected-launcher', required=True)
    stage_parser.add_argument('--base-manifest', required=True)
    stage_parser.add_argument('--source', required=True)
    stage_parser.add_argument('--checkpoint', required=True)
    stage_parser.add_argument('--update-feed', default='')
    stage_parser.add_argument('--external-test', action='store_true', help='Only after explicit authorization for external testing')
    stage_parser.add_argument('--samples', type=Path)
    install_parser = commands.add_parser('installer')
    for name in ('package', 'output', 'compiler'):
        install_parser.add_argument('--' + name, type=Path, required=True)
    install_parser.add_argument('--expected-manifest', required=True)
    install_parser.add_argument('--verifier-compiler',default='g++.exe')
    install_parser.add_argument('--product-id', default='CaishuiExpertTest')
    install_parser.add_argument('--app-name', default='税参谋2.0')
    args = parser.parse_args()
    expected = args.expected_exe if args.command == 'stage' else args.expected_manifest
    if not re.fullmatch('[0-9a-f]{64}', expected):
        parser.error('Expected SHA256 must be 64 lowercase hex characters')
    if args.command == 'stage' and (not re.fullmatch('[0-9a-f]{40}', args.source) or
            not all(re.fullmatch('[0-9a-f]{64}', value) for value in (args.base_manifest,args.expected_launcher))):
        parser.error('Supply a fixed source SHA and independent base/launcher SHA256 values')
    repo = Path(__file__).resolve().parent.parent
    (stage if args.command == 'stage' else installer)(args, repo)


if __name__ == '__main__':
    main()
