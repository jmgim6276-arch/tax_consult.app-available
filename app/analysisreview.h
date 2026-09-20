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
    QString id;
    QString label;
    QString value;
    QString unit;
    QString basis;
    QString source;
    QString unavailableReason;
};

struct AnalysisDetailRow
{
    QString id;
    QString label;
    QString group;
    QString originalItem;
    QString previousValue;
    QString currentValue;
    QString previousSource;
    QString currentSource;
    QString difference;
    QString changeRate;
    QString changeReason;
};

struct AnalysisDetailSection
{
    QString id;
    QString title;
    QString period;
    QString unit;
    QString previousColumn;
    QString currentColumn;
    QString comparisonBasis;
    QVector<AnalysisDetailRow> rows;
};

struct AnalysisEvidenceLink
{
    QString targetId;
    QString label;
    QString values;
};

struct AnalysisFinding
{
    QString id;
    QString ruleId;
    QString kind;
    QString title;
    QString explanation;
    QString period;
    QString context;
    QString calculation;
    QString behaviorSource;
    QString approvalStatus;
    QString approvalGap;
    QVector<AnalysisEvidenceLink> evidence;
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
    QVector<AnalysisDetailSection> balanceDetails;
    QVector<AnalysisDetailSection> incomeDetails;
    QVector<AnalysisFinding> financialFindings;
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
