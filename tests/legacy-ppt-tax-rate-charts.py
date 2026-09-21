"""Inspect actual original Matplotlib bars, annotations and percentage axes."""
from pathlib import Path
import json
import math
import runpy
import sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

root=Path(sys.argv[1]).resolve();count=0;failures=[]
close=plt.close
for case in sorted(root.glob('case-*')):
    if not case.is_dir():continue
    source=json.loads((case/'input.json').read_text(encoding='utf8'))
    capture=[]
    def inspect(figure=None):
        if plt.get_fignums():
            fig=plt.gcf()
            if fig.axes:
                ax=fig.axes[0]
                capture.append({'ylabel':ax.get_ylabel(),'title':ax.get_title(),
                    'categories':[t.get_text() for t in ax.get_xticklabels()],
                    'bars':[p.get_height() for p in ax.patches],
                    'texts':[t.get_text() for t in ax.texts],
                    'ylabelColor':ax.yaxis.label.get_color(),
                    'size':[float(v) for v in fig.get_size_inches()]})
        close(figure)
    plt.close=inspect
    try:runpy.run_path(str(case/'chart-1.py'),run_name='__main__')
    finally:plt.close=close
    assert len(capture)==1,(case,'figure count')
    data=capture[0];n=len(source['rates'])
    assert len(data['bars'])==n*2 and len(data['texts'])==n*2,(case,'series or annotation missing')
    assert data['categories']==(['毛利率','增值税税负率','所得税税负率','费用率'] if source['vat'] else ['毛利率','所得税税负率','费用率'])
    for raw,bar,label in zip(source['rates'],data['bars'],data['texts']):
        assert math.isclose(raw*100,bar,abs_tol=.00501),(case,'percentage conversion',raw,bar)
        assert label==str(float(bar))+'%',(case,'amount text instead of percent')
    assert all(t.startswith('平均值\n') and t.endswith('%') for t in data['texts'][n:])
    assert data['title']=='财务指标对比' and data['size']==[12,4.2]
    assert data['ylabelColor']==('white' if source['theme']==7 else 'black')
    (case/'actual.json').write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf8')
    if len(sys.argv)>2:
        before=json.loads((Path(sys.argv[2])/case.name/'actual.json').read_text(encoding='utf8'))
        assert {k:v for k,v in data.items() if k!='ylabel'}=={k:v for k,v in before.items() if k!='ylabel'},(case,'unexpected data/text/layout input change')
    if data['ylabel']!='百分比（%）':failures.append((case.name,data['ylabel']))
    count+=1
assert count==60,count
assert not failures,('incorrect percentage axes',failures)
print('PASS 60 actual percentage chart axes; data, annotations, categories and dark-axis contrast')
