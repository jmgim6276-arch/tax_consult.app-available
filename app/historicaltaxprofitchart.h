#ifndef HISTORICALTAXPROFITCHART_H
#define HISTORICALTAXPROFITCHART_H
#include "historicaltaxprofitadjustments.h"
#include "historicalpresentationcharts.h"
struct HistoricalTaxProfitChartData
{
    bool visible=false;
    PresentationCartesianChart chart;
    double labelOffsetX=0;
};
class HistoricalTaxProfitChart
{
public:
    enum Kind { Automatic, Bars, Lines };
    // Original selection: fewer than three subjects always use bars.
    static bool Build(const HistoricalTaxProfitAdjustmentsData& subjects,bool yuan,ENUM_Report_Theme theme,
                      Kind kind,const QStringList& colors,HistoricalTaxProfitChartData& output,QString& error);
    static bool Render(const HistoricalTaxProfitChartData& data,QByteArray& png,QString& error,
                       PresentationChartLayout* layout=nullptr,QVector<QRectF>* labelBounds=nullptr,QVector<QRectF>* categoryBounds=nullptr);
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,ENUM_CWBB_QYSX enterprise,
                              ENUM_Report_Theme theme,Kind kind,const QStringList& colors,PresentationTemplatePlan& plan,QString& error);
};
#endif
