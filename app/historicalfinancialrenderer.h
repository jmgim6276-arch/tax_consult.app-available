#ifndef HISTORICALFINANCIALRENDERER_H
#define HISTORICALFINANCIALRENDERER_H
#include "cwtjbase.h"
#include <QMap>

class HistoricalFinancialRenderer
{
public:
    static bool Build(const CWBB& report, const CWZT_RESULT& result,
                      ENUM_CWTJ_HY industry, ENUM_Report_Theme theme,
                      QString& html, QString& error);
    static bool WriteAssets(const QString& outputDirectory, QString& error);
    static bool ExpandTemplate(const QString& source,
                               const QMap<QString,QString>& fragments,
                               QString& html, QString& error);
};
#endif
