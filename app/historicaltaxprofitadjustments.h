#ifndef HISTORICALTAXPROFITADJUSTMENTS_H
#define HISTORICALTAXPROFITADJUSTMENTS_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"
struct HistoricalTaxProfitAdjustmentsData
{
    bool visible=false, cumulative=false;
    QStringList names, periods;
    QVector<double> comparison, current;
    QVector<QStringList> table, details;
};
class HistoricalTaxProfitAdjustments
{
public:
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,ENUM_CWBB_QYSX enterprise,
                          HistoricalTaxProfitAdjustmentsData& output,PresentationTemplatePlan& plan,QString& error);
};
#endif
