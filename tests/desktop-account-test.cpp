// Issue105: v2 replaces historical four-device/reset expectations.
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
#include <QScreen>
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "mainwindow.h"
#include "businessanalysiscontroller.h"
#include "smarttaxworkspace.h"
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
static void Control(const QJsonObject& config, const QString& action, const QJsonObject& extra = {}) {
    QJsonObject command = extra; command.insert("action", action);
    QFile file(config.value("evidence").toString() + "/control.private.json");
    if (file.open(QIODevice::WriteOnly)) file.write(QJsonDocument(command).toJson());
}
static bool Geometry(QWidget& window, const QJsonObject& config, const QString& state, const QSize& requested) {
    window.resize(requested); QTest::qWait(60);
    bool fits=window.size()==requested; QJsonArray controls;
    for (auto* item : window.findChildren<QWidget*>()) {
        if (!item->isVisible() || !item->objectName().startsWith("account")
            || !(qobject_cast<QLineEdit*>(item) || qobject_cast<QPushButton*>(item))) continue;
        const QRect bounds(item->mapTo(&window,QPoint()),item->size());
        fits &= window.rect().contains(bounds) && item->height()>=30;
        controls.append(QJsonObject{{"name",item->objectName()},{"x",bounds.x()},{"y",bounds.y()},{"width",bounds.width()},{"height",bounds.height()}});
    }
    const QString path=config.value("evidence").toString()+"/geometry.json"; QJsonArray records;
    QFile before(path); if(before.open(QIODevice::ReadOnly)) records=QJsonDocument::fromJson(before.readAll()).array(); before.close();
    records.append(QJsonObject{{"state",state},{"width",window.width()},{"height",window.height()},
        {"devicePixelRatio",window.devicePixelRatioF()},{"logicalDpi",QApplication::primaryScreen()->logicalDotsPerInch()},
        {"controlsFit",fits},{"controls",controls}});
    QFile after(path); if(after.open(QIODevice::WriteOnly)) after.write(QJsonDocument(records).toJson());
    return fits;
}
int main(int argc, char** argv) {
    QApplication app(argc, argv); app.setApplicationVersion("0.4.0.1030");
    QStandardPaths::setTestModeEnabled(true); app.setStyle("Fusion"); app.setFont(QFont("Microsoft YaHei UI", 10));
    if (app.arguments().size() != 2) return 2;
    QFile configFile(app.arguments()[1]); if (!configFile.open(QIODevice::ReadOnly)) return 2;
    const QJsonObject config = QJsonDocument::fromJson(configFile.readAll()).object(); configFile.close();
    const QUrl origin(config.value("origin").toString());
    QFile qss(":/styles/styles.qss"); if (qss.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(qss.readAll()));
    bool passed = true;
    passed &= Check(!AccountTransport::ValidOrigin(QUrl("http://example.com"), false)
        && !AccountTransport::ValidOrigin(QUrl("https://user:pass@example.com"), false)
        && !AccountTransport::ValidOrigin(QUrl("https://example.com/?token=x"), false)
        && AccountTransport::ValidOrigin(QUrl("https://scm.uf-tree.com"), false)
        && AccountTransport::ValidOrigin(origin, true), "origin restrictions including target HTTPS");
    WorkAuthorization policy;
    passed &= Check(!policy.Allows("smart-tax"), "default deny");
    policy.Grant({"smart-tax"}, 20);
    passed &= Check(policy.Allows("smart-tax") && !policy.Allows("tax-library"), "unchanged module isolation");
    QTest::qWait(30); passed &= Check(!policy.Allows("smart-tax"), "monotonic deadline");
    QTemporaryDir temp;
    const QString stateDir = temp.path() + "/account", secondDir = temp.path() + "/second";
    const QJsonObject active = config.value("active").toObject();
    QString installation;
    {
        AccountClient client(origin, stateDir, true, &policy); passed &= Check(client.Start(), "protected installation start");
        AccountClient duplicate(origin, stateDir, true, &policy); passed &= Check(!duplicate.Start(), "per origin process lock");
#ifdef CAISHUI_ACCOUNT_CLIENT
        MainWindow window(nullptr, &policy); window.SetAccountClient(&client); window.resize(1248,828); window.show();
        AccountWidget& widget = *window.findChild<AccountWidget*>();
#else
        AccountWidget widget(&client); widget.resize(900,720); widget.show();
#endif
        QTest::qWait(60);
        auto* forms = widget.findChild<QTabWidget*>("accountForms");
        passed &= Check(forms->count()==2 && forms->tabText(0)==QStringLiteral("登录") && forms->tabText(1)==QStringLiteral("注册"), "only login and register tabs");
        auto* registrationPassword = widget.findChild<QLineEdit*>("accountRegisterPassword");
        auto* registrationConfirm = widget.findChild<QLineEdit*>("accountRegisterConfirm");
        const QString longPassword = QString(5000, QChar(0x5bc6)) + " !1";
        registrationPassword->setText(longPassword);
        passed &= Check(registrationPassword->text()==longPassword && registrationPassword->echoMode()==QLineEdit::Password
            && registrationPassword->actions().isEmpty(), "long Unicode password untruncated and no reveal action");
        forms->setCurrentIndex(1);
#ifdef CAISHUI_ACCOUNT_CLIENT
        passed &= Check(Geometry(window,config,"registration",QSize(1248,828)),"registration small native geometry");
        if (config.value("capture_ui").toBool()) {
            window.grab().save(config.value("evidence").toString()+"/register-1248x828.png");
        }
        passed &= Check(Geometry(window,config,"registration",QSize(1360,860)),"registration large native geometry");
        if (config.value("capture_ui").toBool()) window.grab().save(config.value("evidence").toString()+"/register-1360x860.png");
#endif
        widget.findChild<QLineEdit*>("accountRegisterPhone")->setText(active.value("username").toString());
        registrationPassword->setText("1"); registrationConfirm->setText("2");
        auto* registerButton = forms->widget(1)->findChild<QPushButton*>("accountPrimary"); registerButton->click();
        passed &= Check(!client.Busy() && widget.findChild<QLabel*>("accountStatus")->text().contains(QStringLiteral("两次密码不一致")), "password confirmation mismatch");
        client.Register("not-a-phone", "1"); passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("11 位")), "invalid phone rejected");
        client.Register(active.value("username").toString(), ""); passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("不能为空")), "empty password rejected");
        registrationConfirm->setText("1"); registerButton->click(); Wait(client);
        passed &= Check(!client.HasSession() && client.Message().contains(QStringLiteral("可试用24小时")) && client.Message().contains(QStringLiteral("有效至")), "first registration has dated 24 hour trial");
        passed &= Check(registrationPassword->text().isEmpty() && registrationConfirm->text().isEmpty() && forms->currentIndex()==0, "registered redirects login and clears password inputs");
        client.Register(active.value("username").toString(), "changed"); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("已注册")), "duplicate cannot replace password");
        client.Login(active.value("username").toString(), "wrong", "Synthetic A"); Wait(client);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax"), "wrong password denied");
        widget.findChild<QLineEdit*>("accountPassword")->setText("1");
        forms->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); client.Check(); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax") && policy.Allows("financial-statements"), "real form login accepts one character password");
        passed &= Check(!client.Info().value("account_id").toString().isEmpty() && client.Info().value("device_limit").toInt()==2, "opaque account id and two device contract");
        AccountStore store(stateDir); QJsonObject saved; store.Read(&saved); installation=saved.value("installation_id").toString();
        passed &= Check(saved.value("protocol_version").toInt()==2 && !saved.contains("password") && !saved.contains("account_id"), "DPAPI v2 state excludes password and account id");
        QFile encrypted(stateDir+"/session.dpapi"); encrypted.open(QIODevice::ReadOnly); const QByteArray bytes=encrypted.readAll();
        passed &= Check(!bytes.contains("refresh_token") && !bytes.contains("installation_id"), "DPAPI data encrypted on disk");
        WorkAuthorization secondPolicy; AccountClient second(origin, secondDir, true, &secondPolicy); second.Start();
        second.Login(active.value("username").toString(), "1", "Synthetic B"); Wait(second); client.Check(); Wait(client);
        passed &= Check(second.HasSession() && secondPolicy.Allows("smart-tax") && policy.Allows("smart-tax") && client.Info().value("devices").toArray().size()==2, "two fixed devices concurrently authorized");
        QTemporaryDir thirdDir; WorkAuthorization thirdPolicy; AccountClient third(origin, thirdDir.path(), true, &thirdPolicy); third.Start();
        third.Login(active.value("username").toString(), "1", "Synthetic C"); Wait(third);
        passed &= Check(!third.HasSession() && !thirdPolicy.Allows("smart-tax") && third.Message().contains(QStringLiteral("联系管理员")), "third device rejected with backend replacement guidance");
        bool releasePresent=false;
        for (auto* button : widget.findChildren<QPushButton*>()) releasePresent |= button->text().contains(QStringLiteral("释放"));
        passed &= Check(!releasePresent && !widget.findChild<QLineEdit*>("accountActivation"), "no customer release or reset credential entry");
#ifdef CAISHUI_ACCOUNT_CLIENT
        passed &= Check(Geometry(window,config,"session",QSize(1248,828)),"session small native geometry");
        if (config.value("capture_ui").toBool()) {
            window.grab().save(config.value("evidence").toString()+"/session-1248x828.png");
        }
        passed &= Check(Geometry(window,config,"session",QSize(1360,860)),"session large native geometry");
        if (config.value("capture_ui").toBool()) window.grab().save(config.value("evidence").toString()+"/session-1360x860.png");
        policy.Deny();
        CountingAdapter* adapter = new CountingAdapter; BusinessAnalysisWorker worker(adapter); worker.SetAuthorization(&policy);
        worker.Validate("financial-statements",1,{"C:/SYNTHETIC_FINANCE_DO_NOT_SEND.xlsx"},AnalysisParameters());
        worker.Generate("financial-statements",2,{},AnalysisParameters()); worker.Review("financial-statements",3,{},AnalysisParameters());
        worker.Export("financial-statements",4,AnalysisExportRequest());
        passed &= Check(adapter->calls==0, "full product financial worker denies before adapter");
        auto* modules=window.findChild<QListWidget*>("moduleList"); modules->setCurrentRow(1); QTest::qWait(20);
        passed &= Check(window.findChild<QStackedWidget*>("workspaceStack")->currentWidget()->findChild<AccountWidget*>()!=nullptr, "full product unauthorized navigation returns account");
        auto* smart=window.findChild<SmartTaxWorkspace*>(); QMetaObject::invokeMethod(smart,"Calculate",Qt::DirectConnection);
        passed &= Check(smart->ResultHtml().isEmpty(), "full product smart tax denies missing grant");
        client.Check(); Wait(client);
#endif
    }
    {
        AccountClient restored(origin,stateDir,true,&policy); restored.Start();
        QJsonObject consumed; AccountStore(stateDir).Read(&consumed);
        passed &= Check(restored.Busy() && !consumed.contains("refresh_token"), "refresh credential removed durably before send");
        restored.Check(); restored.Check(); Wait(restored);
        passed &= Check(restored.HasSession() && policy.Allows("smart-tax"), "restart single flight refresh succeeds");
        restored.Logout(); Wait(restored);
        passed &= Check(!restored.HasSession() && !policy.Allows("smart-tax") && restored.MustReopen(), "logout denies and requires reopen");
        QJsonObject after; AccountStore(stateDir).Read(&after);
        passed &= Check(!after.contains("refresh_token") && after.value("installation_id").toString()==installation, "logout keeps installation but removes refresh");
    }
    {
        AccountClient again(origin,stateDir,true,&policy); again.Start(); again.Login(active.value("username").toString(),"1","Synthetic A renamed"); Wait(again);
        passed &= Check(again.HasSession() && again.Info().value("devices").toArray().size()==2, "same installation relogin keeps same slot after logout");
        WorkAuthorization secondPolicy; AccountClient second(origin,secondDir,true,&secondPolicy); second.Start(); Wait(second);
        Control(config,"release",{{"phone",active.value("username")},{"device_id",again.DeviceId()}});
        again.Check(); Wait(again); second.Check(); Wait(second);
        passed &= Check(!again.HasSession() && !policy.Allows("smart-tax") && second.HasSession() && secondPolicy.Allows("smart-tax"), "backend release A denies A while B stays usable");
        QTemporaryDir dir; WorkAuthorization nextPolicy; AccountClient next(origin,dir.path(),true,&nextPolicy); next.Start();
        next.Login(active.value("username").toString(),"1","Synthetic C replacement"); Wait(next);
        passed &= Check(next.HasSession() && nextPolicy.Allows("smart-tax"), "replacement device can take released slot");
        Control(config,"expire",{{"phone",active.value("username")}}); second.Check(); Wait(second);
        passed &= Check(!secondPolicy.Allows("smart-tax") && second.Message().contains(QStringLiteral("已到期")), "expiry reply immediately denies new work");
        Control(config,"grant",{{"phone",active.value("username")}}); second.Check(); Wait(second);
        passed &= Check(secondPolicy.Allows("smart-tax"), "backend dated renewal restores permission");
        Control(config,"disable",{{"phone",active.value("username")}}); second.Check(); Wait(second);
        passed &= Check(!second.HasSession() && !secondPolicy.Allows("smart-tax"), "disable revokes without restoring from old response");
    }
    for (const auto value : config.value("denials").toArray()) {
        const QJsonObject item=value.toObject(); QTemporaryDir dir; AccountClient client(origin,dir.path(),true,&policy); client.Start();
        client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic denied"); Wait(client);
        const QMap<QString,QString> fragments {{"expired",QStringLiteral("已到期")},{"not_started",QStringLiteral("尚未生效")},
            {"pending",QStringLiteral("尚未开通")},{"disabled",QStringLiteral("已停用")},{"staff",QStringLiteral("手机号或密码不正确")}};
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax") && client.Message().contains(fragments.value(item.value("case").toString())),item.value("case").toString().toLatin1().constData());
    }
    {
        QTemporaryDir dir; AccountClient client(origin,dir.path(),true,&policy); client.Start();
        const auto item=config.value("reregister").toObject(); client.Register(item.value("username").toString(),"new"); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("核实身份")), "reregister requires identity confirmation and no fresh trial");
        client.Login(item.value("username").toString(),"new","Synthetic reviewed"); Wait(client);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax"), "review pending cannot work");
        Control(config,"confirm",{{"phone",item.value("username")}}); client.Login(item.value("username").toString(),"new","Synthetic reviewed"); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax") && client.Info().value("authorization_kind").toString()=="formal", "identity confirmation restores remaining formal grant");
    }
    {
        const auto item=config.value("long").toObject(); QTemporaryDir dir; AccountClient client(origin,dir.path(),true,&policy); client.Start();
        const QString password=QString(5000,QChar(0x5bc6))+" !1"; client.Register(item.value("username").toString(),password); Wait(client);
        client.Login(item.value("username").toString(),password,"Synthetic long password"); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax"), "5000 character Unicode password round trip");
    }
    {
        QTemporaryDir dir; AccountClient client(origin,dir.path(),true,&policy); client.Start();
        client.Register("13900000998",QString(70000,'x'));
        passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("没有被截断")), "request budget rejects explicitly without truncation");
        client.Register("13900000998",QString(25000,QChar(0x5bc6)));
        passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("没有被截断")), "request budget counts multibyte UTF8 bytes");
        client.Register("13900000998",QString(33000,'"'));
        passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("没有被截断")), "request budget counts JSON escaping overhead");
    }
    {
        QTemporaryDir dir; QJsonObject state{{"origin",origin.toString()},{"installation_id",QString("00000000-0000-4000-8000-000000000001")},
            {"device_secret",AccountStore::RandomSecret()},{"refresh_token",AccountStore::RandomSecret()}};
        AccountStore(dir.path()).Write(state); AccountClient client(origin,dir.path(),true,&policy); client.Start();
        QJsonObject after; AccountStore(dir.path()).Read(&after);
        passed &= Check(!client.Busy() && !client.HasSession() && !after.contains("refresh_token") && after.value("installation_id")==state.value("installation_id")
            && after.value("device_secret")==state.value("device_secret"), "legacy DPAPI upgrade keeps device and discards old protocol credential");
    }
    {
        QTemporaryDir dir; const auto item=config.value("legacy").toObject(); AccountClient client(origin,dir.path(),true,&policy); client.Start();
        client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic legacy unlimited"); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax") && client.Info().value("entitlement").toObject().value("expires_at").isNull(),
                        "legacy undated grant retained under short online freshness");
    }
    {
        QTemporaryDir dir; QJsonObject state{{"origin",origin.toString()},{"installation_id",QString("00000000-0000-4000-8000-000000000002")},
            {"device_secret",AccountStore::RandomSecret()},{"refresh_token",config.value("consumed_refresh")},{"protocol_version",2}};
        AccountStore(dir.path()).Write(state); AccountClient client(origin,dir.path(),true,&policy); client.Start(); Wait(client);
        QJsonObject after; AccountStore(dir.path()).Read(&after);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax") && !after.contains("refresh_token"), "replayed v2 refresh is rejected and removed from DPAPI");
    }
    const auto loss=config.value("loss").toObject(); const QString lossDir=temp.path()+"/loss";
    { AccountClient client(origin,lossDir,true,&policy); client.Start(); client.Login(loss.value("username").toString(),loss.value("password").toString(),"Synthetic lost response"); Wait(client); }
    {
        Control(config,"drop_refresh"); AccountClient client(origin,lossDir,true,&policy); client.Start(); client.Check(); Wait(client);
        QJsonObject after; AccountStore(lossDir).Read(&after);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax") && !after.contains("refresh_token"), "lost refresh response never leaves replayable credential");
    }
    {
        AccountClient client(origin,lossDir,true,&policy); client.Start();
        passed &= Check(!client.Busy() && !client.HasSession(), "restart after lost refresh requires login without replay");
        client.Login(loss.value("username").toString(),loss.value("password").toString(),"Synthetic recovered"); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax"), "password login recovers after ambiguous refresh");
    }
    {
        QTemporaryDir dir; AccountClient client(QUrl("http://127.0.0.1:1"),dir.path(),true,&policy); client.Start();
        client.Login("13900000001","x","Synthetic offline"); Wait(client);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax"), "network failure denies new work");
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
        QObject::connect(&worker,&BusinessAnalysisWorker::ValidationFinished,[&](const QString&,quint64,bool ok,const QString&) { valid=ok; });
        QObject::connect(&worker,&BusinessAnalysisWorker::AnalysisReady,[&](const QString&,quint64,const AnalysisSummary& result) { analysisId=result.analysisId; });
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
