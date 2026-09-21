#ifndef HISTORICALTAXASSETSCHAPTER_H
#define HISTORICALTAXASSETSCHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"
struct HistoricalTaxAssetsData
{
    bool visible=false;
    bool wideOverview=false;
    QStringList names;
    QStringList periods; // original short names, without table-specific units
    QVector<double> opening,ending;
    QVector<QStringList> table,details;
};
class HistoricalTaxAssetsChapter
{
public:
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,ENUM_CWBB_QYSX enterprise,
                          HistoricalTaxAssetsData& output,PresentationTemplatePlan& plan,QString& error);
};
#endif
