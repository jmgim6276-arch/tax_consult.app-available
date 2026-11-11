#include "mainwindow.h"
#include "analysisworkspace.h"
#include "accountclient.h"
#include "payslipaccountservice.h"
#include "payslippanel.h"
#include <QtTest>

class PayslipAssemblyTest:public QObject {
    Q_OBJECT
    QTemporaryDir accountRoot;WorkAuthorization authorization;QScopedPointer<AccountClient> client;QUrl origin;
    QJsonObject Events()const{QFile file(QString::fromLocal8Bit(qgetenv("PAYSLIP_MOCK_EVENTS")));if(!file.open(QIODevice::ReadOnly))return {};return QJsonDocument::fromJson(file.readAll()).object();}
    AnalysisWorkspace* Invoices(MainWindow& window)const{for(auto* workspace:window.findChildren<AnalysisWorkspace*>())if(workspace->ModuleId()=="purchase-sales-invoices")return workspace;return nullptr;}
private slots:
    void initTestCase(){
        QCoreApplication::setApplicationVersion("0.4.3.1107");origin=QUrl(QString::fromLocal8Bit(qgetenv("PAYSLIP_SERVICE_ORIGIN")));QVERIFY(origin.scheme()=="http"&&origin.host()=="127.0.0.1");client.reset(new AccountClient(origin,accountRoot.path(),true,&authorization));QVERIFY(client->Start());QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),10000);client->Login("13900000000","anonymous-test-password","anonymous-window-assembly");QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),10000);QVERIFY(authorization.Allows("purchase-sales-invoices"));
    }
    void oldAccountCallerWithoutServiceGetsThreeTabsAndNoSend(){
        MainWindow window(nullptr,&authorization);window.SetAccountClient(client.data());auto* workspace=Invoices(window);QVERIFY(workspace);auto* tabs=workspace->findChild<QTabWidget*>("invoiceWorkflowTabs");QVERIFY(tabs);QCOMPARE(tabs->count(),3);QCOMPARE(tabs->tabText(0),QStringLiteral("票据批量处理"));QCOMPARE(tabs->tabText(1),QStringLiteral("进销项分析"));QCOMPARE(tabs->tabText(2),QStringLiteral("发放工资条"));auto* panel=workspace->findChild<QWidget*>("payslipPanel");QVERIFY(panel);QVERIFY(!panel->findChild<QPushButton*>("payslipSend")->isEnabled());QVERIFY(panel->findChild<QLabel*>("payslipSender")->text().contains(QStringLiteral("尚未配置")));
    }
    void realServiceInjectionAndWindowCloseDuringQueryKeepOriginalBatch(){
        QTemporaryDir root;QElapsedTimer closing;QPointer<QWidget> oldPanel;QJsonObject submitted;
        {
            PayslipAccountService service(client.data(),origin,root.path());
            {
                MainWindow window(nullptr,&authorization);window.SetAccountClient(client.data(),&service);window.resize(1248,828);window.show();auto* workspace=Invoices(window);QVERIFY(workspace);auto* panel=static_cast<PayslipPanel*>(workspace->findChild<QWidget*>("payslipPanel"));QVERIFY(panel);oldPanel=panel;panel->SetRuntime(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_RUNTIME")));
                auto* modules=window.findChild<QListWidget*>("moduleList");QVERIFY(modules);int invoiceRow=-1;for(int row=0;row<modules->count();++row)if(modules->item(row)->data(Qt::UserRole).toString()=="purchase-sales-invoices")invoiceRow=row;QVERIFY(invoiceRow>=0);modules->setCurrentRow(invoiceRow);workspace->findChild<QTabWidget*>("invoiceWorkflowTabs")->setCurrentIndex(2);QTRY_VERIFY_WITH_TIMEOUT(panel->isVisible(),3000);QTRY_VERIFY_WITH_TIMEOUT(!panel->Busy(),15000);QVERIFY(panel->findChild<QLabel*>("payslipSender")->text().contains("system@example.invalid"));
                panel->Load(QString::fromLocal8Bit(qgetenv("PAYSLIP_TEST_FILE")));QTRY_COMPARE_WITH_TIMEOUT(panel->findChild<QTableWidget*>("payslipTable")->rowCount(),2,15000);panel->findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("窗口匿名公司"));panel->findChild<QLineEdit*>("payslipDisplayName")->setText("pipeline-window-close");QTimer driver;driver.setInterval(10);connect(&driver,&QTimer::timeout,panel,[&]{if(auto* box=panel->findChild<QMessageBox*>("payslipSendConfirmation"))box->button(QMessageBox::Yes)->click();});driver.start();panel->findChild<QPushButton*>("payslipSend")->click();QTRY_COMPARE_WITH_TIMEOUT(panel->findChild<QTableWidget*>("payslipTaskTable")->rowCount(),2,20000);QTRY_VERIFY_WITH_TIMEOUT(!service.Busy(),10000);panel->findChild<QPushButton*>("payslipTaskPause")->click();submitted=Events();
                QSaveFile control(QString::fromLocal8Bit(qgetenv("PAYSLIP_PIPELINE_CONTROL")));QVERIFY(control.open(QIODevice::WriteOnly));control.write(QJsonDocument(QJsonObject{{"holdMode","pipeline-window-close"}}).toJson());QVERIFY(control.commit());panel->findChild<QPushButton*>("payslipTaskQuery")->click();QTRY_VERIFY_WITH_TIMEOUT(Events()["heldPipelineQuery"].toInt()>submitted["heldPipelineQuery"].toInt(),5000);QVERIFY(service.Busy());closing.start();window.close();authorization.Deny();
            }
        }
        QVERIFY(oldPanel.isNull());QVERIFY(closing.elapsed()<2000);QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);QCOMPARE(PayslipMailTransport::AttachmentBytesInFlight(),qint64(0));QTest::qWait(1400);for(const auto& key:QStringList{"starts","uploads","commits","retries","cancels"})QCOMPARE(Events()[key].toInt(),submitted[key].toInt());
    }
    void cleanupTestCase(){client.reset();QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);}
};
int main(int argc,char** argv){QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);QApplication application(argc,argv);application.setQuitOnLastWindowClosed(false);PayslipAssemblyTest test;return QTest::qExec(&test,argc,argv);}
#include "payslip-assembly-test.moc"
