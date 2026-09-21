#ifndef HISTORICALTAXASSETSCHART_H
#define HISTORICALTAXASSETSCHART_H
#include "historicaltaxassetschapter.h"
#include "historicalpresentationcharts.h"

struct HistoricalTaxAssetsChartData
{
    bool visible=false;
    PresentationCartesianChart chart;
    double labelOffsetX=0;
};
class HistoricalTaxAssetsChart
{
public:
    enum Kind { Automatic, Bars, Lines };
    // Build one group (at most five active assets), or split the full snapshot.
    // BuildPages chooses the palette and automatic chart kind once per report.
    static bool Build(const HistoricalTaxAssetsData& subjects,bool yuan,ENUM_Report_Theme theme,
                      Kind kind,const QStringList& colors,HistoricalTaxAssetsChartData& output,QString& error);
    static bool BuildPages(const HistoricalTaxAssetsData& subjects,bool yuan,ENUM_Report_Theme theme,
                           Kind kind,const QStringList& colors,QVector<HistoricalTaxAssetsChartData>& output,QString& error);
    // Optional bounds describe the glyphs actually painted, in series order.
    static bool Render(const HistoricalTaxAssetsChartData& data,QByteArray& png,QString& error,
                       PresentationChartLayout* layout=nullptr,QVector<QRectF>* labelBounds=nullptr,
                       QVector<QRectF>* categoryBounds=nullptr);
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                              ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,Kind kind,const QStringList& colors,
                              PresentationTemplatePlan& plan,QString& error);
};
#endif
