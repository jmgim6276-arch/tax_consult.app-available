"""Evaluate original chart code with pyecharts 2.0.8 and Python f-strings.

Only developer-side synthetic scripts are evaluated. Product uses neither Python
nor this capture. The original file writer is excluded from this execution.
"""
import json
from pathlib import Path
import sys
from pyecharts.charts.base import Base

ROOT=Path(__file__).resolve().parents[2]
folder=Path(sys.argv[1]) if len(sys.argv)>1 else ROOT/'build/smart-tax-reports/original-output'
files=sorted(folder.glob('*.py'))
assert len(files)==269
for file in files:
    captures=[]
    def capture(chart,*args,**kwargs):
        chart._prepare_render()
        meta=dict(id='historical_chart_'+str(len(captures)+1),width=chart.width,height=chart.height)
        captures.append(chart.json_contents)
        return '<div id="{id}" class="chart-container" style="width:{width};height:{height};"></div>'.format(**meta)
    Base.render_embed=capture
    code=file.read_text(encoding='utf8').split('    with open(',1)[0]+'    return html_template\n'
    namespace={}
    exec(compile(code,'trusted-original-synthetic-report','exec'),namespace)
    html=namespace['generate_webpage']()
    file.with_suffix('.reference.json').write_text(json.dumps(dict(html=html),ensure_ascii=False),encoding='utf8')
    file.with_suffix('.reference.js').write_text('['+','.join(captures)+']',encoding='utf8')
print('Python f-string and pyecharts references captured:',len(files))
