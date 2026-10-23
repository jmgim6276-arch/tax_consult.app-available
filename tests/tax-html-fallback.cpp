// Link-time fault injection: the product still uses the real historical renderer.
#include "nativereportrenderer.h"
#include "historicaltaxrenderer.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTextStream>

QDateTime g_timeStart = QDateTime::currentDateTime();
static int calls = 0;
static QString blockedOutput;
bool HistoricalTaxRenderer::Build(const CWBB&, const SWFX_RESULT&,
        ENUM_CWTJ_HY, ENUM_Report_Theme, ENUM_CWBB_QYLX, ENUM_CWBB_QYSX,
        ENUM_CWBB_DQ, QString& html, QString& error)
{
    ++calls;
    html = QStringLiteral("partial historical output must not escape");
    error = QStringLiteral("unsupported <script>& chart");
    if (!blockedOutput.isEmpty())
    {
        QDir parent(QDir(blockedOutput).filePath(QStringLiteral("财税分析报告")));
        for (const QString& run : parent.entryList(QDir::Dirs | QDir::NoDotAndDotDot))
            QDir(parent.filePath(run)).mkdir(QStringLiteral("税务风险评估报告.html"));
    }
    return false;
}

int main(int argc, char** argv)
{
    QApplication application(argc, argv);
    QTemporaryDir root;
    if (!root.isValid()) return 1;
    CWBB report;
    report.zcfzb.strGS = QStringLiteral("合成回退样例");
    report.zcfzb.strDW = report.lrb.strDW = QStringLiteral("元");
    report.zcfzb.dateSSQStart = QDate(2026, 1, 1);
    report.zcfzb.dateSSQEnd = QDate(2026, 6, 30);
    report.lrb.dyysr_bq = 1200000;
    report.lrb.dyysr_sq = 1000000;
    CWZT_RESULT financial;
    SWFX_RESULT tax;
    tax.nfs = 42;
    tax.strFSTitle = QStringLiteral("合成评分标题");
    ReportOutputSelection selection;
    selection.financial = false;
    selection.tax = selection.html = true;
    selection.pptx = false;
    QString output, error;
    const auto render = [&](ENUM_Report_Theme theme) {
        return NativeReportRenderer::RenderReportPackage(report, financial, tax,
                QStringLiteral("合成参数"), output, error, root.path(), ehy_QT,
                etheme_lively, theme, eqylx_xgm, eqysx_xwqy, edq_sq,
                QString(), QString(), selection);
    };
    if (render(static_cast<ENUM_Report_Theme>(999)) || calls != 0
            || error.isEmpty() || !output.isEmpty()) return 2;
    error.clear();
    if (!render(etheme_lively) || calls != 1 || !error.isEmpty()) return 3;
    QFile htmlFile(QDir(output).filePath(QStringLiteral("税务风险评估报告.html")));
    if (!htmlFile.open(QIODevice::ReadOnly)) return 4;
    const QString html = QString::fromUtf8(htmlFile.readAll());
    htmlFile.close();
    if (!html.contains("data-report-fallback=\"historical-tax\"")
            || !html.contains("unsupported &lt;script&gt;&amp; chart")
            || html.contains("partial historical output")
            || !html.contains(QStringLiteral("合成评分标题"))
            || !html.contains(QStringLiteral("42 分</div>"))
            || !html.contains(QStringLiteral("单位：万元")) || !html.contains("<td>120.00</td>")
            || tax.nfs != 42 || report.lrb.dyysr_bq != 1200000) return 5;
    QRegularExpression images("<img[^>]+src=\"([^\"]+)\"");
    auto matches = images.globalMatch(html);
    int count = 0;
    while (matches.hasNext())
    {
        const QString file = QDir(output).filePath(matches.next().captured(1));
        if (QFileInfo(file).size() <= 0) return 6;
        ++count;
    }
    if (count < 5 || !QDir(output).entryList(QStringList() << "*.pptx").isEmpty()) return 7;
    const QString successDirectory = output;
    blockedOutput = root.path();
    if (render(etheme_lively) || error.isEmpty() || !output.isEmpty() || calls != 2) return 8;
    const QDir parent(QDir(root.path()).filePath(QStringLiteral("财税分析报告")));
    if (parent.entryList(QDir::Dirs | QDir::NoDotAndDotDot).size() != 1
            || !QFileInfo(successDirectory).isDir()) return 9;
    QTextStream(stdout) << "PASS: fallback snapshot, escaped notice, images, invalid theme and failed-write cleanup" << endl;
    return 0;
}
