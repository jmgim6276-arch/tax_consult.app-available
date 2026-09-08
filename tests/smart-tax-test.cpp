#include "historicaltaxcalculations.h"
#include "smarttaxengine.h"
#include "smarttaxworkspace.h"
#include "mainwindow.h"
#include "historicalequitysource.h"
#include "historicalclosuresource.h"
#include "historicalchartcompiler.h"
#include "historicalhtmlrenderer.h"

#include <QtTest>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QScrollArea>
#include <QTextBrowser>
#include <QTemporaryDir>
#include <QTableWidget>
#include <QCryptographicHash>
#include <QRegularExpression>
#include <cmath>
#include <limits>

using namespace HistoricalTaxCalculations;
namespace {
SmartTaxRequest Example(QString id)
{
    SmartTaxRequest request; request.scenarioId=id;
    for(const SmartTaxScenario& s : SmartTaxEngine::Scenarios()) if(s.id==id)
        for(const SmartTaxField& f : s.fields) request.values[f.id]=f.hasDefault ? f.defaultValue : 100000;
    if(id=="allocation") { request.values["gross"]=240000; request.values["deductions"]=72000; }
    if(id=="individual-fixed") request.values["assessedMonthly"]=30000;
    if(id=="equity-structure") {
        SmartTaxRequest::Shareholder a,b; a.share=60; b.share=40; request.shareholders<<a<<b;
    }
    return request;
}
double Value(const SmartTaxResult& r, QString id)
{
    for(const SmartTaxRow& row : r.rows) if(row.id==id) return row.value;
    return std::numeric_limits<double>::quiet_NaN();
}
}

class SmartTaxTest : public QObject
{
    Q_OBJECT
private slots:
    void sourceOracle();
    void dialogOracle();
    void scenarioContracts();
    void calculationExamples();
    void boundaryAndValidation();
    void uiLifecycleAndCapture();
    void reportSourceOracle();
    void reportValidation();
};

void SmartTaxTest::sourceOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/oracle.json")); QVERIFY(file.open(QIODevice::ReadOnly));
    QJsonArray cases=QJsonDocument::fromJson(file.readAll()).object()["cases"].toArray();
    QVERIFY(cases.size()>3000);
    int count=0;
    for(const QJsonValue& value : cases) {
        QJsonObject c=value.toObject(); QJsonArray a=c["input"].toArray(), expected=c["output"].toArray(), actual;
        QString kind=c["kind"].toString(); double x=a[0].toDouble();
        if(kind=="salary") actual={GetGZGS(x)};
        else if(kind=="bonus") actual={GetNZJGS(x)};
        else if(kind=="business") actual={GetCZGTH_GS(x)};
        else if(kind=="labor") {
            double taxable,expense,vat,surcharge,tax;
            int rate=GetLWBC_yjse(x,a[1].toInt(),taxable,expense,vat,surcharge,tax,a[2].toDouble());
            actual={taxable,expense,vat,surcharge,tax,rate};
        } else if(kind=="comparison") {
            double salaryTax,bonusTax,mergedTax,tax;
            bool merged=GetGZOptgs(x,a[1].toDouble(),salaryTax,bonusTax,mergedTax,tax);
            actual={salaryTax,bonusTax,mergedTax,tax,merged};
        } else if(kind=="allocation") {
            double salary,bonus,tax,salaryTax;
            bool merged=GetMingsGZNZJ(x,a[1].toDouble(),a[2].toInt(),salary,bonus,tax,salaryTax);
            actual={salary,bonus,tax,salaryTax,merged};
        } else QFAIL("Unrecognized oracle case");
        QCOMPARE(actual.size(),expected.size());
        for(int i=0;i<actual.size();++i) {
            if(expected[i].isBool()) QCOMPARE(actual[i].toBool(),expected[i].toBool());
            else QVERIFY2(std::abs(actual[i].toDouble()-expected[i].toDouble())<0.000001,qPrintable(kind+" case "+QString::number(count)));
        }
        ++count;
    }
    qInfo("Compared %d independently generated original-function cases",count);
}

void SmartTaxTest::scenarioContracts()
{
    QSet<QString> ids;
    for(const SmartTaxScenario& s : SmartTaxEngine::Scenarios()) {
        QVERIFY(!ids.contains(s.id)); ids.insert(s.id); QVERIFY(!s.source.isEmpty()); QVERIFY(!s.basis.isEmpty());
        SmartTaxRequest request=Example(s.id); SmartTaxResult yuan=SmartTaxEngine::Calculate(request);
        QVERIFY2(yuan.ok,qPrintable(s.id+": "+yuan.error)); QVERIFY(!yuan.rows.isEmpty());
        request.unit=SmartTaxRequest::TenThousandYuan;
        for(const SmartTaxField& f : s.fields) if(f.kind==SmartTaxField::Money) request.values[f.id]/=10000;
        SmartTaxResult wan=SmartTaxEngine::Calculate(request); QVERIFY2(wan.ok,qPrintable(s.id+": "+wan.error));
        QCOMPARE(wan.rows.size(),yuan.rows.size());
        for(int i=0;i<yuan.rows.size();++i) QVERIFY(std::abs(wan.rows[i].value-yuan.rows[i].value)<0.000001);
        // Unknown/missing values cannot silently become a zero calculation.
        request.values.remove(s.fields.first().id); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
        for(const SmartTaxField& f : s.fields) {
            request=Example(s.id); request.values[f.id]=std::numeric_limits<double>::quiet_NaN(); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            request.values[f.id]=std::numeric_limits<double>::infinity(); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
            if(f.kind==SmartTaxField::Choice) { request.values[f.id]=999; QVERIFY(!SmartTaxEngine::Calculate(request).ok); }
        }
    }
    qInfo("Exercised %d scenario contracts, amount units and invalid inputs",ids.size());
}

void SmartTaxTest::dialogOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json")); QVERIFY(file.open(QIODevice::ReadOnly));
    QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array(); QVERIFY(cases.size()>2000);
    for(int i=0;i<cases.size();++i) {
        const QJsonObject c=cases[i].toObject(), input=c["input"].toObject(), expected=c["output"].toObject();
        SmartTaxRequest request=Example(c["scenario"].toString());
        for(auto it=input.begin();it!=input.end();++it) request.values[it.key()]=it.value().toDouble();
        SmartTaxResult r=SmartTaxEngine::Calculate(request); QVERIFY2(r.ok,qPrintable(request.scenarioId+": "+r.error));
        for(auto it=expected.begin();it!=expected.end();++it)
            QVERIFY2(std::abs(Value(r,it.key())-it.value().toDouble())<0.000001,
                qPrintable(request.scenarioId+" case "+QString::number(i)+" field "+it.key()+" actual "+QString::number(Value(r,it.key()),'g',17)+" expected "+QString::number(it.value().toDouble(),'g',17)));
    }
    qInfo("Compared %d original dialog cases",cases.size());
}

void SmartTaxTest::calculationExamples()
{
    SmartTaxRequest request=Example("salary-bonus");
    request.values["salary"]=20000; request.values["social"]=2000; request.values["fund"]=1000;
    request.values["special"]=2000; request.values["bonus"]=36000;
    SmartTaxResult r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok);
    QCOMPARE(Value(r,"salaryTax"),9480.0); QCOMPARE(Value(r,"separate"),10560.0); QCOMPARE(Value(r,"merged"),14280.0);
    request.values["salary"]=1000; request.values["social"]=0; request.values["fund"]=0; request.values["special"]=0;
    r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok); QCOMPARE(Value(r,"merged"),0.0); QCOMPARE(Value(r,"tax"),0.0);
    request=Example("invoice-general"); request.values["gross"]=113000; request.values["cost"]=56500;
    r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok);
    QCOMPARE(Value(r,"outputVat"),13000.0); QCOMPARE(Value(r,"credit"),6500.0);
    QCOMPARE(Value(r,"surcharge"),780.0); QVERIFY(std::abs(Value(r,"stamp")-50.85)<0.000001);
    QVERIFY(std::abs(Value(r,"taxable")-49169.15)<0.000001);
    request=Example("vat-cost"); request.values["gross"]=113000;
    r=SmartTaxEngine::Calculate(request); QCOMPARE(Value(r,"sales"),100000.0); QCOMPARE(Value(r,"credit"),10000.0);
    request=Example("business-income"); request.values["taxable"]=2000000;
    r=SmartTaxEngine::Calculate(request); QCOMPARE(Value(r,"tax"),317250.0);
    request.values["taxable"]=3000000; r=SmartTaxEngine::Calculate(request); QCOMPARE(Value(r,"tax"),667250.0);
}

void SmartTaxTest::boundaryAndValidation()
{
    SmartTaxRequest request=Example("salary"); request.values["salary"]=0;
    QVERIFY(SmartTaxEngine::Calculate(request).ok); QCOMPARE(Value(SmartTaxEngine::Calculate(request),"tax"),0.0);
    request.values["salary"]=-1; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["salary"]=1.001; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("salary"); request.values["months"]=0; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["months"]=1.5; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.values["months"]=13; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("labor"); request.values["gross"]=1009.99; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),0.0);
    request.values["gross"]=1010; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),10.0);
    request=Example("invoice-small"); request.values["gross"]=302999.99; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),0.0);
    request.values["gross"]=303000; QCOMPARE(Value(SmartTaxEngine::Calculate(request),"vat"),0.0); // original double division is just below 300000
    request.values["gross"]=303000.01; QVERIFY(Value(SmartTaxEngine::Calculate(request),"vat")>3000);
    request=Example("invoice-general"); request.values["cost"]=200000;
    SmartTaxResult r=SmartTaxEngine::Calculate(request); QVERIFY(r.ok); QVERIFY(Value(r,"vat")<0); QVERIFY(!r.notes.isEmpty());
    request=Example("allocation"); request.values["gross"]=10000; request.values["deductions"]=60000;
    QVERIFY(!SmartTaxEngine::Calculate(request).ok); // original rounding does not conserve this budget
    request=Example("allocation"); request.values["gross"]=10000001; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("corporate-income"); request.values["taxable"]=-10;
    QCOMPARE(Value(SmartTaxEngine::Calculate(request),"tax"),0.0);
    request.values["incomeRate"]=5; request.values["taxable"]=3000000; QVERIFY(SmartTaxEngine::Calculate(request).ok);
    request.values["taxable"]=3000000.01; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request=Example("vat-sales"); request.values["burden"]=13; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.unit=static_cast<SmartTaxRequest::Unit>(55); QVERIFY(!SmartTaxEngine::Calculate(request).ok);
    request.scenarioId="missing"; QVERIFY(!SmartTaxEngine::Calculate(request).ok);
}

void SmartTaxTest::uiLifecycleAndCapture()
{
    MainWindow window;
    QListWidget* nav=window.findChild<QListWidget*>("moduleList"); QVERIFY(nav); QCOMPARE(nav->count(),3);
    nav->setCurrentRow(2); window.show(); QTest::qWait(50);
    SmartTaxWorkspace* workspace=window.findChild<SmartTaxWorkspace*>(); QVERIFY(workspace);
    auto input=[&](QString id) { return workspace->findChild<QLineEdit*>("smartTaxInput_"+id); };
    QPushButton* calculate=workspace->findChild<QPushButton*>("primaryButton"); QVERIFY(calculate);
    QPushButton* save=workspace->findChild<QPushButton*>("smartTaxExport"); QVERIFY(save); QVERIFY(!save->isEnabled());
    QTemporaryDir exportDirectory; QVERIFY(exportDirectory.isValid());
    const QString exportPath=exportDirectory.filePath(QStringLiteral("智能算税.html"));
    QString exportError;
    QVERIFY(!workspace->SaveResult(exportPath,&exportError)); QVERIFY(!QFile::exists(exportPath));
    calculate->click(); QVERIFY(workspace->ResultHtml().isEmpty()); // blank is not zero
    input("salary")->setText("10000"); calculate->click(); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(save->isEnabled()); QVERIFY(workspace->ResultHtml().contains("3,480.00"));
    QVERIFY(workspace->SaveResult(exportPath,&exportError));
    QFile exported(exportPath); QVERIFY(exported.open(QIODevice::ReadOnly));
    QCOMPARE(exported.readAll(),workspace->ResultHtml().toUtf8()); exported.close();
    QVERIFY(!workspace->SaveResult(exportDirectory.filePath("missing/fail.html"),&exportError));
    input("salary")->setText("12000"); QVERIFY(workspace->ResultHtml().isEmpty()); QVERIFY(!save->isEnabled());
    QVERIFY(!workspace->SaveResult(exportPath,&exportError));
    // Change while the completion signal is queued: old result must never publish.
    calculate->click(); input("salary")->setText("20000"); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty()); QVERIFY(!save->isEnabled());
    QComboBox* unit=workspace->findChild<QComboBox*>("smartTaxUnit"); unit->setCurrentIndex(1);
    QCOMPARE(input("salary")->text().toDouble(),2.0);
    calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY(save->isEnabled());
    QString wan=workspace->ResultHtml(); unit->setCurrentIndex(0); QCOMPARE(input("salary")->text().toDouble(),20000.0);
    calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY(save->isEnabled());
    QVERIFY(wan.contains("19,080.00")); QVERIFY(workspace->ResultHtml().contains("19,080.00"));
    input("salary")->setText("0.001"); unit->setCurrentIndex(1);
    QCOMPARE(unit->currentIndex(),0); QCOMPARE(input("salary")->text(),QString("0.001"));
    input("salary")->setText("<script>bad</script>"); calculate->click(); QVERIFY(workspace->ResultHtml().isEmpty());
    QComboBox* scenario=workspace->findChild<QComboBox*>("smartTaxScenario"); QVERIFY(scenario);
    scenario->setCurrentIndex(scenario->findData("salary-bonus"));
    input("salary")->setText("20000"); input("social")->setText("2000"); input("fund")->setText("1000");
    input("special")->setText("2000"); input("bonus")->setText("36000");
    calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY(save->isEnabled());
    nav->setCurrentRow(0); nav->setCurrentRow(2); QVERIFY(save->isEnabled());
    const QString capture=QDir::current().filePath("capture"); QDir().mkpath(capture);
    window.resize(1360,860); QTest::qWait(50); QVERIFY(window.grab().save(capture+"/smart-tax-1360.png"));
    window.resize(1120,720); QTest::qWait(50); QVERIFY(window.grab().save(capture+"/smart-tax-1120.png"));
    QVERIFY(workspace->SaveResult(capture+"/smart-tax-example.html",&exportError));
    // Every registered scenario must have its inputs and produce a result from the visible form.
    for(const SmartTaxScenario& s : SmartTaxEngine::Scenarios()) {
        scenario->setCurrentIndex(scenario->findData(s.id)); SmartTaxRequest example=Example(s.id);
        for(const SmartTaxField& f : s.fields) {
            QWidget* field=workspace->findChild<QWidget*>("smartTaxInput_"+f.id); QVERIFY(field);
            if(QLineEdit* edit=qobject_cast<QLineEdit*>(field)) edit->setText(QString::number(example.values[f.id],'f',2));
        }
        if(s.id=="equity-structure") {
            QTableWidget* table=workspace->findChild<QTableWidget*>("smartTaxShareholders"); QVERIFY(table);
            qobject_cast<QLineEdit*>(table->cellWidget(0,1))->setText("60");
            qobject_cast<QLineEdit*>(table->cellWidget(1,1))->setText("40");
        }
        calculate->click(); QTRY_VERIFY(calculate->isEnabled()); QVERIFY2(save->isEnabled(),qPrintable(s.id));
        QScrollArea* page=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
        QVERIFY(page); QVERIFY2(workspace->width()<=page->viewport()->width(),qPrintable(s.id+" horizontal clipping"));
        if(s.id=="equity-structure" || s.id=="company-closure") {
            QTest::qWait(30); QVERIFY(window.grab().save(capture+"/"+s.id+"-1120.png"));
            QVERIFY(workspace->SaveResult(capture+"/"+s.id+".html",&exportError));
            QPushButton* open=workspace->findChild<QPushButton*>("smartTaxOpenReport"); QVERIFY(open && open->isEnabled());
        }
        if(s.id=="property-rental") {
            QTest::qWait(20); QVERIFY(window.grab().save(capture+"/property-rental-1120-top.png"));
            QScrollArea* scroll=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());
            QVERIFY(scroll); scroll->ensureWidgetVisible(save,0,20); QTest::qWait(20);
            QVERIFY(window.grab().save(capture+"/property-rental-1120-bottom.png"));
        }
    }
    scenario->setCurrentIndex(scenario->findData("allocation")); input("gross")->setText("10000000"); input("deductions")->setText("60000");
    calculate->click(); scenario->setCurrentIndex(scenario->findData("bonus")); QTRY_VERIFY(calculate->isEnabled());
    QVERIFY(workspace->ResultHtml().isEmpty());
}

void SmartTaxTest::reportSourceOracle()
{
    QFile input(QFINDTESTDATA("smart-tax-reports/cases.json")), baseline(QFINDTESTDATA("smart-tax-reports/oracle.json"));
    QVERIFY(input.open(QIODevice::ReadOnly)); QVERIFY(baseline.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(input.readAll()).array(), oracle=QJsonDocument::fromJson(baseline.readAll()).array();
    QCOMPARE(cases.size(),oracle.size()); QCOMPARE(cases.size(),269);
    const QString output=QDir::current().filePath("report-oracle-output"); QVERIFY(QDir().mkpath(output));
    auto hash=[](QString text) { return QString::fromLatin1(QCryptographicHash::hash(text.trimmed().toUtf8(),QCryptographicHash::Sha256).toHex()); };
    const char* keys[]={"cash","receivables","inventory","fixedAssets","intangibles","otherReceivables","shortLoans","longLoans",
        "payables","payroll","taxPayable","otherPayables","capital","capitalReserve","surplusReserve","retainedProfit","totalAssets","totalLiabilities"};
    for(int n=0;n<cases.size();++n) {
        const QJsonObject c=cases[n].toObject(), expected=oracle[n].toObject(); const QString id=c["id"].toString();
        QString charts,body,error; bool ok=false; SmartTaxRequest request;
        if(c["kind"]=="equity") {
            request=Example("equity-structure"); request.shareholders.clear(); request.values["targetType"]=c["companyRules"].toBool()?0:1;
            vector<COLLIDES_IMAGE_INFO> owners; vector<int> indices;
            for(const QJsonValue& value:c["owners"].toArray()) {
                const QJsonObject o=value.toObject(); COLLIDES_IMAGE_INFO item;
                item.eGDType=static_cast<ENUM_GD_TYPE>(o["type"].toInt()); item.dbl=o["share"].toDouble(); item.bGP=o["gp"].toBool();
                item.nIndex=owners.size(); indices.push_back(owners.size()); owners.push_back(item);
                SmartTaxRequest::Shareholder owner; owner.type=item.eGDType; owner.share=item.dbl; owner.generalPartner=item.bGP; request.shareholders<<owner;
            }
            HistoricalEquitySource source; ok=source.GenerateReport(owners,indices,c["companyRules"].toBool(),charts,body,error);
        } else {
            request=Example("company-closure"); QJsonArray values=c["balances"].toArray(); double b[18];
            for(int i=0;i<18;++i) { b[i]=values[i].toDouble(); request.values[keys[i]]=b[i]; }
            request.values["taxpayer"]=c["taxpayer"].toInt(); request.values["enterprise"]=c["enterprise"].toInt(); request.values["region"]=c["region"].toInt();
            HistoricalClosureSource source;
            ok=source.GenerateReport(b[0],b[1],b[2],b[3],b[4],b[5],b[6],b[7],b[8],b[9],b[10],b[11],b[12],b[13],b[14],b[15],b[16],b[17],
                static_cast<ENUM_CWBB_QYLX>(c["taxpayer"].toInt()),static_cast<ENUM_CWBB_QYSX>(c["enterprise"].toInt()),
                static_cast<ENUM_CWBB_DQ>(c["region"].toInt()),charts,body,error);
        }
        QVERIFY2(ok,qPrintable(id+": "+error));
        QString normalized=charts; normalized.replace(QRegularExpression("#[0-9a-fA-F]{6}"),"#RANDOM");
        QVERIFY2(hash(normalized)==expected["chartsSha256"].toString(),qPrintable(id+" chart notation differs"));
        QVERIFY2(hash(body)==expected["templateSha256"].toString(),qPrintable(id+" template differs"));
        QFile schema(":/historical/historical-chart-schema.json"); QVERIFY(schema.open(QIODevice::ReadOnly));
        QList<HistoricalChart> compiled; QMap<QString,QString> fragments; QString expanded;
        QVERIFY2(HistoricalChartCompiler::Compile(charts,schema.readAll(),compiled,fragments,error),qPrintable(id+": "+error));
        QVERIFY2(HistoricalHtmlRenderer::ExpandTemplate(body,fragments,expanded,error),qPrintable(id+": "+error));
        QJsonArray options; for(const HistoricalChart& chart:compiled) options<<QJsonObject::fromVariantMap(chart.option);
        QFile evidence(output+"/"+id+".json"); QVERIFY(evidence.open(QIODevice::WriteOnly));
        evidence.write(QJsonDocument(QJsonObject{{"id",id},{"options",options},{"expandedTemplate",expanded}}).toJson(QJsonDocument::Compact));
        if(c["kind"]=="equity" || (request.values["totalAssets"]>0 && request.values["totalLiabilities"]>0)) {
            const SmartTaxResult result=SmartTaxEngine::Calculate(request); QVERIFY2(result.ok,qPrintable(id+": "+result.error));
            QVERIFY(!result.reportHtml.isEmpty());
            QFile report(output+"/"+id+".html"); QVERIFY(report.open(QIODevice::WriteOnly)); report.write(result.reportHtml.toUtf8());
        }
    }
    qInfo("Compared 269 independently generated equity/closure report templates and chart programs");
}

void SmartTaxTest::reportValidation()
{
    SmartTaxRequest r=Example("equity-structure");
    r.shareholders[0].share=33.33; r.shareholders[1].share=66.67; QVERIFY(SmartTaxEngine::Calculate(r).ok);
    r.shareholders[0].share=33.331; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r.shareholders[0].share=0; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r.shareholders[0].share=std::numeric_limits<double>::quiet_NaN(); QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("equity-structure"); r.shareholders[0].type=4; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("equity-structure"); r.shareholders.clear(); QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("equity-structure"); r.values["targetType"]=1;
    QVERIFY(!SmartTaxEngine::Calculate(r).notes.isEmpty());
    r.shareholders[0].generalPartner=true; QVERIFY(SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["totalLiabilities"]=0; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["cash"]=-0.01; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["cash"]=10000000.01; QVERIFY(!SmartTaxEngine::Calculate(r).ok);
    r=Example("company-closure"); r.values["receivables"]=-10; QVERIFY(SmartTaxEngine::Calculate(r).ok);
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv); app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss"); if(style.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(style.readAll()));
    SmartTaxTest test; return QTest::qExec(&test,argc,argv);
}
#include "smart-tax-test.moc"
