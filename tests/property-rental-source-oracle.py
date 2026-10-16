"""Build a private, ignored renderer oracle from the pinned original source.

Usage: python tests/property-rental-source-oracle.py path/to/qzfdlg.cpp
Then qmake tests/property-rental-report-test.pro CONFIG+=rental_source_oracle.
The original rendering block is included verbatim, with widget reads supplied
by a tiny shim. No original invoice/account example or archive is exported.
"""
import hashlib
from pathlib import Path
import sys

source = Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(source).hexdigest() == "b64e1e20b909a0b27eb5b5a74368025c007d9b67248816ba816ca08080eaadec"
text = source.decode("utf-8-sig")
start = text.index("    if (m_bSJ) // 不含税月租金1000元以内写收据入账的情形", text.index("    QString strTemp, strValue;"))
end = text.index("    ui->plainTextEdit->moveCursor", start)
header = r'''
#pragma once
#include "smarttaxengine.h"
#include "historicalsmarttaxsupport.h"
namespace PropertyRentalSourceOracle {
struct Toggle { bool value; bool isChecked() const {return value;} };
struct Choice { int value; int currentIndex() const {return value;} };
struct Edit { QString value; QString text() const {return value;} };
inline QString Original(const SmartTaxResult& result) {
    using HistoricalSmartTaxSupport::GetCutZeroDouble;
    const auto v=result.inputsInYuan;QMap<QString,double> amounts;
    for(const auto& row:result.rows)amounts[row.id]=row.value;
    const double dyzj=v.value("rent"),dzj=dyzj*v.value("months"),drealzj=amounts.value("gross");
    const int nMonthPay=int(v.value("months"));
    const bool m_bSJ=v.value("receipt")==1 && dyzj<1010;
    double m_dzzs=amounts.value("vat"),m_dfjs=amounts.value("surcharge"),m_dfcs=amounts.value("property");
    double m_dyhs=amounts.value("stamp"),m_dgs=amounts.value("incomeTax"),m_dhjjs=amounts.value("tax");
    const bool bjc800=drealzj-m_dzzs<4000 || qFuzzyCompare(drealzj-m_dzzs,4000.0);
    Toggle home{v.value("residential")==1},landlord{v.value("landlordPays")==1};
    Choice region{int(v.value("region"))},assessment{v.value("assessed")==1?0:1};
    Edit levy{QString::number(v.value("levyRate"),'g',17)};
    struct Ui {Toggle *radioButton_zz,*radioButton_fdcd;Choice *comboBox_szd,*comboBox_gs;Edit* lineEdit_sl;};
    Ui state{&home,&landlord,&region,&assessment,&levy};Ui* ui=&state;
    QString strTemp,strValue;QStringList m_strList;
'''
target = Path(__file__).resolve().parents[1] / "build/property-rental-source/original-reference.h"
target.parent.mkdir(parents=True, exist_ok=True)
target.write_text(header + text[start:end] + "\nreturn m_strList.join(QString());\n}\n}\n", encoding="utf-8")
print("Pinned original rendering block extracted; private invoice data excluded.")
