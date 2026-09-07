#ifndef NATIVEREPORTRENDERER_H
#define NATIVEREPORTRENDERER_H

#include "cwtjbase.h"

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
                                    ENUM_Report_Theme financialHtmlTheme = etheme_random);
};

#endif // NATIVEREPORTRENDERER_H
