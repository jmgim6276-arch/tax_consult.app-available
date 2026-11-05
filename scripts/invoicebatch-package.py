"""Create a new complete internal invoice candidate from the pinned P0 package."""
import argparse,hashlib,json,shutil,subprocess
from pathlib import Path,PurePosixPath

PARENT_SOURCE='c42c2425ec5dc594df049740e9db620edfd0066b'
PARENT_MANIFEST='10c8d9df8edbcefced34c38c8360e6c359e54688df04a0bff92020633d6fa8dc'
def sha(path):
    h=hashlib.sha256()
    with Path(path).open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
    return h.hexdigest()
def inside(root,name):
    if '\\' in name or ':' in name or PurePosixPath(name).is_absolute() or any(p in ('','.','..') for p in name.split('/')):raise ValueError('Invalid component path')
    path=(root/name).resolve();path.relative_to(root);return path
def verify(path,entry):
    if path.is_symlink() or not path.is_file() or path.stat().st_size!=entry['bytes'] or sha(path)!=entry['sha256']:raise ValueError('File mismatch: '+entry['path'])
def main():
    p=argparse.ArgumentParser()
    for arg in ('parent','destination','commit','checkpoint','exe','exe-sha','components','components-manifest','components-sha'):p.add_argument('--'+arg,required=True)
    a=p.parse_args();repo=Path(__file__).resolve().parents[1]
    def git(*args):return subprocess.check_output(['git','-C',str(repo),*args],text=True).strip()
    if git('rev-parse','HEAD')!=a.commit or git('rev-parse',a.checkpoint+'^{commit}')!=a.commit:raise ValueError('Source identity mismatch')
    if git('status','--porcelain','--untracked-files=no'):raise ValueError('Tracked working tree must be clean')
    parent=Path(a.parent).resolve();target=Path(a.destination).resolve();components=Path(a.components).resolve()
    if target.exists() or parent==target or parent in target.parents:raise ValueError('Use a new separate destination')
    if sha(parent/'manifest.json')!=PARENT_MANIFEST:raise ValueError('Parent manifest mismatch')
    manifest=json.loads((parent/'manifest.json').read_text(encoding='utf-8-sig'))
    if manifest['sourceCommit']!=PARENT_SOURCE or len(manifest['files'])!=5583:raise ValueError('Parent source/count mismatch')
    if sha(a.exe)!=a.exe_sha or sha(a.components_manifest)!=a.components_sha:raise ValueError('New build/component identity mismatch')
    additions=json.loads(Path(a.components_manifest).read_text(encoding='utf8'))['files'];seen=set()
    for entry in manifest['files']:
        if entry['path'].casefold() in seen:raise ValueError('Duplicate parent path')
        seen.add(entry['path'].casefold());verify(inside(parent,entry['path']),entry)
    for entry in additions:
        final_name='program/'+entry['path']
        if not entry['path'].startswith(('invoicebatch-deps/','invoicebatch-ofd/')) or final_name.casefold() in seen:raise ValueError('Component boundary mismatch')
        seen.add(final_name.casefold());verify(inside(components,entry['path']),entry)
    target.mkdir(parents=True)
    for entry in manifest['files']:
        dst=inside(target,entry['path']);dst.parent.mkdir(parents=True,exist_ok=True)
        shutil.copy2(a.exe if entry['path']=='program/caishui-ui-shell.exe' else inside(parent,entry['path']),dst)
        if entry['path']!='program/caishui-ui-shell.exe':verify(dst,entry)
    for entry in additions:
        dst=inside(target,'program/'+entry['path']);dst.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(inside(components,entry['path']),dst);verify(dst,entry)
    if sha(target/'program/caishui-ui-shell.exe')!=a.exe_sha:raise ValueError('Copied executable mismatch; no manifest published')
    (target/'INVOICE_BATCH_README.txt').write_text('''票据批量处理 · 内部试用
双击 START_INVOICE_BATCH.cmd → 票据处理 → 票据批量处理。
四组操作成功保存后均询问“打开查看 / 暂不查看”，失败或取消不提示成功。
1. 合并打印：列表首列勾选参与项，保留原页或A4两张/四张，选择方向和裁空白。
2. 报销单：先识别/核对，填写报销单信息，再选择保存文件夹；输出PDF封面和四合一附票，可选Excel封面。
3. Excel：票头/商品可人工核对，29/19字段独立设置，最多5自定义列，长票号文本保存；附商品修改追溯表。
4. 转格式：列表PDF可转PNG/JPEG大小图片；OFD按钮另选OFD文件，再选保存文件夹，输出PDF副本。
重复票、购方不一致默认计入并提示。报销按参与的导入记录累计一次，多商品不重复累计；金额未知须先补全。
识别针对有文本的常见PDF；扫描件和不熟悉布局可能需手动补全，不宣称OCR或官方验真。商品增删修改保留原值/来源追溯。
报销状态仅本批人工登记，生成不代表已审批或已报销。超长报销内容若超出版面会明确拒绝，请缩短或关闭概要。
每批100文件/200页，单文件50MiB/整批100MiB；图片另有像素上限。处理可取消，原文件不修改，输出使用独立目录不覆盖。
图片单次渲染或缩放限制16M像素，整批512M累计包含裁前渲染和裁后放大输出，超限不发布。
OFD组件为离线Java x64，需64位Windows。已测合成文字/多页/印章图像；真实供应商字体、复杂签章/加密文件兼容性未全面验证，请核对转换副本；PDF不保留原OFD签名验证效力。
原PDF批注/表单四合一仍受原合并组件限制；不支持时明确失败，不生成缺附件的报销单。
旧试用包保留。此为内部候选，未合并或客户发布；保留完整目录及许可证，第三方库可按各自许可证替换。
本包仅用于票据模块独立验收，不包含统一0.4.2.1104的新年薪/客户管理整合，不替代统一测试版或Setup.exe。
''',encoding='utf-8-sig')
    entries=[dict(path=str(f.relative_to(target)).replace('\\','/'),bytes=f.stat().st_size,sha256=sha(f)) for f in sorted(target.rglob('*')) if f.is_file()]
    if next(e for e in entries if e['path']=='program/caishui-ui-shell.exe')['sha256']!=a.exe_sha:raise ValueError('Final executable mismatch')
    manifest.update(scope='Issue118 complete invoice batch internal candidate; Draft PR171; not merged/released',sourceCommit=a.commit,sourceCheckpoint=a.checkpoint,developmentBase='5ac2767cecc55350d6e98cdd810b781b17f36272',baseRuntimeSource=PARENT_SOURCE,baseManifestSha256=PARENT_MANIFEST,componentManifestSha256=a.components_sha,files=entries,replacements=[dict(path='program/caishui-ui-shell.exe',sha256=a.exe_sha)],userIntegrationAccepted=False,cleanWindowsTested=False)
    if sha(parent/'manifest.json')!=PARENT_MANIFEST:raise ValueError('Parent changed during packaging')
    (target/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf8')
    print(json.dumps(dict(package=str(target),sourceCommit=a.commit,manifestSha256=sha(target/'manifest.json'),exeSha256=a.exe_sha,files=len(entries))))
if __name__=='__main__':main()
