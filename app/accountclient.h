#ifndef ACCOUNTCLIENT_H
#define ACCOUNTCLIENT_H
#include "accountstore.h"
#include "workauthorization.h"
#include <QJsonArray>
#include <QLockFile>
#include <QObject>
#include <QTimer>
#include <QUrl>

class AccountTransport;
class AccountClient : public QObject
{
    Q_OBJECT
public:
    AccountClient(const QUrl& origin, const QString& directory, bool allowLoopback,
                  WorkAuthorization* authorization, QObject* parent = nullptr);
    ~AccountClient();
    bool Start();
    bool Busy() const { return m_transport != nullptr; }
    bool HasSession() const { return !m_access.isEmpty(); }
    bool MustReopen() const { return m_loggedOut; }
    QString Message() const { return m_message; }
    QString Username() const { return m_info.value("username").toString(); }
    QJsonObject Info() const { return m_info; }
    QString DeviceId() const { return m_state.value("device_id").toString(); }
    void Login(const QString& username, const QString& password, const QString& deviceName);
    void Register(const QString& phone, const QString& password);
    void Activate(const QString& token, const QString& password, const QString& phone = QString());
    void Check();
    void Logout();
    void Release(const QString& deviceId);
    static QString StateDirectory(const QUrl& origin);
signals:
    void SessionEnding();
    void Changed();
    void Registered(const QString& phone);
private:
    void Send(const QString& action, const QString& path, const QJsonObject& data = QJsonObject(), bool get = false);
    void Finished(const QString& action);
    void Fail(const QString& code, bool clearSession = false);
    bool Save();
    void Refresh();
    QUrl m_origin;
    const bool m_allowLoopback;
    AccountStore m_store;
    QLockFile m_lock;
    WorkAuthorization* m_authorization;
    QJsonObject m_state, m_info;
    QByteArray m_access;
    QElapsedTimer m_clock, m_requestClock;
    qint64 m_accessDeadline = 0, m_retryDeadline = 0;
    QString m_message;
    QString m_runUsername;
    QString m_registerPhone;
    AccountTransport* m_transport = nullptr;
    QTimer m_timer;
    bool m_started = false, m_loggedOut = false;
};
#endif
