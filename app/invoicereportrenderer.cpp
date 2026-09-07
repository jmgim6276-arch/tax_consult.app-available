#include "invoicereportrenderer.h"
#include "nativepresentationwriter.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QFont>
#include <QLocale>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTextDocument>

#include <algorithm>

namespace
{
QString Escape(const QString& value)
{
    return value.toHtmlEscaped();
}

QString Amount(double value)
{
    return QLocale(QLocale::Chinese, QLocale::China).toString(value, 'f', 2);
}

QString Rate(double numerator, double denominator)
{
    if (qAbs(denominator) < 0.000001)
        return QStringLiteral("—");
    return QStringLiteral("%1%").arg(QString::number(numerator / denominator * 100.0, 'f', 2));
}

QString Style()
{
    return QStringLiteral(
        "body{font-family:'Microsoft YaHei UI','Microsoft YaHei';color:#18212b;max-width:1040px;"
        "margin:0 auto;padding:42px;line-height:1.7}.cover{background:#12365b;color:#fff;padding:40px;"
        "margin-bottom:30px}.cover h1{margin:0 0 8px;font-size:29px}.cover p{margin:4px 0;color:#d9e8f6}"
        "h1{font-size:22px;color:#12365b;margin:32px 0 12px}h2{font-size:17px;color:#174a78}"
        ".panel{border:1px solid #d8e1ea;background:#f8fafc;padding:16px;margin:12px 0}"
        ".grid{width:100%;border-collapse:collapse;font-size:13px}.grid th,.grid td{border:1px solid #d8e1ea;"
        "padding:8px;text-align:right}.grid th{background:#eaf1f7;color:#12365b}.grid th:first-child,.grid td:first-child{text-align:left}"
        ".card{border-left:4px solid #ca4141;background:#fff6f6;padding:10px 14px;margin:9px 0}"
        ".card.guidance{border-color:#2674bd;background:#f2f7fc}.notice{font-size:10pt;color:#5f6b76;"
        "border-top:1px solid #d8e1ea;margin-top:30px;padding-top:14px}@media print{body{padding:0}}"
    );
}

QString SummaryTable(const InvoiceAnalysisResult& result)
{
    const InvoiceDirectionSummary* directions[] = { &result.purchase, &result.sales };
    const QString names[] = { QStringLiteral("进项"), QStringLiteral("销项") };
    QString html = QStringLiteral(
        "<table class=\"grid\"><thead><tr><th>方向</th><th>发票数</th><th>明细行</th>"
        "<th>金额</th><th>税额</th><th>价税合计</th><th>有效税率</th></tr></thead><tbody>");
    for (int index = 0; index < 2; ++index)
    {
        const InvoiceDirectionSummary& item = *directions[index];
        html += QStringLiteral("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>%5</td><td>%6</td><td>%7</td></tr>")
                .arg(names[index]).arg(item.invoiceCount).arg(item.rowCount)
                .arg(Amount(item.amount), Amount(item.taxAmount), Amount(item.totalAmount),
                     Rate(item.taxAmount, item.amount));
    }
    return html + QStringLiteral("</tbody></table>");
}

struct NamedAmount
{
    QString name;
    double amount;
};

QString RankingTable(const QString& caption, const QMap<QString, double>& values, double total)
{
    QVector<NamedAmount> rows;
    for (QMap<QString, double>::const_iterator item = values.constBegin(); item != values.constEnd(); ++item)
    {
        NamedAmount row;
        row.name = item.key();
        row.amount = item.value();
        rows.append(row);
    }
    std::sort(rows.begin(), rows.end(), [](const NamedAmount& left, const NamedAmount& right) {
        return qAbs(left.amount) > qAbs(right.amount);
    });

    QString html = QStringLiteral("<table class=\"grid\"><caption>%1</caption><thead><tr>"
                                  "<th>名称</th><th>金额</th><th>占比</th></tr></thead><tbody>")
            .arg(Escape(caption));
    const int limit = qMin(rows.count(), 10);
    for (int index = 0; index < limit; ++index)
    {
        html += QStringLiteral("<tr><td>%1</td><td>%2</td><td>%3</td></tr>")
                .arg(Escape(rows.at(index).name), Amount(rows.at(index).amount), Rate(rows.at(index).amount, total));
    }
    if (limit == 0)
        html += QStringLiteral("<tr><td colspan=\"3\">无可展示数据</td></tr>");
    return html + QStringLiteral("</tbody></table>");
}

QString Cards(const QStringList& values, const QString& cssClass)
{
    QString html;
    for (const QString& value : values)
        html += QStringLiteral("<div class=\"card %1\"><p>%2</p></div>").arg(cssClass, Escape(value));
    return html;
}

QString BuildHtml(const InvoiceAnalysisResult& result)
{
    QString html = QStringLiteral(
        "<!doctype html><html lang=\"zh-CN\"><head><meta charset=\"utf-8\"><title>发票分析报告</title>"
        "<style>%1</style></head><body><div class=\"cover\"><h1>进销项发票分析报告</h1>"
        "<div>%2</div><p>%3</p><p>生成时间：%4</p></div>")
            .arg(Style(), Escape(result.companyName), Escape(result.contextSummary),
                 Escape(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm"))));
    html += QStringLiteral("<h1>1、核心数据概览</h1>") + SummaryTable(result);
    html += QStringLiteral("<div class=\"panel\"><strong>异常状态明细：</strong>进项 %1 条，销项 %2 条。"
                           "统计包含红字/负数、作废/红冲及非低风险标记，可能存在同一发票多明细行。</div>")
            .arg(result.purchase.exceptionRowCount)
            .arg(result.sales.exceptionRowCount);
    html += QStringLiteral("<h1>2、交易对手集中度</h1><h2>进项供应商</h2>")
            + RankingTable(QStringLiteral("进项供应商金额前十"), result.purchase.counterparties, result.purchase.amount)
            + QStringLiteral("<h2>销项客户</h2>")
            + RankingTable(QStringLiteral("销项客户金额前十"), result.sales.counterparties, result.sales.amount);
    html += QStringLiteral("<h1>3、商品与服务结构</h1><h2>进项项目</h2>")
            + RankingTable(QStringLiteral("进项商品/服务金额前十"), result.purchase.products, result.purchase.amount)
            + QStringLiteral("<h2>销项项目</h2>")
            + RankingTable(QStringLiteral("销项商品/服务金额前十"), result.sales.products, result.sales.amount);
    html += QStringLiteral("<h1>4、风险提示</h1>") + Cards(result.findings, QString());
    html += QStringLiteral("<h1>5、复核建议</h1>") + Cards(result.recommendations, QStringLiteral("guidance"));
    html += QStringLiteral("<p class=\"notice\">本报告仅依据导入的发票明细自动汇总并提供风险线索，"
                           "不构成会计、税务或法律结论。发票口径的进销差额不等同于会计毛利；"
                           "请由财税专业人员结合合同、凭证、物流、资金流水、总账及申报资料复核。</p></body></html>");
    return html;
}

bool WriteHtml(const QString& path, const QString& html, QString& errorMessage)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        errorMessage = QStringLiteral("无法写入发票 HTML 报告：%1").arg(file.errorString());
        return false;
    }
    file.write(html.toUtf8());
    if (!file.commit())
    {
        errorMessage = QStringLiteral("无法保存发票 HTML 报告：%1").arg(file.errorString());
        return false;
    }
    return true;
}



}

bool InvoiceReportRenderer::Render(const InvoiceAnalysisResult& result,
                                   QString& outputDirectory,
                                   QString& errorMessage,
                                   const QString& outputRoot)
{
    QString documents = outputRoot;
    if (documents.isEmpty())
        documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (documents.isEmpty())
        documents = QDir::homePath();

    QDir root(documents);
    if (!root.mkpath(QStringLiteral("财税分析报告")) || !root.cd(QStringLiteral("财税分析报告")))
    {
        errorMessage = QStringLiteral("无法创建报告目录：%1").arg(documents);
        return false;
    }
    const QString prefix = QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss_zzz"));
    QString folder = prefix;
    int suffix = 1;
    while (root.exists(folder))
        folder = prefix + QStringLiteral("_%1").arg(suffix++);
    if (!root.mkdir(folder) || !root.cd(folder))
    {
        errorMessage = QStringLiteral("无法创建本次发票报告目录");
        return false;
    }

    const QString runDirectory = root.absolutePath();
    const QString html = BuildHtml(result);
    const QString htmlPath = root.filePath(QStringLiteral("发票分析报告.html"));
    const QString pptxPath = root.filePath(QStringLiteral("发票分析报告.pptx"));
    if (!WriteHtml(htmlPath, html, errorMessage) || !NativePresentationWriter::Write(pptxPath, html, QMap<QString, PresentationChart>(), errorMessage))
    {
        QDir(runDirectory).removeRecursively();
        return false;
    }
    outputDirectory = runDirectory;
    return true;
}
