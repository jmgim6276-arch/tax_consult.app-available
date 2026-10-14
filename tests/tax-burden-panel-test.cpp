#include <QtTest>
#include <QTextDocument>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "taxburdenpanel.h"
#include "mainwindow.h"
#include "smarttaxworkspace.h"
#include <QLineEdit>
#include <QComboBox>
#include <QScrollBar>
#include <QTextBrowser>
#include <QToolButton>
#include <QDir>
#include <QApplication>

class TaxBurdenPanelTest : public QObject {
    Q_OBJECT
private slots:
    void originalParagraphs();
    void originalOracle();
    void pageLifecycle();
};

void TaxBurdenPanelTest::originalParagraphs()
{
    SmartTaxRequest request;
    request.scenarioId="vat-sales";
    request.values={{"credit",100000},{"outputRate",13},{"burden",3}};
    QTextDocument document;
    document.setHtml(TaxBurdenUi::ResultHtml(SmartTaxEngine::Calculate(request),true));
    QCOMPARE(document.toPlainText(),QStringLiteral(
        "当月可开具的增值税发票不含税金额为：1000000.00 元\n"
        "= 100000.00 ÷ (13% - 3.00%)\n"
        "当月可开具的增值税发票价税合计为：1130000.00 元\n"
        "= 1000000.00 × (1 + 13%)"));
    request.scenarioId="vat-credit";request.values.insert("sales",1000000);
    document.setHtml(TaxBurdenUi::ResultHtml(SmartTaxEngine::Calculate(request),false));
    QCOMPARE(document.toPlainText(),QStringLiteral(
        "当月可抵扣的进项税额为：100000.00 元\n= 1000000.00 × (13% - 3.00%)"));
    request.values["burden"]=13;
    QVERIFY(TaxBurdenUi::ResultHtml(SmartTaxEngine::Calculate(request),false).isEmpty());
}

void TaxBurdenPanelTest::originalOracle()
{
    QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonArray cases=QJsonDocument::fromJson(file.readAll()).array();
    QMap<QString,int> counts;
    for (const QJsonValue& entry : cases) {
        const QJsonObject test=entry.toObject();
        const QString id=test.value("scenario").toString();
        if(id!="vat-sales" && id!="vat-credit")continue;
        SmartTaxRequest request;request.scenarioId=id;
        const QJsonObject inputs=test.value("input").toObject();
        for(auto it=inputs.begin();it!=inputs.end();++it)request.values.insert(it.key(),it.value().toDouble());
        const SmartTaxResult result=SmartTaxEngine::Calculate(request);
        QVERIFY2(result.ok,qPrintable(result.error));
        const QJsonObject expected=test.value("output").toObject();
        QMap<QString,double> actual;
        for(const SmartTaxRow& row:result.rows)actual.insert(row.id,row.value);
        for(auto it=expected.begin();it!=expected.end();++it) {
            QVERIFY(actual.contains(it.key()));
            const double oracle=it.value().toDouble();
            QVERIFY2(qAbs(actual.value(it.key())-oracle)<=qMax(1e-7,qAbs(oracle)*1e-10),qPrintable(it.key()));
        }
        QCOMPARE(actual.size(),expected.size()+1); // Engine also reports VAT, absent from the original dialog oracle.
        const double sales=id=="vat-sales"?expected.value("sales").toDouble():inputs.value("sales").toDouble();
        QCOMPARE(actual.value("vat"),sales*(inputs.value("burden").toDouble()/100.0));
        QTextDocument document;document.setHtml(TaxBurdenUi::ResultHtml(result,id=="vat-sales"));
        QCOMPARE(document.blockCount(),id=="vat-sales"?4:2);
        QVERIFY(!document.toPlainText().contains(QChar(0x2026)));
        ++counts[id];
    }
    QCOMPARE(counts.value("vat-sales"),108);
    QCOMPARE(counts.value("vat-credit"),108);
}

void TaxBurdenPanelTest::pageLifecycle()
{
    MainWindow window;window.show();
    auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
    const QString captures=QString::fromLocal8Bit(qgetenv("SYY_TAX_BURDEN_CAPTURE"));
    if(!captures.isEmpty())QVERIFY(QDir().mkpath(captures));
    for(const QSize size:{QSize(1248,828),QSize(1360,860)})for(const QString id:{QString("vat-sales"),QString("vat-credit")}) {
        window.resize(size);QVERIFY(workspace->OpenScenario(id));QTest::qWait(50);
        auto input=[workspace](const char* name){return workspace->findChild<QLineEdit*>(QString("smartTaxInput_")+name);};
        QVERIFY(input("credit") && input("sales") && input("burden") && input("creditBase"));
        input("credit")->setText("100000.00");input("sales")->setText("1000000.00");input("burden")->setText("3");
        input("creditBase")->setText("987654.32");
        auto rate=workspace->findChild<QComboBox*>("smartTaxInput_outputRate");QVERIFY(rate);
        rate->setCurrentIndex(rate->findData(13));
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit && !unit->isVisible());
        unit->setCurrentIndex(1);QCOMPARE(unit->currentIndex(),0);
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxBack")->isVisible());
        for(auto help:workspace->findChildren<QToolButton*>())if(help->isVisible())QVERIFY(help->text()!="?");
        auto primary=workspace->findChild<QTextBrowser*>("smartTaxResult");
        auto secondary=workspace->findChild<QTextBrowser*>("smartTaxDualResult");QVERIFY(primary && secondary);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        auto other=workspace->findChild<QPushButton*>("smartTaxDualCalculate");QVERIFY(calculate && other);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());const QString saved=workspace->ResultHtml();
        other->click();QTRY_COMPARE(primary->property("revealProgress").toInt(),100);
        QTRY_COMPARE(secondary->property("revealProgress").toInt(),100);
        QCOMPARE(workspace->ResultHtml(),saved);
        auto sales=id=="vat-sales"?primary:secondary;auto credit=id=="vat-credit"?primary:secondary;
        QVERIFY(sales->toPlainText().contains("1130000.00"));QVERIFY(sales->toPlainText().contains(QStringLiteral("× (1 + 13%)")));
        QVERIFY(credit->toPlainText().contains("100000.00"));
        QCOMPARE(sales->document()->blockCount(),4);QCOMPARE(credit->document()->blockCount(),2);
        for(auto browser:{sales,credit}) {
            QVERIFY2(browser->document()->size().height()<=browser->viewport()->height(),qPrintable(QString("document %1 viewport %2").arg(browser->document()->size().height()).arg(browser->viewport()->height())));
            QVERIFY(window.rect().contains(QRect(browser->mapTo(&window,QPoint()),browser->size())));
        }
        for(auto area:workspace->findChildren<QAbstractScrollArea*>())if(area->isVisible()) {
            QCOMPARE(area->verticalScrollBar()->maximum(),0);QCOMPARE(area->horizontalScrollBar()->maximum(),0);
        }
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxOpenReport")->isVisible());
        QVERIFY(!workspace->findChild<QPushButton*>("smartTaxDualOpenReport")->isVisible());
        if(!captures.isEmpty())QVERIFY(window.grab().save(captures+QString("/%1-%2x%3.png").arg(id).arg(size.width()).arg(size.height())));
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
        QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!secondary->toPlainText().isEmpty());
        input("burden")->setText("13");other->click();
        QVERIFY(!secondary->toPlainText().contains("100000.00"));
        input("burden")->setText("3");calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        QVERIFY(workspace->OpenScenario("salary"));
        QVERIFY(workspace->OpenScenario(id));QTest::qWait(30);
        QCOMPARE(input("creditBase")->text(),QString("987654.32"));
        QCOMPARE(input("credit")->text(),QString("100000.00"));
        QCOMPARE(input("sales")->text(),QString("1000000.00"));
        QVERIFY(workspace->ResultHtml().isEmpty());
    }
}

int main(int argc,char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc,argv);app.setStyle("Fusion");app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");if(style.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(style.readAll()));
    TaxBurdenPanelTest test;return QTest::qExec(&test,argc,argv);
}
#include "tax-burden-panel-test.moc"
