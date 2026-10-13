#ifndef HISTORICALTAXPRESENTATION_H
#define HISTORICALTAXPRESENTATION_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"

struct HistoricalTaxPresentationParameters
{
    ENUM_CWTJ_HY industry = ehy_QT;
    ENUM_CWBB_QYLX taxpayer = eqylx_ybnsr;
    ENUM_CWBB_QYSX enterprise = eqysx_ybqy;
    ENUM_CWBB_DQ region = edq_sq;
    ENUM_Report_Theme theme = etheme_ppt_commercial;
    bool maskCompany = false;
};

// Whole-report candidate. Uses the supplied score snapshot and existing chapter
// rules; never calls the old Python generator or changes the caller's workbook.
class HistoricalTaxPresentation
{
public:
    static bool Build(const CWBB& report, const SWFX_RESULT& result,
                      const HistoricalTaxPresentationParameters& parameters,
                      PresentationTemplatePlan& output, QString& error);
    static bool Write(const QString& templateDirectory, const QString& outputPath,
                      const CWBB& report, const SWFX_RESULT& result,
                      const HistoricalTaxPresentationParameters& parameters, QString& error);
};
#endif
