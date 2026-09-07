#ifndef ANALYSISHELPERS_H
#define ANALYSISHELPERS_H

#include <QString>

namespace LegacyAnalysisHelpers
{
QString excelDateToString(int excelDate);
bool isDigitStr(QString source);
bool isJEStr(QString& source);
void CutDoubleStringTailZero(QString& value);
void WriteLog(const char* message);
}

#endif // ANALYSISHELPERS_H
