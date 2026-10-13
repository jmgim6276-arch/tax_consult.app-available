#pragma once
#include "financialworkbook.h"
#include <QMap>
#include <QPoint>
// Coordinates use x=column, y=row, both zero based. Missing mappings stay absent.
class ClosureBalanceImport {
public:
    static QMap<QString,QPoint> Suggest(const FinancialWorksheet& sheet);
    static bool Amount(const FinancialWorksheet& sheet,const QPoint& cell,double unit,double& yuan,QString& error);
};
