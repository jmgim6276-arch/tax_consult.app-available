import ast
import inspect
import json
import textwrap
from pathlib import Path
from pyecharts import options as opts
from pyecharts.charts import Bar, Line, Pie, Scatter, Liquid, Gauge, Radar, Tree, TreeMap, WordCloud, Bar3D

DEST = Path(__file__).resolve().parents[2]

def clean(value):
    if hasattr(value, 'opts'):
        return clean(value.opts)
    if isinstance(value, dict):
        return {k: clean(v) for k, v in value.items() if v is not None}
    if isinstance(value, (list, tuple)):
        return [clean(x) for x in value]
    return value

def keyword_paths(cls):
    tree = ast.parse(textwrap.dedent(inspect.getsource(cls.__init__)))
    paths = {}
    def visit_dict(node, prefix):
        if isinstance(node, ast.List):
            for i, element in enumerate(node.elts):
                visit_dict(element, prefix + [i])
            return
        if not isinstance(node, ast.Dict):
            return
        for key, value in zip(node.keys, node.values):
            if not isinstance(key, ast.Constant):
                continue
            p = prefix + [key.value]
            if isinstance(value, ast.Name):
                paths[value.id] = p
            elif isinstance(value, ast.Dict):
                visit_dict(value, p)
    for node in ast.walk(tree):
        targets = node.targets if isinstance(node, ast.Assign) else [node.target] if isinstance(node, ast.AnnAssign) else []
        if any(isinstance(t, ast.Attribute) and t.attr == 'opts' for t in targets):
            visit_dict(node.value, [])
    return paths

schema = {'factories': {}, 'charts': {}}
for name in ['InitOpts','TitleOpts','LegendOpts','TooltipOpts','ToolboxOpts','LabelOpts','AxisOpts','Axis3DOpts','GridOpts','Grid3DOpts','VisualMapOpts','ItemStyleOpts','LineStyleOpts','AreaStyleOpts','TextStyleOpts','AxisLineOpts','AxisTickOpts','SplitAreaOpts','SplitLineOpts','EffectOpts','MarkAreaOpts','GraphicText','GraphicItem','GraphicTextStyleOpts','GraphicBasicStyleOpts']:
    cls = getattr(opts, name)
    schema['factories'][name] = {'defaults':clean(cls()), 'paths':keyword_paths(cls)}

# VisualMap builds this path through a local _inrange_op dictionary rather than
# a literal self.opts assignment. This is the archived color-only usage.
schema['factories']['VisualMapOpts']['paths']['range_color'] = ['inRange', 'color']

for cls in [Bar, Line, Pie, Scatter, Liquid, Gauge, Radar, Tree, TreeMap, WordCloud, Bar3D]:
    chart = cls()
    initial = clean(chart.options)
    if cls in [Bar, Line, Scatter]:
        chart.add_xaxis(['x']).add_yaxis('series', [1])
    elif cls is Radar:
        chart.add_schema([opts.RadarIndicatorItem(name='x', max_=1)])
        chart.add('series', [[1]])
    elif cls in [Tree, TreeMap]:
        chart.add('series', [{'name':'x', 'value':1}])
    elif cls is Liquid:
        chart.add('series', [0.5])
    elif cls is Bar3D:
        chart.add('series', [[0, 0, 1]])
    else:
        chart.add('series', [('x', 1)])
    schema['charts'][cls.__name__] = {'initial':initial, 'series':clean(chart.options['series'][0])}
    if cls is Radar:
        schema['charts']['Radar']['radar'] = clean(chart.options['radar'][0])

out = DEST / 'app' / 'historical-chart-schema.json'
out.write_text(json.dumps(schema, ensure_ascii=False, separators=(',',':')), encoding='utf-8')
print('Saved schema:', out.name)
print('Factory mappings:', {k:len(v['paths']) for k,v in schema['factories'].items()})
