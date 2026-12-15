#ifndef WORDINVOICEAPPENDIX_H
#define WORDINVOICEAPPENDIX_H

#include <QJsonArray>
#include <QJsonObject>

// The original invoice projection uses eleven columns, plus one header row.
// This budget applies only to presentation, never to analysis or totals.
namespace WordInvoiceAppendix {
inline qint64 Cells(const QJsonObject& inspection)
{
    const auto roles = inspection.value("roles").toArray();
    if (roles.size() != 1 || roles.first().toString() != "invoice")
        return 0; // Never drop a mixed financial workbook.
    qint64 cells = 0;
    const auto tables = inspection.value("invoice").toObject().value("tables").toArray();
    for (const auto& table : tables) {
        const auto count = table.toObject().value("rowCount").toInt();
        if (count > 0) cells += (qint64(count) + 1) * 11;
    }
    return cells;
}

// Reserve room for the report body and the other attachments. The Word
// writer's hard 100,000 cell limit covers the entire document.
inline qint64 PresentationCost(const QJsonObject& inspection)
{
    if (!inspection.contains("invoice")) return 0;
    if (inspection.value("largeInvoice").toBool()) return 1000000;
    qint64 cost=0;
    const auto tables=inspection.value("invoice").toObject().value("tables").toArray();
    for (const auto& table : tables)
        cost+=(qint64(table.toObject().value("rowCount").toInt())+1)*11;
    qint64 rough=0;
    for (const auto& sheet : inspection.value("sheets").toArray()) {
        const auto obj=sheet.toObject();
        const qint64 n=qMax(0,obj.value("rows").toInt());
        const qint64 width=qMax(0,obj.value("columns").toInt());
        if (n>200000 || width>512 || n*width>450000) return 1000000;
        rough+=(n+1)*(obj.value("roles").toArray().contains("invoice")?11:width+1);
    }
    return qMax(cost,rough);
}

class Budget {
    qint64 remaining;
public:
    explicit Budget(qint64 limit=100000):remaining(limit) {}
    bool include(qint64 cells) {
        if (cells > remaining) return false;
        remaining -= cells;
        return true;
    }
};
}
#endif
