#ifndef INVOICEREPORTRENDERER_H
#define INVOICEREPORTRENDERER_H

#include "invoiceimportcontroller.h"

#include <QString>
#include "cwtjbase.h"

class InvoiceReportRenderer
{
public:
    static bool RenderOriginal(const InvoiceAnalysisResult& result, ENUM_CWTJ_HY industry,
                               QString& outputDirectory, QString& errorMessage,
                               const QString& outputRoot = QString());
    static bool Render(const InvoiceAnalysisResult& result,
                       QString& outputDirectory,
                       QString& errorMessage,
                       const QString& outputRoot = QString());
};

#endif // INVOICEREPORTRENDERER_H
