#include "app/businessworkbookreader.h"
#include "app/calamineprocessworkbookreader.h"
#include "app/invoiceimportcontroller.h"
#include "app/invoicereportrenderer.h"
#include "parsecwtj.h"

#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QPainter>
#include <QPdfWriter>
#include <QTextStream>

#include <vector>

QDateTime g_timeStart = QDateTime::currentDateTime();

namespace
{
int Fail(const QString& message, int code)
{
    QTextStream(stderr) << "FAIL: " << message << endl;
    return code;
}

bool SheetContains(const FinancialWorksheet& sheet, const QString& text)
{
    for (int row = 0; row < sheet.lastRow(); ++row)
    {
        for (int column = 0; column < sheet.lastColumn(); ++column)
        {
            if (sheet.readText(row, column).contains(text))
                return true;
        }
    }
    return false;
}

QString PrintableCell(const FinancialWorksheet& sheet, int row, int column)
{
    if (sheet.cellType(row, column) == FinancialCellNumber)
        return QString::number(sheet.readNumber(row, column), 'f', 2);
    return sheet.readText(row, column);
}

bool CreateTextFinancialPdf(const FinancialWorkbook& source,
                            const QString& pdfPath,
                            QString& errorMessage)
{
    QVector<const FinancialWorksheet*> statements;
    for (int index = 0; index < source.SheetCount(); ++index)
    {
        const FinancialWorksheet* sheet = source.SheetAt(index);
        if (!sheet)
            continue;
        const bool balance = SheetContains(*sheet, QStringLiteral("资产负债表"))
                || (SheetContains(*sheet, QStringLiteral("流动资产"))
                    && SheetContains(*sheet, QStringLiteral("流动负债")));
        const bool income = SheetContains(*sheet, QStringLiteral("利润表"))
                || SheetContains(*sheet, QStringLiteral("损益表"))
                || (SheetContains(*sheet, QStringLiteral("营业收入"))
                    && SheetContains(*sheet, QStringLiteral("净利润")));
        if (balance || income)
            statements.append(sheet);
    }
    if (statements.count() < 2)
    {
        errorMessage = QStringLiteral("样本工作簿未找到资产负债表和利润表");
        return false;
    }

    QPdfWriter writer(pdfPath);
    writer.setResolution(72);
    writer.setPageSize(QPagedPaintDevice::A2);
    writer.setTitle(QStringLiteral("文本型财务报表解析回归样本"));
    QPainter painter(&writer);
    if (!painter.isActive())
    {
        errorMessage = QStringLiteral("无法创建财务 PDF 回归样本");
        return false;
    }
    painter.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 7));
    for (int statementIndex = 0; statementIndex < statements.count(); ++statementIndex)
    {
        if (statementIndex > 0)
            writer.newPage();
        const FinancialWorksheet& sheet = *statements.at(statementIndex);
        const int columnWidth = qMax(80, qMin(145, 1120 / qMax(1, sheet.lastColumn())));
        const int rowHeight = qMax(13, qMin(20, 1560 / qMax(1, sheet.lastRow())));
        for (int row = 0; row < sheet.lastRow(); ++row)
        {
            for (int column = 0; column < sheet.lastColumn(); ++column)
            {
                const QString value = PrintableCell(sheet, row, column).trimmed();
                if (value.isEmpty())
                    continue;
                const QRect cell(24 + column * columnWidth, 24 + row * rowHeight,
                                 columnWidth - 6, rowHeight);
                const bool numeric = sheet.cellType(row, column) == FinancialCellNumber;
                painter.drawText(cell, numeric ? (Qt::AlignRight | Qt::AlignVCenter)
                                               : (Qt::AlignLeft | Qt::AlignVCenter), value);
            }
        }
    }
    painter.end();
    if (!QFileInfo(pdfPath).isFile() || QFileInfo(pdfPath).size() == 0)
    {
        errorMessage = QStringLiteral("财务 PDF 回归样本为空");
        return false;
    }
    return true;
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    const QStringList arguments = application.arguments();
    if (arguments.count() != 8)
        return Fail(QStringLiteral("expected <workbook> <purchase> <sales> <excel-parser> <pdf-parser> <pdfium> <output-root>"), 1);

    for (int index = 1; index < arguments.count(); ++index)
    {
        if (index != 7 && !QFileInfo(arguments.at(index)).isFile())
            return Fail(QStringLiteral("required input or worker is missing"), 2);
    }
    if (!QDir().mkpath(arguments.at(7)))
        return Fail(QStringLiteral("output root cannot be created"), 2);

    // Worker configuration is read with QString::fromLocal8Bit on Windows.
    qputenv("SYY_EXCEL_PARSER_PATH", QFileInfo(arguments.at(4)).absoluteFilePath().toLocal8Bit());
    qputenv("SYY_PDF_PARSER_PATH", QFileInfo(arguments.at(5)).absoluteFilePath().toLocal8Bit());
    qputenv("SYY_PDFIUM_PATH", QFileInfo(arguments.at(6)).absoluteFilePath().toLocal8Bit());

    CalamineProcessWorkbookReader excelReader(arguments.at(4));
    FinancialWorkbook source;
    QString error;
    if (!excelReader.Read(arguments.at(1), source, error))
        return Fail(error, 3);

    const QString pdfPath = QDir(arguments.at(7)).filePath(QStringLiteral("财务报表-文本型回归样本.pdf"));
    if (!CreateTextFinancialPdf(source, pdfPath, error))
        return Fail(error, 4);

    BusinessWorkbookReader businessReader;
    std::vector<QString> financialPaths;
    financialPaths.push_back(pdfPath);
    std::vector<CWBB> reports;
    if (!ParseCWTJ::ParseSelectFiles(financialPaths, reports, error, businessReader))
    {
        error.replace(arguments.at(1), QStringLiteral("<workbook>"));
        return Fail(error, 5);
    }
    if (reports.size() != 1 || reports.front().zcfzb.isEmpty() || reports.front().lrb.isEmpty())
        return Fail(QStringLiteral("文本型 PDF 未还原成完整财务报表"), 6);

    InvoiceImportController invoiceController;
    InvoiceAnalysisResult invoiceResult;
    if (!invoiceController.ImportAndAnalyze(
            arguments.at(2), arguments.at(3),
            QStringLiteral("分析参数：软件与互联网 / 小规模纳税人 / 小微企业 / 城区"),
            invoiceResult, error))
        return Fail(error, 7);
    if (invoiceResult.purchaseRecords.isEmpty() || invoiceResult.salesRecords.isEmpty()
            || invoiceResult.purchase.invoiceCount <= 0 || invoiceResult.sales.invoiceCount <= 0)
        return Fail(QStringLiteral("进销项发票未形成有效业务模型"), 8);

    QString invoiceOutput;
    if (!InvoiceReportRenderer::Render(invoiceResult, invoiceOutput, error, arguments.at(7)))
        return Fail(error, 9);
    const QString invoiceHtml = QDir(invoiceOutput).filePath(QStringLiteral("发票分析报告.html"));
    const QString invoicePptx = QDir(invoiceOutput).filePath(QStringLiteral("发票分析报告.pptx"));
    QFile htmlFile(invoiceHtml);
    if (!htmlFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return Fail(QStringLiteral("发票 HTML 报告不存在"), 10);
    const QString html = QString::fromUtf8(htmlFile.readAll());
    if (!html.contains(QStringLiteral("交易对手集中度"))
            || !html.contains(QStringLiteral("不构成会计、税务或法律结论"))
            || !QFileInfo(invoicePptx).isFile() || QFileInfo(invoicePptx).size() == 0)
        return Fail(QStringLiteral("发票报告内容或 PPTX 输出不完整"), 11);

    QTextStream(stdout) << "PASS: text PDF -> financial workbook and purchase/sales Excel -> native invoice report." << endl;
    QTextStream(stdout) << "ARTIFACT: " << QFileInfo(pdfPath).absoluteFilePath() << endl;
    QTextStream(stdout) << "ARTIFACT: " << QFileInfo(invoicePptx).absoluteFilePath() << endl;
    return 0;
}
