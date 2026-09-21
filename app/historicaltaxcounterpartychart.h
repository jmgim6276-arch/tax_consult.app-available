#ifndef HISTORICALTAXCOUNTERPARTYCHART_H
#define HISTORICALTAXCOUNTERPARTYCHART_H
#include "historicaltaxcounterpartychapter.h"
#include "historicalpresentationcharts.h"

struct HistoricalTaxCounterpartyChartData
{
    bool visible=false, horizontal=false;
    PresentationCartesianChart chart;
    QColor lineColor;
    double labelOffset=0;
};

class HistoricalTaxCounterpartyChart
{
public:
    enum Kind { Automatic, Bars, Lines };
    // Explicit kind/color make original-reference comparisons reproducible.
    // Automatic retains the original process-local alternating selection.
    static bool Build(const HistoricalTaxCounterpartyData& subjects,bool yuan,ENUM_Report_Theme theme,
                      Kind kind,const QColor& lineColor,HistoricalTaxCounterpartyChartData& output,QString& error);
    static bool Render(const HistoricalTaxCounterpartyChartData& chart,QByteArray& png,QString& error,
                       PresentationChartLayout* layout=nullptr);
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                              ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,Kind kind,const QColor& lineColor,
                              PresentationTemplatePlan& plan,QString& error);
};
#endif
