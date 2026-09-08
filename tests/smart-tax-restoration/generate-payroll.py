"""Recover complete annual and multi-person planners and original batch routine."""
import hashlib,importlib.util,json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).parent
spec=importlib.util.spec_from_file_location('g',HERE/'generate-dialogs.py');g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)
SOCIAL={'dMinSBJS':'socialMin','dMaxSBJS':'socialMax','dMinGJJJS':'fundMin','dMaxGJJJS':'fundMax','dYangLaoGRBL':'pensionRate','dYiLiaoGRBL':'medicalRate','dShiYeGRBL':'unemploymentRate','dGJJBL':'fundRate','dBCGJJBL':'extraFundRate'}
def main():
    g.FLAGS.update(checkBox_sbgjj_change='v["linked"]==2',checkBox_sb_change='v["linked"]==1')
    code=['// Generated from original active methods by generate-payroll.py.\n#include "historicalsmarttaxpayroll.h"\n#include "historicaltaxcalculations.h"\n#include "historicalsmarttaxsupport.h"\n#include <cmath>\nusing namespace HistoricalTaxCalculations;\nusing namespace HistoricalSmartTaxSupport;\n#pragma GCC optimize ("float-store")\nnamespace HistoricalSmartTaxPayroll {']
    declarations=[]
    for name,stem,methods in [('Annual','qgzchdlg',['on_pushButton_calc_clicked']),('People','qgzchdrdlg',['on_pushButton_calc_clicked','CalcDR'])]:
        content=[]
        raw=(g.SOURCE/(stem+'.cpp')).read_text(encoding='utf-8-sig')
        for method in methods:
            args=re.search(r'^void \w+::'+method+r'\(([^)]*)\)',raw,re.M).group(1)
            t=g.body(stem,method)
            t=re.sub(r'ui->tableWidget->item\(([^,]+), ([^)]+)\)->text\(\)',r'table[\1][\2]',t)
            t=re.sub(r'ui->tableWidget->item\(([^,]+), ([^)]+)\)->setText\(([^;]+)\);',r'table[\1][\2]=\3;',t)
            t=re.sub(r'QTableWidgetItem\* item = new QTableWidgetItem\(([^;]+)\);',r'QString itemValue=\1;',t)
            t=re.sub(r'item = new QTableWidgetItem\(([^;]+)\);',r'itemValue=\1;',t)
            t=re.sub(r'item->\w+\([^;]+;', '',t)
            t=re.sub(r'QFont font\([^;]+;','',t)
            t=re.sub(r'ui->tableWidget->setItem\(([^,]+), ([^,]+), item\);',r'table[\1][\2]=itemValue;',t)
            t=re.sub(r'ui->tableWidget->(?:clearContents|hide|setColumnWidth|setRowCount)\([^;]*;', '',t)
            t=re.sub(r'ui->(?:label_tip\d|pushButton_qysx)->hide\(\);','',t)
            t=re.sub(r'ui->label_tip\d->setText\(', 'm_strList.append(',t)
            t=re.sub(r'ui->lineEdit_(sb|gjj)->setText\(strValue\);',r'adjusted["\1"]=strValue.toDouble();',t)
            t=re.sub(r'm_pDlg\w+->\w+\([^;]+;', '',t)
            for member,key in SOCIAL.items():t=t.replace('m_sbgjjInfo.'+member,'v["'+key+'"]')
            t=g.adapt(t).replace('int(v["invoiceType"])+1','int(v["months"])')
            content.append('void '+method+'('+args+'){'+t+'}')
        body='\n'.join(content)
        assert 'ui->' not in body
        members=sorted(set(re.findall(r'\bm_\w+',body))-{'m_strList'})
        classcode='class '+name+'Worker{public:QMap<QString,double> v,adjusted;QList<QStringList> table;QStringList m_strList;QString error;'
        classcode+=''.join(('int' if m.startswith('m_n') else 'double')+' '+m+'=0;' for m in members)
        classcode+=body+'};';code.append(classcode)
        sig='void '+name+'(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QStringList& text,QMap<QString,double>& adjusted,QString& error)'
        declarations.append(sig+';')
        init=name+'Worker w;w.v=v;for(int r=0;r<'+('3' if name=='Annual' else '6')+';++r){QStringList row;for(int c=0;c<'+('6' if name=='Annual' else '10')+';++c)row<<QString();w.table<<row;}'
        if name=='People':
            init+='w.m_nUserCount=records.size();for(int i=0;i<records.size();++i){w.table[i][0]=QString::number(i+1);const char* keys[]={"social","fund","special"};for(int c=0;c<3;++c)w.table[i][c+1]=QString::number(records[i][keys[c]],\'f\',2);}'
        init+='w.on_pushButton_calc_clicked();'
        if name=='People':init+='if(w.error.isEmpty())w.CalcDR(w.m_dzsr,w.m_dallsb,w.m_dallgjj,w.m_dallkcx,w.m_nffyf,'+','.join('w.m_d'+k+str(i) for i in range(1,6) for k in ['sb','gjj','kcx'])+');'
        code.append(sig+'{'+init+'table=w.table;text=w.m_strList;adjusted=w.adjusted;error=w.error;}')
    sig='bool Batch(double dzsr,double dsb,double dgjj,double dckx,double& dygz,double& dnzj,double& dgs,double& dsfl,double& dshsr)'
    declarations.append(sig+';');code.append(sig+'{'+g.body('qgzplchdlg','CalcGZGS')+'}')
    code.append('}')
    (ROOT/'app/historicalsmarttaxpayroll.cpp').write_text('\n'.join(code)+'\n',encoding='utf8',newline='\n')
    (ROOT/'app/historicalsmarttaxpayroll.h').write_text('#pragma once\n#include <QMap>\n#include <QStringList>\nnamespace HistoricalSmartTaxPayroll {\n'+'\n'.join(declarations)+'\n}\n',encoding='utf8',newline='\n')
    hashes={s+'.cpp':hashlib.sha256((g.SOURCE/(s+'.cpp')).read_bytes()).hexdigest() for s in ['qgzchdlg','qgzchdrdlg','qgzplchdlg']}
    pin=HERE/'payroll-source-hashes.json'
    if pin.exists():assert json.loads(pin.read_text())==hashes
    pin.write_text(json.dumps(hashes,indent=2)+'\n')
    g.clean_generated("historicalsmarttaxpayroll.cpp","historicalsmarttaxpayroll.h")
    print('Generated original annual, multi-person and batch planners.')
if __name__=='__main__':main()
