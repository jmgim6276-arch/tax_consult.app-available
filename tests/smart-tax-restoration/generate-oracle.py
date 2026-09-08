"""Compile original full methods against input/output controls for comparison.

No SmartTaxEngine or recovered dialog implementation is linked. The original
method bodies keep their UI reads and branches; only timers/output destinations
and the LPR provider are hosted by the harness. Common helpers are separately
characterized by the existing 3,564-case source oracle.
"""
import hashlib
import importlib.util
import itertools
import json
import os
from pathlib import Path
import re
import subprocess

ROOT=Path(__file__).resolve().parents[2]
HERE=Path(__file__).parent
OUT=ROOT/'build/smart-tax-restoration-oracle'
OUT.mkdir(exist_ok=True,parents=True)
spec=importlib.util.spec_from_file_location('recover',HERE/'generate-dialogs.py')
recover=importlib.util.module_from_spec(spec); spec.loader.exec_module(recover)
for name,digest in json.loads((HERE/'source-hashes.json').read_text()).items():
    assert hashlib.sha256((recover.SOURCE/name).read_bytes()).hexdigest()==digest

specs=[('equity-income','Equity','qgqdlg','on_pushButton_calc_clicked'),
       ('invoice-uplift','InvoiceUplift','qkpjddlg','Calc'),
       ('loan-personal','PersonalLoan','qjklxdlg','on_pushButton_calc_gr_clicked'),
       ('loan-corporate','CorporateLoan','qjklxdlg','on_pushButton_calc_qy_clicked'),
       ('vehicle-rental','VehicleRental','qzcdlg','on_pushButton_calc_clicked'),
       ('labor-net','LaborNet','qlwbcdlg','on_pushButton_dcsqje_clicked'),
       ('personal-business','PersonalBusinessGross','qlwbcdlg','JYSDSS'),
       ('capital-assessment','Capital','qczdlg','on_pushButton_calc_clicked'),
       ('retirement-age','Retirement','qyljdlg','on_pushButton_calc_txnl_clicked'),
       ('pension','Pension','qyljdlg','on_pushButton_calc_ylj_clicked'),
       ('property-sale','PropertySale','qmfdlg','on_pushButton_calc_clicked'),
       ('salary-raise','SalaryRaise','qzxchdlg','on_pushButton_calc_clicked'),
       ('severance','Severance','qlzbcjdlg','on_pushButton_calc_clicked'),
       ('personal-business-net','PersonalBusinessActualNet','qlwbcdlg','JYSDJSDS'),
       ('personal-business-net','PersonalBusinessAssessedNet','qlwbcdlg','JYSDHDDS'),
       ('bonus-planning','BonusPlanning','qnzjchdlg','on_pushButton_calc_clicked'),
       ('multi-source-income','MultiSourceIncome','qgzchmultidlg','on_pushButton_calc_clicked'),
       ('income-forms','IncomeForms','qgsdbcsdlg','CalcGZ'),
       ('internet-labor','InternetSettlement','qlwbchlwdlg','on_pushButton_hsqj_clicked')]
code=['''#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QFileInfo>
#include <QDateTime>
#include <map>
#include <vector>
#include <QCryptographicHash>
#include <QStringList>
#include <QRegularExpression>
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
using namespace HistoricalTaxCalculations;
using namespace HistoricalSmartTaxSupport;
using namespace std;
#if defined(__GNUC__)
#pragma GCC optimize ("float-store")
#endif
static QDate DateValue(double value){int n=int(value);return QDate(n/10000,n/100%100,n%100);}
static const double g_dFJS_YHBL=0.5,g_dGTH_YHBL=0.5;
static double suppliedLpr=0;
class NetCache { public: static NetCache* GetInstance(){static NetCache n; return &n;} QString GetLPR_Year(){return suppliedLpr>0?QString::number(suppliedLpr):QString();} };
struct InputControl { QString value; int index=0; bool checked=false;
QString text() const{return value;} int currentIndex() const{return index;} bool isChecked() const{return checked;}
void setText(QString t){value=t;}
QDate date() const{return DateValue(value.toDouble());} QDateTime dateTime() const{return QDateTime(date());} };
// Output plumbing captures original UI output without introducing GUI/clock effects.
struct OutputControl { QStringList* target; void clear(){} void appendPlainText(QString t){target->append(t);} void appendHtml(QString t){target->append(t);} void setText(QString t){target->append(t);} void moveCursor(int){} void setFixedHeight(int){} };
struct Timer { void start(){} void stop(){} void setInterval(int){} };
struct QTextCursor { enum {Start}; };
''']
for method in ['GetMonthBetween','GetNBetween','GetXYearBefore']:
    code.append('static '+recover.function(ROOT/'func.cpp',method))
code.append('static '+recover.function(recover.SOURCE/'qlwbcdlg.cpp','GetZZSAndFJS'))
dispatch=[]
for scenario, name, stem, method in specs:
    bodies=[(method,recover.body(stem,method))]
    if name=='IncomeForms':bodies=[(m,recover.body(stem,m)) for m in ['CalcGZ','CalcLWBC','CalcHDGTH','CalcCZGTH']]
    if name=='InternetSettlement':bodies.insert(0,('CalcYJ',recover.body(stem,'CalcYJ')))
    if name=='Capital': bodies=[(m,recover.body(stem,m)) for m in ['HBCZ','ZQCZ','FZ','CF','CZ','SBCZ','WXZCCZ']]+bodies
    bodies=[(m,recover.hosted(t)) for m,t in bodies]
    combined=re.sub(r'/\*.*?\*/|//[^\n]*','','\n'.join(t for _,t in bodies),flags=re.S)
    widgets=sorted(set(re.findall(r'ui->(\w+)->',combined)))
    members=sorted(set(re.findall(r'\bm_\w+',combined)))
    parts=['class Original'+name+' { public: QMap<QString,double> v; QStringList output; struct UI {']
    for w in widgets: parts.append(('OutputControl' if w.startswith(('plainTextEdit','label_')) else 'InputControl')+'* '+w+';')
    parts.append('} controls; UI* ui=&controls;')
    for m in members:
        if m=='m_mapJFYS': parts.append('map<int,int> m_mapJFYS;')
        elif m.startswith('m_strList'): parts.append('QStringList& '+m+'=output;')
        elif m.startswith('m_str'): parts.append('QString '+m+';')
        elif m.startswith('m_n'): parts.append('int '+m+'=0;')
        elif m.startswith('m_d'): parts.append('double '+m+'=0;')
        elif m.startswith('m_pTimer'): parts.append('Timer timer'+m+'; Timer* '+m+'=&timer'+m+';')
        else: raise ValueError(m)
    parts.append('Original'+name+'(QMap<QString,double> values):v(values) {')
    if name in ['BonusPlanning','MultiSourceIncome']:parts.append('m_dZDGZ=v["minimumSalary"];')
    if name=='Pension': parts.append(recover.body('qyljdlg','InitJFYS'))
    for w in widgets:
        if w.startswith(('plainTextEdit','label_')): parts.append('ui->'+w+'=new OutputControl{&output};')
        else:
            parts.append('ui->'+w+'=new InputControl;')
            if w=='lineEdit_gz' and name=='InternetSettlement':parts.append('ui->'+w+'->value=QString::number(v["salaryAnnual"],\'g\',17);')
            elif w in recover.NUM: parts.append('ui->'+w+'->value=QString::number(v["'+recover.NUM[w]+'"],\'g\',17);')
            elif w in recover.FLAGS: parts.append('ui->'+w+'->checked=('+recover.FLAGS[w]+');')
            elif w=='comboBox_dq': parts.append('ui->'+w+'->index=int(v["region"]);')
            elif w=='comboBox': parts.append('ui->'+w+'->index='+('int(v["raiseMonth"])-2;' if name=='SalaryRaise' else 'int(v["months"])-1;' if name=='BonusPlanning' else 'int(v["invoiceType"]);'))
            elif w in ['comboBox_lwbcfffs','comboBox_sbgjjms']:parts.append('ui->'+w+'->index=int(v["'+('laborPayment' if w=='comboBox_lwbcfffs' else 'socialMode')+'"]);')
            elif w=='comboBox_fwyj': parts.append('ui->'+w+'->index=int(v["priceProof"]);')
            elif w=='pushButton_dq': parts.append('ui->'+w+'->value=QString::fromUtf8("所填地区");')
            elif w in ['dateEdit','dateEdit_rzrq']: parts.append('ui->'+w+'->value=QString::number(v["'+('purchaseDate' if w=='dateEdit' else 'employmentDate')+'"],\'g\',17);')
            else: raise ValueError(w)
    parts.append('}\n~Original'+name+'(){'+''.join('delete ui->'+w+';' for w in widgets)+'}')
    for m,body in bodies:
        # Modal error presentation becomes a caught original message, not a fake success.
        body=re.sub(r'QMessageBox::(?:critical|information)\(this,\s*"提示",\s*((?:"(?:\\.|[^"\\])*"\s*)+),\s*QObject::tr\("确定"\)\);',r'throw QString::fromUtf8(\1);',body)
        args='QString strSBLX' if m=='SBCZ' else 'QString strLX' if m=='WXZCCZ' else ''
        if m=='CalcYJ':args='double dValue,double& dLastBhsje,double& dLastGS,int& nlxCount,double& dzzs,double& dcswhjss,double& djyffj,double& ddfjyffj,double& dgs,double& dds,double& dYnssde'
        parts.append('void '+m+'('+args+') {\n'+body+'\n}')
    parts.append('};')
    code.append('\n'.join(parts))
    condition='id=="'+scenario+'"'
    if name.startswith('PersonalBusiness') and name.endswith('Net'): condition+=' && v["assessed"]=='+('0' if name=='PersonalBusinessActualNet' else '1')
    invocation='Original'+name+' original(v); original.'+method+'(); paragraphs=original.output;'
    if name=='IncomeForms':
        invocation=''
        for m,title in zip(['CalcGZ','CalcLWBC','CalcHDGTH','CalcCZGTH'],['工资与年终奖','劳务报酬','核定征收个体户','查账征收个体户']):
            invocation+='{OriginalIncomeForms original(v);original.'+m+'();paragraphs<<QString::fromUtf8("<h3>'+title+'</h3>");paragraphs.append(original.output);}'
    dispatch.append(('if' if not dispatch else 'else if')+'('+condition+') { '+invocation+' }')
code.append('''int main(int argc,char**argv){ QCoreApplication app(argc,argv); QFile in(app.arguments().at(1)); if(!in.open(QIODevice::ReadOnly)) return 2;
QJsonArray results;
for(QJsonValue value:QJsonDocument::fromJson(in.readAll()).array()) {
QJsonObject c=value.toObject(),input=c["input"].toObject(); QMap<QString,double> v;
for(auto it=input.begin();it!=input.end();++it)v[it.key()]=it.value().toDouble();
QString id=c["scenario"].toString(); if(id.startsWith("personal-business") && v["assessed"]==1)v["costOrProfitRate"]=v["profitRate"];
if(id=="personal-business-net")v["gross"]=v["net"];
if(id=="loan-corporate")v["general"]=v["vatRate"]==6?1:0;
suppliedLpr=v["lpr"]; QStringList paragraphs; QString error;
try {'''+ '\n'.join(dispatch)+ '''}catch(QString message){error=message;}
QString text=paragraphs.join("\\n");
c["text"]=text;c["error"]=error;c["sha256"]=QString::fromLatin1(QCryptographicHash::hash(text.toUtf8(),QCryptographicHash::Sha256).toHex()); c["paragraphs"]=paragraphs.size();
results.append(c);
}
QFile out(app.arguments().at(2)); if(!out.open(QIODevice::WriteOnly))return 3;out.write(QJsonDocument(results).toJson());return 0;}
''')
(OUT/'original.cpp').write_text('\n'.join(code),encoding='utf-8',newline='\n')
cases=[]
def add(id,**v): cases.append({'scenario':id,'input':v})
for mode,investor,target,rate,gross in itertools.product(range(2),range(4),range(3),[5,15,25],[1000,100000,1000000]):
    if target==2 and investor!=0: continue
    add('equity-income',mode=mode,investor=investor,target=target,incomeRate=rate,gross=gross)
for kind,value in itertools.product(range(16),[1000,100000,1000000]): add('capital-assessment',capitalKind=kind,capitalValue=value)
for general in [0,1]:
    for invoice,rate,region,uplift in itertools.product(range(3 if general else 5),[5,15,25],range(3),[0,3]):
        add('invoice-uplift',general=general,invoiceType=invoice,incomeRate=rate,region=region,supplierUplift=uplift,burden=3 if general else 20,gross=100000)
for scenario,charged,paid,region,lpr in itertools.product(['loan-personal','loan-corporate'],[0,1],[0,1],range(3),[0,3]):
    add(scenario,principal=1000000,annualRate=4,months=12,capitalPaid=paid,unpaidCapital=200000,chargeInterest=charged,region=region,lpr=lpr,vatRate=6)
for agreement,employee,rent,region in itertools.product([0,1],[0,1],[800,1010,3000,10000],range(3)):
    add('vehicle-rental',agreement=agreement,employee=employee,rent=rent,region=region,months=1,salary=10000,social=1000,fund=500,special=2000)
for net,region in itertools.product([1,800,1000,3360,3360.01,10000,21000,50000,100000],range(3)): add('labor-net',net=net,region=region)
for assessed,region,gross in itertools.product([0,1],range(3),[10000,100000,500000]):
    add('personal-business',assessed=assessed,region=region,gross=gross,costOrProfitRate=1000,profitRate=10,prepaid=100)
for type,year,month in itertools.product(range(3),[1964,1965,1969,1970,1974,1975,1980,2000],range(1,13)):
    add('retirement-age',retirementType=type,birthYear=year,birthMonth=month,asOfDate=20260908)
for type,year,base in itertools.product(range(3),[1970,1975,1980,1985],[6000,10000,15000]):
    add('pension',retirementType=type,birthYear=year,birthMonth=9,asOfDate=20260908,insuredYears=15,contributionBase=6000,localBase=base)
for type,proof,date,only,region in itertools.product(range(2),range(3),[20210907,20210908,20240907,20240908,20260101],[0,1],range(3)):
    if type==1 and proof==2: continue
    add('property-sale',propertyType=type,priceProof=proof,purchaseDate=date,asOfDate=20260908,onlyHome=only,region=region,salePrice=2000000,originalPrice=1200000,deedTax=36000,assessedRate=5)
for month,salary in itertools.product(range(2,13),[3000,10000,30000,100000]):
    add('salary-raise',raiseMonth=month,salary=salary,**{'raise':2000},bonus=36000,social=1000,fund=500,special=2000)
for departure,date,salary in itertools.product(range(7),[20000101,20260307,20260309],[8000,24000,24000.01]):
    add('severance',departure=departure,employmentDate=date,asOfDate=20260908,averageSalary=salary,lastSalary=salary,localAverage=8000)
for assessed,region,net in itertools.product([0,1],range(3),[1000,30000,90000,300000,500000,1000000]):
    add('personal-business-net',assessed=assessed,region=region,net=net,costOrProfitRate=500,profitRate=10,prepaid=100)
for region,employed,pattern in itertools.product(range(3),range(2),range(7)):
    months=[[10000]*12,[101000]*12,[101000.01]*12,[0,200000,0,0,8000,0,20000,0,0,0,0,0],[300000]+[1000]*11,[0]*11+[500000],[100000,0]*6][pattern]
    add('internet-labor',region=region,employed=employed,gross=sum(months),salaryAnnual=240000,social=1000,fund=500,special=2000,**{'month'+str(i+1):value for i,value in enumerate(months)})
for floor,months,salary in itertools.product(range(3),[1,6,12],[3000,10000,30000]):
    add('bonus-planning',salaryFloor=floor,months=months,salary=salary,bonus=36000,minimumSalary=2500,social=1000,fund=500,special=2000)
for floor,payment,gross in itertools.product(range(3),range(2),[100000,300000,600000]):
    add('multi-source-income',salaryFloor=floor,laborPayment=payment,gross=gross,minimumSalary=2500,region=0,social=1000,fund=500,special=2000)
for mode,extra,payment,region,gross in itertools.product(range(3),range(2),range(2),range(3),[100000,1200000,1200000.01]):
    add('income-forms',socialMode=mode,extraSocial=extra,laborPayment=payment,region=region,gross=gross,social=1000,fund=500,special=2000,cost=20000,assessedRate=1.5,exemptAmount=20000)
(OUT/'input.json').write_text(json.dumps(cases),encoding='utf-8',newline='\n')
qt=Path('C:/Users/10255/Qt/5.9/mingw53_32'); mingw=Path('C:/Users/10255/Qt/Tools/mingw530_32/bin')
env=dict(os.environ,PATH=str(qt/'bin')+';'+str(mingw)+';'+os.environ['PATH'])
args=[str(mingw/'g++.exe'),'-std=gnu++11','-O2','-mthreads','-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(ROOT/'app'),'-I'+str(qt/'include'),'-I'+str(qt/'include/QtCore'),'-I'+str(qt/'include/QtGui'),str(OUT/'original.cpp'),str(ROOT/'app/historicaltaxcalculations.cpp'),str(ROOT/'app/historicalsmarttaxsupport.cpp'),'-L'+str(qt/'lib'),'-lQt5Core','-lQt5Gui','-o',str(OUT/'original.exe')]
p=subprocess.run(args,env=env,capture_output=True);(OUT/'compile.log').write_bytes(p.stdout+p.stderr)
if p.returncode: print((p.stdout+p.stderr).decode('utf-8',errors='replace')[-7000:]);raise SystemExit(p.returncode)
subprocess.run([str(OUT/'original.exe'),str(OUT/'input.json'),str(OUT/'full-output.json')],env=env,check=True)
out=json.loads((OUT/'full-output.json').read_text(encoding='utf-8'))
for case in out: del case['text']
(HERE/'dialog-oracle.json').write_text(json.dumps(out,ensure_ascii=False,indent=2)+'\n',encoding='utf-8',newline='\n')
assert len(out)==len(cases)
assert all(not c['error'] for c in out),[(c['scenario'],c['error']) for c in out if c['error']][:5]
print('Original full-method narrative cases:',len(out))
