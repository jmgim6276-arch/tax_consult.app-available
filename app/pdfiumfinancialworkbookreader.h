#ifndef PDFIUMFINANCIALWORKBOOKREADER_H
#define PDFIUMFINANCIALWORKBOOKREADER_H

#include "financialworkbook.h"
#include <QProcessEnvironment>

class PdfiumFinancialWorkbookReader : public FinancialWorkbookReader
{
public:
    explicit PdfiumFinancialWorkbookReader(const QString& parserPath = QString());

    bool Read(const QString& filePath,
              FinancialWorkbook& workbook,
              QString& errorMessage) override;
    bool Read(const QString& filePath, FinancialWorkbook& workbook, QString& errorMessage,
              const QProcessEnvironment& environment, bool& infrastructureFailure);

private:
    QString ResolveParserPath() const;

private:
    QString m_parserPath;
};

#endif // PDFIUMFINANCIALWORKBOOKREADER_H
