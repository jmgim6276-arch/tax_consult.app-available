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

class NativePresentationWriter
{
public:
    // The HTML is the renderer's own semantic output, never arbitrary external HTML.
    static bool Write(const QString& path, const QString& html,
                      const QMap<QString, PresentationChart>& charts, QString& error);
};

#endif
