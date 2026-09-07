#ifndef BUSINESSANALYSISADAPTER_H
#define BUSINESSANALYSISADAPTER_H

#include "analysisparameters.h"

#include <QString>
#include <QStringList>

struct AnalysisValidationResult
{
    bool passed;
    QString message;

    AnalysisValidationResult(bool validationPassed = false,
                             const QString& validationMessage = QString())
        : passed(validationPassed),
          message(validationMessage)
    {
    }
};

struct AnalysisGenerationResult
{
    bool succeeded;
    QString reportPath;
    QString message;

    AnalysisGenerationResult(bool generationSucceeded = false,
                             const QString& generatedReportPath = QString(),
                             const QString& generationMessage = QString())
        : succeeded(generationSucceeded),
          reportPath(generatedReportPath),
          message(generationMessage)
    {
    }
};

class BusinessAnalysisAdapter
{
public:
    virtual ~BusinessAnalysisAdapter()
    {
    }

    virtual AnalysisValidationResult Validate(const QString& moduleId,
                                               const QStringList& filePaths,
                                               const AnalysisParameters& parameters) = 0;
    virtual AnalysisGenerationResult Generate(const QString& moduleId,
                                               const QStringList& filePaths,
                                               const AnalysisParameters& parameters) = 0;
};

BusinessAnalysisAdapter* CreateBusinessAnalysisAdapter();

#endif // BUSINESSANALYSISADAPTER_H
