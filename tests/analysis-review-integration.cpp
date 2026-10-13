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
    if (app.arguments().size() != 4) return 1;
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
    QFile summaryFile(app.arguments().at(3));
    if (!summaryFile.open(QIODevice::WriteOnly)) return 3;
    summaryFile.write(QJsonDocument(json).toJson()); summaryFile.close();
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
    if (adapter.Export("financial-statements", request).succeeded) return 9;
    QTextStream(stdout) << "PASS: real workbook -> cached source brief -> independent HTML exports; invalid selection and stale analysis rejected; tax score=" << summary.taxScore << endl;
    return 0;
}
