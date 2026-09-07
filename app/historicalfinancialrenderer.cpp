#include "historicalfinancialrenderer.h"
#include "historicalfinancialsource.h"
#include "historicalchartcompiler.h"
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>
#include <QSet>

bool HistoricalFinancialRenderer::ExpandTemplate(const QString& source,
                                                const QMap<QString,QString>& fragments,
                                                QString& html, QString& error)
{
    html.clear();
    for (int i=0;i<source.size();++i)
    {
        QChar c=source[i];
        if (c=='\\' && i+1<source.size())
        {
            const QChar next=source[i+1];
            if (next=='n') { html+='\n'; ++i; continue; }
            if (next=='t') { html+='\t'; ++i; continue; }
            if (next=='r') { html+='\r'; ++i; continue; }
            if (next=='\\' || next=='\'' || next=='"') { html+=next; ++i; continue; }
        }
        if (c!='{' && c!='}') { html+=c; continue; }
        if (i+1<source.size() && source[i+1]==c) { html+=c; ++i; continue; }
        if (c=='}')
        { error=QStringLiteral("原版报告模板存在未配对的括号"); return false; }
        const int close=source.indexOf('}',i+1);
        const QString name=source.mid(i+1,close-i-1);
        if (close<0 || !fragments.contains(name))
        { error=QStringLiteral("原版报告缺少图表内容：%1").arg(name); return false; }
        html+=fragments.value(name); i=close;
    }
    return true;
}

bool HistoricalFinancialRenderer::Build(const CWBB& report, const CWZT_RESULT& result,
                                       ENUM_CWTJ_HY industry, ENUM_Report_Theme theme,
                                       QString& html, QString& error)
{
    if (theme<etheme_lively || theme>etheme_random)
    { error=QStringLiteral("财务 HTML 主题无效，请重新选择"); return false; }
    QFile schema(QStringLiteral(":/historical/historical-chart-schema.json"));
    if (!schema.open(QIODevice::ReadOnly))
    { error=QStringLiteral("原版报告图表资源缺失"); return false; }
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
    QList<HistoricalChart> charts;
    QMap<QString,QString> fragments;
    if (!HistoricalChartCompiler::Compile(chartSpecification,schema.readAll(),charts,fragments,error)
            || !ExpandTemplate(htmlTemplate,fragments,html,error)) return false;

    html.replace(QStringLiteral("https://cdn.tailwindcss.com"),QStringLiteral("assets/historical/tailwind.js"));
    html.replace(QStringLiteral("https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css"),
                 QStringLiteral("assets/historical/fontawesome/css/all.min.css"));
    const QStringList baseScripts=QStringList()<<QStringLiteral("echarts.min.js")
            <<QStringLiteral("echarts-gl.min.js")<<QStringLiteral("echarts-liquidfill.min.js")
            <<QStringLiteral("echarts-wordcloud.min.js");
    QString dependencies;
    for (const QString& name:baseScripts)
        dependencies+=QStringLiteral("<script src=\"assets/historical/%1\"></script>\n").arg(name);
    QSet<QString> themes;
    for (const HistoricalChart& chart:charts)
    {
        if (chart.theme=="white" || chart.theme=="default" || chart.theme=="light" || chart.theme=="dark") continue;
        themes.insert(chart.theme);
    }
    for (const QString& name:themes)
    {
        if (!QFile::exists(QStringLiteral(":/historical/themes/%1.js").arg(name)))
        { error=QStringLiteral("原版图表主题资源缺失：%1").arg(name); return false; }
        dependencies+=QStringLiteral("<script src=\"assets/historical/themes/%1.js\"></script>\n").arg(name);
    }
    html.replace(QStringLiteral("</head>"),dependencies+QStringLiteral("</head>"));
    QString script=QStringLiteral("<script>\nwindow.historicalReportCharts=[];\n");
    for (const HistoricalChart& chart:charts)
    {
        script+=QStringLiteral("var %1=echarts.init(document.getElementById('%1'),'%2',{renderer:'canvas'});\n")
                .arg(chart.id,chart.theme);
        script+=chart.id+QStringLiteral(".setOption(")+HistoricalChartCompiler::JavascriptValue(chart.option)
                +QStringLiteral(");\nwindow.historicalReportCharts.push(")+chart.id+QStringLiteral(");\n");
    }
    // Prevent data text from terminating this generated script element.
    script.replace(QStringLiteral("</"),QStringLiteral("<\\/"));
    script+=QStringLiteral("document.documentElement.dataset.reportChartsReady='true';\n</script>\n");
    html.replace(QStringLiteral("</body>"),script+QStringLiteral("</body>"));
    html.replace(QStringLiteral("<html lang=\"zh-CN\">"),
                 QStringLiteral("<html lang=\"zh-CN\" data-report-theme=\"%1\">").arg(static_cast<int>(theme)));
    return true;
}

bool HistoricalFinancialRenderer::WriteAssets(const QString& outputDirectory, QString& error)
{
    QDirIterator files(QStringLiteral(":/historical"),QDir::Files,QDirIterator::Subdirectories);
    while(files.hasNext())
    {
        const QString resource=files.next();
        if (resource.endsWith(QStringLiteral("historical-chart-schema.json"))) continue;
        const QString relative=resource.mid(QStringLiteral(":/historical/").size());
        const QString target=QDir(outputDirectory).filePath(QStringLiteral("assets/historical/")+relative);
        if (!QDir().mkpath(QFileInfo(target).absolutePath()) || !QFile::copy(resource,target))
        { error=QStringLiteral("无法写入原版报告资源：%1").arg(relative); return false; }
    }
    return true;
}
