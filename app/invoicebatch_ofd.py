"""Validate bounded local OFD archives before invoking the pinned offline converter."""
import os,posixpath,re,stat,subprocess,zipfile
from pathlib import Path,PurePosixPath
from xml.etree import ElementTree as ET

def inspect_ofd(path):
    if Path(path).suffix.lower()!='.ofd':raise ValueError('请选择OFD文件')
    total=0;names=set();pages=0;references=[]
    def reference(base,value,directory=False):
        resolved=posixpath.normpath(posixpath.join(base,value.replace('\\','/')))
        if resolved=='..' or resolved.startswith('../') or resolved.startswith('/') or ':' in resolved:raise ValueError('OFD资源引用越出文件包')
        references.append((resolved.casefold(),directory));return resolved
    try:
        with zipfile.ZipFile(path) as archive:
            if len(archive.infolist())>5000:raise ValueError('OFD内部文件数量超限')
            for info in archive.infolist():
                name=info.filename.replace('\\','/');parts=PurePosixPath(name).parts
                if name.startswith('/') or ':' in name or '..' in parts or name.casefold() in names or stat.S_ISLNK(info.external_attr>>16):raise ValueError('OFD内部路径不安全或重名')
                names.add(name.casefold());total+=info.file_size
                if name.casefold()=='encryptions.xml':raise ValueError('暂不支持加密OFD')
                if info.flag_bits&1 or info.file_size>50*1024*1024 or total>100*1024*1024 or info.file_size>max(1,info.compress_size)*1000:raise ValueError('OFD加密或解压资源超过限制')
                if name.lower().endswith(('.xml','.svg')):
                    if info.file_size>8*1024*1024:raise ValueError('OFD单个XML超过8MiB')
                    data=archive.read(info)
                    if b'<!DOCTYPE' in data.replace(b'\0',b'').upper() or b'<!ENTITY' in data.replace(b'\0',b'').upper():raise ValueError('OFD含不支持的外部实体声明')
                    tree=ET.fromstring(data)
                    base=str(PurePosixPath(name).parent);resource_base=base
                    if tree.tag.rsplit('}',1)[-1]=='Res' and tree.get('BaseLoc'):resource_base=reference(base,tree.get('BaseLoc'),True)
                    for node in tree.iter():
                        local=node.tag.rsplit('}',1)[-1]
                        if local.lower() in ('script','style','svg','foreignobject') or any(k.lower().startswith('on') for k in node.attrib):raise ValueError('OFD包含不支持的脚本或SVG内容')
                        if local=='MultiMedia' and node.get('Type','').lower()=='image' and node.get('Format','').lower() not in ('png','jpg','jpeg','bmp','gif','tif','tiff','jbig2','jb2'):raise ValueError('OFD包含暂不支持的图像格式')
                        if local in ('DocRoot','PublicRes','DocumentRes','MediaFile','FontFile','SignedValue','Annotations','Signatures','BaseLoc') and (node.text or '').strip():reference(resource_base if local in ('MediaFile','FontFile') else base,node.text.strip())
                        for key in ('BaseLoc','FileLoc'):
                            if node.get(key) and not (node is tree and local=='Res'):reference(base,node.get(key))
                        if local=='Pages':pages+=sum(c.tag.rsplit('}',1)[-1]=='Page' for c in node)
                        values=list(node.attrib.values())+([] if local in ('TextCode','Title','Author','Creator') else [node.text or ''])
                        for value in values:
                            value=value.strip()
                            if re.match(r'^[a-zA-Z][a-zA-Z0-9+.-]*:',value) or value.startswith(('//','\\\\','/')):raise ValueError('OFD引用外部或绝对路径，未进行联网读取')
                            if value and (local in ('DocRoot','BaseLoc','MediaFile','FontFile','PublicRes','DocumentRes','Signatures','Annotations') or '..' in value.replace('\\','/').split('/')):
                                parts=list(PurePosixPath(name).parent.parts)
                                for part in value.replace('\\','/').split('/'):
                                    if part=='..':
                                        if not parts:raise ValueError('OFD资源引用越出文件包')
                                        parts.pop()
                                    elif part not in ('','.'):parts.append(part)
            if 'ofd.xml' not in names or not 1<=pages<=200:raise ValueError('OFD缺少入口、无页面或超过200页')
            for name,directory in references:
                if name not in names and not (directory and any(n.startswith(name.rstrip('/')+'/') for n in names)):raise ValueError('OFD引用的页面、字体或图像资源缺失')
    except (zipfile.BadZipFile,ET.ParseError):raise ValueError('OFD容器或XML损坏')
    return pages

def export_ofd(inputs,root,request,progress):
    from pypdf import PdfReader
    runtime=Path(request['runtimeDirectory'])/'invoicebatch-ofd';java=runtime/'jre/bin/java.exe'
    if not java.is_file() or not (runtime/'invoicebatch-ofd-1.0.0.jar').is_file():raise ValueError('OFD离线组件缺失，请使用完整安装包')
    root=Path(root);temporary=root.parent/'ofd-temp';temporary.mkdir(exist_ok=True)
    outputs=[];total=0
    for index,entry in enumerate(inputs):
        pages=inspect_ofd(entry['path']);total+=pages
        if total>200:raise ValueError('本批OFD超过200页')
        stem=re.sub(r'[<>:"/\\|?*\x00-\x1f]','_',Path(entry['path']).stem)[:80].rstrip(' .') or '票据'
        target=root/('%03d_%s.pdf'%(index+1,stem))
        if target.exists():raise ValueError('目标PDF已存在，未覆盖')
        command=[str(java),'-Xmx384m','-Djava.awt.headless=true','-Djava.io.tmpdir='+str(temporary),'-Dfile.encoding=UTF-8','-cp',str(runtime/'invoicebatch-ofd-1.0.0.jar')+os.pathsep+str(runtime/'lib/*'),'InvoiceBatchOfd',entry['path'],str(target)]
        result=subprocess.run(command,capture_output=True,timeout=90,cwd=str(temporary),creationflags=0x08000000 if os.name=='nt' else 0)
        if result.returncode:raise ValueError('第%d个OFD转换失败；文件可能损坏、加密或包含暂不支持内容'%(index+1))
        reader=PdfReader(target)
        if reader.is_encrypted or len(reader.pages)!=pages:raise ValueError('OFD转换后PDF页数检查失败')
        if any(float(p.mediabox.width)<=0 or float(p.mediabox.height)<=0 for p in reader.pages):raise ValueError('转换PDF页面尺寸无效')
        outputs.append(target.name);progress(request,index+1,len(inputs))
    note='此目录为OFD转换PDF副本。请核对字体、印章及版式；原OFD未修改。PDF副本不保留原OFD数字签名的验证效力。\n'
    (root/'转换说明.txt').write_text(note,encoding='utf-8-sig');outputs.append('转换说明.txt')
    return dict(outputs=outputs,open='',pageCount=total)
