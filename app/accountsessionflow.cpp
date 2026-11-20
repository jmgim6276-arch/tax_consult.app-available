#include "accountsessionflow.h"
#include "desktopactivation.h"
#include "accountclient.h"
#include "payslipaccountservice.h"
#include "contentsync.h"
#include "accountlogindialog.h"
#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"
#include "updateclient.h"
#include <QApplication>
#include <QEventLoop>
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
protected:
    bool eventFilter(QObject* watched,QEvent* event) override {
        if (watched==&m_window && event->type()==QEvent::Close)
            QTimer::singleShot(0,this,[this] { if (!m_window.isVisible()) { RejectWorkspaceDialogs(m_window); m_loop.quit(); } });
        return false;
    }
private:
    MainWindow& m_window;
    QEventLoop& m_loop;
};
}

int RunAccountApplication(QApplication& application, const QUrl& origin,
                          const QString& stateDirectory, bool allowLoopback)
{
    const bool oldQuit = application.quitOnLastWindowClosed();
    application.setQuitOnLastWindowClosed(false);
    int result = 0;
    for (;;) {
        ContentCatalog::Reset();
        WorkAuthorization authorization;
        AccountClient client(origin,stateDirectory,allowLoopback,&authorization);
        if (!client.Start()) {
            QMessageBox::information(nullptr,QStringLiteral("账号服务"),client.Message()); result=28; break;
        }
        QString publicError;
        SyncWorkspaceContent(client,stateDirectory+"/public-content",&publicError,true);
        if(application.property("desktopHandoffRequested").toBool())break;
        {
            AccountLoginDialog login(&client);
            login.setProperty("desktopActivationRoot",true);
            QTimer::singleShot(0,&login,[&login]{DesktopActivation::Present(&login);});
            if (login.exec()!=QDialog::Accepted) {
                if (client.MustReopen()) continue;
                break;
            }
        }
        if (!client.HasSession() || client.MustReopen()) continue;
        if (!client.BeginLocalWork()) { result=30; break; }
        QString contentError;
        SyncWorkspaceContent(client,stateDirectory+"/content",&contentError);
        if(application.property("desktopHandoffRequested").toBool())break;
        if(client.MustReopen())continue;
        // Nothing in the business workspace exists before verified login.
        // Stack destruction waits for the old worker before another login starts.
        {
            PayslipAccountService payslipService(&client,origin,stateDirectory+"/payroll-mail");
            MainWindow window(nullptr,&authorization);
            window.SetAccountClient(&client,&payslipService);
            UpdateClient updateClient(&window);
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
            authorization.Deny(); window.hide();
        }
        if (!client.MustReopen()) break;
    }
    application.setQuitOnLastWindowClosed(oldQuit);
    return result;
}
