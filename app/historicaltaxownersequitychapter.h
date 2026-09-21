#ifndef HISTORICALTAXOWNERSEQUITYCHAPTER_H
#define HISTORICALTAXOWNERSEQUITYCHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

struct HistoricalTaxOwnersEquityData
{
    bool visible=false;
    QStringList names;
    QVector<double> opening,ending; // six original subjects in statement units
    double openingTotal=0,endingTotal=0;
    QVector<QStringList> table; // original header, nonzero subjects, total
};

class HistoricalTaxOwnersEquityChapter
{
public:
    // Original pages 45-60; analysis remains owned by SWTJ_ZB.
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                          ENUM_CWBB_QYSX enterprise,HistoricalTaxOwnersEquityData& data,
                          PresentationTemplatePlan& plan,QString& error);
};
#endif
