#ifndef HISTORICALINVOICERENDERER_H
#define HISTORICALINVOICERENDERER_H
#include "invoiceimportcontroller.h"
#include "cwtjbase.h"
class HistoricalInvoiceRenderer {
public:
    static bool Build(const InvoiceAnalysisResult&, ENUM_CWTJ_HY, QString& html, QString& error);
    static bool BuildSpecification(QString specification,const QString& htmlTemplate,QString& html,QString& error);
};
#endif
