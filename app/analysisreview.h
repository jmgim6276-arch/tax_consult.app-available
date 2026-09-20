#ifndef ANALYSISREVIEW_H
#define ANALYSISREVIEW_H

#include "analysisparameters.h"
#include "financialvalues.h"
#include <QStringList>
#include <QDateTime>
#include <QSharedPointer>
#include <QVector>

// The UI owns a lifetime handle, never the financial model or calculations.
struct AnalysisSnapshot
{
    virtual ~AnalysisSnapshot() {}
};

struct AnalysisDisplayMetric
{
    QString label;
    QString value;
    QString unit;
    QString basis;
    QString source;
    QString unavailableReason;
};

// Display data comes from one completed analysis; exports refer to that snapshot.
struct AnalysisSummary
{
    QString analysisId;
    QString company;
    QString period;
    QString context;
    QDateTime analyzedAt;
    QVector<AnalysisDisplayMetric> metrics;
    FinancialStatementValues balanceValues;
    FinancialStatementValues incomeValues;
    QSharedPointer<const AnalysisSnapshot> snapshot;
    QStringList financialAdvantages;
    QStringList financialRisks;
    QStringList financialActions;
    QString financialConclusion;
    int taxScore = 0;
    QString taxTitle;
    QString taxConclusion;
    QStringList taxAdvantages;
    QStringList taxRisks;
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

#endif
