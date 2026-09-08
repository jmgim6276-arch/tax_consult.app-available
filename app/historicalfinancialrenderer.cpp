#include "historicalfinancialrenderer.h"
#include "historicalfinancialsource.h"
#include "historicalhtmlrenderer.h"
#include <QMutex>
#include <QMutexLocker>
bool HistoricalFinancialRenderer::Build(const CWBB& report, const CWZT_RESULT& result,
                                       ENUM_CWTJ_HY industry, ENUM_Report_Theme theme,
                                       QString& html, QString& error)
{
    if (theme<etheme_lively || theme>etheme_random)
    { error=QStringLiteral("财务 HTML 主题无效，请重新选择"); return false; }
    CWBB copy=report;
    CWZT_RESULT findings=result;
    // The archived source keeps its selected narrative in static fields.
    // Protect that source boundary without changing its random choices.
    static QMutex sourceMutex;
    QString chartSpecification, htmlTemplate;
    {
        QMutexLocker lock(&sourceMutex);
        if (!HistoricalFinancialSource::GenerateReport(copy,findings,false,
                chartSpecification,htmlTemplate,error,industry,theme)) return false;
    }
    return HistoricalHtmlRenderer::Build(chartSpecification,htmlTemplate,theme,html,error);
}
bool HistoricalFinancialRenderer::ExpandTemplate(const QString& source, const QMap<QString,QString>& fragments,
                                                QString& html, QString& error)
{ return HistoricalHtmlRenderer::ExpandTemplate(source,fragments,html,error); }
bool HistoricalFinancialRenderer::WriteAssets(const QString& outputDirectory, QString& error)
{ return HistoricalHtmlRenderer::WriteAssets(outputDirectory,error); }
