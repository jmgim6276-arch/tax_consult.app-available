#ifndef ANALYSISREVIEW_H
#define ANALYSISREVIEW_H

#include "analysisparameters.h"
#include <QStringList>
#include <QVector>

struct AnalysisDashboardValue
{
    QString label;
    double value = 0.0;
    bool percentage = false;
    AnalysisDashboardValue() = default;
    AnalysisDashboardValue(const QString& name, double amount, bool isPercentage)
        : label(name), value(amount), percentage(isPercentage) {}
};

struct InvoicePreviewData
{
    int purchaseCount = 0;
    int salesCount = 0;
    QVector<QStringList> purchaseRows;
    QVector<QStringList> salesRows;
};

// Display data comes from one completed analysis; exports refer to that snapshot.
struct AnalysisSummary
{
    QString analysisId;
    QString company;
    QString period;
    QString context;
    QStringList financialAdvantages;
    QStringList financialRisks;
    QStringList financialActions;
    QString financialConclusion;
    int taxScore = 0;
    QString taxTitle;
    QString taxConclusion;
    QStringList taxAdvantages;
    QStringList taxRisks;
    QString dashboardAmountUnit;
    QVector<AnalysisDashboardValue> dashboardValues;
};

struct AnalysisReviewResult
{
    bool succeeded = false;
    AnalysisSummary summary;
    QString message;
};

struct AnalysisExportRequest
{
    QString analysisId;
    QString reportType;
    QString format;
    ReportAppearance appearance;
};

Q_DECLARE_METATYPE(AnalysisSummary)
Q_DECLARE_METATYPE(AnalysisExportRequest)
Q_DECLARE_METATYPE(InvoicePreviewData)

#endif
