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
};
QTEST_MAIN(PdfPanelTest)
#include "invoice-processing-pdf-panel-test.moc"
