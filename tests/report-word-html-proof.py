"""Actual HTML -> collected snapshot -> DOCX wrapper-content conservation."""
from pathlib import Path
from html.parser import HTMLParser
from html import escape
import base64,hashlib,json,re,subprocess,sys,zipfile,xml.etree.ElementTree as E
sys.stdout.reconfigure(encoding='utf8')
class Node:
    def __init__(self,tag='',attrs=(),parent=None):self.tag=tag;self.attrs=dict(attrs);self.parent=parent;self.children=[]
    def text(self):return '\n' if self.tag=='br' else ''.join(c if isinstance(c,str) else c.text() for c in self.children)
    def has(self,name):return name in self.attrs.get('class','').split()
    def nodes(self):
        yield self
        for c in self.children:
            if isinstance(c,Node):yield from c.nodes()
class Html(HTMLParser):
    def __init__(self,text):super().__init__(convert_charrefs=True);self.root=Node();self.stack=[self.root];self.feed(text)
    def handle_starttag(self,tag,attrs):
        n=Node(tag,attrs,self.stack[-1]);self.stack[-1].children.append(n)
        if tag not in ('br','img','meta','link','hr','input','wbr','source'):self.stack.append(n)
    def handle_endtag(self,tag):
        for i in range(len(self.stack)-1,0,-1):
            if self.stack[i].tag==tag:self.stack=self.stack[:i];break
    def handle_data(self,data):self.stack[-1].children.append(data)
def normal(text):return re.sub(r'\s+','',text)
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
root=Path(sys.argv[1]).resolve();cli=Path(sys.argv[2]).resolve();reference=Path(sys.argv[3]).resolve();repo=Path(__file__).resolve().parents[1]
root.mkdir(exist_ok=False);records=[]
def run(source,name):
    target=root/(name+'.docx')
    result=subprocess.run([str(cli),str(source),str(target)],capture_output=True,timeout=150)
    assert result.returncode==0,result.stderr.decode('utf8',errors='replace')
    snapshot=json.loads(Path(str(target)+'.snapshot.json').read_text(encoding='utf8'))
    nodes=list(Html(source.read_text(encoding='utf8')).root.nodes())
    context=next(n.text() for n in nodes if n.has('context') and n.parent.tag=='main')
    notes=[n.text() for n in nodes if n.tag=='p' and n.parent.tag=='footer']
    assert normal(snapshot['globalContext'])==normal(context)
    assert [normal(n) for n in snapshot['documentNotes']]==[normal(n) for n in notes]
    w='{http://schemas.openxmlformats.org/wordprocessingml/2006/main}'
    document=E.fromstring(zipfile.ZipFile(target).read('word/document.xml'))
    paragraphs=[normal(''.join(t.text or '' for t in p.iter(w+'t'))) for p in document.iter(w+'p')]
    assert paragraphs.count(normal(context))==1
    for note in notes:assert paragraphs.count(normal(note))==1
    source_chapters=[n for n in nodes if n.has('chapter')]
    assert len(source_chapters)==len(snapshot['sections'])
    for chapter,section in zip(source_chapters,snapshot['sections']):
        assert chapter.attrs['data-report-key']==section['id']
        head=next(n for n in chapter.nodes() if n.has('chapter-head'))
        label=next(n.text() for n in head.children if isinstance(n,Node) and n.tag=='span')
        notice=next((n.text() for n in chapter.children if isinstance(n,Node) and n.has('notice')),'')
        assert normal(section['statusLabel'])==normal(label)
        assert normal(section['notice'])==normal(notice)
        if notice:assert paragraphs.count(normal(notice))==1,(section['id'],'notice repeated or absent')
        if not any(isinstance(n,Node) and n.tag=='iframe' for n in chapter.children):assert not section['blocks'],'No-frame notice must live only in metadata'
    labels=[normal(s['statusLabel']) for s in snapshot['sections']]
    contexts=[normal((s['statusLabel']+' ｜ ' if s['statusLabel'] and s['context'] else s['statusLabel'])+s['context']) for s in snapshot['sections']]
    for context in set(contexts):assert paragraphs.count(context)==contexts.count(context)
    records.append(dict(case=name,passed=True,sourceSha256=sha(source),snapshotSha256=sha(Path(str(target)+'.snapshot.json')),docxSha256=sha(target),chapters=len(labels),scope='Outer context, disclaimer, every status and notice, including iframe partial and no-frame failures'))
    return snapshot,paragraphs
reference_snapshot,_=run(reference,'reference')
assert reference_snapshot['audit']['presentationMarkers']==43
assert reference_snapshot['audit']['listRows']==4
assert not any(b['kind']=='paragraph' and re.fullmatch(r'\d{1,2}',b['text']) for s in reference_snapshot['sections'] for b in s['blocks'])
assert not any(b['kind']=='heading' and re.match(r'^\d+\.\d+[、 ]',b['text']) for s in reference_snapshot['sections'] for b in s['blocks'])
statuses=['ready','inapplicable','ready','denied','error','ready','missing','partial']
labels={'ready':'已生成','inapplicable':'不适用','denied':'未获授权','error':'生成失败','missing':'缺少资料','partial':'部分资料已展示'}
ids=['summary','health','financial','tax','invoices','closure','equity','appendix']
financial='<h1>1、资产负债表分析</h1><h2>1.1、资产端分析</h2><p><b>1.1.1、总资产变化</b>：</p><p>0、-12.50、001234、00:00:00</p><div><span>0%</span><span>行业范围: 20%~40%</span><span>100%</span></div><div class="footer"><p>财务状况分析报告 © 2025</p></div>'
summary='<div style="display:flex"><div class="rounded-full" style="width:24px;height:24px">1</div><div><h3>经营优势</h3><p>合成正文保留。</p></div></div><div style="display:flex"><div class="step-number" style="width:32px;height:32px">2</div><div><h3>清理建议</h3></div></div><div style="display:flex"><div class="rounded-full" style="width:24px;height:24px"><span>3</span></div><h3>分配建议</h3></div><h3>3.2 分配给股东</h3><h3>3.2 万元资金</h3><p>1</p>'
summary+='<div style="display:flex"><div class="step-icon" style="width:32px;height:32px">4</div><h3>业务建议</h3></div><ul><li><span class="rounded-full" style="display:inline-block;width:24px;height:24px">1</span><p>评分88.50分、金额-12.50元、3.2万元、001234。</p></li></ul>'
closure='<div><span class="badge">场景2</span><h3>合成清偿场景</h3><p>原句保留。</p></div><div>④ 缴纳代扣个税</div><p>借贷分录、2,520.00元与业务序号保留。</p>'
appendix='<table><tr><th>原值</th><th>说明</th></tr><tr><td>001234</td><td>0、-12.50、00:00:00</td></tr></table>'
sections=[]
for i,(key,status) in enumerate(zip(ids,statuses)):
    notice=f'第{i+1}章完整读取 1 / 2 个文件；其余原因明确保留。'
    fragment={'summary':summary,'financial':financial,'closure':closure,'appendix':appendix}.get(key)
    frame='' if fragment is None else '<iframe srcdoc="'+escape('<html><head><meta charset="utf-8"></head><body>'+fragment+'</body></html>',quote=True)+'"></iframe>'
    chapter_number='一二三四五六七八'[i]
    sections.append(f'<section class="chapter" data-report-key="{key}" data-status="{status}"><div class="chapter-head"><h2>{chapter_number}、测试{key}</h2><span>{labels[status]}</span><a href="#toc">返回目录</a></div><p class="context">合成第{i+1}章期间</p><p class="notice">{notice}</p>{frame}</section>')
fixture='<!doctype html><html><head><meta charset="utf-8"></head><body><header class="cover"><h1>企业综合<br>分析报告</h1><p class="company">匿名合成企业</p><p class="subtitle">合成资料</p><dl></dl><p class="cover-foot">封面原注</p></header><main><p class="context">制造业｜一般纳税人｜小微企业｜城区</p>'+''.join(sections)+'</main><footer><p>合成声明：不作为纳税申报或最终应缴税额凭证。</p></footer><script>'+(repo/'app/report-center-outline.js').read_text(encoding='utf8')+'</script></body></html>'
source=root/'mixed.html';source.write_text(fixture,encoding='utf8')
snapshot,paragraphs=run(source,'mixed')
blocks=[b for s in snapshot['sections'] for b in s['blocks']]
assert '0%|行业范围:20%~40%|100%' in paragraphs
assert sum(b['kind']=='paragraph' and b.get('text','').strip()=='1' for b in blocks)==1,'An ordinary numeric paragraph must survive'
assert snapshot['audit']['presentationMarkers']==4
assert snapshot['audit']['listRows']==1
assert '1.评分88.50分、金额-12.50元、3.2万元、001234。' in paragraphs
assert sum(b.get('role')=='lead-in' for b in blocks)==2
assert any(b['kind']=='heading' and b['text']=='分配给股东' for b in blocks)
assert any(b['kind']=='heading' and b['text']=='3.2 万元资金' for b in blocks)
assert any(b['kind']=='heading' and b['text']=='资产端分析' for b in blocks)
assert any(b['kind']=='heading' and b['text']=='总资产变化：' for b in blocks)
assert not any(b['kind']=='heading' and re.match(r'^1\.1',b['text']) for b in blocks)
bad=root/'unmapped.html';bad.write_text(fixture.replace('</body>','<p>unmapped-sentinel</p></body>'),encoding='utf8')
rejected=subprocess.run([str(cli),str(bad),str(root/'rejected.docx')],capture_output=True,timeout=150)
assert rejected.returncode!=0 and not (root/'rejected.docx').exists()
records.append(dict(case='unmapped-outer-content',passed=True,rejected=True))
(root/'result.json').write_text(json.dumps(dict(passed=True,cases=records),ensure_ascii=False,indent=2),encoding='utf8')
print(json.dumps(dict(passed=True,cases=len(records)),ensure_ascii=False))
