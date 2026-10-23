#include <QtTest>
#include <QComboBox>
#include <QDesktopServices>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QLineEdit>
#include <QMessageBox>
#include <QMimeData>
#include <QPushButton>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTimer>
#include "mainwindow.h"
#include "smarttaxworkspace.h"

class EquityReportAutoOpenTest : public QObject
{
    Q_OBJECT
    QList<QUrl> opened;

    void AddOwners(SmartTaxWorkspace* workspace) {
        const auto ownerSlots=workspace->findChildren<QPushButton*>("smartTaxEquitySlot");
        QCOMPARE(ownerSlots.size(),10);
        for(int index=0;index<2;++index) {
            QMimeData data;data.setData("application/x-smart-tax-equity-kind",QByteArray::number(index));
            QDragEnterEvent enter(ownerSlots[index]->rect().center(),Qt::CopyAction,&data,Qt::LeftButton,Qt::NoModifier);
            QApplication::sendEvent(ownerSlots[index],&enter);QVERIFY(enter.isAccepted());
            QDropEvent drop(ownerSlots[index]->rect().center(),Qt::CopyAction,&data,Qt::LeftButton,Qt::NoModifier);
            QApplication::sendEvent(ownerSlots[index],&drop);QVERIFY(drop.isAccepted());
        }
        auto table=workspace->findChild<QTableWidget*>("smartTaxShareholders");
        QCOMPARE(table->rowCount(),2);
        qobject_cast<QLineEdit*>(table->cellWidget(0,1))->setText("60");
        qobject_cast<QLineEdit*>(table->cellWidget(1,1))->setText("40");
    }
    void CheckOpened(SmartTaxWorkspace* workspace,int count) {
        QCOMPARE(opened.size(),count);
        QVERIFY(opened.last().isLocalFile());
        QFile report(opened.last().toLocalFile());QVERIFY(report.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(report.readAll()),workspace->ResultHtml());
        QVERIFY(workspace->ResultHtml().contains("<html",Qt::CaseInsensitive));
    }
public slots:
    void Capture(const QUrl& url) {opened<<url;}
private slots:
    void initTestCase() {
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void init() {opened.clear();QDesktopServices::setUrlHandler("file",this,"Capture");}
    void cleanup() {QDesktopServices::unsetUrlHandler("file");}
    void successfulReport_data() {
        QTest::addColumn<QSize>("size");
        QTest::newRow("1248x828")<<QSize(1248,828);
        QTest::newRow("1360x860")<<QSize(1360,860);
    }
    void successfulReport() {
        QFETCH(QSize,size);
        MainWindow window;window.resize(size);window.show();
        auto workspace=window.findChild<SmartTaxWorkspace*>();QVERIFY(workspace);
        QVERIFY(workspace->OpenScenario("equity-structure"));AddOwners(workspace);
        auto calculate=workspace->findChild<QPushButton*>("primaryButton");
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace->ResultHtml().isEmpty());
        auto result=workspace->findChild<QTextBrowser*>("smartTaxResult");
        QCOMPARE(result->toPlainText(),QStringLiteral("分析报告已生成。"));
        QVERIFY(workspace->findChild<QPushButton*>("smartTaxOpenReport")->isHidden());
        CheckOpened(workspace,1);
        QTemporaryDir directory;QString error;
        QVERIFY2(workspace->SaveResult(directory.filePath("saved.html"),&error),qPrintable(error));
        QFile saved(directory.filePath("saved.html"));QVERIFY(saved.open(QIODevice::ReadOnly));
        QCOMPARE(QString::fromUtf8(saved.readAll()),workspace->ResultHtml());
        const QString firstHtml=workspace->ResultHtml();
        auto table=workspace->findChild<QTableWidget*>("smartTaxShareholders");
        qobject_cast<QLineEdit*>(table->cellWidget(0,1))->setText("55");
        qobject_cast<QLineEdit*>(table->cellWidget(1,1))->setText("45");
        QVERIFY(workspace->ResultHtml().isEmpty());QCOMPARE(opened.size(),1);
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        CheckOpened(workspace,2);QVERIFY(opened[0]!=opened[1]);
        QVERIFY(workspace->ResultHtml()!=firstHtml);
        QCOMPARE(result->toPlainText(),QStringLiteral("分析报告已生成。"));
        QTimer::singleShot(0,[](){
            if(auto dialog=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))
                dialog->button(QMessageBox::Yes)->click();
        });
        workspace->findChild<QPushButton*>("smartTaxClearResult")->click();
        // Reset rebuilds the form; the pre-reset table pointer is no longer valid.
        table=workspace->findChild<QTableWidget*>("smartTaxShareholders");
        QVERIFY(table);
        QCOMPARE(table->rowCount(),0);QVERIFY(workspace->ResultHtml().isEmpty());
        QVERIFY(!result->toPlainText().contains(QStringLiteral("分析报告已生成")));
        QCOMPARE(opened.size(),2);
    }
    void invalidAndStaleResultsDoNotOpen() {
        SmartTaxWorkspace workspace;workspace.show();
        QVERIFY(workspace.OpenScenario("equity-structure"));AddOwners(&workspace);
        auto table=workspace.findChild<QTableWidget*>("smartTaxShareholders");
        auto first=qobject_cast<QLineEdit*>(table->cellWidget(0,1));
        auto calculate=workspace.findChild<QPushButton*>("primaryButton");
        first->setText("59");calculate->click();
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(workspace.ResultHtml().isEmpty());QVERIFY(opened.isEmpty());
        first->setText("60");calculate->click();first->setText("59");
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(workspace.ResultHtml().isEmpty());QVERIFY(opened.isEmpty());
        first->setText("60");calculate->click();
        QVERIFY(workspace.OpenScenario("vat-sales"));
        QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(workspace.ResultHtml().isEmpty());QVERIFY(opened.isEmpty());
    }
    void closureAlsoUsesDirectReport() {
        SmartTaxWorkspace workspace;workspace.show();
        QVERIFY(workspace.OpenScenario("company-closure"));
        for(auto edit:workspace.findChildren<QLineEdit*>())
            if(edit->objectName().startsWith("smartTaxInput_"))edit->setText("0");
        workspace.findChild<QLineEdit*>("smartTaxInput_cash")->setText("100");
        workspace.findChild<QLineEdit*>("smartTaxInput_shortLoans")->setText("100");
        workspace.findChild<QLineEdit*>("smartTaxInput_totalAssets")->setText("100");
        workspace.findChild<QLineEdit*>("smartTaxInput_totalLiabilities")->setText("100");
        auto calculate=workspace.findChild<QPushButton*>("primaryButton");
        calculate->click();QTRY_VERIFY_WITH_TIMEOUT(calculate->isEnabled(),30000);
        QVERIFY(!workspace.ResultHtml().isEmpty());CheckOpened(&workspace,1);
        QVERIFY(!workspace.findChild<QTextBrowser*>("smartTaxResult")->isVisible());
    }
};
QTEST_MAIN(EquityReportAutoOpenTest)
#include "equity-report-auto-open-test.moc"
