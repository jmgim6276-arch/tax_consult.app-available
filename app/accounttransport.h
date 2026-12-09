#ifndef ACCOUNTTRANSPORT_H
#define ACCOUNTTRANSPORT_H

#include <QByteArray>
#include <QThread>
#include <QUrl>
#include <QVector>

struct AccountReply {
    int status = 0;
    int retryAfter = 0;
    QByteArray body;
    QString error;
    QString requestId, stage;
    quint32 systemError = 0;
    qint64 elapsedMs = -1;
};

class AccountTransport : public QThread
{
public:
    AccountTransport(const QUrl& origin, const QString& path, const QByteArray& body,
                     const QByteArray& access, bool get, QObject* parent = nullptr, int maxBytes = 65536);
    AccountReply reply;
    QVector<AccountReply> retryDiagnostics;
    static bool ValidOrigin(const QUrl& origin, bool allowLoopback);
protected:
    void run() override;
private:
    QUrl m_origin;
    QString m_path;
    QByteArray m_body, m_access;
    bool m_get;
    int m_maxBytes;
};
#endif
