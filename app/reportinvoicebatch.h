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
    static QByteArray LineIdentity(const InvoiceRecord& r){
        QByteArray bytes;QDataStream s(&bytes,QIODevice::WriteOnly);s.setVersion(QDataStream::Qt_5_9);
        s<<r.Identity()<<r.productName<<r.specification<<r.unit<<r.taxClassCode<<r.businessType;
        return QCryptographicHash::hash(bytes,QCryptographicHash::Sha256);
    }
public:
    struct Evidence{int sourceRows=0,duplicateRows=0;QStringList files;};
    static bool Merge(const QList<QVector<InvoiceRecord>>& inputs,QVector<InvoiceRecord>& output,
                      Evidence& evidence,QString& error){
        output.clear();evidence.sourceRows=0;evidence.duplicateRows=0;error.clear();
        QMap<QByteArray,int> seen;QMap<QString,QString> identities;
        QMap<QByteArray,QSet<QByteArray>> priorLines;
        for(const auto& records:inputs){
            QMap<QByteArray,int> occurrence;
            QMap<QByteArray,QSet<QByteArray>> currentLines;
            for(const auto& row:records){
                ++evidence.sourceRows;
                const QString id=row.Identity();
                const QString header=Normalize(row.sellerTaxId)+"|"+Normalize(row.buyerTaxId)+"|"+row.issueDate;
                if(!id.isEmpty()&&id!="/"){
                    if(identities.contains(id)&&identities.value(id)!=header){
                        error=QStringLiteral("同一发票在不同资料中的购销方或日期冲突，请核对文件版本。");output.clear();return false;
                    }identities[id]=header;
                }
                if(inputs.size()==1)continue; // No cross-file overlaps. Still validate every invoice header.
                // Keep legitimate repeated lines within each source. Across
                // overlapping files retain the largest multiplicity, not one
                // row per invoice number (an invoice can contain many lines).
                const QByteArray key=row.DetailKey();const int ordinal=++occurrence[key];
                if(!id.isEmpty()&&id!="/")currentLines[LineIdentity(row)].insert(key);
                if(ordinal>seen.value(key))output.append(row);else ++evidence.duplicateRows;
            }
            if(inputs.size()==1)output=records;
            for(auto it=currentLines.begin();it!=currentLines.end();++it){
                const auto prior=priorLines.value(it.key());
                // A partial export can add genuine lines. Replacing a line's
                // money/status/quantity across files is an unresolved version,
                // not an additional invoice line to total a second time.
                if(!prior.isEmpty()&&!QSet<QByteArray>(it.value()).subtract(prior).isEmpty()
                        &&!QSet<QByteArray>(prior).subtract(it.value()).isEmpty()){
                    error=QStringLiteral("同一发票商品行在不同资料中的金额、数量或状态等内容不一致，请核对并只选择一个版本。");output.clear();return false;
                }
                priorLines[it.key()].unite(it.value());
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
            groups[side].clear();
        }
        if(!active()){error=QStringLiteral("发票导入已取消。");return false;}
        if(purchaseEvidence)*purchaseEvidence=evidence[0];if(salesEvidence)*salesEvidence=evidence[1];
        if(!importer.AnalyzeRecords(merged[0],merged[1],context,result,error))return false;
        const int skipped=evidence[0].duplicateRows+evidence[1].duplicateRows;
        if(skipped)
            result.invoiceWarning.prepend(QStringLiteral("不同文件有 %1 行完全相同的明细，已合并重叠部分，不重复计入。").arg(skipped));
        return true;
    }
};
#endif
