#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include "smarttaxengine.h"
#include "workauthorization.h"
#include <QtTest>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QCryptographicHash>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTextDocumentFragment>
#include <QTimer>
#include <QToolButton>

namespace {
SmartTaxScenario Scenario() {
    for(const auto& s:SmartTaxEngine::Scenarios())if(s.id=="property-sale")return s;
    return {};
}
QJsonArray Fixtures() {
    QFile file(QFINDTESTDATA("smart-tax-restoration/dialog-oracle.json"));
    if(!file.open(QIODevice::ReadOnly))return {};
    QJsonArray fixtures;
    for(const auto& value:QJsonDocument::fromJson(file.readAll()).array())
        if(value.toObject().value("scenario").toString()=="property-sale")fixtures.append(value);
    return fixtures;
}
SmartTaxRequest Request(const QJsonObject& input,int unit) {
    SmartTaxRequest request;request.scenarioId="property-sale";request.unit=SmartTaxRequest::Unit(unit);
    for(const auto& f:Scenario().fields)
        request.values[f.id]=input.value(f.id).toDouble()/(unit==1 && f.kind==SmartTaxField::Money?10000:1);
    return request;
}
QString Narrative(const QString& detail) {
    const int start=detail.indexOf("'>")+2;
    return detail.mid(start,detail.size()-start-6);
}
QString Text(QString html) {
    html.remove(QStringLiteral("<h3>原版计算过程与说明</h3>"));
    return QTextDocumentFragment::fromHtml(html).toPlainText().simplified();
}
void Fill(SmartTaxWorkspace* workspace,const SmartTaxRequest& request,bool preserveAsOfDate=false) {
    workspace->findChild<QComboBox*>("smartTaxUnit")->setCurrentIndex(int(request.unit));
    for(const auto& f:Scenario().fields) {
        if(preserveAsOfDate && f.id=="asOfDate")continue;
        auto widget=workspace->findChild<QWidget*>("smartTaxInput_"+f.id);
        const double value=request.values.value(f.id);
        if(auto choice=qobject_cast<QComboBox*>(widget))choice->setCurrentIndex(choice->findData(value));
        else if(auto date=qobject_cast<QDateEdit*>(widget))date->setDate(QDate::fromString(QString::number(int(value)),"yyyyMMdd"));
        else if(auto edit=qobject_cast<QLineEdit*>(widget))edit->setText(QString::number(value,'f',request.unit==SmartTaxRequest::Yuan?2:6));
    }
}
}

class PropertySaleTest : public QObject {
    Q_OBJECT
private slots:
    void originalFixturesAndUnits() {
        const auto fixtures=Fixtures();QCOMPARE(fixtures.size(),150);
        for(int unit=0;unit<2;++unit)for(const auto& value:fixtures) {
            const auto c=value.toObject();const auto result=SmartTaxEngine::Calculate(Request(c["input"].toObject(),unit));
            QCOMPARE(result.error,c["error"].toString());QVERIFY(result.ok);
            QCOMPARE(QString::fromLatin1(QCryptographicHash::hash(Narrative(result.detailHtml).toUtf8(),QCryptographicHash::Sha256).toHex()),c["sha256"].toString());
        }
        qInfo("Verified 150 frozen property-sale narratives in yuan and ten-thousand-yuan units (300 comparisons)");
    }
    void completeResults_data() {
        QTest::addColumn<QSize>("size");
        QTest::newRow("minimum")<<QSize(1248,828);
        QTest::newRow("larger")<<QSize(1360,860);
    }
    void completeResults() {
        QFETCH(QSize,size);
        MainWindow window;window.resize(size);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("property-sale"));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");
        QTemporaryDir directory;QVERIFY(directory.isValid());
        const auto fixtures=Fixtures();QCOMPARE(fixtures.size(),150);
        int cases=0;
        for(int unit=0;unit<2;++unit)for(const auto& value:fixtures) {
            const auto request=Request(value.toObject()["input"].toObject(),unit);
            const auto oracle=SmartTaxEngine::Calculate(request);QVERIFY(oracle.ok);
            Fill(workspace,request);calculate->click();
            QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),10000);
            QVERIFY(!workspace->ResultHtml().isEmpty());
            QCOMPARE(browser->toPlainText().simplified(),Text(oracle.detailHtml));
            QVERIFY(workspace->ResultHtml().contains(oracle.detailHtml));
            QVERIFY(browser->toPlainText().contains(QStringLiteral("年城镇土地使用税")));
            QVERIFY(browser->document()->size().height()<=browser->viewport()->height());
            QVERIFY(browser->document()->idealWidth()<=browser->viewport()->width());
            QCOMPARE(browser->verticalScrollBar()->maximum(),0);
            QCOMPARE(browser->horizontalScrollBar()->maximum(),0);
            for(const char* name:{"smartTaxScrollArea","smartTaxFormScroll"}) {
                auto scroll=window.findChild<QScrollArea*>(name);QVERIFY(scroll);
                QCOMPARE(scroll->verticalScrollBar()->maximum(),0);QCOMPARE(scroll->horizontalScrollBar()->maximum(),0);
            }
            QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
            // Keep each fixture's independent export. Rapidly replacing one Windows
            // path hundreds of times has a separate, retained QSaveFile stress repro.
            const QString filename=directory.filePath(QString("complete-%1.html").arg(cases));QString error;
            QVERIFY2(workspace->SaveResult(filename,&error),qPrintable(error));
            QFile saved(filename);QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
            ++cases;
        }
        // Preserve ordinary overwrite coverage as well as all 300 individual files.
        const QString overwrite=directory.filePath("complete-0.html");QString error;
        QVERIFY2(workspace->SaveResult(overwrite,&error),qPrintable(error));
        QFile saved(overwrite);QVERIFY(saved.open(QIODevice::ReadOnly));QCOMPARE(saved.readAll(),workspace->ResultHtml().toUtf8());
        qInfo()<<"Complete source paragraphs, saved UTF-8 and viewport fit:"<<cases<<"cases at"<<size;
    }
    void controlsExtrasAndNavigation() {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("property-sale"));
        for(auto button:workspace->findChildren<QToolButton*>())
            QVERIFY(!button->objectName().startsWith("smartTaxFieldHelp_"));
        auto asOf=workspace->findChild<QDateEdit*>("smartTaxInput_asOfDate");QVERIFY(asOf);
        QCOMPARE(asOf->date(),QDate::currentDate());
        QVERIFY(!asOf->isVisible());
        Fill(workspace,Request(Fixtures().first().toObject()["input"].toObject(),0));
        auto type=workspace->findChild<QComboBox*>("smartTaxInput_propertyType");
        auto only=workspace->findChild<QComboBox*>("smartTaxInput_onlyHome");
        auto residential=workspace->findChild<QRadioButton*>("propertySaleResidential");
        auto nonResidential=workspace->findChild<QRadioButton*>("propertySaleNonResidential");
        auto checked=workspace->findChild<QCheckBox*>("propertySaleOnlyHome");
        QTRY_VERIFY(residential->isVisible());QVERIFY(!type->isVisible() && !only->isVisible());
        QTest::mouseClick(nonResidential,Qt::LeftButton);QCOMPARE(type->currentData().toInt(),1);
        QVERIFY(!residential->isChecked() && nonResidential->isChecked());
        auto mainDeed=workspace->findChild<QLineEdit*>("smartTaxInput_deedTax");QVERIFY(mainDeed->isVisible());
        QVERIFY(!workspace->findChild<QDialog*>("smartTaxPropertySaleExtrasDialog")->isAncestorOf(mainDeed));
        QTest::mouseClick(residential,Qt::LeftButton);QCOMPARE(type->currentData().toInt(),0);
        QVERIFY(!mainDeed->isVisible());
        QTest::mouseClick(checked,Qt::LeftButton);QCOMPARE(only->currentData().toInt(),1);
        QTest::mouseClick(checked,Qt::LeftButton);QCOMPARE(only->currentData().toInt(),0);
        auto extras=workspace->findChild<QDialog*>("smartTaxPropertySaleExtrasDialog");
        QVERIFY(!extras->isAncestorOf(asOf));
        auto deed=workspace->findChild<QLineEdit*>("smartTaxInput_deedTax");
        const QString original=deed->text();auto buttons=extras->findChild<QDialogButtonBox*>();QVERIFY(buttons);
        for(bool accept:{false,true}) {
            QTimer::singleShot(0,extras,[=](){deed->setText("12345.67");buttons->button(accept?QDialogButtonBox::Ok:QDialogButtonBox::Cancel)->click();});
            workspace->findChild<QPushButton*>("smartTaxExtraFields")->click();
            QCOMPARE(deed->text(),accept?QStringLiteral("12345.67"):original);
        }
        extras->show();QTest::qWait(20);QCOMPARE(deed->text(),QStringLiteral("12345.67"));
        QCOMPARE(extras->size(),QSize(650,165));
        auto rate=workspace->findChild<QLineEdit*>("smartTaxInput_assessedRate");QVERIFY(rate);
        QVERIFY(extras->isAncestorOf(deed));QVERIFY(extras->isAncestorOf(rate));
        QVERIFY(deed->isVisible() && rate->isVisible());
        auto deedCell=workspace->findChild<QWidget*>("smartTaxField_deedTax");
        auto rateCell=workspace->findChild<QWidget*>("smartTaxField_assessedRate");
        QVERIFY(deedCell && rateCell);
        QVERIFY(extras->rect().contains(deedCell->geometry()));
        QVERIFY(extras->rect().contains(rateCell->geometry()));
        QVERIFY(extras->rect().contains(buttons->geometry()));
        deed->setText("999");extras->close();QCOMPARE(deed->text(),QStringLiteral("12345.67"));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");unit->setCurrentIndex(1);
        QCOMPARE(workspace->findChild<QLabel*>("propertySaleUnit_salePrice")->text(),QStringLiteral("万元"));
        const QString sale=workspace->findChild<QLineEdit*>("smartTaxInput_salePrice")->text();
        for(const QString& other:{"intermediary","salary","home"}) {
            if(other=="home")workspace->ShowHome();else QVERIFY(workspace->OpenScenario(other));
            QVERIFY(workspace->ResultHtml().isEmpty());
            if(other=="intermediary")QVERIFY(!workspace->findChild<QWidget*>("smartTaxPropertySaleCommon"));
            QVERIFY(workspace->OpenScenario("property-sale"));
            QCOMPARE(unit->currentIndex(),1);
            const auto returnedDates=workspace->findChildren<QDateEdit*>("smartTaxInput_asOfDate");
            QCOMPARE(returnedDates.size(),1);
            auto returnedAsOf=returnedDates.first();QVERIFY(returnedAsOf);
            QCOMPARE(returnedAsOf->date(),QDate::currentDate());
            QVERIFY(!returnedAsOf->isVisible());
            QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_salePrice")->text(),sale);
            QCOMPARE(workspace->findChild<QLineEdit*>("smartTaxInput_deedTax")->text(),QStringLiteral("1.234567"));
            QVERIFY(workspace->ResultHtml().isEmpty());
        }
        unit->setCurrentIndex(0);
        SmartTaxRequest autoDate=Request(Fixtures().first().toObject()["input"].toObject(),0);
        autoDate.values["purchaseDate"]=QDate::currentDate().addYears(-2).addDays(-1).toString("yyyyMMdd").toDouble();
        autoDate.values["asOfDate"]=QDate::currentDate().toString("yyyyMMdd").toDouble();
        const auto expected=SmartTaxEngine::Calculate(autoDate);QVERIFY(expected.ok);
        Fill(workspace,autoDate,true);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(!workspace->ResultHtml().isEmpty(),10000);
        auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");QVERIFY(browser);
        QCOMPARE(browser->toPlainText().simplified(),Text(expected.detailHtml));
    }
    void invalidationErrorsAndAuthorization() {
        MainWindow window;window.resize(1248,828);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace->OpenScenario("property-sale"));
        const auto request=Request(Fixtures().first().toObject()["input"].toObject(),0);Fill(workspace,request);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        auto browser=workspace->findChild<QTextBrowser*>("smartTaxResult");
        calculate->click();QTRY_VERIFY(calculate->isEnabled());QVERIFY(!workspace->ResultHtml().isEmpty());
        auto sale=workspace->findChild<QLineEdit*>("smartTaxInput_salePrice");sale->setText("bad");
        QVERIFY(workspace->ResultHtml().isEmpty());calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(browser->toPlainText().isEmpty());
        for(const QString& text:{QStringLiteral("0"),QStringLiteral("-1"),QStringLiteral("1000000001")}) {
            Fill(workspace,request);sale->setText(text);
            SmartTaxRequest invalid=request;invalid.values["salePrice"]=text.toDouble();
            const auto expected=SmartTaxEngine::Calculate(invalid);QVERIFY(!expected.ok);
            calculate->click();QTRY_VERIFY(calculate->isEnabled());
            QVERIFY(workspace->ResultHtml().isEmpty());QCOMPARE(browser->accessibleDescription(),expected.error);
        }
        Fill(workspace,request);calculate->click();sale->setText("2100000");
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        Fill(workspace,request);calculate->click();QTRY_VERIFY(calculate->isEnabled());
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        Fill(workspace,request);calculate->click();QVERIFY(workspace->OpenScenario("intermediary"));
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("property-sale"));Fill(workspace,request);
        WorkAuthorization authorization;workspace->SetAuthorization(&authorization);
        calculate->click();QVERIFY(workspace->ResultHtml().isEmpty());
        authorization.Grant({"smart-tax"},60000);calculate->click();authorization.Deny();
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());
        workspace->SetAuthorization(nullptr);
    }
};

int main(int argc,char** argv) {
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    PropertySaleTest test;return QTest::qExec(&test,argc,argv);
}
#include "property-sale-test.moc"
