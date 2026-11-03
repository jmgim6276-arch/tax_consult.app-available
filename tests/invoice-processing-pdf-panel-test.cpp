#include "invoiceprocessingpdfpanel.h"
#include <QtTest>
#include <QPdfWriter>
#include <QPainter>

class PdfPanelTest : public QObject {
    Q_OBJECT
private slots:
    void buildAuthorizationBoundary() {
        WorkAuthorization denied;
        QCOMPARE(InvoicePdfAuthorization(&denied), &denied);
        QVERIFY(!InvoicePdfAuthorization(&denied)->Allows("purchase-sales-invoices"));
#ifdef CAISHUI_ACCOUNT_CLIENT
        QVERIFY(InvoicePdfAuthorization(nullptr) == nullptr);
#else
        QVERIFY(InvoicePdfAuthorization(nullptr)->Allows("purchase-sales-invoices"));
#endif
    }
    void rejectsMissingAuthorizationAndWorker() {
        InvoiceProcessingPdfPanel panel;
        panel.SetFiles({"missing.pdf"});
        QVERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("未授权")));
        WorkAuthorization authorization(false); panel.SetAuthorization(&authorization);
        panel.SetWorkerPath("missing-worker.exe"); panel.SetFiles({"missing.pdf"});
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("组件缺失")));
    }
    void realWorkerLifecycle() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString source = directory.filePath("source.pdf");
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Invoice 12345.67"); }
        WorkAuthorization authorization;
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->item(0, 3)->text(), QString("1"));
        const QString output = directory.filePath("merged.pdf");
        panel.StartMerge(output); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo(output).size() > 0);
        QFile saved(output); QVERIFY(saved.open(QIODevice::ReadOnly)); const QByteArray original = saved.readAll(); saved.close();
        panel.StartMerge(output); QVERIFY(!panel.IsBusy()); QVERIFY(saved.open(QIODevice::ReadOnly)); QCOMPARE(saved.readAll(), original); saved.close();
        const QString cancelled = directory.filePath("cancelled.pdf");
        panel.StartMerge(cancelled); panel.Cancel("cancel"); QTest::qWait(200); QVERIFY(!QFileInfo::exists(cancelled));
        const QString revoked = directory.filePath("revoked.pdf");
        panel.StartMerge(revoked); authorization.Deny(); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!QFileInfo::exists(revoked));
        authorization.Grant({"purchase-sales-invoices"}, 0);
        panel.SetFiles({source}); QVERIFY(!panel.IsBusy());
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        panel.SetFiles({source}); authorization.Deny(); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("失效")));
        panel.SetFiles({source}); QVERIFY(!panel.IsBusy());
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        panel.StartMerge(directory.filePath("restored.pdf")); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(directory.filePath("restored.pdf")));
        panel.SetTimeout(1); panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("超时")));
        panel.SetFiles({}); QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->rowCount(), 0);
        panel.SetTimeout(60000); panel.SetFiles({source}); panel.SetFiles({});
        QTest::qWait(150); QCOMPARE(panel.findChild<QTableWidget*>("invoiceBatchFilesTable")->rowCount(), 0);
        panel.SetWorkerPath(source); panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("无法启动")));
    }
    void refusesChangedSourceAndAuthorizationRevision() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString source = directory.filePath("source.pdf");
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Original invoice"); }
        WorkAuthorization authorization;
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        { QPdfWriter writer(source); QPainter painter(&writer); painter.drawText(100, 100, "Replaced invoice 9876"); }
        const QString changed = directory.filePath("changed.pdf");
        panel.StartMerge(changed); QTRY_VERIFY(!panel.IsBusy());
        QVERIFY(!QFileInfo::exists(changed));
        panel.SetFiles({source}); QTRY_VERIFY(!panel.IsBusy());
        const QString stale = directory.filePath("stale.pdf");
        panel.StartMerge(stale);
        authorization.Deny(); authorization.Grant({"purchase-sales-invoices"}, 60000);
        QTRY_VERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(stale));
        const QString recovered = directory.filePath("recovered.pdf");
        panel.StartMerge(recovered); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(recovered));
        const QString swapped = directory.filePath("swapped.pdf");
        WorkAuthorization replacement(false);
        panel.StartMerge(swapped); panel.SetAuthorization(&replacement);
        QTRY_VERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(swapped));
    }
    void queueRecoveryOrderingAndDuplicates() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString first = directory.filePath("first.pdf"), second = directory.filePath("second.pdf"), bad = directory.filePath("broken.pdf");
        { QPdfWriter writer(first); QPainter painter(&writer); painter.drawText(100, 100, "FIRST"); }
        { QPdfWriter writer(second); QPainter painter(&writer); painter.drawText(100, 100, "SECOND"); }
        { QFile file(bad); QVERIFY(file.open(QIODevice::WriteOnly)); file.write("broken"); }
        WorkAuthorization authorization(false);
        InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        auto* table = panel.findChild<QTableWidget*>("invoiceBatchFilesTable");
        panel.SetFiles({first, bad, second, first}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0, 3)->text(), QString("1")); QCOMPARE(table->item(2, 3)->text(), QString("1"));
        QVERIFY(table->item(3, 5)->text().contains(QStringLiteral("重复")));
        const QString validOnly = directory.filePath("valid-only.pdf"); panel.StartMerge(validOnly);
        QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(validOnly));
        QCOMPARE(table->rowCount(), 4); QVERIFY(table->item(1, 5)->text().contains(QStringLiteral("不参与")));
        table->selectRow(1); panel.findChild<QPushButton*>("invoiceBatchRemove")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->rowCount(), 3);
        table->selectRow(1); panel.findChild<QPushButton*>("invoiceBatchUp")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0, 2)->text(), QString("second.pdf"));
        panel.findChild<QPushButton*>("invoiceBatchDown")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0, 2)->text(), QString("first.pdf"));
        const QString allowed = directory.filePath("allowed.pdf");
        panel.StartMerge(allowed); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(QFileInfo::exists(allowed));
        QStringList excessive; for (int i = 0; i < 101; ++i) excessive.append(first);
        panel.SetFiles(excessive); QCOMPARE(table->rowCount(), 3); QVERIFY(!panel.IsBusy());
        panel.SetFiles({first, second}); table->selectRow(0); panel.findChild<QPushButton*>("invoiceBatchRemove")->click();
        QTRY_VERIFY(!panel.IsBusy()); QCOMPARE(table->rowCount(), 1); QCOMPARE(table->item(0, 2)->text(), QString("second.pdf"));
    }
    void participationSurvivesReorderAppendAndCancelsOldJob() {
        QTemporaryDir directory; QVERIFY(directory.isValid());
        const QString a = directory.filePath("a.pdf"), b = directory.filePath("b.pdf");
        { QPdfWriter writer(a); QPainter painter(&writer); painter.drawText(100,100,"A"); }
        { QPdfWriter writer(b); QPainter painter(&writer); painter.drawText(100,100,"B"); }
        WorkAuthorization authorization(false); InvoiceProcessingPdfPanel panel; panel.SetAuthorization(&authorization);
        panel.SetWorkerPath(QString::fromLocal8Bit(qgetenv("INVOICE_TEST_WORKER")));
        auto* table = panel.findChild<QTableWidget*>("invoiceBatchFilesTable");
        panel.SetFiles({a,a}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0,0)->checkState(), Qt::Checked); QCOMPARE(table->item(1,0)->checkState(), Qt::Checked);
        table->item(0,0)->setCheckState(Qt::Unchecked);
        table->selectRow(0); panel.findChild<QPushButton*>("invoiceBatchDown")->click(); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(0,0)->checkState(), Qt::Checked); QCOMPARE(table->item(1,0)->checkState(), Qt::Unchecked);
        panel.SetFiles({a,a,b}); QTRY_VERIFY(!panel.IsBusy());
        QCOMPARE(table->item(1,0)->checkState(), Qt::Unchecked); QCOMPARE(table->item(2,0)->checkState(), Qt::Checked);
        const QString stale = directory.filePath("stale-selection.pdf"); panel.StartMerge(stale);
        table->item(2,0)->setCheckState(Qt::Unchecked); QTRY_VERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(stale));
        table->item(0,0)->setCheckState(Qt::Unchecked);
        const QString empty = directory.filePath("empty-selection.pdf"); panel.StartMerge(empty);
        QVERIFY(!panel.IsBusy()); QVERIFY(!QFileInfo::exists(empty));
        QVERIFY(panel.findChild<QLabel*>("invoicePdfStatus")->text().contains(QStringLiteral("参与 0")));
    }
};
QTEST_MAIN(PdfPanelTest)
#include "invoice-processing-pdf-panel-test.moc"
