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
        report->findChild<QCheckBox*>("reportInclude_equity")->setChecked(true);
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
    void oneWorkbookChoiceFillsTheOtherFinancialRole(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"));QVERIFY(QFileInfo::exists(input));const QString pdf=QFileInfo(input).dir().filePath(QStringLiteral("财报.pdf"));QVERIFY(QFileInfo::exists(pdf));
        WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.SetAnalysisRoles({"balance","profit"});panel.show();panel.ImportSources({input,pdf});
        auto wait=[&]{QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);};wait();QVERIFY(!panel.Ready());panel.findChild<QPushButton*>("reportReviewFiles")->click();QPointer<QDialog> dialog;for(auto* candidate:panel.findChildren<QDialog*>())if(candidate->isVisible())dialog=candidate;QVERIFY(dialog);
        auto* balance=dialog->findChild<QComboBox*>("reportReview_balance");auto* profit=dialog->findChild<QComboBox*>("reportReview_profit");QVERIFY(balance&&profit);QCOMPARE(balance->currentData().toInt(),-2);QCOMPARE(profit->currentData().toInt(),-2);
        const int option=balance->findData(0);QVERIFY(option>0);balance->setCurrentIndex(option-1);balance->setFocus();QTest::keyClick(balance,Qt::Key_Down);QCOMPARE(balance->currentData().toInt(),0);QCOMPARE(profit->currentData().toInt(),0);
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();wait();QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("appendix").toArray().size(),2);QVERIFY(!dialog||!dialog->isVisible());
    }

    void reviewShowsOnlyUnresolvedChoices(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_AMBIGUOUS"));QVERIFY(!input.isEmpty());
        WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.SetAnalysisRoles({"balance","profit"});panel.show();panel.ImportSources({input});
        auto wait=[&]{QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);};wait();QVERIFY(!panel.Ready());
        panel.findChild<QPushButton*>("reportReviewFiles")->click();QPointer<QDialog> dialog;for(auto* candidate:panel.findChildren<QDialog*>())if(candidate->isVisible())dialog=candidate;QVERIFY(dialog);
        int visible=0;for(auto* combo:dialog->findChildren<QComboBox*>())if(combo->isVisible())++visible;QCOMPARE(visible,1);
        auto* all=dialog->findChild<QCheckBox*>("reportReviewShowAll");QVERIFY(all);all->setChecked(true);int expanded=0;for(auto* combo:dialog->findChildren<QComboBox*>())if(combo->isVisible())++expanded;QVERIFY(expanded>visible);all->setChecked(false);
        auto* balance=dialog->findChild<QComboBox*>("reportReview_balance");QVERIFY(balance);int option=-1;for(int i=0;i<balance->count();++i)if(balance->itemData(i,Qt::UserRole+1).isValid()&&balance->itemData(i,Qt::UserRole+1).toInt()==2)option=i;QVERIFY(option>=0);balance->setCurrentIndex(option);
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();wait();QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("appendix").toArray().size(),1);QVERIFY(!dialog||!dialog->isVisible());
        QCOMPARE(panel.findChild<QPushButton*>("reportReviewFiles")->text(),QStringLiteral("查看资料"));
    }

    void appendKeepsConfirmedDirectionAndRechecksIdentity(){
        const QString root=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_IDENTITY_DIR"));if(root.isEmpty())QSKIP("Set anonymous identity fixtures");
        WorkAuthorization authorization;authorization.Grant({"purchase-sales-invoices"},60000);ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.SetAnalysisRoles({});panel.show();
        auto wait=[&]{QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);};
        auto review=[&](const QString& side,bool excludeSecond){panel.findChild<QPushButton*>("reportReviewFiles")->click();QDialog* dialog=nullptr;for(auto* candidate:panel.findChildren<QDialog*>())if(candidate->isVisible())dialog=candidate;QVERIFY(dialog);for(auto* combo:dialog->findChildren<QComboBox*>()){int option=combo->findData(side);if(option>=0)combo->setCurrentIndex(option);}for(auto* check:dialog->findChildren<QCheckBox*>())if(check->accessibleName()==QStringLiteral("排除第2份资料"))check->setChecked(excludeSecond);dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();wait();};
        panel.ImportSources({QDir(root).filePath("part0.xlsx")});wait();review("purchase",false);QVERIFY(panel.Ready());
        panel.ImportSources({QDir(root).filePath("part1.xlsx")},false);wait();QVERIFY(!panel.Ready());QCOMPARE(panel.Catalog().value("files").toArray().size(),2);QVERIFY(panel.Selection().value("sourceIdentities").toArray()[0].toObject().value("direction").toString()=="purchase");
        review("purchase",false);QVERIFY(!panel.Ready());bool conflict=false;for(const auto& problem:panel.Selection().value("problems").toArray())conflict=conflict||problem.toObject().value("reason").toString().contains(QStringLiteral("税号"));QVERIFY(conflict);
        review("purchase",true);QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("appendix").toArray().size(),1);
        review("sales",false);QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("appendix").toArray().size(),2);for(const auto& identity:panel.Selection().value("sourceIdentities").toArray())QCOMPARE(identity.toObject().value("direction").toString(),QString("sales"));
    }
    void duplicateSheetCanBeChosenWithoutSplittingUpload(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_AMBIGUOUS"));if(input.isEmpty())QSKIP("Set anonymous duplicate balance fixture");
        MainWindow window;window.show();center(window)->click();auto* report=page(window);auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));batch->ImportSources({input});
        QElapsedTimer timer;timer.start();while(batch->Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(!batch->Ready());
        report->findChild<QPushButton*>("reportReviewFiles")->click();QDialog* review=nullptr;for(auto* dialog:batch->findChildren<QDialog*>())if(dialog->isVisible())review=dialog;QVERIFY(review);
        const auto combos=review->findChildren<QComboBox*>();QVERIFY(combos.size()>=2);int option=-1;for(int i=0;i<combos[0]->count();++i)if(combos[0]->itemData(i,Qt::UserRole+1).toInt()==2)option=i;QVERIFY(option>=0);combos[0]->setCurrentIndex(option);
        review->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();timer.restart();while(batch->Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY2(batch->Ready(),qPrintable(report->findChild<QLabel*>("reportImportStatus")->text()));
        QCOMPARE(batch->Paths("financial").size(),1);QVERIFY(batch->Paths("financial").first()!=batch->Paths("appendix").first());QCOMPARE(batch->Selection().value("appendix").toArray().size(),1);
        const auto mapping=batch->Selection().value("analysisSources").toArray().first().toObject();QCOMPARE(mapping.value("sheets").toArray(),QJsonArray({1,2}));QVERIFY(!mapping.value("sha256").toString().isEmpty());
        for(const QString& group:QStringList{"financial","tax","invoices","closure","equity"})report->findChild<QCheckBox*>("reportInclude_"+group)->setChecked(false);
        timer.restart();while(batch->Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(batch->Ready());QVERIFY(batch->Paths("financial").isEmpty());QCOMPARE(batch->Paths("appendix").size(),1);
    }
    void everyImportEntryReadsAllSheets(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_MULTISHEET"));if(input.isEmpty())QSKIP("Set SYY_REPORT_TEST_MULTISHEET to the anonymous four-Sheet workbook");QVERIFY(QFileInfo::exists(input));
        for(const auto& entry:QStringList{"reportImportUnified","reportImport_balance","reportImport_profit","reportImport_cashflow","reportImport_ledger","reportImport_purchase","reportImport_sales"}){
            WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
            ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.show();auto* button=panel.findChild<QPushButton*>(entry);QVERIFY(button);QVERIFY(button->menu());QCOMPARE(button->menu()->actions().size(),3);
            bool selected=false;QTimer::singleShot(200,[&]{for(auto* widget:QApplication::topLevelWidgets())if(auto* dialog=qobject_cast<QFileDialog*>(widget)){selected=true;dialog->setDirectory(QFileInfo(input).absolutePath());dialog->selectFile(QFileInfo(input).fileName());auto* name=dialog->findChild<QLineEdit*>("fileNameEdit");if(name){name->setText(input);QTest::keyClick(name,Qt::Key_Return);}else QMetaObject::invokeMethod(dialog,"accept",Qt::QueuedConnection);}});
            QTimer::singleShot(3000,&panel,[&]{for(auto* widget:QApplication::topLevelWidgets())if(auto* dialog=qobject_cast<QFileDialog*>(widget))dialog->reject();});
            button->menu()->actions().last()->trigger();QVERIFY2(selected,qPrintable(entry));
            QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY2(panel.Ready(),qPrintable(entry+": "+panel.findChild<QLabel*>("reportImportStatus")->text()));
            const auto files=panel.Catalog().value("files").toArray();QCOMPARE(files.size(),1);QCOMPARE(files[0].toObject().value("inspection").toObject().value("sheets").toArray().size(),4);
            auto* summary=panel.findChild<QTableWidget*>("reportImportSummary");QVERIFY(summary);for(int row=0;row<4;++row)QVERIFY2(!summary->item(row,2)->text().contains(QStringLiteral("未导入")),qPrintable(entry));
        }
    }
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
                const QRect bounds(widget->mapTo(&window,QPoint()),widget->size());
                QVERIFY2(window.rect().contains(bounds),qPrintable(name+QString(" %1,%2 %3x%4 report=%5x%6").arg(bounds.x()).arg(bounds.y()).arg(bounds.width()).arg(bounds.height()).arg(report->width()).arg(report->height())));
            }
            QVERIFY(!report->findChild<QScrollArea*>("reportCenterInputs"));
            owners->scrollToBottom();QTest::qWait(30);
            QVERIFY(owners->visualRect(owners->model()->index(9,1)).bottom()<=owners->viewport()->height());
        }
    }
    void initTestCase(){
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
        qApp->setStyle("Fusion");qApp->setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
        QFile style(":/styles/styles.qss");QVERIFY(style.open(QIODevice::ReadOnly));qApp->setStyleSheet(QString::fromUtf8(style.readAll()));
        QDesktopServices::setUrlHandler("file",this,"capture");
    }
    void cleanup(){opened.clear();QDesktopServices::setUrlHandler("file",this,"capture");}
    void cleanupTestCase(){QDesktopServices::unsetUrlHandler("file");}
    void unifiedInputsStayOnCenter(){
        QTemporaryDir output;MainWindow window;window.show();QVERIFY(center(window));center(window)->click();
        auto* report=page(window);QVERIFY(report);
        report->SetOutputDirectory(output.path());
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QCOMPARE(report->findChildren<FileSlotWidget*>().size(),0);QVERIFY(report->findChild<QWidget*>("reportBatchPanel"));
        QVERIFY(report->findChild<QPushButton*>("integratedGenerate"));
        for(const QString& key:QStringList{"summary","health","financial","tax","invoices","closure","equity","appendix"})
            QVERIFY(!report->findChild<QPushButton*>("reportCenter_"+key));
        for(const auto& key:{"financial","tax","invoices","closure","equity"})report->findChild<QCheckBox*>(QString("reportInclude_")+key)->setChecked(false);
        QTest::mouseClick(report->findChild<QPushButton*>("integratedGenerate"),Qt::LeftButton);finish(report);
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QCOMPARE(opened.size(),1);QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));
        const auto text=QString::fromUtf8(html.readAll());QCOMPARE(text.count(QRegularExpression("<section\\b[^>]*data-report-key=")),1);
        QVERIFY(text.contains("data-report-key='exchange'"));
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
        QCOMPARE(text.count("data-status='missing'"),6);QVERIFY(text.contains("data-report-key='exchange' data-status='template'"));QVERIFY(text.contains("srcdoc="));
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
        QVERIFY(opened.isEmpty());QVERIFY(!batch->Ready());
        report->findChild<QPushButton*>("reportClearFiles")->click();
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(opened.size(),1);QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QString text=QString::fromUtf8(html.readAll());
        QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));QVERIFY(!text.contains("data-report-key='appendix'"));
        authorization.Deny();QTest::qWait(200);QVERIFY(!report->findChild<QPushButton*>("integratedOpen"));
        const int count=QDir(output.path()).entryList({"*.html"},QDir::Files).size();
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(QDir(output.path()).entryList({"*.html"},QDir::Files).size(),count+1);
        QCOMPARE(opened.size(),2);QFile denied(opened.last().toLocalFile());QVERIFY(denied.open(QIODevice::ReadOnly));const auto deniedHtml=denied.readAll();
        QVERIFY(deniedHtml.contains("data-report-key='equity' data-status='denied'"));QVERIFY(deniedHtml.contains("data-report-key='exchange' data-status='template'"));QVERIFY(!deniedHtml.contains("data-status='ready'"));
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
