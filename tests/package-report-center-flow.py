"""Stage one pinned internal Report Center candidate; never replace a package."""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess

BASE_SOURCE = 'cb3cbaac1901463ffe39b80e63569bbde9465236'
BASE_MANIFEST = 'e8e754e2361cdfef35ee4812e413cf43ceb3eb0a17947f7868bd200de26176d5'
BASE_EXE = 'b66321b1be240a8d603d317e5ceb0e0b40fe1fb0d26ad35c8d969ec0eef7ae73'
repo = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('verify', repo / 'scripts/verify-runtime-package.py')
verify = importlib.util.module_from_spec(spec)
spec.loader.exec_module(verify)

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--build-directory', type=Path, default=repo/'build/business-engine')
for name in ('base', 'destination', 'fixtures', 'build-binding'):
    parser.add_argument('--' + name, type=Path, required=True)
for name in ('source', 'checkpoint', 'expected-exe'):
    parser.add_argument('--' + name, required=True)
args = parser.parse_args()
base, target = args.base.resolve(), args.destination.resolve()
if target.exists() or base == target or base in target.parents or target in base.parents:
    raise ValueError('A new independent destination is required')
if subprocess.check_output(['git', 'status', '--porcelain'], cwd=repo).strip():
    raise ValueError('Commit the tested source before staging')
head = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=repo, text=True).strip()
tag = subprocess.check_output(['git', 'rev-parse', args.checkpoint + '^{commit}'], cwd=repo, text=True).strip()
if args.source != head or tag != head:
    raise ValueError('Source/checkpoint must pin this exact tree')
receipt = verify.verify_package(base, BASE_SOURCE, BASE_MANIFEST, BASE_EXE)
if not receipt['passed']:
    raise ValueError('Base package failed its pinned complete check: ' + json.dumps(receipt['errors']))
exe = args.build_directory.resolve() / 'release/caishui-ui-shell.exe'
if verify.sha(exe) != args.expected_exe:
    raise ValueError('New executable differs from independent expected hash')
binding = json.loads(args.build_binding.read_text(encoding='utf-8'))
paths = subprocess.check_output(['git', 'ls-files', 'app'], cwd=repo, text=True).splitlines()
if (binding.get('exeSha256') != args.expected_exe
        or sorted(binding.get('appInputs', {})) != sorted(paths)
        or any(verify.sha(repo / path) != expected for path, expected in binding['appInputs'].items())):
    raise ValueError('App inputs differ from the completed build binding')
makefile = (exe.parent.parent / 'Makefile.Release').read_text(encoding='utf-8')
defines = next(line for line in makefile.splitlines() if line.startswith('DEFINES '))
flags = next(line for line in makefile.splitlines() if line.startswith('CXXFLAGS '))
if ('CAISHUI_BUSINESS_ENGINE' not in defines or 'CAISHUI_ACCOUNT_CLIENT' in defines
        or 'CAISHUI_REPORT_TEST_ENTRY' in defines or '-O2' not in flags or '-ffloat-store' in flags):
    raise ValueError('Expected ordinary Release-O2 business_engine development build')
manifest = json.loads((base / 'manifest.json').read_text(encoding='utf-8-sig'))
target.mkdir(parents=True, exist_ok=False)
files = []
for entry in manifest['files']:
    relative = entry['path']
    destination = verify.inside(target, relative)
    source = exe if relative == 'program/caishui-ui-shell.exe' else verify.inside(base, relative)
    expected = args.expected_exe if source == exe else entry['sha256']
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, destination)
    if verify.sha(destination) != expected:
        raise ValueError('Copy differs from independent expected hash: ' + relative)
    files.append(dict(path=relative, bytes=destination.stat().st_size, sha256=expected))
for name in ('进项多Sheet.xlsx', '四表.xlsx', '重复财报.xlsx', 'part0.xlsx', 'part1.xlsx', '未识别.xlsx', '另一企业.xlsx'):
    source = args.fixtures / name
    expected = verify.sha(source)
    destination = target / '匿名测试资料' / name
    if destination.exists():
        raise ValueError('Unexpected fixture collision')
    shutil.copy2(source, destination)
    if verify.sha(destination) != expected:
        raise ValueError('Fixture copy differs from expected hash')
    files.append(dict(path=destination.relative_to(target).as_posix(), bytes=destination.stat().st_size, sha256=expected))
guide = target / '测试说明.txt'
guide.write_text('报告中心操作优化 · 内部验收版\n'
    '打开“财税专家.exe”，进入左侧“报告中心”。这是独立开发入口，无账号登录，仅用于本阶段验收。\n'
    '1. 点击“上传资料”，可同时选择多个 Excel / 文本 PDF；后续用“补充资料”继续添加。\n'
    '2. 识别结束仅待确认资料自动弹窗；可指定未识别工作表的类型，也可仅保留附件。关闭后可继续处理。\n'
    '3. “查看资料”显示采用情况；发票每个文件每个方向自动选一张 Sheet，其余原表仍在附件。\n'
    '4. 可生成的报告自动勾选，可自行取消；参数直接修改。股权默认待填写，可在生成时选择“本次不含股权”。选择HTML / Word后点击“生成报告”。\n'
    '匿名资料：财报.xlsx + 进项多Sheet.xlsx + 销项.xlsx，可测试自动选表与完整附件；四表.xlsx 测试一次上传四类财务表；part0.xlsx 测试未知方向提示。\n'
    '本版沿用 0.4.3.1105 资源基线，不含独立的 1106 显示密度修复；未替换现有统一版。\n'
    '运行验收凭证另存，清单中的 pending 不代表已做其他电脑、Word/WPS 人工排版或安装器验证。\n', encoding='utf-8')
for entry in files:
    if entry['path'] == '测试说明.txt':
        entry.update(bytes=guide.stat().st_size, sha256=verify.sha(guide))
manifest.pop('accountOrigin', None)
manifest.pop('serviceCommit', None)
manifest.update(sourceCommit=head, executableSourceCommit=head, sourceCheckpoint=args.checkpoint,
    internalOnly=True, distributionScope='Issue125 independent internal Report Center acceptance; ordinary development entry, not account-client distribution',
    baseRuntimeSource=BASE_SOURCE, baseManifestSha256=BASE_MANIFEST,
    build='Qt5.9 MinGW5.3 i686 Release-O2 business_engine; no account_client or report_test_entry',
    runtimeVerification='Pending pinned candidate verification; receipts stored separately', files=files)
(target / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
print(json.dumps(dict(package=str(target), sourceCommit=head, checkpoint=args.checkpoint,
    manifestSha256=verify.sha(target / 'manifest.json'), exeSha256=args.expected_exe, files=len(files)), ensure_ascii=False))
