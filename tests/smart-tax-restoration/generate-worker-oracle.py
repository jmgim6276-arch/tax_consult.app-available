"""Execute original full optimizer/dialog methods against original named controls."""
import hashlib,importlib.util,itertools,json,os,re,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).parent;OUT=ROOT/'build/smart-tax-worker-oracle';OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location('w',HERE/'generate-workers.py');w=importlib.util.module_from_spec(spec);spec.loader.exec_module(w);g=w.g
for name,digest in json.loads((HERE/'worker-source-hashes.json').read_text()).items():assert hashlib.sha256((g.SOURCE/name).read_bytes()).hexdigest()==digest
code=['''#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QCryptographicHash>
#include <QFile>
#include <QMap>
#include <QDateTime>
#include <QStringList>
#include <vector>
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
using namespace HistoricalTaxCalculations;using namespace HistoricalSmartTaxSupport;using namespace std;
#pragma GCC optimize ("float-store")
static const double g_dFJS_YHBL=0.5,g_dGTH_YHBL=0.5;
struct Control{QString value;int index=0;bool checked=false;QString text(){return value;}void setText(QString s){value=s;}bool isChecked(){return checked;}int currentIndex(){return index;}void clear(){}void show(){}void hide(){}void moveCursor(int){}void appendHtml(QString){}void appendPlainText(QString){}};
struct Timer{void start(){}void stop(){}void setInterval(int){}};
struct QTextCursor{enum{Start};};
''']
jobs=[('ComparisonWorker','qgthvsgsthread',['SetInfo','NotUseThread','CalcYXGS_SR','run','GetResult']),('IntermediaryWorker','qjjfthread',['SetJJF_YXGS_Info','NotUseThread','CalcYXGS_SR','CalcLBGZ_Mode','run','GetResult']),('BossWorker','qlblgzthread',['SetInfo','NotUseThread','CalcYXGS_SR','run','GetResult'])]
for cls,stem,methods in jobs:
    definitions=[]
    for method in methods:
        ret,args=w.signature(stem,method);t=w.no_comments(g.body(stem,method));t=re.sub(r'QMutexLocker\s+\w+\([^;]+;|emit \w+\([^;]*;|\bmsleep\([^;]*;',';',t)
        definitions.append(ret+' '+method+'('+args+'){'+t+'}')
    text='\n'.join(definitions);code.append('class '+cls+'{public:'+w.members(text)+text+'};')
numbers=dict(g.NUM, lineEdit_gz='salary',lineEdit_cbfy='cost',lineEdit_lr='profit',lineEdit_rs='people',lineEdit_jjf='gross',lineEdit_lbgz='bossSalary',lineEdit_hdsl='assessedRate',lineEdit_msed='exemptAmount',lineEdit_gdhh_cbfy='partnershipCost',lineEdit_yxgs_cbfy='companyCost')
flags=dict(g.FLAGS,radioButton_gth_jsb='v["individualSocial"]==0',radioButton_gth_bsb_bjsb='v["individualSocial"]==1',radioButton_gth_sbjsb='v["individualSocial"]==2',radioButton_gs_gdgz='v["companySalary"]==0',radioButton_gs_bgdgz_jsb='v["companySalary"]==1',radioButton_gs_bgdgz_bjsb='v["companySalary"]==2',checkBox_sbgjjoverjjf='v["extraSocial"]==1')
panels=[('individual-company','IndividualCompany','qgthvsgsdlg','ComparisonWorker',[]),('intermediary','Intermediary','qjjfdlg','IntermediaryWorker',['CalcGZ','CalcLWBC','CalcHDGTH','CalcCZGTH','CalcGDHH']),('boss-income','BossIncome','qlblgzdlg','BossWorker',[])]
dispatch=[]
for scenario,name,stem,worker,helpers in panels:
    t=w.no_comments(g.body(stem,'on_pushButton_calc_clicked'))
    condition={'IndividualCompany':'if (dsr <= 20000.0)','Intermediary':'if (djjf<=20000.0','BossIncome':'if (dlr <= 20000.0f)'}[name]
    start=t.index(condition);t=t[:start]+w.block(t,start)+ ('\n}' if name=='IndividualCompany' else '')
    bodies=[(m,w.signature(stem,m)[1],w.no_comments(g.body(stem,m))) for m in helpers]+[('Calculate','',t)]
    bodies=[(m,a,re.sub(r'\w+Thread::GetInstance\(\)->','worker.',b)) for m,a,b in bodies]
    alltext='\n'.join(b for _,_,b in bodies);widgets=sorted(set(re.findall(r'ui->(\w+)->',alltext)))
    definitions=[]
    for m,args,b in bodies:
        b=re.sub(r'QMessageBox::(?:critical|information)\(this, "提示", ((?:"(?:\\.|[^"\\])*"\s*)+), QObject::tr\("确定"\)\);',r'throw QString::fromUtf8(\1);',b)
        b=re.sub(r'qDebug\(\)[^;]*;|on_timer_timeout\(\);','',b)
        definitions.append('void '+m+'('+args+'){'+b+'}')
    members=[]
    for member in sorted(set(re.findall(r'\bm_\w+',alltext))):
        if member.startswith('m_pTimer'):members.append('Timer t'+member+';Timer* '+member+'=&t'+member+';')
        elif member=='m_timeStart':members.append('QDateTime '+member+';')
        else:members.append(w.members(member))
    construct=[]
    for widget in widgets:
        construct.append('ui->'+widget+'=new Control;')
        if widget in numbers:construct.append('ui->'+widget+'->value=QString::number(v["'+numbers[widget]+'"],\'g\',17);')
        elif widget in flags:construct.append('ui->'+widget+'->checked=('+flags[widget]+');')
        elif widget.startswith('comboBox'):
            key={'comboBox_dq':'region','comboBox_zfms':'payment','comboBox_sbgjjms':'socialMode','comboBox_month':'months'}[widget]
            construct.append('ui->'+widget+'->index=int(v["'+key+'"])'+('-1' if key=='months' else '')+';')
        elif not widget.startswith(('plainTextEdit','pushButton','label_')):raise ValueError(widget)
    output='return m_strListCALC;' if name=='IndividualCompany' else 'return m_strListYXGS;'
    if name=='Intermediary':
        output='QStringList out;'
        for title,key in [('工资奖金','GZ'),('劳务报酬','LWBC'),('核定个体户','HD'),('查账个体户','CZ'),('个独及合伙企业','GDHH'),('有限公司','YXGS')]:output+='out.append(QString::fromUtf8("<h3>'+title+'</h3>"));out.append(m_strList'+key+');'
        output+='return out;'
    cls='Original'+name
    code.append('class '+cls+'{public: '+worker+' worker;struct UI{'+''.join('Control* '+x+';' for x in widgets)+'}controls;UI* ui=&controls;'+''.join(members)+cls+'(QMap<QString,double> v){'+''.join(construct)+'}~'+cls+'(){'+''.join('delete ui->'+x+';' for x in widgets)+'}'+''.join(definitions)+'QStringList Output(){'+output+'}};')
    dispatch.append(('if' if not dispatch else 'else if')+'(id=="'+scenario+'") {'+cls+' original(v);original.Calculate();output=original.Output();}')
code.append('''int main(int argc,char**argv){QCoreApplication app(argc,argv);QFile in(app.arguments()[1]);in.open(QIODevice::ReadOnly);QJsonArray out;
for(auto item:QJsonDocument::fromJson(in.readAll()).array()){QJsonObject c=item.toObject(),input=c["input"].toObject();QMap<QString,double> v;for(auto it=input.begin();it!=input.end();++it)v[it.key()]=it.value().toDouble();QString id=c["scenario"].toString(),error;QStringList output;
try{'''+''.join(dispatch)+'''}catch(QString message){error=message;}
c["error"]=error;c["sha256"]=QString::fromLatin1(QCryptographicHash::hash(output.join("\\n").toUtf8(),QCryptographicHash::Sha256).toHex());out<<c;}
QFile file(app.arguments()[2]);file.open(QIODevice::WriteOnly);file.write(QJsonDocument(out).toJson());}
''')
(OUT/'original.cpp').write_text('\n'.join(code),encoding='utf8',newline='\n')
cases=[]
for company,individual,payment,region,gross in itertools.product(range(3),range(3),range(2),range(3),[20000,100000,300000,300001]):cases.append({'scenario':'individual-company','input':dict(companySalary=company,individualSocial=individual,payment=payment,region=region,gross=gross,cost=1000,salary=1000,bonus=0,social=0,fund=0,special=0)})
for social,payment,extra,region,gross in itertools.product(range(3),range(2),range(2),range(3),[20000,100000,300000,500001]):cases.append({'scenario':'intermediary','input':dict(socialMode=social,payment=payment,extraSocial=extra,region=region,gross=gross,months=12,cost=1000,partnershipCost=1000,companyCost=1000,bossSalary=0,assessedRate=1.5,exemptAmount=1000,salary=1000,bonus=0,social=0,fund=0,special=0)})
for people,rate,profit,social in itertools.product([1,2,3],[5,15,25],[20000,100000,300000],[0,100]):cases.append({'scenario':'boss-income','input':dict(people=people,incomeRate=rate,profit=profit,social=social,fund=0,special=0)})
(OUT/'input.json').write_text(json.dumps(cases),encoding='utf8',newline='\n')
qt=Path('C:/Users/10255/Qt/5.9/mingw53_32');mingw=Path('C:/Users/10255/Qt/Tools/mingw530_32/bin');env=dict(os.environ,PATH=str(qt/'bin')+';'+str(mingw)+';'+os.environ['PATH'])
args=[str(mingw/'g++.exe'),'-std=gnu++11','-O2','-mthreads','-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(ROOT/'app'),'-I'+str(qt/'include'),'-I'+str(qt/'include/QtCore'),'-I'+str(qt/'include/QtGui'),str(OUT/'original.cpp'),str(ROOT/'app/historicaltaxcalculations.cpp'),str(ROOT/'app/historicalsmarttaxsupport.cpp'),'-L'+str(qt/'lib'),'-lQt5Core','-lQt5Gui','-o',str(OUT/'original.exe')]
p=subprocess.run(args,env=env,capture_output=True);(OUT/'compile.log').write_bytes(p.stdout+p.stderr)
if p.returncode:print((p.stdout+p.stderr).decode('utf8',errors='replace')[-4500:]);raise SystemExit(p.returncode)
subprocess.run([str(OUT/'original.exe'),str(OUT/'input.json'),str(HERE/'worker-oracle.json')],env=env,check=True)
print('Original optimizer full-output cases:',len(cases))
