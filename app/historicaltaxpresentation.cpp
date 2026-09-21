#include "historicaltaxpresentation.h"
#include "historicalpresentationsections.h"
#include "historicaltaxratechart.h"
#include "historicaltaxcounterpartychart.h"
#include "historicaltaxincomecostchart.h"
#include "historicaltaxownersequitychart.h"
#include "historicaltaxassetschart.h"
#include "historicaltaxpayablechart.h"
#include "historicaltaxprofitchart.h"
#include "historicaltaxpresentationsections.h"
#include "historicaltaxpresentationcharts.h"
#include <QDir>
#include <QMutex>
#include <QMutexLocker>

namespace {
QString TemplateName(ENUM_Report_Theme theme)
{
    switch (theme) {
    case etheme_ppt_commercial: return QStringLiteral("sw_commercial.pptx");
    case etheme_ppt_dark: return QStringLiteral("sw_dark.pptx");
    case etheme_ppt_red: return QStringLiteral("sw_red.pptx");
    case etheme_ppt_green: return QStringLiteral("sw_green.pptx");
    case etheme_ppt_white: return QStringLiteral("sw_white.pptx");
    default: return QString();
    }
}
}

bool HistoricalTaxPresentation::Build(const CWBB& snapshot, const SWFX_RESULT& result,
                                     const HistoricalTaxPresentationParameters& p,
                                     PresentationTemplatePlan& output, QString& error)
{
    error.clear();
    if (TemplateName(p.theme).isEmpty())
    { error = QStringLiteral("原生税务报告候选仅支持五套固定模板"); return false; }
    // Keep process-local chart selection and rule wording in one report order.
    static QMutex mutex;
    QMutexLocker guard(&mutex);
    CWBB report = snapshot;
    PresentationTemplatePlan plan;
    // Validate the immutable score snapshot before invoking chapter rules.
    if (!HistoricalTaxPresentationSections::Summary(result, plan, error)) return false;
    HistoricalPresentationSections::Cover(report, true, p.maskCompany, plan);
    if (!HistoricalTaxRateChart::AppendChapter(report,p.industry,p.taxpayer,p.enterprise,p.region,p.theme,{},plan,error)
        || !HistoricalTaxCounterpartyChart::AppendChapter(report,p.industry,p.taxpayer,p.enterprise,p.theme,
                HistoricalTaxCounterpartyChart::Automatic,{},plan,error)
        || !HistoricalTaxIncomeCostChart::AppendChapter(report,p.industry,p.taxpayer,p.theme,{},plan,error)
        || !HistoricalTaxOwnersEquityChart::AppendChapter(report,p.industry,p.taxpayer,p.enterprise,p.theme,
                HistoricalTaxOwnersEquityChart::Automatic,{},plan,error)
        || !HistoricalTaxAssetsChart::AppendChapter(report,p.industry,p.taxpayer,p.enterprise,p.theme,
                HistoricalTaxAssetsChart::Automatic,{},plan,error)
        || !HistoricalTaxPayableChart::AppendChapter(report,p.industry,p.taxpayer,p.enterprise,p.theme,{},plan,error)
        || !HistoricalTaxProfitChart::AppendChapter(report,p.industry,p.taxpayer,p.enterprise,p.theme,
                HistoricalTaxProfitChart::Automatic,{},plan,error)) return false;
    TaxPresentationChartModel charts;
    QByteArray gauge, radar;
    if (!HistoricalTaxPresentationCharts::Build(result,p.theme,QString(),charts,error)
        || !HistoricalTaxPresentationCharts::Gauge(charts,gauge,error)
        || !HistoricalTaxPresentationCharts::AppendGauge(gauge,plan,error)
        || !HistoricalTaxPresentationCharts::Radar(charts,radar,error)
        || !HistoricalTaxPresentationCharts::AppendRadar(radar,result.lrsyzb.bHaveValue,plan,error)) return false;
    HistoricalPresentationSections::IncomeStatement(report,104,p.theme,plan);
    HistoricalPresentationSections::BalanceSheet(report,105,p.theme,plan);
    output = plan;
    return true;
}

bool HistoricalTaxPresentation::Write(const QString& templates, const QString& output,
                                     const CWBB& report, const SWFX_RESULT& result,
                                     const HistoricalTaxPresentationParameters& parameters, QString& error)
{
    PresentationTemplatePlan plan;
    if (!Build(report,result,parameters,plan,error)) return false;
    return NativePresentationTemplate::Write(QDir(templates).absoluteFilePath(TemplateName(parameters.theme)),output,plan,error);
}
