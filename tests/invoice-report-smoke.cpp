#include "invoicereportrenderer.h"
#include <QApplication>
#include <QTextStream>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 2) return 2;
    InvoiceAnalysisResult result;
    result.companyName = QStringLiteral("匿名测试企业");
    result.contextSummary = QStringLiteral("测试参数");
    result.purchase.amount = 10000; result.purchase.taxAmount = 600; result.purchase.totalAmount = 10600;
    result.purchase.invoiceCount = 2; result.purchase.rowCount = 2;
    result.sales.amount = 20000; result.sales.taxAmount = 1200; result.sales.totalAmount = 21200;
    result.sales.invoiceCount = 3; result.sales.rowCount = 3;
    result.purchase.counterparties.insert(QStringLiteral("测试供应商"),10000);
    result.sales.counterparties.insert(QStringLiteral("测试客户"),20000);
    result.purchase.products.insert(QStringLiteral("测试商品"),10000);
    result.sales.products.insert(QStringLiteral("测试商品"),20000);
    result.findings.append(QStringLiteral("测试风险与特殊字符 <>&"));
    result.recommendations.append(QStringLiteral("核对合同和凭证"));
    QString directory, error;
    if (!InvoiceReportRenderer::Render(result,directory,error,app.arguments()[1]))
    { QTextStream(stderr) << error << endl; return 1; }
    QTextStream(stdout) << "PASS: invoice HTML/PPTX generation." << endl;
    return 0;
}
