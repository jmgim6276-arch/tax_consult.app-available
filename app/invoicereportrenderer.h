#ifndef INVOICEREPORTRENDERER_H
#define INVOICEREPORTRENDERER_H

#include "invoiceimportcontroller.h"

#include <QString>

class InvoiceReportRenderer
{
public:
    static bool Render(const InvoiceAnalysisResult& result,
                       QString& outputDirectory,
                       QString& errorMessage,
                       const QString& outputRoot = QString());
};

#endif // INVOICEREPORTRENDERER_H
