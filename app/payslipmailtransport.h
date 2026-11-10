#pragma once
#include "accounttransport.h"
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QSharedPointer>
#include <functional>

struct PayslipWireRequest {
    enum Kind { Status, StartBatch, Upload, Commit, Query, QueryByKey, CancelBatch, Retry };
    Kind kind=Status;
    QString batchId,batchKey,cursor;
    int sourceRow=0;
    QJsonObject control,metadata;
    QByteArray attachment;
    qint64 maxAttachmentBytes=0;
    QString Path() const;
    QString Validate() const;
};

class AccountClient;
class PayslipWireThread;
struct PayslipWireState;

// A QObject controller, not the worker thread. Workers retain only shared state,
// never AccountClient or UI pointers, including during asynchronous cancellation.
class PayslipMailTransport : public QObject {
    Q_OBJECT
public:
    ~PayslipMailTransport() override;
    void Start();
    void Cancel();
    bool IsFinished() const;
    AccountReply Reply() const;
    quint64 Generation() const {return m_generation;}
    static int LiveStates();
    static qint64 AttachmentBytesInFlight();
signals:
    void Finished();
private:
    friend class AccountClient;
    PayslipMailTransport(const QUrl&,PayslipWireRequest,QByteArray,qint64,quint64,QObject*);
    QSharedPointer<PayslipWireState> m_state;
    QPointer<PayslipWireThread> m_thread;
    quint64 m_generation;
    std::function<bool()> m_contextCurrent;
    bool m_started=false,m_finished=false;
};
