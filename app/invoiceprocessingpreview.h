#pragma once
#include "analysisreview.h"
#include "invoiceimportcontroller.h"

inline InvoicePreviewData InvoiceProcessingPreview(const InvoiceAnalysisResult& result)
{
    InvoicePreviewData preview;
    preview.invoiceWarning = result.invoiceWarning;
    preview.purchaseCount = result.purchaseRecords.size();
    preview.salesCount = result.salesRecords.size();
    for (int direction = 0; direction < 2; ++direction)
    {
        const bool purchase = direction == 0;
        const QVector<InvoiceRecord>& records = purchase ? result.purchaseRecords : result.salesRecords;
        QVector<QStringList>& rows = purchase ? preview.purchaseRows : preview.salesRows;
        const int limit = qMin(records.size(), 1000);
        rows.reserve(limit);
        for (int index = 0; index < limit; ++index)
        {
            const InvoiceRecord& record = records.at(index);
            rows.append(QStringList() << QString::number(index + 1)
                << (record.digitalNumber.isEmpty() ? record.invoiceNumber : record.digitalNumber)
                << (purchase ? record.sellerName : record.buyerName)
                << record.issueDate << record.productName
                << QString::number(record.amount, 'f', 2)
                << QString::number(record.taxRate, 'g', 8)
                << QString::number(record.taxAmount, 'f', 2)
                << QString::number(record.totalAmount, 'f', 2)
                << record.invoiceType << record.status << record.issuer);
        }
    }
    return preview;
}
