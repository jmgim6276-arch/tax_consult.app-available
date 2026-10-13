#include <QtTest>
#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QFile>
#include <QDir>
#include <QPushButton>
#include <QScrollArea>
#include <QTableWidget>
#include <QTemporaryDir>
#include "mainwindow.h"
#include "smarttaxworkspace.h"

class EquityReviewTest : public QObject
{
    Q_OBJECT
private slots:
    void initTestCase() {
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void currentMatrixBeforeConfirmation() {
        SmartTaxWorkspace workspace;
        QVERIFY(workspace.OpenScenario("equity-structure"));
        auto table=workspace.findChild<QTableWidget*>("smartTaxShareholders");
        auto confirm=workspace.findChild<QCheckBox*>("smartTaxOwnershipConfirmed");
        QVERIFY(confirm);
        auto share=[&](int row){return qobject_cast<QLineEdit*>(table->cellWidget(row,1));};
        share(0)->setText("60");share(1)->setText("40");
        QVERIFY(confirm->isEnabled());QVERIFY(!confirm->isChecked());
        QVERIFY(QMetaObject::invokeMethod(&workspace,"Calculate",Qt::DirectConnection));
        QVERIFY(workspace.ResultHtml().isEmpty());
        for(const QString& invalid:{"39.99","40.01","40.004","0","-1","nan",""}) {
            share(1)->setText(invalid);QVERIFY2(!confirm->isEnabled(),qPrintable(invalid));
            QVERIFY(workspace.ResultHtml().isEmpty());
        }
        share(1)->setText("40");confirm->setChecked(true);
        QVERIFY(QMetaObject::invokeMethod(&workspace,"Calculate",Qt::DirectConnection));
        QTRY_VERIFY(!workspace.ResultHtml().isEmpty());
        share(0)->setText("59");QVERIFY(workspace.ResultHtml().isEmpty());QVERIFY(!confirm->isChecked());
        QTemporaryDir directory;QString error;QVERIFY(!workspace.SaveResult(directory.filePath("old.html"),&error));
        share(1)->setText("41");confirm->setChecked(true);
        qobject_cast<QComboBox*>(table->cellWidget(0,0))->setCurrentIndex(1);
        QVERIFY(!confirm->isChecked());
    }
    void rolesAndRows() {
        QScrollArea page;page.setWidgetResizable(true);page.resize(900,700);
        auto widget=new SmartTaxWorkspace;page.setWidget(widget);SmartTaxWorkspace& workspace=*widget;
        QVERIFY(workspace.OpenScenario("equity-structure"));page.show();
        auto table=workspace.findChild<QTableWidget*>("smartTaxShareholders");
        auto confirm=workspace.findChild<QCheckBox*>("smartTaxOwnershipConfirmed");QVERIFY(confirm);
        auto target=workspace.findChild<QComboBox*>("smartTaxInput_targetType");
        auto share=[&](int row){return qobject_cast<QLineEdit*>(table->cellWidget(row,1));};
        share(0)->setText("60");share(1)->setText("40");confirm->setChecked(true);
        target->setCurrentIndex(target->findData(1));QVERIFY(!confirm->isChecked());QVERIFY(!table->isColumnHidden(2));
        QVERIFY(workspace.findChild<QLabel*>("smartTaxShareTotal")->text().contains("LP"));
        confirm->setChecked(true);qobject_cast<QComboBox*>(table->cellWidget(0,2))->setCurrentIndex(1);QVERIFY(!confirm->isChecked());
        target->setCurrentIndex(target->findData(0));QVERIFY(table->isColumnHidden(2));
        table->setCurrentCell(0,0);share(1)->setFocus();QTest::qWait(20);QCOMPARE(table->currentRow(),1);
        workspace.findChild<QPushButton*>("smartTaxRemoveShareholder")->click();QCOMPARE(table->rowCount(),1);QCOMPARE(share(0)->text(),QString("60"));
        share(0)->setText("100");QVERIFY(confirm->isEnabled());
        target->setCurrentIndex(target->findData(1));QVERIFY(!confirm->isEnabled());
        table->setCurrentCell(0,0);workspace.findChild<QPushButton*>("smartTaxRemoveShareholder")->click();QCOMPARE(table->rowCount(),0);QVERIFY(!confirm->isEnabled());
        auto add=workspace.findChild<QPushButton*>("smartTaxAddShareholder");for(int i=0;i<11;++i)add->click();QCOMPARE(table->rowCount(),10);
        for(int row=0;row<10;++row)share(row)->setText("10");QVERIFY(confirm->isEnabled());
    }
    void engineBoundaries() {
        SmartTaxRequest request;request.scenarioId="equity-structure";request.values["targetType"]=0;
        SmartTaxRequest::Shareholder first,second;first.share=60;second.share=40;request.shareholders<<first<<second;
        QVERIFY(SmartTaxEngine::Calculate(request).ok);
        for(double invalid:{39.99,40.01,40.004,0.0,-1.0}){request.shareholders[1].share=invalid;QVERIFY(!SmartTaxEngine::Calculate(request).ok);}
    }
    void mainWindowAndPendingResult() {
        MainWindow window;window.resize(1360,860);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        window.findChild<QListWidget*>("moduleList")->setCurrentRow(2);
        QVERIFY(workspace->OpenScenario("equity-structure"));
        auto table=workspace->findChild<QTableWidget*>("smartTaxShareholders");
        auto first=qobject_cast<QLineEdit*>(table->cellWidget(0,1));
        auto second=qobject_cast<QLineEdit*>(table->cellWidget(1,1));
        first->setText("60");second->setText("40");
        auto confirm=workspace->findChild<QCheckBox*>("smartTaxOwnershipConfirmed");QVERIFY(confirm);confirm->setChecked(true);
        QVERIFY(QMetaObject::invokeMethod(workspace,"ShowCategories",Qt::DirectConnection));
        QVERIFY(workspace->OpenScenario("equity-structure"));QVERIFY(confirm->isChecked());QCOMPARE(first->text(),QString("60"));
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");QVERIFY(calculate);
        calculate->click();QVERIFY(!calculate->isEnabled());first->setText("59");
        QTRY_VERIFY(calculate->isEnabled());QVERIFY(workspace->ResultHtml().isEmpty());QVERIFY(!confirm->isChecked());
        first->setText("60");confirm->setChecked(true);calculate->click();QTRY_VERIFY(!workspace->ResultHtml().isEmpty());
        auto page=qobject_cast<QScrollArea*>(workspace->parentWidget()->parentWidget());QVERIFY(page);
        for(const QSize size:{QSize(1360,860),QSize(1120,720)}) {
            window.resize(size);QTest::qWait(40);QCOMPARE(window.size(),size);
            page->ensureWidgetVisible(confirm,20,20);QTest::qWait(30);
            QVERIFY(page->viewport()->rect().contains(QRect(confirm->mapTo(page->viewport(),QPoint()),confirm->size())));
            QVERIFY(workspace->width()<=page->viewport()->width());
            if(qEnvironmentVariableIsSet("SYY_CAPTURE_EQUITY")) {
                QDir().mkpath("capture");QVERIFY(window.grab().save(QString("capture/equity-review-%1.png").arg(size.width())));
            }
        }
        confirm->setChecked(false);QVERIFY(workspace->ResultHtml().isEmpty());
    }
};
QTEST_MAIN(EquityReviewTest)
#include "equity-review-test.moc"
