"""New complete internal candidate from the immutable accepted invoice parent."""
import argparse
import hashlib
import json
import shutil
import subprocess
from pathlib import Path

PARENT_SOURCE = 'e3a4cc2f51adfdcf59d0883181aa8a3fc9e57a31'
PARENT_MANIFEST = '87c0f0c3e7ed841e12b3ed5d70bf76085a72980327be7640ddeb5a8a104d4b76'
WORKER_SHA = '658590559a63f64e67da1b0a6b48506400ae7a75a77f75d3965f5a7a427cd0ee'


def sha(path):
    h = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def inside(root, name):
    if ':' in name or '\\' in name or any(part in ('', '.', '..') for part in name.split('/')):
        raise ValueError('Invalid component path')
    result = (root / name).resolve()
    result.relative_to(root)
    return result


def verify(root, entries):
    seen = set()
    for entry in entries:
        name = entry['path']
        if name.casefold() in seen:
            raise ValueError('Duplicate path')
        seen.add(name.casefold())
        f = inside(root, name)
        if f.is_symlink() or not f.is_file() or f.stat().st_size != entry['bytes'] or sha(f) != entry['sha256']:
            raise ValueError('File identity mismatch: ' + name)


def main():
    p = argparse.ArgumentParser()
    for arg in ('parent', 'destination', 'source', 'checkpoint', 'exe', 'exe-sha', 'components', 'component-manifest', 'component-manifest-sha'):
        p.add_argument('--' + arg, required=True)
    a = p.parse_args()
    repo = Path(__file__).resolve().parents[1]
    def git(*args):
        return subprocess.check_output(['git', '-C', str(repo), *args], text=True).strip()
    if git('rev-parse', 'HEAD') != a.source or git('rev-parse', a.checkpoint + '^{commit}') != a.source or git('status', '--porcelain', '--untracked-files=no'):
        raise ValueError('Clean fixed source checkpoint required')
    parent, target, components = Path(a.parent).resolve(), Path(a.destination).resolve(), Path(a.components).resolve()
    if target.exists() or target == parent or parent in target.parents:
        raise ValueError('Use a new separate destination')
    if sha(parent / 'manifest.json') != PARENT_MANIFEST:
        raise ValueError('Parent manifest mismatch')
    manifest = json.loads((parent / 'manifest.json').read_text(encoding='utf8'))
    if manifest['sourceCommit'] != PARENT_SOURCE or len(manifest['files']) != 6190:
        raise ValueError('Parent source/count mismatch')
    if sha(a.exe) != a.exe_sha or sha(a.component_manifest) != a.component_manifest_sha:
        raise ValueError('Replacement/component identity mismatch')
    component_entries = json.loads(Path(a.component_manifest).read_text(encoding='utf8'))['files']
    verify(parent, manifest['files'])
    verify(components, component_entries)
    target.mkdir(parents=True)
    for entry in manifest['files']:
        dst = inside(target, entry['path'])
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(a.exe if entry['path'] == 'program/caishui-ui-shell.exe' else inside(parent, entry['path']), dst)
    for entry in component_entries:
        dst = inside(target, 'program/payslip-deps/' + entry['path'])
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(inside(components, entry['path']), dst)
    verify(target / 'program/payslip-deps', component_entries)
    if sha(target / 'program/caishui-ui-shell.exe') != a.exe_sha or sha(target / 'program/invoice-processing-pdf-worker.exe') != WORKER_SHA:
        raise ValueError('Copied executable/worker mismatch')
    (target / 'PAYSLIP_README.txt').write_text('''工资条本地功能内部候选
进入票据处理→发放工资条。导入xls/xlsx，选择工作表、姓名邮箱列、显示列和附件列，填写公司/月及模板，预览或导出逐人工资条。
隐藏工作表/行不导入，原文件不修改。格式不支持或公式没有缓存时明确拒绝；请先在Excel计算保存或整理格式。
系统统一邮件服务尚待接入配置，当前服务不可用时发送禁用；本包不宣称真实邮件已发送。
保留已有批量处理和进销项分析，删除的仅是传统电票生成占位入口，批量29字段仍保留。
新私有payslip-deps：openpyxl3.1.5/et_xmlfile2.0.0 MIT、xlrd2.0.2 BSD；完整许可证位于各dist-info目录。
本内部候选不替换统一桌面或安装器，不构成客户发布。
''', encoding='utf-8-sig')
    if sha(parent / 'manifest.json') != PARENT_MANIFEST or sha(a.component_manifest) != a.component_manifest_sha:
        raise ValueError('Inputs changed during packaging')
    entries = [dict(path=str(f.relative_to(target)).replace('\\', '/'), bytes=f.stat().st_size, sha256=sha(f)) for f in sorted(target.rglob('*')) if f.is_file()]
    verify(target, entries)
    # Recheck against independent inputs after scanning, not against the hashes
    # just observed in the destination. A modified copy must never be blessed.
    verify(target, [e for e in manifest['files'] if e['path'] != 'program/caishui-ui-shell.exe'])
    verify(target / 'program/payslip-deps', component_entries)
    if sha(target / 'program/caishui-ui-shell.exe') != a.exe_sha or sha(target / 'program/invoice-processing-pdf-worker.exe') != WORKER_SHA:
        raise ValueError('Final executable identity mismatch')
    manifest.update(sourceCommit=a.source, sourceCheckpoint=a.checkpoint, scope='Issue126 payslip local candidate; PR183; mail service pending; internal only',
                    baseRuntimeSource=PARENT_SOURCE, baseManifestSha256=PARENT_MANIFEST,
                    payslipComponentManifestSha256=a.component_manifest_sha, files=entries, userIntegrationAccepted=False,
                    replacements=[dict(path='program/caishui-ui-shell.exe', sha256=a.exe_sha)])
    (target / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding='utf8')
    print(json.dumps(dict(source=a.source, manifestSha256=sha(target / 'manifest.json'), exeSha256=a.exe_sha, files=len(entries))))


if __name__ == '__main__':
    main()
