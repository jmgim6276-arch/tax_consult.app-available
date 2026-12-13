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
    QString invoiceWarning;
};

struct FinancialPreviewData
{
    QString company;
    QString period;
    QString amountUnit;
    QVector<AnalysisDashboardValue> values;
};

inline QString AnalysisDisplayCompany(const QString& company, bool hidden)
{
    if (!hidden || company.isEmpty()) return company;
    const QVector<uint> characters = company.toUcs4();
    if (characters.size() <= 2) return QString(characters.size(), QLatin1Char('*'));
    const int prefix = characters.size() > 6 ? 2 : 1;
    const int suffix = characters.size() > 6 ? 4 : 1;
    return QString::fromUcs4(characters.constData(), prefix) + QStringLiteral("******")
        + QString::fromUcs4(characters.constData() + characters.size() - suffix, suffix);
}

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
    QStringList financialAdvantageDetails;
    QStringList financialRiskDetails;
    QStringList financialActionDetails;
    QString financialConclusion;
    int taxScore = 0;
    QString taxTitle;
    QString taxConclusion;
    QStringList taxAdvantages;
    QStringList taxRisks;
    QStringList taxAdvantageDetails;
    QStringList taxRiskDetails;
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
    bool hideCompanyName = true;
};

Q_DECLARE_METATYPE(AnalysisSummary)
Q_DECLARE_METATYPE(AnalysisExportRequest)
Q_DECLARE_METATYPE(InvoicePreviewData)
Q_DECLARE_METATYPE(FinancialPreviewData)

#endif
