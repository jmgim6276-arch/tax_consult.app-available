#ifndef PDFIUMFINANCIALWORKBOOKREADER_H
#define PDFIUMFINANCIALWORKBOOKREADER_H

#include "financialworkbook.h"

class PdfiumFinancialWorkbookReader : public FinancialWorkbookReader
{
public:
    explicit PdfiumFinancialWorkbookReader(const QString& parserPath = QString());

    bool Read(const QString& filePath,
              FinancialWorkbook& workbook,
              QString& errorMessage) override;

private:
    QString ResolveParserPath() const;

private:
    QString m_parserPath;
};

#endif // PDFIUMFINANCIALWORKBOOKREADER_H
