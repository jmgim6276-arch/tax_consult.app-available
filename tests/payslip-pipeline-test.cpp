#include "accountclient.h"
#include "payslipaccountservice.h"
#include "payslippanel.h"
#include <QtTest>

class PayslipPipelineTest:public QObject {
    Q_OBJECT
    QTemporaryDir accountRoot;WorkAuthorization authorization;QScopedPointer<AccountClient> client;QUrl origin;
    QJsonObject Events()const{QFile file(QString::fromLocal8Bit(qgetenv("PAYSLIP_MOCK_EVENTS")));if(!file.open(QIODevice::ReadOnly))return {};return QJsonDocument::fromJson(file.readAll()).object();}
    void Configure(PayslipPanel& panel,PayslipService* service){panel.SetAuthorization(&authorization);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();panel.SetService(service);}
    void Fields(PayslipPanel& panel,const QString& display){panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("联调匿名公司"));panel.findChild<QDateEdit*>("payslipMonth")->setDate(QDate(2026,10,1));panel.findChild<QLineEdit*>("payslipDisplayName")->setText(display);}
    void Drive(QTimer& driver,PayslipPanel& panel,int& confirmations){
        connect(&driver,&QTimer::timeout,&panel,[&panel,&confirmations]{
            if(auto* file=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){const auto path=QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE"));file->setDirectory(QFileInfo(path).absolutePath());file->selectFile(path);if(auto* edit=file->findChild<QLineEdit*>("fileNameEdit"))edit->setText(path);QMetaObject::invokeMethod(file,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}
            if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))if(QStringList{"payslipSendConfirmation","payslipOriginalConfirmation","payslipTaskRetryConfirmation","payslipTaskCancelConfirmation"}.contains(box->objectName())){++confirmations;box->button(QMessageBox::Yes)->click();}
        });driver.setInterval(10);driver.start();
    }
    bool HoldNextQuery(const QString& mode){QSaveFile file(QString::fromLocal8Bit(qgetenv("PAYSLIP_PIPELINE_CONTROL")));return file.open(QIODevice::WriteOnly)&&file.write(QJsonDocument(QJsonObject{{"holdMode",mode}}).toJson())>0&&file.commit();}
private slots:
    void initTestCase(){
        QCoreApplication::setApplicationVersion("0.4.3.1107");origin=QUrl(QString::fromLocal8Bit(qgetenv("PAYSLIP_SERVICE_ORIGIN")));QVERIFY(origin.scheme()=="http"&&origin.host()=="127.0.0.1");
        client.reset(new AccountClient(origin,accountRoot.path(),true,&authorization));QVERIFY(client->Start());QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),15000);client->Login("13900000000","anonymous-test-password","anonymous-pipeline");QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),15000);QVERIFY(client->HasSession());QVERIFY(authorization.Allows("purchase-sales-invoices"));
    }
    void actualXlsxRestartsBindsThenRetriesOnlyFailedAndCancelsQueued(){
        QTemporaryDir root;const auto initial=Events();int confirmations=0;
        {
            PayslipAccountService service(client.data(),origin,root.path());PayslipPanel panel;Configure(panel,&service);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);
            panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);Fields(panel,"failure");QTimer driver;Drive(driver,panel,confirmations);
            panel.findChild<QPushButton*>("payslipSend")->click();QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,20000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);
            auto* table=panel.findChild<QTableWidget*>("payslipTaskTable");QCOMPARE(table->item(0,4)->text(),QStringLiteral("发送失败"));QCOMPARE(table->item(1,4)->text(),QStringLiteral("结果待核对"));QCOMPARE(confirmations,1);QVERIFY(!panel.findChild<QPushButton*>("payslipTaskClose")->isEnabled());
        }
        const auto submitted=Events();QCOMPARE(submitted["starts"].toInt()-initial["starts"].toInt(),1);QCOMPARE(submitted["uploads"].toInt()-initial["uploads"].toInt(),2);QCOMPARE(submitted["commits"].toInt()-initial["commits"].toInt(),1);
        {
            PayslipAccountService service(client.data(),origin,root.path());PayslipPanel panel;Configure(panel,&service);QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,15000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);QCOMPARE(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),0);
            QTimer driver;Drive(driver,panel,confirmations);panel.findChild<QPushButton*>("payslipTaskOriginal")->click();QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);Fields(panel,"failure");
            panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);panel.findChild<QDialog*>("payslipPreviewDialog")->reject();QVERIFY(!panel.findChild<QPushButton*>("payslipSend")->isEnabled());panel.findChild<QPushButton*>("payslipBindOriginal")->click();
            auto* task=panel.findChild<PayslipTaskView*>("payslipTaskView");QTRY_VERIFY_WITH_TIMEOUT(task->OriginalLoaded(),15000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);
            for(const auto& key:QStringList{"starts","uploads","commits","retries","cancels","enqueued"})QCOMPARE(Events()[key].toInt(),submitted[key].toInt());
            auto* table=panel.findChild<QTableWidget*>("payslipTaskTable");QVERIFY(table->item(0,0)->flags().testFlag(Qt::ItemIsUserCheckable));QVERIFY(!table->item(1,0)->flags().testFlag(Qt::ItemIsUserCheckable));table->item(0,0)->setCheckState(Qt::Checked);panel.findChild<QPushButton*>("payslipTaskRetry")->click();
            QTRY_COMPARE_WITH_TIMEOUT(Events()["retries"].toInt()-submitted["retries"].toInt(),1,15000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QPushButton*>("payslipCancel")->isEnabled(),10000);panel.findChild<QPushButton*>("payslipTaskPause")->click();panel.findChild<QPushButton*>("payslipCancel")->click();QTRY_COMPARE_WITH_TIMEOUT(Events()["cancels"].toInt()-submitted["cancels"].toInt(),1,15000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);
            QCOMPARE(table->item(0,4)->text(),QStringLiteral("已取消"));QCOMPARE(table->item(1,4)->text(),QStringLiteral("结果待核对"));QVERIFY(panel.Busy());QVERIFY(!panel.findChild<QPushButton*>("payslipTaskClose")->isEnabled());QCOMPARE(confirmations,4);
        }
        QCOMPARE(Events()["starts"].toInt(),submitted["starts"].toInt());QCOMPARE(Events()["uploads"].toInt(),submitted["uploads"].toInt());QCOMPARE(Events()["commits"].toInt(),submitted["commits"].toInt());
    }
    void hiddenSubmittedTaskDoesNotPollCancelOrResubmit(){
        QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());PayslipPanel panel;Configure(panel,&service);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);Fields(panel,"pipeline-hidden");int confirmations=0;QTimer driver;Drive(driver,panel,confirmations);
        panel.findChild<QPushButton*>("payslipSend")->click();QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,20000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);const auto submitted=Events();panel.hide();auto* poll=panel.findChild<QTimer*>("payslipTaskPoll");QVERIFY(!poll->isActive());for(int i=0;i<3;++i)QMetaObject::invokeMethod(poll,"timeout",Qt::DirectConnection);
        for(const auto& key:QStringList{"starts","uploads","commits","retries","cancels","queries"})QCOMPARE(Events()[key].toInt(),submitted[key].toInt());panel.show();QVERIFY(!poll->isActive());panel.findChild<QPushButton*>("payslipTaskQuery")->click();QTRY_VERIFY_WITH_TIMEOUT(Events()["queries"].toInt()>submitted["queries"].toInt(),10000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);panel.hide();for(const auto& key:QStringList{"starts","uploads","commits","retries","cancels"})QCOMPARE(Events()[key].toInt(),submitted[key].toInt());
    }
    void normalAccountCheckDropsLateQueryAndOnlyManualRecoveryRestoresView(){
        QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());PayslipPanel panel;Configure(panel,&service);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);Fields(panel,"pipeline-refresh");int confirmations=0;QTimer driver;Drive(driver,panel,confirmations);panel.findChild<QPushButton*>("payslipSend")->click();QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,20000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);panel.findChild<QPushButton*>("payslipTaskPause")->click();const auto before=Events();QVERIFY(HoldNextQuery("pipeline-refresh"));panel.findChild<QPushButton*>("payslipTaskQuery")->click();QTRY_VERIFY_WITH_TIMEOUT(Events()["heldPipelineQuery"].toInt()>before["heldPipelineQuery"].toInt(),5000);
        client->Check();QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),10000);QVERIFY(authorization.Allows("purchase-sales-invoices"));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),0,3000);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),3000);QTest::qWait(1400);QCOMPARE(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),0);
        panel.findChild<QPushButton*>("payslipTaskQuery")->click();QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,10000);panel.findChild<QPushButton*>("payslipTaskPause")->click();for(const auto& key:QStringList{"starts","uploads","commits","retries","cancels"})QCOMPARE(Events()[key].toInt(),before[key].toInt());
    }
    void logoutDuringQueryDoesNotRestoreOldPanelOrResend(){
        QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());PayslipPanel panel;Configure(panel,&service);QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),15000);panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);Fields(panel,"pipeline-logout");int confirmations=0;QTimer driver;Drive(driver,panel,confirmations);panel.findChild<QPushButton*>("payslipSend")->click();QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,20000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);panel.findChild<QPushButton*>("payslipTaskPause")->click();const auto before=Events();QVERIFY(HoldNextQuery("pipeline-logout"));panel.findChild<QPushButton*>("payslipTaskQuery")->click();QTRY_VERIFY_WITH_TIMEOUT(Events()["heldPipelineQuery"].toInt()>before["heldPipelineQuery"].toInt(),5000);
        client->Logout();QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),10000);QVERIFY(!authorization.Allows("purchase-sales-invoices"));QTRY_VERIFY_WITH_TIMEOUT(!panel.Busy(),3000);QTest::qWait(1400);QCOMPARE(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),0);QCOMPARE(panel.findChild<QTableWidget*>("payslipTaskTable")->rowCount(),0);QVERIFY(!panel.findChild<QPushButton*>("payslipSend")->isEnabled());for(const auto& key:QStringList{"starts","uploads","commits","retries","cancels"})QCOMPARE(Events()[key].toInt(),before[key].toInt());
    }
    void cleanupTestCase(){client.reset();QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);QCOMPARE(PayslipMailTransport::AttachmentBytesInFlight(),qint64(0));}
};
int main(int argc,char** argv){QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);QApplication application(argc,argv);PayslipPipelineTest test;return QTest::qExec(&test,argc,argv);}
#include "payslip-pipeline-test.moc"
