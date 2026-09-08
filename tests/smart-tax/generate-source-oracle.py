"""Generate a baseline from the supplied, hash-pinned original func.cpp.

This developer-only tool needs Python and a Qt/MinGW kit. Neither Python nor
the private archive is required by the application or the checked-in tests.
"""
import argparse
import hashlib
import os
from pathlib import Path
import re
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("source", type=Path)
parser.add_argument("--qt", type=Path, required=True)
parser.add_argument("--mingw", type=Path, required=True)
args = parser.parse_args()
raw = args.source.read_bytes()
assert hashlib.sha256(raw).hexdigest() == "392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e"
source = raw.decode("utf-8-sig").replace("\r\n", "\n")
names = ["GetGZGS", "GetNZJGS", "GetGZOptgs", "GetMingsGZNZJ", "GetCZGTH_GS", "GetLWBC_yjse"]
bodies = []
for name in names:
    match = re.search(r"^(?:bool|int|double) " + name + r"\([^\n]+\)\n\{", source, re.M)
    assert match, name
    end = match.end()
    depth = 1
    while depth:
        depth += (source[end] == "{") - (source[end] == "}")
        end += 1
    bodies.append(source[match.start():end])
root = Path(__file__).resolve().parents[2]
build = root / "build" / "smart-tax-source-oracle"
build.mkdir(parents=True, exist_ok=True)
harness = r'''
#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QString>
#include <random>
double g_dGTH_YHBL = 0.5, g_dFJS_YHBL = 0.5;
bool GetGZOptgs(double, double, double&, double&, double&, double&, bool=false);
SOURCE_BODIES
int main(int argc, char** argv) {
 QCoreApplication app(argc,argv);
 QJsonArray cases;
 auto add = [&](QString kind,QJsonArray input,QJsonArray output) {
   QJsonObject row; row["kind"]=kind; row["input"]=input; row["output"]=output; cases.append(row);
 };
 QList<double> amounts = {-100,0,0.01,799.99,800,800.01,1009.99,1010,1010.01,3999.99,4000,4000.01,4039.99,4040,4040.01};
 for(double boundary : {30000.,36000.,90000.,101000.,144000.,300000.,420000.,500000.,660000.,960000.,2000000.})
   for(double offset : {-0.01,0.,0.01}) amounts.append(boundary+offset);
 std::mt19937 random(20260908);
 for(int i=0;i<180;++i) amounts.append((random()%400000000)/100.0);
 for(double value : amounts) {
   add("salary",{value},{GetGZGS(value)});
   add("bonus",{value},{GetNZJGS(value)});
   add("business",{value},{GetCZGTH_GS(value)});
   for(int region=0;region<3;++region) for(double reduction : {0.5,1.}) {
     g_dFJS_YHBL=reduction;
     double taxable,expense,vat,surcharge,tax;
     int rate=GetLWBC_yjse(value,region,taxable,expense,vat,surcharge,tax);
     add("labor",{value,region,reduction},{taxable,expense,vat,surcharge,tax,rate});
   }
   for(double bonus : {0.,0.01,36000.,36000.01,144000.,300000.}) {
     double salaryTax,bonusTax,mergedTax,tax;
     bool merged=GetGZOptgs(value,bonus,salaryTax,bonusTax,mergedTax,tax);
     add("comparison",{value,bonus},{salaryTax,bonusTax,mergedTax,tax,merged});
   }
 }
 for(double gross : {0.,1.,100.,10000.,59999.99,60000.,60000.01,60500.,120000.,144001.,600000.,1000000.})
   for(double deduction : {0.,60000.,61321.12,72000.}) for(int months : {1,3,12}) {
     double salary,bonus,tax,salaryTax;
     bool merged=GetMingsGZNZJ(gross,deduction,months,salary,bonus,tax,salaryTax);
     add("allocation",{gross,deduction,months},{salary,bonus,tax,salaryTax,merged});
   }
 QJsonObject out; out["sourceSha256"]="392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e";
 out["cases"]=cases;
 QFile file(app.arguments().at(1)); if(!file.open(QIODevice::WriteOnly)) return 2;
 file.write(QJsonDocument(out).toJson(QJsonDocument::Compact)); return 0;
}
'''.replace("SOURCE_BODIES", "\n\n".join(bodies))
(build / "oracle.cpp").write_text(harness, encoding="utf-8")
(build / "oracle.pro").write_text("QT += core\nQT -= gui\nCONFIG += console c++11\nCONFIG -= app_bundle\nTARGET = oracle\nSOURCES = oracle.cpp\n", encoding="ascii")
env = dict(os.environ)
env["PATH"] = str(args.qt / "bin") + os.pathsep + str(args.mingw / "bin") + os.pathsep + env["PATH"]
for command in [[str(args.qt / "bin/qmake.exe"), "oracle.pro", "CONFIG+=release"],
                [str(args.mingw / "bin/mingw32-make.exe"), "-j2"],
                [str(build / "release/oracle.exe"), str(Path(__file__).parent / "oracle.json")]]:
    subprocess.run(command, cwd=build, env=env, check=True)
