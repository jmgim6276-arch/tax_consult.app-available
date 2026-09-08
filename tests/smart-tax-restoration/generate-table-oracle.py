"""Execute unchanged original table methods with real Qt controls (offscreen)."""
import hashlib,importlib.util,itertools,json,os,re,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).parent;OUT=ROOT/'build/smart-tax-table-oracle';OUT.mkdir(exist_ok=True)
spec=importlib.util.spec_from_file_location('g',HERE/'generate-dialogs.py');g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)
safe_spec=importlib.util.spec_from_file_location('safe',HERE/'safe-source-text.py');safe=importlib.util.module_from_spec(safe_spec);safe_spec.loader.exec_module(safe)
for name,digest in json.loads((HERE/'flow-source-hashes.json').read_text()).items():assert hashlib.sha256((g.SOURCE/name).read_bytes()).hexdigest()==digest
def raw(t):return re.sub(r'/\*.*?\*/|//[^\n]*','',t,flags=re.S)
def adapted_errors(t):
    t=re.sub(r'QMessageBox::(?:critical|information)\(this, "提示", ((?:"(?:\\.|[^"\\])*"\s*)+|strTemp), QObject::tr\("确定"\)\);',r'throw QString(\1);',t)
    return t
code=['''#include <QApplication>
#include <QTableWidget>
#include <QLineEdit>
#include <QCheckBox>
#include <QRadioButton>
#include <QComboBox>
#include <QPushButton>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QCryptographicHash>
#include <vector>
#include <set>
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
using namespace HistoricalTaxCalculations;using namespace HistoricalSmartTaxSupport;using namespace std;
#pragma GCC optimize ("float-store")
struct CountCtrl{static CountCtrl* GetInstance(){static CountCtrl c;return &c;}void AddCount(){}};
struct Reader{QStringList output;void ShowInfo(vector<QString> v,QString){for(auto p:v)output<<p;}};
''']
func=g.function(ROOT/'func.cpp','GetYBNSR_ZZSSL');code.append(func);code.append(g.function(ROOT/'func.cpp','GetGTHSL_KCS'))
code.append(safe.HELPER)
industries=list(dict.fromkeys(re.findall(r'strHY\s*==\s*"([^"]+)"',func)+re.findall(r'strHY\s*!=\s*"([^"]+)"',g.body('qkgsdlg','on_pushButton_calc_clicked'))))
code.append('static QStringList industries(){return QString::fromUtf8("'+'|'.join(industries)+'").split(\'|\');}')
code.append('enum ENUM_KGS_LX {ekgs_nojyzt=0,ekgs_hdgth,ekgs_czgth,ekgs_grdz,ekgs_hhqy,ekgs_xgm,ekgs_ybr,ekgs_1ryx};')
panels=[('Entity','qkgsdlg',['CalcXGMZZS','CalcYBRZZS','on_pushButton_calc_clicked']),('Quotes','qcgbjdlg',['UpdateNoPriceItem','UpdatePriceItem','UpdateNoPrice','UpdatePrice']),('Reduction','qjzdlg',['CalcTZBL','CalcJZJE','on_pushButton_calc_clicked'])]
num=dict(g.NUM,lineEdit_xse='gross',lineEdit_cbfy='cost',lineEdit_price='salePrice',lineEdit_wfplr='retainedProfit',lineEdit_jzbl='reductionRate')
flags=dict(g.FLAGS,checkBox_wl='v["futureChange"]==1',radioButton_dbl='v["reductionMode"]==0',radioButton_bdbl='v["reductionMode"]==1')
for name,stem,methods in panels:
    definitions=[]
    source=(g.SOURCE/(stem+'.cpp')).read_text(encoding='utf-8-sig')
    for method in methods:
        match=re.search(r'^(\w+) \w+::'+method+r'\(([^)]*)\)',source,re.M)
        body=raw(g.body(stem,method))
        if name=='Reduction':body=safe.replace(body)
        definitions.append(match.group(1)+' '+method+'('+match.group(2)+'){'+adapted_errors(body)+'}')
    content='\n'.join(definitions);widgets=sorted(set(re.findall(r'ui->(\w+)->',content)))
    declarations=[];init=[];destruct=[]
    for widget in widgets:
        kind='Q'+{'lineEdit':'LineEdit','comboBox':'ComboBox','radioButton':'RadioButton','checkBox':'CheckBox','pushButton':'PushButton','tableWidget':'TableWidget'}[widget.split('_')[0]]
        declarations.append(kind+'* '+widget+';');init.append('ui->'+widget+'=new '+kind+';');destruct.append('delete ui->'+widget+';')
        if widget.startswith('radioButton'):init.append('ui->'+widget+'->setAutoExclusive(false);')
        if widget in num:init.append('ui->'+widget+'->setText(QString::number(v["'+num[widget]+'"],\'g\',17));')
        elif widget in flags:init.append('ui->'+widget+'->setChecked('+flags[widget]+');')
        elif widget.startswith('comboBox'):
            key={'comboBox':'invoiceType','comboBox_dq':'region','comboBox_gdcount':'founders'}[widget];init.append('for(int i=0;i<6;++i)ui->'+widget+'->addItem(QString::number(i));ui->'+widget+'->setCurrentIndex(int(v["'+key+'"])'+('-1' if key=='founders' else '')+');')
        elif widget=='pushButton_hy':init.append('ui->'+widget+'->setText(industries().value(int(v["industry"])));')
        elif widget.startswith('tableWidget'):init.append('ui->'+widget+'->setRowCount('+('records.size()+1' if name=='Reduction' else '8')+');ui->'+widget+'->setColumnCount('+('10' if name=='Reduction' else '9')+');for(int r=0;r<ui->'+widget+'->rowCount();++r)for(int c=0;c<ui->'+widget+'->columnCount();++c)ui->'+widget+'->setItem(r,c,new QTableWidgetItem);')
        elif not widget.startswith('pushButton'):raise ValueError(widget)
    extra=''
    if name=='Entity':
        extra='Reader reader;Reader* m_pDlgReader=&reader;'
        for member,file in {'HDGTH':'hdgth','CZGTH':'czgth','GRDZQY':'grdzqy','HHQY':'hhqy','1RYXGS':'1ryxgs','XGMYXGS':'xgmyxgs','YBRYXGS':'ybryxgs'}.items():extra+='QString m_str'+member+'="<img>'+file+'";'
    elif name=='Quotes':
        init.append('for(int c=2;c<9;++c){double value=v.value("quote"+QString::number(c));if(value>0){ui->tableWidget_price->item(0,c)->setText(QString::number(value,\'f\',2));ui->tableWidget_noprice->item(0,c)->setText(QString::number(value,\'f\',2));}}')
    else:
        extra='int m_nUserCount=0;'
        init.append('m_nUserCount=records.size();for(int i=0;i<records.size();++i){auto r=records[i].toObject();ui->tableWidget->item(i,1)->setText(r["ownerType"].toInt()==0?QString::fromUtf8("个人"):QString::fromUtf8("公司"));ui->tableWidget->item(i,2)->setText(QString::fromUtf8("股东 %1").arg(i+1));const char* keys[]={"investment","paid","reduction","received"};int cols[]={3,5,7,8};for(int c=0;c<4;++c)ui->tableWidget->item(i,cols[c])->setText(QString::number(r[keys[c]].toDouble(),\'f\',2));}if(v["reductionMode"]==0)CalcJZJE();CalcTZBL();')
    code.append('class '+name+'{public:struct UI{'+''.join(declarations)+'}controls;UI* ui=&controls;'+extra+name+'(QMap<QString,double> v,QJsonArray records){'+''.join(init)+'}~'+name+'(){'+''.join(destruct)+'}'+content+'};')
code.append('''static QJsonArray cells(QTableWidget* t){QJsonArray out;for(int r=0;r<t->rowCount();++r){QJsonArray row;for(int c=0;c<t->columnCount();++c)row<<t->item(r,c)->text();out<<row;}return out;}
int main(int argc,char**argv){QApplication app(argc,argv);QFile file(app.arguments()[1]);file.open(QIODevice::ReadOnly);QJsonArray results;
for(auto item:QJsonDocument::fromJson(file.readAll()).array()){auto c=item.toObject(),input=c["input"].toObject();QMap<QString,double> v;for(auto it=input.begin();it!=input.end();++it)v[it.key()]=it.value().toDouble();QString error;
try{QString id=c["scenario"].toString();if(id=="business-entity"){Entity o(v,{});o.on_pushButton_calc_clicked();c["sha256"]=QString::fromLatin1(QCryptographicHash::hash(o.reader.output.join("\\n").toUtf8(),QCryptographicHash::Sha256).toHex());}
else if(id=="procurement"){Quotes o(v,{});if(v["withSale"]==1)o.UpdatePrice();else o.UpdateNoPrice();c["table"]=cells(v["withSale"]==1?o.ui->tableWidget_price:o.ui->tableWidget_noprice);}
else {Reduction o(v,c["records"].toArray());o.on_pushButton_calc_clicked();c["table"]=cells(o.ui->tableWidget);}}
catch(QString e){error=e;}c["error"]=error;results<<c;}
QFile out(app.arguments()[2]);out.open(QIODevice::WriteOnly);out.write(QJsonDocument(results).toJson());}
''')
(OUT/'original.cpp').write_text('\n'.join(code).replace('GetGTHSL_KCS(', 'OriginalGetGTHSL_KCS('),encoding='utf8',newline='\n')
cases=[]
for industry,founders,change,gross in itertools.product(range(len(industries)),[1,2],[0,1],[500000,1200001,5000001]):cases.append({'scenario':'business-entity','input':dict(industry=industry,founders=founders,futureChange=change,gross=gross,cost=gross*.5)})
for general,rate,region,sale,invoice,quote in itertools.product([0,1],[5,15,25],range(3),[0,1],range(5),[50000,150000]):
    if general==1 and invoice>3:continue
    v=dict(general=general,incomeRate=rate,region=region,withSale=sale,invoiceType=invoice,salePrice=113000)
    v.update({'quote'+str(c):quote+(c-2)*1000 for c in range(2,9)});cases.append({'scenario':'procurement','input':v})
for mode,types,paid,profit in itertools.product([0,1],[(0,0),(0,1),(1,1)],[0,100000,500000],[0,100000]):
    records=[dict(ownerType=types[i],investment=500000,paid=paid,reduction=100000 if i==0 else 200000,received=100000) for i in range(2)]
    cases.append({'scenario':'capital-reduction','input':dict(reductionMode=mode,reductionRate=20,retainedProfit=profit),'records':records})
(OUT/'input.json').write_text(json.dumps(cases),encoding='utf8',newline='\n')
qt=Path('C:/Users/10255/Qt/5.9/mingw53_32');mingw=Path('C:/Users/10255/Qt/Tools/mingw530_32/bin');env=dict(os.environ,PATH=str(qt/'bin')+';'+str(mingw)+';'+os.environ['PATH'])
args=[str(mingw/'g++.exe'),'-std=gnu++11','-O2','-mthreads','-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(ROOT/'app'),'-I'+str(qt/'include')]+['-I'+str(qt/'include'/m) for m in ['QtCore','QtGui','QtWidgets']]+[str(OUT/'original.cpp'),str(ROOT/'app/historicaltaxcalculations.cpp'),str(ROOT/'app/historicalsmarttaxsupport.cpp'),'-L'+str(qt/'lib'),'-lQt5Widgets','-lQt5Core','-lQt5Gui','-o',str(OUT/'original.exe')]
p=subprocess.run(args,env=env,capture_output=True);(OUT/'compile.log').write_bytes(p.stdout+p.stderr)
if p.returncode:print((p.stdout+p.stderr).decode('utf8',errors='replace')[-3500:]);raise SystemExit(p.returncode)
subprocess.run([str(OUT/'original.exe'),str(OUT/'input.json'),str(HERE/'table-oracle.json'),'-platform','offscreen'],env=env,check=True)
print('Original table/industry cases:',len(cases))
