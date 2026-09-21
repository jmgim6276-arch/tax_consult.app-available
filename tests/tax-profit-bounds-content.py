"""The repair may change only hangingPunct on table paragraphs, never report text/style."""
from pathlib import Path
from zipfile import ZipFile
from xml.etree import ElementTree as E
import json
import sys

before,after=map(Path,sys.argv[1:])
ns={'a':'http://schemas.openxmlformats.org/drawingml/2006/main'}
def canonical(n):return n.tag,sorted(n.attrib.items()),n.text,n.tail,[canonical(c) for c in n]
cases=files=changed=0
for path in after.glob('case-*.json'):
 old=json.loads((before/path.name).read_text(encoding='utf8'));new=json.loads(path.read_text(encoding='utf8'))
 # Original instructions gain the matching keyword; all domain outputs stay identical.
 new['lines']=[line.replace(', contain_punctuation=True)',')') for line in new['lines']]
 for data in (old,new):
  data['lines']=['    lrcs_png_path = <per-case-output>/lrcs.png' if line.startswith('    lrcs_png_path = os.path.join(')
                 and line.endswith(', "lrcs.png")') else line for line in data['lines']]
 for table in new['tables']:assert table.pop('containPunctuation') is True
 assert old==new,(path,'business output changed')
 cases+=1
 if not new['decks']:continue
 for theme in ('commercial','dark','red','green','white'):
  name=path.stem+'-'+theme+'-native.pptx'
  with ZipFile(before/name) as a,ZipFile(after/name) as b:
   assert set(a.namelist())==set(b.namelist())
   for member in a.namelist():
    x,y=a.read(member),b.read(member)
    if x==y:continue
    if member.endswith(('.xml','.rels')) and canonical(E.fromstring(x))==canonical(E.fromstring(y)):continue
    assert member.startswith('ppt/slides/') and member.endswith('.xml'),(name,member)
    oldTree,newTree=E.fromstring(x),E.fromstring(y)
    for table in newTree.findall('.//a:tbl',ns):
     for p in table.findall('.//a:pPr',ns):
      if p.get('hangingPunct')=='0':p.attrib.pop('hangingPunct');changed+=1
    assert canonical(oldTree)==canonical(newTree),(name,member,'unexpected style or content change')
  files+=1
assert cases==2048 and files==80 and changed>0,(cases,files,changed)
print(f'PASS {cases} business models / {files} PPT packages; only {changed} paragraph wrapping attributes changed')
