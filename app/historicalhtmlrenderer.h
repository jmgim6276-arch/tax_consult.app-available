#ifndef HISTORICALHTMLRENDERER_H
#define HISTORICALHTMLRENDERER_H
#include "cwtjbase.h"
#include <QMap>
// Shared offline rendering boundary for the two archived HTML generators.
class HistoricalHtmlRenderer {
public:
    static bool Build(const QString& specification, const QString& htmlTemplate,
                      ENUM_Report_Theme theme, QString& html, QString& error);
    static bool ExpandTemplate(const QString& source, const QMap<QString,QString>& fragments,
                               QString& html, QString& error);
    static bool WriteAssets(const QString& outputDirectory, QString& error);
};
#endif
