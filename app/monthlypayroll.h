#pragma once
#include <QList>
#include <QString>

// Money is integer fen. A request belongs to one resident, employer and tax year.
namespace MonthlyPayroll {
struct Totals {
    qint64 gross=0, exempt=0, social=0, special=0, other=0, relief=0, paid=0;
};
struct Month {
    int month=1;
    bool netToGross=false;
    qint64 amount=0, exempt=0, social=0, special=0, other=0, relief=0;
};
struct Request {
    int year=2026, entryMonth=1;
    // 0 ordinary employment months; 1 eligible first income; 2 eligible annual 60000.
    int deductionMode=0;
    Totals prior;
    QList<Month> months;
};
struct Row {
    int month=0;
    qint64 gross=0, net=0, tax=0, taxable=0, basic=0, cumulativePaid=0;
};
struct Result {
    bool ok=false;
    QString error;
    QList<Row> rows;
    Totals totals;
};
Result Calculate(const Request& request);
}
