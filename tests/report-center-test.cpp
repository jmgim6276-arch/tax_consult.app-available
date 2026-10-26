#include <QtTest>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QScrollBar>
#include "mainwindow.h"
#include "reportcenterpage.h"

class ReportCenterTest : public QObject {
    Q_OBJECT
    QList<QUrl> opened;
    QPushButton* center(MainWindow& window) {
        for(auto* button:window.findChildren<QPushButton*>("secondaryNavigation"))
            if(button->text()==QStringLiteral("报告中心"))return button;
        return nullptr;
    }
    ReportCenterPage* page(MainWindow& window) {
        return static_cast<ReportCenterPage*>(window.findChild<QWidget*>("reportCenterPage"));
    }
    void equity(ReportCenterPage* report) {
        report->findChild<QGroupBox*>("integratedEquity")->setChecked(true);
        auto* table=report->findChild<QTableWidget*>("integratedShareholders");
        static_cast<QDoubleSpinBox*>(table->cellWidget(0,1))->setValue(60);
        static_cast<QDoubleSpinBox*>(table->cellWidget(1,1))->setValue(40);
    }
    void finish(ReportCenterPage* report) {
        QElapsedTimer time;time.start();
        while(report->property("reportCenterBusy").toBool()&&time.elapsed()<15000)QTest::qWait(30);
        QVERIFY2(!report->property("reportCenterBusy").toBool(),"Report worker did not finish");
    }
public slots:
    void capture(const QUrl& url){opened<<url;}
private slots:
    void initTestCase(){
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        QDesktopServices::setUrlHandler("file",this,"capture");
    }
    void cleanup(){opened.clear();}
    void cleanupTestCase(){QDesktopServices::unsetUrlHandler("file");}
    void unifiedInputsStayOnCenter(){
        MainWindow window;window.show();QVERIFY(center(window));center(window)->click();
        auto* report=page(window);QVERIFY(report);
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QCOMPARE(report->findChildren<FileSlotWidget*>().size(),4);
        QVERIFY(report->findChild<QPushButton*>("integratedGenerate"));
        for(const QString& key:QStringList{"summary","health","financial","tax","invoices","closure","equity","appendix"})
            QVERIFY(!report->findChild<QPushButton*>("reportCenter_"+key));
        QTest::mouseClick(report->findChild<QPushButton*>("integratedGenerate"),Qt::LeftButton);
        QVERIFY(report->findChild<QLabel*>("integratedReportStatus")->text().contains(QStringLiteral("请先上传")));
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QVERIFY(opened.isEmpty());
        for(auto* button:window.findChildren<QPushButton*>())QVERIFY(button->text()!=QStringLiteral("视频课程"));
    }
    void equityOnlyPublishesOneDocument(){
        QTemporaryDir output;QVERIFY(output.isValid());MainWindow window;window.show();center(window)->click();
        auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        QTest::mouseClick(report->findChild<QPushButton*>("integratedGenerate"),Qt::LeftButton);finish(report);
        QCOMPARE(opened.size(),1);QVERIFY(opened.first().isLocalFile());
        QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QString text=QString::fromUtf8(html.readAll());
        QCOMPARE(text.count("data-report-key="),8);QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));
        QCOMPARE(text.count("data-status='missing'"),7);QVERIFY(text.contains("srcdoc="));
        QCOMPARE(QDir(output.path()).entryList({"*.html"},QDir::Files).size(),1);
        QVERIFY(report->findChild<QPushButton*>("integratedOpen")->isEnabled());
    }
    void permissionsAtGenerationAndNavigation(){
        WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);
        QTemporaryDir output;MainWindow window(nullptr,&authorization);window.show();center(window)->click();
        auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        const QString input=output.filePath("anonymous.xlsx");QFile file(input);QVERIFY(file.open(QIODevice::WriteOnly));file.write("not-a-workbook");file.close();
        for(auto* slot:report->findChildren<FileSlotWidget*>())if(slot->RequirementId()=="integrated-financial")slot->SetFilePath(input);
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(opened.size(),1);QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QString text=QString::fromUtf8(html.readAll());
        QCOMPARE(text.count("data-status='denied'"),4);QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));
        authorization.Deny();QTest::qWait(200);QVERIFY(!report->findChild<QPushButton*>("integratedOpen")->isEnabled());
        const int count=QDir(output.path()).entryList({"*.html"},QDir::Files).size();
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(QDir(output.path()).entryList({"*.html"},QDir::Files).size(),count);
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
    }
    void cancellationAndParameterEditDiscardResult(){
        QTemporaryDir output;MainWindow window;window.show();center(window)->click();auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        report->findChild<QPushButton*>("integratedGenerate")->click();report->findChild<QPushButton*>("integratedCancel")->click();finish(report);
        QVERIFY(QDir(output.path()).entryList({"*.html"},QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
        report->findChild<QPushButton*>("integratedGenerate")->click();report->findChild<QLineEdit*>("integratedCompany")->setText(QStringLiteral("修改后的企业"));finish(report);
        QVERIFY(QDir(output.path()).entryList({"*.html"},QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
    }
    void nativeLayout(){
        MainWindow window;window.show();center(window)->click();auto* report=page(window);
        const QString capture=QString::fromLocal8Bit(qgetenv("REPORT_CENTER_CAPTURE_DIR"));
        for(const QSize size:{QSize(1248,828),QSize(1360,860)}){
            window.resize(size);QTest::qWait(80);QCOMPARE(window.size(),size);
            auto* button=report->findChild<QPushButton*>("integratedGenerate");QVERIFY(button->isVisible());QVERIFY(window.rect().contains(QRect(button->mapTo(&window,QPoint()),button->size())));
            auto* scroll=report->findChild<QScrollArea*>("reportCenterInputs");QVERIFY(scroll->verticalScrollBar()->maximum()>0);
            if(size.width()==1360){report->findChild<QGroupBox*>("integratedEquity")->setChecked(true);scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());}
            if(!capture.isEmpty()&&size.width()==1248){QDir().mkpath(capture);QVERIFY(window.grab().save(capture+"/report-center-"+QString::number(size.width())+".png"));}
        }
    }
};
QTEST_MAIN(ReportCenterTest)
#include "report-center-test.moc"
