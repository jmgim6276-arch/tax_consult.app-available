#pragma once
#include <QList>
#include <QString>

// One employee, one employer and one period. All money is integer fen.
namespace MonthlyEmployeePayroll {
enum BasicMode { PriorPeriodBasic, CurrentPeriodBasic };
struct Input {
    QString name;
    qint64 priorGross=0, basic=0, priorSocial=0, priorSpecial=0, priorPaid=0;
    qint64 social=0, fund=0, special=0, amount=0;
    bool netToGross=false;
};
struct Row {
    Input input;
    qint64 gross=0, net=0, tax=0, taxable=0, cumulativeBasic=0;
};
struct Result {
    bool ok=false;
    QString error;
    QList<Row> rows;
    qint64 gross=0, net=0, tax=0;
};
bool ParseMoney(const QString& text,qint64& value);
QString Money(qint64 value);
Result Calculate(const QList<Input>& inputs,BasicMode mode);
}
