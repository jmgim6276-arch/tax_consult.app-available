"""Fingerprint the actual scripts emitted by unchanged GenerateReport methods."""
import hashlib
import json
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
out=[]
for c in json.loads(Path(__file__).with_name('cases.json').read_text(encoding='utf8')):
    raw=(ROOT/'build/smart-tax-reports/original-output'/f"{c['id']}.py").read_text(encoding='utf8')
    body=raw.split('def generate_webpage():\n',1)[1]
    charts, rest=body.split('    html_template = f"""\n',1)
    template=rest.split('    """\n',1)[0]
    # The only random inputs in these two modules are pie colors. Keep all
    # numeric values, labels, branches and fixed HTML/CSS exactly comparable.
    charts=re.sub(r'#[0-9a-fA-F]{6}', '#RANDOM', charts.strip())
    template=template.strip()
    out.append(dict(id=c['id'],chartsSha256=hashlib.sha256(charts.encode()).hexdigest(),
                    templateSha256=hashlib.sha256(template.encode()).hexdigest()))
Path(__file__).with_name('oracle.json').write_text(json.dumps(out,indent=2),encoding='utf8')
print(len(out),'original report fingerprints saved')
