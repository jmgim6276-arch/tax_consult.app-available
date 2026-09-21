#ifndef HISTORICALTAXINCOMECOSTCHART_H
#define HISTORICALTAXINCOMECOSTCHART_H
#include "historicaltaxincomecostchapter.h"
#include "historicalpresentationcharts.h"
struct HistoricalTaxIncomeCostChartData
{
    bool visible=false;
    PresentationCartesianChart chart;
    double labelOffsetX=0;
};
class HistoricalTaxIncomeCostChart
{
public:
    static bool Build(const HistoricalTaxIncomeCostData& subjects,bool yuan,const QStringList& periods,
                      ENUM_Report_Theme theme,const QStringList& colors,QVector<HistoricalTaxIncomeCostChartData>& output,QString& error);
    // Optional glyph bounds use the uncropped chart's logical pixel coordinates.
    static bool Render(const HistoricalTaxIncomeCostChartData& data,QByteArray& png,QString& error,
                       PresentationChartLayout* layout=nullptr,QVector<QRectF>* labelBounds=nullptr);
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                              ENUM_Report_Theme theme,const QStringList& colors,PresentationTemplatePlan& plan,QString& error);
};
#endif
