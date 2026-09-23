#include "hostedauthorizedadapter.h"

#include <QtTest>
#include <thread>

class HostedAccessGateTest : public QObject
{
    Q_OBJECT
private slots:
    void renewGrantsAllModules()
    {
        WorkAuthorization authorization;
        HostedAccessGate gate(&authorization);
        QVERIFY(gate.Renew());
        for (const QString& module : {"financial-statements", "purchase-sales-invoices",
                                      "smart-tax", "tax-library", "contract-library"})
            QVERIFY(authorization.Allows(module));
    }

    void revokedSessionStaysDeniedAcrossThreads()
    {
        for (int attempt = 0; attempt < 200; ++attempt) {
            WorkAuthorization authorization;
            HostedAccessGate gate(&authorization);
            QVERIFY(gate.Renew());
            std::thread heartbeat([&gate] {
                for (int i = 0; i < 100; ++i) gate.Renew();
            });
            gate.Revoke();
            heartbeat.join();
            QVERIFY(gate.Revoked());
            QVERIFY(!gate.Renew());
            QVERIFY(!authorization.Allows("smart-tax"));
            QVERIFY(!authorization.Allows("financial-statements"));
        }
    }
};

QTEST_GUILESS_MAIN(HostedAccessGateTest)
#include "hosted-access-gate-test.moc"
