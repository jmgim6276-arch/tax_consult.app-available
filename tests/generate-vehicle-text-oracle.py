"""Compile pinned original dialog bodies independently of the application engine."""
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

source, qt, mingw = map(Path, sys.argv[1:4])
root = Path(__file__).resolve().parents[1]
stage = root / 'build/vehicle-text-oracle'
stage.mkdir(parents=True, exist_ok=True)
raw = (source / 'qmmcdlg.cpp').read_bytes()
assert hashlib.sha256(raw).hexdigest() == '13f11e6210e455e7f5e98c2cf8d5beafd1b0215e14b052c6dca0eff8079cbee3'
text = raw.decode('utf-8-sig')
raw_func = (source / 'func.cpp').read_bytes()
assert hashlib.sha256(raw_func).hexdigest() == '392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e'
func = raw_func.decode('utf-8-sig').replace('\r\n', '\n')
discount = func[func.index('QString GetZK(double dzk)'):]
discount = discount[:discount.index('\nint GetYBNSR_ZZSSL')]

def original(side):
    body = text.split('void QMMCDlg::on_pushButton_calc_'+side+'_clicked()', 1)[1]
    body = body.split('{', 1)[1].split('ui->plainTextEdit_'+side+'->moveCursor', 1)[0]
    body = re.sub(r'QMessageBox::critical\([^;]+;', ';', body)
    body = re.sub(r'ui->plainTextEdit_\w+->clear\(\);|SetFPInfo\(\);', ';', body)
    for name, key in [('mrjg','gross'), ('mcjg','gross'), ('cz','residual'), ('finalcz','residual'), ('bx','annualVehicleCosts')]:
        body = body.replace('ui->lineEdit_'+name+'->text().toDouble()', 'v["'+key+'"]')
    body = body.replace('ui->lineEdit_zjnx->text().toInt()', 'int(v["years"])')
    body = body.replace('ui->comboBox_dq->currentIndex()', 'int(v["region"])')
    body = body.replace('ui->checkBox->isChecked()', '(v["credited"]==1)')
    conditions = {'ybnsr':('general',1),'xgmnsr':('general',0),'xc':('newCar',1),'esc':('newCar',0),
                  'zp':('specialInvoice',1),'pp':('specialInvoice',0),'ybqy':('incomeRate',25),
                  'gxqy':('incomeRate',15),'xwqy':('incomeRate',5),
                  '3pp':('invoiceType',0),'1pp':('invoiceType',1),'3zp':('invoiceType',2),'1zp':('invoiceType',3)}
    for name,(key,value) in conditions.items():
        body = body.replace('ui->radioButton_'+name+'->isChecked()', '(v["'+key+'"]=='+str(value)+')')
    body = body.replace('return;', 'return QString();')
    body = body.replace(r'\%', '%%')
    body = re.sub(r'(?<!%)%(?!%|(?:\.\d+)?[dfs])', '%%', body)
    assert 'ui->' not in body
    return 'QString Original_'+side+'(const QMap<QString,double>& v){QStringList m_strListMR,m_strListMC;double m_dMRCLJE=0,m_dMRCLSE=0;\n'+body+'\nreturn m_strList'+side.upper()+'.join(QString());}\n'

code = '''#include <QtCore>
const double g_dFJS_YHBL=0.5;
'''+discount+original('mr')+original('mc')+r'''
int main(int argc,char** argv){QCoreApplication app(argc,argv);QFile input(argv[1]);if(!input.open(QIODevice::ReadOnly))return 2;
QJsonArray out;
for(const auto& item:QJsonDocument::fromJson(input.readAll()).array()){
auto c=item.toObject();QString id=c["scenario"].toString();if(id!="vehicle-purchase"&&id!="vehicle-sale")continue;
QMap<QString,double> v;auto values=c["input"].toObject();for(auto it=values.begin();it!=values.end();++it)v[it.key()]=it.value().toDouble();
QString html=id=="vehicle-purchase"?Original_mr(v):Original_mc(v);if(html.isEmpty())return 3;
c.remove("output");c["htmlSha256"]=QString::fromLatin1(QCryptographicHash::hash(html.toUtf8(),QCryptographicHash::Sha256).toHex());out.append(c);
}
QFile output(argv[2]);if(!output.open(QIODevice::WriteOnly))return 4;output.write(QJsonDocument(out).toJson(QJsonDocument::Compact));}
'''
(stage / 'oracle.cpp').write_text(code, encoding='utf-8')
env = os.environ.copy()
env['PATH'] = str(qt / 'bin')+';'+str(mingw / 'bin')+';'+env['PATH']
command = [str(mingw/'bin/g++.exe'), '-std=c++11', '-O2', '-finput-charset=UTF-8', '-fexec-charset=UTF-8',
           '-I'+str(qt/'include'), '-I'+str(qt/'include/QtCore'), str(stage/'oracle.cpp'),
           '-L'+str(qt/'lib'), '-lQt5Core', '-o', str(stage/'oracle.exe')]
subprocess.run(command, env=env, check=True)
output = root/'tests/vehicle-trade-text-oracle.json'
cases = json.loads((root/'tests/smart-tax/dialog-oracle.json').read_text(encoding='utf-8'))
cases = [c for c in cases if c['scenario'] in ('vehicle-purchase', 'vehicle-sale')]
cost_cases = []
for case in cases:
    if case['scenario'] == 'vehicle-purchase':
        extra = {'scenario':case['scenario'], 'input':dict(case['input'])}
        extra['input']['annualVehicleCosts'] = 50000
        cost_cases.append(extra)
inputs = stage/'inputs.json'
inputs.write_text(json.dumps(cases+cost_cases), encoding='utf-8')
subprocess.run([str(stage/'oracle.exe'),str(inputs),str(output)],env=env,check=True)
print('Independent original complete outputs:',len(json.loads(output.read_text(encoding='utf-8'))))
