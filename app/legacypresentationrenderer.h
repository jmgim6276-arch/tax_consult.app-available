#ifndef LEGACYPRESENTATIONRENDERER_H
#define LEGACYPRESENTATIONRENDERER_H
#include "cwtjbase.h"

struct LegacyPresentationOptions
{
    QString pythonPath;
    QString templateDirectory;
    ENUM_Report_Theme financialTheme = etheme_ppt_commercial;
    ENUM_Report_Theme taxTheme = etheme_ppt_commercial;
    int timeoutMs = 120000;
};

class LegacyPresentationRenderer
{
public:
    // An adjacent legacy-ppt.ini explicitly enables local runtime reuse.
    static bool ReadConfiguration(LegacyPresentationOptions& options, bool& enabled, QString& error,
                                  const QString& financialTheme = QString(), const QString& taxTheme = QString());
    static bool Render(const CWBB& report, const CWZT_RESULT& financial, const SWFX_RESULT& tax,
                       ENUM_CWTJ_HY industry, ENUM_CWBB_QYLX taxpayerType,
                       ENUM_CWBB_QYSX enterpriseSize, ENUM_CWBB_DQ region,
                       const LegacyPresentationOptions& options,
                       const QString& financialPath, const QString& taxPath, QString& error);
};
#endif
