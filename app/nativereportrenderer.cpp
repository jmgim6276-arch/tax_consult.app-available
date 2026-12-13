#include "nativereportrenderer.h"
#include "sourcehovertext.h"
#include "historicaltaxpresentation.h"
#include <QCoreApplication>
#include "historicalfinancialrenderer.h"
#include "historicaltaxrenderer.h"

#include "analysisreportcomposer.h"
#include "nativepresentationwriter.h"
#include "legacypresentationrenderer.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QFont>
#include <QImage>
#include <QLocale>
#include <QPainter>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTextDocument>
#include <QUrl>

namespace
{
QString Escape(const QString& text)
{
    return text.toHtmlEscaped();
}

QString FormatAmount(double value)
{
    QLocale locale(QLocale::Chinese, QLocale::China);
    return locale.toString(value, 'f', 2);
}

QString FormatPercent(double value)
{
    return QStringLiteral("%1%").arg(QString::number(value * 100.0, 'f', 2));
}

QString CommonStyle()
{
    return QStringLiteral(
        "body{font-family:'Microsoft YaHei UI','Microsoft YaHei',sans-serif;color:#18212b;"
        "max-width:1040px;margin:0 auto;padding:44px;background:#fff;line-height:1.75}"
        ".cover{padding:44px 38px;margin-bottom:34px;background:#12365b;color:#fff;border-radius:14px}"
        ".cover h1{font-size:30px;margin:0 0 10px}.cover .period{font-size:18px;margin:8px 0}"
        ".cover .context{color:#d9e8f6;margin:6px 0 0}h1{font-size:25px;margin:40px 0 16px;color:#12365b}"
        "h2{font-size:19px;margin:28px 0 12px;color:#174a78}h3{font-size:16px;margin:18px 0 8px}"
        "p{margin:8px 0}.lead{font-size:16px;color:#35485a}.panel{border:1px solid #d8e1ea;"
        "border-radius:10px;padding:18px;margin:14px 0;background:#f8fafc}.score{font-size:30px;"
        "font-weight:700;color:#12365b}.grid{width:100%;border-collapse:collapse;margin:14px 0 22px;"
        "font-size:13px}.grid th,.grid td{border:1px solid #d8e1ea;padding:8px 10px;text-align:right}"
        ".grid th{background:#eaf1f7;color:#12365b}.grid th:first-child,.grid td:first-child{text-align:left}"
        ".report-chart{display:block;width:100%;max-width:920px;margin:14px auto 26px;border:1px solid #d8e1ea;"
        "border-radius:8px}.card{border-left:4px solid #ca4141;padding:10px 14px;margin:10px 0;background:#fff6f6}"
        ".card.positive{border-color:#24835b;background:#f2faf6}.card.guidance{border-color:#2674bd;background:#f2f7fc}"
        ".card h3{margin:0 0 4px}.empty{color:#657484}.notice{margin-top:38px;padding-top:16px;"
        "border-top:1px solid #d8e1ea;font-size:10pt;color:#5f6b76}.page-break{page-break-before:always}"
        "body{font-family:'Microsoft YaHei',sans-serif;max-width:1200px;padding:24px;line-height:1.7;background:#f5f7fa}"
        ".cover{background:#fff;color:#333;text-align:center;border-radius:6px;padding:36px 24px}.cover h1{color:#1a73e8}"
        ".cover .context{color:#526477}.tax-report .cover{background:#007bff;color:#fff}.tax-report .cover h1{color:#fff}"
        ".tax-report .cover .context{color:#fff}.grid{background:#fff}.grid th{background:#f8f9fa;color:#1a73e8}"
        "h1{color:#2c3e50}h2{color:#2c3e50}.financial-report .panel{background:#fcf9f1}.tax-report .panel{background:#e9f1fa}"
        "::selection{background:#cfe4ff;color:#17212b}.grid{font-variant-numeric:tabular-nums}"
        "@media(max-width:760px){body{padding:12px}.cover{padding:24px 16px}.grid{display:block;overflow-x:auto;font-size:12px}.grid td,.grid th{min-width:90px}}"
        "@media print{body{padding:0}.cover{border-radius:0}.report-chart{max-width:100%}}");
}

QString HtmlStart(const QString& title, const AnalysisReportDocument& document)
{
    return QStringLiteral(
        "<!doctype html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\">"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"><title>%1</title><style>%2</style></head><body class=\"%6\">"
        "<div class=\"cover\"><h1>%1</h1><div>%3</div><div class=\"period\">报告期间：%4</div>"
        "<p class=\"context\">%5</p></div>")
        .arg(Escape(title), CommonStyle(), Escape(document.company),
             Escape(document.period), Escape(document.contextSummary))
        .arg(title.contains(QStringLiteral("税务")) ? QStringLiteral("tax-report") : QStringLiteral("financial-report"));
}

QString ComparisonTable(const QString& caption,
                        const QVector<ReportComparisonRow>& rows,
                        const QString& previousLabel,
                        const QString& currentLabel,
                        const QString& unit)
{
    QString html = QStringLiteral(
        "<table class=\"grid\"><caption>%1（单位：%2）</caption><thead><tr>"
        "<th>项目</th><th>%3</th><th>%4</th><th>变动率</th><th>变动说明</th>"
        "</tr></thead><tbody>")
        .arg(Escape(caption), Escape(unit), Escape(previousLabel), Escape(currentLabel));
    for (const ReportComparisonRow& row : rows)
    {
        html += QStringLiteral("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td></tr>")
                .arg(Escape(row.label), FormatAmount(row.previousValue), FormatAmount(row.currentValue),
                     row.hasChangeRate ? FormatPercent(row.changeRate) : QStringLiteral("—"),
                     Escape(row.assessment));
    }
    return html + QStringLiteral("</tbody></table>");
}

QString MetricTable(const QVector<ReportMetric>& metrics)
{
    QString html = QStringLiteral(
        "<table class=\"grid\"><caption>关键财务指标</caption><thead><tr>"
        "<th>指标</th><th>计算口径</th><th>本期值</th><th>分析说明</th>"
        "</tr></thead><tbody>");
    for (const ReportMetric& metric : metrics)
    {
        const bool ratioMetric = metric.label.contains(QStringLiteral("率"));
        const QString value = !metric.hasValue ? QStringLiteral("—")
                : (ratioMetric ? FormatPercent(metric.value)
                               : QString::number(metric.value, 'f', 2));
        html += QStringLiteral("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td></tr>")
                .arg(Escape(metric.label)+SourceHoverText::financialMetricIcon(metric.label), Escape(metric.formula), value, Escape(metric.assessment));
    }
    return html + QStringLiteral("</tbody></table>");
}

QString Cards(const QStringList& titles,
              const QStringList& details,
              const QString& cssClass,
              const QString& emptyText)
{
    if (titles.isEmpty())
        return QStringLiteral("<p class=\"empty\">%1</p>").arg(Escape(emptyText));

    QString html;
    for (int index = 0; index < titles.count(); ++index)
    {
        const QString detail = index < details.count() ? details.at(index) : QString();
        html += QStringLiteral("<div class=\"card %1\"><h3>%2</h3><p>%3</p></div>")
                .arg(cssClass, Escape(titles.at(index)), Escape(detail));
    }
    return html;
}

QString RiskLevelHeading(const SWFX_UNIT& unit)
{
    const QString level = unit.dfs >= 0.8 ? QStringLiteral("低风险")
            : (unit.dfs >= 0.6 ? QStringLiteral("中风险") : QStringLiteral("高风险"));
    return QStringLiteral("<h2>税务风险等级：%1</h2>").arg(level);
}

QString DetailedFindingBlocks(const SWFX_RESULT& result, ENUM_SWFX_Part part)
{
    QString html;
    for (const SWFX_MS& finding : result.vecWeak)
    {
        if (finding.epart != part)
            continue;
        html += QStringLiteral("<div class=\"card\"><h3>%1</h3><h4>主要风险点</h4><p>%2</p>"
                               "<h4>应对措施</h4><p>请结合凭证、合同、资金流水及申报资料核验该事项，"
                               "确认会计与税务处理口径一致。</p></div>")
                .arg(Escape(finding.strTitle), Escape(finding.strMS));
    }
    for (const SWFX_MS& finding : result.vecAdv)
    {
        if (finding.epart != part)
            continue;
        html += QStringLiteral("<div class=\"card positive\"><h3>%1</h3><h4>分析结论</h4><p>%2</p></div>")
                .arg(Escape(finding.strTitle), Escape(finding.strMS));
    }
    return html.isEmpty()
            ? QStringLiteral("<p class=\"empty\">本维度未形成单独风险提示，请结合明细账和申报资料复核。</p>")
            : html;
}

const ReportComparisonRow* FindRow(const QVector<ReportComparisonRow>& rows, const QString& label)
{
    for (const ReportComparisonRow& row : rows)
    {
        if (row.label == label)
            return &row;
    }
    return nullptr;
}

QVector<ReportComparisonRow> SelectRows(const QVector<ReportComparisonRow>& source,
                                        const QStringList& labels)
{
    QVector<ReportComparisonRow> selected;
    for (const QString& label : labels)
    {
        const ReportComparisonRow* row = FindRow(source, label);
        if (row)
            selected.append(*row);
    }
    return selected;
}

bool SaveComparisonChart(const QVector<ReportComparisonRow>& rows,
                         const QString& title,
                         const QString& previousLabel,
                         const QString& currentLabel,
                         const QString& path,
                         QString& errorMessage,
                         QMap<QString, PresentationChart>& chartData)
{
    PresentationChart chart;
    chart.title = title; chart.previousLabel = previousLabel; chart.currentLabel = currentLabel; chart.rows = rows;
    chartData.insert(QFileInfo(path).fileName(), chart);
    const int rowHeight = 46;
    const int width = 1080;
    const int height = qMax(260, 116 + rows.count() * rowHeight);
    QImage image(width, height, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);

    double minimum = 0.0;
    double maximum = 1.0;
    for (const ReportComparisonRow& row : rows)
    {
        minimum = qMin(minimum, qMin(row.previousValue, row.currentValue));
        maximum = qMax(maximum, qMax(row.previousValue, row.currentValue));
    }

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(QColor(QStringLiteral("#18212b")));
    painter.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 15, QFont::Bold));
    painter.drawText(QRect(30, 18, width - 60, 32), Qt::AlignLeft | Qt::AlignVCenter, title);
    painter.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 9));
    painter.setPen(QColor(QStringLiteral("#587083")));
    painter.drawText(QRect(width - 340, 20, 310, 26), Qt::AlignRight | Qt::AlignVCenter,
                     QStringLiteral("■ %1    ■ %2").arg(previousLabel, currentLabel));

    const int labelWidth = 160;
    const int plotLeft = 190;
    const int plotWidth = width - plotLeft - 150;
    const int zeroX = plotLeft + static_cast<int>(-minimum / (maximum - minimum) * plotWidth);
    painter.setPen(QColor(QStringLiteral("#d8e1ea")));
    painter.drawLine(zeroX, 67, zeroX, height - 30);
    for (int index = 0; index < rows.count(); ++index)
    {
        const ReportComparisonRow& row = rows.at(index);
        const int y = 72 + index * rowHeight;
        painter.setPen(QColor(QStringLiteral("#34495c")));
        painter.drawText(QRect(25, y, labelWidth, 36), Qt::AlignRight | Qt::AlignVCenter, row.label);

        const int previousEnd = plotLeft + static_cast<int>((row.previousValue - minimum) / (maximum - minimum) * plotWidth);
        const int currentEnd = plotLeft + static_cast<int>((row.currentValue - minimum) / (maximum - minimum) * plotWidth);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(QStringLiteral("#9bbbd4")));
        painter.drawRoundedRect(QRect(qMin(zeroX, previousEnd), y + 3, qAbs(previousEnd - zeroX), 12), 3, 3);
        painter.setBrush(QColor(QStringLiteral("#2674bd")));
        painter.drawRoundedRect(QRect(qMin(zeroX, currentEnd), y + 21, qAbs(currentEnd - zeroX), 12), 3, 3);
        painter.setPen(QColor(QStringLiteral("#4a5b69")));
        painter.drawText(QRect(plotLeft + plotWidth + 8, y, 135, 36),
                         Qt::AlignLeft | Qt::AlignVCenter, FormatAmount(row.currentValue));
    }
    painter.end();

    if (!image.save(path, "PNG"))
    {
        errorMessage = QStringLiteral("无法保存报告图表：%1").arg(path);
        return false;
    }
    return true;
}

QVector<ReportComparisonRow> MetricChartRows(const QVector<ReportMetric>& metrics)
{
    QVector<ReportComparisonRow> rows;
    for (const ReportMetric& metric : metrics)
    {
        ReportComparisonRow row;
        row.label = metric.label;
        row.previousValue = 0.0;
        row.currentValue = metric.hasValue ? metric.value * 100.0 : 0.0;
        row.hasChangeRate = false;
        row.changeRate = 0.0;
        row.assessment = metric.assessment;
        rows.append(row);
    }
    return rows;
}

QVector<ReportComparisonRow> TaxDimensionRows(const SWFX_RESULT& result)
{
    struct Dimension
    {
        QString label;
        const SWFX_UNIT* value;
    };
    const Dimension dimensions[] = {
        {QStringLiteral("税负率"), &result.sflzb},
        {QStringLiteral("往来款"), &result.wl},
        {QStringLiteral("收入成本费用"), &result.srcbfy},
        {QStringLiteral("所有者权益"), &result.syzqy},
        {QStringLiteral("资产类"), &result.zc},
        {QStringLiteral("应交税费"), &result.yjsf},
        {QStringLiteral("利润损益"), &result.lrsyzb}
    };

    QVector<ReportComparisonRow> rows;
    for (const Dimension& dimension : dimensions)
    {
        if (!dimension.value->bHaveValue && dimension.value == &result.lrsyzb)
            continue;
        ReportComparisonRow row;
        row.label = dimension.label;
        row.previousValue = 0.0;
        row.currentValue = dimension.value->dfs * 100.0;
        row.hasChangeRate = false;
        row.changeRate = 0.0;
        row.assessment = QStringLiteral("权重 %1").arg(QString::number(dimension.value->dqz, 'f', 1));
        rows.append(row);
    }
    return rows;
}

QString ImageTag(const QString& fileName, const QString& alt)
{
    return QStringLiteral("<img class=\"report-chart\" src=\"%1\" alt=\"%2\">")
            .arg(Escape(fileName), Escape(alt));
}

QString BuildFinancialHtml(const AnalysisReportDocument& document)
{
    QString html = HtmlStart(QStringLiteral("财务状况分析报告"), document);
    html += QStringLiteral("<p class=\"lead\">本报告从资产负债结构、经营成果和关键财务指标三个层面展开分析。</p>");
    html += QStringLiteral("<h1>1、资产负债表分析</h1>");
    html += QStringLiteral("<h2>1.1、资产端：%1</h2>").arg(Escape(document.assetSectionTitle));
    html += ComparisonTable(QStringLiteral("资产类关键项目变动情况说明"), document.assetRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("financial-assets.png"), QStringLiteral("资产类关键项目变动图"));
    html += ImageTag(QStringLiteral("financial-current-assets.png"), QStringLiteral("流动资产构成图"));
    QVector<ReportComparisonRow> positionRows = SelectRows(document.assetRows, QStringList() << QStringLiteral("资产合计"));
    positionRows += SelectRows(document.liabilityRows, QStringList() << QStringLiteral("负债合计"));
    positionRows += SelectRows(document.equityRows, QStringList() << QStringLiteral("所有者权益合计"));
    html += ComparisonTable(QStringLiteral("资产负债结构指标说明"), positionRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("financial-position.png"), QStringLiteral("资产负债结构图"));
    html += QStringLiteral("<h2>1.2、负债端：%1</h2>").arg(Escape(document.liabilitySectionTitle));
    html += ComparisonTable(QStringLiteral("负债类关键项目变动情况说明"), document.liabilityRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("financial-liabilities.png"), QStringLiteral("负债类关键项目变动图"));
    html += ImageTag(QStringLiteral("financial-liability-structure.png"), QStringLiteral("负债结构图"));
    html += QStringLiteral("<h2>1.3、所有者权益：%1</h2>").arg(Escape(document.equitySectionTitle));
    html += ComparisonTable(QStringLiteral("所有者权益关键项目变动情况说明"), document.equityRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("financial-equity.png"), QStringLiteral("所有者权益变动图"));

    html += QStringLiteral("<h1>2、利润表分析</h1><h2>2.1、收入与利润变动</h2>");
    html += ComparisonTable(QStringLiteral("收入及利润项目变动情况说明"), document.incomeRows,
                            document.previousIncomeLabel, document.currentIncomeLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("financial-income.png"), QStringLiteral("收入及利润变动图"));
    html += ImageTag(QStringLiteral("financial-revenue-cost.png"), QStringLiteral("收入与成本对比图"));
    html += ImageTag(QStringLiteral("financial-profit.png"), QStringLiteral("利润变动图"));
    html += QStringLiteral("<h2>2.2、成本费用构成</h2>");
    html += ComparisonTable(QStringLiteral("成本费用项目变动情况说明"), document.expenseRows,
                            document.previousIncomeLabel, document.currentIncomeLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("financial-expenses.png"), QStringLiteral("成本费用变动图"));

    html += QStringLiteral("<h1>3、关键财务指标分析</h1>");
    html += MetricTable(document.financialMetrics);
    html += ImageTag(QStringLiteral("financial-metrics.png"), QStringLiteral("关键财务指标图"));

    html += QStringLiteral("<h1>4、总结</h1><h2>优势与亮点</h2>");
    html += Cards(document.financialResult.strListAdv, document.financialResult.strListAdvMS,
                  QStringLiteral("positive"), QStringLiteral("本期未形成明确优势项。"));
    html += QStringLiteral("<h2>风险与挑战</h2>");
    html += Cards(document.financialResult.strListWeak, document.financialResult.strListWeakMS,
                  QString(), QStringLiteral("本期未形成明确财务风险项。"));
    html += QStringLiteral("<h2>建议方向</h2>");
    html += Cards(document.financialResult.strListYD, document.financialResult.strListYDMS,
                  QStringLiteral("guidance"), QStringLiteral("本期无额外建议。"));
    html += QStringLiteral("<h2>综合分析</h2><div class=\"panel\"><p>%1</p></div>")
            .arg(Escape(document.financialResult.strEnding));
    html += QStringLiteral("<p class=\"notice\">本报告基于上传的财务报表自动生成，用于辅助分析，不替代会计凭证、账簿、附注和专业判断。</p></body></html>");
    return html;
}

QString DimensionTable(const SWFX_RESULT& result)
{
    const QVector<ReportComparisonRow> rows = TaxDimensionRows(result);
    QString html = QStringLiteral("<table class=\"grid\"><caption>详细得分情况</caption><thead><tr>"
                                  "<th>分析维度</th><th>健康度得分</th><th>权重</th></tr></thead><tbody>");
    for (const ReportComparisonRow& row : rows)
    {
        html += QStringLiteral("<tr><td>%1</td><td>%2%</td><td>%3</td></tr>")
                .arg(Escape(row.label), QString::number(row.currentValue, 'f', 1), Escape(row.assessment));
    }
    return html + QStringLiteral("</tbody></table>");
}

QString BuildTaxHtml(const AnalysisReportDocument& document)
{
    QString html = HtmlStart(QStringLiteral("税务风险评估报告"), document);
    html += QStringLiteral("<div class=\"panel\"><div class=\"score\">%1 分</div><h2>%2</h2><p>%3</p></div>")
            .arg(QString::number(document.taxResult.nfs), Escape(document.taxResult.strFSTitle), Escape(document.taxResult.strFSMS));

    html += QStringLiteral("<h1>企业往来款项税务风险分析</h1>");
    QVector<ReportComparisonRow> currentAccountRows = SelectRows(document.assetRows,
            QStringList() << QStringLiteral("应收账款") << QStringLiteral("预付账款")
                          << QStringLiteral("其他应收款"));
    currentAccountRows += SelectRows(document.liabilityRows,
            QStringList() << QStringLiteral("应付账款") << QStringLiteral("预收账款")
                          << QStringLiteral("其他应付款"));
    html += QStringLiteral("<h2>核心数据概览</h2>");
    html += ComparisonTable(QStringLiteral("企业往来款项变动情况"), currentAccountRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("tax-current-accounts.png"), QStringLiteral("企业往来款项变动图"));
    html += QStringLiteral("<h2>税务风险分析</h2>");
    html += DetailedFindingBlocks(document.taxResult, eswfx_part_wl);
    html += RiskLevelHeading(document.taxResult.wl);

    html += QStringLiteral("<h1>应交税费税务风险分析</h1><h2>核心数据概览</h2>");
    const QVector<ReportComparisonRow> taxPayableRows = SelectRows(document.liabilityRows,
            QStringList() << QStringLiteral("应交税费") << QStringLiteral("流动负债合计") << QStringLiteral("负债合计"));
    html += ComparisonTable(QStringLiteral("应交税费相关数据"), taxPayableRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("tax-equity-payable.png"), QStringLiteral("所有者权益及应交税费变动图"));
    html += QStringLiteral("<h2>相关数据变动分析</h2>");
    html += DetailedFindingBlocks(document.taxResult, eswfx_part_yjsf);
    html += RiskLevelHeading(document.taxResult.yjsf);

    html += QStringLiteral("<h1>税负率相关指标分析</h1>");
    html += MetricTable(document.financialMetrics);
    html += QStringLiteral("<h3>指标详细说明</h3>");
    html += DetailedFindingBlocks(document.taxResult, eswfx_part_sflzb);
    html += RiskLevelHeading(document.taxResult.sflzb);

    html += QStringLiteral("<h1>资产类科目税务风险分析</h1>");
    html += QStringLiteral("<h2>资产类税务风险分析</h2>");
    html += ComparisonTable(QStringLiteral("资产类核心数据"), document.assetRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("tax-assets.png"), QStringLiteral("资产类税务风险数据图"));
    html += DetailedFindingBlocks(document.taxResult, eswfx_part_zc);
    html += RiskLevelHeading(document.taxResult.zc);

    html += QStringLiteral("<h1>收入、成本、费用相关税务风险分析</h1>");
    html += ComparisonTable(QStringLiteral("收入成本变动情况"), document.incomeRows,
                            document.previousIncomeLabel, document.currentIncomeLabel, document.amountUnit);
    html += ComparisonTable(QStringLiteral("期间费用变动情况"), document.expenseRows,
                            document.previousIncomeLabel, document.currentIncomeLabel, document.amountUnit);
    html += ImageTag(QStringLiteral("tax-income-expense.png"), QStringLiteral("收入成本费用变动图"));
    html += DetailedFindingBlocks(document.taxResult, eswfx_part_srcbfy);
    html += RiskLevelHeading(document.taxResult.srcbfy);

    html += QStringLiteral("<h1>所有者权益相关税务风险分析</h1><h2>变动趋势分析</h2>");
    html += ComparisonTable(QStringLiteral("所有者权益变动情况"), document.equityRows,
                            document.previousBalanceLabel, document.currentBalanceLabel, document.amountUnit);
    html += QStringLiteral("<h2>详细数据</h2>");
    html += DetailedFindingBlocks(document.taxResult, eswfx_part_syzqy);
    html += RiskLevelHeading(document.taxResult.syzqy);

    html += QStringLiteral("<h2>税务健康度得分</h2><h3>各维度分值分布</h3>");
    html += DimensionTable(document.taxResult);
    html += ImageTag(QStringLiteral("tax-dimensions.png"), QStringLiteral("税务健康度维度得分图"));
    html += QStringLiteral("<p class=\"notice\">本报告由规则引擎根据上传数据自动生成，内容属于税务风险提示和分析线索，"
                           "不构成违法、补税或处罚结论；请由财税专业人员结合凭证、申报资料及企业实际情况复核。</p></body></html>");
    return html;
}

bool WriteHtml(const QString& path, const QString& html, QString& errorMessage)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        errorMessage = QStringLiteral("无法写入 HTML 报告：%1").arg(file.errorString());
        return false;
    }
    file.write(html.toUtf8());
    if (!file.commit())
    {
        errorMessage = QStringLiteral("无法保存 HTML 报告：%1").arg(file.errorString());
        return false;
    }
    return true;
}

bool CreateCharts(const AnalysisReportDocument& document,
                  const QString& directory,
                  QString& errorMessage, QMap<QString, PresentationChart>& chartData)
{
    QVector<ReportComparisonRow> currentAssets = SelectRows(document.assetRows,
            QStringList() << QStringLiteral("货币资金") << QStringLiteral("应收账款")
                          << QStringLiteral("预付账款") << QStringLiteral("存货"));
    QVector<ReportComparisonRow> positionRows = SelectRows(document.assetRows,
            QStringList() << QStringLiteral("资产合计"));
    positionRows += SelectRows(document.liabilityRows, QStringList() << QStringLiteral("负债合计"));
    positionRows += SelectRows(document.equityRows, QStringList() << QStringLiteral("所有者权益合计"));
    const QVector<ReportComparisonRow> liabilityStructure = SelectRows(document.liabilityRows,
            QStringList() << QStringLiteral("流动负债合计") << QStringLiteral("非流动负债合计")
                          << QStringLiteral("负债合计"));
    const QVector<ReportComparisonRow> revenueCost = SelectRows(document.incomeRows,
            QStringList() << QStringLiteral("营业收入") << QStringLiteral("营业成本"));
    const QVector<ReportComparisonRow> profitRows = SelectRows(document.incomeRows,
            QStringList() << QStringLiteral("营业利润") << QStringLiteral("利润总额") << QStringLiteral("净利润"));
    QVector<ReportComparisonRow> equityPayable = document.equityRows;
    equityPayable += SelectRows(document.liabilityRows, QStringList() << QStringLiteral("应交税费"));
    QVector<ReportComparisonRow> incomeExpense = document.incomeRows;
    incomeExpense += document.expenseRows;
    QVector<ReportComparisonRow> currentAccountRows = SelectRows(document.assetRows,
            QStringList() << QStringLiteral("应收账款") << QStringLiteral("预付账款")
                          << QStringLiteral("其他应收款"));
    currentAccountRows += SelectRows(document.liabilityRows,
            QStringList() << QStringLiteral("应付账款") << QStringLiteral("预收账款")
                          << QStringLiteral("其他应付款"));

    return SaveComparisonChart(document.assetRows, QStringLiteral("资产类关键项目变动"),
                               document.previousBalanceLabel, document.currentBalanceLabel,
                               QDir(directory).filePath(QStringLiteral("financial-assets.png")), errorMessage, chartData)
            && SaveComparisonChart(currentAssets, QStringLiteral("流动资产构成"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-current-assets.png")), errorMessage, chartData)
            && SaveComparisonChart(positionRows, QStringLiteral("资产负债结构"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-position.png")), errorMessage, chartData)
            && SaveComparisonChart(document.liabilityRows, QStringLiteral("负债类关键项目变动"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-liabilities.png")), errorMessage, chartData)
            && SaveComparisonChart(liabilityStructure, QStringLiteral("负债结构"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-liability-structure.png")), errorMessage, chartData)
            && SaveComparisonChart(document.equityRows, QStringLiteral("所有者权益变动"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-equity.png")), errorMessage, chartData)
            && SaveComparisonChart(document.incomeRows, QStringLiteral("收入及利润变动"),
                                   document.previousIncomeLabel, document.currentIncomeLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-income.png")), errorMessage, chartData)
            && SaveComparisonChart(revenueCost, QStringLiteral("收入与成本对比"),
                                   document.previousIncomeLabel, document.currentIncomeLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-revenue-cost.png")), errorMessage, chartData)
            && SaveComparisonChart(profitRows, QStringLiteral("利润变动"),
                                   document.previousIncomeLabel, document.currentIncomeLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-profit.png")), errorMessage, chartData)
            && SaveComparisonChart(document.expenseRows, QStringLiteral("成本费用变动"),
                                   document.previousIncomeLabel, document.currentIncomeLabel,
                                   QDir(directory).filePath(QStringLiteral("financial-expenses.png")), errorMessage, chartData)
            && SaveComparisonChart(MetricChartRows(document.financialMetrics), QStringLiteral("关键财务指标（%）"),
                                   QStringLiteral("基准"), QStringLiteral("本期"),
                                   QDir(directory).filePath(QStringLiteral("financial-metrics.png")), errorMessage, chartData)
            && SaveComparisonChart(incomeExpense, QStringLiteral("收入、成本、费用相关数据"),
                                   document.previousIncomeLabel, document.currentIncomeLabel,
                                   QDir(directory).filePath(QStringLiteral("tax-income-expense.png")), errorMessage, chartData)
            && SaveComparisonChart(currentAccountRows, QStringLiteral("企业往来款项变动"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("tax-current-accounts.png")), errorMessage, chartData)
            && SaveComparisonChart(equityPayable, QStringLiteral("所有者权益及应交税费"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("tax-equity-payable.png")), errorMessage, chartData)
            && SaveComparisonChart(document.assetRows, QStringLiteral("资产类税务风险数据"),
                                   document.previousBalanceLabel, document.currentBalanceLabel,
                                   QDir(directory).filePath(QStringLiteral("tax-assets.png")), errorMessage, chartData)
            && SaveComparisonChart(TaxDimensionRows(document.taxResult), QStringLiteral("税务健康度维度得分"),
                                   QStringLiteral("基准"), QStringLiteral("得分"),
                                   QDir(directory).filePath(QStringLiteral("tax-dimensions.png")), errorMessage, chartData);
}
}

bool NativeReportRenderer::RenderReportPackage(const CWBB& report,
                                               const CWZT_RESULT& financialResult,
                                               const SWFX_RESULT& result,
                                               const QString& contextSummary,
                                               QString& outputDirectory,
                                               QString& errorMessage,
                                               const QString& outputRoot,
                                               ENUM_CWTJ_HY industry,
                                               ENUM_Report_Theme financialHtmlTheme,
                                               ENUM_Report_Theme taxHtmlTheme,
                                               ENUM_CWBB_QYLX taxpayerType,
                                               ENUM_CWBB_QYSX enterpriseSize,
                                               ENUM_CWBB_DQ region,
                                               const QString& financialPptTheme,
                                               const QString& taxPptTheme,
                                               const ReportOutputSelection& selection)
{
    outputDirectory.clear();
    if ((!selection.financial && !selection.tax) || (!selection.html && !selection.pptx))
    {
        errorMessage = QStringLiteral("请选择报告类型和文件格式");
        return false;
    }
    QString documents = outputRoot;
    if (documents.isEmpty())
        documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (documents.isEmpty())
        documents = QDir::homePath();

    QDir root(documents);
    if (!root.mkpath(QStringLiteral("财税分析报告"))
            || !root.cd(QStringLiteral("财税分析报告")))
    {
        errorMessage = QStringLiteral("无法创建报告目录：%1").arg(documents);
        return false;
    }

    const QString runPrefix = QLocale::c().toString(QDateTime::currentDateTime(), QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    QString runFolder = runPrefix;
    int suffix = 1;
    while (root.exists(runFolder))
        runFolder = runPrefix + QStringLiteral("_%1").arg(suffix++);
    if (!root.mkdir(runFolder) || !root.cd(runFolder))
    {
        errorMessage = QStringLiteral("无法创建本次报告目录");
        return false;
    }

    const QString runDirectory = root.absolutePath();
    const AnalysisReportDocument document = AnalysisReportComposer::Compose(
            report, financialResult, result, contextSummary);
    const QString financialPptxContent = BuildFinancialHtml(document);
    QString financialHtml;
    const QString taxPptxContent = BuildTaxHtml(document);
    QString taxHtml;

    const QString financialHtmlPath = root.filePath(QStringLiteral("财务状况分析报告.html"));
    const QString financialPptxPath = root.filePath(QStringLiteral("财务状况分析报告.pptx"));
    const QString taxHtmlPath = root.filePath(QStringLiteral("税务风险评估报告.html"));
    const QString taxPptxPath = root.filePath(QStringLiteral("税务风险评估报告.pptx"));

    LegacyPresentationOptions legacyOptions;
    bool legacyEnabled = false;
    QMap<QString, PresentationChart> chartData;
    const auto render = [&]() -> bool {
        if (selection.html)
        {
            if (!HistoricalFinancialRenderer::WriteAssets(runDirectory, errorMessage)) return false;
            if (selection.financial && (!HistoricalFinancialRenderer::Build(report, financialResult, industry,
                    financialHtmlTheme, financialHtml, errorMessage)
                    || !WriteHtml(financialHtmlPath, financialHtml, errorMessage))) return false;
            if (selection.tax)
            {
                // Invalid request parameters are not a rendering failure.
                if (taxHtmlTheme < etheme_lively || taxHtmlTheme > etheme_random)
                {
                    errorMessage = QStringLiteral("税务 HTML 主题无效，请重新选择");
                    return false;
                }
                QString historicalError;
                if (!HistoricalTaxRenderer::Build(report, result, industry, taxHtmlTheme,
                        taxpayerType, enterpriseSize, region, taxHtml, historicalError))
                {
                    // Reuse the composed snapshot; never re-run tax evaluation on fallback.
                    if (!CreateCharts(document, runDirectory, errorMessage, chartData)) return false;
                    taxHtml = taxPptxContent;
                    const int bodyEnd = taxHtml.indexOf('>', taxHtml.indexOf(QStringLiteral("<body")));
                    taxHtml.insert(bodyEnd + 1, QStringLiteral(
                            "<p class=\"notice\" data-report-fallback=\"historical-tax\">"
                            "所选税务报告版式生成失败，本报告使用通用版式。原因：%1</p>")
                            .arg(Escape(historicalError)));
                }
                if (!WriteHtml(taxHtmlPath, taxHtml, errorMessage)) return false;
            }
        }
        if (!selection.pptx) return true;
        // Explicit original-runtime configuration takes precedence over native candidates.
        if (!LegacyPresentationRenderer::ReadConfiguration(legacyOptions, legacyEnabled, errorMessage)) return false;
        if (legacyEnabled)
        {
            if (!LegacyPresentationRenderer::ReadConfiguration(legacyOptions, legacyEnabled, errorMessage,
                    selection.financial ? financialPptTheme : QString(),
                    selection.tax ? taxPptTheme : QString())) return false;
            return LegacyPresentationRenderer::Render(report, financialResult, result, industry,
                    taxpayerType, enterpriseSize, region, legacyOptions,
                    selection.financial ? financialPptxPath : QString(),
                    selection.tax ? taxPptxPath : QString(), errorMessage);
        }
        // Native fixed-template tax export consumes the same cached result.
        // Financial chapter assembly is still pending; its configured original
        // generator remains authoritative rather than emitting incomplete pages.
        const QString resources = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("resources/ppt"));
        if (!selection.financial && selection.tax && !taxPptTheme.isEmpty()
                && QDir(resources).exists())
        {
            const QStringList names = {QStringLiteral("commercial"), QStringLiteral("dark"),
                QStringLiteral("red"), QStringLiteral("green"), QStringLiteral("white")};
            const int index = names.indexOf(taxPptTheme);
            if (index < 0) { errorMessage = QStringLiteral("原生 PPT 模板选择无效"); return false; }
            HistoricalTaxPresentationParameters p;
            p.industry = industry; p.taxpayer = taxpayerType;
            p.enterprise = enterpriseSize; p.region = region;
            p.theme = static_cast<ENUM_Report_Theme>(etheme_ppt_commercial + index);
            return HistoricalTaxPresentation::Write(resources,taxPptxPath,report,result,p,errorMessage);
        }
        if (!LegacyPresentationRenderer::ReadConfiguration(legacyOptions, legacyEnabled, errorMessage,
                selection.financial ? financialPptTheme : QString(),
                selection.tax ? taxPptTheme : QString())) return false;
        if (!CreateCharts(document, runDirectory, errorMessage, chartData)) return false;
        return (!selection.financial || NativePresentationWriter::Write(financialPptxPath, financialPptxContent, chartData, errorMessage))
                && (!selection.tax || NativePresentationWriter::Write(taxPptxPath, taxPptxContent, chartData, errorMessage));
    };
    if (!render())
    {
        QDir failedRun(runDirectory);
        failedRun.removeRecursively();
        return false;
    }

    outputDirectory = runDirectory;
    return true;
}
