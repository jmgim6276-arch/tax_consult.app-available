#include "payslippanel.h"
#include <QtTest>

class MockMail : public PayslipService {
public:
    int submitted=0,queried=0;QJsonObject sent;
    void Request(const QString& action,const QJsonObject& data,const Reply& reply) override {
        if(action=="status"){reply({{"available",true},{"sender","system@example.invalid"}},{});return;}
        if(action=="submit"){++submitted;sent=data;reply({},"network_unknown");return;}
        if(action=="query"){
            ++queried;QJsonArray items;for(const auto& v:sent["messages"].toArray())items.append(QJsonObject{{"sourceRow",v.toObject()["sourceRow"]},{"state","accepted"}});
            reply({{"id","mock-task"},{"complete",true},{"items",items}},{});return;
        }
        reply({},"unsupported");
    }
};

class PayslipPanelTest : public QObject {
    Q_OBJECT
private slots:
    void importPreviewExportAndAuthorization() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);
        PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.resize(1200,760);panel.show();
        qInfo()<<"load";panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        QTRY_COMPARE_WITH_TIMEOUT(panel.findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);
        qInfo()<<"loaded";auto* grid=panel.findChild<QTableWidget*>("payslipTable");QCOMPARE(grid->item(0,8)->text(),QString("00007"));
        QVERIFY(!panel.findChild<QPushButton*>("payslipSend")->isEnabled());
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));
        qInfo()<<"preview";panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);
        panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
        qInfo()<<"previewed";QTemporaryDir out;QTimer driver;driver.setInterval(20);int prompts=0;
        connect(&driver,&QTimer::timeout,&panel,[&]{if(auto* folder=qobject_cast<QFileDialog*>(QApplication::activeModalWidget())){folder->setDirectory(out.path());folder->selectFile(out.path());folder->findChild<QLineEdit*>("fileNameEdit")->setText(out.path());QMetaObject::invokeMethod(folder,"done",Qt::DirectConnection,Q_ARG(int,QDialog::Accepted));}for(auto* box:panel.findChildren<QMessageBox*>("invoiceBatchCompletionPrompt"))if(box->isVisible()){++prompts;box->button(QMessageBox::No)->click();}});driver.start();
        qInfo()<<"export";panel.findChild<QPushButton*>("payslipExport")->click();QTRY_COMPARE_WITH_TIMEOUT(prompts,1,15000);QCOMPARE(QDir(out.path()).entryList(QDir::Dirs|QDir::NoDotAndDotDot).size(),1);
        auth.Deny();QTest::qWait(600);QVERIFY(!panel.findChild<QPushButton*>("payslipExport")->isEnabled());
    }
    void ordinaryBuildRevisionZeroCanPreview() {
        WorkAuthorization auth(false);PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
    }
    void unknownSubmissionQueriesBeforeRetryAndKeepsEmployeeBinding() {
        WorkAuthorization auth;auth.Grant({"purchase-sales-invoices"},60000);MockMail mail;
        PayslipPanel panel;panel.SetAuthorization(&auth);panel.SetService(&mail);panel.SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));panel.show();
        panel.Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));
        auto* grid=panel.findChild<QTableWidget*>("payslipTable");QTRY_COMPARE_WITH_TIMEOUT(grid->rowCount(),2,15000);
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));
        QTimer answer;answer.setInterval(20);connect(&answer,&QTimer::timeout,&panel,[]{if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget()))if(box->standardButtons().testFlag(QMessageBox::Yes))box->button(QMessageBox::Yes)->click();});answer.start();
        panel.findChild<QPushButton*>("payslipSend")->click();
        QTRY_COMPARE_WITH_TIMEOUT(mail.submitted,1,15000);QTRY_VERIFY_WITH_TIMEOUT(mail.queried>0,10000);
        QCOMPARE(mail.submitted,1);QCOMPARE(mail.sent["messages"].toArray().size(),2);
        QCOMPARE(grid->item(0,5)->text(),QStringLiteral("已提交邮箱服务"));
        QCOMPARE(mail.sent["messages"].toArray()[0].toObject()["recipient"].toString(),QString("employee1@example.invalid"));
        QVERIFY(!mail.sent["messages"].toArray()[0].toObject()["attachment"].toString().isEmpty());
        QVERIFY(!mail.sent["key"].toString().isEmpty());
        auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);QTest::qWait(600);QCOMPARE(grid->rowCount(),0);
    }
};
int main(int argc,char** argv){QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);QApplication app(argc,argv);PayslipPanelTest test;return QTest::qExec(&test,argc,argv);}
#include "payslip-panel-test.moc"

