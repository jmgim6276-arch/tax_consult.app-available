#ifndef LEGACYFINANCIALANALYSISENGINE_H
#define LEGACYFINANCIALANALYSISENGINE_H

#include "cwtjbase.h"

#include <QString>

class LegacyFinancialAnalysisEngine
{
public:
    static bool Analyze(const CWBB& report,
                        ENUM_CWTJ_HY industry,
                        CWZT_RESULT& result,
                        QString& errorMessage);
};

#endif // LEGACYFINANCIALANALYSISENGINE_H
