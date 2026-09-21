"""Report actual original/native label collisions separately from semantic parity."""
import json
from pathlib import Path
import sys
root=Path(sys.argv[1]);findings=[];count=0
for case in sorted(root.glob('case-*')):
 native=json.loads((case/'native.json').read_text(encoding='utf8'))
 original=json.loads((case/'original.json').read_text(encoding='utf8'))
 for owner,records in [('native',native['nativeIntersections']),('original',original['labelBoxIntersections'])]:
  for item in records:findings.append(dict(case=case.name,owner=owner,**item))
 count+=1
assert count==320,count
(root/'readability.json').write_text(json.dumps(dict(cases=count,findings=findings),ensure_ascii=False,indent=2),encoding='utf8')
print(f'charts={count}; label_intersections={len(findings)}; affected_cases={len({r["case"] for r in findings})}')
assert not findings,'profit chart readability remains incomplete'
