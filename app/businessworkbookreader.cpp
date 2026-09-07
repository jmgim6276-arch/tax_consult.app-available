#include "businessworkbookreader.h"

#include "calamineprocessworkbookreader.h"
#include "pdfiumfinancialworkbookreader.h"

#include <QFileInfo>

BusinessWorkbookReader::BusinessWorkbookReader()
    : m_excelReader(new CalamineProcessWorkbookReader()),
      m_pdfReader(new PdfiumFinancialWorkbookReader())
{
}

bool BusinessWorkbookReader::Read(const QString& filePath,
                                  FinancialWorkbook& workbook,
                                  QString& errorMessage)
{
    if (QFileInfo(filePath).suffix().compare(QStringLiteral("pdf"), Qt::CaseInsensitive) == 0)
        return m_pdfReader->Read(filePath, workbook, errorMessage);
    return m_excelReader->Read(filePath, workbook, errorMessage);
}
