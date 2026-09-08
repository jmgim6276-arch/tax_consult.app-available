"""Retain source tooltip wording without copying account, license or network code."""
import ast,hashlib,json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];SOURCE=ROOT/'build/tax-calculation-inspection-20260908/source'
helptext={};hashes={}
for path in sorted(SOURCE.glob('*.cpp')):
    source=path.read_text(encoding='utf-8-sig');source=re.sub(r'/\*.*?\*/','',source,flags=re.S)
    values=[]
    for match in re.finditer(r'ui->\w+->setToolTip\(\s*((?:"(?:\\.|[^"\\])*"\s*)+)\);',source):
        text=''.join(ast.literal_eval(literal) for literal in re.findall(r'"(?:\\.|[^"\\])*"',match[1]))
        if text not in values:values.append(text)
    if values:helptext[path.stem]=values;hashes[path.name]=hashlib.sha256(path.read_bytes()).hexdigest()
target=ROOT/'app/assets/smart-tax/source-help.json';target.write_text(json.dumps(helptext,ensure_ascii=False,indent=2)+'\n',encoding='utf8',newline='\n')
pin=Path(__file__).with_name('help-source-hashes.json')
if pin.exists():assert json.loads(pin.read_text())==hashes
pin.write_text(json.dumps(hashes,indent=2)+'\n')
qrc=ROOT/'app/smarttaxrestoration.qrc';text=qrc.read_text(encoding='utf8');entry='<file alias="source-help.json">assets/smart-tax/source-help.json</file>'
if entry not in text:qrc.write_text(text.replace('</qresource>',entry+'</qresource>'),encoding='utf8',newline='\n')
print('Source help:',len(helptext),'panels;',sum(map(len,helptext.values())),'original tips.')
