"""Recover original multi-option flows. UI transport is separated from formulas."""
import hashlib
import importlib.util
import json
from pathlib import Path
import re

ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('recover',Path(__file__).with_name('generate-dialogs.py'))
g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)
SOURCE=g.SOURCE

def main():
    functions=[]; declarations=[]
    safe_spec=importlib.util.spec_from_file_location('safe',Path(__file__).with_name('safe-source-text.py'))
    safe=importlib.util.module_from_spec(safe_spec);safe_spec.loader.exec_module(safe)
    functions.append(safe.HELPER)
    funcs=g.function(ROOT/'func.cpp','GetYBNSR_ZZSSL')
    entity=g.body('qkgsdlg','on_pushButton_calc_clicked')
    industries=list(dict.fromkeys(re.findall(r'strHY\s*==\s*"([^"]+)"',funcs)+re.findall(r'strHY\s*!=\s*"([^"]+)"',entity)))
    functions.append('QStringList Industries(){return QString::fromUtf8("'+'|'.join(industries)+'").split(\'|\');}')
    declarations.append('QStringList Industries();')
    functions.append('static '+funcs)
    functions.append('static '+g.function(ROOT/'func.cpp','GetGTHSL_KCS'))
    g.NUM.update({'lineEdit_xse':'gross','lineEdit_cbfy':'cost'})
    g.FLAGS['checkBox_wl']='v["futureChange"]==1'
    def entity_adapt(t):
        t=t.replace('ui->pushButton_hy->text()', 'Industries().value(int(v["industry"]))')
        t=t.replace('ui->comboBox_gdcount->currentIndex()', 'int(v["founders"])-1')
        t=t.replace('CountCtrl::GetInstance()->AddCount();','')
        t=t.replace('m_pDlgReader->ShowInfo(vecContent, "");','for(const QString& part:vecContent)m_strList.append(part);')
        for name in ['CalcXGMZZS','CalcYBRZZS']:
            t=re.sub(r'\b'+name+r'\(',name+'(v, ',t)
        return g.adapt(t)
    for name in ['CalcXGMZZS','CalcYBRZZS']:
        functions.append('static double '+name+'(const QMap<QString,double>& v,QString strJYZT, vector<QString>& vecImg){\n'+entity_adapt(g.body('qkgsdlg',name))+'\n}')
    enum='enum ENUM_KGS_LX {ekgs_nojyzt=0,ekgs_hdgth,ekgs_czgth,ekgs_grdz,ekgs_hhqy,ekgs_xgm,ekgs_ybr,ekgs_1ryx};'
    functions.insert(0,enum)
    sig='void BusinessEntity(const QMap<QString,double>& v,QStringList& m_strList,QString& error)'
    declarations.append(sig+';')
    names={'HDGTH':'hdgth','CZGTH':'czgth','GRDZQY':'grdzqy','HHQY':'hhqy','1RYXGS':'1ryxgs','XGMYXGS':'xgmyxgs','YBRYXGS':'ybryxgs'}
    prelude='\n'.join('QString m_str'+key+'="<img>'+value+'";' for key,value in names.items())
    functions.append(sig+'{\n'+prelude+'\n'+entity_adapt(entity)+'\n}')
    # Keep all original table-cell calculations, including negative VAT and loss displays.
    g.NUM['lineEdit_price']='salePrice'
    def quote_adapt(t):
        t=re.sub(r'ui->tableWidget_(?:no)?price->item\(([^,]+), ([^)]+)\)->text\(\)',r'table[\1][\2]',t)
        t=re.sub(r'ui->tableWidget_(?:no)?price->item\(([^,]+), ([^)]+)\)->setText\(([^;]+)\);',r'table[\1][\2]=\3;',t)
        t=re.sub(r'ui->tableWidget_(?:no)?price->item\([^;]+?\)->setBackgroundColor\(Qt::darkGreen\);','bestColumn='+('nMaxColumn' if 'nMaxColumn' in t else 'nMinColumn')+';',t)
        t=re.sub(r'ui->tableWidget_(?:no)?price->item\([^;]+?\)->setBackground\(color\);',';',t)
        t=re.sub(r'ui->tableWidget_(?:no)?price->columnCount\(\)','9',t)
        t=t.replace('ui->tableWidget_price->rowCount()','8')
        t=re.sub(r'QColor color\([^;]+;','',t)
        for n in ['UpdateNoPriceItem','UpdatePriceItem']: t=t.replace(n+'(',n+'(v, table, ')
        return g.adapt(t)
    for name,args in [('UpdateNoPriceItem','int nColumn'),('UpdatePriceItem','int nColumn,double dSale,double dSalezzs,double dSalefjs')]:
        functions.append('static double '+name+'(const QMap<QString,double>& v,QList<QStringList>& table,'+args+'){\n'+quote_adapt(g.body('qcgbjdlg',name))+'\n}')
    for name in ['UpdateNoPrice','UpdatePrice']:
        functions.append('static void '+name+'(const QMap<QString,double>& v,QList<QStringList>& table,int& bestColumn){\n'+quote_adapt(g.body('qcgbjdlg',name))+'\n}')
    sig='void Procurement(const QMap<QString,double>& v,QList<QStringList>& table,int& bestColumn)'
    declarations.append(sig+';')
    functions.append(sig+'''{
        for(int row=0;row<8;++row){QStringList cells;for(int col=0;col<9;++col)cells<<QString();table<<cells;}
        for(int col=2;col<9;++col){double quote=v.value("quote"+QString::number(col));if(quote>0)table[0][col]=QString::number(quote,'f',2);}
        if(v["withSale"]==1)UpdatePrice(v,table,bestColumn);else UpdateNoPrice(v,table,bestColumn);
    }''')
    g.NUM.update({'lineEdit_wfplr':'retainedProfit','lineEdit_jzbl':'reductionRate'})
    g.FLAGS.update({'radioButton_dbl':'v["reductionMode"]==0','radioButton_bdbl':'v["reductionMode"]==1'})
    def reduction_adapt(t):
        t=safe.replace(t)
        t=t.replace('ui->lineEdit_wfplr->text().isEmpty()','false')
        t=t.replace('ui->lineEdit_wfplr->text()', 'GetCutZeroDouble(v["retainedProfit"])')
        t=t.replace('CountCtrl::GetInstance()->AddCount();','')
        t=t.replace('ui->pushButton_export->show();','').replace('ui->tableWidget->resizeRowsToContents();','')
        t=re.sub(r'ui->tableWidget->item\(([^,]+), ([^)]+)\)->text\(\)',r'table[\1][\2]',t)
        t=re.sub(r'ui->tableWidget->item\(([^,]+), ([^)]+)\)->setText\(([^;]+)\);',r'table[\1][\2]=\3;',t)
        t=re.sub(r'QMessageBox::information\(this, "提示", strTemp, QObject::tr\("确定"\)\);','error=strTemp;',t)
        return g.adapt(t)
    functions.append('static void ReductionRatios(QList<QStringList>& table,int m_nUserCount){\n'+reduction_adapt(g.body('qjzdlg','CalcTZBL'))+'\n}')
    functions.append('static void ReductionAmounts(const QMap<QString,double>& v,QList<QStringList>& table,int m_nUserCount){\n'+reduction_adapt(g.body('qjzdlg','CalcJZJE'))+'\n}')
    functions.append('static void ReductionCalculate(const QMap<QString,double>& v,QList<QStringList>& table,int m_nUserCount,QString& error){\n'+reduction_adapt(g.body('qjzdlg','on_pushButton_calc_clicked'))+'\n}')
    sig='void CapitalReduction(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QString& error)'
    declarations.append(sig+';')
    functions.append(sig+'''{
        for(int row=0;row<=records.size();++row){QStringList cells;for(int col=0;col<10;++col)cells<<QString();table<<cells;}
        for(int i=0;i<records.size();++i){
            const auto& record=records[i];
            table[i][1]=record["ownerType"]==0?QString::fromUtf8("个人"):QString::fromUtf8("公司");
            table[i][2]=QString::fromUtf8("股东 %1").arg(i+1);
            table[i][3]=QString::number(record["investment"],'f',2);table[i][5]=QString::number(record["paid"],'f',2);
            table[i][7]=QString::number(v["reductionMode"]==0?record["investment"]*v["reductionRate"]/100:record["reduction"],'f',2);
            table[i][8]=QString::number(record["received"],'f',2);
        }
        if(v["reductionMode"]==0)ReductionAmounts(v,table,records.size());
        ReductionRatios(table,records.size());ReductionCalculate(v,table,records.size(),error);
    }''')
    prefix='// Generated from original complete active flows. See tests/smart-tax-restoration/generate-flows.py.\n#include "historicalsmarttaxflows.h"\n#include "historicaltaxcalculations.h"\n#include "historicalsmarttaxsupport.h"\n#include <vector>\n#include <set>\n#include <cmath>\n#if defined(__GNUC__)\n#pragma GCC optimize ("float-store")\n#endif\nnamespace HistoricalSmartTaxFlows {\nusing namespace HistoricalTaxCalculations;\nusing namespace HistoricalSmartTaxSupport;\nusing namespace std;\nstatic const double g_dFJS_YHBL=0.5;\n'
    (ROOT/'app/historicalsmarttaxflows.cpp').write_text(prefix+'\n'.join(functions)+'\n}\n',encoding='utf8',newline='\n')
    (ROOT/'app/historicalsmarttaxflows.h').write_text('#pragma once\n#include <QMap>\n#include <QStringList>\nnamespace HistoricalSmartTaxFlows {\n'+'\n'.join(declarations)+'\n}\n',encoding='utf8',newline='\n')
    assets=ROOT/'app/assets/smart-tax';assets.mkdir(parents=True,exist_ok=True)
    items=[]
    for name in names.values():
        source=Path('C:/Users/Public/syycszj/seps')/name
        target=assets/(name+'.png')
        target.write_bytes(source.read_bytes())
        items.append('<file alias="'+name+'">assets/smart-tax/'+name+'.png</file>')
    (ROOT/'app/smarttaxrestoration.qrc').write_text('<RCC><qresource prefix="/smart-tax">'+''.join(items)+'</qresource></RCC>\n',encoding='utf8',newline='\n')
    hashes={name:hashlib.sha256((SOURCE/name).read_bytes()).hexdigest() for name in ['qkgsdlg.cpp','qcgbjdlg.cpp','qjzdlg.cpp']}
    hashes['../../../func.cpp']=hashlib.sha256((ROOT/'func.cpp').read_bytes()).hexdigest()
    pinned=Path(__file__).with_name('flow-source-hashes.json')
    if pinned.exists(): assert all(hashes.get(k)==v for k,v in json.loads(pinned.read_text()).items())
    pinned.write_text(json.dumps(hashes,indent=2)+'\n')
    g.clean_generated("historicalsmarttaxflows.cpp","historicalsmarttaxflows.h")
    print('Recovered business selection with',len(industries),'original industry labels and 7 source images.')

if __name__=='__main__': main()
