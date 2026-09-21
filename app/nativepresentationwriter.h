#ifndef NATIVEPRESENTATIONWRITER_H
#define NATIVEPRESENTATIONWRITER_H

#include "analysisreportcomposer.h"
#include <QMap>

struct PresentationChart
{
    QString title;
    QString previousLabel;
    QString currentLabel;
    QVector<ReportComparisonRow> rows;
};

struct PresentationTemplatePlan;

class NativePresentationWriter
{
public:
    // Fixed original templates. The caller supplies the complete chapter plan.
    static QString TemplateFileName(bool tax, ENUM_Report_Theme theme);
    static bool Write(const QString& path, const QString& templateDirectory,
                      bool tax, ENUM_Report_Theme theme,
                      const PresentationTemplatePlan& plan, QString& error);
    // The HTML is the renderer's own semantic output, never arbitrary external HTML.
    static bool Write(const QString& path, const QString& html,
                      const QMap<QString, PresentationChart>& charts, QString& error);
};

#endif
