"""Compare every frozen source block, grid value and PNG with the actual DOCX."""
from pathlib import Path
import sys,json,zipfile,base64,hashlib,xml.etree.ElementTree as E,math

snapshot=json.loads(Path(sys.argv[1]).read_text(encoding='utf8'));package=Path(sys.argv[2]);out=Path(sys.argv[3])
portrait='--portrait' in sys.argv[4:]
ns={'w':'http://schemas.openxmlformats.org/wordprocessingml/2006/main','a':'http://schemas.openxmlformats.org/drawingml/2006/main','r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
W='{'+ns['w']+'}'
def text(node):
    return ''.join(n.text or '' if n.tag==W+'t' else '\n' if n.tag==W+'br' else '' for n in node.iter() if n.tag in (W+'t',W+'br'))
def value(block):return ''.join(r['text'] for r in block.get('runs',[])) if block.get('runs') else block.get('text','')
def norm(s):return s.replace('\r\n','\n').replace('\r','\n')
z=zipfile.ZipFile(package);body=E.fromstring(z.read('word/document.xml')).find('w:body',ns)
if portrait:
    sections=body.findall('.//w:sectPr',ns)
    assert sections
    for section in sections:
        page=section.find('w:pgSz',ns)
        assert (page.get(W+'w'),page.get(W+'h'))==('11906','16838')
        assert page.get(W+'orient','portrait')=='portrait'
nodes=list(body);index=next(i for i,n in enumerate(nodes) if n.find('w:pPr/w:pStyle',ns) is not None and n.find('w:pPr/w:pStyle',ns).get(W+'val')=='Heading1')
relations={n.get('Id'):n.get('Target') for n in E.fromstring(z.read('word/_rels/document.xml.rels'))}
counts=dict(sections=0,paragraphs=0,headings=0,sourceTables=0,nativeTables=0,sourceCells=0,embeddedImages=0)
labels={'ready':'已生成','partial':'部分资料已展示','missing':'缺少资料','denied':'未获授权','error':'生成失败','inapplicable':'不适用'}
if snapshot.get('globalContext'):assert sum(text(n)==snapshot['globalContext'] for n in nodes[:index])==1
def take(tag,expected=None):
    global index
    while index<len(nodes) and nodes[index].tag==W+'p' and nodes[index].find('w:pPr/w:sectPr',ns) is not None:index+=1
    n=nodes[index];index+=1;assert n.tag==W+tag,(index,tag,n.tag)
    if expected is not None:assert norm(text(n))==norm(expected),(index,repr(text(n)),repr(expected))
    return n
for section in snapshot['sections']:
    counts['sections']+=1;take('p',section['title']);counts['headings']+=1
    status=section.get('statusLabel',labels.get(section.get('status',''),''))
    context=section.get('context','')
    take('p',status+(' ｜ ' if status and context else '')+context)
    if section.get('notice'):take('p',section['notice'])
    wide=any(len(row)>7 for b in section['blocks'] if b['kind']=='table' for row in b['rows']);cap=10 if wide else 7
    for b in section['blocks']:
        if b['kind']=='paragraph':
            n=take('p',value(b));counts['paragraphs']+=1
            if b.get('role')=='lead-in':
                assert n.find('w:pPr/w:keepNext',ns) is not None
                assert n.find('w:pPr/w:keepLines',ns) is not None
        elif b['kind']=='heading':take('p',b['text']);counts['headings']+=1
        elif b['kind']=='image':
            if b.get('alt'):take('p',b['alt'])
            n=take('p');blip=n.find('.//a:blip',ns);assert blip is not None
            target=relations[blip.get('{'+ns['r']+'}embed')]
            assert z.read('word/'+target)==base64.b64decode(b['png'])
            counts['embeddedImages']+=1
        elif b['kind']=='table':
            rows=b['rows'];columns=max((len(r) for r in rows),default=0)
            if not columns:continue
            counts['sourceTables']+=1;counts['sourceCells']+=len(rows)*columns
            groups=1 if portrait or b.get('sourceAppendix') or section['id']=='appendix' or columns<=cap else math.ceil((columns-1)/(cap-1))
            for group in range(groups):
                if groups>1:take('p')
                table=take('tbl');counts['nativeTables']+=1;actual=table.findall('w:tr',ns);assert len(actual)==len(rows)
                selected=list(range(columns)) if groups==1 else [0]+list(range(1+group*(cap-1),min(columns,1+(group+1)*(cap-1))))
                for i,row in enumerate(actual):
                    cells=row.findall('w:tc',ns)
                    expanded=[]
                    for cell in cells:
                        expanded.append(text(cell))
                        span=cell.find('w:tcPr/w:gridSpan',ns)
                        if span is not None:
                            assert portrait
                            expanded.extend(['']*(int(span.get(W+'val'))-1))
                    assert len(expanded)==len(selected)
                    for actual_text,col in zip(expanded,selected):
                        source=rows[i][col] if col<len(rows[i]) else {'text':''}
                        assert norm(actual_text)==norm(value(source)),(i,col,actual_text,value(source))
                take('p','')
        else:raise AssertionError('Unknown source block')
for note in snapshot.get('documentNotes',[]):take('p',note)
assert all(n.tag==W+'sectPr' for n in nodes[index:]),'Unexpected unaccounted native body blocks'
record=dict(passed=True,portrait=portrait,sourceSnapshotSha256=hashlib.sha256(Path(sys.argv[1]).read_bytes()).hexdigest(),docxSha256=hashlib.sha256(package.read_bytes()).hexdigest(),counts=counts,scope='Exact ordered headings/paragraphs, all virtual source cells and byte-identical embedded PNGs; portrait additionally checks all section geometry. No visual or financial algorithm claim')
with out.open('x',encoding='utf8') as f:json.dump(record,f,ensure_ascii=False,indent=2)
print(json.dumps(record,ensure_ascii=False))
