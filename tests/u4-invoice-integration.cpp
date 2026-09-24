#include "invoiceimportcontroller.h"
#include "invoicereportrenderer.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>

namespace {
int Fail(const QString& message)
{
    QTextStream(stderr) << "FAIL: " << message << endl;
    return 1;
}
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 3) return Fail(QStringLiteral("Expected fixture and output directories"));
    const QDir fixtures(app.arguments().at(1));
    const QString outputRoot = app.arguments().at(2);
    InvoiceImportController importer;
    InvoiceAnalysisResult result;
    QString error;
    const QString purchase = fixtures.filePath(QStringLiteral("purchase.xlsx"));
    const QString sales = fixtures.filePath(QStringLiteral("sales.xlsx"));
    if (!importer.ImportAndAnalyze(purchase, sales, QStringLiteral("匿名测试参数"), result, error))
        return Fail(error);
    if (result.companyName != QStringLiteral("匿名测试企业")
            || result.purchase.invoiceCount != 1 || result.sales.invoiceCount != 1
            || qAbs(result.purchase.amount - 10000) > 0.01
            || qAbs(result.sales.amount - 20000) > 0.01)
        return Fail(QStringLiteral("真实 Excel 导入摘要与匿名输入不一致"));

    QString outputDirectory;
    if (!InvoiceReportRenderer::Render(result, outputDirectory, error, outputRoot))
        return Fail(error);
    const QDir output(outputDirectory);
    const QString htmlPath = output.filePath(QStringLiteral("发票分析报告.html"));
    const QString pptxPath = output.filePath(QStringLiteral("发票分析报告.pptx"));
    if (!QFileInfo(htmlPath).isFile() || !QFileInfo(pptxPath).isFile())
        return Fail(QStringLiteral("成功导入后缺少真实 HTML/PPTX 输出"));
    QFile html(htmlPath);
    if (!html.open(QIODevice::ReadOnly)
            || !QString::fromUtf8(html.readAll()).contains(QStringLiteral("匿名测试企业")))
        return Fail(QStringLiteral("HTML 未写入真实分析企业"));
    QString unwritableDirectory;
    error.clear();
    if (InvoiceReportRenderer::Render(result, unwritableDirectory, error, purchase)
            || error.isEmpty() || !unwritableDirectory.isEmpty())
        return Fail(QStringLiteral("输出目录不可写时错误显示成功"));

    if (importer.ImportAndAnalyze(purchase, fixtures.filePath(QStringLiteral("missing-header.xlsx")),
                                  QString(), result, error) || error.isEmpty())
        return Fail(QStringLiteral("字段缺失未被拒绝"));
    if (importer.ImportAndAnalyze(purchase, fixtures.filePath(QStringLiteral("mismatch-sales.xlsx")),
                                  QString(), result, error) || !error.contains(QStringLiteral("识别号不一致")))
        return Fail(QStringLiteral("企业识别号冲突未被拒绝"));
    if (importer.ImportAndAnalyze(purchase, fixtures.filePath(QStringLiteral("corrupt.xlsx")),
                                  QString(), result, error) || error.isEmpty())
        return Fail(QStringLiteral("损坏文件未被拒绝"));
    if (importer.ImportAndAnalyze(purchase, fixtures.filePath(QStringLiteral("missing.xlsx")),
                                  QString(), result, error) || error.isEmpty())
        return Fail(QStringLiteral("不存在的文件未被拒绝"));

    QTextStream(stdout) << "PASS: anonymous XLSX import, source amounts, HTML/PPTX files, missing header, "
                        << "company mismatch, corrupt and missing file" << endl;
    return 0;
}
