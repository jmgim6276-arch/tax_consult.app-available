#include <QtTest>
#include <QComboBox>
#include <QLineEdit>
#include <QListWidget>
#include <QScrollArea>
#include <QScrollBar>
#include "mainwindow.h"
#include "smarttaxworkspace.h"

class NextModuleIntegrationTest : public QObject {
    Q_OBJECT
    QStringList Inputs(SmartTaxWorkspace* workspace) {
        QStringList values;
        for(auto edit:workspace->findChildren<QLineEdit*>())
            if(edit->isVisible() && !edit->objectName().isEmpty())
                values << edit->objectName()+"="+edit->text();
        values.sort();return values;
    }
private slots:
    void initTestCase() {
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void crossModuleRestore_data() {
        QTest::addColumn<QString>("a");QTest::addColumn<QString>("b");QTest::addColumn<QSize>("size");
        const QStringList ids={"individual-fixed","invoice-general","intermediary","property-sale",
            "retirement-age","pension","capital-assessment","individual-company","procurement",
            "vat-sales","invoice-uplift","property-rental","labor","vehicle-rental","affiliation",
            "loan-personal","vat-cost","vehicle-purchase","company-closure","internet-labor","capital-reduction"};
        for(const auto size:{QSize(1248,828),QSize(1360,860)})for(int i=0;i<ids.size();++i)
            QTest::newRow(qPrintable(ids[i]+"-"+QString::number(size.width()))) << ids[i] << ids[(i+1)%ids.size()] << size;
    }
    void crossModuleRestore() {
        QFETCH(QString,a);QFETCH(QString,b);QFETCH(QSize,size);
        MainWindow window;window.resize(size);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY2(workspace->OpenScenario(a),qPrintable(a));QTest::qWait(50);
        const auto inputs=Inputs(workspace);
        auto unit=workspace->findChild<QComboBox*>("smartTaxUnit");QVERIFY(unit);
        const bool unitVisible=unit->isVisible();const int unitIndex=unit->currentIndex();
        auto detail=workspace->findChild<QWidget*>("smartTaxDetail");QVERIFY(detail);
        const QString detailStyle=detail->styleSheet();
        QVERIFY2(workspace->OpenScenario(b),qPrintable(b));QTest::qWait(30);
        QVERIFY2(workspace->OpenScenario(a),qPrintable(a));QTest::qWait(50);
        QCOMPARE(window.size(),size);QCOMPARE(Inputs(workspace),inputs);
        QCOMPARE(unit->isVisible(),unitVisible);QCOMPARE(unit->currentIndex(),unitIndex);
        QCOMPARE(detail->styleSheet(),detailStyle);
        for(auto edit:workspace->findChildren<QLineEdit*>())if(edit->isVisible())
            QVERIFY2(window.rect().contains(QRect(edit->mapTo(&window,QPoint()),edit->size())),qPrintable(a+" input clipped "+edit->objectName()));
        auto outer=window.findChild<QScrollArea*>("smartTaxScrollArea");QVERIFY(outer);
        QCOMPARE(outer->horizontalScrollBar()->maximum(),0);
        QCOMPARE(outer->verticalScrollBar()->maximum(),0);
    }
};
QTEST_MAIN(NextModuleIntegrationTest)
#include "next-module-integration-test.moc"
