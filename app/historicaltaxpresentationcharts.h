#ifndef HISTORICALTAXPRESENTATIONCHARTS_H
#define HISTORICALTAXPRESENTATIONCHARTS_H
#include "cwtjbase.h"
#include "nativepresentationtemplate.h"
#include <QByteArray>
#include <QColor>
#include <QVector>

struct TaxPresentationChartModel
{
    int score=0;
    double needleAngle=180;
    QColor needleColor;
    QStringList radarLabels;
    QVector<double> radarValues;
    QColor radarColor, textColor;
};

class HistoricalTaxPresentationCharts
{
public:
    static bool Build(const SWFX_RESULT& result,ENUM_Report_Theme theme,const QString& radarColor,
                      TaxPresentationChartModel& model,QString& error);
    static bool Gauge(const TaxPresentationChartModel& model,QByteArray& png,QString& error);
    static bool AppendGauge(const QByteArray& png,PresentationTemplatePlan& plan,QString& error);
    static bool Radar(const TaxPresentationChartModel& model,QByteArray& png,QString& error);
    static bool AppendRadar(const QByteArray& png,bool seven,PresentationTemplatePlan& plan,QString& error);
};
#endif
