#ifndef CALAMINEPROCESSWORKBOOKREADER_H
#define CALAMINEPROCESSWORKBOOKREADER_H

#include "financialworkbook.h"

class CalamineProcessWorkbookReader : public FinancialWorkbookReader
{
public:
    explicit CalamineProcessWorkbookReader(const QString& parserPath = QString());

    bool ResourceLimited() const override { return m_resourceLimited; }
    bool Read(const QString& filePath,
              FinancialWorkbook& workbook,
              QString& errorMessage) override;

private:
    QString ResolveParserPath() const;

private:
    QString m_parserPath;
    bool m_resourceLimited = false;
};

#endif // CALAMINEPROCESSWORKBOOKREADER_H
