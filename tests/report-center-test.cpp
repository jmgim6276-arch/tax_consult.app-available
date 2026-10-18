#include <QtTest>
#include <QListWidget>
#include <QStackedWidget>
#include <QTabWidget>
#include <QPushButton>
#include <QDir>
#include "mainwindow.h"
#include "analysisworkspace.h"
#include "smarttaxworkspace.h"

class ReportCenterTest : public QObject {
    Q_OBJECT
    QPushButton* center(MainWindow& w) {
        for (auto b : w.findChildren<QPushButton*>("secondaryNavigation"))
            if (b->text() == QStringLiteral("报告中心")) return b;
        return nullptr;
    }
private slots:
    void initTestCase() {
        qApp->setStyle("Fusion"); qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss"); QVERIFY(style.open(QIODevice::ReadOnly));
        qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
    }
    void sixRoutesAndReturn() {
        MainWindow w; w.resize(1248,828); w.show(); QVERIFY(center(w));
        auto stack=w.findChild<QStackedWidget*>("workspaceStack"); QVERIFY(stack);
        auto smart=w.findChild<SmartTaxWorkspace*>(); QVERIFY(smart);
        for (auto b:w.findChildren<QPushButton*>()) QVERIFY(b->text()!=QStringLiteral("视频课程"));
        QVERIFY(!w.findChild<QWidget*>("courseUnavailablePage"));
        const QStringList keys={"financial","tax","invoices","turnover","closure","equity"};
        for (const QString& key:keys) {
            center(w)->click(); QCOMPARE(stack->currentWidget()->objectName(),QString("reportCenterPage"));
            auto button=w.findChild<QPushButton*>("reportCenter_"+key); QVERIFY(button);
            QTest::mouseClick(button,Qt::LeftButton);
            QVERIFY(stack->currentWidget()->objectName()!="reportCenterPage");
            if(key=="invoices"||key=="turnover") {
                QCOMPARE(w.findChild<QTabWidget*>("invoiceWorkflowTabs")->currentIndex(),1);
                bool found=false; for(auto a:w.findChildren<AnalysisWorkspace*>())
                    if(a->ModuleId()=="purchase-sales-invoices") { QCOMPARE(a->property("reportCenterTarget").toString(),key); found=true; }
                QVERIFY(found);
            } else if(key=="closure"||key=="equity") {
                QVERIFY(smart->findChild<QWidget*>("smartTaxDetail")->isVisible());
            }
        }
        // Same selected module is activated again after the directory, not ignored.
        center(w)->click(); w.findChild<QPushButton*>("reportCenter_equity")->click();
        QVERIFY(smart->findChild<QWidget*>("smartTaxDetail")->isVisible());
    }
    void permissionAtClick() {
        WorkAuthorization auth; auth.Grant({"smart-tax"},60000);
        MainWindow w(nullptr,&auth); w.show(); auto stack=w.findChild<QStackedWidget*>("workspaceStack");
        for(const QString& key:QStringList{"financial","tax","invoices","turnover"}) {
            center(w)->click();w.findChild<QPushButton*>("reportCenter_"+key)->click();
            QCOMPARE(stack->currentWidget()->objectName(),QString("accountUnavailablePage"));
        }
        center(w)->click();auth.Deny();w.findChild<QPushButton*>("reportCenter_equity")->click();
        QCOMPARE(stack->currentWidget()->objectName(),QString("accountUnavailablePage"));
        auth.Grant({"financial-statements"},60000); center(w)->click();
        w.findChild<QPushButton*>("reportCenter_financial")->click();
        QVERIFY(stack->currentWidget()->objectName()!="accountUnavailablePage");
    }
    void layout() {
        MainWindow w; w.show();
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}) {
            w.resize(size);center(w)->click();QTest::qWait(80);QCOMPARE(w.size(),size);
            for(const QString& key:QStringList{"financial","tax","invoices","turnover","closure","equity"}) {
                auto b=w.findChild<QPushButton*>("reportCenter_"+key);QVERIFY(b->isVisible());
                QVERIFY(w.rect().contains(QRect(b->mapTo(&w,QPoint()),b->size())));
            }
            const QString capture=QString::fromLocal8Bit(qgetenv("REPORT_CENTER_CAPTURE_DIR"));
            if(!capture.isEmpty()) {QDir().mkpath(capture);QVERIFY(w.grab().save(capture+"/report-center-"+QString::number(size.width())+".png"));}
        }
    }
};
QTEST_MAIN(ReportCenterTest)
#include "report-center-test.moc"
