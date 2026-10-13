#ifndef HISTORICALPRESENTATIONNARRATIVE_H
#define HISTORICALPRESENTATIONNARRATIVE_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

class HistoricalPresentationNarrative
{
public:
    // Original financial overview text for template slides 1, 7 and 18.
    // Keeps source random wording; does not calculate a new risk or score.
    static void FinancialOverviews(CWBB& report, PresentationTemplatePlan& plan);
};
#endif
