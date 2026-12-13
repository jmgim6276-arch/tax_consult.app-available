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

class Budget {
    qint64 remaining = 100000;
public:
    bool include(qint64 cells) {
        if (cells > remaining) return false;
        remaining -= cells;
        return true;
    }
};
}
#endif
