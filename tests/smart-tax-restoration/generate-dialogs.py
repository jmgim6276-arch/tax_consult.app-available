"""Recover complete active calculation narratives, not prefixes of methods.

The private archive is development input only. Formula/string statements stay
intact; only UI reads, output sinks and timing are adapted. #if 0 stays excluded.
"""
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT/'build/tax-calculation-inspection-20260908/source'

def clean_generated(*names):
    for name in names:
        target=ROOT/'app'/name
        target.write_bytes(('\n'.join(line.rstrip() for line in target.read_text(encoding='utf8').splitlines())+'\n').encode('utf8'))

def active(text):
    stack = [True]
    result = []
    for line in text.splitlines():
        directive = re.match(r'\s*#\s*(if|else|endif)\b(.*)', line)
        if directive:
            kind, tail = directive.groups()
            if kind == 'if':
                value = tail.strip().split()[0]
                assert value in ('0', '1'), line
                stack.append(stack[-1] and value == '1')
            elif kind == 'else':
                stack[-1] = stack[-2] and not stack[-1]
            else:
                stack.pop()
            result.append('')
        else:
            result.append(line if stack[-1] else '')
    assert len(stack) == 1
    return '\n'.join(result)

def body(stem, method):
    text = (SOURCE/(stem+'.cpp')).read_text(encoding='utf-8-sig')
    match = re.search(r'^\w+ '+r'\w+::'+method+r'\([^)]*\)[^\n]*\n\{', text, re.M)
    assert match, (stem, method)
    # Every selected original method is followed by a class method definition.
    end = re.search(r'^\w+ \w+::\w+\(', text[match.end():], re.M)
    section = text[match.end():match.end()+end.start()] if end else text[match.end():]
    return active(section[:section.rfind('}')])

NUM = {
 'lineEdit_sr':'gross','lineEdit_jz':'capitalValue',
 'lineEdit_kphsje':'gross','lineEdit_sfl':'burden','lineEdit_gyssd':'supplierUplift',
 'lineEdit_jkje':'principal','lineEdit_lxzq':'months','lineEdit_nll_gr':'annualRate',
 'lineEdit_nll_qy':'annualRate','lineEdit_rjje':'unpaidCapital',
 'lineEdit_yzj':'rent','lineEdit_yzjzq':'months','lineEdit_ygz':'salary',
 'lineEdit_sb':'social','lineEdit_gjj':'fund','lineEdit_zxfjkc':'special',
 'lineEdit_dcds':'net', 'lineEdit_jysdsrords':'gross', 'lineEdit_lrlorbqcb':'costOrProfitRate', 'lineEdit_qqgs':'prepaid',
 'spinBox_year':'birthYear','spinBox_month':'birthMonth','spinBox_cbnx':'insuredYears','lineEdit_ylgr':'contributionBase',
 'lineEdit_mcjg':'salePrice','lineEdit_yj':'originalPrice','lineEdit_qs':'deedTax','lineEdit_hdsl':'assessedRate',
 'lineEdit_zxygz':'raise','lineEdit_nzj':'bonus','lineEdit_zxfjck':'special','lineEdit_avegz':'averageSalary','lineEdit_gz':'lastSalary',
 'lineEdit_zsr':'gross','lineEdit_zdy':'minimumSalary','lineEdit_msed':'exemptAmount','lineEdit_cbfy':'cost',
 'lineEdit_lwbc':'gross',
}
for month in range(1,13): NUM['lineEdit_'+str(month)]='month'+str(month)
FLAGS = {
 'radioButton_fh':'v["mode"]==0','radioButton_zr':'v["mode"]==1',
 'radioButton_gr':'v["investor"]==0','radioButton_yxgs':'v["investor"]==1',
 'radioButton_grdz':'v["investor"]==2','radioButton_hhqy':'v["investor"]==3',
 'radioButton_yxgs_btz':'v["target"]==0','radioButton_hhqy_btz':'v["target"]==1','radioButton_grdz_btz':'v["target"]==2',
 'radioButton_ybqy':'v["incomeRate"]==25','radioButton_gxqy':'v["incomeRate"]==15','radioButton_xwqy':'v["incomeRate"]==5',
 'radioButton_ybnsr':'v["general"]==1','radioButton_xgmnsr':'v["general"]==0',
 'radioButton_rj':'v["capitalPaid"]==0','radioButton_slx':'v["chargeInterest"]==1',
 'checkBox_qxy':'v["agreement"]==1','checkBox_yg':'v["employee"]==1',
 'radioButton_hdlr':'v["assessed"]==1',
 'radioButton_ntz':'v["retirementType"]==0','radioButton_ngb':'v["retirementType"]==1','radioButton_ngr':'v["retirementType"]==2',
 'radioButton_ptzz':'v["propertyType"]==0','radioButton_fptzz':'v["propertyType"]==1','checkBox_wyzf':'v["onlyHome"]==1',
 'radioButton_zdcz':'v["departure"]==0','radioButton_bdcz':'v["departure"]==1','radioButton_dwtc':'v["departure"]==2',
 'radioButton_ygtc':'v["departure"]==3','radioButton_gcxct':'v["departure"]==4','radioButton_fgcxct':'v["departure"]==5','radioButton_jjxcy':'v["departure"]==6',
 'radioButton_sbgjj':'v["salaryFloor"]==0','radioButton_zdgz':'v["salaryFloor"]==1','radioButton_zdy':'v["salaryFloor"]==2','checkBox_dwewcdsbgjj':'v["extraSocial"]==1',
 'radioButton_onlylwbc':'v["employed"]==0',
}
KINDS=['hbcz','zqcz','fz','cz','cf','scsb','ycl','ccp','sb','zl','rjzzq','txjyq','fzljs','jcdlbtsj','zwxpzq','swyyxpz']
for i, key in enumerate(KINDS): FLAGS['radioButton_'+key]='v["capitalKind"]=='+str(i)

def function(source, name):
    raw=source.read_text(encoding='utf-8-sig')
    start=re.search(r'^\w+ '+name+r'\([^\n]*\)[^\n]*\n\{',raw,re.M)
    assert start,name
    # Locate braces outside comments and string literals.
    tail=raw[start.end():]
    masked=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"',lambda m:' '*len(m.group()),tail,flags=re.S)
    depth=1
    for i,ch in enumerate(masked):
        depth+= (ch=='{')-(ch=='}')
        if depth==0: return raw[start.start():start.end()]+tail[:i+1]
    raise ValueError(name)

def hosted(text):
    text=text.replace('QDateTime::currentDateTime()', 'QDateTime(DateValue(v["asOfDate"]))')
    text=text.replace('QDate::currentDate()', 'DateValue(v["asOfDate"])')
    for part in ['Year','Month','Day']:
        text=text.replace('NetCache::GetInstance()->Get'+part+'()', 'DateValue(v["asOfDate"]).'+part.lower()+'()')
    # External datasets become explicit request parameters, with the original computation unchanged.
    text=re.sub(r'    QString strIniPath =[^\n]+\n    QSettings\* config[^\n]+\n    int nyljdq[^\n]+\n    config->deleteLater\(\);', '', text)
    text=text.replace('NetCache::GetInstance()->GetYLJ_JFJS(nyljdq)', 'v["localBase"]')
    text=re.sub(r'        double dspgz = 0\.0;\s*map<int, ZDGZ_INFO> mapZDGZInfo;.*?\n        if \(dspgz == 0\.0\)', '        double dspgz = v["localAverage"];\n        if (dspgz == 0.0)',text,flags=re.S)
    return text

def adapt(text):
    text = re.sub(r'QMessageBox::(?:critical|information)\(this,\s*"提示",\s*((?:"(?:\\.|[^"\\])*"\s*)+),\s*QObject::tr\("确定"\)\);', r'error = QString::fromUtf8(\1);', text)
    for widget,key in NUM.items():
        text=text.replace('ui->'+widget+'->text().toDouble()', 'v["'+key+'"]')
        text=text.replace('ui->'+widget+'->text().toInt()', 'int(v["'+key+'"])')
    for widget,expr in FLAGS.items():
        text=text.replace('ui->'+widget+'->isChecked()', '('+expr+')')
    text=text.replace('ui->comboBox_dq->currentIndex()', 'int(v["region"])')
    text=text.replace('ui->comboBox_fwyj->currentIndex()', 'int(v["priceProof"])')
    text=text.replace('ui->comboBox_lwbcfffs->currentIndex()', 'int(v["laborPayment"])')
    text=text.replace('ui->comboBox_sbgjjms->currentIndex()', 'int(v["socialMode"])')
    text=text.replace('ui->comboBox->currentIndex()', 'int(v["invoiceType"])')
    text=text.replace('ui->pushButton_dq->text()', 'QString::fromUtf8("所填地区")')
    text=text.replace('ui->dateEdit->dateTime()', 'QDateTime(DateValue(v["purchaseDate"]))')
    text=text.replace('ui->dateEdit_rzrq->date()', 'DateValue(v["employmentDate"])')
    text=text.replace('ui->lineEdit_zdy->text().isEmpty()', 'false')
    text=text.replace('ui->lineEdit_hdsl->text().isEmpty()', 'false').replace('ui->lineEdit_hdsl->setText("1.5");',';')
    # The explanatory result label is part of the restored output too.
    text=re.sub(r'ui->label_(?:14|6)->setText\(', 'm_strList.append(',text)
    text=re.sub(r'ui->plainTextEdit\w*->(?:clear|moveCursor|setFixedHeight)\([^;]*\);', '', text)
    # Legacy immediate text output is retained alongside animated paragraphs.
    text=re.sub(r'ui->plainTextEdit\w*->(?:appendPlainText|appendHtml)\(', 'm_strList.append(', text)
    text=re.sub(r'\bm_strList\w*\b', 'm_strList', text)
    text=re.sub(r'm_n(?:Time|Line)Index\w*\s*=\s*[^;]+;', '', text)
    text=re.sub(r'm_pTimer\w*->(?:start|stop|setInterval)\([^;]*\);', '', text)
    text=text.replace('NetCache::GetInstance()->GetLPR_Year()', '(v["lpr"]>0 ? QString::number(v["lpr"]) : QString())')
    # Numeric context passed to the old contract dialog is captured in the new request instead.
    text=re.sub(r'^\s*m_str(?:GRNll|GSNll|JE|PayMonth|AddSD|OldJG)\s*=[^;]+;', '', text, flags=re.M)
    checked=re.sub(r'/\*.*?\*/|//[^\n]*','',text,flags=re.S)
    assert 'ui->' not in checked, [l for l in checked.splitlines() if 'ui->' in l]
    assert 'QMessageBox' not in text
    return text

def generate():
    specs=[('Equity','qgqdlg','on_pushButton_calc_clicked'),
           ('InvoiceUplift','qkpjddlg','Calc'),
           ('PersonalLoan','qjklxdlg','on_pushButton_calc_gr_clicked'),
           ('CorporateLoan','qjklxdlg','on_pushButton_calc_qy_clicked'),
           ('VehicleRental','qzcdlg','on_pushButton_calc_clicked'),
           ('LaborNet','qlwbcdlg','on_pushButton_dcsqje_clicked'),
           ('PersonalBusinessGross','qlwbcdlg','JYSDSS'),
           ('PersonalBusinessActualNet','qlwbcdlg','JYSDJSDS'),
           ('PersonalBusinessAssessedNet','qlwbcdlg','JYSDHDDS'),
           ('Retirement','qyljdlg','on_pushButton_calc_txnl_clicked'),
           ('Pension','qyljdlg','on_pushButton_calc_ylj_clicked'),
           ('PropertySale','qmfdlg','on_pushButton_calc_clicked'),
           ('SalaryRaise','qzxchdlg','on_pushButton_calc_clicked'),
           ('Severance','qlzbcjdlg','on_pushButton_calc_clicked'),
           ('BonusPlanning','qnzjchdlg','on_pushButton_calc_clicked'),
           ('MultiSourceIncome','qgzchmultidlg','on_pushButton_calc_clicked'),
           ('FormsSalary','qgsdbcsdlg','CalcGZ'),('FormsLabor','qgsdbcsdlg','CalcLWBC'),
           ('FormsFixed','qgsdbcsdlg','CalcHDGTH'),('FormsBooks','qgsdbcsdlg','CalcCZGTH'),
           ('InternetSettlement','qlwbchlwdlg','on_pushButton_hsqj_clicked')]
    chunks=['// Generated from complete active original methods by tests/smart-tax-restoration/generate-dialogs.py.\n'
            '#include "historicalsmarttaxdialogs.h"\n#include "historicaltaxcalculations.h"\n'
            '#include "historicalsmarttaxsupport.h"\n#include <QtGlobal>\n#include <cmath>\n#include <QDateTime>\n#include <map>\n#include <vector>\n'
            '#if defined(__GNUC__)\n#pragma GCC optimize ("float-store")\n#endif\n'
            'namespace HistoricalSmartTaxDialogs {\nusing namespace HistoricalTaxCalculations;\n'
            'using namespace HistoricalSmartTaxSupport;\nusing namespace std;\nstatic const double g_dFJS_YHBL=0.5,g_dGTH_YHBL=0.5;\n'
            'static QDate DateValue(double value){int n=int(value);return QDate(n/10000,n/100%100,n%100);}\n']
    for method in ['GetMonthBetween','GetNBetween','GetXYearBefore']:
        chunks.append('static '+function(ROOT/'func.cpp',method)+'\n')
    chunks.append('static '+function(SOURCE/'qlwbcdlg.cpp','GetZZSAndFJS')+'\n')
    chunks.append('static void CalcYJ(const QMap<QString,double>& v,double dValue,double& dLastBhsje,double& dLastGS,int& nlxCount,double& dzzs,double& dcswhjss,double& djyffj,double& ddfjyffj,double& dgs,double& dds,double& dYnssde){'+adapt(body('qlwbchlwdlg','CalcYJ'))+'}\n')
    declarations=[]
    for name,stem,method in specs:
        signature='void '+name+'(const QMap<QString,double>& v, QStringList& m_strList, QString& error)'
        declarations.append(signature+';')
        prelude={'InvoiceUplift':'QString m_strAddSD;\n','VehicleRental':'double m_drealyzj=0; int m_nMonthPay=0;\n'}.get(name,'')
        if name=='Pension': prelude='map<int,int> m_mapJFYS;\n'+body('qyljdlg','InitJFYS')+'\n'
        if name in ['BonusPlanning','MultiSourceIncome']:prelude='double m_dZDGZ=v["minimumSalary"],m_dlwbc=0;\n'
        adapted=adapt(hosted(body(stem,method)))
        if name=='SalaryRaise': adapted=adapted.replace('int(v["invoiceType"]) + 2','int(v["raiseMonth"])')
        if name=='BonusPlanning':adapted=adapted.replace('int(v["invoiceType"]) + 1','int(v["months"])')
        if name=='InternetSettlement':adapted=adapted.replace('v["lastSalary"]','v["salaryAnnual"]').replace('CalcYJ(', 'CalcYJ(v,')
        chunks.append('// '+stem+'.cpp::'+method+'\n'+signature+'\n{\n'+prelude+adapted+'\n}\n')
    for method in ['HBCZ','ZQCZ','FZ','CF','CZ','SBCZ','WXZCCZ']:
        raw=(SOURCE/'qczdlg.cpp').read_text(encoding='utf-8-sig')
        args=re.search(r'void QCZDlg::'+method+r'\(([^)]*)\)',raw).group(1)
        sig='static void '+method+'(const QMap<QString,double>& v, QStringList& m_strList'+(', '+args if args else '')+')'
        chunks.append(sig+'\n{\n'+adapt(body('qczdlg',method))+'\n}\n')
    capital=adapt(body('qczdlg','on_pushButton_calc_clicked'))
    for method in ['HBCZ','ZQCZ','FZ','CF','CZ','SBCZ','WXZCCZ']:
        capital=re.sub(r'\b'+method+r'\(', method+'(v, m_strList, ',capital).replace('m_strList, )','m_strList)')
    sig='void Capital(const QMap<QString,double>& v, QStringList& m_strList, QString& error)'
    declarations.append(sig+';'); chunks.append(sig+'\n{\n'+capital+'\n}\n')
    chunks.append('}\n')
    (ROOT/'app/historicalsmarttaxdialogs.cpp').write_text('\n'.join(chunks),encoding='utf-8',newline='\n')
    (ROOT/'app/historicalsmarttaxdialogs.h').write_text('#pragma once\n#include <QMap>\n#include <QStringList>\nnamespace HistoricalSmartTaxDialogs {\n'+'\n'.join(declarations)+'\n}\n',encoding='utf-8',newline='\n')
    hashes={stem+'.cpp':hashlib.sha256((SOURCE/(stem+'.cpp')).read_bytes()).hexdigest() for _,stem,_ in specs}
    hashes['qczdlg.cpp']=hashlib.sha256((SOURCE/'qczdlg.cpp').read_bytes()).hexdigest()
    pinned=Path(__file__).parent/'source-hashes.json'
    hashes['../../../func.cpp']=hashlib.sha256((ROOT/'func.cpp').read_bytes()).hexdigest()
    if pinned.exists():
        old=json.loads(pinned.read_text(encoding='utf-8'))
        assert all(hashes.get(k)==v for k,v in old.items()), 'Original source hash mismatch'
    pinned.write_text(json.dumps(hashes,indent=2)+'\n',encoding='utf-8',newline='\n')
    clean_generated("historicalsmarttaxdialogs.cpp","historicalsmarttaxdialogs.h")
    print('Generated',len(declarations),'complete original calculation paths.')

if __name__=='__main__': generate()
