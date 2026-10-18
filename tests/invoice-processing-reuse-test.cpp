#include "calamineprocessworkbookreader.h"
#include "pdfiumfinancialworkbookreader.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QPainter>
#include <QPdfWriter>
#include <QTemporaryDir>
#include <QTextStream>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 2) return 2;
    const QDir fixtures(app.arguments().at(1));
    CalamineProcessWorkbookReader excel;
    FinancialWorkbook workbook;
    QString error;
    if (!excel.Read(fixtures.filePath("purchase.xlsx"), workbook, error))
    { QTextStream(stderr) << error << endl; return 1; }
    const FinancialWorksheet* sheet = workbook.SheetAt(0);
    if (!sheet || sheet->readText(0, 0) != QStringLiteral("发票号码")
        || sheet->readText(1, 0) != "P-001" || sheet->readNumber(1, 7) != 10000)
    { QTextStream(stderr) << "FAIL: generic Excel reader did not preserve invoice cells" << endl; return 1; }
    QTemporaryDir temp;
    if (!temp.isValid()) return 1;
    const QString pdf = temp.filePath("synthetic-text.pdf");
    {
        QPdfWriter writer(pdf);
        writer.setResolution(72);
        QPainter painter(&writer);
        if (!painter.isActive()) return 1;
        painter.setFont(QFont("Arial", 12));
        painter.drawText(20, 30, "Synthetic invoice component test");
        painter.drawText(20, 65, "Amount");
        painter.drawText(180, 65, "12345.67");
        painter.end();
    }
    PdfiumFinancialWorkbookReader reader;
    FinancialWorkbook pdfBook;
    if (!reader.Read(pdf, pdfBook, error))
    { QTextStream(stderr) << error << endl; return 1; }
    bool foundAmount = false;
    for (int index = 0; index < pdfBook.SheetCount(); ++index)
    {
        const FinancialWorksheet* pdfSheet = pdfBook.SheetAt(index);
        for (int row = 0; row < pdfSheet->lastRow(); ++row)
            for (int column = 0; column < pdfSheet->lastColumn(); ++column)
                if (qAbs(pdfSheet->readNumber(row, column) - 12345.67) < 0.001) foundAmount = true;
    }
    if (!foundAmount) { QTextStream(stderr) << "FAIL: PDF text amount was lost" << endl; return 1; }
    const QString invalid = temp.filePath("invalid.pdf");
    QFile invalidFile(invalid);
    invalidFile.open(QIODevice::WriteOnly); invalidFile.write("not a PDF"); invalidFile.close();
    FinancialWorkbook rejected;
    if (reader.Read(invalid, rejected, error) || error.isEmpty()) return 1;
    QTextStream(stdout) << "PASS: existing Excel reader preserves invoice cells; PDF text reader preserves synthetic amount and rejects corrupt PDF. No OFD/OCR/merge/payroll-sending claim." << endl;
    return 0;
}
