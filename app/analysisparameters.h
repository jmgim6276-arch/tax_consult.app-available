#ifndef ANALYSISPARAMETERS_H
#define ANALYSISPARAMETERS_H

#include <QList>
#include <QMetaType>
#include <QString>

struct AnalysisParameterOption
{
    QString value;
    QString label;

    AnalysisParameterOption()
    {
    }

    AnalysisParameterOption(const QString& optionValue, const QString& optionLabel)
        : value(optionValue),
          label(optionLabel)
    {
    }
};

QList<AnalysisParameterOption> AnalysisIndustryOptions();
QList<AnalysisParameterOption> AnalysisTaxpayerTypeOptions();
QList<AnalysisParameterOption> AnalysisEnterpriseSizeOptions();
QList<AnalysisParameterOption> AnalysisRegionOptions();
QList<AnalysisParameterOption> FinancialHtmlThemeOptions();
QList<AnalysisParameterOption> PresentationThemeOptions();

struct ReportAppearance
{
    QString financialHtmlTheme = QStringLiteral("random");
    QString taxHtmlTheme = QStringLiteral("random");
    // Empty values use the program configuration (or the generic PPT mode).
    QString pptTheme; // Shared fixed-template preference, independent of HTML.
    QString financialPptTheme;
    QString taxPptTheme;
};

struct ReportOutputSelection
{
    bool financial = true;
    bool tax = true;
    bool html = true;
    bool pptx = true;
};

struct AnalysisParameters
{
    QString industry;
    QString taxpayerType;
    QString enterpriseSize;
    QString region;
    ReportAppearance reportAppearance;

    bool IsComplete() const;
    QString Summary(const QString& separator = QStringLiteral("｜")) const;

    bool operator==(const AnalysisParameters& other) const;
    bool operator!=(const AnalysisParameters& other) const;
};

Q_DECLARE_METATYPE(AnalysisParameters)

#endif // ANALYSISPARAMETERS_H
