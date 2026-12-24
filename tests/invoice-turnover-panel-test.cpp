#include "invoiceturnoverpanel.h"
#include <QStackedWidget>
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
        QVERIFY(panel.LastMessage().contains(QStringLiteral("新文件名")));
    }
    void progressAndIdleDeadline_data() {
        QTest::addColumn<QString>("mode");
        for (const auto& mode : {"slow", "stalled", "wrongId", "duplicateResult", "missingResult", "workerError"})
            QTest::newRow(mode) << QString::fromLatin1(mode);
    }
    void progressAndIdleDeadline() {
        QFETCH(QString, mode);
        QTemporaryDir output; WorkAuthorization auth;
        auth.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceTurnoverPanel panel; Configure(panel, auth);
        const QString path = output.filePath("result.xlsx");
        QFile script(output.filePath("simulate.py"));
        QVERIFY(script.open(QIODevice::WriteOnly));
        script.write("mode='" + mode.toLatin1() + "'\n");
        script.write(R"PY(
import json, sys, time
r = json.load(sys.stdin)
def send(status, **extra):
    line = json.dumps(dict(status=status, requestId=r['requestId'], **extra))
    print(line, flush=True)
if mode == 'wrongId':
    r['requestId'] += '-stale'
if mode == 'slow':
    assert r.get('progress') is True
    for i in range(10):
        send('progress', stage='read', rows=50000 + i)
        time.sleep(0.22)
elif mode == 'stalled':
    for _ in range(12):
        send('progress', stage='read', rows=50000)
        time.sleep(0.22)
else:
    send('progress', stage='write', rows=1)
with open(r['output'], 'xb') as f:
    f.write(b'fixture')
if mode == 'workerError':
    send('error', message='Traceback: private.py (ValueError)')
    sys.exit(1)
if mode != 'missingResult':
    send('ok', rows=1)
if mode == 'duplicateResult':
    send('ok', rows=1)
)PY");
        script.close();
        QFile reader(output.filePath("report-center-batch.py"));
        QVERIFY(reader.open(QIODevice::WriteOnly)); reader.close();
        panel.SetRuntime(QString::fromLocal8Bit(qgetenv("INVOICE_TURNOVER_RUNTIME")), script.fileName());
        panel.SetTimeout(1500);
        panel.Start(path);
        if (mode == "slow") {
            auto* button = panel.findChild<QPushButton*>("invoiceTurnoverReport");
            QVERIFY(button);
            QTRY_VERIFY_WITH_TIMEOUT(button->text().contains(QStringLiteral("读取")), 1300);
            QVERIFY(button->text().contains("5000"));
        }
        QTRY_VERIFY_WITH_TIMEOUT(!panel.IsBusy(), 6000);
        QCOMPARE(panel.LastSucceeded(), mode == "slow");
        QCOMPARE(QFileInfo::exists(path), mode == "slow");
        if (mode == "stalled") QVERIFY(panel.LastMessage().contains(QStringLiteral("超时")));
        if (mode == "workerError") {
            QVERIFY(panel.LastMessage().contains(QStringLiteral("商品周转导出失败")));
            QVERIFY(!panel.LastMessage().contains("private"));
            QVERIFY(!panel.findChild<QPushButton*>("invoiceTurnoverReport")->toolTip().contains("ValueError"));
        }
    }
    void minimizeAndSwitchPages() {
        QTemporaryDir output; WorkAuthorization auth;
        auth.Grant({"purchase-sales-invoices"}, 60000);
        QStackedWidget window; InvoiceTurnoverPanel panel; QWidget other;
        window.addWidget(&panel); window.addWidget(&other);
        Configure(panel, auth);
        window.show();
        QTRY_VERIFY(panel.isVisible());
        const auto path = output.filePath("restored.xlsx");
        panel.Start(path);
        window.showMinimized();
        QTRY_VERIFY(window.isMinimized());
        QTRY_VERIFY_WITH_TIMEOUT(!panel.IsBusy() || panel.LastMessage().contains(QStringLiteral("等待保存")), 15000);
        QVERIFY2(panel.IsBusy(), qPrintable(panel.LastMessage()));
        QVERIFY(!QFileInfo::exists(path));
        window.showNormal();
        QTRY_VERIFY_WITH_TIMEOUT(!panel.IsBusy(), 5000);
        QVERIFY2(panel.LastSucceeded(), qPrintable(panel.LastMessage()));
        QVERIFY(QFileInfo(path).size() > 0);
        const auto switched = output.filePath("switched.xlsx");
        panel.Start(switched);
        window.setCurrentWidget(&other);
        QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!QFileInfo::exists(switched));
        window.setCurrentWidget(&panel);
        QVERIFY(panel.LastMessage().contains(QStringLiteral("离开页面")));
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
        if (mode == 0) QVERIFY(panel.LastMessage().contains(QStringLiteral("授权")));
        if (mode == 4) QVERIFY(panel.LastMessage().contains(QStringLiteral("超时")));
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
