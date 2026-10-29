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
    void importTaskPinsEveryPermissionAndRevision(){
        WorkAuthorization authorization;
        for(int mode=0;mode<3;++mode){
            authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
            ReportBatchTask task(nullptr);task.authorization=&authorization;task.revision=authorization.Revision();
            task.requiredModules=QStringList{"financial-statements","purchase-sales-invoices"};task.storage=std::make_shared<QTemporaryDir>();
            task.runtime=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));task.request=QJsonObject{{"sources",QJsonArray{"Z:/never-read.xlsx"}}};
            if(mode==0)authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
            if(mode==1){authorization.Grant({"financial-statements","purchase-sales-invoices"},0);task.revision=authorization.Revision();}
            if(mode==2){authorization.Grant({"financial-statements"},60000);task.revision=authorization.Revision();}
            task.start();QVERIFY(task.wait(5000));QVERIFY(!task.succeeded);QVERIFY(task.result.isEmpty());
            QCOMPARE(QDir(task.storage->path()).entryList(QDir::Files|QDir::Dirs|QDir::NoDotAndDotDot).size(),0);
        }
    }
    void revocationDuringImportDiscardsItsResult(){
        WorkAuthorization authorization;authorization.Grant({"financial-statements"},60000);
        ReportBatchTask task(nullptr);task.authorization=&authorization;task.revision=authorization.Revision();task.requiredModules=QStringList{"financial-statements"};
        task.storage=std::make_shared<QTemporaryDir>();task.runtime=QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT"));
        task.request=QJsonObject{{"sources",QJsonArray{QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"))}},{"declaredModule","financial-statements"}};
        task.start();QElapsedTimer timer;timer.start();
        while(task.isRunning()&&QDir(task.storage->path()).entryList({"batch-*.py"},QDir::Files).isEmpty()&&timer.elapsed()<5000)QTest::qWait(1);
        QVERIFY(task.isRunning());authorization.Deny();QVERIFY(task.wait(10000));QVERIFY(!task.succeeded);QVERIFY(task.result.isEmpty());
    }
    void unlicensedImportNeverStartsOrCreatesStorage(){
        WorkAuthorization authorization;authorization.Grant({"smart-tax"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime("Z:/missing-runtime");
        panel.ImportSources({"Z:/customer-data.xlsx"});
        QVERIFY(!panel.Busy());QVERIFY(!panel.Storage());QVERIFY(panel.Catalog().isEmpty());
        QVERIFY(panel.findChild<QLabel*>("reportImportStatus")->text().contains(QStringLiteral("未读取资料")));
        authorization.Grant({"financial-statements"},0);panel.ImportSources({"Z:/customer-data.xlsx"});
        QVERIFY(!panel.Busy());QVERIFY(!panel.Storage());
    }
    void singleModuleRequiresExplicitFilesBeforeReading(){
        WorkAuthorization authorization;authorization.Grant({"financial-statements"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime("Z:/missing-runtime");
        QTemporaryDir directory;QVERIFY(directory.isValid());panel.ImportSources({directory.path()});
        QVERIFY(!panel.Busy());QVERIFY(!panel.Storage());QVERIFY(panel.Catalog().isEmpty());
        QVERIFY(!panel.findChild<QPushButton*>("reportImportFolder")->isEnabled());
        QVERIFY(!panel.findChild<QPushButton*>("reportImportZip")->isEnabled());
        QVERIFY(panel.findChild<QPushButton*>("reportImportFiles")->text().contains(QStringLiteral("财务")));
        authorization.Grant({"purchase-sales-invoices"},60000);panel.RefreshAuthorization();
        QVERIFY(panel.findChild<QPushButton*>("reportImportFiles")->text().contains(QStringLiteral("发票")));
        authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);panel.RefreshAuthorization();
        QVERIFY(panel.findChild<QPushButton*>("reportImportFolder")->isEnabled());
    }
    void wordButtonsAndParameterChangesInvalidateJob(){
        QTemporaryDir output;MainWindow window;window.show();center(window)->click();auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        QVERIFY(!report->findChild<QComboBox*>("integratedFormat"));
        auto* word=report->findChild<QPushButton*>("integratedGenerateWord");QVERIFY(word);
        word->click();report->findChild<QComboBox*>("integratedTheme")->setCurrentIndex(0);finish(report);
        QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
        const QByteArray previous=qgetenv("SYY_WORD_BROWSER_PATH");qputenv("SYY_WORD_BROWSER_PATH","Z:/absent/edge.exe");
        word->click();finish(report);qputenv("SYY_WORD_BROWSER_PATH",previous);
        QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
        QVERIFY(report->findChild<QLabel*>("integratedReportStatus")->text().contains("Edge"));
        QVERIFY(word->isEnabled());QVERIFY(report->findChild<QPushButton*>("integratedGenerate")->isEnabled());
    }
    void tenOwnersAtSupportedSizes(){
        MainWindow window;window.show();center(window)->click();auto* report=page(window);equity(report);
        auto* owners=report->findChild<QTableWidget*>("integratedShareholders");
        for(int i=0;i<8;++i)report->findChild<QPushButton*>("integratedAddOwner")->click();
        QCOMPARE(owners->rowCount(),10);
        for(const QSize size:{QSize(1366,768),QSize(1600,900)}){
            window.resize(size);QTest::qWait(100);QCOMPARE(window.size(),size);
            for(const QString& name:{QString("integratedGenerate"),QString("integratedGenerateWord"),QString("integratedShareholders"),QString("integratedParameters")}){
                auto* widget=report->findChild<QWidget*>(name);QVERIFY(widget);QVERIFY(widget->isVisible());
                QVERIFY2(window.rect().contains(QRect(widget->mapTo(&window,QPoint()),widget->size())),qPrintable(name));
            }
            QVERIFY(!report->findChild<QScrollArea*>("reportCenterInputs"));
            QCOMPARE(owners->verticalScrollBar()->maximum(),0);
            QVERIFY(owners->visualRect(owners->model()->index(9,1)).bottom()<=owners->viewport()->height());
        }
    }
    void initTestCase(){
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        QDesktopServices::setUrlHandler("file",this,"capture");
    }
    void cleanup(){opened.clear();QDesktopServices::setUrlHandler("file",this,"capture");}
    void cleanupTestCase(){QDesktopServices::unsetUrlHandler("file");}
    void unifiedInputsStayOnCenter(){
        MainWindow window;window.show();QVERIFY(center(window));center(window)->click();
        auto* report=page(window);QVERIFY(report);
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QCOMPARE(report->findChildren<FileSlotWidget*>().size(),0);QVERIFY(report->findChild<QWidget*>("reportBatchPanel"));
        QVERIFY(report->findChild<QPushButton*>("integratedGenerate"));
        for(const QString& key:QStringList{"summary","health","financial","tax","invoices","closure","equity","appendix"})
            QVERIFY(!report->findChild<QPushButton*>("reportCenter_"+key));
        QTest::mouseClick(report->findChild<QPushButton*>("integratedGenerate"),Qt::LeftButton);
        QVERIFY(report->findChild<QLabel*>("integratedReportStatus")->text().contains(QStringLiteral("请先上传")));
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QVERIFY(opened.isEmpty());
        for(auto* button:window.findChildren<QPushButton*>())QVERIFY(button->text()!=QStringLiteral("视频课程"));
    }
    void failedDefaultOpenRetainsSavedReport(){
        QTemporaryDir output;QVERIFY(output.isValid());MainWindow window;window.show();center(window)->click();
        auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        // Qt returns false when a registered URL handler cannot be invoked.
        // Exercise the real openUrl failure branch without changing OS defaults.
        QDesktopServices::setUrlHandler("file",this,"missingAcceptanceHandler");
        QTest::mouseClick(report->findChild<QPushButton*>("integratedGenerate"),Qt::LeftButton);finish(report);
        const auto files=QDir(output.path()).entryList({"*.html"},QDir::Files);QCOMPARE(files.size(),1);
        const QString path=QDir(output.path()).filePath(files.first());QVERIFY(QFileInfo(path).size()>0);
        const QString status=report->findChild<QLabel*>("integratedReportStatus")->text();
        QVERIFY2(status.contains(QStringLiteral("默认应用未能打开")),qPrintable(status));
        QVERIFY(status.contains(path));QVERIFY(opened.isEmpty());
    }
    void equityOnlyPublishesOneDocument(){
        QTemporaryDir output;QVERIFY(output.isValid());MainWindow window;window.show();center(window)->click();
        auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        QTest::mouseClick(report->findChild<QPushButton*>("integratedGenerate"),Qt::LeftButton);finish(report);
        QCOMPARE(opened.size(),1);QVERIFY(opened.first().isLocalFile());
        QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QString text=QString::fromUtf8(html.readAll());
        QCOMPARE(text.count(QRegularExpression("<section\\b[^>]*data-report-key=")),8);QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));
        QCOMPARE(text.count("data-status='missing'"),7);QVERIFY(text.contains("srcdoc="));
        QCOMPARE(QDir(output.path()).entryList({"*.html"},QDir::Files).size(),1);
        QVERIFY(!report->findChild<QPushButton*>("integratedOpen"));
    }
    void permissionsAtGenerationAndNavigation(){
        WorkAuthorization authorization;authorization.Grant({"smart-tax","financial-statements"},60000);
        QTemporaryDir output;MainWindow window(nullptr,&authorization);window.show();center(window)->click();
        auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"));QVERIFY(QFileInfo::exists(input));
        auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));batch->ImportSources({input});
        QElapsedTimer timer;timer.start();while(batch->Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(batch->Ready());
        authorization.Grant({"smart-tax"},60000);QTest::qWait(200);
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(opened.size(),1);QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QString text=QString::fromUtf8(html.readAll());
        QCOMPARE(text.count("data-status='denied'"),4);QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));
        authorization.Deny();QTest::qWait(200);QVERIFY(!report->findChild<QPushButton*>("integratedOpen"));
        const int count=QDir(output.path()).entryList({"*.html"},QDir::Files).size();
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(QDir(output.path()).entryList({"*.html"},QDir::Files).size(),count);
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
    }
    void cancellationAndParameterEditDiscardResult(){
        QTemporaryDir output;MainWindow window;window.show();center(window)->click();auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        report->findChild<QPushButton*>("integratedGenerate")->click();report->findChild<QPushButton*>("integratedCancel")->click();finish(report);
        QVERIFY(QDir(output.path()).entryList({"*.html"},QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
        report->findChild<QPushButton*>("integratedGenerate")->click();report->findChild<QComboBox*>("integratedTheme")->setCurrentIndex(0);finish(report);
        QVERIFY(QDir(output.path()).entryList({"*.html"},QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
    }
    void nativeLayout(){
        MainWindow window;window.show();center(window)->click();window.resize(1366,768);auto* report=page(window);QTest::qWait(80);
        QCOMPARE(window.size(),QSize(1366,768));QVERIFY(!report->findChild<QScrollArea*>("reportCenterInputs"));
        for(const QString& name:{QString("reportBatchPanel"),QString("integratedParameters"),QString("integratedGenerateWord"),QString("integratedGenerate")}){
            auto* widget=report->findChild<QWidget*>(name);QVERIFY(widget);QVERIFY(window.rect().contains(QRect(widget->mapTo(&window,QPoint()),widget->size())));
        }
    }
    void reportMinimumRestoresAcrossAllStackRoutes(){
        MainWindow window;window.show();auto* stack=window.findChild<QStackedWidget*>("workspaceStack");QVERIFY(stack);
        auto* initial=stack->currentWidget();center(window)->click();QCOMPARE(window.minimumHeight(),768);
        window.resize(1600,900);stack->setCurrentWidget(initial);QCOMPARE(window.minimumHeight(),828);QCOMPARE(window.size(),QSize(1600,900));
        center(window)->click();QCOMPARE(window.minimumHeight(),768);QCOMPARE(window.size(),QSize(1600,900));
        auto* account=window.findChild<QWidget*>("accountUnavailablePage");QVERIFY(account);stack->setCurrentWidget(account);QCOMPARE(window.minimumHeight(),828);
        center(window)->click();window.resize(1366,768);QCOMPARE(window.size(),QSize(1366,768));
        stack->setCurrentWidget(initial);QVERIFY(window.height()>=828);
    }
};
QTEST_MAIN(ReportCenterTest)
#include "report-center-test.moc"
