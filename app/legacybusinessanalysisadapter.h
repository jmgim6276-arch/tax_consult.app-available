#ifndef LEGACYBUSINESSANALYSISADAPTER_H
#define LEGACYBUSINESSANALYSISADAPTER_H

#include "businessanalysisadapter.h"

class LegacyBusinessAnalysisAdapter : public BusinessAnalysisAdapter
{
public:
    LegacyBusinessAnalysisAdapter();
    ~LegacyBusinessAnalysisAdapter();

    AnalysisValidationResult Validate(const QString& moduleId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters) override;
    AnalysisGenerationResult Generate(const QString& moduleId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters) override;

private:
    class Impl;
    Impl* m_impl;
};

#endif // LEGACYBUSINESSANALYSISADAPTER_H
