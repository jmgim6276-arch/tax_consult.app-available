"""Compile original payroll methods with real Qt input/table controls."""
import hashlib,importlib.util,itertools,json,os,re,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).parent;OUT=ROOT/'build/smart-tax-payroll-oracle';OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location('p',HERE/'generate-payroll.py');p=importlib.util.module_from_spec(spec);spec.loader.exec_module(p);g=p.g
for file,digest in json.loads((HERE/'payroll-source-hashes.json').read_text()).items():assert hashlib.sha256((g.SOURCE/file).read_bytes()).hexdigest()==digest
code=['''#include <QApplication>
#include <QTableWidget>
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QCryptographicHash>
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
using namespace HistoricalTaxCalculations;using namespace HistoricalSmartTaxSupport;
#pragma GCC optimize ("float-store")
struct Help{template<class... T>void SetValue(T...){}void SetGZYnssde(double){}void SetNZJYnssde(double){}};
struct Text{QStringList* out;void clear(){}void appendHtml(QString s){*out<<s;}void moveCursor(int){}};
double g_dListGRReslut[]={1,1,1,1,1,1};
''']
code.append('struct Social{'+''.join('double '+m+'=0;' for m in p.SOCIAL)+'};')
for name,stem,methods in [('Annual','qgzchdlg',['on_pushButton_calc_clicked']),('People','qgzchdrdlg',['on_pushButton_calc_clicked','CalcDR'])]:
    content=[];source=(g.SOURCE/(stem+'.cpp')).read_text(encoding='utf-8-sig')
    for method in methods:
        args=re.search(r'^void \w+::'+method+r'\(([^)]*)\)',source,re.M).group(1)
        body=g.body(stem,method)
        body=re.sub(r'QMessageBox::critical\(this, "提示", ((?:"(?:\\.|[^"\\])*"\s*)+), QObject::tr\("确定"\)\);',r'throw QString(\1);',body)
        content.append('void '+method+'('+args+'){'+body+'}')
    content='\n'.join(content);widgets=sorted(set(re.findall(r'ui->(\w+)->',content)));members=sorted(set(re.findall(r'\bm_\w+',content)))
    decl=[];init=[];destruct=[]
    for w in widgets:
        kind={'lineEdit':'QLineEdit','checkBox':'QCheckBox','comboBox':'QComboBox','label':'QLabel','pushButton':'QPushButton','tableWidget':'QTableWidget','plainTextEdit':'Text'}[w.split('_')[0]]
        decl.append(kind+'* '+w+';');init.append('ui->'+w+'=new '+kind+('{&m_strList}' if kind=='Text' else '')+';');destruct.append('delete ui->'+w+';')
        if w in g.NUM:init.append('ui->'+w+'->setText(QString::number(v["'+g.NUM[w]+'"],\'g\',17));')
        elif kind=='QCheckBox':init.append('ui->'+w+'->setChecked(v["linked"]=='+('2' if w=='checkBox_sbgjj_change' else '1')+');')
        elif kind=='QComboBox':init.append('for(int i=0;i<12;++i)ui->'+w+'->addItem(QString::number(i));ui->'+w+'->setCurrentIndex(v["months"]-1);')
        elif kind=='QTableWidget':init.append('ui->'+w+'->setRowCount(6);ui->'+w+'->setColumnCount('+('6' if name=='Annual' else '10')+');for(int r=0;r<6;++r)for(int c=0;c<ui->'+w+'->columnCount();++c)ui->'+w+'->setItem(r,c,new QTableWidgetItem);')
    extra=''
    for m in members:
        if m=='m_strList':extra+='QStringList m_strList;'
        elif m=='m_sbgjjInfo':extra+='Social m_sbgjjInfo;'
        elif m.startswith('m_pDlg'):extra+='Help help'+m+';Help* '+m+'=&help'+m+';'
        elif m=='m_pTimer':extra+='QTimer timer;QTimer* m_pTimer=&timer;'
        elif m.startswith('m_d'):extra+='double '+m+'=0;'
        elif m.startswith('m_n'):extra+='int '+m+'=0;'
        else:raise ValueError(m)
    if name=='Annual':init+=['m_sbgjjInfo.'+m+'=v["'+key+'"];' for m,key in p.SOCIAL.items()]
    else:init.append('m_nUserCount=records.size();for(int i=0;i<records.size();++i){ui->tableWidget->item(i,0)->setText(QString::number(i+1));const char* keys[]={"social","fund","special"};for(int c=0;c<3;++c)ui->tableWidget->item(i,c+1)->setText(QString::number(records[i].toObject()[keys[c]].toDouble(),\'f\',2));}')
    code.append('class '+name+'{public:struct UI{'+''.join(decl)+'}controls;UI* ui=&controls;'+extra+name+'(QMap<QString,double> v,QJsonArray records){'+''.join(init)+'}~'+name+'(){'+''.join(destruct)+'}'+content+'};')
code.append('bool Batch(double dzsr,double dsb,double dgjj,double dckx,double& dygz,double& dnzj,double& dgs,double& dsfl,double& dshsr){'+g.body('qgzplchdlg','CalcGZGS')+'}')
code.append('''static QJsonArray cells(QTableWidget* t){QJsonArray out;for(int r=0;r<t->rowCount();++r){QJsonArray row;for(int c=0;c<t->columnCount();++c)row<<t->item(r,c)->text();out<<row;}return out;}
int main(int argc,char**argv){QApplication app(argc,argv);QFile in(app.arguments()[1]);in.open(QIODevice::ReadOnly);QJsonArray results;
for(auto value:QJsonDocument::fromJson(in.readAll()).array()){auto c=value.toObject(),input=c["input"].toObject();QMap<QString,double> v;for(auto it=input.begin();it!=input.end();++it)v[it.key()]=it.value().toDouble();QString error;QStringList text;
try{if(c["scenario"]=="annual-planning"){Annual o(v,{});o.on_pushButton_calc_clicked();text=o.m_strList;text<<o.ui->label_tip1->text()<<o.ui->label_tip3->text()<<o.ui->label_tip2->text();c["table"]=cells(o.ui->tableWidget);}
else if(c["scenario"]=="people-planning"){People o(v,c["records"].toArray());o.on_pushButton_calc_clicked();text=o.m_strList;o.CalcDR(o.m_dzsr,o.m_dallsb,o.m_dallgjj,o.m_dallkcx,o.m_nffyf,'''+','.join('o.m_d'+k+str(i) for i in range(1,6) for k in ['sb','gjj','kcx'])+''');c["table"]=cells(o.ui->tableWidget);}
else {double salary=0,bonus=0,tax=0,burden=0,net=0;bool ok=Batch(v["gross"],v["social"],v["fund"],v["special"],salary,bonus,tax,burden,net);c["ok"]=ok;c["values"]=QJsonArray{salary,bonus,tax,burden,net};}}
catch(QString e){error=e;}c["error"]=error;c["sha256"]=QString::fromLatin1(QCryptographicHash::hash(text.join("\\n").toUtf8(),QCryptographicHash::Sha256).toHex());results<<c;}
QFile out(app.arguments()[2]);out.open(QIODevice::WriteOnly);out.write(QJsonDocument(results).toJson());}
''')
(OUT/'original.cpp').write_text('\n'.join(code),encoding='utf8',newline='\n');cases=[]
for linked,months,gross in itertools.product(range(3),[1,6,12],[10000,102000,300000,1000000]):
    v=dict(linked=linked,months=months,gross=gross,social=1000,fund=500,special=2000,socialMin=5000,socialMax=30000,fundMin=2500,fundMax=30000,pensionRate=8,medicalRate=2,unemploymentRate=.5,fundRate=5,extraFundRate=2)
    cases.append(dict(scenario='annual-planning',input=v))
for people,months,gross in itertools.product(range(2,6),[1,6,12],[300000,1000000]):
    records=[dict(social=1000+i*50,fund=500+i*30,special=2000+i*20) for i in range(people)]
    cases.append(dict(scenario='people-planning',input=dict(months=months,gross=gross,social=1000,fund=500,special=2000),records=records))
for gross,social,special in itertools.product([0,17999.99,18000,18000.01,102000,300000,1000000],[0,1000],[0,2000]):cases.append(dict(scenario='batch-planning',input=dict(gross=gross,social=social,fund=500,special=special)))
(OUT/'input.json').write_text(json.dumps(cases),encoding='utf8',newline='\n')
qt=Path('C:/Users/10255/Qt/5.9/mingw53_32');mingw=Path('C:/Users/10255/Qt/Tools/mingw530_32/bin');env=dict(os.environ,PATH=str(qt/'bin')+';'+str(mingw)+';'+os.environ['PATH'])
args=[str(mingw/'g++.exe'),'-std=gnu++11','-O2','-mthreads','-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(ROOT/'app'),'-I'+str(qt/'include')]+['-I'+str(qt/'include'/m) for m in ['QtCore','QtGui','QtWidgets']]+[str(OUT/'original.cpp'),str(ROOT/'app/historicaltaxcalculations.cpp'),str(ROOT/'app/historicalsmarttaxsupport.cpp'),'-L'+str(qt/'lib'),'-lQt5Widgets','-lQt5Core','-lQt5Gui','-o',str(OUT/'original.exe')]
result=subprocess.run(args,env=env,capture_output=True);(OUT/'compile.log').write_bytes(result.stdout+result.stderr)
if result.returncode:print(result.stderr.decode('utf8',errors='replace')[-4000:]);raise SystemExit(result.returncode)
result=subprocess.run([str(OUT/'original.exe'),str(OUT/'input.json'),str(HERE/'payroll-oracle.json'),'-platform','offscreen'],env=env,capture_output=True);(OUT/'run.log').write_bytes(result.stdout+result.stderr);result.check_returncode()
print('Original payroll cases:',len(cases))
