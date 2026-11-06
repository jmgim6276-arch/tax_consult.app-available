"""Exercise actual C++ exported policy -> Python worker -> native importer."""
import argparse,copy,hashlib,importlib.util,json,os,subprocess
from pathlib import Path

p=argparse.ArgumentParser();p.add_argument('--probe',type=Path,required=True);p.add_argument('--fixtures',type=Path,required=True);p.add_argument('--runtime',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();a.output.mkdir(parents=True,exist_ok=False)
repo=Path(__file__).resolve().parents[1];spec=importlib.util.spec_from_file_location('batch',repo/'app/report-center-batch.py');batch=importlib.util.module_from_spec(spec);spec.loader.exec_module(batch)
policy=json.loads(subprocess.check_output([str(a.probe.resolve()),'--policy']))
assert policy==json.loads((repo/'tests/fixtures/invoice-header-policy.json').read_text(encoding='utf-8')),'Regenerate test fixture from actual C++ export'
batch.configure_invoice_policy(policy)
def native(path):return json.loads(subprocess.check_output([str(a.probe.resolve()),str(path.resolve())]))
records=[]
for path in sorted(a.fixtures.glob('*.xlsx')):
    target=a.output/path.stem;target.mkdir()
    catalog=batch.inspect_staged(batch.stage([str(path.resolve())],target),str(a.runtime))
    files=catalog['files'];invoice=files[0]['inspection'].get('invoice');expected=native(path)
    plan=batch.selection_plan(files,{'purchase':[0]} if invoice else {},['purchase'])
    batch.analysis_copies(files,plan,str(a.runtime),target)
    if expected['ok']:
        assert plan['ready'],(path.name,plan['problems'])
        sources=plan['analysisPaths']['purchase'];assert len(sources)==1
        actual=native(Path(sources[0]));assert actual==expected,(path.name,expected,actual)
    else:
        assert not plan['analysisPaths']['purchase'],path.name
    assert plan['appendix']==[0]
    records.append(dict(fixture=path.name,nativeOk=expected['ok'],ready=plan['ready'],selectedSheets=plan['selectedSheets'],recordsSha256=expected['recordsSha256']))
    # Main worker entry must receive and consume the same native contract.
    request=dict(requestId='policy-integration',action='select',files=files,choices={'purchase':[0]} if invoice else {},analysisRoles=['purchase'],sourceFingerprints=catalog['sourceFingerprints'],runtimeRoot=str(a.runtime),stagingParent=str(target),invoicePolicy=policy)
    proc=subprocess.run([str(a.runtime/'runtime/python/python.exe'),'-I','-B','-S',str(repo/'app/report-center-batch.py')],input=(json.dumps(request)+'\n').encode(),capture_output=True,timeout=45,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
    response=json.loads(proc.stdout);assert response['status']=='ok',(path.name,response)
    assert response['selection']['selectedSheets']==plan['selectedSheets']
invalid=[None,{},dict(policy,version=2),dict(policy,maximumHeaderRows=True),dict(policy,aliases={}),dict(policy,normalizationPattern='.*')]
for i,value in enumerate(invalid):
    req=dict(requestId='invalid',invoicePolicy=value,sources=['Z:/never-read.xlsx'],stagingParent=str(a.output),runtimeRoot=str(a.runtime))
    proc=subprocess.run([str(a.runtime/'runtime/python/python.exe'),'-I','-B','-S',str(repo/'app/report-center-batch.py')],input=(json.dumps(req)+'\n').encode(),capture_output=True,timeout=10,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
    response=json.loads(proc.stdout);assert response['status']=='error' and ('规则' in response['message']),response
result=dict(passed=True,fixtures=records,invalidContracts=len(invalid),policy=policy,scope='Actual C++ export, packaged Excel worker and Python entry, derived workbook then actual native importer; no UI/Office claim')
(a.output/'result.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8');print(json.dumps(dict(passed=True,fixtures=len(records),invalidContracts=len(invalid))))
