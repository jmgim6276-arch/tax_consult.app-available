"""Compile original dialog calculation sections with mechanical input/output rewiring.

No application engine is imported or linked. This is a developer-only fixture
generator, using anonymized synthetic inputs and hash-pinned private sources.
"""
import argparse
import hashlib
import itertools
import json
import os
from pathlib import Path
import re
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("source", type=Path)
parser.add_argument("--qt", type=Path, required=True)
parser.add_argument("--mingw", type=Path, required=True)
args = parser.parse_args()
hashes = {
    "qkpjsdlg": "d147faed93d15ab521b28acbe127ebf6d508f926d1c1e1fde123bfaeddd6290a",
    "qsfldsdlg": "a02c83f145edcff280988e9cda64f0d5c533a79c196db61a29216172b1f8498d",
    "qsflkzdlg": "706ba7fb5fc6f0ee756f3912f2e39dd0ac548e6b40974b13cc5226ee443abc3b",
    "qgkdlg": "46622470a07653b8b5b75cbe1f783c5e22dd438662cf594b02836a87bc448054",
    "qgthdlg": "c34d347c1fbcb3bb4c6e0bf537ce080a0fdd8c685967d47446f0d0c7cd938e6b",
    "qjklxdlg": "92d72db86b9836c1e6b1443cfe8f7dbf5cc2e323900d4428c13642a61e580bcd",
    "qlwbcdlg": "df1231f17ff00530bff83613454facd06382d01bee80819783f1572b8a62ac96",
    "func": "392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e",
    "qmmcdlg": "13f11e6210e455e7f5e98c2cf8d5beafd1b0215e14b052c6dca0eff8079cbee3",
    "qzfdlg": "b64e1e20b909a0b27eb5b5a74368025c007d9b67248816ba816ca08080eaadec",
    "qzcdlg": "7407b8e0c82eadb12b3b7586f1675e2785799d3acf2f7a6080f5c4b484bcbbbd",
}
sources = {}
for name, digest in hashes.items():
    raw = (args.source / (name + ".cpp")).read_bytes()
    assert hashlib.sha256(raw).hexdigest() == digest, name
    sources[name] = raw.decode("utf-8-sig").replace("\r\n", "\n")

functions = []
for name in ["GetCZGTH_GS", "GetGTHSL_KCS", "GetLWBC_yjse", "GetGZGS"]:
    text=sources["func"]
    match=re.search(r"^(?:double|int|void) " + name + r"\([^\n]+\)\n\{",text,re.M)
    end=match.end(); depth=1
    while depth:
        depth+=(text[end]=="{")-(text[end]=="}"); end+=1
    functions.append(text[match.start():end])
def strip_statements(text, pattern):
    while True:
        match=re.search(pattern,text)
        if not match: return text
        end=match.end(); quoted=False; escape=False
        while end<len(text):
            c=text[end]
            if escape: escape=False
            elif c=="\\" and quoted: escape=True
            elif c=='"': quoted=not quoted
            elif c==";" and not quoted: break
            end+=1
        text=text[:match.start()]+";"+text[end+1:]

def extract(name, stem, method, marker, edits, outputs, prelude="", suffix=""):
    text = sources[stem].split("::" + method + "()", 1)[1].split("{", 1)[1].split(marker, 1)[0]
    # Strip comments before removing obsolete display-only expressions.
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    text = re.sub(r"QMessageBox::(?:critical|information)\([^;]+;", ";", text)
    text = re.sub(r"CountCtrl::GetInstance\(\)->AddCount\(\);", "", text)
    text = re.sub(r"QString strTemp;", "", text)
    text = strip_statements(text,r"strTemp\.sprintf\(")
    text = strip_statements(text,r"ui->\w+->setText\(")
    text = re.sub(r"ui->plainTextEdit\w*->clear\(\);|m_strList\w*\.clear\(\);|SetFPInfo\(\);", ";", text)
    text = strip_statements(text,r"m_strList\w*\.append\(")
    text = re.sub(r"qDebug\(\)[^\n]+", "", text)
    if name=="VehicleRental": text=re.sub(r"if \(ui->checkBox_qxy->isChecked\(\)\)\s*\{", "", text, count=1)
    text = re.sub(r"int nSeasonCount = 4;.*?(?=    double dzzs)", 'int nSeasonCount = v["quarters"].toInt();\n', text, flags=re.S)
    text = re.sub(r"QString strGS;|strGS\.sprintf\(.*?\);|strGS \+=.*?;\n", "", text, flags=re.S)
    text = re.sub(r"m_dczzslr = dlr;|m_pDlgGTHSL->SetYnssde\(m_dczzslr\);", "", text)
    for old, new in edits.items():
        text = text.replace(old, new)
    text = text.replace("return;", "return QJsonObject();")
    assert "ui->" not in text, (name, [line for line in text.splitlines() if "ui->" in line])
    output = "QJsonObject out;\n" + "\n".join('out["' + key + '"] = ' + value + ';' for key, value in outputs.items())
    functions.append("QJsonObject " + name + "(const QJsonObject& v, bool small=false) {\n" + prelude + text + suffix + output + "\nreturn out;\n}\n")

def number(widget, key):
    return {"ui->" + widget + "->text().toDouble()": 'v["' + key + '"].toDouble()'}

enterprise = {
    "ui->radioButton_ybqy->isChecked()": '(v["incomeRate"].toDouble()==25)',
    "ui->radioButton_gxqy->isChecked()": '(v["incomeRate"].toDouble()==15)',
    "ui->radioButton_xwqy->isChecked()": '(v["incomeRate"].toDouble()==5)',
}
output_index = '(v["outputRate"].toDouble()==13 ? 0 : (v["outputRate"].toDouble()==9 ? 1 : 2))'
input_index = '(v["inputRate"].toDouble()==13 ? 0 : (v["inputRate"].toDouble()==9 ? 1 : 2))'
edits = dict(enterprise)
for widget, key in [("lineEdit_kphsje", "gross"), ("lineEdit_cbhsje", "cost"), ("lineEdit_fy", "expenses")]: edits.update(number(widget, key))
edits.update({
    "ui->radioButton_xgmnsr->isChecked()": "small", "ui->radioButton_ybnsr->isChecked()": "(!small)",
    "ui->comboBox_xx->currentIndex()": '(small ? v["invoiceType"].toInt() : ' + output_index + ')',
    "ui->comboBox_jx->currentIndex()": 'v["inputType"].toInt()',
    "ui->comboBox_dq->currentIndex()": 'v["region"].toInt()',
})
extract("Invoice", "qkpjsdlg", "Calc", "ui->plainTextEdit->clear();", edits,
        {"vat": "dzzs", "surcharge": "dfjs", "stamp": "dyhs", "taxable": "dynssde", "incomeTax": "dsds", "dividendTax": "dfh", "tax": "dhjjs", "net": "dds"})
edits = dict(enterprise)
for widget, key in [("lineEdit_zzssfl", "burden"), ("lineEdit_sdssfl", "burden"), ("lineEdit_hsxxsr", "gross")]: edits.update(number(widget, key))
edits.update({"ui->comboBox_xxzzs->currentIndex()": output_index, "ui->comboBox_jxzzs->currentIndex()": input_index})
extract("VatCost", "qsfldsdlg", "on_pushButton_calc1_clicked", "QString strTemp;", edits, {"credit": "djxse", "cost": "djxjshj"})
extract("IncomeCost", "qsfldsdlg", "on_pushButton_calc2_clicked", "QString strTemp;", edits,
        {"sales": "dbhsxxsr", "costExcludingVat": "dcbfybhs", "cost": "dcbfyhs"})
edits = {"ui->comboBox->currentIndex()": output_index}
for widget, key in [("lineEdit_sfl", "burden"), ("lineEdit_jxfpse", "credit"), ("lineEdit_jxfpbhsje", "unused"), ("lineEdit_xxfpbhsje", "sales")]: edits.update(number(widget, key))
extract("VatSales", "qsflkzdlg", "on_pushButton_calc1_clicked", "QString strTemp;", edits, {"sales": "dxxbhsje", "gross": "dxxjshj"})
extract("VatCredit", "qsflkzdlg", "on_pushButton_calc2_clicked", "QString strTemp;", edits, {"credit": "djxse"})
edits = {"ui->comboBox_sl->currentIndex()": 'v["rateIndex"].toInt()'}
for widget, key in [("lineEdit_hthsje", "gross"), ("lineEdit_gkfbl", "feeRate"), ("lineEdit_zzssfl", "burden"), ("lineEdit_sdssfl", "incomeBurden"), ("lineEdit_qtsf", "other")]: edits.update(number(widget, key))
extract("Affiliation", "qgkdlg", "on_pushButton_calc_clicked", "ui->pushButton_export->show();", edits,
        {"sales": "dbhsje", "outputVat": "dxxse", "fee": "dgkf", "vat": "dzzs", "surcharge": "dfjs", "incomeTax": "dsds", "stamp": "dyhs", "deduction": "dhjkk", "credit": "djxs", "profit": "dlr", "costExcludingVat": "dcbbhs", "cost": "dcbhs", "net": "dnhgck", "difference": "dce"})

edits={"ui->comboBox_srqdfs->currentIndex()": 'v["timing"].toInt()', "ui->comboBox_dq->currentIndex()": 'v["region"].toInt()',
       "ui->checkBox_kcx->isChecked()": '(v["deduct"].toInt()==1)', "ui->radioButton_czzsgth->isChecked()": '(v["individual"].toInt()==1)'}
for widget,key in [("lineEdit_sr","gross"),("lineEdit_lrl","profitRate"),("lineEdit_fzl","levyRate"),("lineEdit_sl","levyRate"),
                   ("lineEdit_gshded","assessedMonthly"),("lineEdit_gsmzed","exemptMonthly"),("lineEdit_cbfy","cost"),
                   ("lineEdit_sb","social"),("lineEdit_gjj","fund"),("lineEdit_zxfjkc","special")]: edits.update(number(widget,key))
for name,method,marker in [("IndividualProfit","calchdlrl","hdlrl"),("IndividualLevy","calchdfzl","hdfzl"),
                           ("IndividualFixed","calcdqde","dqde"),("IndividualBooks","calcczzs","czzs")]:
    extract(name,"qgthdlg","on_pushButton_"+method+"_clicked","ui->plainTextEdit_"+marker+"->clear();",edits,
            {"vat":"dzzs","surcharge":"dfjs","incomeTax":"dgs","tax":"dzzs+dfjs+dgs"})
edits={"ui->radioButton_rj->isChecked()":"false","ui->radioButton_slx->isChecked()":"true",
       "ui->radioButton_xgmnsr->isChecked()":'(v["vatRate"].toDouble()==1)',
       "ui->comboBox_dq->currentIndex()":'v["region"].toInt()',"ui->lineEdit_lxzq->text().toInt()":'v["months"].toInt()'}
for widget,key in [("lineEdit_rjje","unused"),("lineEdit_jkje","principal"),("lineEdit_nll_gr","annualRate"),("lineEdit_nll_qy","annualRate")]: edits.update(number(widget,key))
extract("LoanPersonal","qjklxdlg","on_pushButton_calc_gr_clicked","QString strLPR",edits,
        {"interest":"dzflx","vat":"dzzs","surcharge":"dfjs","incomeTax":"dgs","tax":"dzzs+dfjs+dgs"})
extract("LoanCorporate","qjklxdlg","on_pushButton_calc_qy_clicked","QString strLPR",edits,{"interest":"dzflx","vat":"dzzs"})
edits={"ui->comboBox_dq->currentIndex()":'v["region"].toInt()'}
for widget,key in [("lineEdit_lwbc","gross"),("lineEdit_gz","salaryAnnual"),("lineEdit_sb","social"),("lineEdit_gjj","fund"),("lineEdit_zxfjkc","special")]: edits.update(number(widget,key))
extract("LaborSettlement","qlwbcdlg","on_pushButton_hsqj_clicked","m_dhsqjynssde",edits,
        {"vat":"dzzs","surcharge":"dfjs","laborPrepaid":"dlwyjgs","salaryPrepaid":"dgzyjgs","incomeTax":"dgs","taxable":"dgzynssde"})
edits=dict(enterprise)
edits.update({"ui->radioButton_ybnsr->isChecked()":'(v["general"].toInt()==1)', "ui->radioButton_xgmnsr->isChecked()":'(v["general"].toInt()==0)',
    "ui->radioButton_xc->isChecked()":'(v["newCar"].toInt()==1)', "ui->radioButton_zp->isChecked()":'(v["specialInvoice"].toInt()==1)',
    "ui->comboBox_dq->currentIndex()":'v["region"].toInt()', "ui->lineEdit_zjnx->text().toInt()":'v["years"].toInt()',
    "ui->checkBox->isChecked()":'(v["credited"].toInt()==1)'})
for i,name in enumerate(["3pp","1pp","3zp","1zp"]): edits["ui->radioButton_"+name+"->isChecked()"]='(v["invoiceType"].toInt()=='+str(i)+')'
for widget,key in [("lineEdit_mrjg","gross"),("lineEdit_mcjg","gross"),("lineEdit_finalcz","residual"),("lineEdit_cz","residual")]: edits.update(number(widget,key))
extract("VehiclePurchase","qmmcdlg","on_pushButton_calc_mr_clicked","ui->plainTextEdit_mr->clear();",edits,
        {"credit":"dzzs","surchargeReduction":"dfjs","incomeReduction":"dsds"},prelude="double m_dMRCLJE=0,m_dMRCLSE=0;\n")
extract("VehicleSale","qmmcdlg","on_pushButton_calc_mc_clicked","ui->plainTextEdit_mc->moveCursor",edits,
        {"vat":"dzzs","surcharge":"dfjs","incomeTax":"dsds"})
edits={"ui->lineEdit_yzjzq->text().toInt()":'v["months"].toInt()',"ui->comboBox_dq->currentIndex()":'v["region"].toInt()',
       "ui->checkBox_yg->isChecked()":"false"}
edits.update(number("lineEdit_yzj","rent"))
extract("VehicleRental","qzcdlg","on_pushButton_calc_clicked","if (dzj < 1010.0f)",edits,
        {"gross":"dzj","vat":"dzzs","surcharge":"dfjs","stamp":"dyhs","incomeTax":"dgs"},
        prelude="double m_drealyzj=0; int m_nMonthPay=0;\n")
edits={"ui->lineEdit_monthpay->text().toInt()":'v["months"].toInt()', "ui->comboBox_szd->currentIndex()":'v["region"].toInt()',
       "ui->checkBox_sj->isChecked()":'(v["receipt"].toInt()==1)', "ui->comboBox_gs->currentIndex()":'(v["assessed"].toInt()==1 ? 0 : 1)',
       "ui->radioButton_fdcd->isChecked()":'(v["landlordPays"].toInt()==1)', "ui->radioButton_pp->isChecked()":'(v["ordinaryInvoice"].toInt()==1)',
       "ui->radioButton_zz->isChecked()":'(v["residential"].toInt()==1)', "ui->radioButton_fzz->isChecked()":'(v["residential"].toInt()==0)',
       "ui->lineEdit_sl->text().isEmpty()":"false", "ReCaclSL()":"recalculate()"}
edits.update(number("lineEdit_yzj","rent")); edits.update(number("lineEdit_sl","levyRate"))
recalc=sources["qzfdlg"].split("void QZFDlg::ReCaclSL()",1)[1].split("{",1)[1].split("void QZFDlg::on_pushButton_calc_clicked",1)[0].rsplit("}",1)[0]
for old,new in edits.items(): recalc=recalc.replace(old,new)
prelude="double m_dzzs=0,m_dfjs=0,m_dyhs=0,m_dfcs=0,m_dgs=0,m_dhjjs=0,m_dje=0,m_drealyzj=0; bool m_bSJ=false,m_bHDZS=false,m_bCSWHJSS=false;\n"
prelude+="auto recalculate=[&]() {\n"+recalc+"\n};\n"
receipt_source=sources["qzfdlg"]
receipt_property=receipt_source.split("if (m_bSJ) //",1)[1].split("if (ui->radioButton_zz->isChecked())",1)[1].split("strTemp.sprintf",1)[0]
receipt_property="if (ui->radioButton_zz->isChecked())"+receipt_property
receipt_income=receipt_source.split("if (m_bSJ) //",1)[1].split("if (dyzj > 800.0f)",1)[1].split("strTemp.sprintf",1)[0]
receipt_income="if (dyzj > 800.0f)"+receipt_income+"}\n"
suffix="if(m_bSJ) {\n"+receipt_property+receipt_income+"}\n"
for old,new in edits.items(): suffix=suffix.replace(old,new)
extract("PropertyRental","qzfdlg","on_pushButton_calc_clicked","QString strTemp, strValue;",edits,
        {"gross":'m_bSJ ? dyzj : m_drealyzj*nMonthPay',"vat":"m_dzzs","surcharge":"m_dfjs","property":"m_dfcs","stamp":"m_dyhs","incomeTax":"m_dgs",
         "tax":"m_dzzs+m_dfjs+m_dfcs+m_dyhs+m_dgs"},prelude=prelude,suffix=suffix)

cases = []
def add(scenario, inputs): cases.append({"scenario": scenario, "input": inputs})
for small, rate, region, sample in itertools.product([False, True], [25, 15, 5], range(3), range(8)):
    gross, cost = [(100000,0), (113000,56500), (302999.99,50000), (303000,50000), (303000.01,50000), (100000,200000), (1000000,987654.32), (5000000,3000000)][sample]
    for kind in range(4 if small else 8):
        for output in ([13] if small else [13,9,6]):
            add("invoice-small" if small else "invoice-general", dict(gross=gross,cost=cost,expenses=300.12,incomeRate=rate,region=region,inputType=kind,invoiceType=kind,outputRate=output))
for output, input_rate, burden, gross in itertools.product([13,9,6],[13,9,6],[0.01,1,3,5],[1,113000,9999999.99]):
    common=dict(outputRate=output,inputRate=input_rate,burden=burden,gross=gross)
    add("vat-cost",common)
    add("vat-sales",dict(common,credit=gross))
    add("vat-credit",dict(common,sales=gross))
    for rate in [25,15,5]: add("income-cost",dict(common,incomeRate=rate))
for index, gross, burden in itertools.product(range(6),[1,113000,9999999.99],[0.01,1,3]):
    add("affiliation",dict(rateIndex=index,outputRate=[13,9,6,5,3,1][index],gross=gross,burden=burden,incomeBurden=1,feeRate=3,other=200))
for gross,quarters,timing,region in itertools.product([1,302999.99,303000,303000.01,1212000,2020000,3030000],range(1,5),range(2),range(3)):
    common=dict(gross=gross,quarters=quarters,timing=timing,region=region,profitRate=10,levyRate=1,assessedMonthly=30000,exemptMonthly=10000,cost=54321.12,social=1000,fund=500,special=2000)
    for scenario in ["individual-profit","individual-levy","individual-fixed"]: add(scenario,common)
    for deduct,individual in itertools.product(range(2),range(2)): add("individual-books",dict(common,deduct=deduct,individual=individual))
for principal,months,region in itertools.product([1000,302999.99,303000,303000.01,3030000,9000000],[1,3,12],range(3)):
    common=dict(principal=principal,months=months,region=region,annualRate=4)
    add("loan-personal",common)
    for vat_rate in [1,6]: add("loan-corporate",dict(common,vatRate=vat_rate))
for gross,salary,region in itertools.product([1,799.99,800,1009.99,1010,4040,101000,900000],[0,60000,360000],range(3)):
    add("labor-settlement",dict(gross=gross,salaryAnnual=salary,region=region,social=1000,fund=500,special=2000))
for gross,general,rate,region in itertools.product([100000,5000000,5000000.01,5650000,5650000.01,6000000],range(2),[25,15,5],range(3)):
    common=dict(gross=gross,general=general,incomeRate=rate,region=region,residual=10000,years=4)
    for new,special in itertools.product(range(2),range(2)): add("vehicle-purchase",dict(common,newCar=new,specialInvoice=special))
    for credited,invoice in itertools.product(range(2),range(4)): add("vehicle-sale",dict(common,credited=credited,invoiceType=invoice))
for rent,months,region in itertools.product([1,799.99,800,800.01,1009.99,1010,3999.99,4000,4040,90111.7,90111.71,95947.5,95947.51,100000,100000.01,101500,300000],[1,3,12],range(3)):
    common=dict(rent=rent,months=months,region=region)
    add("vehicle-rental",common)
    for home,invoice,landlord,assessed in itertools.product(range(2),repeat=4):
        add("property-rental",dict(common,residential=home,ordinaryInvoice=invoice,landlordPays=landlord,assessed=assessed,levyRate=2,receipt=0))
        if rent<1010: add("property-rental",dict(common,residential=home,ordinaryInvoice=invoice,landlordPays=landlord,assessed=assessed,levyRate=2,receipt=1))

root = Path(__file__).resolve().parents[2]
build = root / "build/smart-tax-dialog-oracle"
build.mkdir(parents=True, exist_ok=True)
(build / "input.json").write_text(json.dumps(cases),encoding="ascii")
harness = r'''
#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
const double g_dFJS_YHBL=0.5;
const double g_dGTH_YHBL=0.5;
FUNCTIONS
int main(int argc,char** argv) {
 QCoreApplication app(argc,argv); QFile input("input.json"); if(!input.open(QIODevice::ReadOnly)) return 1;
 QJsonArray cases=QJsonDocument::fromJson(input.readAll()).array(), out;
 for(const QJsonValue& value : cases) {
  QJsonObject row=value.toObject(), v=row["input"].toObject(), expected;
  QString id=row["scenario"].toString();
  if(id=="invoice-small" || id=="invoice-general") expected=Invoice(v,id=="invoice-small");
  else if(id=="vat-cost") expected=VatCost(v);
  else if(id=="income-cost") expected=IncomeCost(v);
  else if(id=="vat-sales") expected=VatSales(v);
  else if(id=="vat-credit") expected=VatCredit(v);
  else if(id=="affiliation") expected=Affiliation(v);
  else if(id=="individual-profit") expected=IndividualProfit(v);
  else if(id=="individual-levy") expected=IndividualLevy(v);
  else if(id=="individual-fixed") expected=IndividualFixed(v);
  else if(id=="individual-books") expected=IndividualBooks(v);
  else if(id=="loan-personal") expected=LoanPersonal(v);
  else if(id=="loan-corporate") expected=LoanCorporate(v);
  else if(id=="labor-settlement") expected=LaborSettlement(v);
  else if(id=="vehicle-purchase") expected=VehiclePurchase(v);
  else if(id=="vehicle-sale") expected=VehicleSale(v);
  else if(id=="vehicle-rental") expected=VehicleRental(v);
  else if(id=="property-rental") expected=PropertyRental(v);
  if(expected.isEmpty()) return 3;
  row["output"]=expected; out.append(row);
 }
 QFile result(app.arguments()[1]); if(!result.open(QIODevice::WriteOnly)) return 2;
 result.write(QJsonDocument(out).toJson(QJsonDocument::Compact)); return 0;
}
'''.replace("FUNCTIONS", "\n".join(functions))
(build / "oracle.cpp").write_text(harness,encoding="utf-8")
(build / "oracle.pro").write_text("QT += core\nQT -= gui\nCONFIG += console c++11\nTARGET = oracle\nSOURCES = oracle.cpp\n",encoding="ascii")
env = dict(os.environ)
env["PATH"] = str(args.qt / "bin") + os.pathsep + str(args.mingw / "bin") + os.pathsep + env["PATH"]
for command in [[str(args.qt / "bin/qmake.exe"),"oracle.pro","CONFIG+=release"],
                [str(args.mingw / "bin/mingw32-make.exe"),"-j2"],
                [str(build / "release/oracle.exe"),str(Path(__file__).parent / "dialog-oracle.json")]]:
    subprocess.run(command,cwd=build,env=env,check=True)
print("Original dialog baseline cases:",len(cases))
