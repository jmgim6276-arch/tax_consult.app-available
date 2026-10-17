#include "legacybusinessanalysisadapter.h"
#include <QApplication>
#include <QDir>
#include <QDebug>
int main(int argc, char** argv) {
    QApplication application(argc, argv);
    if (application.arguments().size() != 3) return 2;
    qputenv("SYY_EXCEL_PARSER_PATH", application.arguments().at(2).toLocal8Bit());
    LegacyBusinessAnalysisAdapter adapter;
    AnalysisParameters parameters;
    parameters.industry = "manufacturing";
    parameters.taxpayerType = "general";
    parameters.enterpriseSize = "small-micro";
    parameters.region = "urban";
    const QDir fixtures(application.arguments().at(1));
    const auto result = adapter.Validate("purchase-sales-invoices", {fixtures.filePath("purchase.xlsx"), fixtures.filePath("sales.xlsx")}, parameters);
    if (!result.passed) { qCritical() << result.message; return 1; }
    if (result.invoicePreview.purchaseRows.size() != 1 || result.invoicePreview.salesRows.size() != 1) return 1;
    const auto purchase = result.invoicePreview.purchaseRows.first();
    const auto sales = result.invoicePreview.salesRows.first();
    if (purchase.at(2) != QStringLiteral("匿名供应商") || sales.at(2) != QStringLiteral("匿名客户") || purchase.at(5) != "10000.00" || sales.at(5) != "20000.00") return 1;
    const auto invalid = adapter.Validate("purchase-sales-invoices", {fixtures.filePath("purchase.xlsx"), fixtures.filePath("missing-header.xlsx")}, parameters);
    if (invalid.passed || !invalid.invoicePreview.purchaseRows.isEmpty()) return 1;
    qInfo("PASS: actual adapter counterparty mapping, original amounts and invalid-source isolation");
    return 0;
}
