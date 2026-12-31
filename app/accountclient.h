#ifndef ACCOUNTCLIENT_H
#define ACCOUNTCLIENT_H
#include "accountstore.h"
#include "workauthorization.h"
#include <QJsonArray>
#include <QLockFile>
#include <QObject>
#include <QTimer>
#include <QUrl>
#include <QSet>

class AccountTransport;
struct AccountReply;
class PayslipMailTransport;
struct PayslipWireRequest;
class AccountClient : public QObject
{
    Q_OBJECT
public:
    AccountClient(const QUrl& origin, const QString& directory, bool allowLoopback,
                  WorkAuthorization* authorization, QObject* parent = nullptr);
    ~AccountClient();
    bool Start();
    void SetWindowSlot(int slot) { m_windowSlot = slot; }
    bool BeginLocalWork();
    bool HasLocalWork() const { return m_localWork; }
    bool Busy() const { return m_transport != nullptr; }
    bool NeedsVerification() const { return m_verificationPending; }
    bool CanRetryNow() const { return m_clock.elapsed() >= m_retryDeadline; }
    bool HasSession() const { return !m_access.isEmpty(); }
    bool HasSupport() const { return !m_support.isEmpty() && m_clock.elapsed() < m_supportDeadline; }
    bool RememberPassword() const { return m_state.value("remember_password").toBool(true); }
    QString RememberedPhone() const { return m_state.value("remembered_phone").toString(); }
    bool MustReopen() const { return m_loggedOut; }
    QString Message() const { return m_message; }
    QString Username() const { return m_info.value("username").toString(); }
    QJsonObject Info() const { return m_info; }
    QString ContentScope() const { return m_origin.toString()+"|"+m_info.value("account_id").toString(); }
    QString ContentPermissions() const {
        QStringList modules;for(const auto value:m_info.value("entitlement").toObject().value("modules").toArray()) modules<<value.toString();
        modules.sort();
        return modules.join(",");
    }
    QString DeviceId() const { return m_state.value("device_id").toString(); }
    void Login(const QString& username, const QString& password, const QString& deviceName);
    void Register(const QString& phone, const QString& password);
    enum class ResetMethod { Device, CustomerService };
    enum class ResetResult { Reset, OfferReview, Pending, Unconfirmed };
    void RequestPasswordReset(const QString& phone, const QString& password, ResetMethod method);
    void Check();
    void RetryVerification();
    void Logout();
    void SetRememberPassword(bool remember);
    void SubmitFeedback(const QString& submissionId, const QString& content);
    AccountTransport* ContentRequest(const QString& path, QObject* parent);
    PayslipMailTransport* PayrollRequest(PayslipWireRequest request, QObject* parent);
    quint64 PayrollGeneration() const { return m_payrollGeneration; }
    bool PayrollContextCurrent(quint64 generation) const;
    static QString StateDirectory(const QUrl& origin);
signals:
    void Changed();
    void Registered(const QString& phone);
    void PasswordResetFinished(ResetResult result);
    void FeedbackFinished(bool success, const QString& message);
private:
    void Send(const QString& action, const QString& path, const QJsonObject& data = QJsonObject(), bool get = false);
    void Finished(const QString& action);
    void Fail(const QString& code, bool clearSession = false, const QString& detail = QString());
    bool Save();
    void Refresh();
    void StartVerification();
    void RecordRequest(const QString& action, const AccountReply& reply);
    void ApplyRetryAfter(int seconds);
    void InvalidatePayrollContext();
    quint64 m_payrollGeneration = 1;
    QSet<PayslipMailTransport*> m_payrollRequests;
    QUrl m_origin;
    const bool m_allowLoopback;
    int m_windowSlot = 0;
    AccountStore m_store;
    QLockFile m_lock;
    WorkAuthorization* m_authorization;
    QJsonObject m_state, m_info;
    QByteArray m_access;
    QByteArray m_support;
    QElapsedTimer m_clock, m_requestClock;
    qint64 m_accessDeadline = 0, m_retryDeadline = 0;
    qint64 m_supportDeadline = 0;
    QString m_message;
    QString m_diagnosticPath;
    QString m_runUsername;
    QString m_registerPhone;
    QString m_resetPhone;
    QString m_expectedPhone;
    QString m_pendingPassword;
    AccountTransport* m_transport = nullptr;
    QTimer m_timer;
    bool m_verificationPending = false;
    bool m_started = false, m_loggedOut = false;
    bool m_localWork = false;
};
#endif
