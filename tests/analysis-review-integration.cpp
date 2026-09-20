#include "legacybusinessanalysisadapter.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 4 && app.arguments().size() != 5) return 1;
    qputenv("SYY_EXCEL_PARSER_PATH", QFile::encodeName(app.arguments().at(2)));
    LegacyBusinessAnalysisAdapter adapter;
    AnalysisParameters parameters;
    parameters.industry = "manufacturing";
    parameters.taxpayerType = "general";
    parameters.enterpriseSize = "small-micro";
    parameters.region = "urban";
    const QStringList files = QStringList() << app.arguments().at(1);
    const AnalysisReviewResult review = adapter.Review("financial-statements", files, parameters);
    if (!review.succeeded || review.summary.analysisId.isEmpty())
    {
        QTextStream(stderr) << review.message << endl;
        return 2;
    }
    const AnalysisSummary& summary = review.summary;
    if (summary.snapshot.isNull() || !summary.analyzedAt.isValid() || summary.metrics.size() != 9) return 11;
    for (const AnalysisDisplayMetric& metric : summary.metrics) {
        if (metric.label.isEmpty() || metric.source.isEmpty() || metric.basis.isEmpty()
                || (metric.value.isEmpty() && metric.unavailableReason.isEmpty())) return 12;
    }
    QJsonObject json;
    json["company"] = summary.company;
    json["period"] = summary.period;
    json["context"] = summary.context;
    json["financialAdvantages"] = QJsonArray::fromStringList(summary.financialAdvantages);
    json["financialRisks"] = QJsonArray::fromStringList(summary.financialRisks);
    json["financialActions"] = QJsonArray::fromStringList(summary.financialActions);
    json["financialConclusion"] = summary.financialConclusion;
    json["taxScore"] = summary.taxScore;
    json["taxTitle"] = summary.taxTitle;
    json["taxConclusion"] = summary.taxConclusion;
    json["taxAdvantages"] = QJsonArray::fromStringList(summary.taxAdvantages);
    json["taxRisks"] = QJsonArray::fromStringList(summary.taxRisks);
    QJsonArray metrics;
    for (const AnalysisDisplayMetric& metric : summary.metrics) {
        QJsonObject item;
        item["label"] = metric.label; item["value"] = metric.value;
        item["unit"] = metric.unit; item["basis"] = metric.basis;
        item["source"] = metric.source; item["unavailableReason"] = metric.unavailableReason;
        metrics.append(item);
    }
    json["metrics"] = metrics;
    QFile summaryFile(app.arguments().at(3));
    if (!summaryFile.open(QIODevice::WriteOnly)) return 3;
    summaryFile.write(QJsonDocument(json).toJson()); summaryFile.close();
    if (app.arguments().value(4) == "--metrics-only") return 0;
    // Visiting invoice validation must not replace this financial analysis snapshot.
    AnalysisParameters invoiceParameters = parameters;
    invoiceParameters.industry = "construction";
    adapter.Validate("purchase-sales-invoices", QStringList(), invoiceParameters);
    // Review must not need the PPT runtime. Export only HTML while configuration is invalid.
    AnalysisExportRequest request;
    request.analysisId = summary.analysisId;
    request.reportType = "financial";
    request.format = "html";
    request.appearance.financialHtmlTheme = "simple";
    request.appearance.taxPptTheme = "invalid-unused-theme";
    const AnalysisGenerationResult exported = adapter.Export("financial-statements", request);
    if (!exported.succeeded)
    {
        QTextStream(stderr) << exported.message << endl;
        return 4;
    }
    const QFileInfo output(exported.reportPath);
    if (!output.isFile() || output.suffix() != "html"
            || QDir(output.absolutePath()).entryList(QStringList() << "*.html" << "*.pptx", QDir::Files).size() != 1)
        return 5;
    QFile htmlFile(output.absoluteFilePath());
    if (!htmlFile.open(QIODevice::ReadOnly)
            || !QString::fromUtf8(htmlFile.readAll()).contains(summary.company)) return 10;
    request.reportType = "invalid";
    if (adapter.Export("financial-statements", request).succeeded) return 6;
    request.reportType = "tax";
    request.format = "invalid";
    if (adapter.Export("financial-statements", request).succeeded) return 7;
    request.format = "html";
    const AnalysisGenerationResult taxExport = adapter.Export("financial-statements", request);
    if (!taxExport.succeeded) return 8;
    adapter.Validate("financial-statements", QStringList() << "missing.xlsx", parameters);
    if (!adapter.Export("financial-statements", request).succeeded) return 9;
    const AnalysisReviewResult failed = adapter.Review("financial-statements", QStringList() << "missing.xlsx", parameters);
    if (failed.succeeded || !adapter.Export("financial-statements", request).succeeded) return 13;
    QString discardedId;
    {
        const AnalysisReviewResult next = adapter.Review("financial-statements", files, parameters);
        if (!next.succeeded || next.summary.analysisId == summary.analysisId) return 14;
        discardedId = next.summary.analysisId;
        // A newer callback may be stale to the UI. Its creation must not evict the displayed result.
        if (!adapter.Export("financial-statements", request).succeeded) return 15;
    }
    AnalysisExportRequest discardedRequest = request;
    discardedRequest.analysisId = discardedId;
    if (adapter.Export("financial-statements", discardedRequest).succeeded) return 16;
    adapter.ClearSession();
    if (adapter.Export("financial-statements", request).succeeded) return 17;
    if (!QFileInfo::exists(exported.reportPath)) return 18;
    QTextStream(stdout) << "PASS: real workbook -> retained immutable brief -> independent HTML exports; failed validation/review retains success; discarded callback releases snapshot; session clear invalidates cache without deleting files" << endl;
    return 0;
}
