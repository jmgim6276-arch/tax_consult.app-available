#include "invoiceprocessingpanel.h"
#include <QTest>
#include <QScrollBar>

class InvoicePanelTest : public QObject
{
    Q_OBJECT
private slots:
    void referenceOrderAndCounterpartyLabels()
    {
        InvoiceProcessingAnalysisPanel panel;
        for (const QSize size : {QSize(1000, 600), QSize(1112, 632)})
        {
            panel.resize(size);
            panel.show();
            QApplication::processEvents();
            QCOMPARE(panel.tables[0]->horizontalHeaderItem(2)->text(), QStringLiteral("销方名称"));
            QCOMPARE(panel.tables[1]->horizontalHeaderItem(2)->text(), QStringLiteral("购方名称"));
            QVERIFY(panel.tables[1]->y() < panel.tables[0]->y());
            QVERIFY(panel.tables[0]->height() >= 180);
            QVERIFY(panel.tables[1]->height() >= 180);
        }
    }
    void independentClearAndLongFileNames()
    {
        InvoiceProcessingAnalysisPanel panel;
        int cleared = -1;
        panel.clearFile = [&](int direction) { cleared = direction; panel.SetFile(direction, QString()); };
        QVERIFY(!panel.clearButtons[0]->isEnabled());
        panel.SetFile(0, QStringLiteral("C:/anonymous/很长的合成进项文件名称不会被当作HTML标签.xlsx"));
        panel.SetFile(1, QStringLiteral("C:/anonymous/sales.xlsx"));
        QVERIFY(panel.clearButtons[0]->isEnabled());
        panel.clearButtons[0]->click();
        QCOMPARE(cleared, 0);
        QVERIFY(!panel.clearButtons[0]->isEnabled());
        QVERIFY(panel.clearButtons[1]->isEnabled());
        QCOMPARE(panel.fileNames[1]->text(), QStringLiteral("sales.xlsx"));
        panel.clearButtons[1]->click();
        QCOMPARE(cleared, 1);
        QVERIFY(!panel.clearButtons[1]->isEnabled());
    }
    void completeRowsExactNumbersAndTruncationNotice()
    {
        InvoiceProcessingAnalysisPanel panel;
        InvoicePreviewData preview;
        preview.purchaseCount = 1005;
        preview.salesCount = 1;
        for (int row = 0; row < 1000; ++row)
            preview.purchaseRows.append(QStringList() << QString::number(row + 1)
                << QStringLiteral("000001") << QStringLiteral("匿名供应商") << "2026-10-01"
                << QStringLiteral("商品") << "-12345.67" << "0.13" << "-1604.94" << "-13950.61");
        preview.salesRows.append(QStringList() << "1" << "000002" << QStringLiteral("匿名客户"));
        panel.SetPreview(preview);
        QCOMPARE(panel.tables[0]->rowCount(), 1000);
        QCOMPARE(panel.tables[0]->item(999, 5)->text(), QStringLiteral("-12345.67"));
        QCOMPARE(panel.tables[0]->item(0, 1)->text(), QStringLiteral("000001"));
        QCOMPARE(panel.tables[1]->item(0, 2)->text(), QStringLiteral("匿名客户"));
        QVERIFY(panel.counts[0]->text().contains(QStringLiteral("1005")));
        QVERIFY(panel.counts[0]->text().contains(QStringLiteral("仅预览前 1000 条")));
        panel.SetPreview(InvoicePreviewData());
        QCOMPARE(panel.tables[0]->rowCount(), 0);
        QCOMPARE(panel.tables[1]->rowCount(), 0);
    }
};
QTEST_MAIN(InvoicePanelTest)
#include "invoice-processing-panel-test.moc"
