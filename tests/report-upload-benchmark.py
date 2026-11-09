"""Anonymous same-input upload-component benchmark; no Qt/renderer claim."""
import argparse
import hashlib
import json
from pathlib import Path
import statistics
import subprocess
import tempfile
import time
from openpyxl import Workbook

p=argparse.ArgumentParser();p.add_argument('--before',required=True);p.add_argument('--runtime',required=True);p.add_argument('--fixtures',required=True);p.add_argument('--output',required=True);args=p.parse_args()
root=Path(__file__).resolve().parents[1];runtime=Path(args.runtime);fixtures=Path(args.fixtures);destination=Path(args.output)
if destination.exists():raise SystemExit('Evidence must not be overwritten')
policy=json.loads((root/'tests/fixtures/invoice-header-policy.json').read_text(encoding='utf8'))
scripts={'before':Path(args.before)/'app/report-center-batch.py','after':root/'app/report-center-batch.py'}
result={'scope':'Complete private upload worker: Python startup, staging, real parser, classification, identity, selection and analysis copies. Excludes Qt native readiness and report generation.',
        'sourceHashes':{k:hashlib.sha256(v.read_bytes()).hexdigest() for k,v in scripts.items()},'cases':{}}
with tempfile.TemporaryDirectory(prefix='report-benchmark-') as folder:
    temp=Path(folder);book=Workbook(write_only=True);sheet=book.create_sheet('科目余额表');sheet.append(['科目余额表']);sheet.append(['编制单位：匿名综合测试企业']);sheet.append(['科目','期末余额','本期发生','金额A','金额B','金额C'])
    for i in range(15000):sheet.append(['匿名科目'+str(i),i,-i,10,20,30])
    large=temp/'large.xlsx';book.save(large)
    cases={'single-excel':[fixtures/'财报.xlsx'],'single-text-pdf':[fixtures/'财报.pdf'],'multi-sheet':[fixtures/'四表.xlsx'],'large-excel':[large],
           'supplement':[fixtures/'财报.xlsx',fixtures/'进项多Sheet.xlsx',fixtures/'销项.xlsx']}
    for name,paths in cases.items():
        result['cases'][name]={}
        for version,script in scripts.items():
            times=[];metrics=[]
            for repeat in range(5):
                stage=temp/(name+'-'+version+'-'+str(repeat));stage.mkdir()
                request={'sources':list(map(str,paths)),'stagingParent':str(stage),'runtimeRoot':str(runtime),'invoicePolicy':policy,'requestId':'bench'}
                if name=='supplement':
                    initial=dict(request,sources=[str(paths[0])]);response=subprocess.run([str(runtime/'runtime/python/python.exe'),'-I','-B','-S',str(script)],input=json.dumps(initial).encode()+b'\n',capture_output=True,check=True)
                    prior=json.loads(response.stdout);request['inspectionCache']=prior.get('inspectionCache',{})
                    request['previousSelection']={'hashes':[f['sha256'] for f in prior['files']],'choices':prior.get('choices',{})}
                start=time.perf_counter();response=subprocess.run([str(runtime/'runtime/python/python.exe'),'-I','-B','-S',str(script)],input=json.dumps(request).encode()+b'\n',capture_output=True,check=True);elapsed=(time.perf_counter()-start)*1000
                value=json.loads(response.stdout)
                if value['status']!='ok':raise RuntimeError('Import failed')
                if repeat:times.append(round(elapsed,2));metrics.append(value.get('inspectionMetrics',{}))
            result['cases'][name][version]={'medianMs':statistics.median(times),'samplesMs':times,'metrics':metrics}
destination.write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf8')
print(json.dumps({name:{version:data['medianMs'] for version,data in values.items()} for name,values in result['cases'].items()}))
