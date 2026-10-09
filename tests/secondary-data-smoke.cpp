#include "app/legacybusinessanalysisadapter.h"

#include <QApplication>
#include <QDir>
#include <QFileInfo>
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
    QTextStream(stdout) << "PASS: real workbook dashboard and real invoice rows; invalid import has no preview." << endl;
    return 0;
}
