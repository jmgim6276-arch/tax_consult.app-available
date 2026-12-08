#ifndef ANALYSISHELPERS_H
#define ANALYSISHELPERS_H

#include <QString>

namespace LegacyAnalysisHelpers
{
QString excelDateToString(int excelDate);
bool isDigitStr(QString source);
bool isJEStr(QString& source);
void CutDoubleStringTailZero(QString& value);
enum class ImportEvent {
    BalanceMissingIssuer, BalanceMissingAssets, BalanceMissingLiabilities,
    BalanceMissingClosing, BalanceMissingOpening, IncomeMissingAmounts, IncomeMissingHeading,
    AnnualIncome, InterimIncome, IncomeMissingCurrent, IncomeMissingPrevious
};
void WriteLog(ImportEvent event);
}

#endif // ANALYSISHELPERS_H
