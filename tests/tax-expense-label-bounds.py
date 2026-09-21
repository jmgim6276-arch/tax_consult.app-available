"""Measure real original/native label bounds, then verify group-only horizontal movement."""
from pathlib import Path
import json,math,re,runpy,sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
mode=sys.argv[1]
if mode=='record':
    root=Path(sys.argv[2]);records={};outside=0
    for case in sorted(root.glob('case-*')):
        data=json.loads((case/'native.json').read_text(encoding='utf8'));model=data['models'][1]
        if not model['categories']:continue
        close=plt.close;captured=[]
        def inspect(figure=None):
            if plt.get_fignums() and plt.gcf().axes:
                fig=plt.gcf();fig.canvas.draw();ax=fig.axes[0];renderer=fig.canvas.get_renderer()
                captured.append({'bounds':[list(t.get_window_extent(renderer).bounds) for t in ax.texts],
                    'plot':list(ax.get_window_extent(renderer).bounds),'positions':[list(t.get_position()) for t in ax.texts],
                    'values':[list(line.get_ydata()) for line in ax.lines],'texts':[t.get_text() for t in ax.texts]})
            close(figure)
        plt.close=inspect
        try:runpy.run_path(data['scripts'][1],run_name='__main__')
        finally:plt.close=close
        assert len(captured)==1
        record={'original':captured[0],'native':{'bounds':model['labelBounds'],'plot':model['plot']},'count':len(model['categories'])}
        for path in ('original','native'):
            item=record[path];left,_,width,_=item['plot']
            outside+=sum(b[0]<left+3-1e-6 or b[0]+b[2]>left+width-3+1e-6 for b in item['bounds'])
        records[case.name]=record
    (root/'label-bounds.json').write_text(json.dumps(records,ensure_ascii=False,indent=2),encoding='utf8')
    print('Recorded',len(records),'nonempty charts;',outside,'labels outside padded plot across both renderers')
elif mode=='verify':
    before,after=(Path(p) for p in sys.argv[2:]);old=json.loads((before/'label-bounds.json').read_text(encoding='utf8'));new=json.loads((after/'label-bounds.json').read_text(encoding='utf8'))
    assert old.keys()==new.keys() and len(old)==220
    fixed=controls=0
    for case,a in old.items():
        b=new[case];assert a['count']==b['count']
        for key in ('positions','values','texts'):assert a['original'][key]==b['original'][key],(case,key)
        for kind in ('original','native'):
            x,y=a[kind],b[kind];assert x['plot']==y['plot'],(case,kind,'plot changed')
            left,_,width,_=y['plot'];n=a['count']
            for i in range(n):
                indices=range(i,len(x['bounds']),n);shifts=[]
                outside=any(x['bounds'][j][0]<left+3-1e-6 or sum(x['bounds'][j][::2])>left+width-3+1e-6 for j in indices)
                for j in indices:
                    before_box,box=x['bounds'][j],y['bounds'][j]
                    assert box[0]>=left+3-1e-6 and box[0]+box[2]<=left+width-3+1e-6,(case,kind,'label outside plot',box)
                    assert all(math.isclose(u,v,abs_tol=1e-6) for u,v in zip(before_box[1:],box[1:])),(case,kind,'vertical position or glyph size changed')
                    shifts.append(box[0]-before_box[0])
                assert all(math.isclose(d,shifts[0],abs_tol=1e-6) for d in shifts),(case,kind,'period spacing changed')
                if outside:fixed+=1
                else:assert abs(shifts[0])<1e-6;controls+=1
        am=json.loads((before/case/'native.json').read_text(encoding='utf8'))['models']
        bm=json.loads((after/case/'native.json').read_text(encoding='utf8'))['models']
        for part in range(2):
            for key in ('categories','title','limits','ticks','tickLabels','offsets','offsetX'):assert am[part][key]==bm[part][key]
            for aa,bb in zip(am[part]['series'],bm[part]['series']):assert aa['values']==bb['values'] and aa['labels']==bb['labels']
        assert am[0]['labelBounds']==bm[0]['labelBounds'],'income bar labels changed'
    assert fixed>0 and controls>0
    print('PASS',fixed,'edge groups moved together;',controls,'interior groups unchanged; all label bounds inside plot')
elif mode=='wide':
    root=Path(sys.argv[2]);script=root/'case-1-0-0-6/chart-2.py'
    program=script.read_text(encoding='utf8')
    program,count=re.subn(r'(srcbfx_fy_data(?:_sq)? = \[)[^\]]*',r'\g<1>123456.78',program)
    assert count==2
    close,save=plt.close,plt.savefig;checked=[]
    def inspect(figure=None):
        if plt.get_fignums() and plt.gcf().axes:
            fig=plt.gcf();fig.canvas.draw();ax=fig.axes[0];renderer=fig.canvas.get_renderer();area=ax.get_window_extent(renderer)
            assert len(ax.texts)==2 and all(list(line.get_ydata())==[123456.78] for line in ax.lines)
            for label in ax.texts:
                box=label.get_window_extent(renderer);assert box.x0>=area.x0+3-1e-6 and box.x1<=area.x1-3+1e-6
            checked.append(1)
        close(figure)
    plt.close=inspect;plt.savefig=lambda *args,**kwargs:save(str(root/'wide-original.png'),**kwargs)
    try:exec(compile(program,str(script),'exec'),{'__name__':'__main__'})
    finally:plt.close=close;plt.savefig=save
    assert len(checked)==1
    print('PASS actual original chart with wide single-category amount labels')
else:raise ValueError(mode)
