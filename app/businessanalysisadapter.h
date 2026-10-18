#ifndef BUSINESSANALYSISADAPTER_H
#define BUSINESSANALYSISADAPTER_H

#include "analysisparameters.h"
#include "analysisreview.h"

#include <QString>
#include <QStringList>

struct AnalysisValidationResult
{
    bool passed;
    QString message;
    InvoicePreviewData invoicePreview;
    FinancialPreviewData financialPreview;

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
    virtual AnalysisValidationResult PreviewInvoices(const QStringList&)
    {
        return AnalysisValidationResult(false, QStringLiteral("当前程序未接入发票文件预览，请使用业务版本"));
    }
    virtual AnalysisGenerationResult Generate(const QString& moduleId,
                                               const QStringList& filePaths,
                                               const AnalysisParameters& parameters) = 0;

    virtual AnalysisReviewResult Review(const QString&,
                                        const QStringList&,
                                        const AnalysisParameters&)
    {
        AnalysisReviewResult result;
        result.message = QStringLiteral("当前程序未接入分析结果页，请使用业务版本");
        return result;
    }
    virtual AnalysisGenerationResult Export(const QString&, const AnalysisExportRequest&)
    {
        return AnalysisGenerationResult(false, QString(), QStringLiteral("当前程序未接入报告导出"));
    }
};

BusinessAnalysisAdapter* CreateBusinessAnalysisAdapter();

#endif // BUSINESSANALYSISADAPTER_H
