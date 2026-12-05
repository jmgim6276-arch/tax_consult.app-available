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
    void unclassifiedSheetCanStayAppendixOrReceiveManualType(){
        WorkAuthorization auth;auth.Grant({"financial-statements","purchase-sales-invoices"},60000);ReportBatchPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.show();
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_UNCLASSIFIED"));QVERIFY(QFileInfo::exists(input));panel.ImportSources({input});QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);
        QTRY_VERIFY(panel.findChild<QDialog*>("reportReviewDialog"));QPointer<QDialog> dialog=panel.findChild<QDialog*>("reportReviewDialog");auto* role=dialog->findChild<QComboBox*>("reportManualRole_0:0");QVERIFY(role);QCOMPARE(role->currentData().toString(),QString("attachment"));
        role->setCurrentIndex(role->findData("cashflow"));dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);QTRY_VERIFY(dialog.isNull());
        QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("selected").toObject().value("cashflow").toArray(),QJsonArray{0});QCOMPARE(panel.Paths("appendix").size(),1);
        panel.findChild<QPushButton*>("reportReviewFiles")->click();auto* details=panel.findChild<QDialog*>("reportMaterialDetails");QVERIFY(details);for(auto* button:details->findChildren<QPushButton*>())if(button->text()==QStringLiteral("调整资料")){button->click();break;}
        dialog=panel.findChild<QDialog*>("reportReviewDialog");QVERIFY(dialog);role=dialog->findChild<QComboBox*>("reportManualRole_0:0");QVERIFY(role);role->setCurrentIndex(role->findData("attachment"));dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);QTRY_VERIFY(dialog.isNull());QVERIFY(panel.Ready());QVERIFY(panel.Selection().value("selected").toObject().value("cashflow").toArray().isEmpty());QCOMPARE(panel.Paths("appendix").size(),1);
    }
    void changingEnterpriseClearsPriorEquity(){
        MainWindow window;window.show();center(window)->click();auto* report=page(window);auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));
        auto wait=[&]{QElapsedTimer timer;timer.start();while((batch->Busy()||report->property("reportReadinessBusy").toBool())&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(batch->Ready());};
        batch->ImportSources({QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"))});wait();equity(report);
        const QString other=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_OTHER_COMPANY"));QVERIFY(QFileInfo::exists(other));batch->ImportSources({other});wait();
        auto* table=report->findChild<QTableWidget*>("integratedShareholders");for(int i=0;i<table->rowCount();++i)QCOMPARE(static_cast<QDoubleSpinBox*>(table->cellWidget(i,1))->value(),0.0);QVERIFY(report->findChild<QGroupBox*>("integratedEquity")->title().contains(QStringLiteral("重新填写")));
    }
    void unwritableDestinationFailsBeforeAnalysisAndCanRecover(){
        QTemporaryDir output;QFile blocked(output.filePath("occupied"));QVERIFY(blocked.open(QIODevice::WriteOnly));blocked.write("original");blocked.close();
        MainWindow window;window.show();center(window)->click();auto* report=page(window);equity(report);report->SetOutputDirectory(blocked.fileName());report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QVERIFY(opened.isEmpty());QVERIFY(report->findChild<QLabel*>("integratedReportStatus")->text().contains(QStringLiteral("不可写")));QVERIFY(report->findChild<QPushButton*>("integratedRetryLocation")->isVisible());QVERIFY(blocked.open(QIODevice::ReadOnly));QCOMPARE(blocked.readAll(),QByteArray("original"));blocked.close();
        report->SetOutputDirectory(output.path());report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);QCOMPARE(opened.size(),1);
    }
    void readinessPreservesUserChoicesAndManualEquity(){
        QTemporaryDir output;QVERIFY(output.isValid());MainWindow window;window.show();center(window)->click();auto* report=page(window);report->SetOutputDirectory(output.path());
        auto* financial=report->findChild<QCheckBox*>("reportInclude_financial");auto* tax=report->findChild<QCheckBox*>("reportInclude_tax");auto* equityBox=report->findChild<QCheckBox*>("reportInclude_equity");
        QVERIFY(financial->isEnabled());QVERIFY(!financial->isChecked());QVERIFY(equityBox->isEnabled());QVERIFY(equityBox->isChecked());QVERIFY(equityBox->text().contains(QStringLiteral("待填写")));
        auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"));
        auto wait=[&]{QElapsedTimer timer;timer.start();while((batch->Busy()||report->property("reportReadinessBusy").toBool())&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(!batch->Busy());QVERIFY(!report->property("reportReadinessBusy").toBool());};
        batch->ImportSources({input});QVERIFY(batch->findChild<QLabel*>("reportImportStatus")->text().contains(QStringLiteral("已加入")));wait();QVERIFY2(financial->isEnabled(),qPrintable(financial->toolTip()));QVERIFY(financial->isChecked());QVERIFY(tax->isChecked());QVERIFY(!batch->findChild<QDialog*>("reportReviewDialog"));
        financial->setChecked(false);QVERIFY(financial->isEnabled());QVERIFY(!batch->Busy());financial->setChecked(true);QVERIFY(financial->isChecked());financial->setChecked(false);
        batch->ImportSources({input},false);wait();QVERIFY(!financial->isChecked());QVERIFY(financial->isEnabled());QVERIFY(tax->isChecked());QCOMPARE(batch->Catalog().value("inspectionMetrics").toObject().value("reused").toInt(),1);
        QCOMPARE(static_cast<QDoubleSpinBox*>(report->findChild<QTableWidget*>("integratedShareholders")->cellWidget(0,1))->value(),0.0);
        auto* generate=report->findChild<QPushButton*>("integratedGenerate");QVERIFY(generate->isEnabled());generate->click();auto* prompt=report->findChild<QMessageBox*>("integratedEquityConfirmation");QVERIFY(prompt);QVERIFY(prompt->isVisible());
        for(auto* button:prompt->buttons())if(button->text()==QStringLiteral("去填写"))button->click();QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
        QVERIFY(equityBox->isChecked());QVERIFY(opened.isEmpty());
        generate->click();prompt=report->findChild<QMessageBox*>("integratedEquityConfirmation");QVERIFY(prompt);
        for(auto* button:prompt->buttons())if(button->text()==QStringLiteral("本次不含股权"))button->click();finish(report);QCOMPARE(opened.size(),1);
        QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QByteArray content=html.readAll();QVERIFY(!content.contains("data-report-key='equity'"));QVERIFY(content.contains("data-report-key='tax' data-status='ready'"));
        QVERIFY(equityBox->isChecked());QCOMPARE(static_cast<QDoubleSpinBox*>(report->findChild<QTableWidget*>("integratedShareholders")->cellWidget(0,1))->value(),0.0);
    }
    void closingAutomaticReviewPreservesDraft(){
        WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.show();panel.ImportSources({QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_AMBIGUOUS"))});
        QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),60000);QTRY_VERIFY(panel.findChild<QDialog*>("reportReviewDialog"));
        QPointer<QDialog> dialog=panel.findChild<QDialog*>("reportReviewDialog");auto* combo=dialog->findChild<QComboBox*>("reportReview_balance");QVERIFY(combo->count()>2);combo->setCurrentIndex(combo->count()-1);const int selected=combo->currentIndex();dialog->reject();QTRY_VERIFY(dialog.isNull());
        panel.findChild<QPushButton*>("reportReviewFiles")->click();auto* reopened=panel.findChild<QDialog*>("reportReviewDialog");QVERIFY(reopened);QCOMPARE(reopened->findChild<QComboBox*>("reportReview_balance")->currentIndex(),selected);QVERIFY(!panel.Ready());
    }
    void visualPlan(){
        const QString state=QString::fromLocal8Bit(qgetenv("SYY_FLOW_VISUAL_STATE"));if(state.isEmpty())QSKIP("Explicit fixed visual plan only; ordinary tests capture no images");
        const QString output=QString::fromLocal8Bit(qgetenv("SYY_FLOW_VISUAL_OUTPUT"));QVERIFY(!output.isEmpty());QVERIFY(!QFileInfo::exists(output+".json"));
        MainWindow window;window.show();center(window)->click();window.resize(1366,768);auto* report=page(window);QWidget* surface=&window;
        auto* batch=static_cast<ReportBatchPanel*>(report->findChild<QWidget*>("reportBatchPanel"));
        const QDir input(QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_IDENTITY_DIR")));
        if(state!="empty"){
            const QStringList paths=state=="pending"?QStringList{input.filePath("part0.xlsx")}:state=="unclassified"?QStringList{input.filePath(QStringLiteral("未识别.xlsx"))}:QStringList{input.filePath(QStringLiteral("财报.xlsx")),input.filePath(QStringLiteral("进项多Sheet.xlsx")),input.filePath(QStringLiteral("销项.xlsx"))};
            batch->ImportSources(paths);QElapsedTimer timer;timer.start();while((batch->Busy()||report->property("reportReadinessBusy").toBool())&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(!batch->Busy());QCOMPARE(batch->Ready(),state!="pending");
        }
        if(state=="expanded"){
            equity(report);for(int i=0;i<8;++i)report->findChild<QPushButton*>("integratedAddOwner")->click();report->findChild<QTableWidget*>("integratedShareholders")->scrollToBottom();
        }else if(state=="pending"||state=="details"||state=="unclassified"){
            report->findChild<QPushButton*>("reportReviewFiles")->click();surface=nullptr;for(auto* dialog:batch->findChildren<QDialog*>())if(dialog->isVisible())surface=dialog;QVERIFY(surface);
        }else if(state=="equity-prompt"){
            report->findChild<QPushButton*>("integratedGenerate")->click();surface=report->findChild<QMessageBox*>("integratedEquityConfirmation");QVERIFY(surface);
        }else QVERIFY(state=="empty"||state=="ready");
        for(int i=0;i<5;++i){QCoreApplication::sendPostedEvents(nullptr,QEvent::LayoutRequest);QTest::qWait(100);}QCOMPARE(window.size(),QSize(1366,768));QJsonArray bounds;
        auto* viewport=window.findChild<QScrollArea*>("applicationViewport");QVERIFY(viewport);QCOMPARE(viewport->horizontalScrollBar()->maximum(),0);QCOMPARE(viewport->verticalScrollBar()->maximum(),0);
        QVERIFY(!viewport->horizontalScrollBar()->isVisible());QVERIFY(!viewport->verticalScrollBar()->isVisible());
        auto* generate=report->findChild<QPushButton*>("integratedGenerate");QVERIFY(generate->mapTo(&window,QPoint(0,generate->height())).y()<=window.height()-10);
        for(const QString& name:QStringList{"reportBatchPanel","integratedParameterSummary","integratedParameters","integratedEquity","integratedShareholders","integratedGenerate","integratedFormatWord"}){
            auto* widget=report->findChild<QWidget*>(name);QVERIFY(widget);if(!widget->isVisible())continue;const QRect rect(widget->mapTo(&window,QPoint()),widget->size());
            QVERIFY2(window.rect().contains(rect),qPrintable(name+QString(" %1,%2 %3x%4").arg(rect.x()).arg(rect.y()).arg(rect.width()).arg(rect.height())));
            bounds.append(QJsonObject{{"name",name},{"x",rect.x()},{"y",rect.y()},{"width",rect.width()},{"height",rect.height()}});
        }
        QJsonObject result{{"state",state},{"source",QString::fromLocal8Bit(qgetenv("SYY_FLOW_VISUAL_SOURCE"))},{"qt",qVersion()},{"platform",QGuiApplication::platformName()},{"font",qApp->font().family()},{"pointSize",qApp->font().pointSize()},{"dpr",surface->devicePixelRatioF()},{"width",surface->width()},{"height",surface->height()},{"widgets",bounds},{"outerHorizontalRange",viewport->horizontalScrollBar()->maximum()},{"outerVerticalRange",viewport->verticalScrollBar()->maximum()},{"outerHorizontalVisible",viewport->horizontalScrollBar()->isVisible()},{"outerVerticalVisible",viewport->verticalScrollBar()->isVisible()},{"generateBottomInset",window.height()-generate->mapTo(&window,QPoint(0,generate->height())).y()},{"capture",qgetenv("SYY_FLOW_VISUAL_CAPTURE")=="1"},{"method","Same-source QtTest MainWindow; Windows platform; QWidget content grab; no OS chrome or native mouse claim"}};
        bool captureGeometryStable=true;
        if(qgetenv("SYY_FLOW_VISUAL_CAPTURE")=="1"){
            QVERIFY(!QFileInfo::exists(output+".png"));QVERIFY(surface->grab().save(output+".png"));
            const QJsonObject after{{"outerHorizontalRange",viewport->horizontalScrollBar()->maximum()},{"outerVerticalRange",viewport->verticalScrollBar()->maximum()},{"outerHorizontalVisible",viewport->horizontalScrollBar()->isVisible()},{"outerVerticalVisible",viewport->verticalScrollBar()->isVisible()},{"generateBottomInset",window.height()-generate->mapTo(&window,QPoint(0,generate->height())).y()}};
            for(auto it=after.begin();it!=after.end();++it)captureGeometryStable=captureGeometryStable&&result.value(it.key())==it.value();result["postCaptureGeometry"]=after;result["captureGeometryStable"]=captureGeometryStable;
        }
        QSaveFile receipt(output+".json");QVERIFY(receipt.open(QIODevice::WriteOnly));receipt.write(QJsonDocument(result).toJson());QVERIFY(receipt.commit());
        QVERIFY2(captureGeometryStable,"Capture changed settled layout; keep the generated image and metadata for review");
    }
    void automaticInvoiceChoiceHasReadonlyDetails(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_AUTO_INVOICE"));QVERIFY(QFileInfo::exists(input));
        WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
        ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.show();panel.ImportSources({input,QFileInfo(input).dir().filePath(QStringLiteral("财报.xlsx"))});
        QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY2(panel.Ready(),qPrintable(panel.findChild<QLabel*>("reportImportStatus")->text()));
        QCOMPARE(panel.Selection().value("selectedSheets").toObject().value("purchase").toObject().value("0").toInt(),1);
        panel.findChild<QPushButton*>("reportReviewFiles")->click();auto* details=panel.findChild<QDialog*>("reportMaterialDetails");QVERIFY(details&&details->isVisible());
        auto* table=details->findChild<QTableWidget*>("reportMaterialDetailsTable");QVERIFY(table);QCOMPARE(table->rowCount(),5);QCOMPARE(table->item(0,2)->text(),QStringLiteral("仅附件"));QVERIFY(table->item(1,2)->text().contains(QStringLiteral("已采用")));QVERIFY(table->item(2,2)->text().contains(QStringLiteral("仅附件")));
        QVERIFY(details->findChildren<QComboBox*>().isEmpty());QCOMPARE(panel.Selection().value("appendix").toArray().size(),2);
    }
    void defaultFlowAndProgressiveControls(){
        MainWindow window;window.show();center(window)->click();auto* report=page(window);auto* generate=report->findChild<QPushButton*>("integratedGenerate");
        QVERIFY(!generate->isEnabled());QVERIFY(report->findChild<QRadioButton*>("integratedFormatHtml")->isChecked());QVERIFY(report->findChild<QWidget*>("integratedEquity")->isVisible());
        auto* parameters=report->findChild<AnalysisParametersWidget*>("integratedParameters");QVERIFY(parameters->isVisible());QVERIFY(report->findChild<QLabel*>("integratedParameterSummary")->text().contains(QStringLiteral("默认值")));
        QVERIFY(!report->findChild<QPushButton*>("integratedEditParameters"));auto* industry=parameters->findChild<QComboBox*>("analysisIndustrySelect");industry->setCurrentIndex((industry->currentIndex()+1)%industry->count());
        QVERIFY(report->findChild<QLabel*>("integratedParameterSummary")->text().contains(QStringLiteral("已修改")));QVERIFY(parameters->isVisible());
        equity(report);QVERIFY(generate->isEnabled());QVERIFY(report->findChild<QWidget*>("integratedEquity")->isVisible());report->findChild<QCheckBox*>("reportInclude_equity")->setChecked(false);QVERIFY(!generate->isEnabled());report->findChild<QCheckBox*>("reportInclude_equity")->setChecked(true);QVERIFY(generate->isEnabled());
        QCOMPARE(static_cast<QDoubleSpinBox*>(report->findChild<QTableWidget*>("integratedShareholders")->cellWidget(0,1))->value(),60.0);
    }
    void oneWorkbookChoiceFillsTheOtherFinancialRole(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"));QVERIFY(QFileInfo::exists(input));const QString pdf=QFileInfo(input).dir().filePath(QStringLiteral("财报.pdf"));QVERIFY(QFileInfo::exists(pdf));
        WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.SetAnalysisRoles({"balance","profit"});panel.show();panel.ImportSources({input,pdf});
        auto wait=[&]{QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);};wait();QVERIFY(!panel.Ready());panel.findChild<QPushButton*>("reportReviewFiles")->click();QPointer<QDialog> dialog;for(auto* candidate:panel.findChildren<QDialog*>())if(candidate->isVisible())dialog=candidate;QVERIFY(dialog);
        auto* balance=dialog->findChild<QComboBox*>("reportReview_balance");auto* profit=dialog->findChild<QComboBox*>("reportReview_profit");QVERIFY(balance&&profit);QCOMPARE(balance->currentData().toInt(),-2);QCOMPARE(profit->currentData().toInt(),-2);
        const int option=balance->findData(0);QVERIFY(option>0);balance->setCurrentIndex(option-1);balance->setFocus();QTest::keyClick(balance,Qt::Key_Down);QCOMPARE(balance->currentData().toInt(),0);QCOMPARE(profit->currentData().toInt(),0);
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();wait();QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("appendix").toArray().size(),2);QTRY_VERIFY(!dialog||!dialog->isVisible());
    }
    void reviewCompletionHonorsCancelRevocationAndClose(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"));QVERIFY(QFileInfo::exists(input));
        for(int mode=0;mode<3;++mode){
            WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
            ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.SetAnalysisRoles({"balance","profit"});panel.show();panel.ImportSources({input,QFileInfo(input).dir().filePath(QStringLiteral("财报.pdf"))});
            auto wait=[&]{QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY(!panel.Busy());};wait();QVERIFY(!panel.Ready());panel.findChild<QPushButton*>("reportReviewFiles")->click();
            QPointer<QDialog> dialog;for(auto* candidate:panel.findChildren<QDialog*>())if(candidate->isVisible())dialog=candidate;QVERIFY(dialog);
            for(const QString& role:QStringList{"balance","profit"}){auto* combo=dialog->findChild<QComboBox*>("reportReview_"+role);QVERIFY(combo);combo->setCurrentIndex(combo->findData(0));}
            dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();QVERIFY(panel.Busy());
            if(mode==0)panel.Cancel();else if(mode==1)authorization.Deny();else dialog->reject();wait();
            if(mode==2){QVERIFY(panel.Ready());QTRY_VERIFY(!dialog||!dialog->isVisible());}
            else{QVERIFY(!panel.Ready());QVERIFY(dialog&&dialog->isVisible());QTRY_VERIFY(dialog->findChild<QTextEdit*>("reportReviewIssues")->toPlainText().contains(QStringLiteral("取消")));QVERIFY(dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->isEnabled());}
        }
    }
    void closingPageCancelsItsImport(){
        WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
        auto* panel=new ReportBatchPanel;panel->SetAuthorization(&authorization);panel->SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel->ImportSources({QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_FINANCIAL"))});
        QVERIFY(panel->Busy());QPointer<ReportBatchTask> job=panel->findChild<ReportBatchTask*>();QVERIFY(job);delete panel;QVERIFY(job.isNull());QCoreApplication::processEvents();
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
        dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();wait();QVERIFY(panel.Ready());QCOMPARE(panel.Selection().value("appendix").toArray().size(),1);QTRY_VERIFY(!dialog||!dialog->isVisible());
        QCOMPARE(panel.findChild<QPushButton*>("reportReviewFiles")->text(),QStringLiteral("查看资料"));
    }

    void appendKeepsConfirmedDirectionAndRechecksIdentity(){
        const QString root=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_IDENTITY_DIR"));if(root.isEmpty())QSKIP("Set anonymous identity fixtures");
        WorkAuthorization authorization;authorization.Grant({"purchase-sales-invoices"},60000);ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.SetAnalysisRoles({});panel.show();
        auto wait=[&]{QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);};
        auto review=[&](const QString& side,bool excludeSecond){panel.findChild<QPushButton*>("reportReviewFiles")->click();if(auto* details=panel.findChild<QDialog*>("reportMaterialDetails"))if(details->isVisible())for(auto* button:details->findChildren<QPushButton*>())if(button->text()==QStringLiteral("调整资料")){button->click();break;}QDialog* dialog=nullptr;for(auto* candidate:panel.findChildren<QDialog*>())if(candidate->isVisible())dialog=candidate;QVERIFY(dialog);for(auto* combo:dialog->findChildren<QComboBox*>()){int option=combo->findData(side);if(option>=0)combo->setCurrentIndex(option);}for(auto* check:dialog->findChildren<QCheckBox*>())if(check->accessibleName()==QStringLiteral("排除第2份资料"))check->setChecked(excludeSecond);dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();wait();};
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
        QTRY_VERIFY_WITH_TIMEOUT(!report->property("reportReadinessBusy").toBool(),60000);const auto available=batch->Paths("financial");
        for(const QString& group:QStringList{"financial","tax","invoices","closure","equity"})report->findChild<QCheckBox*>("reportInclude_"+group)->setChecked(false);
        QVERIFY(!batch->Busy());QCOMPARE(batch->Paths("financial"),available);QVERIFY(batch->Ready());QCOMPARE(batch->Paths("appendix").size(),1);QVERIFY(!report->findChild<QPushButton*>("integratedGenerate")->isEnabled());
    }
    void everyImportEntryReadsAllSheets(){
        const QString input=QString::fromLocal8Bit(qgetenv("SYY_REPORT_TEST_MULTISHEET"));if(input.isEmpty())QSKIP("Set SYY_REPORT_TEST_MULTISHEET to the anonymous four-Sheet workbook");QVERIFY(QFileInfo::exists(input));
        for(const auto& entry:QStringList{"reportImportUpload"}){
            WorkAuthorization authorization;authorization.Grant({"financial-statements","purchase-sales-invoices"},60000);
            ReportBatchPanel panel;panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("SYY_REPORT_RUNTIME_ROOT")));panel.show();auto* button=panel.findChild<QToolButton*>(entry);QVERIFY(button);QCOMPARE(button->menu()->actions().size(),2);QCOMPARE(button->popupMode(),QToolButton::MenuButtonPopup);QVERIFY(!panel.findChild<QPushButton*>("reportImportMore"));
            bool selected=false;QTimer::singleShot(200,[&]{for(auto* widget:QApplication::topLevelWidgets())if(auto* dialog=qobject_cast<QFileDialog*>(widget)){selected=true;dialog->setDirectory(QFileInfo(input).absolutePath());dialog->selectFile(QFileInfo(input).fileName());auto* name=dialog->findChild<QLineEdit*>("fileNameEdit");if(name){name->setText(input);QTest::keyClick(name,Qt::Key_Return);}else QMetaObject::invokeMethod(dialog,"accept",Qt::QueuedConnection);}});
            QTimer::singleShot(3000,&panel,[&]{for(auto* widget:QApplication::topLevelWidgets())if(auto* dialog=qobject_cast<QFileDialog*>(widget))dialog->reject();});
            button->click();QVERIFY2(selected,qPrintable(entry));
            QElapsedTimer timer;timer.start();while(panel.Busy()&&timer.elapsed()<60000)QTest::qWait(30);QVERIFY2(panel.Ready(),qPrintable(entry+": "+panel.findChild<QLabel*>("reportImportStatus")->text()));
            const auto files=panel.Catalog().value("files").toArray();QCOMPARE(files.size(),1);QCOMPARE(files[0].toObject().value("inspection").toObject().value("sheets").toArray().size(),4);
            for(const QString& role:QStringList{"balance","profit","cashflow","ledger"}){auto* state=panel.findChild<QLabel*>("reportMaterial_"+role);QVERIFY(state);QVERIFY2(!state->text().contains(QStringLiteral("未提供")),qPrintable(entry+role));}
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
        auto* word=report->findChild<QRadioButton*>("integratedFormatWord");QVERIFY(word);word->setChecked(true);auto* generate=report->findChild<QPushButton*>("integratedGenerate");
        generate->click();report->findChild<QComboBox*>("integratedTheme")->setCurrentIndex(0);finish(report);
        QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
        const QByteArray previous=qgetenv("SYY_WORD_BROWSER_PATH");qputenv("SYY_WORD_BROWSER_PATH","Z:/absent/edge.exe");
        generate->click();finish(report);qputenv("SYY_WORD_BROWSER_PATH",previous);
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
            for(const QString& name:{QString("integratedGenerate"),QString("integratedFormatWord"),QString("integratedShareholders"),QString("integratedParameterSummary")}){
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
        QVERIFY(!report->findChild<QPushButton*>("integratedGenerate")->isEnabled());
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
        QVERIFY(opened.isEmpty());QVERIFY(QDir(output.path()).entryList(QDir::Files).isEmpty());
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
        QCOMPARE(text.count(QRegularExpression("<section\\b[^>]*data-report-key=")),2);QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));
        QCOMPARE(text.count("data-status='missing'"),0);QVERIFY(text.contains("data-report-key='exchange' data-status='template'"));QVERIFY(text.contains("srcdoc="));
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
        QTimer::singleShot(50,[]{for(auto* widget:QApplication::topLevelWidgets())if(auto* question=qobject_cast<QMessageBox*>(widget))question->button(QMessageBox::Yes)->click();});
        report->findChild<QPushButton*>("reportClearFiles")->click();
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(opened.size(),1);QFile html(opened.first().toLocalFile());QVERIFY(html.open(QIODevice::ReadOnly));const QString text=QString::fromUtf8(html.readAll());
        QVERIFY(text.contains("data-report-key='equity' data-status='ready'"));QVERIFY(!text.contains("data-report-key='appendix'"));
        authorization.Deny();QTest::qWait(200);QVERIFY(!report->findChild<QPushButton*>("integratedOpen"));
        const int count=QDir(output.path()).entryList({"*.html"},QDir::Files).size();
        report->findChild<QPushButton*>("integratedGenerate")->click();finish(report);
        QCOMPARE(QDir(output.path()).entryList({"*.html"},QDir::Files).size(),count);
        QCOMPARE(opened.size(),1);QVERIFY(!report->findChild<QCheckBox*>("reportInclude_equity")->isEnabled());
        QCOMPARE(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget(),static_cast<QWidget*>(report));
    }
    void cancellationAndParameterEditDiscardResult(){
        QTemporaryDir output;MainWindow window;window.show();center(window)->click();auto* report=page(window);report->SetOutputDirectory(output.path());equity(report);
        report->findChild<QPushButton*>("integratedGenerate")->click();report->findChild<QPushButton*>("integratedCancel")->click();finish(report);
        QCOMPARE(report->findChild<QLabel*>("integratedReportStatus")->text(),QStringLiteral("已取消生成"));
        QVERIFY(QDir(output.path()).entryList({"*.html"},QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
        report->findChild<QPushButton*>("integratedGenerate")->click();report->findChild<QComboBox*>("integratedTheme")->setCurrentIndex(0);finish(report);
        QCOMPARE(report->findChild<QLabel*>("integratedReportStatus")->text(),QStringLiteral("输入或授权已改变，本次结果作废，请重新生成。"));
        QVERIFY(QDir(output.path()).entryList({"*.html"},QDir::Files).isEmpty());QVERIFY(opened.isEmpty());
    }
    void nativeLayout(){
        MainWindow window;window.show();center(window)->click();window.resize(1366,768);auto* report=page(window);QTest::qWait(80);
        QCOMPARE(window.size(),QSize(1366,768));QVERIFY(!report->findChild<QScrollArea*>("reportCenterInputs"));
        for(const QString& name:{QString("reportBatchPanel"),QString("integratedParameterSummary"),QString("integratedFormatWord"),QString("integratedGenerate")}){
            auto* widget=report->findChild<QWidget*>(name);QVERIFY(widget);QVERIFY(window.rect().contains(QRect(widget->mapTo(&window,QPoint()),widget->size())));
        }
    }
    void reportMinimumRestoresAcrossAllStackRoutes(){
        MainWindow window;window.show();const QSize minimum=window.minimumSize();auto* stack=window.findChild<QStackedWidget*>("workspaceStack");QVERIFY(stack);
        auto* initial=stack->currentWidget();center(window)->click();QCOMPARE(window.minimumSize(),minimum);
        window.resize(1600,900);stack->setCurrentWidget(initial);QCOMPARE(window.minimumSize(),minimum);QCOMPARE(window.size(),QSize(1600,900));
        center(window)->click();QCOMPARE(window.minimumSize(),minimum);QCOMPARE(window.size(),QSize(1600,900));
        auto* account=window.findChild<QWidget*>("accountUnavailablePage");QVERIFY(account);stack->setCurrentWidget(account);QCOMPARE(window.minimumSize(),minimum);
        center(window)->click();window.resize(1366,768);QTest::qWait(80);QCOMPARE(window.size(),QSize(1366,768));
        auto* viewport=window.findChild<QScrollArea*>("applicationViewport");QVERIFY(viewport);QCOMPARE(viewport->horizontalScrollBar()->maximum(),0);QCOMPARE(viewport->verticalScrollBar()->maximum(),0);
    }
};
QTEST_MAIN(ReportCenterTest)
#include "report-center-test.moc"
