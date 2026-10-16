"""Recover QMMCDlg presentation only; private historical input never gets copied wholesale."""
import hashlib
import re
import sys
from pathlib import Path

source = Path(sys.argv[1])
raw = (source / 'qmmcdlg.cpp').read_bytes()
assert hashlib.sha256(raw).hexdigest() == '13f11e6210e455e7f5e98c2cf8d5beafd1b0215e14b052c6dca0eff8079cbee3'
text = raw.decode('utf-8-sig').replace('\r\n', '\n')
purchase = text.split('m_strListMR.clear();', 1)[1].split('ui->plainTextEdit_mr->moveCursor', 1)[0]
sale = text.split('m_strListMC.clear();', 1)[1].split('ui->plainTextEdit_mc->moveCursor', 1)[0]
checks = {'ybnsr': 'v["general"]==1', 'xgmnsr': 'v["general"]==0',
          'xc': 'v["newCar"]==1', 'esc': 'v["newCar"]==0',
          'zp': 'v["specialInvoice"]==1', 'pp': 'v["specialInvoice"]==0',
          'ybqy': 'v["incomeRate"]==25', 'gxqy': 'v["incomeRate"]==15', 'xwqy': 'v["incomeRate"]==5',
          '3pp': 'v["invoiceType"]==0', '1pp': 'v["invoiceType"]==1',
          '3zp': 'v["invoiceType"]==2', '1zp': 'v["invoiceType"]==3'}
def adapt(body):
    for key, condition in checks.items():
        body = body.replace('ui->radioButton_'+key+'->isChecked()', '('+condition+')')
    body = body.replace('ui->checkBox->isChecked()', '(v["credited"]==1)')
    body = body.replace('ui->comboBox_dq->currentIndex()', 'int(v["region"])')
    body = body.replace('ui->lineEdit_bx->text().toDouble()', 'v["annualVehicleCosts"]')
    body = body.replace('m_strListMR', 'paragraphs').replace('m_strListMC', 'paragraphs')
    # Historical source used an invalid C printf escape: retain the visible percent.
    body = body.replace(r'\%', '%%')
    body = re.sub(r'(?<!%)%(?!%|(?:\.\d+)?[dfs])', '%%', body)
    assert 'ui->' not in body
    return body
purchase = adapt(purchase)
sale = adapt(sale)
# Replace each numerical assignment with the immutable result from the unchanged engine.
# Branches and original narrative/format strings stay intact.
for variable, row in [('dzzs', 'vat'), ('dfjs', 'surcharge'), ('dsds', 'incomeTax')]:
    sale = re.sub(r'\b'+variable+r'\s*(?:=|\*=)\s*[^;]+;', variable+' = Value(r,"'+row+'");', sale)
func_raw = (source / 'func.cpp').read_bytes()
assert hashlib.sha256(func_raw).hexdigest() == '392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e'
func = func_raw.decode('utf-8-sig').replace('\r\n', '\n')
discount = func[func.index('QString GetZK(double dzk)'):]
discount = discount[:discount.index('\nint GetYBNSR_ZZSSL')].strip()
discount = 'inline ' + discount
header = '''#ifndef VEHICLETRADETEXT_H
#define VEHICLETRADETEXT_H
#include "smarttaxengine.h"
#include <QStringList>
// Generated presentation from qmmcdlg.cpp SHA256 13f11e6210e455e7f5e98c2cf8d5beafd1b0215e14b052c6dca0eff8079cbee3.
// Calculation remains exclusively SmartTaxEngine; do not copy account/invoice identities.
namespace VehicleTradeText {
inline double Value(const SmartTaxResult& r,const QString& id) {
    for(const auto& row:r.rows)if(row.id==id)return row.value;
    return 0;
}
'''+discount+'''
inline QStringList Purchase(const QMap<QString,double>& v,const SmartTaxResult& r) {
    QStringList paragraphs;QString strTemp;
    const double dmrjg=v["gross"], dzzs=Value(r,"credit"), dfjs=Value(r,"surchargeReduction"), dsds=Value(r,"incomeReduction");
    const int nfjssl=int(v["region"])==0?12:int(v["region"])==1?10:6;
    const bool bfjsjb=v["incomeRate"]==5, bycxkc=Value(r,"basis")<=5000000;
    const int nsdssl=int(v["incomeRate"]);
    const double dcz=v["residual"];
    const int nzjnx=int(v["years"]);
'''+purchase+'''
    return paragraphs;
}
inline QStringList Sale(const QMap<QString,double>& v,const SmartTaxResult& r) {
    QStringList paragraphs;
    const double dmcjg=v["gross"], dcz=v["residual"];
'''+sale+'''
    return paragraphs;
}
inline QString Html(const SmartTaxRequest& request,const SmartTaxResult& result) {
    if(!result.ok)return QString();
    return (request.scenarioId=="vehicle-purchase"?Purchase(request.values,result):Sale(request.values,result)).join(QString());
}
}
#endif
'''
out = Path(__file__).resolve().parents[1] / 'app/vehicletradetext.h'
out.write_text('\n'.join(line.rstrip() for line in header.splitlines())+'\n', encoding='utf-8', newline='\n')
print('Recovered presentation:', out, hashlib.sha256(out.read_bytes()).hexdigest())
