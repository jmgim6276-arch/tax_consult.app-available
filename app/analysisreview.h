#ifndef ANALYSISREVIEW_H
#define ANALYSISREVIEW_H

#include "analysisparameters.h"
#include <QStringList>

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
