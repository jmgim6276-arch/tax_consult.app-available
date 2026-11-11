"""Freeze actual native importer outputs before/after shared policy extraction."""
import argparse,hashlib,json,os,subprocess
from pathlib import Path
from openpyxl import Workbook

p=argparse.ArgumentParser();p.add_argument('--probe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--compare',type=Path);p.add_argument('--export-policy',action='store_true');a=p.parse_args()
a.output.mkdir(parents=True,exist_ok=False)
base=['发票号码','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额']
cases={}
def sheet(book,name,number='000001',headers=None,row=1):
    s=book.create_sheet(name);headers=headers or base
    for _ in range(row-1):s.append([])
    s.append(headers)
    values={'发票号码':number,'开票日期':'2026-09-01','金额':100,'购方识别号':'own','购方名称':'示例企业','销方识别号':'other','销方名称':'示例供应商','税额':6,'发票日期':'2026-09-01','不含税金额':100,'购买方名称':'示例企业','购买方纳税人识别号':'own'}
    s.append([values.get(v,number if '发票号码' in v else 9) for v in headers]);return s
def case(name,create,expected):
    b=Workbook();b.remove(b.active);create(b);path=a.output/(name+'.xlsx');b.save(path)
    result=subprocess.run([str(a.probe.resolve()),str(path.resolve())],capture_output=True,check=True,timeout=30,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
    data=json.loads(result.stdout);assert data['ok']==bool(expected),(name,data)
    if expected:assert data['ids']==[expected],(name,data)
    cases[name]=data
case('more_fields',lambda b:(sheet(b,'基础'),sheet(b,'完整','000002',base+['数量','单价'])),'000002')
case('summary_bonus',lambda b:(sheet(b,'明细','000001',base+['数量','单价']),sheet(b,'信息汇总表','000002')),'000002')
case('first_tie',lambda b:(sheet(b,'先表'),sheet(b,'后表','000002')),'000001')
case('duplicate_alias_not_extra',lambda b:(sheet(b,'先表'),sheet(b,'后表','000002',base+['发票日期','购买方名称','自定义字段'])),'000001')
case('row30',lambda b:(sheet(b,'越界表','000001',row=31),sheet(b,'边界表','000002',row=30)),'000002')
case('row31_rejected',lambda b:sheet(b,'越界表',row=31),None)
case('minimum7',lambda b:sheet(b,'明细',headers=base[:-1]),None)
case('summary7_plus3',lambda b:sheet(b,'信息汇总表',headers=base[:-1]),'000001')
case('required_amount',lambda b:(sheet(b,'信息汇总表',headers=base[:2]+base[3:]+['数量','单价']),sheet(b,'有效表','000002')),'000002')
case('aliases',lambda b:sheet(b,'明细',headers=['发票号码','发票日期','不含税金额','购买方纳税人识别号','购买方名称','销方识别号','销方名称','税额']),'000001')
case('normalize',lambda b:sheet(b,'明细',headers=[' （发票号码）： ','开票日期','金额','购方识别号','购方名称','销方识别号','销方名称','税额']),'000001')
if a.compare:
    old=json.loads(a.compare.read_text(encoding='utf-8'));assert cases==old['cases'],'Native selected/parsed records changed'
result={'passed':True,'cases':cases,'probeSha256':hashlib.sha256(a.probe.read_bytes()).hexdigest(),'scope':'Actual native invoice importer and packaged Excel worker; ordered record hashes, header selection, boundaries'}
if a.export_policy:
    policy=subprocess.check_output([str(a.probe.resolve()),'--policy']);result['policy']=json.loads(policy);(a.output/'policy.json').write_bytes(policy)
(a.output/'result.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8');print(json.dumps({'passed':True,'cases':len(cases),'compared':bool(a.compare)}))
