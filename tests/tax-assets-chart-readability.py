"""Independent failing gate for overlapping labels; parity is not readability."""
from pathlib import Path
import json,sys
root=Path(sys.argv[1]);findings=[];cases=0
for path in sorted(root.glob('case-*/original.json')):
    data=json.loads(path.read_text(encoding='utf8'));cases+=1
    for item in data['labelBoxIntersections']:findings.append(dict(case=path.parent.name,renderer='original',**item))
    for item in json.loads((path.parent/'native-label-bounds.json').read_text(encoding='utf8')):
        findings.append(dict(case=path.parent.name,renderer='native',**item))
assert cases==240,cases
(root/'readability-findings.json').write_text(json.dumps({'cases':cases,'findings':findings},ensure_ascii=False,indent=2),encoding='utf8')
print('Checked',cases,'original/native chart pairs;',len(findings),'label-box intersections exceeding 2 px in both axes')
sys.exit(1 if findings else 0)
