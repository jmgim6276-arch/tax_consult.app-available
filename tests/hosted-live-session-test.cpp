#include "hostedaccountclient.h"

#include <QCoreApplication>
#include <QDebug>

int main(int argc, char* argv[])
{
    QCoreApplication application(argc, argv);
    const QString phone = QString::fromUtf8(qgetenv("SYY_HOSTED_TEST_PHONE"));
    const QString password = QString::fromUtf8(qgetenv("SYY_HOSTED_TEST_PASSWORD"));
    if (phone.isEmpty() || password.isEmpty()) return 2;

    HostedAccountClient first;
    HostedAccountClient second;
    QString status, error;
    if (!first.Login(phone, password, &status, &error) || status != "active"
        || !first.CheckAccess(&status, &error)) {
        qCritical() << "First login or approval check failed:" << error;
        return 3;
    }
    if (!second.Login(phone, password, &status, &error) || status != "active") {
        qCritical() << "Second login failed:" << error;
        first.Logout();
        return 4;
    }
    if (first.CheckAccess(&status, &error)) {
        qCritical() << "Earlier login was not revoked";
        second.Logout();
        return 5;
    }
    if (!second.CheckAccess(&status, &error)) {
        qCritical() << "New login was not active:" << error;
        second.Logout();
        return 6;
    }
    second.Logout();
    if (second.CheckAccess(&status, &error)) {
        qCritical() << "Logout did not revoke the session";
        return 7;
    }
    qInfo() << "PASS: live login, second-device takeover, and logout";
    return 0;
}
