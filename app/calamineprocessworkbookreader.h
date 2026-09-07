#ifndef CALAMINEPROCESSWORKBOOKREADER_H
#define CALAMINEPROCESSWORKBOOKREADER_H

#include "financialworkbook.h"

class CalamineProcessWorkbookReader : public FinancialWorkbookReader
{
public:
    explicit CalamineProcessWorkbookReader(const QString& parserPath = QString());

    bool Read(const QString& filePath,
              FinancialWorkbook& workbook,
              QString& errorMessage) override;

private:
    QString ResolveParserPath() const;

private:
    QString m_parserPath;
};

#endif // CALAMINEPROCESSWORKBOOKREADER_H
