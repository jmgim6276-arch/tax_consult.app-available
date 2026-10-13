#ifndef NATIVEREPORTRENDERER_H
#define NATIVEREPORTRENDERER_H

#include "cwtjbase.h"
#include "analysisparameters.h"

#include <QString>

class NativeReportRenderer
{
public:
    static bool RenderReportPackage(const CWBB& report,
                                    const CWZT_RESULT& financialResult,
                                    const SWFX_RESULT& result,
                                    const QString& contextSummary,
                                    QString& outputDirectory,
                                    QString& errorMessage,
                                    const QString& outputRoot = QString(),
                                    ENUM_CWTJ_HY industry = ehy_QT,
                                    ENUM_Report_Theme financialHtmlTheme = etheme_random,
                                    ENUM_Report_Theme taxHtmlTheme = etheme_random,
                                    ENUM_CWBB_QYLX taxpayerType = eqylx_xgm,
                                    ENUM_CWBB_QYSX enterpriseSize = eqysx_xwqy,
                                    ENUM_CWBB_DQ region = edq_sq,
                                    const QString& financialPptTheme = QString(),
                                    const QString& taxPptTheme = QString(),
                                    const ReportOutputSelection& selection = ReportOutputSelection());
};

#endif // NATIVEREPORTRENDERER_H
