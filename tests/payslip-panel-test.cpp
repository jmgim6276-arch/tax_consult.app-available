#include "payslippanel.h"
#include <QtTest>

class MockMail : public PayslipService {
public:
    int submitted=0,queried=0;QJsonObject sent;
    void Request(const QString& action,const QJsonObject& data,const Reply& reply) override {
        if(action=="status"){reply({{"available",true},{"sender","system@example.invalid"},{"senderRevision","mock-1"}},{});return;}
        if(action=="recover"){reply({{"definitiveFailure",true},{"recoveryRequired",false}},"no_recovery_record");return;}
        if(action=="submit"){++submitted;sent=data;reply({},"network_unknown");return;}
        if(action=="query"){
            ++queried;QJsonArray items;for(const auto& v:sent["messages"].toArray())items.append(QJsonObject{{"sourceRow",v.toObject()["sourceRow"]},{"state","accepted"}});
            reply({{"id","mock-task"},{"revision","1"},{"complete",true},{"items",items},{"counts",QJsonObject{{"awaitingUpload",0},{"uploaded",0},{"queued",0},{"sending",0},{"accepted",items.size()},{"failed",0},{"unknown",0},{"cancelled",0}}}},{});return;
        }
        reply({},"unsupported");
    }
};

class PayslipPanelTest : public QObject {
    Q_OBJECT
    static QJsonObject Task(const QStringList& states,const QString& revision="7") {
        QJsonObject counts{{"awaitingUpload",0},{"uploaded",0},{"queued",0},{"sending",0},{"accepted",0},{"failed",0},{"unknown",0},{"cancelled",0}};QJsonArray items;bool complete=true;int row=2;
        for(const auto& state:states){counts[state]=counts[state].toInt()+1;items.append(QJsonObject{{"sourceRow",row++},{"state",state},{"retryAllowed",state=="failed"}});if(state=="queued"||state=="sending"||state=="uploaded")complete=false;}
        return {{"id","task-1"},{"key","key-1"},{"revision",revision},{"displayName",QStringLiteral("合成人事")},{"senderRevision","7"},{"complete",complete},{"counts",counts},{"items",items},{"originalDraftLoaded",true},{"recoveryRequired",states.contains("unknown")},{"cancel_allowed",!complete}};
    }
    static QJsonObject Draft() {
        QJsonArray messages;for(int row=2;row<=3;++row)messages.append(QJsonObject{{"sourceRow",row},{"name",QStringLiteral("合成员工%1").arg(row)},{"recipient",QString("employee%1@example.invalid").arg(row)},{"subject",QStringLiteral("冻结标题")},{"body",QStringLiteral("冻结正文")},{"filename",QString("pay_%1.xlsx").arg(row)}});
        return {{"key","draft-key"},{"messages",messages},{"sender","system@example.invalid"},{"displayName",QStringLiteral("合成人事")}};
    }
private slots:
    void editingKeepsCurrentEmployeeUntilValidationIsRequested(){
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);
        panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        grid->setCurrentCell(1,6);
        grid->item(0,3)->setText("invalid");
        grid->item(1,2)->setText(QStringLiteral("匿名乙"));
        QCOMPARE(grid->currentRow(),1);QCOMPARE(grid->currentColumn(),6);
        QVERIFY(grid->item(0,4)->data(Qt::UserRole).toBool());
        QCOMPARE(grid->item(0,0)->checkState(),Qt::Unchecked);
        grid->setCurrentCell(0,6);panel.findChild<QPushButton*>("payslipPreview")->click();
        QCOMPARE(grid->currentRow(),0);QCOMPARE(grid->currentColumn(),4);QVERIFY(!grid->isColumnHidden(1));
    }
    void sendAvailabilityIsVisibleAndRefreshNeverSubmits(){
        class StatusMail:public MockMail {
        public:
            bool ready=false;int statusCalls=0;
            void Request(const QString& action,const QJsonObject& data,const Reply& reply)override{
                if(action=="status"){++statusCalls;reply({{"available",ready},{"sender","private-sender@example.invalid"},{"senderRevision","mock-1"},{"message","private-sender@example.invalid"}},{});return;}
                MockMail::Request(action,data,reply);
            }
        }mail;
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);panel.show();
        auto* hint=panel.findChild<QLabel*>("payslipSendHint");auto* send=panel.findChild<QPushButton*>("payslipSend");auto* refresh=panel.findChild<QPushButton*>("payslipRefreshService");
        QVERIFY(hint&&hint->isVisible());QVERIFY(!send->isEnabled());QVERIFY(hint->text().contains(QStringLiteral("暂不可用")));QVERIFY(!hint->text().contains("@"));
        QVERIFY(refresh->isEnabled());mail.ready=true;refresh->click();QCOMPARE(mail.statusCalls,2);QCOMPARE(mail.submitted,0);
        QVERIFY(hint->text().contains(QStringLiteral("先导入")));QVERIFY(!send->isEnabled());QVERIFY(panel.findChild<QLabel*>("payslipSender")->isHidden());
        panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        QTRY_VERIFY_WITH_TIMEOUT(send->isEnabled(),15000);QCOMPARE(hint->text(),QStringLiteral("发送服务可用。"));
        auto* subject=panel.findChild<QLineEdit*>("payslipSubject");auto* body=panel.findChild<QPlainTextEdit*>("payslipBody");auto* grid=panel.findChild<QTableWidget*>("payslipTable");
        subject->setText(QStringLiteral("保留标题"));body->setPlainText(QStringLiteral("保留正文"));
        panel.findChild<QRadioButton*>("payslipAllColumns")->setChecked(true);const int columnCount=grid->columnCount();
        refresh->click();QCOMPARE(grid->rowCount(),2);QCOMPARE(grid->columnCount(),columnCount);QVERIFY(panel.findChild<QRadioButton*>("payslipAllColumns")->isChecked());QCOMPARE(subject->text(),QStringLiteral("保留标题"));QCOMPARE(body->toPlainText(),QStringLiteral("保留正文"));QCOMPARE(mail.submitted,0);
        auth.Deny();QTRY_VERIFY_WITH_TIMEOUT(!send->isEnabled(),1500);QVERIFY(hint->text().contains(QStringLiteral("请登录")));QVERIFY(!refresh->isEnabled());QCOMPARE(mail.submitted,0);
    }
    void pendingServiceStatusRemainsDisabledAndDoesNotExposeSender(){
        class PendingMail:public MockMail {
        public:
            Reply pending;
            void Request(const QString& action,const QJsonObject& data,const Reply& reply)override{if(action=="status"){pending=reply;return;}MockMail::Request(action,data,reply);}
        }mail;
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);panel.show();
        auto* hint=panel.findChild<QLabel*>("payslipSendHint");auto* refresh=panel.findChild<QPushButton*>("payslipRefreshService");
        QVERIFY(hint->text().contains(QStringLiteral("正在核对")));QVERIFY(!refresh->isEnabled());
        mail.pending({},"network_error");QVERIFY(hint->text().contains(QStringLiteral("暂不可用")));QVERIFY(refresh->isEnabled());QCOMPARE(mail.submitted,0);
    }
    void staleServiceReplyCannotEnableNewAuthorization(){
        class PendingMail:public MockMail {
        public:
            Reply pending;
            void Request(const QString& action,const QJsonObject& data,const Reply& reply)override{if(action=="status"){pending=reply;return;}MockMail::Request(action,data,reply);}
        }mail;
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);panel.show();
        auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);mail.pending({{"available",true},{"sender","old-account@example.invalid"},{"senderRevision","mock-1"}},{});
        QVERIFY(!panel.findChild<QPushButton*>("payslipSend")->isEnabled());QVERIFY(!panel.findChild<QLabel*>("payslipSendHint")->text().contains(QStringLiteral("服务可用")));QCOMPARE(mail.submitted,0);
    }
    void hiddenPanelStopsLocalWorkerBeforeAnyResultOrDialog(){
#ifdef Q_OS_WIN
        QTemporaryDir runtime;QVERIFY(QDir().mkpath(runtime.filePath("runtime/python")));QVERIFY(QFile::copy(QCoreApplication::applicationFilePath(),runtime.filePath("runtime/python/python.exe")));
        const auto pidFile=runtime.filePath("child.pid");qputenv("PAYSLIP_CHILD_PID",pidFile.toLocal8Bit());
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(runtime.path());panel.show();panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        QTRY_VERIFY_WITH_TIMEOUT(QFileInfo::exists(pidFile),10000);QFile pid(pidFile);QVERIFY(pid.open(QIODevice::ReadOnly));const DWORD child=pid.readAll().trimmed().toULong();HANDLE handle=OpenProcess(SYNCHRONIZE,FALSE,child);QVERIFY(handle);
        panel.hide();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),3000);const auto stopped=WaitForSingleObject(handle,3000);CloseHandle(handle);QCOMPARE(stopped,DWORD(WAIT_OBJECT_0));QTest::qWait(100);QCOMPARE(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),0);QVERIFY(!panel.findChild<QDialog*>("payslipPreviewDialog"));QVERIFY(!panel.findChild<QLabel*>("payslipStatus")->text().contains(QStringLiteral("已准备完成")));qunsetenv("PAYSLIP_CHILD_PID");
#endif
    }
    void hiddenPanelPausesUnknownSubmissionAndResumesOnlyManually(){
        WorkAuthorization auth(false);MockMail mail;PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.SetService(&mail);panel.show();panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("合成人事"));QTimer answer;answer.setInterval(10);connect(&answer,&QTimer::timeout,&panel,[&]{if(auto* box=panel.findChild<QMessageBox*>("payslipSendConfirmation"))box->button(QMessageBox::Yes)->click();});answer.start();panel.findChild<QPushButton*>("payslipSend")->click();QTRY_COMPARE_WITH_TIMEOUT(mail.submitted,1,15000);panel.hide();
        auto* poll=panel.findChild<QTimer*>("payslipTaskPoll");QVERIFY(!poll->isActive());QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);QCOMPARE(mail.queried,0);QCOMPARE(mail.submitted,1);QVERIFY(panel.Busy());panel.show();QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);QCOMPARE(mail.queried,0);panel.findChild<QPushButton*>("payslipTaskQuery")->click();QCOMPARE(mail.queried,1);QCOMPARE(mail.submitted,1);
    }
    void senderSettingsIsLocalAndClosesWhenPanelHidden(){
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.show();
        panel.findChild<QPushButton*>("payslipSenderSettings")->click();
        QPointer<QDialog> settings=panel.findChild<QDialog*>("payslipSenderDialog");QVERIFY(settings&&settings->isVisible());
        panel.hide();QCoreApplication::processEvents();QVERIFY(!settings||!settings->isVisible());
        QVERIFY(!panel.findChild<QTimer*>("payslipTaskPoll")->isActive());
    }
    void originalBindingKeepsTaskIdentityAndNeverSubmits(){
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);QStringList actions;bool wrong=true;
        view.SetDispatch([&](const QString& action,const QJsonObject&,const PayslipService::Reply& reply){actions<<action;auto task=Task({"failed","unknown"});task["originalDraftLoaded"]=action=="bind-draft";if(action=="bind-draft"&&wrong)task["key"]="replacement-key";reply(task,{});});view.Recover();
        QVERIFY(view.NeedsOriginalDraft());QVERIFY(view.CanBindOriginal());view.BindOriginal(Draft(),{});QVERIFY(view.NeedsOriginalDraft());QVERIFY(!view.OriginalLoaded());QVERIFY(!view.CanBindOriginal());
        wrong=false;view.findChild<QPushButton*>("payslipTaskQuery")->click();view.BindOriginal(Draft(),{});QVERIFY(view.OriginalLoaded());QVERIFY(!view.NeedsOriginalDraft());QCOMPARE(actions,(QStringList{"recover","bind-draft","query","bind-draft"}));
    }
    void lateOriginalBindingAfterAuthorizationChangeIsIgnored(){
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipTaskView view;view.SetAuthorization(&auth);PayslipService::Reply held;
        view.SetDispatch([&](const QString& action,const QJsonObject&,const PayslipService::Reply& reply){if(action=="bind-draft")held=reply;else{auto task=Task({"failed","unknown"});task["originalDraftLoaded"]=false;reply(task,{});}});view.Recover();view.BindOriginal(Draft(),{});QVERIFY(bool(held));auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);held(Task({"failed","unknown"}),{});QVERIFY(!view.OriginalLoaded());QTest::qWait(300);QVERIFY(!view.Busy());
    }
    void recoveredPanelReimportsPreviewsAndBindsBeforeSeparateRetry(){
        class RecoveryMail:public PayslipService {
        public:
            QJsonObject state,sent;int submitted=0,bound=0,retried=0;
            void Request(const QString& action,const QJsonObject& data,const Reply& reply)override{
                if(action=="status"){reply({{"available",false},{"sender","system@example.invalid"},{"senderRevision","7"}},{});return;}
                if(action=="submit"){++submitted;reply({},"unexpected-submit");return;}
                if(action=="bind-draft"){++bound;sent=data;state["originalDraftLoaded"]=true;}
                if(action=="retry")++retried;
                reply(state,{});
            }
        }mail;
        mail.state=Task({"failed","unknown"});mail.state["originalDraftLoaded"]=false;
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.SetService(&mail);panel.show();
        QString details;int confirmations=0;QTimer driver;driver.setInterval(10);
        connect(&driver,&QTimer::timeout,&panel,[&]{
            if(auto* file=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){const auto path=QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE"));file->setDirectory(QFileInfo(path).absolutePath());file->selectFile(path);if(auto* edit=file->findChild<QLineEdit*>("fileNameEdit"))edit->setText(path);QMetaObject::invokeMethod(file,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}
            if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))if(box->objectName()=="payslipOriginalConfirmation"||box->objectName()=="payslipTaskRetryConfirmation"){++confirmations;details=box->detailedText();box->button(QMessageBox::Yes)->click();}
        });driver.start();
        panel.findChild<QPushButton*>("payslipTaskOriginal")->click();auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));QCOMPARE(panel.findChild<QLineEdit*>("payslipDisplayName")->text(),QStringLiteral("合成人事"));QVERIFY(!panel.findChild<QPushButton*>("payslipSend")->isEnabled());
        panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
        panel.findChild<QPushButton*>("payslipBindOriginal")->click();QTRY_COMPARE_WITH_TIMEOUT(mail.bound,1,15000);QCOMPARE(mail.submitted,0);QCOMPARE(confirmations,1);QVERIFY(details.contains("employee1@example.invalid"));QVERIFY(details.contains("1,234.50"));QVERIFY(!mail.sent["messages"].toArray().first().toObject()["attachment"].toString().isEmpty());QVERIFY(!panel.findChild<QLineEdit*>("payslipCompany")->isEnabled());
        auto* table=panel.findChild<QTableWidget*>("payslipTaskTable");table->item(0,0)->setCheckState(Qt::Checked);QVERIFY(!table->item(1,0)->flags().testFlag(Qt::ItemIsUserCheckable));panel.findChild<QPushButton*>("payslipTaskRetry")->click();QCOMPARE(mail.retried,1);QCOMPARE(confirmations,2);QCOMPARE(mail.submitted,0);
    }
    void importDialogAuthorizationChangeDoesNotLoadUnderNewGrant(){
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        QTimer driver;driver.setInterval(10);connect(&driver,&QTimer::timeout,&panel,[&]{if(auto* file=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){driver.stop();auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);const auto path=QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE"));file->selectFile(path);if(auto* edit=file->findChild<QLineEdit*>("fileNameEdit"))edit->setText(path);QMetaObject::invokeMethod(file,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}});driver.start();panel.findChild<QPushButton*>("payslipImport")->click();QTest::qWait(350);QCOMPARE(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),0);
    }
    void recoveryWithoutWorkbookOnlyQueriesAndUsesBatchCounts() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);QStringList actions;QStringList states;for(int i=0;i<60;++i)states<<"accepted";
        view.SetDispatch([&](const QString& action,const QJsonObject&,const PayslipService::Reply& reply){actions<<action;reply(Task(states),{});});view.Recover();
        QCOMPARE(actions,QStringList{"recover"});QVERIFY(view.Busy());QVERIFY(view.findChild<QLabel*>("payslipTaskSummary")->text().contains(QStringLiteral("本批60人")));QCOMPARE(view.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),60);
        QVERIFY(!view.findChild<QPushButton*>("payslipTaskRetry")->isEnabled());QVERIFY(view.findChild<QPushButton*>("payslipTaskClose")->isEnabled());
    }
    void queryBudgetPausesAndManualQueryResumesSameTask() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);int submits=0,queries=0;QString lastId;
        view.SetDispatch([&](const QString& action,const QJsonObject& data,const PayslipService::Reply& reply){if(action=="submit")++submits;if(action=="query"){++queries;lastId=data["id"].toString();}reply(Task({"queued"}),{});});view.Submit(Draft(),{});
        auto* poll=view.findChild<QTimer*>("payslipTaskPoll");for(int i=0;i<22;++i)QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);
        QCOMPARE(submits,1);QCOMPARE(queries,20);QVERIFY(!poll->isActive());QVERIFY(view.Busy());QVERIFY(view.findChild<QLabel*>("payslipTaskSummary")->text().contains(QStringLiteral("自动查询已暂停")));
        view.findChild<QPushButton*>("payslipTaskQuery")->click();QCOMPARE(queries,21);QCOMPARE(lastId,QString("task-1"));QVERIFY(poll->isActive());
    }
    void stopPollingDoesNotCancelOrResend() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);QStringList actions;
        view.SetDispatch([&](const QString& action,const QJsonObject&,const PayslipService::Reply& reply){actions<<action;reply(Task({"queued"}),{});});view.Submit(Draft(),{});
        view.findChild<QPushButton*>("payslipTaskPause")->click();auto* poll=view.findChild<QTimer*>("payslipTaskPoll");QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);QCOMPARE(actions,QStringList{"submit"});QVERIFY(view.Busy());QVERIFY(!poll->isActive());
    }
    void retryOnlySelectedFailedRowsWithFrozenDetailsAndRevision() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);QJsonObject retry;int retries=0;QString details;
        view.SetDispatch([&](const QString& action,const QJsonObject& data,const PayslipService::Reply& reply){if(action=="retry"){++retries;retry=data;reply(Task({"queued","unknown"},"8"),{});}else reply(Task({"failed","unknown"}),{});});
        view.Submit(Draft(),QJsonArray{QJsonObject{{"sourceRow",2},{"fields",QJsonArray{QJsonArray{QStringLiteral("实发"),QString("1,234.50")}}}}});
        auto* table=view.findChild<QTableWidget*>("payslipTaskTable");QVERIFY(table->item(0,0)->flags().testFlag(Qt::ItemIsUserCheckable));QVERIFY(!table->item(1,0)->flags().testFlag(Qt::ItemIsUserCheckable));table->item(0,0)->setCheckState(Qt::Checked);
        QTimer answer;answer.setInterval(10);connect(&answer,&QTimer::timeout,&view,[&]{if(auto* box=view.findChild<QMessageBox*>("payslipTaskRetryConfirmation")){answer.stop();details=box->detailedText();QCOMPARE(box->defaultButton(),box->button(QMessageBox::No));box->button(QMessageBox::Yes)->click();}});answer.start();view.findChild<QPushButton*>("payslipTaskRetry")->click();
        QCOMPARE(retries,1);QCOMPARE(retry["sourceRows"].toArray(),QJsonArray{2});QCOMPARE(retry["expectedRevision"].toString(),QString("7"));QVERIFY(retry["confirmed"].toBool());QVERIFY(details.contains("employee2@example.invalid"));QVERIFY(!details.contains("employee3@example.invalid"));QVERIFY(details.contains(QStringLiteral("冻结正文")));QVERIFY(details.contains("1,234.50"));
    }
    void unknownTerminalTaskCannotCloseOrRetry() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);view.SetDispatch([&](const QString&,const QJsonObject&,const PayslipService::Reply& reply){auto result=Task({"unknown"});result["recoveryRequired"]=false;reply(result,{});});view.Submit(Draft(),{});
        QVERIFY(view.Busy());QVERIFY(!view.findChild<QPushButton*>("payslipTaskClose")->isEnabled());QVERIFY(!view.findChild<QPushButton*>("payslipTaskRetry")->isEnabled());QVERIFY(!view.findChild<QTimer*>("payslipTaskPoll")->isActive());
    }
    void cancelIsExplicitAndCarriesExpectedRevision() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);QJsonObject cancelled;int cancels=0;
        view.SetDispatch([&](const QString& action,const QJsonObject& data,const PayslipService::Reply& reply){if(action=="cancel"){++cancels;cancelled=data;reply(Task({"cancelled"},"8"),{});}else reply(Task({"queued"}),{});});view.Submit(Draft(),{});QVERIFY(view.CanCancel());
        QTimer answer;answer.setInterval(10);connect(&answer,&QTimer::timeout,&view,[&]{if(auto* box=view.findChild<QMessageBox*>("payslipTaskCancelConfirmation")){answer.stop();box->button(QMessageBox::Yes)->click();}});answer.start();view.Cancel();
        QCOMPARE(cancels,1);QVERIFY(cancelled["confirmed"].toBool());QCOMPARE(cancelled["expectedRevision"].toString(),QString("7"));QVERIFY(view.Busy());QVERIFY(view.findChild<QPushButton*>("payslipTaskClose")->isEnabled());
    }
    void revocationDuringConfirmationAndLateQueryCannotRestoreTask() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipTaskView view;view.SetAuthorization(&auth);int cancels=0;PayslipService::Reply held;
        view.SetDispatch([&](const QString& action,const QJsonObject&,const PayslipService::Reply& reply){if(action=="cancel")++cancels;if(action=="query")held=reply;else reply(Task({"queued"}),{});});view.Submit(Draft(),{});
        QTimer answer;answer.setInterval(10);connect(&answer,&QTimer::timeout,&view,[&]{if(auto* box=view.findChild<QMessageBox*>("payslipTaskCancelConfirmation")){answer.stop();auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);box->button(QMessageBox::Yes)->click();}});answer.start();view.Cancel();QCOMPARE(cancels,0);QTest::qWait(300);QVERIFY(!view.Busy());
        view.findChild<QPushButton*>("payslipTaskQuery")->click(); // recovery gets a fresh task
        view.findChild<QPushButton*>("payslipTaskQuery")->click();QVERIFY(bool(held));auth.Deny();QTest::qWait(300);held(Task({"accepted"}),{});QVERIFY(!view.Busy());QCOMPARE(view.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),0);
    }
    void queryErrorStopsPollingAndKeepsOriginalTaskUntilManualQuery() {
        WorkAuthorization auth(false);PayslipTaskView view;view.SetAuthorization(&auth);int queries=0;QString recoveredId;
        view.SetDispatch([&](const QString& action,const QJsonObject& data,const PayslipService::Reply& reply){if(action=="query"){++queries;recoveredId=data["id"].toString();reply({{"recoveryRequired",true}},QStringLiteral("连接暂不可用"));}else reply(Task({"queued"}),{});});view.Submit(Draft(),{});
        auto* poll=view.findChild<QTimer*>("payslipTaskPoll");QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);QCOMPARE(queries,1);QVERIFY(!poll->isActive());QVERIFY(view.Busy());QVERIFY(!view.CanCancel());view.findChild<QPushButton*>("payslipTaskQuery")->click();QCOMPARE(queries,2);QCOMPARE(recoveredId,QString("task-1"));
    }
    void immediateManualQueryCannotAdoptChangedAuthorization() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipTaskView view;view.SetAuthorization(&auth);int requests=0;
        view.SetDispatch([&](const QString&,const QJsonObject&,const PayslipService::Reply& reply){++requests;reply(Task({"queued"}),{});});view.Submit(Draft(),{});QCOMPARE(requests,1);
        auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);view.findChild<QPushButton*>("payslipTaskQuery")->click();QCOMPARE(requests,1);QTest::qWait(300);QVERIFY(!view.Busy());
    }
    void definitiveSubmitRefusalReleasesOnlyWithAllExplicitFlags() {
        WorkAuthorization auth(false);
        const QJsonObject known{{"definitiveFailure",true},{"queryRequired",false},{"recoveryRequired",false}};
        for(int missing=-1;missing<3;++missing){
            PayslipTaskView view;view.SetAuthorization(&auth);auto flags=known;
            if(missing>=0)flags.remove(QStringList{"definitiveFailure","queryRequired","recoveryRequired"}[missing]);
            view.SetDispatch([&](const QString&,const QJsonObject&,const PayslipService::Reply& reply){reply(flags,QStringLiteral("发件设置已变化"));});view.Submit(Draft(),{});
            QCOMPARE(view.Busy(),missing>=0);QVERIFY(!view.CanCancel());
        }
    }
    void referenceSurfaceAndOptionalSender() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.resize(1000,680);panel.show();
        QVERIFY(!panel.findChild<QLabel*>("payslipSender")->isVisible());
        QVERIFY(!panel.findChild<QLineEdit*>("payslipCompany")->isVisible());
        QVERIFY(!panel.findChild<QLineEdit*>("payslipDisplayName")->isVisible());
        QVERIFY(!panel.findChild<QPushButton*>("payslipPreview")->isVisible());
        QVERIFY(!panel.findChild<QPushButton*>("payslipExport")->isVisible());
        QVERIFY(!panel.findChild<QPushButton*>("payslipTaskQuery")->isVisible());
        QVERIFY(PayslipMailEditor::DisplayError("").isEmpty());
        panel.findChild<QPushButton*>("payslipSenderSettings")->click();
        auto* settings=panel.findChild<QDialog*>("payslipSenderDialog");QVERIFY(settings);
        auto* name=settings->findChild<QLineEdit*>("payslipOptionalDisplayName");QVERIFY(name);QVERIFY(name->width()>=280);name->clear();
        settings->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        QVERIFY(panel.findChild<QLineEdit*>("payslipDisplayName")->text().isEmpty());
    }
    void selectedColumnsDriveActualAttachmentWithoutNameOrEmail() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);
        panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        QTimer choose;choose.setInterval(20);connect(&choose,&QTimer::timeout,&panel,[&]{
            auto* dialog=panel.findChild<QDialog*>("payslipColumnsDialog");if(!dialog||!dialog->isVisible())return;choose.stop();
            auto* list=dialog->findChild<QListWidget*>("payslipColumnList");
            for(int i=0;i<list->count();++i)list->item(i)->setCheckState(list->item(i)->data(Qt::UserRole).toInt()==2?Qt::Checked:Qt::Unchecked);
            dialog->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->click();
        });choose.start();panel.findChild<QPushButton*>("payslipDisplayColumns")->click();
        QVERIFY(!panel.findChild<QLabel*>("payslipStatus")->text().contains(QStringLiteral("双击")));
        QVERIFY(grid->isColumnHidden(6));QVERIFY(grid->isColumnHidden(7));QVERIFY(!grid->isColumnHidden(8));
        panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);
        const auto text=panel.findChild<QTextBrowser*>("payslipPreviewText")->toPlainText();
        QVERIFY(!text.contains(QStringLiteral("请填写公司名称")));QVERIFY(!text.contains(QStringLiteral("请填写发件显示名称")));
        panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
        panel.findChild<QRadioButton*>("payslipAllColumns")->click();QVERIFY(!grid->isColumnHidden(6));
        panel.findChild<QRadioButton*>("payslipSelectedColumns")->click();QVERIFY(grid->isColumnHidden(6));
    }
    void templateUnicodeAliasesAndSinglePass() {
        QString error;const QMap<QString,QString> values{{QStringLiteral("姓名"),QStringLiteral("甲（公司名称）")},{QStringLiteral("公司名称"),QStringLiteral("合成公司")},{QStringLiteral("工资所属月份"),QStringLiteral("2026年11月")}};
        QCOMPARE(PayslipMailEditor::Expand(QStringLiteral("{姓名}(工资所属月份)（公司名称）"),values,50,QStringLiteral("邮件标题"),&error,true),QStringLiteral("甲（公司名称）2026年11月合成公司"));QVERIFY(error.isEmpty());
        const QString emoji=QString::fromUtf8("😀");QCOMPARE(PayslipMailEditor::Count(emoji.repeated(50)),50);
        PayslipMailEditor::Expand(emoji.repeated(51),values,50,QStringLiteral("邮件标题"),&error,true);QVERIFY(error.contains(QStringLiteral("超出1字")));
        error.clear();PayslipMailEditor::Expand(QStringLiteral("（未知）"),values,50,QStringLiteral("邮件标题"),&error,true);QVERIFY(error.contains(QStringLiteral("未知变量")));
        error.clear();PayslipMailEditor::Expand(QStringLiteral("（姓名"),values,50,QStringLiteral("邮件标题"),&error,true);QVERIFY(error.contains(QStringLiteral("括号不完整")));
        QVERIFY(!PayslipMailEditor::DisplayError(QStringLiteral("x\r\nBcc:a")).isEmpty());
        error.clear();auto injected=values;injected[QStringLiteral("姓名")]=QStringLiteral("甲\r\nBcc:other");PayslipMailEditor::Expand(QStringLiteral("{姓名}"),injected,50,QStringLiteral("邮件标题"),&error,true);QVERIFY(error.contains(QStringLiteral("换行")));error.clear();PayslipMailEditor::Expand(QStringLiteral("{姓名}"),injected,50,QStringLiteral("任意文案"),&error,true);QVERIFY(!error.isEmpty());
    }
    void restoreIsIndependentAndCounterDoesNotTruncate() {
        PayslipMailEditor editor;editor.resize(900,500);editor.show();editor.company->setText(QStringLiteral("合成公司"));editor.displayName->setText(QStringLiteral("合成人事"));editor.subject->setText(QString(51,QChar('x')));editor.body->setPlainText(QStringLiteral("保留的私人正文"));
        QCOMPARE(editor.subject->text().size(),51);QVERIFY(editor.findChild<QLabel*>("payslipSubjectCount")->text().contains(QStringLiteral("超限")));
        QTimer answer;answer.setInterval(20);bool restore=false;connect(&answer,&QTimer::timeout,&editor,[&]{if(auto* b=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))if(b->objectName()=="payslipRestorePrompt")b->button(restore?QMessageBox::Yes:QMessageBox::No)->click();});answer.start();
        editor.findChild<QPushButton*>("payslipResetSubject")->click();QCOMPARE(editor.subject->text().size(),51);
        restore=true;editor.findChild<QPushButton*>("payslipResetSubject")->click();QCOMPARE(editor.subject->text(),PayslipMailEditor::DefaultSubject());
        QCOMPARE(editor.body->toPlainText(),QStringLiteral("保留的私人正文"));QCOMPARE(editor.company->text(),QStringLiteral("合成公司"));QCOMPARE(editor.displayName->text(),QStringLiteral("合成人事"));
        editor.subject->setFocus();QTest::qWait(10);editor.subject->setCursorPosition(0);editor.subject->insert(QStringLiteral("（姓名）"));QVERIFY(editor.subject->text().startsWith(QStringLiteral("（姓名）")));
    }
    void controlCharactersAreValidatedInTemplateAndEmployeeValues() {
        QString error;QMap<QString,QString> values{{QStringLiteral("姓名"),QString("x")+QChar(0)}};
        PayslipMailEditor::Expand(QStringLiteral("{姓名}"),values,50,QStringLiteral("标题"),&error,true);QVERIFY(error.contains(QStringLiteral("控制字符")));
        error.clear();PayslipMailEditor::Expand(QString("body")+QChar(127),values,500,QStringLiteral("正文"),&error);QVERIFY(error.contains(QStringLiteral("控制字符")));
        error.clear();QCOMPARE(PayslipMailEditor::Expand(QString("a\r\nb\tc"),values,500,QStringLiteral("正文"),&error),QString("a\nb\tc"));QVERIFY(error.isEmpty());
        error.clear();PayslipMailEditor::Expand(QString("a\tb"),values,50,QStringLiteral("标题"),&error,true);QVERIFY(!error.isEmpty());
        QVERIFY(!PayslipMailEditor::DisplayError(QString("HR")+QChar(0x2028)).isEmpty());
    }
    void badMailStillExportsAndLaterRowIsValidated() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("合成人事"));
        grid->item(1,2)->setText(QString(51,QChar(0x957F)));panel.findChild<QLineEdit*>("payslipSubject")->setText(QStringLiteral("{姓名}"));QVERIFY(panel.findChild<QLabel*>("payslipMailValidation")->text().contains(QStringLiteral("第3行")));
        panel.findChild<QLineEdit*>("payslipDisplayName")->clear();panel.findChild<QPlainTextEdit*>("payslipBody")->setPlainText(QStringLiteral("{未知}"));
        QTemporaryDir out;QTimer driver;driver.setInterval(20);int prompts=0;connect(&driver,&QTimer::timeout,&panel,[&]{if(auto* folder=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){folder->setDirectory(out.path());folder->selectFile(out.path());folder->findChild<QLineEdit*>("fileNameEdit")->setText(out.path());QMetaObject::invokeMethod(folder,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}for(auto* box:panel.findChildren<QMessageBox*>("invoiceBatchCompletionPrompt"))if(box->isVisible()){++prompts;box->button(QMessageBox::No)->click();}});driver.start();
        panel.findChild<QPushButton*>("payslipExport")->click();QTRY_COMPARE_WITH_TIMEOUT(prompts,1,15000);QCOMPARE(QDir(out.path()).entryList(QDir::Dirs|QDir::NoDotAndDotDot).size(),1);
    }
    void importPreviewExportAndAuthorization() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);
        PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.resize(1200,760);panel.show();
        qInfo()<<"load";panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);
        QVERIFY(panel.findChild<QLabel*>("payslipStatus")->text().contains(QStringLiteral("共2人")));
        qInfo()<<"loaded";auto* grid=panel.findChild<QTableWidget*>("payslipTable");QCOMPARE(grid->item(0,8)->text(),QString("00007"));
        QVERIFY(!panel.findChild<QPushButton*>("payslipSend")->isEnabled());
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));
        qInfo()<<"preview";panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);
        panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
        qInfo()<<"previewed";QTemporaryDir out;QTimer driver;driver.setInterval(20);int prompts=0;
        connect(&driver,&QTimer::timeout,&panel,[&]{if(auto* folder=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){folder->setDirectory(out.path());folder->selectFile(out.path());folder->findChild<QLineEdit*>("fileNameEdit")->setText(out.path());QMetaObject::invokeMethod(folder,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}for(auto* box:panel.findChildren<QMessageBox*>("invoiceBatchCompletionPrompt"))if(box->isVisible()){++prompts;box->button(QMessageBox::No)->click();}});driver.start();
        qInfo()<<"export";panel.findChild<QPushButton*>("payslipExport")->click();QTRY_COMPARE_WITH_TIMEOUT(prompts,1,15000);QCOMPARE(QDir(out.path()).entryList(QDir::Dirs|QDir::NoDotAndDotDot).size(),1);
        const QString folder = panel.findChild<QLabel*>("payslipStatus")->text();
        QVERIFY(QFileInfo(folder).isDir());
        QCOMPARE(QFileInfo(folder).dir().canonicalPath(), QDir(out.path()).canonicalPath());
        auth.Deny();QTest::qWait(600);QVERIFY(!panel.findChild<QPushButton*>("payslipExport")->isEnabled());
    }
    void replacingWorkbookClearsPreviousCompanyAndMailDraft() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();const QString path=QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE"));panel.Load(path);QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("上一公司"));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("上一公司人事"));panel.findChild<QPlainTextEdit*>("payslipBody")->setPlainText(QStringLiteral("上一公司的私人正文"));QTimer answer;answer.setInterval(20);connect(&answer,&QTimer::timeout,&panel,[&]{if(auto* b=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())){answer.stop();b->button(QMessageBox::Yes)->click();}});answer.start();panel.Load(path);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);QVERIFY(panel.findChild<QLineEdit*>("payslipCompany")->text().isEmpty());QVERIFY(panel.findChild<QLineEdit*>("payslipDisplayName")->text().isEmpty());QVERIFY(!panel.findChild<QPlainTextEdit*>("payslipBody")->toPlainText().contains(QStringLiteral("上一公司")));
    }
    void folderAuthorizationAbaDoesNotPublish() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));QTemporaryDir out;
        QTimer answer;answer.setInterval(20);connect(&answer,&QTimer::timeout,&panel,[&]{if(auto* folder=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){answer.stop();auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);folder->setDirectory(out.path());folder->selectFile(out.path());folder->findChild<QLineEdit*>("fileNameEdit")->setText(out.path());QMetaObject::invokeMethod(folder,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}});answer.start();panel.findChild<QPushButton*>("payslipExport")->click();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);QCOMPARE(QDir(out.path()).entryList(QDir::AllEntries|QDir::NoDotAndDotDot|QDir::Hidden).size(),0);
    }
    void confirmationAuthorizationAbaDoesNotSubmit() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);MockMail mail;PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("合成人事"));bool confirmationSeen=false;QTimer answer;answer.setInterval(20);connect(&answer,&QTimer::timeout,&panel,[&]{if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))if(box->standardButtons().testFlag(QMessageBox::Yes)){confirmationSeen=true;answer.stop();auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);box->button(QMessageBox::Yes)->click();}});answer.start();panel.findChild<QPushButton*>("payslipSend")->click();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);QCOMPARE(mail.submitted,0);QVERIFY(confirmationSeen);
    }
    void missingServiceSettingsExplainsConfiguration() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.show();
        panel.findChild<QPushButton*>("payslipSenderSettings")->click();QTRY_VERIFY(panel.findChild<QDialog*>("payslipSenderDialog"));panel.findChild<QDialog*>("payslipSenderDialog")->accept();
    }
    void revocationStopsXlsParserChild() {
#ifdef Q_OS_WIN
        const QString runtime=QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME"));
        const QString parser=runtime+"/excel-parser.exe",saved=runtime+"/excel-parser-test-backup.exe";
        QVERIFY(!QFileInfo::exists(saved));QVERIFY(QFile::rename(parser,saved));
        struct Restore {QString parser,saved;~Restore(){QFile::remove(parser);QFile::rename(saved,parser);qunsetenv("PAYSLIP_CHILD_PID");}} restore{parser,saved};
        QVERIFY(QFile::copy(QCoreApplication::applicationFilePath(),parser));QTemporaryDir temp;const QString pidFile=temp.filePath("child.pid");qputenv("PAYSLIP_CHILD_PID",pidFile.toLocal8Bit());
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(runtime);panel.show();QString source=QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE"));source.replace(".xlsx",".xls");panel.Load(source);
        QTRY_VERIFY_WITH_TIMEOUT(QFileInfo::exists(pidFile),15000);QFile pid(pidFile);QVERIFY(pid.open(QIODevice::ReadOnly));const DWORD child=pid.readAll().trimmed().toULong();HANDLE handle=OpenProcess(SYNCHRONIZE,FALSE,child);QVERIFY(handle);
        auth.Deny();QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),5000);const DWORD stopped=WaitForSingleObject(handle,5000);CloseHandle(handle);QCOMPARE(stopped,DWORD(WAIT_OBJECT_0));
#endif
    }
    void ordinaryBuildRevisionZeroCanPreview() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);
        QVERIFY(!panel.findChild<QLabel*>("payslipStatus")->text().contains(QStringLiteral("正在读取或生成工资条")));
        panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
    }
    void unknownSubmissionQueriesBeforeRetryAndKeepsEmployeeBinding() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);MockMail mail;
        PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("合成人事"));
        QString capturedDetails;QTimer answer;answer.setInterval(20);connect(&answer,&QTimer::timeout,&panel,[&]{if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))if(box->standardButtons().testFlag(QMessageBox::Yes)){capturedDetails=box->detailedText();box->button(QMessageBox::Yes)->click();}});answer.start();
        panel.findChild<QPushButton*>("payslipSend")->click();
        QTRY_COMPARE_WITH_TIMEOUT(mail.submitted,1,15000);QTRY_VERIFY_WITH_TIMEOUT(mail.queried>0,10000);
        QCOMPARE(mail.submitted,1);QVERIFY(capturedDetails.contains("employee1@example.invalid"));QVERIFY(capturedDetails.contains("employee2@example.invalid"));QVERIFY(capturedDetails.contains("00007"));QVERIFY(capturedDetails.contains("1,234.50"));QVERIFY(capturedDetails.contains(".xlsx"));QVERIFY(capturedDetails.contains(QStringLiteral("附件为您")));QVERIFY(!capturedDetails.contains(QStringLiteral("（姓名）")));QCOMPARE(mail.sent["messages"].toArray().size(),2);
        QCOMPARE(grid->item(0,5)->text(),QStringLiteral("已提交邮箱服务"));
        QVERIFY(!panel.findChild<QLabel*>("payslipStatus")->text().contains(QStringLiteral("正在读取或生成工资条")));
        QCOMPARE(mail.sent["messages"].toArray()[0].toObject()["recipient"].toString(),QString("employee1@example.invalid"));
        QVERIFY(!mail.sent["messages"].toArray()[0].toObject()["attachment"].toString().isEmpty());
        QVERIFY(!mail.sent["key"].toString().isEmpty());
        QCOMPARE(mail.sent["displayName"].toString(),QStringLiteral("合成人事"));QCOMPARE(mail.sent["senderRevision"].toString(),QString("mock-1"));
        auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);QTest::qWait(600);QCOMPARE(grid->rowCount(),0);
    }
    void desktopMailHeadingIsCompactAndNarrowHeadingWraps() {
        PayslipMailEditor editor;QFile qss(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_STYLE")));
        QVERIFY(qss.open(QIODevice::ReadOnly));editor.setStyleSheet(QString::fromUtf8(qss.readAll()));
        editor.resize(990,450);editor.show();QTest::qWait(100);QCOMPARE(editor.width(),990);
        QVERIFY(qAbs(editor.month->geometry().center().y()-editor.subject->geometry().center().y())<=1);
        QVERIFY(editor.month->width()<=180);QVERIFY(editor.subject->width()>=200);
        const QRect subject=editor.subject->geometry();QVERIFY(editor.rect().contains(subject));
        editor.resize(766,450);QTest::qWait(100);QCOMPARE(editor.width(),766);
        QVERIFY(editor.subject->geometry().top()>editor.month->geometry().top());
        QVERIFY(editor.rect().contains(editor.subject->geometry()));
    }
    void localDialogButtonsUseChineseAndDetailsToggleNormally() {
        WorkAuthorization auth(false);MockMail mail;PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);
        panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("合成人事"));
        panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);
        auto* preview=panel.findChild<QDialog*>("payslipPreviewDialog");auto* buttons=preview->findChild<QDialogButtonBox*>();QVERIFY(buttons);
        const auto closeText=buttons->button(QDialogButtonBox::Close)->text();preview->reject();
        panel.findChild<QPushButton*>("payslipSenderSettings")->click();QTRY_VERIFY(panel.findChild<QDialog*>("payslipSenderDialog"));
        auto* sender=panel.findChild<QDialog*>("payslipSenderDialog");const auto okayText=sender->findChild<QDialogButtonBox*>()->button(QDialogButtonBox::Ok)->text();sender->accept();
        QString initial,expanded,collapsed;bool seen=false;QTimer driver;driver.setInterval(20);
        connect(&driver,&QTimer::timeout,&panel,[&]{auto* box=panel.findChild<QMessageBox*>("payslipSendConfirmation");if(!box||!box->isVisible())return;driver.stop();
            for(auto* button:box->buttons())if(box->buttonRole(button)==QMessageBox::ActionRole){initial=button->text();button->click();QCoreApplication::processEvents();expanded=button->text();button->click();QCoreApplication::processEvents();collapsed=button->text();break;}
            seen=true;box->button(QMessageBox::No)->click();});driver.start();panel.findChild<QPushButton*>("payslipSend")->click();QTRY_VERIFY_WITH_TIMEOUT(seen,15000);
        QCOMPARE(closeText,QStringLiteral("关闭"));QCOMPARE(okayText,QStringLiteral("确定"));
        QCOMPARE(initial,QStringLiteral("展开详情…"));QCOMPARE(expanded,QStringLiteral("收起详情"));QCOMPARE(collapsed,QStringLiteral("展开详情…"));QCOMPARE(mail.submitted,0);
    }
    void failedWorkerCannotPublishPreparedStatus() {
        QTemporaryDir temp;QFile invalid(temp.filePath("invalid.xlsx"));QVERIFY(invalid.open(QIODevice::WriteOnly));invalid.write("not a workbook");invalid.close();
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(invalid.fileName());QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);QTRY_VERIFY(!panel.findChildren<QMessageBox*>().isEmpty());
        QVERIFY(!panel.findChild<QLabel*>("payslipStatus")->text().contains(QStringLiteral("已准备完成")));QCOMPARE(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),0);
        for(auto* box:panel.findChildren<QMessageBox*>())box->accept();
    }
};
int main(int argc,char** argv){
#ifdef Q_OS_WIN
    if(QStringList{"excel-parser","python"}.contains(QFileInfo(QString::fromLocal8Bit(argv[0])).baseName())) {QCoreApplication app(argc,argv);QFile pid(QString::fromLocal8Bit(qgetenv("PAYSLIP_CHILD_PID")));if(!pid.open(QIODevice::WriteOnly))return 2;pid.write(QByteArray::number(qulonglong(GetCurrentProcessId())));pid.close();QThread::sleep(60);return 0;}
#endif
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);QApplication app(argc,argv);PayslipPanelTest test;return QTest::qExec(&test,argc,argv);}
#include "payslip-panel-test.moc"
