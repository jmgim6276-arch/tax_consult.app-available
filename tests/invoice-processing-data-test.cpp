#define main ExistingInvoiceIntegrationMain
#include "u4-invoice-integration.cpp"
#undef main
#include "invoiceprocessingpreview.h"

int main(int argc, char** argv)
{
    const int originalResult = ExistingInvoiceIntegrationMain(argc, argv);
    if (originalResult != 0) return originalResult;
    QCoreApplication app(argc, argv);
    const QDir fixtures(app.arguments().at(1));
    InvoiceAnalysisResult result;
    QString error;
    InvoiceImportController importer;
    if (!importer.ImportAndAnalyze(fixtures.filePath("purchase.xlsx"), fixtures.filePath("sales.xlsx"),
                                  QString(), result, error)) return Fail(error);
    const InvoicePreviewData preview = InvoiceProcessingPreview(result);
    if (preview.purchaseRows.at(0).at(2) != QStringLiteral("匿名供应商")
        || preview.salesRows.at(0).at(2) != QStringLiteral("匿名客户"))
        return Fail(QStringLiteral("预览必须显示真实交易对方，不能显示本企业"));
    if (preview.purchaseRows.at(0).at(5) != "10000.00"
        || preview.purchaseRows.at(0).at(8) != "10600.00"
        || preview.salesRows.at(0).at(5) != "20000.00"
        || preview.salesRows.at(0).at(8) != "21200.00")
        return Fail(QStringLiteral("显示转换改变了原导入金额"));
    QTextStream(stdout) << "PASS: real XLSX counterparties, source amounts and existing report/error regression" << endl;
    return 0;
}
