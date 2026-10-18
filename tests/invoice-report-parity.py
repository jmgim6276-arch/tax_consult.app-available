"""Compare local invoice HTML data; report counts only, never customer cells."""
import argparse
from html.parser import HTMLParser
import json
from pathlib import Path
import re

class Content(HTMLParser):
    def __init__(self):
        super().__init__(); self.tables=[]; self.cells=[]; self.cell=None; self.heads=[]; self.heading=None; self.visible=[]; self.hidden=0
    def handle_starttag(self, tag, attrs):
        if tag in ('script','style','title'): self.hidden+=1
        if tag=='table': self.cells=[]
        if tag in ('td','th'): self.cell=''
        if tag in ('h1','h2','h3'): self.heading=''
    def handle_data(self, data):
        if not self.hidden and data.strip(): self.visible.append(re.sub(r'\s+','',data))
        if self.cell is not None: self.cell+=data
        if self.heading is not None: self.heading+=data
    def handle_endtag(self, tag):
        if tag in ('script','style','title'): self.hidden-=1
        if tag in ('td','th') and self.cell is not None:
            self.cells.append(re.sub(r'\s+',' ',self.cell).strip()); self.cell=None
        if tag=='table': self.tables.append(self.cells)
        if tag in ('h1','h2','h3') and self.heading is not None:
            self.heads.append(re.sub(r'\s+',' ',self.heading).strip()); self.heading=None

def strip_functions(source):
    # Ignore presentation callbacks for this data comparison, without executing JS.
    while True:
        try: return json.loads(source)
        except json.JSONDecodeError as error:
            start=error.pos
            if not source.startswith('function',start): raise
            brace=source.index('{',start); depth=1; pos=brace+1; quote=None
            while depth:
                char=source[pos]
                if quote:
                    if char=='\\': pos+=1
                    elif char==quote: quote=None
                elif char in ('"',"'",'`'): quote=char
                elif char=='{': depth+=1
                elif char=='}': depth-=1
                pos+=1
            source=source[:start]+'"<presentation-function>"'+source[pos:]

def datum(value):
    if isinstance(value,list): return [datum(x) for x in value]
    if isinstance(value,dict): return {k:datum(v) for k,v in value.items() if k in ('name','value','children')}
    return value

def charts(source):
    specs=re.findall(r'var option_\w+\s*=\s*(\{.*?\});',source,re.S)
    if not specs: specs=re.findall(r'\.setOption\((\{.*?\})\);',source,re.S)
    result=[]
    for spec in specs:
        obj=strip_functions(spec)
        result.append({'series':[{k:datum(s[k]) for k in ('name','type','data') if k in s} for s in obj.get('series',[])],
                       'xAxis':[datum(x.get('data',[])) for x in obj.get('xAxis',[])],
                       'yAxis':[datum(x.get('data',[])) for x in obj.get('yAxis',[])]})
    return result

def main():
    parser=argparse.ArgumentParser(); parser.add_argument('reference',type=Path); parser.add_argument('candidate',type=Path)
    args=parser.parse_args(); texts=[p.read_text(encoding='utf-8-sig') for p in (args.reference,args.candidate)]
    a,b=Content(),Content(); a.feed(texts[0]);b.feed(texts[1]);ca,cb=map(charts,texts)
    result={'headings':[len(a.heads),len(b.heads)],'headings_equal':a.heads==b.heads,'visible_text_equal':a.visible==b.visible,
            'tables':[len(a.tables),len(b.tables)],'table_cells_equal':a.tables==b.tables,
            'charts':[len(ca),len(cb)],'chart_data_equal':ca==cb,
            'different_chart_indexes':[i for i,(x,y) in enumerate(zip(ca,cb)) if x!=y],
            'scope':'heading/table cells/chart series+axis data; excludes random styling and presentation callbacks'}
    print(json.dumps(result,ensure_ascii=True))
    return 0 if all(result[k] for k in ('headings_equal','visible_text_equal','table_cells_equal','chart_data_equal')) else 1
if __name__=='__main__':raise SystemExit(main())
