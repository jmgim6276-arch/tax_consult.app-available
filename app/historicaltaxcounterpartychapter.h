#ifndef HISTORICALTAXCOUNTERPARTYCHAPTER_H
#define HISTORICALTAXCOUNTERPARTYCHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

struct HistoricalTaxCounterpartyData
{
    QStringList names;
    QVector<double> amounts; // original statement units, original subject order
    QString maximumName;
    int overviewSlide=-1; // absent when every relevant amount is zero
};

class HistoricalTaxCounterpartyChapter
{
public:
    // Original pages 14-31: overview, two detail tables and risk conclusions.
    // Uses the separately corrected maximum-card behavior from PR #39.
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                          ENUM_CWBB_QYSX enterprise,HistoricalTaxCounterpartyData& data,
                          PresentationTemplatePlan& plan,QString& error);
};
#endif
