#include "accountsessionflow.h"
#include "desktopactivation.h"
#include "accountclient.h"
#include "payslipaccountservice.h"
#include "contentsync.h"
#include "publiccontentrefresh.h"
#include "accountlogindialog.h"
#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"
#include "updateclient.h"
#include <QApplication>
#include <QEventLoop>
#include <QDir>
#include <QUuid>
#include <QRegularExpression>
#include <QMessageBox>
#include <QTimer>
#include <QEvent>
#include <QDialog>
#include <QPointer>

namespace {
// Reject nested modal loops before destroying their owning workspace. Snapshot
// guarded pointers because a rejection callback may remove another dialog.
void RejectWorkspaceDialogs(QWidget& workspace)
{
    QList<QPointer<QDialog>> dialogs;
    for (auto* dialog : workspace.findChildren<QDialog*>())
        if (dialog->isModal() && dialog->isVisible()) dialogs.prepend(dialog);
    for (const auto& dialog : dialogs) if (dialog) dialog->reject();
}
class WorkspaceCloseObserver : public QObject {
public:
    WorkspaceCloseObserver(MainWindow& window, QEventLoop& loop) : m_window(window),m_loop(loop) { window.installEventFilter(this); }
    bool receivedClose() const { return m_receivedClose; }
protected:
    bool eventFilter(QObject* watched,QEvent* event) override {
        if (watched==&m_window && event->type()==QEvent::Close) {
            m_receivedClose = true;
            QTimer::singleShot(0,this,[this] { if (!m_window.isVisible()) { RejectWorkspaceDialogs(m_window); m_loop.quit(); } });
        }
        return false;
    }
private:
    bool m_receivedClose = false;
    MainWindow& m_window;
    QEventLoop& m_loop;
};
}

static int RunSession(QApplication& application, const QUrl& origin,
                      const QString& stateDirectory, const QString& deviceDirectory,
                      bool allowLoopback, int slot)
{
    const bool oldQuit = application.quitOnLastWindowClosed();
    application.setQuitOnLastWindowClosed(false);
    PublicContentRefresh publicContent(origin,deviceDirectory+"/public-content",stateDirectory+"/public-content");
    int result = 0;
    for (;;) {
        ContentCatalog::Reset();
        WorkAuthorization authorization;
        AccountClient client(origin,stateDirectory,allowLoopback,&authorization);
        client.SetWindowSlot(slot);
        if (!client.Start()) {
            QMessageBox::information(nullptr,QStringLiteral("账号服务"),client.Message()); result=28; break;
        }
        ContentCatalog::Current().allowBundledFallback=false;
        if(application.property("desktopHandoffRequested").toBool())break;
        {
            AccountLoginDialog login(&client);
            login.setProperty("desktopActivationRoot",true);
            QObject::connect(&publicContent,&QThread::finished,&login,[&] {
                ContentCatalog::Current()=publicContent.result;
                login.RefreshPublicContent();
            });
            QTimer::singleShot(0,&login,[&] {
                DesktopActivation::Present(&login);
                if (!publicContent.isRunning()) publicContent.start();
            });
            if (login.exec()!=QDialog::Accepted) {
                if (client.MustReopen()) continue;
                break;
            }
        }
        if (!client.HasSession() || client.MustReopen()) continue;
        if (!client.BeginLocalWork()) { result=30; break; }
        QString contentError;
        SyncWorkspaceContent(client,deviceDirectory+"/content",&contentError,false,stateDirectory+"/content");
        if(application.property("desktopHandoffRequested").toBool())break;
        if(client.MustReopen())continue;
        // Nothing in the business workspace exists before verified login.
        // Stack destruction waits for the old worker before another login starts.
        {
            PayslipAccountService payslipService(&client,origin,deviceDirectory+"/payroll-mail");
            MainWindow window(nullptr,&authorization,false,true);
            window.SetAccountClient(&client,&payslipService);
            UpdateClient updateClient(&window, UpdateClient::Lifetime::AccountWorkspace);
            BusinessAnalysisController analysisController(&window,CreateBusinessAnalysisAdapter());
            QEventLoop session;
            WorkspaceCloseObserver closeObserver(window,session);
            QObject::connect(&application,&QApplication::lastWindowClosed,&session,&QEventLoop::quit);
            QObject::connect(&application,&QCoreApplication::aboutToQuit,&session,&QEventLoop::quit);
            bool closing = false;
            QObject::connect(&client,&AccountClient::Changed,&window,[&] {
                if (client.MustReopen() && !closing) {
                    closing=true;
                    QTimer::singleShot(0,&window,[&] { RejectWorkspaceDialogs(window); window.close(); session.quit(); });
                }
            });
            window.setProperty("desktopActivationRoot",true);
            window.show(); DesktopActivation::Present(&window); session.exec();
            // The account client uses a nested event loop, so application aboutToQuit
            // does not mark an ordinary workspace close. Logout creates another login.
            if (closeObserver.receivedClose() && !window.isVisible() && !closing && !client.MustReopen()
                    && !application.property("desktopHandoffRequested").toBool())
                updateClient.ApplyOnNormalExit();
            authorization.Deny(); window.hide();
        }
        if (!client.MustReopen()) break;
    }
    application.setQuitOnLastWindowClosed(oldQuit);
    return result;
}

int RunAccountApplication(QApplication& app, const QUrl& origin, const QString& directory, bool loopback)
{
    return RunSession(app, origin, directory, directory, loopback, 0);
}

// Older clients read the device identity from the original DPAPI session file.
// Seed it under their lock on first use, then copy only the two device fields.
static bool ReadDeviceIdentity(const QString& directory, const QUrl& origin, QJsonObject& identity)
{
    AccountStore store(directory);
    QJsonObject state;
    if (!store.Read(&state)) return false;
    if (state.isEmpty()) {
        QLockFile guard(directory + "/account.lock");
        guard.setStaleLockTime(0);
        if (!guard.tryLock(1500)) {
            // A legacy client can hold the lock after publishing its identity.
            if (!store.Read(&state) || state.isEmpty()) return false;
        } else {
            if (!store.Read(&state)) return false;
            if (state.isEmpty()) {
                state.insert("origin", origin.toString());
                state.insert("installation_id", QUuid::createUuid().toString().mid(1,36));
                state.insert("device_secret", AccountStore::RandomSecret());
                state.insert("protocol_version", 2);
                if (state["device_secret"].toString().isEmpty() || !store.Write(state)) return false;
            }
        }
    }
    if (state["origin"].toString() != origin.toString() || QUuid(state["installation_id"].toString()).isNull()
        || !QRegularExpression("^[A-Za-z0-9_-]{43,128}$").match(state["device_secret"].toString()).hasMatch()) return false;
    for (const auto key : {"origin","installation_id","device_secret"}) identity.insert(key,state.value(key));
    identity.insert("protocol_version",2);
    return true;
}

int RunAccountWindows(QApplication& app, const QUrl& origin, const QString& directory, bool loopback)
{
    QJsonObject identity;
    if (QDir().mkpath(directory) && ReadDeviceIdentity(directory, origin, identity)) {
        for (int slot = 1; slot <= 32767; ++slot) {
            const QString profile = directory + "/windows/" + QString::number(slot);
            if (!QDir().mkpath(profile)) break;
            QLockFile lease(profile + "/window.lock");
            lease.setStaleLockTime(0);
            if (!lease.tryLock(0)) {
                if (lease.error() != QLockFile::LockFailedError) break;
                continue;
            }
            AccountStore store(profile);
            QJsonObject state;
            if (!store.Read(&state)) break;
            if (state.isEmpty()) {
                if (!store.Write(identity)) break;
            } else if (state["installation_id"] != identity["installation_id"]
                       || state["device_secret"] != identity["device_secret"]
                       || state["origin"] != identity["origin"]) break;
            return RunSession(app, origin, profile, directory, loopback, slot);
        }
    }
    QMessageBox::warning(nullptr,QStringLiteral("税参谋2.0"),QStringLiteral("无法读取或写入本机账号资料，请检查当前 Windows 用户的资料目录权限。"));
    return 28;
}
