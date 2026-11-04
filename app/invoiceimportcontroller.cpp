#include "invoiceimportcontroller.h"

#include "financialworkbook.h"

#include <QFileInfo>
#include <QRegExp>
#include <QSet>

#include <algorithm>
#include <memory>

namespace
{
const int kMaximumInvoiceRows = 200000;

QString NormalizeHeader(QString value)
{
    value = value.trimmed().toLower();
    value.remove(QRegExp(QStringLiteral("[\\s\\r\\n:：()（）_-]")));
    return value;
}

QString NormalizeCompany(QString value)
{
    value = value.trimmed().toLower();
    value.remove(QRegExp(QStringLiteral("[\\s\\r\\n()（）]")));
    return value;
}

double ParseNumber(QString value)
{
    value = value.trimmed();
    bool negative = false;
    if ((value.startsWith(QLatin1Char('(')) && value.endsWith(QLatin1Char(')')))
            || (value.startsWith(QStringLiteral("（")) && value.endsWith(QStringLiteral("）"))))
    {
        negative = true;
        value = value.mid(1, value.size() - 2);
    }
    value.remove(QLatin1Char(','));
    value.remove(QStringLiteral("，"));
    value.remove(QLatin1Char('%'));
    bool ok = false;
    const double number = value.toDouble(&ok);
    return ok ? (negative ? -qAbs(number) : number) : 0.0;
}

QString CanonicalField(const QString& header)
{
    const QString normalized = NormalizeHeader(header);
    const QMap<QString, QStringList> aliases = {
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
    for (QMap<QString, QStringList>::const_iterator field = aliases.constBegin(); field != aliases.constEnd(); ++field)
    {
        for (const QString& alias : field.value())
        {
            if (normalized == NormalizeHeader(alias))
                return field.key();
        }
    }
    return QString();
}

struct LocatedSheet
{
    const FinancialWorksheet* sheet;
    int headerRow;
    QMap<QString, int> columns;
    int score;

    LocatedSheet() : sheet(0), headerRow(-1), score(0) {}
};

LocatedSheet FindInvoiceSheet(const FinancialWorkbook& workbook)
{
    LocatedSheet best;
    for (int sheetIndex = 0; sheetIndex < workbook.SheetCount(); ++sheetIndex)
    {
        const FinancialWorksheet* sheet = workbook.SheetAt(sheetIndex);
        if (!sheet)
            continue;
        const int rowLimit = qMin(sheet->lastRow(), 30);
        for (int row = 0; row < rowLimit; ++row)
        {
            QMap<QString, int> columns;
            for (int column = 0; column < sheet->lastColumn(); ++column)
            {
                const QString field = CanonicalField(sheet->readText(row, column));
                if (!field.isEmpty() && !columns.contains(field))
                    columns.insert(field, column);
            }
            int score = columns.count();
            if (sheet->Name().contains(QStringLiteral("信息汇总")))
                score += 3;
            if (columns.contains(QStringLiteral("amount"))
                    && columns.contains(QStringLiteral("issueDate"))
                    && (columns.contains(QStringLiteral("invoiceNumber"))
                        || columns.contains(QStringLiteral("digitalNumber")))
                    && score > best.score)
            {
                best.sheet = sheet;
                best.headerRow = row;
                best.columns = columns;
                best.score = score;
            }
        }
    }
    return best;
}

QString TextAt(const FinancialWorksheet& sheet, int row, const QMap<QString, int>& columns, const QString& field)
{
    return columns.contains(field) ? sheet.readText(row, columns.value(field)).trimmed() : QString();
}

bool IsSummaryRow(const InvoiceRecord& record)
{
    return record.productName == QStringLiteral("合计")
        || record.sellerName == QStringLiteral("合计")
        || record.buyerName == QStringLiteral("合计");
}

bool LoadInvoiceFile(const QString& path,
                     QVector<InvoiceRecord>& records,
                     QString& errorMessage)
{
    std::unique_ptr<FinancialWorkbookReader> reader = CreateDefaultFinancialWorkbookReader();
    FinancialWorkbook workbook;
    if (!reader->Read(path, workbook, errorMessage))
        return false;

    const LocatedSheet located = FindInvoiceSheet(workbook);
    if (!located.sheet || located.score < 8)
    {
        errorMessage = QStringLiteral("%1 未找到包含发票号码、开票日期和金额的明细表")
                .arg(QFileInfo(path).fileName());
        return false;
    }

    const FinancialWorksheet& sheet = *located.sheet;
    for (int row = located.headerRow + 1; row < sheet.lastRow(); ++row)
    {
        InvoiceRecord record;
        record.invoiceCode = TextAt(sheet, row, located.columns, QStringLiteral("invoiceCode"));
        record.invoiceNumber = TextAt(sheet, row, located.columns, QStringLiteral("invoiceNumber"));
        record.digitalNumber = TextAt(sheet, row, located.columns, QStringLiteral("digitalNumber"));
        record.sellerTaxId = TextAt(sheet, row, located.columns, QStringLiteral("sellerTaxId"));
        record.sellerName = TextAt(sheet, row, located.columns, QStringLiteral("sellerName"));
        record.buyerTaxId = TextAt(sheet, row, located.columns, QStringLiteral("buyerTaxId"));
        record.buyerName = TextAt(sheet, row, located.columns, QStringLiteral("buyerName"));
        record.issueDate = TextAt(sheet, row, located.columns, QStringLiteral("issueDate"));
        record.taxClassCode = TextAt(sheet, row, located.columns, QStringLiteral("taxClassCode"));
        record.businessType = TextAt(sheet, row, located.columns, QStringLiteral("businessType"));
        record.productName = TextAt(sheet, row, located.columns, QStringLiteral("productName"));
        record.specification = TextAt(sheet, row, located.columns, QStringLiteral("specification"));
        record.unit = TextAt(sheet, row, located.columns, QStringLiteral("unit"));
        record.rawQuantity = TextAt(sheet, row, located.columns, QStringLiteral("quantity"));
        record.rawUnitPrice = TextAt(sheet, row, located.columns, QStringLiteral("unitPrice"));
        record.rawTaxRate = TextAt(sheet, row, located.columns, QStringLiteral("taxRate"));
        record.quantity = ParseNumber(record.rawQuantity);
        record.unitPrice = ParseNumber(record.rawUnitPrice);
        record.amount = ParseNumber(TextAt(sheet, row, located.columns, QStringLiteral("amount")));
        record.taxRate = ParseNumber(record.rawTaxRate);
        record.taxAmount = ParseNumber(TextAt(sheet, row, located.columns, QStringLiteral("taxAmount")));
        record.totalAmount = ParseNumber(TextAt(sheet, row, located.columns, QStringLiteral("totalAmount")));
        record.source = TextAt(sheet, row, located.columns, QStringLiteral("source"));
        record.invoiceType = TextAt(sheet, row, located.columns, QStringLiteral("invoiceType"));
        record.status = TextAt(sheet, row, located.columns, QStringLiteral("status"));
        record.positive = TextAt(sheet, row, located.columns, QStringLiteral("positive"));
        record.riskLevel = TextAt(sheet, row, located.columns, QStringLiteral("riskLevel"));
        record.issuer = TextAt(sheet, row, located.columns, QStringLiteral("issuer"));
        record.remarks = TextAt(sheet, row, located.columns, QStringLiteral("remarks"));

        if (record.Identity().isEmpty() && record.sellerName.isEmpty()
                && record.buyerName.isEmpty() && record.productName.isEmpty())
            continue;
        if (!IsSummaryRow(record))
            records.append(record);
        if (records.count() > kMaximumInvoiceRows)
        {
            errorMessage = QStringLiteral("发票明细超过 20 万行首版处理上限");
            return false;
        }
    }
    if (records.isEmpty())
    {
        errorMessage = QStringLiteral("%1 未读取到有效发票明细").arg(QFileInfo(path).fileName());
        return false;
    }
    return true;
}

QString MostFrequent(const QVector<InvoiceRecord>& records, bool buyer, bool taxId)
{
    QMap<QString, int> counts;
    QMap<QString, QString> display;
    for (const InvoiceRecord& record : records)
    {
        const QString value = buyer
            ? (taxId ? record.buyerTaxId : record.buyerName)
            : (taxId ? record.sellerTaxId : record.sellerName);
        const QString normalized = NormalizeCompany(value);
        if (!normalized.isEmpty())
        {
            counts[normalized] += 1;
            display[normalized] = value.trimmed();
        }
    }
    QString best;
    int bestCount = 0;
    for (QMap<QString, int>::const_iterator item = counts.constBegin(); item != counts.constEnd(); ++item)
    {
        if (item.value() > bestCount)
        {
            best = item.key();
            bestCount = item.value();
        }
    }
    return display.value(best);
}

InvoiceDirectionSummary Summarize(const QVector<InvoiceRecord>& records, bool purchase)
{
    InvoiceDirectionSummary summary;
    summary.rowCount = records.count();
    QSet<QString> identities;
    for (const InvoiceRecord& record : records)
    {
        const QString identity = record.Identity();
        identities.insert(identity.isEmpty() ? QStringLiteral("row:%1").arg(identities.count()) : identity);
        summary.amount += record.amount;
        summary.taxAmount += record.taxAmount;
        summary.totalAmount += record.totalAmount;
        const bool negative = record.amount < 0.0 || record.totalAmount < 0.0
                || record.positive.contains(QStringLiteral("否"));
        const bool voided = record.status.contains(QStringLiteral("作废"))
                || record.status.contains(QStringLiteral("红冲"));
        const bool risky = !record.riskLevel.isEmpty()
                && record.riskLevel != QStringLiteral("无")
                && record.riskLevel != QStringLiteral("正常")
                && record.riskLevel != QStringLiteral("低风险");
        if (negative)
            ++summary.negativeCount;
        if (voided)
            ++summary.voidCount;
        if (risky)
            ++summary.riskCount;
        if (negative || voided || risky)
            ++summary.exceptionRowCount;
        const QString counterparty = purchase ? record.sellerName : record.buyerName;
        if (!counterparty.isEmpty())
            summary.counterparties[counterparty] += record.amount;
        if (!record.productName.isEmpty())
            summary.products[record.productName] += record.amount;
    }
    summary.invoiceCount = identities.count();
    return summary;
}

double LargestShare(const QMap<QString, double>& values, double total)
{
    if (qAbs(total) < 0.000001)
        return 0.0;
    double largest = 0.0;
    for (QMap<QString, double>::const_iterator item = values.constBegin(); item != values.constEnd(); ++item)
        largest = qMax(largest, qAbs(item.value()));
    return largest / qAbs(total);
}
}

InvoiceRecord::InvoiceRecord()
    : quantity(0.0), unitPrice(0.0), amount(0.0), taxRate(0.0), taxAmount(0.0), totalAmount(0.0)
{
}

QString InvoiceRecord::Identity() const
{
    if (!digitalNumber.isEmpty())
        return digitalNumber;
    return invoiceCode + QLatin1Char('/') + invoiceNumber;
}

InvoiceDirectionSummary::InvoiceDirectionSummary()
    : rowCount(0), invoiceCount(0), negativeCount(0), voidCount(0), riskCount(0), exceptionRowCount(0),
      amount(0.0), taxAmount(0.0), totalAmount(0.0)
{
}

bool InvoiceImportController::ImportFile(const QString& path, QVector<InvoiceRecord>& records, QString& errorMessage) const
{
    records.clear();
    errorMessage.clear();
    if (!LoadInvoiceFile(path, records, errorMessage)) { records.clear(); return false; }
    return true;
}

bool InvoiceImportController::ImportAndAnalyze(const QString& purchasePath,
                                               const QString& salesPath,
                                               const QString& contextSummary,
                                               InvoiceAnalysisResult& result,
                                               QString& errorMessage) const
{
    result = InvoiceAnalysisResult();
    errorMessage.clear();
    if (purchasePath.isEmpty() && salesPath.isEmpty())
    {
        errorMessage = QStringLiteral("请至少选择一份进项或销项发票文件");
        return false;
    }
    if ((!purchasePath.isEmpty() && !LoadInvoiceFile(purchasePath, result.purchaseRecords, errorMessage))
            || (!salesPath.isEmpty() && !LoadInvoiceFile(salesPath, result.salesRecords, errorMessage)))
    {
        result = InvoiceAnalysisResult();
        return false;
    }

    return AnalyzeRecords(result.purchaseRecords, result.salesRecords, contextSummary, result, errorMessage);
}

bool InvoiceImportController::AnalyzeRecords(QVector<InvoiceRecord> purchaseRecords,
                                             QVector<InvoiceRecord> salesRecords,
                                             const QString& contextSummary,
                                             InvoiceAnalysisResult& result,
                                             QString& errorMessage) const
{
    result = InvoiceAnalysisResult();
    errorMessage.clear();
    if (purchaseRecords.isEmpty() && salesRecords.isEmpty())
    {
        errorMessage = QStringLiteral("请至少选择一份进项或销项发票文件");
        return false;
    }
    if (purchaseRecords.size() > kMaximumInvoiceRows || salesRecords.size() > kMaximumInvoiceRows)
    {
        errorMessage = QStringLiteral("发票明细超过 20 万行首版处理上限");
        return false;
    }
    result.purchaseRecords = std::move(purchaseRecords);
    result.salesRecords = std::move(salesRecords);
    const QString purchaseCompany = MostFrequent(result.purchaseRecords, true, false);
    const QString salesCompany = MostFrequent(result.salesRecords, false, false);
    const QString purchaseTaxId = MostFrequent(result.purchaseRecords, true, true);
    const QString salesTaxId = MostFrequent(result.salesRecords, false, true);
    const bool haveComparableTaxIds = !purchaseTaxId.isEmpty() && !salesTaxId.isEmpty();
    if (haveComparableTaxIds
            && NormalizeCompany(purchaseTaxId) != NormalizeCompany(salesTaxId))
    {
        errorMessage = QStringLiteral("进项发票购方与销项发票销方的纳税人识别号不一致");
        result = InvoiceAnalysisResult();
        return false;
    }
    if (!haveComparableTaxIds && !purchaseCompany.isEmpty() && !salesCompany.isEmpty()
            && NormalizeCompany(purchaseCompany) != NormalizeCompany(salesCompany))
    {
        errorMessage = QStringLiteral("进项发票购方与销项发票销方的企业名称不一致");
        result = InvoiceAnalysisResult();
        return false;
    }

    result.companyName = !salesCompany.isEmpty() ? salesCompany
                                                  : (!purchaseCompany.isEmpty() ? purchaseCompany : QStringLiteral("未知企业"));
    result.contextSummary = contextSummary;
    result.purchase = Summarize(result.purchaseRecords, true);
    result.sales = Summarize(result.salesRecords, false);

    const int exceptionCount = result.purchase.exceptionRowCount + result.sales.exceptionRowCount;
    if (exceptionCount > 0)
        result.findings.append(QStringLiteral("共识别 %1 条红字、作废或非低风险明细，请逐票复核状态与业务凭证。").arg(exceptionCount));
    else
        result.findings.append(QStringLiteral("导入数据中未发现明确标注的红字、作废或中高风险发票。"));

    const double purchaseConcentration = LargestShare(result.purchase.counterparties, result.purchase.amount);
    const double salesConcentration = LargestShare(result.sales.counterparties, result.sales.amount);
    if (purchaseConcentration >= 0.5)
        result.findings.append(QStringLiteral("第一大供应商金额占比较高（%1%），建议核验采购真实性及供应商依赖。")
                               .arg(QString::number(purchaseConcentration * 100.0, 'f', 1)));
    if (salesConcentration >= 0.5)
        result.findings.append(QStringLiteral("第一大客户金额占比较高（%1%），建议关注收入集中度与回款风险。")
                               .arg(QString::number(salesConcentration * 100.0, 'f', 1)));
    if (result.sales.amount > 0.0)
    {
        const double grossSpread = (result.sales.amount - result.purchase.amount) / result.sales.amount;
        result.findings.append(QStringLiteral("按导入发票口径估算的进销金额差率为 %1%；该值不等同于会计毛利率。")
                               .arg(QString::number(grossSpread * 100.0, 'f', 1)));
    }
    result.recommendations
            << QStringLiteral("将红字、作废及风险标记发票与合同、物流、付款和入账记录逐票勾稽。")
            << QStringLiteral("对金额集中度较高的客户和供应商执行关联关系及交易真实性复核。")
            << QStringLiteral("将本报告与申报表、总账及存货进销存数据交叉核对后再形成税务结论。");
    return true;
}
