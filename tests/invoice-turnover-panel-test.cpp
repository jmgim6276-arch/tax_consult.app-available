#include "invoiceturnoverpanel.h"
#include <QtTest>

class TurnoverTest : public QObject {
    Q_OBJECT
private slots:
    void publishAndNoOverwrite() {
        QTemporaryDir output; WorkAuthorization auth;
        auth.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceTurnoverPanel panel; Configure(panel, auth);
        const QString path = output.filePath("report.xlsx");
        panel.Start(path); QVERIFY(panel.IsBusy());
        QTRY_VERIFY_WITH_TIMEOUT(!panel.IsBusy(), 15000);
        QVERIFY2(panel.LastSucceeded(), qPrintable(panel.LastMessage()));
        QVERIFY(QFileInfo(path).size() > 0);
        QFile saved(path); QVERIFY(saved.open(QIODevice::ReadOnly)); const QByteArray before = saved.readAll(); saved.close();
        panel.Start(path); QTRY_VERIFY_WITH_TIMEOUT(!panel.IsBusy(), 15000);
        QVERIFY(!panel.LastSucceeded()); QVERIFY(saved.open(QIODevice::ReadOnly)); QCOMPARE(saved.readAll(), before);
    }
    void invalidation_data() {
        QTest::addColumn<int>("mode");
        for (int i = 0; i < 5; ++i) QTest::newRow(qPrintable(QString::number(i))) << i;
    }
    void invalidation() {
        QFETCH(int, mode);
        QTemporaryDir output; WorkAuthorization auth;
        auth.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceTurnoverPanel panel; Configure(panel, auth);
        if (mode == 4) panel.SetTimeout(1);
        const QString path = output.filePath("cancelled.xlsx");
        panel.Start(path); QVERIFY(panel.IsBusy());
        if (mode == 0) { auth.Deny(); auth.Grant({"purchase-sales-invoices"}, 60000); }
        if (mode == 1) panel.SetFiles({"", ""});
        if (mode == 2) panel.SetOptions({true, false, true, true, true, true});
        if (mode == 3) panel.Cancel("cancelled");
        QTRY_VERIFY_WITH_TIMEOUT(!panel.IsBusy(), 6000);
        QVERIFY(!panel.LastSucceeded()); QVERIFY(!QFileInfo::exists(path));
    }
private:
    void Configure(InvoiceTurnoverPanel& panel, WorkAuthorization& auth) {
        panel.SetAuthorization(&auth);
        panel.SetRuntime(QString::fromLocal8Bit(qgetenv("INVOICE_TURNOVER_RUNTIME")), QString::fromLocal8Bit(qgetenv("INVOICE_TURNOVER_SCRIPT")));
        const QDir data(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_FIXTURES")));
        panel.SetFiles({data.filePath("purchase.xlsx"), data.filePath("sales.xlsx")});
    }
};
QTEST_MAIN(TurnoverTest)
#include "invoice-turnover-panel-test.moc"
