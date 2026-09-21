"""Compare pre-fix matrix with candidate; execute the actual empty chart script."""
from pathlib import Path
import json
import runpy
import sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

before,after=(Path(p).resolve() for p in sys.argv[1:])
fixed=unchanged=0
for old_path in sorted(before.glob('case-*.json')):
    old=json.loads(old_path.read_text(encoding='utf8'))
    new=json.loads((after/old_path.name).read_text(encoding='utf8'))
    assert new['success'],(old_path.name,'empty detail still aborts chapter')
    if old['success']:
        for key in ('replacements','tables','cells','rowHeights','continuations','deleted','originalDeleted'):
            assert old[key]==new[key],(old_path.name,key)
        old_root=str(before).replace('\\','\\\\')
        new_root=str(after).replace('\\','\\\\')
        assert '\n'.join(old['lines']).replace(old_root,'ROOT')=='\n'.join(new['lines']).replace(new_root,'ROOT'),old_path.name
        unchanged+=1
    else:
        assert old['error']=='成本费用列支分析数据错误2'
        table=new['tables'][1]
        columns=5 if table['slide']==34 else 3
        assert table['rows']==[['无可展示明细']+['--']*(columns-1)]
        assert len(new['tables'][0]['rows'])>=3
        assert any(r['slide']>=36 for r in new['replacements']) or new['continuations']
        fixed+=1
assert (fixed,unchanged)==(332,5300),(fixed,unchanged)

# Run generated source, inspecting actual artists before save/close.
original_save,original_close=plt.savefig,plt.close
charts=0
def save(*args,**kwargs):
    global charts
    ax=plt.gca()
    assert not ax.axison
    assert [t.get_text() for t in ax.texts]==['当前展示条件下无费用明细']
    assert all(len(line.get_xdata())==0 for line in ax.lines)
    original_save(str(after/('empty-chart-%d.png'%charts)),**kwargs);charts+=1
plt.savefig=save
try:
    for cumulative in (0,1):
        script=after/('case-42-%d-0-0'%cumulative)/'chart-2.py'
        runpy.run_path(str(script),run_name='__main__')
finally:
    plt.savefig=original_save;plt.close=original_close
assert charts==2
print('PASS 332 recovered chapters, 5300 unchanged controls, 2 actual empty charts')
