"""Opt-in punctuation containment must not change existing helper callers."""
from pathlib import Path
import sys
from pptx import Presentation
from pptx.dml.color import RGBColor
from pptx.oxml import parse_xml
from pptx.util import Inches

before,after,templates=map(Path,sys.argv[1:])
helpers=[]
for root in (before,after):
 scope=dict(RGBColor=RGBColor,parse_xml=parse_xml,Inches=Inches)
 exec((root/'table-helper.py').read_text(encoding='utf8'),scope)
 helpers.append(scope['insert_table_data'])
count=0
for kind,page in [('cw',37),('sw',88)]:
 for theme in ('commercial','dark','red','green','white'):
  for rows in (2,17):
   decks=[Presentation(str(templates/f'{kind}_{theme}.pptx')) for _ in helpers]
   columns=len(next(s.table for s in decks[0].slides[page].shapes if s.has_table).columns)
   values=[[f'合成 {row}，列 {col}（保留）' for col in range(columns)] for row in range(rows)]
   for deck,helper in zip(decks,helpers):assert helper(deck,page,values)
   assert decks[0].slides[page]._element.xml==decks[1].slides[page]._element.xml,(kind,theme,rows)
   count+=1
print(f'PASS {count} legacy default helper comparisons across ten templates; existing rows and appended rows unchanged')
