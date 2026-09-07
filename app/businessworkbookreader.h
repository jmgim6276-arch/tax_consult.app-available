#ifndef BUSINESSWORKBOOKREADER_H
#define BUSINESSWORKBOOKREADER_H

#include "financialworkbook.h"

#include <memory>

class BusinessWorkbookReader : public FinancialWorkbookReader
{
public:
    BusinessWorkbookReader();

    bool Read(const QString& filePath,
              FinancialWorkbook& workbook,
              QString& errorMessage) override;

private:
    std::unique_ptr<FinancialWorkbookReader> m_excelReader;
    std::unique_ptr<FinancialWorkbookReader> m_pdfReader;
};

#endif // BUSINESSWORKBOOKREADER_H
