#ifndef REPORTINVOICEBATCH_H
#define REPORTINVOICEBATCH_H
#include "invoiceimportcontroller.h"
#include <QCryptographicHash>
#include <QDataStream>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>
#include <functional>

// Private report-center combination policy. The public invoice controller
// continues to own all analysis, monetary calculations and report findings.
class ReportInvoiceBatch {
    static QString Normalize(QString value){value.remove(QRegularExpression("[\\s()（）]"));return value.toLower();}
    static QByteArray Key(const InvoiceRecord& r){
        QByteArray bytes;QDataStream s(&bytes,QIODevice::WriteOnly);s.setVersion(QDataStream::Qt_5_9);
        s<<r.invoiceCode<<r.invoiceNumber<<r.digitalNumber<<r.sellerTaxId<<r.sellerName<<r.buyerTaxId<<r.buyerName
         <<r.issueDate<<r.taxClassCode<<r.businessType<<r.productName<<r.specification<<r.unit<<r.quantity<<r.unitPrice
         <<r.rawQuantity<<r.rawUnitPrice<<r.rawTaxRate<<r.amount<<r.taxRate<<r.taxAmount<<r.totalAmount
         <<r.source<<r.invoiceType<<r.status<<r.positive<<r.riskLevel<<r.issuer<<r.remarks;
        return QCryptographicHash::hash(bytes,QCryptographicHash::Sha256);
    }
public:
    struct Evidence{int sourceRows=0,duplicateRows=0;QStringList files;};
    static bool Merge(const QList<QVector<InvoiceRecord>>& inputs,QVector<InvoiceRecord>& output,
                      Evidence& evidence,QString& error){
        output.clear();evidence.sourceRows=0;evidence.duplicateRows=0;error.clear();
        QMap<QByteArray,int> seen;QMap<QString,QString> identities;
        for(const auto& records:inputs){
            QMap<QByteArray,int> occurrence;
            for(const auto& row:records){
                ++evidence.sourceRows;
                if(evidence.sourceRows>200000){error=QStringLiteral("同方向发票合计超过20万行，请缩小资料范围。");output.clear();return false;}
                const QString id=row.Identity();
                const QString header=Normalize(row.sellerTaxId)+"|"+Normalize(row.buyerTaxId)+"|"+row.issueDate;
                if(!id.isEmpty()&&id!="/"){
                    if(identities.contains(id)&&identities.value(id)!=header){
                        error=QStringLiteral("同一发票在不同资料中的购销方或日期冲突，请核对文件版本。");output.clear();return false;
                    }identities[id]=header;
                }
                // Keep legitimate repeated lines within each source. Across
                // overlapping files retain the largest multiplicity, not one
                // row per invoice number (an invoice can contain many lines).
                const QByteArray key=Key(row);const int ordinal=++occurrence[key];
                if(ordinal>seen.value(key))output.append(row);else ++evidence.duplicateRows;
            }
            for(auto it=occurrence.begin();it!=occurrence.end();++it)seen[it.key()]=qMax(seen.value(it.key()),it.value());
        }
        return true;
    }
    static bool Read(const QStringList& purchase,const QStringList& sales,const QString& context,
                     const std::function<bool()>& active,InvoiceAnalysisResult& result,QString& error,
                     Evidence* purchaseEvidence=nullptr,Evidence* salesEvidence=nullptr){
        result=InvoiceAnalysisResult();InvoiceImportController importer;QList<QVector<InvoiceRecord>> groups[2];
        QVector<InvoiceRecord> merged[2];Evidence evidence[2];
        const QStringList lists[2]={purchase,sales};
        for(int side=0;side<2;++side){
            for(const auto& path:lists[side]){
                if(path.isEmpty())continue;if(!active()){error=QStringLiteral("发票导入已取消。");return false;}
                QVector<InvoiceRecord> rows;if(!importer.ImportFile(path,rows,error))return false;
                groups[side]<<rows;evidence[side].files<<QFileInfo(path).fileName();
            }
            if(!Merge(groups[side],merged[side],evidence[side],error))return false;
        }
        // Stronger combination guard is private to this new batch path. A
        // majority identity must not conceal minority records of another firm.
        QSet<QString> ids,names;
        for(int side=0;side<2;++side)for(const auto& row:merged[side]){
            const QString id=Normalize(side==0?row.buyerTaxId:row.sellerTaxId);
            const QString name=Normalize(side==0?row.buyerName:row.sellerName);
            if(!id.isEmpty())ids.insert(id);if(!name.isEmpty())names.insert(name);
        }
        if(ids.size()>1||(ids.isEmpty()&&names.size()>1)){
            error=QStringLiteral("所选发票包含不同企业主体，请核对方向并排除其他企业资料。");return false;
        }
        if(!active()){error=QStringLiteral("发票导入已取消。");return false;}
        if(purchaseEvidence)*purchaseEvidence=evidence[0];if(salesEvidence)*salesEvidence=evidence[1];
        return importer.AnalyzeRecords(merged[0],merged[1],context,result,error);
    }
};
#endif
