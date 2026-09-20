#include "accountclient.h"
#include "accounttransport.h"
#include "accountwidget.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QLineEdit>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTest>
#include <QTextStream>
#include <QTabWidget>
#include <QStandardPaths>
#include <QFileInfo>
#include <QMessageBox>
#include <QTimer>
#include <QListWidget>
#include <QLabel>
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "mainwindow.h"
#include "analysisworkspace.h"
#include "businessanalysiscontroller.h"
#include "smarttaxworkspace.h"
#include "fileslotwidget.h"
#include <QListWidget>
#include <QStackedWidget>
class CountingAdapter : public BusinessAnalysisAdapter {
public:
    int calls = 0;
    AnalysisValidationResult Validate(const QString&, const QStringList&, const AnalysisParameters&) override { ++calls; return AnalysisValidationResult(true); }
    AnalysisGenerationResult Generate(const QString&, const QStringList&, const AnalysisParameters&) override { ++calls; return AnalysisGenerationResult(true); }
    AnalysisReviewResult Review(const QString&, const QStringList&, const AnalysisParameters&) override { ++calls; return AnalysisReviewResult(); }
    AnalysisGenerationResult Export(const QString&, const AnalysisExportRequest&) override { ++calls; return AnalysisGenerationResult(true); }
};
#endif

static bool Check(bool ok, const char* name) {
    QTextStream(stdout) << (ok ? "PASS: " : "FAIL: ") << name << '\n'; return ok;
}
static bool Wait(AccountClient& client) {
    QElapsedTimer elapsed; elapsed.start();
    do { QCoreApplication::processEvents(); QTest::qWait(10); } while (client.Busy() && elapsed.elapsed() < 40000);
    return !client.Busy();
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv); app.setApplicationVersion("0.3.1.918");
    QStandardPaths::setTestModeEnabled(true);
    app.setStyle("Fusion"); app.setFont(QFont("Microsoft YaHei UI", 10));
    if (app.arguments().size() != 2) return 2;
    QFile configFile(app.arguments()[1]); if (!configFile.open(QIODevice::ReadOnly)) return 2;
    const QJsonObject config = QJsonDocument::fromJson(configFile.readAll()).object(); configFile.close();
    const QUrl origin(config.value("origin").toString());
    QFile qss(":/styles/styles.qss"); if (qss.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(qss.readAll()));
    bool passed = true;
    passed &= Check(!AccountTransport::ValidOrigin(QUrl("http://example.com"), false)
        && !AccountTransport::ValidOrigin(QUrl("https://user:pass@example.com"), false)
        && !AccountTransport::ValidOrigin(QUrl("https://example.com/?token=x"), false)
        && AccountTransport::ValidOrigin(QUrl("https://example.com"), false)
        && AccountTransport::ValidOrigin(origin, true), "origin restrictions");
    WorkAuthorization policy;
    passed &= Check(!policy.Allows("smart-tax"), "default deny");
    policy.Grant({"smart-tax"}, 20);
    passed &= Check(policy.Allows("smart-tax") && !policy.Allows("tax-library"), "module isolation");
    QTest::qWait(30); passed &= Check(!policy.Allows("smart-tax"), "monotonic deadline");
    QTemporaryDir temp;
    const QString stateDir = temp.path() + "/account";
    {
        AccountClient client(origin, stateDir, true, &policy);
        passed &= Check(client.Start(), "start protected installation");
        AccountClient duplicate(origin, stateDir, true, &policy);
        passed &= Check(!duplicate.Start(), "same Windows user multi-process lock");
#ifdef CAISHUI_ACCOUNT_CLIENT
        MainWindow window(nullptr, &policy); window.SetAccountClient(&client); window.resize(1120,720); window.show();
        AccountWidget& widget = *window.findChild<AccountWidget*>();
        if (config.value("capture_ui").toBool(true)) {
            QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/login-1120x720.png");
            window.resize(1360,860); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/login-1360x860.png");
        }
#else
        AccountWidget widget(&client); widget.resize(900,720); widget.show(); QTest::qWait(100);
#endif
        auto* forms = widget.findChild<QTabWidget*>("accountForms");
        bool myTitle = false;
        for (auto* label : widget.findChildren<QLabel*>("pageTitle")) myTitle |= label->text() == QStringLiteral("我的");
        passed &= Check(myTitle && forms->tabText(0) == QStringLiteral("登录") && forms->tabText(1) == QStringLiteral("注册"), "my page and phone registration navigation");
        forms->setCurrentIndex(1);
#ifdef CAISHUI_ACCOUNT_CLIENT
        if (config.value("capture_ui").toBool(true)) {
            window.resize(1120,720); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/register-1120x720.png");
            window.resize(1360,860); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/register-1360x860.png");
            forms->setCurrentIndex(2); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/reset-1360x860.png");
            window.resize(1120,720); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/reset-1120x720.png");
            forms->setCurrentIndex(1);
        }
#endif
        const QJsonObject active = config.value("active").toObject();
        client.Activate(QString(), active.value("password").toString(), active.value("username").toString());
        passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("请输入管理员提供的重置凭证")), "missing reset credential has correct recovery");
        client.Register("13900000999", active.value("password").toString()); Wait(client);
        passed &= Check(!client.HasSession() && client.Message().contains(QStringLiteral("尚未开通")), "unopened phone registration denied");
        client.Register("not-a-phone", active.value("password").toString());
        passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("11 位")), "invalid phone rejected locally");
        widget.findChild<QLineEdit*>("accountRegisterPhone")->setText(active.value("username").toString());
        widget.findChild<QLineEdit*>("accountRegisterPassword")->setText(active.value("password").toString());
        widget.findChild<QLineEdit*>("accountRegisterConfirm")->setText("mismatched");
        auto* registerButton = forms->widget(1)->findChild<QPushButton*>("accountPrimary");
        registerButton->click();
        passed &= Check(!client.Busy() && widget.findChild<QLabel*>("accountStatus")->text().contains(QStringLiteral("两次密码不一致")), "registration confirms chosen password");
        widget.findChild<QLineEdit*>("accountRegisterConfirm")->setText(active.value("password").toString());
        registerButton->click();
        passed &= Check(!forms->isEnabled(), "registration disables form while pending"); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("注册成功")) && forms->currentIndex() == 0
            && widget.findChild<QLineEdit*>("accountPhone")->text() == active.value("username").toString(), "real phone form registration returns to prefilled login");
        passed &= Check(widget.findChild<QLineEdit*>("accountRegisterPassword")->text().isEmpty()
            && widget.findChild<QLineEdit*>("accountRegisterConfirm")->text().isEmpty(), "registration passwords cleared");
        client.Register(active.value("username").toString(), AccountStore::RandomSecret()); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("已注册")), "repeat registration cannot replace password");
        client.Login(active.value("username").toString(), "intentionally-wrong", QStringLiteral("合成验证电脑")); Wait(client);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax"), "bad password denied");
        widget.findChild<QLineEdit*>("accountPhone")->setText(active.value("username").toString());
        widget.findChild<QLineEdit*>("accountPassword")->setText(active.value("password").toString());
        widget.findChild<QTabWidget*>("accountForms")->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax") && !policy.Allows("contract-library"), "real form login and allowed modules");
        passed &= Check(widget.findChild<QLineEdit*>("accountPassword")->text().isEmpty(), "password field cleared");
        QString otherDevice;
        for (const auto device : client.Info().value("devices").toArray())
            if (device.toObject().value("id").toString() != client.DeviceId()) otherDevice = device.toObject().value("id").toString();
        auto* deviceList = widget.findChild<QListWidget*>("accountDevices");
        for (int row=0; row<deviceList->count(); ++row)
            if (deviceList->item(row)->data(Qt::UserRole).toString()==otherDevice) deviceList->setCurrentRow(row);
        QPushButton* releaseButton=nullptr;
        for (auto* button : widget.findChildren<QPushButton*>())
            if (button->text()==QStringLiteral("释放所选设备")) releaseButton=button;
        bool refreshedDuringConfirmation=false;
        const auto modalRefresh = QObject::connect(&client,&AccountClient::Changed,&widget,[&]() {
            auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if (box && client.Busy()) refreshedDuringConfirmation=true;
            if (box && !client.Busy() && refreshedDuringConfirmation) box->done(QMessageBox::Yes);
        });
        QTimer::singleShot(0,&client,&AccountClient::Check);
        if (releaseButton) releaseButton->click();
        QObject::disconnect(modalRefresh); Wait(client);
        passed &= Check(refreshedDuringConfirmation, "device confirmation survives live heartbeat list rebuild");
        passed &= Check(!otherDevice.isEmpty() && client.Info().value("devices").toArray().size() == 1, "release another device and reload list");
        deviceList->setCurrentRow(0); bool truthfulOwnPrompt=false;
        QTimer::singleShot(0,&widget,[&]() {
            auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            if (box) { truthfulOwnPrompt=box->text().contains(QStringLiteral("关闭并重新打开")); box->done(QMessageBox::No); }
        });
        if (releaseButton) releaseButton->click();
        passed &= Check(truthfulOwnPrompt && client.HasSession(), "own device release uses save and reopen confirmation");
#ifdef CAISHUI_ACCOUNT_CLIENT
        if (config.value("capture_ui").toBool(true)) {
            window.resize(1360,860); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/session-1360x860.png");
            window.resize(1120,720); QTest::qWait(100); window.grab().save(config.value("evidence").toString()+"/session-1120x720.png");
        }
        auto* modules = window.findChild<QListWidget*>("moduleList");
        passed &= Check(modules->currentRow()==-1, "account page has no selected business module");
        modules->setCurrentRow(1); QTest::qWait(10);
        passed &= Check(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget()->findChild<AccountWidget*>() != nullptr,
                        "unauthorized module navigates to account");
        CountingAdapter* adapter = new CountingAdapter;
        BusinessAnalysisWorker worker(adapter); worker.SetAuthorization(&policy);
        worker.Validate("financial-statements", 1, {}, AnalysisParameters());
        worker.Generate("financial-statements", 2, {}, AnalysisParameters());
        worker.Review("financial-statements", 3, {}, AnalysisParameters());
        worker.Export("financial-statements", 4, AnalysisExportRequest());
        passed &= Check(adapter->calls == 0, "queued financial validate analyse and export denied before adapter");
        // A local path supplied to the financial boundary must never become
        // an account API field, even when authorization rejects the request.
        worker.Validate("financial-statements", 5, {"C:/SYNTHETIC_FINANCE_DO_NOT_SEND.xlsx"}, AnalysisParameters());
        policy.Deny();
        SmartTaxWorkspace* smart = window.findChild<SmartTaxWorkspace*>();
        QMetaObject::invokeMethod(smart, "Calculate", Qt::DirectConnection);
        passed &= Check(smart->ResultHtml().isEmpty(), "smart tax invocation denied without grant");
        client.Check(); Wait(client);
#endif
        QFile encrypted(stateDir+"/session.dpapi"); encrypted.open(QIODevice::ReadOnly); const QByteArray bytes=encrypted.readAll();
        passed &= Check(!bytes.contains(active.value("password").toString().toUtf8()) && !bytes.contains("refresh_token"), "DPAPI file has no plaintext credentials");
    }
    {
        AccountClient restored(origin, stateDir, true, &policy); restored.Start(); Wait(restored);
        passed &= Check(restored.HasSession() && policy.Allows("smart-tax"), "restart rotates persisted refresh");
        AccountStore store(stateDir); QJsonObject first; store.Read(&first);
        const QString refresh = first.value("refresh_token").toString();
#ifdef CAISHUI_ACCOUNT_CLIENT
        MainWindow sessionWindow(nullptr, &policy);
        sessionWindow.SetAccountClient(&restored);
        auto* fileWorkspace = sessionWindow.findChild<AnalysisWorkspace*>();
        fileWorkspace->SetPreviewReadyState({"SYNTHETIC_SESSION.xlsx"});
        int cleared = 0;
        QObject::connect(&sessionWindow, &MainWindow::AnalysisSessionCleared, [&]() { ++cleared; });
#endif
        restored.Logout();
#ifdef CAISHUI_ACCOUNT_CLIENT
        passed &= Check(cleared > 0 && fileWorkspace->SelectedFiles().isEmpty()
                        && !fileWorkspace->SelectedParameters().IsComplete(), "logout immediately clears financial session before network reply");
#endif
        Wait(restored);
        passed &= Check(!restored.HasSession() && !policy.Allows("smart-tax") && restored.MustReopen(), "logout revokes session and blocks account reuse");
        QJsonObject after; store.Read(&after);
        passed &= Check(!after.contains("refresh_token") && !refresh.isEmpty(), "logout forgets refresh");
    }
    for (const auto value : config.value("denials").toArray()) {
        const QJsonObject item = value.toObject(); QTemporaryDir dir;
        AccountClient client(origin, dir.path(), true, &policy); client.Start();
        client.Login(item.value("username").toString(), item.value("password").toString(), QStringLiteral("合成验证电脑")); Wait(client);
        const QMap<QString,QString> fragments {{"expired",QStringLiteral("已到期")},{"not-started",QStringLiteral("尚未生效")},
            {"not-granted",QStringLiteral("尚未开通")},{"disabled",QStringLiteral("手机号或密码不正确")},{"fifth-device",QStringLiteral("已有 4 台")}};
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax") && client.Message().contains(fragments.value(item.value("case").toString())), item.value("case").toString().toLatin1().constData());
    }
    {
        const QJsonObject reset = config.value("reset").toObject(); QTemporaryDir dir;
        AccountClient client(origin, dir.path(), true, &policy); client.Start();
        client.Register(reset.value("username").toString(), reset.value("password").toString()); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("需要重置密码")), "registration cannot bypass reset credential");
        AccountWidget widget(&client);
        widget.findChild<QTabWidget*>("accountForms")->setCurrentIndex(2);
        widget.findChild<QLineEdit*>("accountResetPhone")->setText(reset.value("username").toString());
        widget.findChild<QLineEdit*>("accountActivation")->setText(reset.value("activation").toString());
        widget.findChild<QLineEdit*>("accountNewPassword")->setText(reset.value("password").toString());
        widget.findChild<QLineEdit*>("accountConfirmPassword")->setText(reset.value("password").toString());
        widget.findChild<QTabWidget*>("accountForms")->widget(2)->findChild<QPushButton*>("accountPrimary")->click(); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("密码已设置")), "real phone and credential reset form");
        client.Login(reset.value("username").toString(), reset.value("password").toString(), "Synthetic reset device"); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax"), "reset password phone login");
    }
    {
        QTemporaryDir dir; QJsonObject state;
        state.insert("origin",origin.toString()); state.insert("installation_id",QString("00000000-0000-4000-8000-000000000001"));
        state.insert("device_secret",AccountStore::RandomSecret()); state.insert("refresh_token",config.value("consumed_refresh"));
        AccountStore(dir.path()).Write(state); AccountClient client(origin,dir.path(),true,&policy); client.Start(); Wait(client);
        QJsonObject after; AccountStore(dir.path()).Read(&after);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax") && !after.contains("refresh_token"), "consumed refresh cannot reopen access");
    }
    {
        QTemporaryDir dir; AccountClient unreachable(QUrl("http://127.0.0.1:1"),dir.path(),true,&policy); unreachable.Start();
        unreachable.Login("synthetic-unreachable", "synthetic-invalid-password", "device"); Wait(unreachable);
        passed &= Check(!unreachable.HasSession() && !policy.Allows("smart-tax"), "network failure denies new work");
    }
#ifdef CAISHUI_ACCOUNT_CLIENT
    if (!config.value("workbook").toString().isEmpty()) {
        const QByteArray runtime = config.value("runtime").toString().toLocal8Bit();
        qputenv("SYY_EXCEL_PARSER_PATH", runtime+"/excel-parser.exe");
        qputenv("SYY_LEGACY_PPT_CONFIG", runtime+"/legacy-ppt.ini");
        QTemporaryDir dir;
        AccountClient client(origin,dir.path(),true,&policy); client.Start();
        const QJsonObject full = config.value("full").toObject();
        client.Login(full.value("username").toString(),full.value("password").toString(),"Synthetic report device"); Wait(client);
        passed &= Check(policy.Allows("financial-statements"), "full account grants financial module");
        BusinessAnalysisWorker worker(CreateBusinessAnalysisAdapter()); worker.SetAuthorization(&policy);
        bool valid = false; QString analysisId; QStringList reportPaths;
        AnalysisSummary retainedSummary;
        QObject::connect(&worker,&BusinessAnalysisWorker::ValidationFinished,[&](const QString&,quint64,bool ok,const QString&) { valid=ok; });
        QObject::connect(&worker,&BusinessAnalysisWorker::AnalysisReady,[&](const QString&,quint64,const AnalysisSummary& result) { retainedSummary=result; analysisId=result.analysisId; });
        QObject::connect(&worker,&BusinessAnalysisWorker::ExportReady,[&](const QString&,quint64,const QString& path) { reportPaths << path; });
        AnalysisParameters parameters;
        parameters.industry="manufacturing"; parameters.taxpayerType="general"; parameters.enterpriseSize="small-micro"; parameters.region="urban";
        const QStringList files {config.value("workbook").toString()};
        worker.Validate("financial-statements",1,files,parameters);
        worker.Review("financial-statements",2,files,parameters);
        passed &= Check(valid && !analysisId.isEmpty(), "authorized local Excel parsing and financial analysis");
        for (const QString& format : {QString("html"),QString("pptx")}) {
            for (const QString& type : {QString("financial"),QString("tax")}) {
                AnalysisExportRequest request; request.analysisId=analysisId; request.format=format; request.reportType=type;
                request.appearance.financialHtmlTheme="official"; request.appearance.taxHtmlTheme="official";
                request.appearance.financialPptTheme="commercial"; request.appearance.taxPptTheme="commercial";
                worker.Export("financial-statements",3,request);
                client.Check(); Wait(client);
            }
        }
        bool reportsOk = reportPaths.size() == 4;
        for (const QString& path : reportPaths) reportsOk &= QFileInfo(path).isFile() && QFileInfo(path).size() > 1000;
        passed &= Check(reportsOk, "authorized financial and tax HTML PPTX local exports");
        QJsonArray reports; for (const QString& path : reportPaths) reports.append(path);
        QFile reportReceipt(config.value("evidence").toString()+"/local-reports.json");
        if (reportReceipt.open(QIODevice::WriteOnly)) reportReceipt.write(QJsonDocument(reports).toJson());
        client.Logout(); Wait(client);
        bool preserved = reportsOk;
        for (const QString& path : reportPaths) preserved &= QFileInfo(path).isFile();
        passed &= Check(preserved, "logout preserves exported local files");
    }
#endif
    return passed ? 0 : 1;
}
