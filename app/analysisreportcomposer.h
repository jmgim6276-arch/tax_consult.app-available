#ifndef ANALYSISREPORTCOMPOSER_H
#define ANALYSISREPORTCOMPOSER_H

#include "cwtjbase.h"

#include <QString>
#include <QVector>

struct ReportComparisonRow
{
    QString label;
    double previousValue;
    double currentValue;
    bool hasChangeRate;
    double changeRate;
    QString assessment;
};

struct ReportMetric
{
    QString label;
    QString formula;
    bool hasValue;
    double value;
    QString assessment;
};

struct AnalysisReportDocument
{
    QString company;
    QString period;
    QString contextSummary;
    QString amountUnit;
    QString previousBalanceLabel;
    QString currentBalanceLabel;
    QString previousIncomeLabel;
    QString currentIncomeLabel;
    QString assetSectionTitle;
    QString liabilitySectionTitle;
    QString equitySectionTitle;
    QVector<ReportComparisonRow> assetRows;
    QVector<ReportComparisonRow> liabilityRows;
    QVector<ReportComparisonRow> equityRows;
    QVector<ReportComparisonRow> incomeRows;
    QVector<ReportComparisonRow> expenseRows;
    QVector<ReportMetric> financialMetrics;
    CWZT_RESULT financialResult;
    SWFX_RESULT taxResult;
};

class AnalysisReportComposer
{
public:
    static AnalysisReportDocument Compose(const CWBB& report,
                                          const CWZT_RESULT& financialResult,
                                          const SWFX_RESULT& taxResult,
                                          const QString& contextSummary);
};

#endif // ANALYSISREPORTCOMPOSER_H
