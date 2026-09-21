#ifndef HISTORICALPRESENTATIONCHARTS_H
#define HISTORICALPRESENTATIONCHARTS_H

#include "cwtjbase.h"
#include "nativepresentationtemplate.h"
#include <QByteArray>
#include <QColor>
#include <QSize>
#include <QRectF>
#include <QVector>

enum class HistoricalOverviewChart { Assets, Liabilities, Profit };

struct PresentationChartSeries
{
    QString name;
    QVector<double> values;
    QVector<QColor> colors;
    QStringList labels;
};

struct PresentationCartesianChart
{
    bool lines = false;
    bool dark = false;
    QSize size;
    QString title;
    QString yAxisTitle; // empty preserves historical financial amount axis
    double titlePointSize=12, categoryPointSize=10, labelPointSize=10;
    double axisPointSize=0, plotTop=0; // zero uses the existing overview layout
    QStringList categories;
    QVector<PresentationChartSeries> series;
    double labelOffsetPoints = 0;
    QVector<double> labelOffsetsData;
};

// Geometry actually used by the painter, available for independent acceptance.
struct PresentationChartLayout
{
    QRectF plot;
    double yMinimum = 0, yMaximum = 0;
    QVector<double> ticks;
    QStringList tickLabels;
};

class HistoricalPresentationCharts
{
public:
    // Empty palette uses the original random selector. Explicit palettes allow
    // an oracle to compare the same random choices without changing production.
    static bool BuildOverview(CWBB& report, HistoricalOverviewChart kind, ENUM_Report_Theme theme,
                              const QStringList& palette, PresentationCartesianChart& chart, QString& error);
    // Qt-only transparent PNG. No Python, Office, browser or external process.
    static bool Render(const PresentationCartesianChart& chart, QByteArray& png, QString& error,
                       PresentationChartLayout* layout = nullptr);
    // Original slide index and centimetre rounding; append only after PNG validation.
    static bool AppendOverviewImage(HistoricalOverviewChart kind, const QByteArray& png,
                                    PresentationTemplatePlan& plan, QString& error);
};

#endif
