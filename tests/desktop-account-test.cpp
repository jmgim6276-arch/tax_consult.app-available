// Issue105: v2 replaces historical four-device/reset expectations.
#include "accountclient.h"
#include "accounttransport.h"
#include "accountwidget.h"
#include "accountlogindialog.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QLineEdit>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTest>
#include <QTextStream>
#include <QStackedWidget>
#include <QCheckBox>
#include <QPlainTextEdit>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QFileInfo>
#include <QMessageBox>
#include <QTimer>
#include <QListWidget>
#include <QLabel>
#include <QScreen>
#include <QPointer>
#include <QAbstractButton>
#include <QUuid>
#include <QInputMethodEvent>
#include <QTextCursor>
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "accountsessionflow.h"
#include "contentsync.h"
#include "mainwindow.h"
#include "businessanalysiscontroller.h"
#include "smarttaxworkspace.h"
#include "reportcenterpage.h"
#include <QStackedWidget>
class UpgradeObserver : public QObject {
public:
    int shown=0;
    bool presentationOk=true;
    bool eventFilter(QObject* object,QEvent* event) override {
        auto* dialog=qobject_cast<QProgressDialog*>(object);
        if(dialog && event->type()==QEvent::Show && dialog->objectName()=="contentUpgradeProgress") {
            ++shown;
            presentationOk &= dialog->windowTitle()==QStringLiteral("正在升级")
                && dialog->labelText()==QStringLiteral("正在升级，请稍候…")
                && dialog->minimum()==0 && dialog->maximum()==0;
        }
        return false;
    }
};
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
            || !(qobject_cast<QLineEdit*>(item) || qobject_cast<QPushButton*>(item) || qobject_cast<QPlainTextEdit*>(item)
                 || qobject_cast<QCheckBox*>(item) || item->objectName()=="accountSupportImage")) continue;
        const QRect bounds(item->mapTo(&window,QPoint()),item->size());
        bool ancestorFits=true;
        for(QWidget* ancestor=item->parentWidget(); ancestor && ancestor!=&window; ancestor=ancestor->parentWidget())
            ancestorFits &= ancestor->rect().contains(QRect(item->mapTo(ancestor,QPoint()),item->size()));
        fits &= window.rect().contains(bounds) && item->height()>=(qobject_cast<QCheckBox*>(item) ? 28 : 30) && ancestorFits;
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
    QApplication app(argc, argv); app.setApplicationVersion("0.4.1.1102");
    QStandardPaths::setTestModeEnabled(true); app.setStyle("Fusion"); app.setFont(QFont("Microsoft YaHei UI", 10));
    if (app.arguments().size() != 2) return 2;
    QFile configFile(app.arguments()[1]); if (!configFile.open(QIODevice::ReadOnly)) return 2;
    const QJsonObject config = QJsonDocument::fromJson(configFile.readAll()).object(); configFile.close();
    const QUrl origin(config.value("origin").toString());
    QFile qss(":/styles/styles.qss"); if (qss.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(qss.readAll()));
    bool passed = true;
#ifdef CAISHUI_ACCOUNT_CLIENT
    {
        WorkAuthorization auth;auth.Grant({"financial-statements","purchase-sales-invoices","smart-tax"},60000);
        ReportCenterPage page(&auth);page.show();
        auto* financial=page.findChild<QCheckBox*>("reportInclude_financial");
        auto* invoices=page.findChild<QCheckBox*>("reportInclude_invoices");
        auto* generate=page.findChild<QPushButton*>("integratedGenerate");
        passed &= Check(financial->isEnabled(),"report intent and missing-material generation guard");passed &= Check(!financial->isChecked(),"report intent and missing-material generation guard");
        financial->click();passed &= Check(financial->isChecked(),"report intent and missing-material generation guard");
        passed &= Check(page.findChild<QLabel*>("reportMaterial_balance")->text().contains(QStringLiteral("必需缺失")),"report intent and missing-material generation guard");
        passed &= Check(page.findChild<QLabel*>("reportMaterial_profit")->text().contains(QStringLiteral("必需缺失")),"report intent and missing-material generation guard");
        passed &= Check(!generate->isEnabled(),"report intent and missing-material generation guard");
        auto* owners=page.findChild<QTableWidget*>("integratedShareholders");
        static_cast<QDoubleSpinBox*>(owners->cellWidget(0,1))->setValue(60);
        static_cast<QDoubleSpinBox*>(owners->cellWidget(1,1))->setValue(40);
        passed &= Check(financial->isChecked(),"report intent and missing-material generation guard");passed &= Check(!generate->isEnabled(),"report intent and missing-material generation guard");
        financial->click();passed &= Check(generate->isEnabled(),"report intent and missing-material generation guard");
        passed &= Check(page.findChild<QLabel*>("reportMaterial_balance")->text().contains(QStringLiteral("可选")),"report intent and missing-material generation guard");
        invoices->click();passed &= Check(invoices->isChecked(),"report intent and missing-material generation guard");passed &= Check(!generate->isEnabled(),"report intent and missing-material generation guard");
        passed &= Check(page.findChild<QLabel*>("reportMaterial_sales")->text().contains(QStringLiteral("至少一类")),"report intent and missing-material generation guard");
        invoices->click();passed &= Check(generate->isEnabled(),"report intent and missing-material generation guard");
        WorkAuthorization denied;denied.Grant({"smart-tax"},60000);ReportCenterPage limited(&denied);
        passed &= Check(!limited.findChild<QCheckBox*>("reportInclude_financial")->isEnabled(),"report intent and missing-material generation guard");
        }
#endif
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
        AccountLoginDialog dialog(&client); dialog.show();
        auto* forms = dialog.findChild<QStackedWidget*>("accountLoginPages");
#ifdef CAISHUI_ACCOUNT_CLIENT
        passed &= Check(Geometry(dialog,config,"login",QSize(460,600)),"standalone login native geometry");
        if(config.value("capture_ui").toBool()) dialog.grab().save(config.value("evidence").toString()+"/login-460x600.png");
#endif
        bool publicContact=false;
        QTimer::singleShot(0,[&] {
            if(auto* contact=qobject_cast<QDialog*>(QApplication::activeModalWidget())) {
                publicContact=contact->objectName()=="accountContactDialog" && contact->findChild<QWidget*>("accountSupportImage") && !client.HasSession() && !client.HasSupport();
#ifdef CAISHUI_ACCOUNT_CLIENT
                passed &= Check(Geometry(*contact,config,"public-contact",QSize(360,420)),"public contact native geometry");
                if(config.value("capture_ui").toBool() && config.value("capture_set").toString()!="replacements") contact->grab().save(config.value("evidence").toString()+"/contact-360x420.png");
#endif
                if(auto* back=contact->findChild<QPushButton*>("accountContactBack")) back->click(); else contact->reject();
            }
        });
        for(auto* button : forms->widget(0)->findChildren<QPushButton*>()) if(button->property("accountContact").toBool()) button->click();
        passed &= Check(publicContact,"forgot password and device replacement contact is reachable before login without credentials");
        auto* phoneInput=dialog.findChild<QLineEdit*>("accountPhone"); phoneInput->setFocus();
        QInputMethodEvent phonePreedit("139",{}); QApplication::sendEvent(phoneInput,&phonePreedit);
        QInputMethodEvent phoneCommit; phoneCommit.setCommitString("13900000001"); QApplication::sendEvent(phoneInput,&phoneCommit);
        phoneInput->selectAll();
        passed &= Check(phoneInput->text()=="13900000001" && phoneInput->selectedText()=="13900000001" && !phoneInput->accessibleDescription().isEmpty(),"native phone IME commit selection and accessible hint preserved"); phoneInput->clear();
        passed &= Check(forms && forms->count()==4 && forms->widget(3)->findChild<QLineEdit*>("accountResetPassword") && !widget.findChild<QLineEdit*>("accountPassword"), "standalone login registration and support; no password form in My");
        auto* registrationPassword = dialog.findChild<QLineEdit*>("accountRegisterPassword");
        auto* registrationConfirm = dialog.findChild<QLineEdit*>("accountRegisterConfirm");
        const QString longPassword = QString(5000, QChar(0x5bc6)) + " !1";
        registrationPassword->setText(longPassword);
        passed &= Check(registrationPassword->text()==longPassword && registrationPassword->echoMode()==QLineEdit::Password
            && registrationPassword->findChild<QAbstractButton*>("accountPasswordEye"), "long Unicode password untruncated and masked by default");
        forms->widget(0)->findChild<QPushButton*>("accountLink")->click();
#ifdef CAISHUI_ACCOUNT_CLIENT
        passed &= Check(Geometry(dialog,config,"registration",QSize(460,600)),"standalone registration native geometry");
        if (config.value("capture_ui").toBool()) {
            dialog.grab().save(config.value("evidence").toString()+"/register-460x600.png");
        }
#endif
        dialog.findChild<QLineEdit*>("accountRegisterPhone")->setText(active.value("username").toString());
        registrationPassword->setText("1"); registrationConfirm->setText("2");
        auto* registerButton = forms->widget(1)->findChild<QPushButton*>("accountPrimary"); registerButton->click();
        passed &= Check(!client.Busy() && dialog.findChild<QLabel*>("accountStatus")->text().contains(QStringLiteral("两次密码不一致")), "password confirmation mismatch");
        client.Register("not-a-phone", "1"); passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("11 位")), "invalid phone rejected");
        client.Register(active.value("username").toString(), ""); passed &= Check(!client.Busy() && client.Message().contains(QStringLiteral("不能为空")), "empty password rejected");
        registrationConfirm->setText("1"); registerButton->click(); Wait(client);
        passed &= Check(!client.HasSession() && client.Message().contains(QStringLiteral("可试用24小时")) && client.Message().contains(QStringLiteral("有效至")), "first registration has dated 24 hour trial");
        passed &= Check(registrationPassword->text().isEmpty() && registrationConfirm->text().isEmpty() && forms->currentIndex()==0, "registered redirects login and clears password inputs");
        client.Register(active.value("username").toString(), "changed"); Wait(client);
        passed &= Check(client.Message().contains(QStringLiteral("已注册")), "duplicate cannot replace password");
        client.Login(active.value("username").toString(), "wrong", "Synthetic A"); Wait(client);
        passed &= Check(!client.HasSession() && !policy.Allows("smart-tax"), "wrong password denied");
        dialog.findChild<QLineEdit*>("accountPassword")->setText("1");
        forms->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); client.Check(); Wait(client);
        passed &= Check(client.HasSession() && policy.Allows("smart-tax") && policy.Allows("financial-statements"), "real form login accepts one character password");
#ifdef CAISHUI_ACCOUNT_CLIENT
        {
            UpgradeObserver observer; app.installEventFilter(&observer);
            QTemporaryDir content; QString error;
            passed &= Check(SyncWorkspaceContent(client,content.path(),&error,true) && observer.shown==0,
                "public content check has no synchronization dialog");
            passed &= Check(SyncWorkspaceContent(client,content.path(),&error) && observer.shown==1 && observer.presentationOk,
                "actual private update shows indeterminate upgrade activity");
            passed &= Check(SyncWorkspaceContent(client,content.path(),&error) && observer.shown==1,
                "valid cached content enters silently without update dialog");
            const auto entries=ContentCatalog::Current().entries;
            for(auto it=entries.constBegin();it!=entries.constEnd();++it) {
                if(it.key()=="support-config")continue;
                QFile corrupt(content.path()+"/"+it.value().value("sha256").toString());
                corrupt.open(QIODevice::WriteOnly);corrupt.write("damaged");corrupt.close();break;
            }
            passed &= Check(SyncWorkspaceContent(client,content.path(),&error) && observer.shown==2,
                "damaged cache repairs through upgrade activity");
            const QString cachedVersion=ContentCatalog::VersionId();
            ContentCatalog::Reset();Control(config,"fail_manifest");
            passed &= Check(SyncWorkspaceContent(client,content.path(),&error)
                && ContentCatalog::VersionId()==cachedVersion && !ContentCatalog::Current().notice.isEmpty()
                && !ContentCatalog::Path("help-fixture").isEmpty(),"offline manifest failure uses fully verified same-account cache with version notice");
            QTemporaryDir emptyContent;Control(config,"fail_manifest");
            passed &= Check(!SyncWorkspaceContent(client,emptyContent.path(),&error)
                && !ContentCatalog::Current().notice.isEmpty() && ContentCatalog::Path("minimum-wage","shipped").isEmpty()
                && policy.Allows("smart-tax"),"missing content blocks data fallback without revoking workspace authorization");
            app.removeEventFilter(&observer);ContentCatalog::Reset();
        }
#endif
        passed &= Check(!client.Info().value("account_id").toString().isEmpty() && client.Info().value("device_limit").toInt()==2, "opaque account id and two device contract");
        AccountStore store(stateDir); QJsonObject saved; store.Read(&saved); installation=saved.value("installation_id").toString();
        passed &= Check(saved.value("protocol_version").toInt()==2 && !saved.contains("password") && !saved.contains("account_id"), "DPAPI v2 state excludes password and account id");
        QFile encrypted(stateDir+"/session.dpapi"); encrypted.open(QIODevice::ReadOnly); const QByteArray bytes=encrypted.readAll(); encrypted.close();
        passed &= Check(!bytes.contains("refresh_token") && !bytes.contains("installation_id"), "DPAPI data encrypted on disk");
        auto* feedback=widget.findChild<QPlainTextEdit*>("accountFeedback");
        auto* submit=widget.findChild<QPushButton*>("accountPrimary");
        feedback->setFocus();
        QInputMethodEvent feedbackPreedit(QStringLiteral("建议"),{}); QApplication::sendEvent(feedback,&feedbackPreedit);
        QInputMethodEvent feedbackCommit; feedbackCommit.setCommitString(QStringLiteral("建议")); QApplication::sendEvent(feedback,&feedbackCommit);
        feedback->selectAll();
        passed &= Check(feedback->toPlainText()==QStringLiteral("建议") && feedback->textCursor().selectedText()==QStringLiteral("建议") && !feedback->accessibleDescription().isEmpty(),"native feedback IME selection and accessible hint preserved");
        feedback->setReadOnly(true); QTest::keyClicks(feedback,"x");
        feedback->setEnabled(false); QTest::keyClicks(feedback,"x");
        passed &= Check(feedback->toPlainText()==QStringLiteral("建议"),"native feedback readonly and disabled editing preserved");
        feedback->setEnabled(true); feedback->setReadOnly(false); feedback->clear();
        feedback->setPlainText(QString(199,QChar(0x5bc6))+QString::fromUtf8("😀"));
        passed &= Check(submit->isEnabled() && widget.findChild<QLabel*>("accountCounter")->text().startsWith("200"), "feedback counts Unicode codepoints");
        feedback->insertPlainText("x"); passed &= Check(!submit->isEnabled(), "201 feedback codepoints disabled without truncation");
        feedback->setPlainText(QStringLiteral("匿名桌面反馈重试测试")); Control(config,"drop_feedback");
        submit->click(); Wait(client);
        passed &= Check(!feedback->toPlainText().isEmpty() && widget.findChild<QLabel*>("accountFeedbackResult")->text().contains(QStringLiteral("未完成")), "lost feedback response keeps input");
        submit->click(); Wait(client);
        passed &= Check(feedback->toPlainText().isEmpty() && widget.findChild<QLabel*>("accountFeedbackResult")->text().contains(QStringLiteral("提交成功")), "same submission retry succeeds and clears only on confirmation");
        WorkAuthorization secondPolicy; AccountClient second(origin, secondDir, true, &secondPolicy); second.Start();
        second.Login(active.value("username").toString(), "1", "Synthetic B"); Wait(second); client.Check(); Wait(client);
        if (!(second.HasSession() && secondPolicy.Allows("smart-tax") && policy.Allows("smart-tax") && client.Info().value("devices").toArray().size()==2))
            QTextStream(stdout) << "DIAGNOSTIC two devices: " << second.HasSession() << ' ' << secondPolicy.Allows("smart-tax") << ' ' << policy.Allows("smart-tax") << ' ' << client.Info().value("devices").toArray().size() << " messages: " << second.Message() << " / " << client.Message() << '\n';
        passed &= Check(second.HasSession() && secondPolicy.Allows("smart-tax") && policy.Allows("smart-tax") && client.Info().value("devices").toArray().size()==2, "two fixed devices concurrently authorized");
        QTemporaryDir thirdDir; WorkAuthorization thirdPolicy; AccountClient third(origin, thirdDir.path(), true, &thirdPolicy); third.Start();
        third.Login(active.value("username").toString(), "1", "Synthetic C"); Wait(third);
        passed &= Check(!third.HasSession() && !thirdPolicy.Allows("smart-tax") && third.Message().contains(QStringLiteral("联系客服")), "third device rejected with backend replacement guidance");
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
        if (item.value("case").toString()=="expired" || item.value("case").toString()=="pending") {
            AccountLoginDialog help(&client); help.show();
            passed &= Check(client.HasSupport() && help.findChild<QStackedWidget*>("accountLoginPages")->currentIndex()==2, "first denied login has independent reachable support");
#ifdef CAISHUI_ACCOUNT_CLIENT
            if(item.value("case").toString()=="expired") {
                passed &= Check(Geometry(help,config,"support",QSize(620,760)),"standalone support native geometry");
                if(config.value("capture_ui").toBool()) help.grab().save(config.value("evidence").toString()+"/support-620x760.png");
            }
#endif
            QJsonObject saved; AccountStore(dir.path()).Read(&saved);
            passed &= Check(!saved.contains("support_token") && !saved.contains("password") && !saved.contains("refresh_token"), "support credential never persisted");
            QSignalSpy result(&client,&AccountClient::FeedbackFinished);
            client.SubmitFeedback(QUuid::createUuid().toString().mid(1,36),QStringLiteral("匿名到期账号求助")); Wait(client);
            passed &= Check(result.count()==1 && result.at(0).at(0).toBool() && !client.HasSession() && !policy.Allows("smart-tax"), "support feedback grants no business access");
            client.Logout(); Wait(client); passed &= Check(!client.HasSupport() && client.MustReopen(), "support logout clears credential");
        }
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
        passed &= Check(client.BeginLocalWork() && client.HasLocalWork(), "verified login enters local workspace session");
        const auto revision=policy.Revision();
        client.Check();
        passed &= Check(!client.Busy() && policy.Revision()==revision && policy.Allows("smart-tax"),
                        "local workspace check does not refresh or revoke authorization");
        client.Login("13900009999","wrong","Synthetic other");
        passed &= Check(!client.Busy() && policy.Allows("smart-tax") && client.HasLocalWork(),
                        "account switch cannot replace active local session");
        client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic online reauthentication"); Wait(client);
        passed &= Check(client.HasSession() && client.HasLocalWork() && policy.Revision()==revision && policy.Allows("smart-tax"),
                        "same-account online reauthentication preserves frozen local grant");
        client.Login(item.value("username").toString(),"wrong","Synthetic failed online reauthentication"); Wait(client);
        passed &= Check(!client.HasSession() && client.HasLocalWork() && policy.Allows("smart-tax") && !client.MustReopen(),
                        "failed online reauthentication does not end local work");
        for (const auto& failure : {QString("fail_session_503"), QString("fail_session_json")}) {
            Control(config,failure);
            client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic unverified online credential"); Wait(client);
            passed &= Check(!client.HasSession() && !client.PayrollContextCurrent(client.PayrollGeneration())
                            && client.HasLocalWork() && policy.Allows("smart-tax") && !client.MustReopen(),
                            "failed session validation denies online context and preserves local grant");
        }
        client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic restored online credential"); Wait(client);
        Control(config,"expire",{{"phone",item.value("username")}});
        client.SubmitFeedback(QUuid::createUuid().toString().mid(1,36),"Synthetic session expiry boundary"); Wait(client);
        passed &= Check(client.HasLocalWork() && policy.Allows("smart-tax") && !client.MustReopen(),
                        "online denial after expiry preserves the active local workspace");
        client.Logout(); Wait(client);
        passed &= Check(!client.HasLocalWork() && !policy.Allows("smart-tax") && client.MustReopen(),
                        "explicit logout ends local session even after online credential removal");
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
    {
        QTemporaryDir directory; const auto item=config.value("remember").toObject();
        {
            AccountClient client(origin,directory.path(),true,&policy); client.Start();
            AccountLoginDialog login(&client);
            auto* remember=login.findChild<QCheckBox*>("accountRememberPassword");
            passed &= Check(remember && remember->text()==QStringLiteral("记住密码"), "remember password keeps requested literal label");
            remember->setChecked(true);
            client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic remember"); Wait(client);
            QJsonObject state; AccountStore(directory.path()).Read(&state);
            passed &= Check(state.contains("refresh_token") && !state.contains("password"), "checked remember persists only protected refresh");
            remember->setChecked(false); AccountStore(directory.path()).Read(&state);
            passed &= Check(!state.contains("refresh_token") && !state.contains("remembered_phone") && client.HasSession(), "uncheck removes old persisted login but retains live session");
        }
        {
            AccountClient client(origin,directory.path(),true,&policy); client.Start();
            passed &= Check(!client.Busy() && !client.HasSession() && !client.RememberPassword(), "unchecked restart requires password and keeps preference");
            client.Login(item.value("username").toString(),item.value("password").toString(),"Synthetic remember"); Wait(client);
            client.SetRememberPassword(true);
        }
        {
            AccountClient client(origin,directory.path(),true,&policy); client.Start(); Wait(client);
            passed &= Check(client.HasSession() && policy.Allows("smart-tax"), "checked restart authenticates without password input");
            client.Logout(); Wait(client);
        }
        {
            AccountClient client(origin,directory.path(),true,&policy); client.Start();
            passed &= Check(!client.Busy() && !client.HasSession(), "logout prevents remembered login on next start");
        }
    }
#ifdef CAISHUI_ACCOUNT_CLIENT
    {
        Control(config,"lifecycle_network");
        QTemporaryDir directory; const auto item=config.value("flow").toObject();
        int phase=0; bool flowPassed=true; QPointer<MainWindow> previous;
        QTimer driver; driver.setInterval(25);
        QObject::connect(&driver,&QTimer::timeout,[&] {
            AccountLoginDialog* login=nullptr; MainWindow* main=nullptr; int mains=0;
            for (QWidget* top : QApplication::topLevelWidgets()) {
                if (auto* value=qobject_cast<AccountLoginDialog*>(top)) if(value->isVisible()) login=value;
                if (auto* value=qobject_cast<MainWindow*>(top)) { ++mains; if(value->isVisible()) main=value; }
            }
            if (phase==0 && login) {
                QTextStream(stdout) << "FLOW: initial login\n";
                flowPassed &= mains==0;
                login->findChild<QCheckBox*>("accountRememberPassword")->setChecked(false);
                login->findChild<QLineEdit*>("accountPhone")->setText(item.value("username").toString());
                login->findChild<QLineEdit*>("accountPassword")->setText("wrong");
                login->findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); phase=1;
            } else if (phase==1 && login && login->findChild<QLineEdit*>("accountPassword")->isEnabled()) {
                QTextStream(stdout) << "FLOW: failed login then retry\n";
                flowPassed &= mains==0;
                Control(config,"fail_manifest");
                login->findChild<QLineEdit*>("accountPassword")->setText(item.value("password").toString());
                login->findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); phase=2;
            } else if (phase==2 && main) {
                QTextStream(stdout) << "FLOW: first workspace\n";
                phase=3; flowPassed &= mains==1; previous=main;
                auto* contentNotice=main->findChild<QLabel*>("contentSnapshotNotice");
                flowPassed &= contentNotice && !contentNotice->text().isEmpty();
                auto edits=main->findChildren<QLineEdit*>(); if(!edits.isEmpty()) edits.first()->setText("SYNTHETIC_PREVIOUS_INPUT"); else flowPassed=false;
                auto* logout=main->findChild<AccountWidget*>()->findChild<QPushButton*>("accountLogout");
                QTimer::singleShot(0,[] { if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) box->button(QMessageBox::No)->click(); });
                logout->click(); flowPassed &= main->isVisible();
                QTimer::singleShot(0,[] { if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) box->button(QMessageBox::Yes)->click(); });
                logout->click();
            } else if (phase==3 && login) {
                QTextStream(stdout) << "FLOW: fresh login after logout\n";
                flowPassed &= previous.isNull() && mains==0 && login->findChild<QLineEdit*>("accountPassword")->text().isEmpty();
                login->findChild<QLineEdit*>("accountPhone")->setText(item.value("username").toString());
                login->findChild<QLineEdit*>("accountPassword")->setText(item.value("password").toString());
                login->findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); phase=4;
            } else if (phase==4 && main) {
                QTextStream(stdout) << "FLOW: second workspace then normal close\n";
                flowPassed &= mains==1;
                for(auto* edit : main->findChildren<QLineEdit*>()) flowPassed &= !edit->text().contains("SYNTHETIC_PREVIOUS_INPUT");
                phase=5; main->close();
            }
        });
        QTimer watchdog; watchdog.setSingleShot(true);
        QObject::connect(&watchdog,&QTimer::timeout,[&] { QTextStream(stdout)<<"FLOW timeout phase "<<phase<<'\n'; flowPassed=false; for(auto* top : QApplication::topLevelWidgets()) top->close(); });
        driver.start(); watchdog.start(60000);
        const int result=RunAccountApplication(app,origin,directory.path(),true); driver.stop(); watchdog.stop();
        passed &= Check(flowPassed && phase==5 && result==0, "production lifecycle: no main before login, failed login stays, single main, cancel logout, destroy old input then relogin and normal close");
        QTimer cancel; cancel.setInterval(25);
        QObject::connect(&cancel,&QTimer::timeout,[] { for(auto* top : QApplication::topLevelWidgets()) if(auto* login=qobject_cast<AccountLoginDialog*>(top)) login->reject(); });
        QTemporaryDir cancelled; cancel.start(); const int cancelResult=RunAccountApplication(app,origin,cancelled.path(),true); cancel.stop();
        bool noMain=true; for(auto* top : QApplication::topLevelWidgets()) noMain &= !qobject_cast<MainWindow*>(top);
        passed &= Check(cancelResult==0 && noMain, "startup cancel exits without constructing workspace");
        int forcedPhase=0; bool forcedPassed=true; QPointer<MainWindow> revokedWindow;
        QTimer revokeDriver; revokeDriver.setInterval(25);
        QObject::connect(&revokeDriver,&QTimer::timeout,[&] {
            AccountLoginDialog* login=nullptr; MainWindow* main=nullptr; int mains=0;
            for(auto* top : QApplication::topLevelWidgets()) {
                if(auto* value=qobject_cast<AccountLoginDialog*>(top)) if(value->isVisible()) login=value;
                if(auto* value=qobject_cast<MainWindow*>(top)) { ++mains; if(value->isVisible()) main=value; }
            }
            if(forcedPhase==0 && login) {
                QTextStream(stdout)<<"LOCAL FLOW: initial login\n";
                login->findChild<QLineEdit*>("accountPhone")->setText(item.value("username").toString());
                login->findChild<QLineEdit*>("accountPassword")->setText(item.value("password").toString());
                login->findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); forcedPhase=1;
            } else if(forcedPhase==1 && main) {
                QTextStream(stdout)<<"LOCAL FLOW: workspace retained while disabling account\n";
                revokedWindow=main; forcedPhase=2;
                Control(config,"disable",{{"phone",item.value("username")}});
                auto* account=main->findChild<AccountWidget*>();
                account->findChild<QPlainTextEdit*>("accountFeedback")->setPlainText("Synthetic disabled online request");
                account->findChild<QPushButton*>("accountPrimary")->click();
            } else if(forcedPhase==2 && main && !main->findChild<QPlainTextEdit*>("accountFeedback")->isReadOnly()) {
                QTextStream(stdout)<<"LOCAL FLOW: online request returned; explicit logout\n";
                forcedPassed &= mains==1 && revokedWindow==main;
                forcedPhase=3;
                QTimer::singleShot(0,[] { if(auto* box=qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) box->button(QMessageBox::Yes)->click(); });
                main->findChild<QPushButton*>("accountLogout")->click();
            } else if(forcedPhase==3 && login) {
                QTextStream(stdout)<<"LOCAL FLOW: fresh login after local logout\n";
                forcedPassed &= mains==0 && revokedWindow.isNull();
                login->findChild<QLineEdit*>("accountPhone")->setText(item.value("username").toString());
                login->findChild<QLineEdit*>("accountPassword")->setText(item.value("password").toString());
                login->findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary")->click(); forcedPhase=4;
            } else if(forcedPhase==4 && login && login->findChild<QLineEdit*>("accountPassword")->isEnabled()) {
                QTextStream(stdout)<<"LOCAL FLOW: next login denied\n";
                forcedPassed &= mains==0; forcedPhase=5; login->reject();
            }
        });
        QTimer revokeWatchdog; revokeWatchdog.setSingleShot(true);
        QObject::connect(&revokeWatchdog,&QTimer::timeout,[&] { QTextStream(stdout)<<"LOCAL FLOW timeout phase "<<forcedPhase<<"\n"; forcedPassed=false; for(auto* top:QApplication::topLevelWidgets()) top->close(); });
        QTemporaryDir revokedDirectory; revokeDriver.start(); revokeWatchdog.start(60000);
        const int revokedResult=RunAccountApplication(app,origin,revokedDirectory.path(),true); revokeDriver.stop(); revokeWatchdog.stop();
        QTextStream(stdout)<<"LOCAL FLOW result="<<revokedResult<<" phase="<<forcedPhase<<" invariants="<<forcedPassed<<"\n";
        passed &= Check(forcedPassed && forcedPhase==5 && revokedResult==0,"disabled online request preserves current workspace; explicit logout clears it; next login is denied");
    }
#endif
    return passed ? 0 : 1;
}
