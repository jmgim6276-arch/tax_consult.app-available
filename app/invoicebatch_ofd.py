"""Validate bounded local OFD archives before invoking the pinned offline converter."""
import base64,json,os,posixpath,queue,re,stat,subprocess,tempfile,threading,zipfile
from invoicebatch_model import InvoiceIssue
from pathlib import Path,PurePosixPath
from xml.etree import ElementTree as ET

def inspect_ofd(path):
    if Path(path).suffix.lower()!='.ofd':raise InvoiceIssue('请选择OFD文件')
    total=0;names=set();pages=0;references=[]
    def reference(base,value,directory=False):
        resolved=posixpath.normpath(posixpath.join(base,value.replace('\\','/')))
        if resolved=='..' or resolved.startswith('../') or resolved.startswith('/') or ':' in resolved:raise InvoiceIssue('OFD资源引用越出文件包')
        references.append((resolved.casefold(),directory));return resolved
    try:
        with zipfile.ZipFile(path) as archive:
            if len(archive.infolist())>5000:raise InvoiceIssue('OFD内部文件数量超限')
            for info in archive.infolist():
                name=info.filename.replace('\\','/');parts=PurePosixPath(name).parts
                if name.startswith('/') or ':' in name or '..' in parts or name.casefold() in names or stat.S_ISLNK(info.external_attr>>16):raise InvoiceIssue('OFD内部路径不安全或重名')
                names.add(name.casefold());total+=info.file_size
                if name.casefold()=='encryptions.xml':raise InvoiceIssue('暂不支持加密OFD')
                if info.flag_bits&1 or info.file_size>50*1024*1024 or total>100*1024*1024 or info.file_size>max(1,info.compress_size)*1000:raise InvoiceIssue('OFD加密或解压资源超过限制')
                if name.lower().endswith(('.xml','.svg')):
                    if info.file_size>8*1024*1024:raise InvoiceIssue('OFD 内单个文档超过 8 MB，请重新导出后重试。')
                    data=archive.read(info)
                    if b'<!DOCTYPE' in data.replace(b'\0',b'').upper() or b'<!ENTITY' in data.replace(b'\0',b'').upper():raise InvoiceIssue('OFD含不支持的外部实体声明')
                    tree=ET.fromstring(data)
                    base=str(PurePosixPath(name).parent);resource_base=base
                    if tree.tag.rsplit('}',1)[-1]=='Res' and tree.get('BaseLoc'):resource_base=reference(base,tree.get('BaseLoc'),True)
                    for node in tree.iter():
                        local=node.tag.rsplit('}',1)[-1]
                        if local.lower() in ('script','style','svg','foreignobject') or any(k.lower().startswith('on') for k in node.attrib):raise InvoiceIssue('OFD 包含不支持的动态内容或图形，请换用其他文件。')
                        if local=='MultiMedia' and node.get('Type','').lower()=='image' and node.get('Format','').lower() not in ('png','jpg','jpeg','bmp','gif','tif','tiff','jbig2','jb2'):raise InvoiceIssue('OFD包含暂不支持的图像格式')
                        if local in ('DocRoot','PublicRes','DocumentRes','MediaFile','FontFile','SignedValue','Annotations','Signatures','BaseLoc') and (node.text or '').strip():reference(resource_base if local in ('MediaFile','FontFile') else base,node.text.strip())
                        for key in ('BaseLoc','FileLoc'):
                            if node.get(key) and not (node is tree and local=='Res'):reference(base,node.get(key))
                        if local=='Pages':pages+=sum(c.tag.rsplit('}',1)[-1]=='Page' for c in node)
                        values=list(node.attrib.values())+([] if local in ('TextCode','Title','Author','Creator') else [node.text or ''])
                        for value in values:
                            value=value.strip()
                            if re.match(r'^[a-zA-Z][a-zA-Z0-9+.-]*:',value) or value.startswith(('//','\\\\','/')):raise InvoiceIssue('OFD引用外部或绝对路径，未进行联网读取')
                            if value and (local in ('DocRoot','BaseLoc','MediaFile','FontFile','PublicRes','DocumentRes','Signatures','Annotations') or '..' in value.replace('\\','/').split('/')):
                                parts=list(PurePosixPath(name).parent.parts)
                                for part in value.replace('\\','/').split('/'):
                                    if part=='..':
                                        if not parts:raise InvoiceIssue('OFD资源引用越出文件包')
                                        parts.pop()
                                    elif part not in ('','.'):parts.append(part)
            if 'ofd.xml' not in names or not 1<=pages<=200:raise InvoiceIssue('OFD缺少入口、无页面或超过200页')
            for name,directory in references:
                if name not in names and not (directory and any(n.startswith(name.rstrip('/')+'/') for n in names)):raise InvoiceIssue('OFD引用的页面、字体或图像资源缺失')
    except (zipfile.BadZipFile,ET.ParseError):raise InvoiceIssue('OFD 文件内容损坏，请重新下载后重试。')
    return pages

def worker_budget(jobs):
    # Chinese CJK fonts can take hundreds of MiB per document in PDFBox.
    # Retain the old one-document allowance on small or unknown machines.
    if os.name != 'nt' or any(pages > 8 or src.stat().st_size > 4*1024**2 for src,_,pages in jobs):
        return 1, 384
    import ctypes
    class Memory(ctypes.Structure):
        _fields_ = [('length', ctypes.c_uint32), ('load', ctypes.c_uint32),
                    ('total', ctypes.c_uint64), ('available', ctypes.c_uint64),
                    ('unused', ctypes.c_uint64 * 5)]
    status = Memory()
    status.length = ctypes.sizeof(status)
    if not ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)):
        return 1, 384
    budget = min(2048, status.available // (4 * 1024**2))
    workers = min(4, len(jobs), os.cpu_count() or 1, max(1, budget//512))
    return workers, workers*512 if workers > 1 else 384


def batch_convert(java, runtime, temporary, jobs, request, progress):
    def encode(path):
        return base64.b64encode(str(path.resolve()).encode('utf8')).decode('ascii')
    temporary = temporary.resolve()
    manifest = temporary / 'batch.txt'
    manifest.write_text(''.join(encode(src) + '\t' + encode(dst) + '\n' for src, dst, _ in jobs), encoding='ascii')
    class_dir = Path(__file__).resolve().parent
    if not (class_dir / 'ScmOfdBatch.class').is_file():
        raise InvoiceIssue('OFD批量组件缺失，请使用完整安装包')
    # Many-page or large documents may need most of the original JVM heap.
    workers, heap = worker_budget(jobs)
    # The separately licensed adapter operates on the font bytes of one document.
    # Older complete runtime layouts continue to use the original OFDRW implementation.
    classpath_entries = [class_dir]
    font_adapter = runtime / 'scm-ofd-font-view.jar'
    if font_adapter.is_file():
        classpath_entries.append(font_adapter)
    classpath_entries.extend((runtime/'invoicebatch-ofd-1.0.0.jar', runtime/'lib/*'))
    classpath = os.pathsep.join(str(p) for p in classpath_entries)
    command = [str(java), '-Xmx%dm'%heap, '-Djava.awt.headless=true', '-Djava.io.tmpdir='+str(temporary),
               '-Dfile.encoding=UTF-8', '-cp', classpath, 'ScmOfdBatch', str(manifest), str(workers)]
    if workers > 1:
        command[1:1] = ['-XX:ActiveProcessorCount=%d'%workers, '-Xms256m']
    events = queue.Queue()
    with subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
            cwd=str(temporary), creationflags=0x08000000 if os.name=='nt' else 0) as child:
        def watch():
            for line in child.stdout:
                if line.startswith((b'{"done":', b'{"failed":')) and len(line) < 64:
                    try: events.put(json.loads(line))
                    except ValueError: pass
            events.put(None)
        reader = threading.Thread(target=watch, daemon=True)
        reader.start()
        seen = set()
        try:
            while True:
                try: event = events.get(timeout=90)
                except queue.Empty: raise InvoiceIssue('OFD转换超时，请缩小批次后重试') from None
                if event is None: break
                if 'failed' in event:
                    raise InvoiceIssue('第%d个OFD转换失败；文件可能损坏、加密或包含暂不支持内容'%(event['failed']+1))
                index = event.get('done')
                if type(index) is not int or not 0 <= index < len(jobs) or index in seen:
                    raise InvoiceIssue('OFD批量进度无效')
                _, path, pages = jobs[index]
                check_pdf(path, pages)
                seen.add(index)
                progress(request, len(seen), len(jobs))
            if child.wait(timeout=10) or len(seen)!=len(jobs):
                raise InvoiceIssue('OFD转换没有正常完成，请检查文件后重试')
        finally:
            if child.poll() is None:
                child.kill()
                child.wait()
            reader.join(timeout=5)


def check_pdf(path, pages):
    from pypdf import PdfReader
    with path.open('rb') as converted:
        reader=PdfReader(converted)
        if reader.is_encrypted or len(reader.pages)!=pages:raise InvoiceIssue('OFD转换后PDF页数检查失败')
        if any(float(p.mediabox.width)<=0 or float(p.mediabox.height)<=0 for p in reader.pages):raise InvoiceIssue('转换PDF页面尺寸无效')


def export_ofd(inputs,root,request,progress):
    runtime=Path(request['runtimeDirectory'])/'invoicebatch-ofd';java=runtime/'jre/bin/java.exe'
    if not java.is_file() or not (runtime/'invoicebatch-ofd-1.0.0.jar').is_file():raise InvoiceIssue('OFD离线组件缺失，请使用完整安装包')
    root=Path(root)
    outputs=[];total=0;jobs=[]
    for index,entry in enumerate(inputs):
        source=Path(entry['path'])
        pages=inspect_ofd(source);total+=pages
        if total>200:raise InvoiceIssue('本批OFD超过200页')
        stem=re.sub(r'[<>:"/\\|?*\x00-\x1f]','_',source.stem)[:80].rstrip(' .') or '票据'
        target=root/('%03d_%s.pdf'%(index+1,stem))
        if target.exists():raise InvoiceIssue('目标PDF已存在，未覆盖')
        jobs.append((source,target,pages))
    with tempfile.TemporaryDirectory(prefix='ofd-', dir=str(root.parent)) as private:
        batch_convert(java, runtime, Path(private), jobs, request, progress)
    outputs = [target.name for _,target,_ in jobs]
    note='此目录为OFD转换PDF副本。请核对字体、印章及版式；原OFD未修改。PDF副本不保留原OFD数字签名的验证效力。\n'
    (root/'转换说明.txt').write_text(note,encoding='utf-8-sig');outputs.append('转换说明.txt')
    return dict(outputs=outputs,open='',pageCount=total)
