#ifndef HISTORICALTAXPAYABLECHAPTER_H
#define HISTORICALTAXPAYABLECHAPTER_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

class HistoricalTaxPayableChapter
{
public:
    // Original pages 75-87: amount cards, explanations and risk conclusions.
    // Chart insertion remains separate. Failed validation leaves plan intact.
    static bool BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                          ENUM_CWBB_QYSX enterprise,PresentationTemplatePlan& plan,QString& error);
};
#endif
