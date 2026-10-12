#pragma once
#include "monthlyemployeepayroll.h"
#include <QByteArray>
#include <QStringList>
class FinancialWorkbook;
namespace MonthlyEmployeeIo {
QStringList Headers();
bool ReadWorkbook(const FinancialWorkbook& workbook,QList<MonthlyEmployeePayroll::Input>& inputs,QString& error);
bool Read(const QString& path,QList<MonthlyEmployeePayroll::Input>& inputs,QString& error);
QByteArray Workbook(const QList<MonthlyEmployeePayroll::Input>& inputs,
                    const MonthlyEmployeePayroll::Result* result,MonthlyEmployeePayroll::BasicMode mode,
                    QString* error=nullptr);
QString Html(const MonthlyEmployeePayroll::Result& result,MonthlyEmployeePayroll::BasicMode mode);
}
