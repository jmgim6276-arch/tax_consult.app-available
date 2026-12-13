#include "invoiceimportcontroller.h"

#include "financialworkbook.h"
#include "invoiceheaderpolicy.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDataStream>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QProcess>
#include <QTemporaryDir>
#include <QUuid>
#include <QRegExp>
#include <QSet>

#include <algorithm>
#include <memory>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace
{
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
    return InvoiceHeaderPolicy::Canonical(header);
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
        const int rowLimit = qMin(sheet->lastRow(), InvoiceHeaderPolicy::MaximumHeaderRows());
        for (int row = 0; row < rowLimit; ++row)
        {
            QMap<QString, int> columns;
            for (int column = 0; column < sheet->lastColumn(); ++column)
            {
                const QString field = CanonicalField(sheet->readText(row, column));
                if (!field.isEmpty() && !columns.contains(field))
                    columns.insert(field, column);
            }
            const int score = InvoiceHeaderPolicy::Score(columns.keys(),sheet->Name());
            if (score > best.score)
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

template<class Read>
void AppendRecord(QVector<InvoiceRecord>& records, const Read& text)
{
    InvoiceRecord record;
    record.invoiceCode = text(QStringLiteral("invoiceCode"));
    record.invoiceNumber = text(QStringLiteral("invoiceNumber"));
    record.digitalNumber = text(QStringLiteral("digitalNumber"));
    record.sellerTaxId = text(QStringLiteral("sellerTaxId"));
    record.sellerName = text(QStringLiteral("sellerName"));
    record.buyerTaxId = text(QStringLiteral("buyerTaxId"));
    record.buyerName = text(QStringLiteral("buyerName"));
    record.issueDate = text(QStringLiteral("issueDate"));
    record.taxClassCode = text(QStringLiteral("taxClassCode"));
    record.businessType = text(QStringLiteral("businessType"));
    record.productName = text(QStringLiteral("productName"));
    record.specification = text(QStringLiteral("specification"));
    record.unit = text(QStringLiteral("unit"));
    record.rawQuantity = text(QStringLiteral("quantity"));
    record.rawUnitPrice = text(QStringLiteral("unitPrice"));
    record.rawTaxRate = text(QStringLiteral("taxRate"));
    record.quantity = ParseNumber(record.rawQuantity);
    record.unitPrice = ParseNumber(record.rawUnitPrice);
    record.amount = ParseNumber(text(QStringLiteral("amount")));
    record.taxRate = ParseNumber(record.rawTaxRate);
    record.taxAmount = ParseNumber(text(QStringLiteral("taxAmount")));
    record.totalAmount = ParseNumber(text(QStringLiteral("totalAmount")));
    record.source = text(QStringLiteral("source"));
    record.invoiceType = text(QStringLiteral("invoiceType"));
    record.status = text(QStringLiteral("status"));
    record.positive = text(QStringLiteral("positive"));
    record.riskLevel = text(QStringLiteral("riskLevel"));
    record.issuer = text(QStringLiteral("issuer"));
    record.remarks = text(QStringLiteral("remarks"));

    if (record.Identity().isEmpty() && record.sellerName.isEmpty()
            && record.buyerName.isEmpty() && record.productName.isEmpty())
        return;
    if (!IsSummaryRow(record))
        records.append(record);
}

bool StreamInvoiceFile(const QString& path, QVector<InvoiceRecord>& records, QString& errorMessage)
{
    // Use the exact same embedded reader as the report inspection worker, in
    // isolated mode. No customer paths in command-line arguments or logs.
    const QDir root(QCoreApplication::applicationDirPath());
    const QString python = root.filePath(QStringLiteral("runtime/python/python.exe"));
    QFile source(QStringLiteral(":/report-center/batch.py"));
    QTemporaryDir storage;
    QFile script(storage.filePath(QStringLiteral("reader.py")));
    errorMessage = QStringLiteral("无法准备大表读取组件，请检查安装是否完整、临时目录是否可用。");
    if (!storage.isValid() || !QFileInfo(python).isFile() || !source.open(QIODevice::ReadOnly)
            || !script.open(QIODevice::WriteOnly))
        return false;
    const auto code = source.readAll();
    if (code.isEmpty() || script.write(code) != code.size() || !script.flush())
        return false;
    script.close();
    const QString id = QUuid::createUuid().toString();
    const QJsonObject request{{"requestId", id}, {"action","invoiceRows"},
                              {"path", QFileInfo(path).absoluteFilePath()},
                              {"invoicePolicy", InvoiceHeaderPolicy::ToJson()}};
    QProcess worker;
    worker.setWorkingDirectory(storage.path());
    worker.start(python, {"-I", "-B", "-S", script.fileName()});
    if (!worker.waitForStarted(5000))
        return false;
    const auto fail = [&] {
        if (worker.state() != QProcess::NotRunning) {
            worker.kill();
            worker.waitForFinished(5000);
        }
        records.clear();
        return false;
    };
    const auto input = QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n';
    if (worker.write(input) != input.size())
        return fail();
    worker.closeWriteChannel();
    QElapsedTimer timer;
    timer.start();
    int received = 0;
    bool complete = false;
    QMap<QString, int> columns;
    errorMessage = QStringLiteral("大表未完整读取，请检查工作簿内容或分批导入。");
    // Bound the pipe by one record, rather than buffering a second workbook in Qt.
    const int maxLineBytes = 4 * 1024 * 1024;
    const auto consume = [&](const QByteArray& line) -> bool {
        if (complete || line.isEmpty() || line.size() > maxLineBytes || !line.endsWith('\n'))
            return false;
        const auto message = QJsonDocument::fromJson(line);
        if (message.isObject()) {
            const auto obj = message.object();
            if (obj.value("requestId").toString() != id)
                return false;
            if (obj.value("status").toString() == "error") {
                if (!obj.value("message").toString().isEmpty())
                    errorMessage = obj.value("message").toString();
                return false;
            }
            if (!columns.isEmpty()) {
                complete = obj.value("complete").toInt(-1) == received;
                return complete;
            }
            const auto fields = obj.value("columns").toArray();
            for (int i = 0; i < fields.size(); ++i) {
                const auto name = fields.at(i).toString();
                if (!InvoiceHeaderPolicy::Aliases().contains(name) || columns.contains(name))
                    return false;
                columns[name] = i;
            }
            return columns.contains("amount") && columns.contains("issueDate")
                && (columns.contains("invoiceNumber") || columns.contains("digitalNumber"));
        }
        if (!message.isArray() || columns.isEmpty())
            return false;
        const auto values = message.array();
        if (values.size() != columns.size())
            return false;
        for (const auto& value : values)
            if (!value.isString())
                return false;
#ifdef Q_OS_WIN
        // The GUI is still 32-bit. Leave address space for the next vector
        // allocation and for downstream summaries, even on shared-string input.
        if ((received % 256) == 0 || records.size() == records.capacity()) {
            MEMORYSTATUSEX memory = {};
            memory.dwLength = sizeof(memory);
            const quint64 reserve = 256ULL * 1024 * 1024 + 2ULL * records.size() * sizeof(InvoiceRecord);
            if (GlobalMemoryStatusEx(&memory) && qMin(memory.ullAvailVirtual, memory.ullAvailPageFile) < reserve) {
                errorMessage = QStringLiteral("可用内存不足，未采用部分数据，请关闭其他程序或分批导入。");
                return false;
            }
        }
#endif
        ++received;
        try {
            AppendRecord(records, [&](const QString& field) {
                const int i = columns.value(field, -1);
                return i < 0 ? QString() : values.at(i).toString();
            });
        } catch (const std::bad_alloc&) {
            errorMessage = QStringLiteral("可用内存不足，未采用部分数据，请分批导入。");
            return false;
        }
        return true;
    };
    do {
        if (worker.state() != QProcess::NotRunning)
            worker.waitForReadyRead(100);
        worker.readAllStandardError();
        while (worker.canReadLine()) {
            if (!consume(worker.readLine(maxLineBytes + 1)))
                return fail();
        }
        if (worker.bytesAvailable() > maxLineBytes || timer.elapsed() > 180000)
            return fail();
    } while (worker.state() != QProcess::NotRunning);
    if (!complete || worker.bytesAvailable() || worker.exitStatus() != QProcess::NormalExit
            || worker.exitCode() != 0)
        return fail();
    if (records.isEmpty()) {
        errorMessage = QStringLiteral("工作表中未读取到有效发票明细。");
        return false;
    }
    errorMessage.clear();
    return true;
}

bool LoadInvoiceFile(const QString& path,
                     QVector<InvoiceRecord>& records,
                     QString& errorMessage)
{
    std::unique_ptr<FinancialWorkbookReader> reader = CreateDefaultFinancialWorkbookReader();
    FinancialWorkbook workbook;
    if (!reader->Read(path, workbook, errorMessage)) {
        const QString suffix = QFileInfo(path).suffix().toLower();
        if (reader->ResourceLimited() && (suffix == "xlsx" || suffix == "xls"))
            return StreamInvoiceFile(path, records, errorMessage);
        return false;
    }

    const LocatedSheet located = FindInvoiceSheet(workbook);
    if (!located.sheet || located.score < InvoiceHeaderPolicy::MinimumScore())
    {
        errorMessage = QStringLiteral("%1 未找到包含发票号码、开票日期和金额的明细表")
                .arg(QFileInfo(path).fileName());
        return false;
    }

    const FinancialWorksheet& sheet = *located.sheet;
    for (int row = located.headerRow + 1; row < sheet.lastRow(); ++row)
    {
        AppendRecord(records, [&](const QString& field) {
            return TextAt(sheet, row, located.columns, field);
        });
    }
    if (records.isEmpty())
    {
        errorMessage = QStringLiteral("%1 未读取到有效发票明细").arg(QFileInfo(path).fileName());
        return false;
    }
    return true;
}

QString DisplayCompany(const QVector<InvoiceRecord>& records, bool buyer)
{
    QMap<QString, int> counts;
    QMap<QString, QString> display;
    for (const InvoiceRecord& record : records)
    {
        const QString value = buyer ? record.buyerName : record.sellerName;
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

QString RepeatedDetails(const QVector<InvoiceRecord>& rows, const InvoiceDirectionSummary& summary,
                        const QString& direction)
{
    if (summary.invoiceCount == rows.size()) return QString();
    QSet<QByteArray> seen;
    int count = 0;
    for (const auto& row : rows) {
        if (row.digitalNumber.isEmpty() && row.invoiceNumber.isEmpty()) continue;
        const auto key = row.DetailKey();
        if (seen.contains(key)) ++count;
        else seen.insert(key);
    }
    return count ? QStringLiteral("%1有 %2 行发票明细疑似重复。").arg(direction).arg(count) : QString();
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

QByteArray InvoiceRecord::DetailKey() const
{
    // Match the report center's exact cross-file overlap policy. The ticket
    // number alone is never sufficient to identify an individual item.
    QByteArray bytes;
    QDataStream s(&bytes, QIODevice::WriteOnly);
    s.setVersion(QDataStream::Qt_5_9);
    s << invoiceCode << invoiceNumber << digitalNumber << sellerTaxId << sellerName << buyerTaxId << buyerName
      << issueDate << taxClassCode << businessType << productName << specification << unit << quantity << unitPrice
      << rawQuantity << rawUnitPrice << rawTaxRate << amount << taxRate << taxAmount << totalAmount
      << source << invoiceType << status << positive << riskLevel << issuer << remarks;
    return QCryptographicHash::hash(bytes, QCryptographicHash::Sha256);
}

InvoiceDirectionSummary::InvoiceDirectionSummary()
    : rowCount(0), invoiceCount(0), negativeCount(0), voidCount(0), riskCount(0), exceptionRowCount(0),
      amount(0.0), taxAmount(0.0), totalAmount(0.0)
{
}

// A majority match cannot establish that every row belongs to the same
// taxpayer. IDs allow spelling variants. Names without IDs must match a
// known name, or be consistent with each other if every ID is absent.
QString InvoiceImportController::SubjectProblem(const QVector<InvoiceRecord>& purchases,
                                                const QVector<InvoiceRecord>& sales)
{
    QString subjectId;
    QSet<QString> identified, unidentified;
    for (const bool purchase : {true, false}) {
        for (const auto& row : purchase ? purchases : sales) {
            const QString id = NormalizeCompany(purchase ? row.buyerTaxId : row.sellerTaxId);
            const QString name = NormalizeCompany(purchase ? row.buyerName : row.sellerName);
            if (!id.isEmpty()) {
                if (!subjectId.isEmpty() && subjectId != id)
                    return QStringLiteral("所选发票包含不同企业，纳税人识别号不一致。请核对进项的购买方和销项的销售方，每次只导入一家企业的资料。");
                subjectId = id;
                if (!name.isEmpty()) identified.insert(name);
            } else if (!name.isEmpty()) {
                unidentified.insert(name);
            }
        }
    }
    if (subjectId.isEmpty() ? unidentified.size() > 1 : !unidentified.subtract(identified).isEmpty())
        return QStringLiteral("所选发票包含不同企业名称，且部分税号缺失。请核对进项的购买方和销项的销售方，每次只导入一家企业的资料。");
    return QString();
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
    errorMessage = SubjectProblem(purchaseRecords, salesRecords);
    if (!errorMessage.isEmpty())
        return false;

    result.purchaseRecords = std::move(purchaseRecords);
    result.salesRecords = std::move(salesRecords);
    const QString purchaseCompany = DisplayCompany(result.purchaseRecords, true);
    const QString salesCompany = DisplayCompany(result.salesRecords, false);
    result.companyName = !salesCompany.isEmpty() ? salesCompany
                                                  : (!purchaseCompany.isEmpty() ? purchaseCompany : QStringLiteral("未知企业"));
    result.contextSummary = contextSummary;
    result.purchase = Summarize(result.purchaseRecords, true);
    result.sales = Summarize(result.salesRecords, false);
    result.invoiceWarning = RepeatedDetails(result.purchaseRecords, result.purchase, QStringLiteral("进项"))
            + RepeatedDetails(result.salesRecords, result.sales, QStringLiteral("销项"));
    if (!result.invoiceWarning.isEmpty())
        result.invoiceWarning += QStringLiteral("继续生成会按原表逐行计入金额。请核对是否为同一张发票的多条明细。");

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
