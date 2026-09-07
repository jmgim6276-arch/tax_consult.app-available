#ifndef HISTORICALCHARTCOMPILER_H
#define HISTORICALCHARTCOMPILER_H

#include <QList>
#include <QMap>
#include <QString>
#include <QVariantMap>

struct HistoricalChart
{
    QString id;
    QString theme;
    QString width;
    QString height;
    QVariantMap option;
};

// Reads only the literal/constructor notation emitted by the archived report
// generator. It cannot import modules, execute statements, or access the system.
class HistoricalChartCompiler
{
public:
    static bool Compile(const QString& specification, const QByteArray& schema,
                        QList<HistoricalChart>& charts,
                        QMap<QString, QString>& fragments, QString& error);
    static QString JavascriptValue(const QVariant& value);
};

#endif
