#include "payslippanel.h"
#include <QtTest>

class MockMail : public PayslipService {
public:
    int submitted=0,queried=0;QJsonObject sent;
    void Request(const QString& action,const QJsonObject& data,const Reply& reply) override {
        if(action=="status"){reply({{"available",true},{"sender","system@example.invalid"},{"senderRevision","mock-1"}},{});return;}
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
        editor.subject->setFocus();QTest::qWait(10);editor.subject->setCursorPosition(0);editor.findChild<QPushButton*>("payslipInsertVariable0")->click();QVERIFY(editor.subject->text().startsWith(QStringLiteral("（姓名）")));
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
        panel.findChild<QPushButton*>("payslipSenderSettings")->click();QTRY_VERIFY(panel.findChild<QMessageBox*>("payslipSenderDialog"));panel.findChild<QMessageBox*>("payslipSenderDialog")->accept();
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
        panel.findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));panel.findChild<QPushButton*>("payslipPreview")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.findChild<QDialog*>("payslipPreviewDialog"),15000);panel.findChild<QDialog*>("payslipPreviewDialog")->reject();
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
        QCOMPARE(mail.sent["messages"].toArray()[0].toObject()["recipient"].toString(),QString("employee1@example.invalid"));
        QVERIFY(!mail.sent["messages"].toArray()[0].toObject()["attachment"].toString().isEmpty());
        QVERIFY(!mail.sent["key"].toString().isEmpty());
        QCOMPARE(mail.sent["displayName"].toString(),QStringLiteral("合成人事"));QCOMPARE(mail.sent["senderRevision"].toString(),QString("mock-1"));
        auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);QTest::qWait(600);QCOMPARE(grid->rowCount(),0);
    }
};
int main(int argc,char** argv){
#ifdef Q_OS_WIN
    if(QFileInfo(QString::fromLocal8Bit(argv[0])).baseName()=="excel-parser") {QCoreApplication app(argc,argv);QFile pid(QString::fromLocal8Bit(qgetenv("PAYSLIP_CHILD_PID")));if(!pid.open(QIODevice::WriteOnly))return 2;pid.write(QByteArray::number(qulonglong(GetCurrentProcessId())));pid.close();QThread::sleep(60);return 0;}
#endif
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);QApplication app(argc,argv);PayslipPanelTest test;return QTest::qExec(&test,argc,argv);}
#include "payslip-panel-test.moc"

