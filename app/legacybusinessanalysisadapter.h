#ifndef LEGACYBUSINESSANALYSISADAPTER_H
#define LEGACYBUSINESSANALYSISADAPTER_H

#include "businessanalysisadapter.h"

class LegacyBusinessAnalysisAdapter : public BusinessAnalysisAdapter
{
public:
    explicit LegacyBusinessAnalysisAdapter(const QString& outputRoot = QString());
    ~LegacyBusinessAnalysisAdapter();
    AnalysisValidationResult PreviewInvoices(const QStringList& files) override;

    AnalysisValidationResult Validate(const QString& moduleId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters) override;
    AnalysisGenerationResult Generate(const QString& moduleId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters) override;
    AnalysisReviewResult Review(const QString& moduleId, const QStringList& filePaths,
                                const AnalysisParameters& parameters) override;
    AnalysisGenerationResult Export(const QString& moduleId, const AnalysisExportRequest& request) override;

private:
    class Impl;
    Impl* m_impl;
};

#endif // LEGACYBUSINESSANALYSISADAPTER_H
