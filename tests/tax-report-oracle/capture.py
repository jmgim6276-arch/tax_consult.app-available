import json
import sys
from importlib.metadata import version
from pathlib import Path
from pyecharts import options as opts
from pyecharts.charts import Bar, Line, Pie, Grid, Scatter, Liquid, Gauge, Radar, Tree, TreeMap, WordCloud, Bar3D
from pyecharts.commons.utils import JsCode
from pyecharts.charts.base import Base

if version('pyecharts') != '2.0.8':
    raise RuntimeError('The approved reference serializer is pyecharts 2.0.8')

root = Path(sys.argv[1]).resolve()
files = sorted(root.glob('*.archived-spec'))
expected = 96 if len(sys.argv) == 3 and sys.argv[2] == '--focused' else 240
if len(sys.argv) > 2 and sys.argv[2] != '--focused':
    raise RuntimeError('Unknown capture mode')
if len(files) != expected:
    raise RuntimeError(f'Expected {expected} archived specifications, found {len(files)}')
for file in files:
    captures = []
    def capture(chart, *args, **kwargs):
        chart._prepare_render()
        meta = {'id': 'historical_chart_' + str(len(captures) + 1), 'theme': chart.theme,
                'width': chart.width, 'height': chart.height}
        captures.append((meta, chart.json_contents))
        return '<div id="{id}" class="chart-container" style="width:{width};height:{height};"></div>'.format(**meta)
    Base.render_embed = capture
    name = file.stem
    template = file.with_suffix('.template').read_text(encoding='utf-8')
    program = 'def generate():\n' + file.read_text(encoding='utf-8') + '\n    return f"""' + template + '"""\n'
    namespace = dict(globals())
    exec(compile(program, 'trusted-synthetic-archived-tax-oracle', 'exec'), namespace)
    html = namespace['generate']()
    file.with_suffix('.expanded.html').write_text(html, encoding='utf-8')
    file.with_suffix('.reference.js').write_text('[' + ','.join('{metadata:' + json.dumps(meta) + ',option:' + option + '}' for meta, option in captures) + ']', encoding='utf-8')
    # Localize only dependency locations. Keep the archived body, inline Chart.js
    # programs and f-string evaluation independent of the native expander.
    for source, target in {
        'https://cdn.tailwindcss.com': 'tailwind.js',
        'https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css': 'fontawesome/css/all.min.css',
        'https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css': 'fontawesome4/css/font-awesome.min.css',
        'https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js': 'chart.umd.js',
        'https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js': 'chartjs-plugin-datalabels.min.js',
    }.items():
        html = html.replace(source, 'assets/historical/' + target)
    dependencies = ['echarts.min.js', 'echarts-gl.min.js', 'echarts-liquidfill.min.js', 'echarts-wordcloud.min.js']
    themes = {meta['theme'] for meta, _ in captures} - {'white', 'default', 'light', 'dark'}
    dependencies += ['themes/' + theme + '.js' for theme in sorted(themes)]
    html = html.replace('</head>', ''.join('<script src="assets/historical/' + dep + '"></script>\n' for dep in dependencies) + '</head>')
    init = 'window.historicalReportCharts=[];\n'
    for meta, option in captures:
        init += 'var c=echarts.init(document.getElementById(' + json.dumps(meta['id']) + '),' + json.dumps(meta['theme']) + ',{renderer:"canvas"});\n'
        init += 'c.setOption(' + option + ');window.historicalReportCharts.push(c);\n'
    init += 'document.documentElement.dataset.reportChartsReady="true";'
    html = html.replace('</body>', '<script>' + init.replace('</', '<\\/') + '</script></body>')
    file.with_suffix('.reference.html').write_text(html, encoding='utf-8')
print('PASS:', len(files), 'archived Python f-string HTML reference documents')
