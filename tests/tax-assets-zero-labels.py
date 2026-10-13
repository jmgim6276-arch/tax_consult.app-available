"""Measure the actual original Matplotlib and Qt label bounds for zero collisions."""
from pathlib import Path
import json
import runpy
import sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
root=Path(sys.argv[1]); close=plt.close; bad=[]; count=0
baseline=Path(sys.argv[2]) if len(sys.argv)>2 else None
controls=0
def overlap(a,b):
    x,y,w,h=a; u,v,s,t=b
    return min(x+w,u+s)>max(x,u) and min(y+h,v+t)>max(y,v)
for case in sorted(root.glob('case-*-group*')):
    model=json.loads((case/'model.json').read_text(encoding='utf8')); records=[]
    def inspect(figure=None):
        if plt.get_fignums() and plt.gcf().axes:
            fig=plt.gcf(); fig.canvas.draw(); ax=fig.axes[0]; renderer=fig.canvas.get_renderer()
            n=len(model['series'][0]['values']); boxes=[list(t.get_window_extent(renderer).bounds) for t in ax.texts]
            assert len(boxes)==n*2
            for j in range(2):
                values=list(ax.lines[j].get_ydata() if model['line'] else ax.containers[j].datavalues)
                assert values==model['series'][j]['values']
                assert [t.get_text() for t in ax.texts[j*n:(j+1)*n]]==model['series'][j]['labels']
            records.append(boxes)
        close(figure)
    plt.close=inspect
    try:runpy.run_path(model['script'],run_name='__main__')
    finally:plt.close=close
    assert len(records)==1
    for renderer,boxes in [('original',records[0]),('native',model['bounds'])]:
        n=len(boxes)//2
        for i in range(n):
            if model['series'][0]['values'][i]==model['series'][1]['values'][i]==0 and overlap(boxes[i],boxes[n+i]):
                bad.append([case.name,renderer,i])
    (case/'original-bounds.json').write_text(json.dumps(records[0]),encoding='utf8');count+=1
    if baseline:
        old=json.loads((baseline/case.name/'model.json').read_text(encoding='utf8'))
        assert old['series']==model['series'], (case,'amount or label changed')
        if case.name.split('-')[2]=='2':
            assert old['bounds']==model['bounds'], (case,'native control moved')
            previous=json.loads((baseline/case.name/'original-bounds.json').read_text())
            assert all(abs(x-y)<1e-7 for a,b in zip(previous,records[0]) for x,y in zip(a,b)), (case,'original control moved')
            controls+=1
(root/'collisions.json').write_text(json.dumps(bad),encoding='utf8')
print('cases=',count,'overlapping_zero_label_pairs=',len(bad),flush=True)
assert count==300 and not bad, bad[:8]
if baseline:
    assert controls==100,controls
    print('PASS 300 unchanged series and 100 unchanged original/native control bounds')
