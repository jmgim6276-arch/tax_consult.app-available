"""Developer-only, independent full-text oracle from hash-pinned QKPJSDlg::Calc.

Usage: python tests/invoice-tax/generate-original.py --source <qkpjsdlg.cpp>
--qt <QtRoot> --mingw <MinGWRoot>. Never loads the application engine.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import zlib

parser = argparse.ArgumentParser()
parser.add_argument('--source', required=True, type=Path)
parser.add_argument('--qt', required=True, type=Path)
parser.add_argument('--mingw', required=True, type=Path)
args = parser.parse_args()
raw = args.source.read_bytes()
digest = hashlib.sha256(raw).hexdigest()
assert digest == 'd147faed93d15ab521b28acbe127ebf6d508f926d1c1e1fde123bfaeddd6290a'
source = raw.decode('utf-8-sig').replace('\r\n','\n')
body = source.split('void QKPJSDlg::Calc()', 1)[1].split('{', 1)[1].split('    ui->plainTextEdit->moveCursor', 1)[0]
body = re.sub(r'QMessageBox::critical\([^;]+;', '', body)
body = body.replace('return;', 'return QJsonObject();')
for widget, key in [('kphsje','gross'), ('cbhsje','cost'), ('fy','expenses')]:
    body = body.replace(f'ui->lineEdit_{widget}->text().toDouble()', f'v["{key}"].toDouble()')
for name, rate in [('ybqy',25), ('gxqy',15), ('xwqy',5)]:
    body = body.replace(f'ui->radioButton_{name}->isChecked()', f'(v["incomeRate"].toInt()=={rate})')
body = body.replace('ui->radioButton_xgmnsr->isChecked()', 'small').replace('ui->radioButton_ybnsr->isChecked()', '(!small)')
body = body.replace('ui->comboBox_xx->currentIndex()', '(small ? v["invoiceType"].toInt() : (v["outputRate"].toInt()==13 ? 0 : v["outputRate"].toInt()==9 ? 1 : 2))')
body = body.replace('ui->comboBox_jx->currentIndex()', 'v["inputType"].toInt()').replace('ui->comboBox_dq->currentIndex()', 'v["region"].toInt()')
body = body.replace('ui->plainTextEdit->clear();','').replace('m_strKPHSJE = ui->lineEdit_kphsje->text();','')
# Correct C/printf literal percent escaping without changing the displayed text.
body = body.replace('\\%', '%%').replace('×9%', '×9%%').replace('3%)','3%%)').replace('×20%','×20%%')
assert 'ui->' not in body
repo = Path(__file__).resolve().parents[2]
out = repo / 'build/invoice-source-oracle'
out.mkdir(parents=True, exist_ok=True)
cpp = r'''#include <QtCore>
#include <cstdio>
const double g_dFJS_YHBL=0.5;
QJsonObject Original(const QJsonObject& item) {
    const auto v=item["input"].toObject();
    const bool small=item["scenario"].toString()=="invoice-small";
    QStringList m_strList;
''' + body + r'''
    QJsonObject result=item;result["html"]=m_strList.join("\n");return result;
}
int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);QFile file(app.arguments().at(1));
    if(!file.open(QIODevice::ReadOnly))return 2;
    QJsonArray output;
    for(const auto& value:QJsonDocument::fromJson(file.readAll()).array()) {
        const auto item=value.toObject();const auto id=item["scenario"].toString();
        if(id=="invoice-general" || id=="invoice-small")output.append(Original(item));
    }
    const auto bytes=QJsonDocument(output).toJson(QJsonDocument::Compact);
    fwrite(bytes.constData(),1,bytes.size(),stdout);return 0;
}
'''
(out/'main.cpp').write_text(cpp, encoding='utf-8', newline='\n')
(out/'oracle.pro').write_text('QT += core\nQT -= gui\nCONFIG += console c++11 release\nTARGET = invoice-source-oracle\nSOURCES += main.cpp\nQMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8\n', encoding='utf-8')
env = dict(os.environ)
env['PATH'] = str(args.qt/'bin') + os.pathsep + str(args.mingw/'bin') + os.pathsep + env['PATH']
for command in [[str(args.qt/'bin/qmake.exe'), 'oracle.pro'], [str(args.mingw/'bin/mingw32-make.exe'), '-j2']]:
    result = subprocess.run(command,cwd=out,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    (out/('qmake.log' if 'qmake' in command[0] else 'make.log')).write_bytes(result.stdout)
    result.check_returncode()
result = subprocess.run([str(out/'release/invoice-source-oracle.exe'), str(repo/'tests/smart-tax/dialog-oracle.json')],env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True)
cases = json.loads(result.stdout)
assert len(cases)==2016 and all('html' in case for case in cases)
payload = json.dumps(cases,ensure_ascii=False,separators=(',',':')).encode('utf-8')
destination=repo/'tests/invoice-tax/expected-original.qz'
destination.write_bytes(struct.pack('>I',len(payload))+zlib.compress(payload,9))
provenance = {'sourceSha256':digest,'method':'Original Calc numerical and rendering statements compiled independently; widget reads mechanically replaced; printf literal percent escaping corrected; no app engine linked.', 'cases':len(cases),'uncompressedBytes':len(payload),'fixtureSha256':hashlib.sha256(destination.read_bytes()).hexdigest()}
(destination.parent/'provenance.json').write_text(json.dumps(provenance,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print(json.dumps(provenance,ensure_ascii=False))
