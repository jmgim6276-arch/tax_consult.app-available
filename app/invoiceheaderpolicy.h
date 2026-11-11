#ifndef INVOICEHEADERPOLICY_H
#define INVOICEHEADERPOLICY_H
#include <QMap>
#include <QSet>
#include <QRegExp>
#include <QStringList>
#include <QJsonObject>
#include <QJsonArray>

// One authoritative header vocabulary and selection policy for native invoice
// import and the report-center worker. No monetary/identity decisions live here.
namespace InvoiceHeaderPolicy {
inline int MaximumHeaderRows(){return 30;}
inline int MinimumScore(){return 8;}
inline int SummaryBonus(){return 3;}
inline QString NormalizationPattern(){return QStringLiteral("[\\s\\r\\n:：()（）_-]");}
inline QString Normalize(QString value)
{
    value = value.trimmed().toLower();
    value.remove(QRegExp(NormalizationPattern()));
    return value;
}

inline const QMap<QString,QStringList>& Aliases(){
    static const QMap<QString, QStringList> aliases = {
        { QStringLiteral("invoiceCode"), QStringList() << QStringLiteral("发票代码") },
        { QStringLiteral("invoiceNumber"), QStringList() << QStringLiteral("发票号码") },
        { QStringLiteral("digitalNumber"), QStringList() << QStringLiteral("数电发票号码") << QStringLiteral("全面数字化电子发票号码") },
        { QStringLiteral("sellerTaxId"), QStringList() << QStringLiteral("销方识别号") << QStringLiteral("销售方纳税人识别号") },
        { QStringLiteral("sellerName"), QStringList() << QStringLiteral("销方名称") << QStringLiteral("销售方名称") },
        { QStringLiteral("buyerTaxId"), QStringList() << QStringLiteral("购方识别号") << QStringLiteral("购买方纳税人识别号") },
        { QStringLiteral("buyerName"), QStringList() << QStringLiteral("购方名称") << QStringLiteral("购买方名称") },
        { QStringLiteral("issueDate"), QStringList() << QStringLiteral("开票日期") << QStringLiteral("发票日期") },
        { QStringLiteral("taxClassCode"), QStringList() << QStringLiteral("税收分类编码") },
        { QStringLiteral("businessType"), QStringList() << QStringLiteral("特定业务类型") },
        { QStringLiteral("productName"), QStringList() << QStringLiteral("货物或应税劳务名称") << QStringLiteral("商品名称") << QStringLiteral("项目名称") },
        { QStringLiteral("specification"), QStringList() << QStringLiteral("规格型号") },
        { QStringLiteral("unit"), QStringList() << QStringLiteral("单位") },
        { QStringLiteral("quantity"), QStringList() << QStringLiteral("数量") },
        { QStringLiteral("unitPrice"), QStringList() << QStringLiteral("单价") },
        { QStringLiteral("amount"), QStringList() << QStringLiteral("金额") << QStringLiteral("不含税金额") },
        { QStringLiteral("taxRate"), QStringList() << QStringLiteral("税率") << QStringLiteral("征收率") },
        { QStringLiteral("taxAmount"), QStringList() << QStringLiteral("税额") },
        { QStringLiteral("totalAmount"), QStringList() << QStringLiteral("价税合计") << QStringLiteral("含税金额") },
        { QStringLiteral("source"), QStringList() << QStringLiteral("发票来源") },
        { QStringLiteral("invoiceType"), QStringList() << QStringLiteral("发票票种") << QStringLiteral("发票类型") },
        { QStringLiteral("status"), QStringList() << QStringLiteral("发票状态") },
        { QStringLiteral("positive"), QStringList() << QStringLiteral("是否正数发票") },
        { QStringLiteral("riskLevel"), QStringList() << QStringLiteral("发票风险等级") << QStringLiteral("风险等级") },
        { QStringLiteral("issuer"), QStringList() << QStringLiteral("开票人") },
        { QStringLiteral("remarks"), QStringList() << QStringLiteral("备注") }
    };
    return aliases;
}
inline QString Canonical(const QString& header){
    const auto normalized=Normalize(header);
    const auto& aliases=Aliases();
    for(auto field=aliases.constBegin();field!=aliases.constEnd();++field)
        for(const auto& alias:field.value())if(normalized==Normalize(alias))return field.key();
    return QString();
}
inline int Score(const QStringList& fields,const QString& name){
    const auto keys=fields.toSet();
    if(!keys.contains("amount")||!keys.contains("issueDate")||(!keys.contains("invoiceNumber")&&!keys.contains("digitalNumber")))return 0;
    return keys.size()+(name.contains(QStringLiteral("信息汇总"))?SummaryBonus():0);
}
inline QJsonObject ToJson(){
    QJsonObject aliases;for(auto i=Aliases().constBegin();i!=Aliases().constEnd();++i)aliases[i.key()]=QJsonArray::fromStringList(i.value());
    return QJsonObject{{"schema","invoice-header-policy"},{"version",1},{"aliases",aliases},
        {"maximumHeaderRows",MaximumHeaderRows()},{"minimumScore",MinimumScore()},{"summaryBonus",SummaryBonus()},
        {"summaryName",QStringLiteral("信息汇总")},{"normalizationPattern",NormalizationPattern()}};
}
}
#endif
