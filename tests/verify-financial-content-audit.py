"""Extract semantic HTML/PPTX content and verify Issue #21 synthetic captures.

This checks behavior evidence, not layout, policy approval, or full format parity.
All input/output artifacts are synthetic. Uses the Python standard library only.
"""
import argparse
import csv
import hashlib
import json
import math
import posixpath
import re
import zipfile
from html.parser import HTMLParser
from pathlib import Path
from xml.etree import ElementTree as ET


class HtmlContent(HTMLParser):
    def __init__(self, text):
        super().__init__()
        self.tables, self.headings, self.text = [], [], []
        self.table = self.row = self.cell = self.heading = None
        self.skip = 0
        self.feed(text)

    def handle_starttag(self, tag, attrs):
        if tag in ('script','style'): self.skip += 1
        if tag == 'table': self.table = []
        if tag == 'tr': self.row = []
        if tag in ('td','th'): self.cell = []
        if tag in ('h1','h2','h3','h4'): self.heading = []

    def handle_data(self, value):
        if not self.skip and value.strip(): self.text.append(value.strip())
        if self.cell is not None: self.cell.append(value)
        if self.heading is not None: self.heading.append(value)

    def handle_endtag(self, tag):
        if tag in ('script','style'): self.skip -= 1
        if tag in ('td','th') and self.cell is not None:
            if self.row is not None: self.row.append(''.join(self.cell).strip())
            self.cell = None
        if tag == 'tr' and self.row is not None:
            if self.table is not None: self.table.append(self.row)
            self.row = None
        if tag == 'table' and self.table is not None:
            self.tables.append(self.table)
            self.table = None
        if tag in ('h1','h2','h3','h4') and self.heading is not None:
            self.headings.append(''.join(self.heading).strip())
            self.heading = None


NS={'a':'http://schemas.openxmlformats.org/drawingml/2006/main',
    'c':'http://schemas.openxmlformats.org/drawingml/2006/chart',
    'p':'http://schemas.openxmlformats.org/presentationml/2006/main',
    'r':'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}


def ppt_content(path):
    slides, tables, charts = [], [], []
    with zipfile.ZipFile(path) as archive:
        names=archive.namelist()
        presentation=ET.fromstring(archive.read('ppt/presentation.xml'))
        relations=ET.fromstring(archive.read('ppt/_rels/presentation.xml.rels'))
        targets={r.attrib['Id']:r.attrib['Target'] for r in relations}
        # Removed template slides may remain as orphan ZIP parts. Only read the
        # presentation's ordered slide list, then its referenced charts.
        slide_names=[posixpath.normpath(posixpath.join('ppt',targets[s.attrib['{'+NS['r']+'}id']]))
                     for s in presentation.findall('p:sldIdLst/p:sldId',NS)]
        chart_names=set()
        for name in slide_names:
            root=ET.fromstring(archive.read(name))
            slides.append([''.join(p.itertext()) for p in root.findall('.//a:t',NS)])
            for table in root.findall('.//a:tbl',NS):
                tables.append([[''.join(t.itertext()) for t in row.findall('a:tc',NS)]
                               for row in table.findall('a:tr',NS)])
            rel_name=posixpath.join(posixpath.dirname(name),'_rels',posixpath.basename(name)+'.rels')
            if rel_name in names:
                rels={r.attrib['Id']:r.attrib['Target'] for r in ET.fromstring(archive.read(rel_name))}
                for chart in root.findall('.//c:chart',NS):
                    chart_names.add(posixpath.normpath(posixpath.join(posixpath.dirname(name),rels[chart.attrib['{'+NS['r']+'}id']])))
        for name in sorted(chart_names):
            root=ET.fromstring(archive.read(name))
            charts.append({'part':name,'series':[
                    {'name':s.findtext('c:tx/c:v',default='',namespaces=NS),
                     'categories':[t.text for t in s.findall('.//c:cat//c:pt/c:v',NS)],
                     'values':[t.text for t in s.findall('.//c:val//c:pt/c:v',NS)]}
                for s in root.findall('.//c:ser',NS)]})
    return dict(slides=slides,tables=tables,charts=charts)


def flatten(rows):
    for row in rows:
        yield row
        yield from flatten(row.get('children',[]))


def near(actual, expected):
    assert math.isclose(actual,expected,rel_tol=1e-8,abs_tol=1e-8),(actual,expected)


def normalized_text(value):
    return re.sub(r'\s+','',''.join(HtmlContent(value).text))


def metric_row(tables, label):
    for table in tables:
        for row in table[1:]:
            if row[0]==label:
                return row
    raise AssertionError('Missing table row: '+label)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--generated',type=Path,required=True)
    parser.add_argument('--captures',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--summary',type=Path,help='Optional compact synthetic evidence for review')
    args=parser.parse_args()
    fixtures=json.loads((args.generated/'fixtures.json').read_text(encoding='utf-8'))
    repository=Path(__file__).resolve().parents[1]
    with (repository/'docs/financial-content-inventory-20260920.csv').open(encoding='utf-8-sig',newline='') as f:
        inventory=list(csv.DictReader(f))
    assert len(inventory)==len({r['content_id'] for r in inventory})==95
    assert all(all(value.strip() for value in row.values()) for row in inventory)
    results=[]
    for fixture in fixtures:
        for seed in (1,5):
            key=f"{fixture['case']}-{seed}"
            folder=args.captures/key
            capture=json.loads((folder/'capture.json').read_text(encoding='utf-8'))
            balance={r['label']:r for r in flatten(capture['balance'])}
            income={r['label']:r for r in capture['income']}
            assert {'fin.is.'+r['field'] for r in capture['income']}=={
                r['content_id'] for r in inventory if r['content_id'].startswith('fin.is.')}
            for label,opening,closing in fixture['balance_assets']+fixture['balance_liabilities_equity']:
                divisor=10000 if fixture['balance_unit']=='万元' else 1
                near(balance[label]['opening'],opening/divisor)
                near(balance[label]['closing'],closing/divisor)
            for row in fixture['income']:
                label=re.sub(r'^(一、|二、|三、|四、|减：|加：)','',row['label'])
                near(income[label]['current'],row['current'])
                near(income[label]['previous'],row['previous'])
            for label in fixture['omitted_income_fields']:
                near(income[label]['current'],0)  # Characterize loss of presence; not a valid zero assertion.
            assert capture['balanceUnit']==fixture['balance_unit']
            assert capture['incomeUnit']==fixture['income_unit']
            assert capture['archivedChartSourceEqual'] and capture['archivedTemplateEqual'],key
            html_path=folder/capture['nativeOutput']/'财务分析报告.html'
            html=HtmlContent(html_path.read_text(encoding='utf-8-sig'))
            generic=ppt_content(html_path.with_suffix('.pptx'))
            legacy=ppt_content(folder/'legacy.pptx')
            findings=capture['findings']
            details=findings['advantagesDetail']+findings['risksDetail']+findings['actionsDetail']
            joined_html=''.join(html.text)
            html_detail=[normalized_text(d) in normalized_text(joined_html) for d in details]
            # Text can be split into runs; join per slide before checking prose.
            generic_text=''.join(''.join(s) for s in generic['slides'])
            legacy_text=''.join(''.join(s) for s in legacy['slides'])
            for metric in capture['briefMetrics']:
                if metric['label']=='净利率':
                    expected=income['净利润']['current']/income['营业收入']['current']*100
                else:
                    expected=income[metric['label']]['current']
                    assert metric['unit']==fixture['income_unit']
                near(float(metric['value']),expected)
            assert len(capture['briefMetrics'])==9
            assert all(html_detail),key+' HTML lost finding explanation'
            assert all(normalized_text(d) in normalized_text(generic_text) for d in details)
            assert all(normalized_text(d) in normalized_text(legacy_text) for d in details)
            # Match concrete table cells and editable chart caches, not counts.
            for row in capture['genericIncome']+capture['genericExpenses']:
                actual=metric_row(generic['tables'],row['label'])
                assert f"{row['current']:,.2f}" in actual or f"{row['current']:.2f}" in actual,(key,actual,row)
            categories=[r['label'] for r in capture['genericIncome']]
            income_series=[s for c in generic['charts'] for s in c['series'] if s['categories']==categories]
            assert len(income_series)==2,key+' income chart missing'
            for series,field in zip(income_series,('previous','current')):
                assert len(series['values'])==len(capture['genericIncome'])
                for value,row in zip(series['values'],capture['genericIncome']): near(float(value),row[field])
            legacy_income=next(t for t in legacy['tables'] if t[0][0]=='项目' and any(r[0]=='一、营业收入' for r in t))
            for label in ('营业收入','营业成本','营业利润','利润总额','所得税费用','净利润'):
                row=next(r for r in legacy_income if re.sub(r'^[一二三四]、','',r[0])==label)
                near(float(row[1].replace(',','')),income[label]['previous'])
                near(float(row[2].replace(',','')),income[label]['current'])
            result={'case':key,'narrativeVariant':capture['narrativeVariant'],
                'company':capture['company'],'period':capture['period'],'parameters':capture['parameters'],
                'units':[capture['balanceUnit'],capture['incomeUnit']],
                'archived_chart_source_equal':capture['archivedChartSourceEqual'],
                'archived_template_equal':capture['archivedTemplateEqual'],
                'brief_metrics':capture['briefMetrics'],'findings_counts':{k:len(v) for k,v in findings.items() if isinstance(v,list)},
                'detail_coverage':{'total':len(details),'html':sum(html_detail),
                    'generic_ppt':sum(normalized_text(d) in normalized_text(generic_text) for d in details),
                    'legacy_ppt':sum(normalized_text(d) in normalized_text(legacy_text) for d in details)},
                'html_headings':html.headings,'html_tables':html.tables,
                'generic_income':capture['genericIncome'],'generic_metrics':capture['genericMetrics'],
                'charts':capture['charts'],'generic_ppt':generic,'legacy_ppt':legacy,
                'artifact_sha256':{p.name:hashlib.sha256(p.read_bytes()).hexdigest()
                    for p in [html_path,html_path.with_suffix('.pptx'),folder/'legacy.pptx']}}
            results.append(result)
            print(key, 'variant',capture['narrativeVariant'],'HTML tables',len(html.tables),
                  'PPT slides',len(generic['slides']),len(legacy['slides']),'details',result['detail_coverage'])
    args.output.parent.mkdir(parents=True,exist_ok=True)
    args.output.write_text(json.dumps({'cases':results},ensure_ascii=False,indent=2),encoding='utf-8')
    if args.summary:
        compact=[]
        for result in results:
            compact.append({k:result[k] for k in ('case','narrativeVariant','period','parameters','units',
                'archived_chart_source_equal','archived_template_equal','detail_coverage','artifact_sha256')})
            item=compact[-1]
            item['brief_metrics']=[{k:m[k] for k in ('label','value','unit')} for m in result['brief_metrics']]
            item['generic_income']=[{k:r[k] for k in ('label','previous','current')} for r in result['generic_income']]
            item['generic_metrics']=[{k:r[k] for k in ('label','formula','value')} for r in result['generic_metrics']]
            item['html_metric_table']=[row[:4] for row in result['html_tables'][-1]]
            item['tables_and_active_slides']={'html_tables':len(result['html_tables']),
                'generic_slides':len(result['generic_ppt']['slides']),'legacy_slides':len(result['legacy_ppt']['slides'])}
            categories=[r['label'] for r in result['generic_income']]
            item['generic_income_chart']=[s for c in result['generic_ppt']['charts'] for s in c['series'] if s['categories']==categories]
            item['html_first_chart_series']=[{'type':s['type'],'data':s.get('data')} for s in result['charts'][0]['option']['series']]
        provenance=json.loads((args.generated/'provenance.json').read_text(encoding='utf-8'))
        for name in ('app/analysisreportcomposer.cpp','app/legacybusinessanalysisadapter.cpp','app/analysisreview.h',
                     'app/legacy-ppt/cwtjdccwppt.cpp','app/legacypresentationrenderer.cpp','parsecwtj.cpp',
                     'tests/financial-content-audit.cpp','tests/verify-financial-content-audit.py'):
            provenance['active_sources'][name]=hashlib.sha256((repository/name).read_bytes()).hexdigest()
        summary={'issue':'https://github.com/jmgim6276-arch/caishui-suiyue/issues/21',
            'capture_date':'2026-09-20','content_records':len(inventory),'toolchain':'Qt 5.9 / MinGW 5.3 / Calamine worker / configured legacy Python PPT runtime',
            'verification_scope':'Real parser and generators; semantic HTML tables, PPT active slides, tables and editable income chart caches. Not visual, rule approval, external opening or PDF acceptance.',
            'provenance':provenance,'fixtures':fixtures,'cases':compact}
        args.summary.parent.mkdir(parents=True,exist_ok=True)
        args.summary.write_text(json.dumps(summary,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    print('PASS: eight real-parser captures match complete synthetic statement values and pinned archived source output.')


if __name__=='__main__':
    main()
