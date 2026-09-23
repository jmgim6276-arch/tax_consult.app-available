#ifndef HOSTEDACCOUNTCLIENT_H
#define HOSTEDACCOUNTCLIENT_H

#include <QJsonObject>
#include <QUrl>
#include <QString>

class HostedAccountClient
{
public:
    HostedAccountClient();

    bool IsConfigured() const;
    QString ConfigurationError() const;
    bool Register(const QString& phone, const QString& password, QString* error) const;
    bool Login(const QString& phone, const QString& password,
               QString* status, QString* error);
    bool CheckAccess(QString* status, QString* error) const;
    void Logout() const;

private:
    bool Request(const QByteArray& method, const QString& path,
                 const QJsonObject& input, bool authenticated,
                 QJsonObject* output, QString* error) const;
    QString StateMessage(const QString& status) const;

    QUrl m_baseUrl;
    QString m_configurationError;
    QString m_token;
};

#endif // HOSTEDACCOUNTCLIENT_H
