#ifndef UPDATECLIENT_H
#define UPDATECLIENT_H

#include <QObject>
#include <QPointer>
#include <QString>
#include <QByteArray>
#include "manualupdates.h"

class QMainWindow;
class QMessageBox;
class QLabel;
class QPushButton;
class QProcess;
class ManualUpdateFetch;

// Issue #10: the UI asks the standalone updater to stage; activation only occurs
// at the next launcher start. Analysis and report workers never perform updates.
class UpdateClient : public QObject
{
    Q_OBJECT
public:
    enum class Lifetime { Application, AccountWorkspace };
    explicit UpdateClient(QMainWindow* window, Lifetime lifetime = Lifetime::Application);
    void ApplyOnNormalExit();
    ~UpdateClient();
    static QString ManagedRoot();
    static int HealthCheck(const QStringList& arguments);
private:
    void Check(bool background = false);
    bool m_backgroundCheck = false;
    void CheckBridge();
    QProcess* m_bridge=nullptr;
    void ReadProgress();
    void OfferRestart(const QString& digest);
    void Restart(const QString& digest);
    QString m_candidateDigest, m_failureReason;
    void CheckManual(bool automatic=false);
    void DownloadAutomaticRelease(const QUrl& feed,const QString& channel);
    QString m_root;
    QProcess* m_process;
    QLabel* m_label;
    QPushButton* m_button;
    QByteArray m_output;
    QString m_status;
    ManualUpdateFetch* m_fetch=nullptr;
    ManualUpdateFetch* m_download=nullptr;
    QString m_pendingRequest;
    QString m_readyRequest;
    bool m_sessionEnding = false;
    ManualUpdates::Release m_available;
    QMainWindow* m_window;
    QPointer<QMessageBox> m_restartChoice;
};

// Windows shared byte-range lock also used by the Rust launcher. A directly
// opened application holds it too, so no activation can race report generation.
class ApplicationUpdateLock
{
public:
    ApplicationUpdateLock();
    ~ApplicationUpdateLock();
    bool Acquire(const QString& root);
private:
    void* m_handle;
};
#endif
