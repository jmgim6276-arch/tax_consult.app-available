#include "historicaltaxrenderer.h"
#include "historicaltaxsource.h"
#include "historicalhtmlrenderer.h"
#include <QMutex>
#include <QMutexLocker>
bool HistoricalTaxRenderer::Build(const CWBB& report, const SWFX_RESULT& result,
                                 ENUM_CWTJ_HY industry, ENUM_Report_Theme theme,
                                 ENUM_CWBB_QYLX taxpayerType, ENUM_CWBB_QYSX enterpriseSize, ENUM_CWBB_DQ region,
                                 QString& html, QString& error)
{
    if (theme<etheme_lively || theme>etheme_random)
    { error=QStringLiteral("税务 HTML 主题无效，请重新选择"); return false; }
    CWBB copy=report;
    SWFX_RESULT findings=result;
    QString chartSpecification, htmlTemplate;
    // The archived tax source stores its findings and shuffled sections statically.
    static QMutex sourceMutex;
    {
        QMutexLocker lock(&sourceMutex);
        if (!HistoricalTaxSource::GenerateReport(copy,findings,false,chartSpecification,htmlTemplate,error,
                                                industry,theme,taxpayerType,enterpriseSize,region)) return false;
    }
    return HistoricalHtmlRenderer::Build(chartSpecification,htmlTemplate,theme,html,error);
}
