#ifndef HISTORICALTAXOWNERSEQUITYCHART_H
#define HISTORICALTAXOWNERSEQUITYCHART_H
#include "historicaltaxownersequitychapter.h"
#include "historicalpresentationcharts.h"

struct HistoricalTaxOwnersEquityChartData
{
    bool visible=false;
    PresentationCartesianChart chart;
    double labelOffsetX=0;
};
class HistoricalTaxOwnersEquityChart
{
public:
    enum Kind { Automatic, Bars, Lines };
    static bool Build(const HistoricalTaxOwnersEquityData& subjects,bool yuan,ENUM_Report_Theme theme,
                      Kind kind,const QStringList& colors,HistoricalTaxOwnersEquityChartData& output,QString& error);
    static bool Render(const HistoricalTaxOwnersEquityChartData& data,QByteArray& png,QString& error,
                       PresentationChartLayout* layout=nullptr);
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                              ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,Kind kind,const QStringList& colors,
                              PresentationTemplatePlan& plan,QString& error);
};
#endif
