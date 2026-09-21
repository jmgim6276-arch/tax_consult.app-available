#ifndef HISTORICALPRESENTATIONSECTIONS_H
#define HISTORICALPRESENTATIONSECTIONS_H

#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

// Original business sections shared by the financial and tax PPT templates.
// Adds operations to the caller's plan; does not calculate risks or write files.
class HistoricalPresentationSections
{
public:
    static void Cover(CWBB& report, bool tax, bool maskCompany, PresentationTemplatePlan& plan);
    static void IncomeStatement(CWBB& report, int slide, ENUM_Report_Theme theme, PresentationTemplatePlan& plan);
    static void BalanceSheet(CWBB& report, int slide, ENUM_Report_Theme theme, PresentationTemplatePlan& plan);
};

#endif
