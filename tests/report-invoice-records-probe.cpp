#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDataStream>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTextStream>
#include "invoiceimportcontroller.h"
#include "reportinvoicebatch.h"

static void Record(QDataStream& s,const InvoiceRecord& r){
    s<<r.invoiceCode<<r.invoiceNumber<<r.digitalNumber<<r.sellerTaxId<<r.sellerName<<r.buyerTaxId<<r.buyerName
     <<r.issueDate<<r.taxClassCode<<r.businessType<<r.productName<<r.specification<<r.unit<<r.quantity<<r.unitPrice
     <<r.rawQuantity<<r.rawUnitPrice<<r.rawTaxRate<<r.amount<<r.taxRate<<r.taxAmount<<r.totalAmount
     <<r.source<<r.invoiceType<<r.status<<r.positive<<r.riskLevel<<r.issuer<<r.remarks;
}
static void Summary(QDataStream& s,const InvoiceDirectionSummary& r){
    s<<r.rowCount<<r.invoiceCount<<r.negativeCount<<r.voidCount<<r.riskCount<<r.exceptionRowCount
     <<r.amount<<r.taxAmount<<r.totalAmount<<r.counterparties<<r.products;
}
static QString Fingerprint(const InvoiceAnalysisResult& r,const QString& error,bool ok){
    QByteArray bytes;QDataStream s(&bytes,QIODevice::WriteOnly);s.setVersion(QDataStream::Qt_5_9);
    s<<ok<<error<<r.companyName<<r.contextSummary<<r.purchaseRecords.size()<<r.salesRecords.size();
    for(const auto& row:r.purchaseRecords)Record(s,row);for(const auto& row:r.salesRecords)Record(s,row);
    Summary(s,r.purchase);Summary(s,r.sales);s<<r.findings<<r.recommendations;
    return QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());
}
int main(int argc,char** argv){
    QCoreApplication app(argc,argv);const auto args=app.arguments();if(args.size()!=3&&args.size()!=4)return 2;
    const QList<QPair<QString,QString>> inputs{{args[1],args[2]},{args[1],QString()},{QString(),args[2]},
        {QString(),QString()},{args[2],args[1]},{args[1]+".missing",args[2]}};
    QJsonArray evidence;InvoiceImportController importer;
    for(int i=0;i<inputs.size();++i){
        InvoiceAnalysisResult original;QString error;
        const bool ok=importer.ImportAndAnalyze(inputs[i].first,inputs[i].second,"baseline-context",original,error);
        const QString expected=Fingerprint(original,error,ok);
        QJsonObject entry{{"case",i},{"passed",ok},{"fingerprint",expected}};
#ifdef VERIFY_RECORDS
        QVector<InvoiceRecord> purchase,sales;QString loadError;
        const bool loaded=(inputs[i].first.isEmpty()||importer.ImportFile(inputs[i].first,purchase,loadError))
            &&(inputs[i].second.isEmpty()||importer.ImportFile(inputs[i].second,sales,loadError));
        if(loaded){
            InvoiceAnalysisResult combined;QString combinedError;
            const bool analyzed=importer.AnalyzeRecords(purchase,sales,"baseline-context",combined,combinedError);
            if(Fingerprint(combined,combinedError,analyzed)!=expected)return 10+i;
            InvoiceAnalysisResult alias;alias.purchaseRecords=purchase;alias.salesRecords=sales;
            QString aliasError;const bool aliasOk=importer.AnalyzeRecords(alias.purchaseRecords,alias.salesRecords,"baseline-context",alias,aliasError);
            if(Fingerprint(alias,aliasError,aliasOk)!=expected)return 20+i;
            entry["recordsAndAliasMatch"]=true;
        }
#endif
        evidence.append(entry);
    }
#ifdef VERIFY_RECORDS
    InvoiceRecord row;row.digitalNumber="synthetic-invoice";row.buyerTaxId="synthetic-buyer";row.sellerTaxId="synthetic-seller";
    row.issueDate="2026-09-01";row.productName="item-a";row.amount=-12.50;row.taxAmount=-0.75;row.totalAmount=-13.25;
    InvoiceRecord second=row;second.productName="item-b";second.amount=0;
    QVector<InvoiceRecord> merged;ReportInvoiceBatch::Evidence audit;QString mergeError;
    if(!ReportInvoiceBatch::Merge({{row,row},{row,row,second}},merged,audit,mergeError)
            ||merged.size()!=3||audit.duplicateRows!=2||merged[0].amount!=-12.50||merged[2].productName!="item-b")return 30;
    second.buyerTaxId="different-company";
    if(ReportInvoiceBatch::Merge({{row},{second}},merged,audit,mergeError)||!merged.isEmpty())return 31;
    InvoiceRecord revised=row;revised.amount=99;
    if(ReportInvoiceBatch::Merge({{row},{revised}},merged,audit,mergeError)||!merged.isEmpty())return 33;
    revised=row;revised.status="changed-status";
    if(ReportInvoiceBatch::Merge({{row},{revised}},merged,audit,mergeError)||!merged.isEmpty())return 34;
    revised=row;revised.quantity=20;
    if(ReportInvoiceBatch::Merge({{row},{revised}},merged,audit,mergeError)||!merged.isEmpty())return 35;
    // Legitimate two-price lines within one file and subset re-exports survive.
    revised=row;revised.amount=99;
    if(!ReportInvoiceBatch::Merge({{row,revised},{row}},merged,audit,mergeError)||merged.size()!=2)return 36;
    InvoiceAnalysisResult mismatch;QString mismatchError;
    if(importer.AnalyzeRecords({row},{second},QString(),mismatch,mismatchError)
            ||!mismatchError.contains(QStringLiteral("识别号不一致"))||!mismatch.purchaseRecords.isEmpty())return 32;
    if(args.size()==4){
        InvoiceAnalysisResult batch;QString error;
        if(ReportInvoiceBatch::Read({args[3]+"/mixed.xlsx"},{args[3]+"/sales.xlsx"},QString(),[]{return true;},batch,error)
                ||!batch.purchaseRecords.isEmpty()||!error.contains(QStringLiteral("不同企业")))return 37;
        if(!ReportInvoiceBatch::Read({args[3]+"/same-subject.xlsx"},{args[3]+"/sales.xlsx"},QString(),[]{return true;},batch,error)
                ||batch.purchaseRecords.size()!=2||batch.salesRecords.size()!=1)return 38;
    }
#endif
    QTextStream(stdout)<<QJsonDocument(evidence).toJson();return 0;
}
