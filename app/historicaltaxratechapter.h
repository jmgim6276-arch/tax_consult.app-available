#ifndef HISTORICALTAXRATECHAPTER_H
#define HISTORICALTAXRATECHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

struct HistoricalTaxRates
{
    bool visible=false, hasVat=false;
    double margin=0, vat=0, incomeTax=0, expense=0;
};

class HistoricalTaxRateChapter
{
public:
    // Text-only plan plus original GenSFLPng input calculations. Chart rendering
    // is separate. Reuses existing SWTJ_ZB findings; no score recalculation.
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                      ENUM_CWBB_QYSX enterprise,ENUM_CWBB_DQ region,
                      HistoricalTaxRates& rates,PresentationTemplatePlan& plan,QString& error);
};
#endif
