#pragma once
#include "financialworkbook.h"
#include <QMap>
#include <QPoint>
// Coordinates use x=column, y=row, both zero based.
class ClosureBalanceImport {
public:
    static QMap<QString,QPoint> Suggest(const FinancialWorksheet& sheet);
    static bool Amount(const FinancialWorksheet& sheet,const QPoint& cell,double unit,double& yuan,QString& error);
    // Atomic result: all 18 balances in yuan, with absent accounts set to zero.
    static bool Extract(const FinancialWorkbook& workbook,QMap<QString,double>& values,QString& error);
};
