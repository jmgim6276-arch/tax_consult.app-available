#include "app/legacybusinessanalysisadapter.h"

#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QTemporaryDir>
#include <QTextStream>
#include <QtGlobal>

namespace {
int Fail(const QString& message)
{
    QTextStream(stderr) << "FAIL: " << message << endl;
    return 1;
}

bool HasValue(const AnalysisSummary& summary, const QString& label, double expected)
{
    for (const AnalysisDashboardValue& item : summary.dashboardValues)
        if (item.label == label) return qAbs(item.value - expected) < 0.0001;
    return false;
}
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    const QStringList arguments = app.arguments();
    if (arguments.size() != 4) return Fail(QStringLiteral("expected <financial workbook> <invoice fixture directory> <excel worker>"));
    if (!QFileInfo(arguments.at(1)).isFile() || !QFileInfo(arguments.at(3)).isFile())
        return Fail(QStringLiteral("financial fixture or parser missing"));
    qputenv("SYY_EXCEL_PARSER_PATH", QFileInfo(arguments.at(3)).absoluteFilePath().toLocal8Bit());

    AnalysisParameters parameters;
    parameters.industry = QStringLiteral("software-internet");
    parameters.taxpayerType = QStringLiteral("small-scale");
    parameters.enterpriseSize = QStringLiteral("small-micro");
    parameters.region = QStringLiteral("urban");
    LegacyBusinessAnalysisAdapter adapter;
    const QString financialId = QStringLiteral("financial-statements");
    const QStringList financialFiles = {arguments.at(1)};
    const AnalysisValidationResult financialValidation = adapter.Validate(financialId, financialFiles, parameters);
    if (!financialValidation.passed) return Fail(financialValidation.message);
    AnalysisSummary imported;
    imported.dashboardValues = financialValidation.financialPreview.values;
    if (financialValidation.financialPreview.amountUnit != QStringLiteral("万元")
            || financialValidation.financialPreview.company.isEmpty()
            || imported.dashboardValues.size() != 8
            || !HasValue(imported, QStringLiteral("收入金额"), 9.0)
            || !HasValue(imported, QStringLiteral("利润金额（利润总额）"), 1.84))
        return Fail(QStringLiteral("import did not return the source-derived dashboard before analysis"));
    parameters.industry = QStringLiteral("manufacturing");
    parameters.region = QStringLiteral("town");
    const AnalysisReviewResult review = adapter.Review(financialId, financialFiles, parameters);
    if (!review.succeeded) return Fail(review.message);
    if (review.summary.dashboardAmountUnit != QStringLiteral("万元")
            || review.summary.dashboardValues.size() != 8
            || !HasValue(review.summary, QStringLiteral("收入金额"), 9.0)
            || !HasValue(review.summary, QStringLiteral("成本金额"), 5.0)
            || !HasValue(review.summary, QStringLiteral("税金金额"), 0.18)
            || !HasValue(review.summary, QStringLiteral("费用金额（期间费用）"), 1.98)
            || !HasValue(review.summary, QStringLiteral("利润金额（利润总额）"), 1.84))
        return Fail(QStringLiteral("dashboard values differ from the parsed source workbook"));
    if (review.summary.context != QStringLiteral("分析参数：%1").arg(parameters.Summary(QStringLiteral(" / ")))
            || review.summary.financialRisks.size() != review.summary.financialRiskDetails.size()
            || review.summary.financialActions.size() != review.summary.financialActionDetails.size()
            || review.summary.taxRisks.size() != review.summary.taxRiskDetails.size())
        return Fail(QStringLiteral("final parameters or original full findings were not retained"));
    QTemporaryDir changedSource;
    const QString changedFile = changedSource.filePath(QStringLiteral("anonymous-changed.xlsx"));
    if (!QFile::copy(arguments.at(1), changedFile)) return Fail(QStringLiteral("cannot prepare changed-source fixture"));
    LegacyBusinessAnalysisAdapter changedAdapter;
    if (!changedAdapter.Validate(financialId, QStringList() << changedFile, parameters).passed)
        return Fail(QStringLiteral("changed-source fixture did not validate"));
    QFile changed(changedFile);
    if (!changed.open(QIODevice::Append)) return Fail(QStringLiteral("cannot alter anonymous fixture"));
    changed.write("anonymous-test-version-change");
    changed.close();
    if (changedAdapter.Review(financialId, QStringList() << changedFile, parameters).succeeded)
        return Fail(QStringLiteral("source changed after preview but stale data was analyzed"));

    if (qEnvironmentVariableIntValue("SYY_VERIFY_FINANCIAL_EXPORTS"))
    {
        const QStringList formats = QStringList() << QStringLiteral("html") << QStringLiteral("pptx");
        const QStringList types = QStringList() << QStringLiteral("financial") << QStringLiteral("tax");
        for (const QString& format : formats)
            for (const QString& type : types)
            {
                AnalysisExportRequest request;
                request.analysisId = review.summary.analysisId;
                request.reportType = type;
                request.format = format;
                request.appearance.financialHtmlTheme = QStringLiteral("lively");
                request.appearance.taxHtmlTheme = QStringLiteral("lively");
                request.appearance.pptTheme = QStringLiteral("color");
                const AnalysisGenerationResult output = adapter.Export(financialId, request);
                QFile report(output.reportPath);
                if (!output.succeeded || !report.open(QIODevice::ReadOnly) || report.size() < 1024)
                    return Fail(output.message.isEmpty() ? QStringLiteral("selected real export is missing") : output.message);
                const QByteArray bytes = report.readAll();
                if (format == QStringLiteral("html")
                        && (bytes.contains(review.summary.company.toUtf8())
                            || !bytes.contains(AnalysisDisplayCompany(review.summary.company, true).toUtf8())))
                    return Fail(QStringLiteral("HTML export did not mask the company from the immutable snapshot"));
                if (format == QStringLiteral("pptx") && !bytes.startsWith(QByteArray("PK\003\004", 4)))
                    return Fail(QStringLiteral("PPT export is not a real package"));
                QTextStream(stdout) << "EXPORT: " << type << " " << format << " " << output.reportPath << endl;
            }
    }

    const QDir invoiceFixtures(arguments.at(2));
    const QString invoiceId = QStringLiteral("purchase-sales-invoices");
    const AnalysisValidationResult invoices = adapter.Validate(invoiceId,
        QStringList() << invoiceFixtures.filePath(QStringLiteral("purchase.xlsx"))
                      << invoiceFixtures.filePath(QStringLiteral("sales.xlsx")), parameters);
    if (!invoices.passed) return Fail(invoices.message);
    if (invoices.invoicePreview.purchaseCount != 1 || invoices.invoicePreview.salesCount != 1
            || invoices.invoicePreview.purchaseRows.size() != 1 || invoices.invoicePreview.salesRows.size() != 1
            || invoices.invoicePreview.purchaseRows.at(0).at(1) != QStringLiteral("P-001")
            || invoices.invoicePreview.purchaseRows.at(0).at(5) != QStringLiteral("10000.00")
            || invoices.invoicePreview.salesRows.at(0).at(1) != QStringLiteral("S-001")
            || invoices.invoicePreview.salesRows.at(0).at(5) != QStringLiteral("20000.00"))
        return Fail(QStringLiteral("invoice preview did not retain real imported rows"));
    const AnalysisValidationResult invalid = adapter.Validate(invoiceId,
        QStringList() << invoiceFixtures.filePath(QStringLiteral("purchase.xlsx"))
                      << invoiceFixtures.filePath(QStringLiteral("missing-header.xlsx")), parameters);
    if (invalid.passed || !invalid.invoicePreview.purchaseRows.isEmpty()
            || !invalid.invoicePreview.salesRows.isEmpty())
        return Fail(QStringLiteral("invalid invoice data leaked a prior preview"));
    QTextStream(stdout) << "PASS: source-derived import preview, final parameters, full findings, changed-source protection and invoice regression." << endl;
    return 0;
}
