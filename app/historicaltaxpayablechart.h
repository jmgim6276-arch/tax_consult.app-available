#ifndef HISTORICALTAXPAYABLECHART_H
#define HISTORICALTAXPAYABLECHART_H
#include "historicalpresentationcharts.h"

struct HistoricalTaxPayableChartData
{
    bool visible=false;
    PresentationCartesianChart payable, income;
};

class HistoricalTaxPayableChart
{
public:
    static bool Build(CWBB& report,ENUM_Report_Theme theme,const QStringList& palette,
                      HistoricalTaxPayableChartData& output,QString& error);
    static bool Render(const HistoricalTaxPayableChartData& chart,QByteArray& png,QString& error,
                       QVector<PresentationChartLayout>* layouts=nullptr);
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                              ENUM_CWBB_QYSX enterprise,ENUM_Report_Theme theme,const QStringList& palette,
                              PresentationTemplatePlan& plan,QString& error);
};
#endif
