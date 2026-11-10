#pragma once
#include "payslipservice.h"
#include "payslipmailmanifest.h"
#include "payslipmailtransport.h"
#include <QLockFile>

class AccountClient;

// Private adapter. No SMTP credentials, source workbook or wage content is
// persisted. The origin is the same compiled endpoint used by AccountClient.
class PayslipAccountService : public QObject, public PayslipService {
public:
    PayslipAccountService(AccountClient*,const QUrl& origin,const QString& stateRoot=QString(),QObject* parent=nullptr);
    ~PayslipAccountService() override;
    void Request(const QString&,const QJsonObject&,const Reply&) override;
    bool Busy()const{return m_busy;}
private:
    struct Response {
        QJsonObject data;QString error;bool queryRequired=false,retryable=false;int status=0,retryAfter=0;
        bool Okay()const{return error.isEmpty()&&status>=200&&status<300;}
    };
    using Received=std::function<void(const Response&)>;
    using Snapshot=std::function<void(const QJsonObject&)>;
    QPointer<AccountClient> m_client;
    QUrl m_origin;
    QString m_root,m_directory,m_owner;
    QScopedPointer<QLockFile> m_lock;
    QPointer<PayslipMailTransport> m_transport;
    quint64 m_generation=0,m_serial=0;
    bool m_busy=false;
    int m_recoveries=0,m_pageRestarts=0;
    Reply m_reply;
    QJsonObject m_record,m_status,m_snapshot;
    PayslipMailLimits m_limits;
    PayslipMailManifest m_manifest;
    bool Context()const;
    bool OpenRecord(QString* error);
    bool SaveRecord();
    void Finish(const QJsonObject&,const QString& error=QString());
    void Fail(const QString&,bool queryRequired=false);
    void Invalidate();
    void Exchange(PayslipWireRequest,const Received&);
    void Backoff(const Response&,const std::function<void()>&);
    void Status(const std::function<void(bool)>&);
    void Submit(const QJsonObject&);
    void BindDraft(const QJsonObject&);
    void Start();
    void ContinueSubmit(const QJsonObject&);
    void Upload(int);
    void Commit(const QJsonObject&);
    void Query(const Snapshot&);
    void Page(const QString&,QJsonObject,QJsonArray,QSet<int>,QSet<QString>,const Snapshot&);
    bool ValidSnapshot(const QJsonObject&)const;
    QJsonObject Logical(const QJsonObject&)const;
    void Action(const QString&,const QJsonObject&);
    void Mutate(const QString&,const QJsonObject&);
    static QString Message(const QString&);
};
