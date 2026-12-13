#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDataStream>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include "invoiceimportcontroller.h"
#include "reportinvoicebatch.h"
#ifdef INVOICE_POLICY_AVAILABLE
#include "invoiceheaderpolicy.h"
#endif

int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);const auto args=app.arguments();QTextStream output(stdout);output.setCodec("UTF-8");
#ifdef INVOICE_POLICY_AVAILABLE
    if(args.size()==2&&args[1]=="--policy"){
        output<<QJsonDocument(InvoiceHeaderPolicy::ToJson()).toJson(QJsonDocument::Compact);return 0;
    }
#endif
    if(args.size()==3 && args[1]=="--volume"){
        InvoiceImportController importer;
        InvoiceAnalysisResult original, batch;
        QString error;
        const bool single=importer.ImportAndAnalyze(args[2],QString(),QString(),original,error);
        ReportInvoiceBatch::Evidence imported;
        const bool integrated=ReportInvoiceBatch::Read({args[2]}, {},QString(),[]{return true;},batch,error,&imported);
        InvoiceRecord row;
        row.digitalNumber="synthetic";row.amount=1;
        QVector<InvoiceRecord> overlap;
        ReportInvoiceBatch::Evidence audit;
        const bool repeated=ReportInvoiceBatch::Merge({QVector<InvoiceRecord>(200001,row),{row}},overlap,audit,error);
        InvoiceAnalysisResult complete;
        const bool noBusinessLimit=importer.AnalyzeRecords(overlap,{},QString(),complete,error);
        const QJsonObject response{{"single",single},{"batch",integrated},{"rows",original.purchase.rowCount},
            {"total",original.purchase.totalAmount},{"tax",original.purchase.taxAmount},{"unique",original.purchase.invoiceCount},
            {"batchRows",batch.purchase.rowCount},{"batchTotal",batch.purchase.totalAmount},{"sourceRows",imported.sourceRows},
            {"dedup",repeated && audit.duplicateRows==1},{"aboveOldLimit",noBusinessLimit && complete.purchase.amount==200001}};
        output<<QJsonDocument(response).toJson(QJsonDocument::Compact);return 0;
    }
    if(args.size()!=2)return 2;
    InvoiceImportController importer;QVector<InvoiceRecord> rows;QString error;
    const bool ok=importer.ImportFile(args[1],rows,error);QJsonArray ids;QByteArray bytes;
    QDataStream s(&bytes,QIODevice::WriteOnly);s.setVersion(QDataStream::Qt_5_9);
    for(const auto& r:rows){ids.append(r.invoiceNumber);
        s<<r.invoiceCode<<r.invoiceNumber<<r.digitalNumber<<r.sellerTaxId<<r.sellerName<<r.buyerTaxId<<r.buyerName
         <<r.issueDate<<r.taxClassCode<<r.businessType<<r.productName<<r.specification<<r.unit<<r.quantity<<r.unitPrice
         <<r.rawQuantity<<r.rawUnitPrice<<r.rawTaxRate<<r.amount<<r.taxRate<<r.taxAmount<<r.totalAmount
         <<r.source<<r.invoiceType<<r.status<<r.positive<<r.riskLevel<<r.issuer<<r.remarks;
    }
    QJsonObject result{{"ok",ok},{"rows",rows.size()},{"ids",ids},{"error",error},
        {"recordsSha256",QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex())}};
    output<<QJsonDocument(result).toJson(QJsonDocument::Compact);return 0;
}
