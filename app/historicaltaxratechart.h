#ifndef HISTORICALTAXRATECHART_H
#define HISTORICALTAXRATECHART_H
#include "historicaltaxratechapter.h"
#include "historicalpresentationcharts.h"

class HistoricalTaxRateChart
{
public:
    // Explicit palette is for controlled comparisons; empty preserves original randomness.
    static bool Build(const HistoricalTaxRates& rates,ENUM_CWTJ_HY industry,ENUM_Report_Theme theme,
                      const QStringList& palette,PresentationCartesianChart& chart,QString& error);
    static bool Append(const HistoricalTaxRates& rates,const QByteArray& png,
                       PresentationTemplatePlan& plan,QString& error);
    // Complete candidate chapter: text, comparison chart and risk conclusion.
    // Adds nothing to the caller's plan unless every generation step succeeds.
    static bool AppendChapter(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
                              ENUM_CWBB_QYSX enterprise,ENUM_CWBB_DQ region,ENUM_Report_Theme theme,
                              const QStringList& palette,PresentationTemplatePlan& plan,QString& error);
};
#endif
