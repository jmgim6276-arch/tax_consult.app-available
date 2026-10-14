import argparse, hashlib, json, pathlib, xml.etree.ElementTree as ET, zipfile
root=pathlib.Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser()
parser.add_argument('--package',type=pathlib.Path,default=pathlib.Path('C:/Users/10255/Documents/财税分析工具验收/财税工资_退休养老金_20261014_01'))
parser.add_argument('--install',type=pathlib.Path,default=root/'build/package-install-01.json')
parser.add_argument('--output',type=pathlib.Path,default=root/'build/package-verification-01.json')
parser.add_argument('--process-evidence',type=pathlib.Path)
parser.add_argument('--native-evidence',type=pathlib.Path)
args=parser.parse_args();package=args.package
def sha(path):
    with path.open('rb') as file:return hashlib.file_digest(file,'sha256').hexdigest()
manifest=json.loads((package/'manifest.json').read_text('utf-8'))
for item in manifest['files']+manifest['auxiliaryFiles']:
    path=package/item['path']
    assert path.stat().st_size==item['bytes'] and sha(path)==item['sha256'],item['path']
install=json.loads(args.install.read_text('utf-8'))
assert install['status']=='passed'
reports=[]
for item in install['reports']:
    path=pathlib.Path(item['path'])
    record={**item,'bytes':path.stat().st_size,'sha256':sha(path)}
    if item['format']=='pptx':
        with zipfile.ZipFile(path) as bundle:
            assert bundle.testzip() is None
            names=bundle.namelist()
            for name in names:
                if name.endswith(('.xml','.rels')):ET.fromstring(bundle.read(name))
            record['physicalSlideParts']=sum(name.startswith('ppt/slides/slide') and name.endswith('.xml') for name in names)
            presentation=ET.fromstring(bundle.read('ppt/presentation.xml'))
            record['slides']=len(presentation.find('{http://schemas.openxmlformats.org/presentationml/2006/main}sldIdLst'))
            record['zipCrcAndAllXml']='passed'
    else:
        content=path.read_text('utf-8-sig')
        assert '<html' in content.lower() and ('财务' if item['type']=='financial' else '税务') in content
        record['utf8Html']='passed'
    reports.append(record)
process=json.loads(args.process_evidence.read_text('utf-8')) if args.process_evidence else {}
native=json.loads(args.native_evidence.read_text('utf-8')) if args.native_evidence else {}
if native:
    assert native['exeSha256']==sha(package/'program/caishui-ui-shell.exe')
    assert native['status']=='passed' and native['exit']==0 and native['nativeMessageResponded']
evidence={'schemaVersion':1,'source':manifest['sourceCommit'],'exeSha256':sha(package/'program/caishui-ui-shell.exe'),
    'manifestSha256':sha(package/'manifest.json'),'runtimeFiles':len(manifest['files']),'auxiliaryFiles':len(manifest['auxiliaryFiles']),
    'allDeclaredLengthsAndHashes':'passed','healthExit':process.get('healthExit'),'installExit':process.get('installExit'),
    'installStatus':install['status'],'processEvidence':process,'platform':'Qt offscreen; no native window claim',
    'reports':reports,'templateRestorations':manifest['templateRestorations'],
    'nativeUi':native.get('status','pending'),'nativeWindow':native,'userAcceptance':'pending'}
args.output.write_text(json.dumps(evidence,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print(json.dumps({'files':len(manifest['files'])+len(manifest['auxiliaryFiles']),'reports':[{k:v for k,v in x.items() if k!='path'} for x in reports]},ensure_ascii=False))
