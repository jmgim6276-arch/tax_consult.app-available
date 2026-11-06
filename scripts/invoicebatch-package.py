"""Create a new complete internal invoice candidate from a pinned prior package."""
import argparse,hashlib,json,shutil,subprocess
from pathlib import Path,PurePosixPath

BASELINES={
    'feedback3_04':('75e309908232571e712746cbba38edde7ce6cd98','df2faba16f14d1f7b896d98b4c5ca819e6f520149fd54d3c8ac0bb749891277b',6190),
    'p0':('c42c2425ec5dc594df049740e9db620edfd0066b','10c8d9df8edbcefced34c38c8360e6c359e54688df04a0bff92020633d6fa8dc',5583),
    'complete02':('516c6882e841e8c1ff126007cca07d2f5eb06a2a','d3aae04b5e2fa17b93df4858e21284405883185cf1d551b41167675dac95ffda',6190),
    'feedback02':('a87ecec0e3d2e56b42987d2836ddea3e71604e87','d1eae1b7fe9d248671566167e92af6305379a564b74246029bc57bb30a8abdef',6190),
}

def read_parent(parent,baseline):
    source,expected,count=BASELINES[baseline]
    if sha(parent/'manifest.json')!=expected:raise ValueError('Parent manifest mismatch')
    manifest=json.loads((parent/'manifest.json').read_text(encoding='utf-8-sig'))
    if manifest['sourceCommit']!=source or len(manifest['files'])!=count:raise ValueError('Parent source/count mismatch')
    return manifest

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
    for arg in ('parent','destination','commit','checkpoint','exe','exe-sha'):p.add_argument('--'+arg,required=True)
    p.add_argument('--parent-baseline',choices=BASELINES,default='p0')
    p.add_argument('--worker');p.add_argument('--worker-sha')
    for arg in ('components','components-manifest','components-sha'):p.add_argument('--'+arg)
    a=p.parse_args();repo=Path(__file__).resolve().parents[1]
    def git(*args):return subprocess.check_output(['git','-C',str(repo),*args],text=True).strip()
    if git('rev-parse','HEAD')!=a.commit or git('rev-parse',a.checkpoint+'^{commit}')!=a.commit:raise ValueError('Source identity mismatch')
    if git('status','--porcelain','--untracked-files=no'):raise ValueError('Tracked working tree must be clean')
    parent=Path(a.parent).resolve();target=Path(a.destination).resolve()
    parent_source,parent_manifest,_=BASELINES[a.parent_baseline]
    if bool(a.worker)!=bool(a.worker_sha):raise ValueError('Worker path and expected SHA are required together')
    if a.parent_baseline in ('feedback02','feedback3_04') and not a.worker:raise ValueError('Feedback02 candidate requires explicit worker replacement')
    if a.parent_baseline in ('complete02','feedback02','feedback3_04'):
        if any((a.components,a.components_manifest,a.components_sha)):raise ValueError('Complete02 already includes all components; additions are not allowed')
    elif not all((a.components,a.components_manifest,a.components_sha)):raise ValueError('P0 requires the pinned component additions')
    components=Path(a.components).resolve() if a.components else None
    if target.exists() or parent==target or parent in target.parents:raise ValueError('Use a new separate destination')
    manifest=read_parent(parent,a.parent_baseline)
    if sha(a.exe)!=a.exe_sha:raise ValueError('New executable identity mismatch')
    if a.worker and sha(a.worker)!=a.worker_sha:raise ValueError('New worker identity mismatch')
    if a.components_manifest and sha(a.components_manifest)!=a.components_sha:raise ValueError('Component identity mismatch')
    additions=json.loads(Path(a.components_manifest).read_text(encoding='utf8'))['files'] if a.components_manifest else []
    seen=set()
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
        replacement=a.exe if entry['path']=='program/caishui-ui-shell.exe' else a.worker if a.worker and entry['path']=='program/invoice-processing-pdf-worker.exe' else None
        shutil.copy2(replacement or inside(parent,entry['path']),dst)
        if not replacement:verify(dst,entry)
    for entry in additions:
        dst=inside(target,'program/'+entry['path']);dst.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(inside(components,entry['path']),dst);verify(dst,entry)
    if sha(target/'program/caishui-ui-shell.exe')!=a.exe_sha:raise ValueError('Copied executable mismatch; no manifest published')
    if a.worker and sha(target/'program/invoice-processing-pdf-worker.exe')!=a.worker_sha:raise ValueError('Copied worker mismatch; no manifest published')
    (target/'INVOICE_BATCH_README.txt').write_text('''票据批量处理 · 内部试用
双击 START_INVOICE_BATCH.cmd → 票据处理 → 票据批量处理。
四组操作成功保存后均询问“打开查看 / 暂不查看”，失败或取消不提示成功。
1. 合并打印：列表首列勾选参与项，保留原页或A4两张/四张，选择方向和裁空白。
2. 报销单：默认直接生成Excel，横向双栏、纵向单栏10票位和两行审批，可选PDF封面和四合一附票。多个购买方按名称/税号去重后选择抬头，全部导入票据仍计入。纵向四合一仅对有效横页追加旋转。
3. Excel：直接导出全部导入票据，传统29/数电19字段及自定义列分别设置，可选全部或首项商品；长票号文本保存。修正识别信息为可选入口，非强制步骤。
4. 转格式：列表PDF可转PNG/JPEG大小图片；OFD按钮另选OFD文件，再选保存文件夹，输出PDF副本。
合并首列勾选只影响合并；报销、Excel、图片均使用全部导入文件。重复票、购方不一致默认计入并在检查状态提示。报销每条导入记录累计一次，多商品不重复累计；金额未知明确提示具体文件，补全后再生成。
识别针对有文本的常见PDF；扫描件和不熟悉布局可能需手动补全，不宣称OCR或官方验真。商品增删修改保留原值/来源追溯。
报销状态仅本批人工登记，生成不代表已审批或已报销。纵向概要换行会利用空票位并分页，保留全部票据和金额；单项概要超过整页时弹窗提示关闭概要后再生成。
每批100文件/200页，单文件50MiB/整批100MiB；图片另有像素上限。处理可取消，原文件不修改，输出使用独立目录不覆盖。
图片单次渲染或缩放限制16M像素，整批512M累计包含裁前渲染和裁后放大输出，超限不发布。
OFD组件为离线Java x64，需64位Windows。已测合成文字/多页/印章图像；真实供应商字体、复杂签章/加密文件兼容性未全面验证，请核对转换副本；PDF不保留原OFD签名验证效力。
原PDF批注/表单四合一仍受原合并组件限制；不支持时明确失败，不生成缺附件的报销单。
旧试用包保留。此为内部候选，未合并或客户发布；保留完整目录及许可证，第三方库可按各自许可证替换。
本包仅用于票据模块独立验收，不包含统一0.4.2.1104的新年薪/客户管理整合，不替代统一测试版或Setup.exe。
''',encoding='utf-8-sig')
    entries=[dict(path=str(f.relative_to(target)).replace('\\','/'),bytes=f.stat().st_size,sha256=sha(f)) for f in sorted(target.rglob('*')) if f.is_file()]
    if next(e for e in entries if e['path']=='program/caishui-ui-shell.exe')['sha256']!=a.exe_sha:raise ValueError('Final executable mismatch')
    if a.worker and next(e for e in entries if e['path']=='program/invoice-processing-pdf-worker.exe')['sha256']!=a.worker_sha:raise ValueError('Final worker mismatch')
    manifest.update(scope='Issue122 invoice batch feedback internal candidate; Draft PR175; not merged/released',sourceCommit=a.commit,sourceCheckpoint=a.checkpoint,developmentBase='6a4bf11d38f22bb3f56ca0e15781524204360628',baseRuntimeSource=parent_source,baseManifestSha256=parent_manifest,componentManifestSha256=a.components_sha or manifest.get('componentManifestSha256'),files=entries,replacements=[dict(path='program/caishui-ui-shell.exe',sha256=a.exe_sha),dict(path='INVOICE_BATCH_README.txt',sha256=sha(target/'INVOICE_BATCH_README.txt'))],userIntegrationAccepted=False,cleanWindowsTested=False)
    if a.worker:manifest['replacements'].append(dict(path='program/invoice-processing-pdf-worker.exe',sha256=a.worker_sha))
    if a.parent_baseline=='feedback02':manifest.update(scope='Issue124 third invoice feedback; Draft PR177; internal only',developmentBase='936d7501ec1cacef772d762e6289119715b2371a')
    if a.parent_baseline=='feedback3_04':manifest.update(scope='Issue124 portrait reimbursement wrap fix; Draft PR178; internal only',developmentBase='733ae06c22d17a6dd90a4077002fce7d35ea2544')
    if sha(parent/'manifest.json')!=parent_manifest:raise ValueError('Parent changed during packaging')
    (target/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf8')
    print(json.dumps(dict(package=str(target),sourceCommit=a.commit,manifestSha256=sha(target/'manifest.json'),exeSha256=a.exe_sha,files=len(entries))))
if __name__=='__main__':main()
