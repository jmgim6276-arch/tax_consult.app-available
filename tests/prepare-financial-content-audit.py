"""Prepare test-only controlled copies and complete synthetic workbooks.

The private archive is hash-pinned. No production file is modified. Requires
development-only openpyxl; generated private source stays outside Git.
"""
import argparse
import hashlib
import json
import re
import zipfile
from pathlib import Path

import openpyxl

ROOT = Path(__file__).resolve().parents[1]
PINNED = {'cwtjdccw.cpp':'f1319d4b22f34ffc099c0da34178c3957ed369988ad1e8d3948a3c8e98670f78',
          'cwtjdccw.h':'daa0a0b9ff445885ad31877009e622e693c3a2eaa7a5b9dd3a3872dfddf01097'}


def controlled(text, cls, replacement):
    pattern = r'int '+re.escape(cls)+r'::GetRandomInt\(int nMax\)\s*\{.*?\n\}'
    text, count = re.subn(pattern, lambda _: replacement, text, flags=re.S)
    assert count == 1, cls+' random entry changed; review instrumentation'
    return text


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--archive',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    args=parser.parse_args()
    out=args.output.resolve()
    # Never write the private generated source into a tracked source folder.
    assert (out != ROOT and ROOT not in out.parents) or (ROOT/'build') in out.parents
    out.mkdir(parents=True,exist_ok=True)
    with zipfile.ZipFile(args.archive) as archive:
        originals={name:archive.read(name) for name in PINNED}
    assert all(hashlib.sha256(originals[n]).hexdigest()==h for n,h in PINNED.items())
    source_hashes={}
    for name in ['cwtjbase.cpp','cwtjms.cpp','cwtjzb.cpp','app/historicalfinancialsource.cpp']:
        raw=(ROOT/name).read_bytes()
        source_hashes[name]=hashlib.sha256(raw).hexdigest()
        text=raw.decode('utf-8-sig')
        if name=='cwtjbase.cpp':
            text=controlled(text,'CWTJ_Base',
                'static std::mt19937 auditRandom(1);\nstatic unsigned auditSeed=1;\n'
                'unsigned OracleSeed() { return auditSeed; }\n'
                'int OracleInt(int n) { return std::uniform_int_distribution<int>(0,n)(auditRandom); }\n'
                'void ResetOracleRandom(unsigned seed) { auditSeed=seed; auditRandom.seed(seed); }\n'
                'int CWTJ_Base::GetRandomInt(int nMax) { return OracleInt(nMax); }')
        elif name in ['cwtjms.cpp','cwtjzb.cpp']:
            cls='CWTJ_MS' if name=='cwtjms.cpp' else 'CWTJ_ZB'
            text='int OracleInt(int);\n'+controlled(text,cls,'int '+cls+'::GetRandomInt(int nMax) { return OracleInt(nMax); }')
        else:
            text=control_shuffle(text)
        target='controlled-native.cpp' if name.startswith('app/') else 'controlled-'+name
        (out/target).write_text(text,encoding='utf-8')
    old=originals['cwtjdccw.cpp'].decode('utf-8-sig')
    assert old.count('#include "func.h"')==1
    old=old.replace('#include "func.h"','#include "analysishelpers.h"\nusing LegacyAnalysisHelpers::CutDoubleStringTailZero;')
    (out/'controlled-archived.cpp').write_text(control_shuffle(old),encoding='utf-8')
    (out/'cwtjdccw.h').write_bytes(originals['cwtjdccw.h'])
    write_fixtures(out)
    (out/'provenance.json').write_text(json.dumps({'archived_sources':PINNED,'active_sources':source_hashes,
        'instrumentation':['shared seeded random entry in Base/MS/ZB','two time-seeded shuffles per renderer','archived func.h replaced by narrow analysishelpers.h'],
        'production_modified':False},indent=2),encoding='utf-8')
    print('Prepared four synthetic workbooks and five controlled test sources; production files unchanged.')


def control_shuffle(text):
    clock='std::chrono::system_clock::now().time_since_epoch().count()'
    assert text.count(clock)==2, 'Shuffle sites changed; review instrumentation'
    return 'unsigned OracleSeed();\n'+text.replace(clock,'OracleSeed()')


def write_fixtures(out):
    assets=[('货币资金',300000,400000),('应收账款',200000,250000),('预付账款',50000,50000),
            ('存货',450000,500000),('流动资产合计',1000000,1200000),('固定资产',600000,600000),
            ('无形资产',150000,150000),('长期待摊费用',50000,50000),('非流动资产合计',800000,800000),('资产合计',1800000,2000000)]
    liabilities=[('短期借款',200000,200000),('应付账款',200000,250000),('应交税费',50000,50000),
                 ('其他应付款',50000,100000),('流动负债合计',500000,600000),('长期借款',200000,200000),
                 ('非流动负债合计',200000,200000),('负债合计',700000,800000),('实收资本',1000000,1000000),
                 ('未分配利润',100000,200000),('所有者权益合计',1100000,1200000),('负债和所有者权益合计',1800000,2000000)]
    labels=['一、营业收入','减：营业成本','税金及附加','销售费用','管理费用','研发费用','财务费用',
            '二、营业利润','加：营业外收入','减：营业外支出','三、利润总额','减：所得税费用','四、净利润']
    annual=[1200000,840000,20000,60000,50000,60000,20000,150000,0,0,150000,30000,120000]
    annual_previous=[1000000,700000,15000,60000,50000,50000,25000,100000,0,0,100000,20000,80000]
    quarterly=[30,21,.5,4,3,2,1,-1.5,0,0,-1.5,0,-1.5]
    quarterly_previous=[25,17,.4,2,2,1,.6,2,0,0,2,.5,1.5]
    manifest=[]
    for name,balance_unit,income_unit,annual_case in [('A','元','元',True),('B','万元','万元',False),('B-yuan','元','元',False),('B-mixed','元','万元',False)]:
        workbook=openpyxl.Workbook()
        balance=workbook.active
        balance.title='资产负债表'
        income=workbook.create_sheet('利润表')
        period='2025年1月1日至2025年12月31日' if annual_case else '2026年4月1日至2026年6月30日'
        for sheet,unit,last in [(balance,balance_unit,8),(income,income_unit,4)]:
            sheet.cell(1,1,sheet.title)
            sheet.cell(2,1,'编制单位：合成财务核对样例')
            sheet.cell(2,3,period)
            sheet.cell(2,last,'单位：'+unit)
        balance.append(['资产','行次','期末余额','年初余额','负债和所有者权益','行次','期末余额','年初余额'])
        left=[('流动资产：',None,None)]+assets[:5]+[('非流动资产：',None,None)]+assets[5:]
        right=[('流动负债：',None,None)]+liabilities[:5]+[('非流动负债：',None,None)]+liabilities[5:8]+[('所有者权益：',None,None)]+liabilities[8:]
        factor=10000 if balance_unit=='万元' else 1
        for rows,offset in [(left,0),(right,4)]:
            for i,(label,opening,closing) in enumerate(rows,4):
                balance.cell(i,offset+1,label)
                balance.cell(i,offset+2,i-3)
                if opening is not None:
                    balance.cell(i,offset+3,closing/factor)
                    balance.cell(i,offset+4,opening/factor)
        income.append(['项目','行次','本年累计金额' if annual_case else '本期金额','上年金额' if annual_case else '上年同期金额'])
        values=annual if annual_case else [v*(10000 if income_unit=='元' else 1) for v in quarterly]
        previous=annual_previous if annual_case else [v*(10000 if income_unit=='元' else 1) for v in quarterly_previous]
        for index,(label,value,prev) in enumerate(zip(labels,values,previous),1):
            income.append([label,index,value,prev])
        assert abs(values[0]-sum(values[1:7])-values[7])<.00001
        assert abs(values[7]+values[8]-values[9]-values[10])<.00001
        assert abs(values[10]-values[11]-values[12])<.00001
        workbook.save(out/(name+'.xlsx'))
        manifest.append(dict(case=name,period=period,balance_unit=balance_unit,income_unit=income_unit,
                             balance_assets=assets,balance_liabilities_equity=liabilities,
                             income=[dict(label=l,current=v,previous=p) for l,v,p in zip(labels,values,previous)],
                             omitted_income_fields=['城市维护建设税','业务招待费','利息费用','利息收入','投资收益',
                                '其他收益','净敞口套期收益','公允价值变动收益','信用减值损失','资产减值损失','资产处置收益'],
                             missing_policy='Listed omitted fields are absent, not asserted zero; current parser defaults them to zero. No cash-flow statement supplied.',
                             note='Stock balances are specified independently; retained earnings movement does not claim a cash-flow or dividend reconciliation.'))
    (out/'fixtures.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')


if __name__=='__main__':
    main()
