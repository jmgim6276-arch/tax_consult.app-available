"""Execute trusted synthetic tax chart programs with the original Matplotlib."""
import json
from pathlib import Path
import runpy
import sys
import math
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.colors import to_hex

root=Path(sys.argv[1]).resolve()
original_close=plt.close
count=0
for case in sorted(root.glob("case-*")):
    if not case.is_dir():continue
    for kind in ("gauge","radar"):
        captured=[]
        def capture(figure=None):
            if plt.get_fignums():
                fig=plt.gcf()
                if fig.axes:
                    ax=fig.axes[0]
                    record={"size":[round(v*100) for v in fig.get_size_inches()],"xlim":list(ax.get_xlim()),"ylim":list(ax.get_ylim()),
                            "axesBounds":list(ax.get_position().bounds),"texts":[{"text":t.get_text(),"position":list(t.get_position()),"rotation":t.get_rotation(),"color":to_hex(t.get_color())} for t in ax.texts],
                            "xticklabels":[t.get_text() for t in ax.get_xticklabels()],"yticks":[float(v) for v in ax.get_yticks()],
                            "lines":[{"x":[float(v) for v in line.get_xdata()],"y":[float(v) for v in line.get_ydata()],"color":to_hex(line.get_color())} for line in ax.lines]}
                    captured.append(record)
                    if kind=="gauge":
                        record["needleTip"]=[float(v) for v in ax.patches[5].get_path().vertices[0]]
                        record["needleColor"]=to_hex(ax.patches[5].get_facecolor())
            original_close(figure)
        plt.close=capture
        try:runpy.run_path(str(case/('chart-1.py' if kind=='gauge' else 'chart-2.py')),run_name='__main__')
        finally:plt.close=original_close
        if not captured: capture() # the original gauge leaves its figure open
        assert len(captured)==1,(case,kind)
        (case/(kind+'-original.json')).write_text(json.dumps(captured[0],ensure_ascii=False,indent=2),encoding='utf-8')
        candidate=json.loads((case/'native.json').read_text(encoding='utf-8'))
        actual=captured[0]
        if kind=="gauge":
            assert actual['texts'][-1]['text']==str(candidate['score'])+'分',(case,'score')
            assert actual['needleColor']==candidate['needleColor'],(case,'needle color')
            angle=math.radians(candidate['needleAngle'])
            expected=[.295*math.cos(angle),.295*math.sin(angle)]
            assert all(math.isclose(a,b,abs_tol=1e-10) for a,b in zip(actual['needleTip'],expected)),(case,'needle angle/tip')
        else:
            assert actual['xticklabels']==candidate['radarLabels'],(case,'radar dimension order')
            assert len(actual['lines'])==1 and actual['lines'][0]['y']==candidate['radarValues']+[candidate['radarValues'][0]],(case,'radar values')
            assert actual['lines'][0]['color']==candidate['radarColor'],(case,'radar palette')
            assert all(t['color']==candidate['textColor'] for t in actual['texts']),(case,'radar text color')
        count+=1
    print("PASS original gauge/radar data:",case.name,flush=True)
assert count==120,count
print("PASS 120 actual original chart data comparisons; gauge raster and radar rendering acceptance are separate")
