#include "parsecwtj.h"
#include "app/financialimportfeedback.h"
#include "analysishelpers.h"
#include <QDebug>

#include <memory>

extern QDateTime g_timeStart;

using FinancialImportFeedback::Issue;
using FinancialImportFeedback::Message;
using LegacyAnalysisHelpers::CutDoubleStringTailZero;
using LegacyAnalysisHelpers::WriteLog;
using LegacyAnalysisHelpers::excelDateToString;
using LegacyAnalysisHelpers::isDigitStr;
using LegacyAnalysisHelpers::isJEStr;

namespace
{
QString NormalizeReportCurrencyUnit(const QString& label)
{
    if (label.contains(QStringLiteral("万元")))
        return QStringLiteral("万元");
    if (label.contains(QStringLiteral("元")))
        return QStringLiteral("元");
    return QString();
}


// Only financial header metadata uses these rules. Do not infer absent dates
// from the clock, a filename, or the public legacy GetExcelDate helper.
bool ReadFinancialHeaderDate(const QString& text, QDate& date, bool& malformed)
{
    QRegExp chinese(QStringLiteral("((?:19|20)[0-9]{2})年([0-9]{1,2})(?:月|期)(?:([0-9]{1,2})日)?"));
    QRegExp separated(QStringLiteral("((?:19|20)[0-9]{2})[-/]([0-9]{1,2})(?:[-/]([0-9]{1,2}))?"));
    for (QRegExp* pattern : {&chinese, &separated})
    {
        if (pattern->indexIn(text) < 0) continue;
        date = QDate(pattern->cap(1).toInt(), pattern->cap(2).toInt(),
                     pattern->cap(3).isEmpty() ? 1 : pattern->cap(3).toInt());
        malformed = malformed || !date.isValid();
        return date.isValid();
    }
    if (QRegExp(QStringLiteral("^[0-9]{5}$")).exactMatch(text))
    {
        const QString serial = excelDateToString(text.toInt());
        date = QDate::fromString(serial, QStringLiteral("yyyyMMdd"));
        malformed = malformed || !date.isValid();
        return date.isValid();
    }
    if (QRegExp(QStringLiteral("^(?:19|20)[0-9]{4}([0-9]{2})?$")).exactMatch(text))
    {
        date = QDate::fromString(text + (text.size() == 6 ? QStringLiteral("01") : QString()),
                                 QStringLiteral("yyyyMMdd"));
        malformed = malformed || !date.isValid();
        return date.isValid();
    }
    return false;
}

struct FinancialHeaderDates
{
    QList<QDate> dates;
    QDate start, end;
    bool malformed = false;
    void Read(const QString& text)
    {
        const int split = text.indexOf(QStringLiteral("至"));
        QDate first, last;
        if (split >= 0)
        {
            const bool hasFirst = ReadFinancialHeaderDate(text.left(split), first, malformed);
            if (!hasFirst && !malformed) return; // e.g. 单位：元（精确至分） is not a date range.
            if (!hasFirst || !ReadFinancialHeaderDate(text.mid(split + 1), last, malformed)
                || first > last) { malformed = true; return; }
            if (start.isValid() && (start != first || end != last)) malformed = true;
            start = first; end = last;
        }
        else if (ReadFinancialHeaderDate(text, first, malformed) && !dates.contains(first))
            dates.append(first);
    }
    template<class Report> bool Apply(Report& report, QString& error) const
    {
        if (malformed || dates.size() > 2)
        { error = QStringLiteral("报告期间含无效日期或多组冲突日期，无法可靠解析"); return false; }
        if (start.isValid())
        { report.dateSSQStart = start; report.dateSSQEnd = end; }
        else if (dates.size() == 2)
        { report.dateSSQStart = qMin(dates[0], dates[1]); report.dateSSQEnd = qMax(dates[0], dates[1]); }
        else if (dates.size() == 1) report.dateBSRQ = dates[0];
        if (report.dateSSQStart.isValid())
            report.bNB = report.dateSSQStart.year() == report.dateSSQEnd.year()
                && report.dateSSQStart.month() == 1 && report.dateSSQEnd.month() == 12;
        return true;
    }
};

QString FinancialHeaderCompany(QString text)
{
    const int company = text.indexOf(QStringLiteral("公司"));
    int colon = text.indexOf(QRegExp(QStringLiteral("[:：]")));
    if (colon >= 0 && colon < company) text = text.mid(colon + 1);
    QRegExp suffix(QStringLiteral("(?:19|20)[0-9]{2}(?:年|[-/])[0-9]{1,2}|(?:金额)?单位[:：]"));
    const int cut = suffix.indexIn(text, text.indexOf(QStringLiteral("公司")) + 2);
    if (cut >= 0) text.truncate(cut);
    return text.trimmed();
}

// Some PDF exports include an annual comparison matrix in addition to the
// ordinary period income statement. Require four distinct columns and YTD on
// the same header row before treating this sheet as supplementary.
bool IsQuarterComparisonIncome(const FinancialWorksheet* sheet)
{
    const QString numerals = QStringLiteral("一二三四");
    const QRegExp quarter(QStringLiteral("^第?([一二三四1-4])季度$"));
    const QRegExp whitespace(QStringLiteral("\\s"));
    for (int row = 0; row < qMin(12, sheet->lastRow()); ++row)
    {
        unsigned mask = 0;
        bool yearToDate = false;
        for (int col = 0; col < sheet->lastColumn(); ++col)
        {
            QString cell = sheet->readText(row, col);
            cell.remove(whitespace);
            if (cell == QStringLiteral("本年累计") || cell == QStringLiteral("本年累计数")
                    || cell == QStringLiteral("本年累计金额"))
                yearToDate = true;
            if (quarter.exactMatch(cell)) {
                const QChar n = quarter.cap(1).at(0);
                const int index = n.isDigit() ? n.digitValue() - 1 : numerals.indexOf(n);
                mask |= 1u << index;
            }
        }
        if (mask == 15 && yearToDate) return true;
    }
    return false;
}

bool HasFinancialAmount(const FinancialWorksheet* sheet, int row, int column)
{
    if (column < 0) return false;
    if (sheet->cellType(row, column) == FinancialCellNumber) return true;
    QString text = sheet->readText(row, column); text.remove(','); text.remove(QStringLiteral("，"));
    bool ok = false; text.toDouble(&ok); return ok;
}

enum ENUM_ReportPeriodMatch
{
    eReportPeriodConflict = 0,
    eReportPeriodExact,
    eReportDateFallback,
    eReportPeriodIndeterminate,
};

struct ReportPeriodValue
{
    QDate dateStart;
    QDate dateEnd;
    QDate dateReported;
};

ReportPeriodValue GetReportPeriod(const ZCFZB_New& zcfzb)
{
    ReportPeriodValue period;
    period.dateStart    = zcfzb.dateSSQStart;
    period.dateEnd      = zcfzb.dateSSQEnd;
    period.dateReported = zcfzb.dateBSRQ;
    return period;
}

ReportPeriodValue GetReportPeriod(const LRB& lrb)
{
    ReportPeriodValue period;
    period.dateStart    = lrb.dateSSQStart;
    period.dateEnd      = lrb.dateSSQEnd;
    period.dateReported = lrb.dateBSRQ;
    return period;
}

bool HasCompleteReportPeriod(const ReportPeriodValue& period)
{
    return period.dateStart.isValid() && period.dateEnd.isValid()
            && period.dateStart <= period.dateEnd;
}

bool ReportDatesReferToSameMonth(const QDate& left, const QDate& right)
{
    return left.isValid() && right.isValid()
            && left.year() == right.year()
            && left.month() == right.month();
}

ENUM_ReportPeriodMatch CompareReportPeriods(const ReportPeriodValue& left, const ReportPeriodValue& right)
{
    const bool leftComplete  = HasCompleteReportPeriod(left);
    const bool rightComplete = HasCompleteReportPeriod(right);
    if (leftComplete || rightComplete)
    {
        if (!leftComplete || !rightComplete)
            return eReportPeriodIndeterminate;

        if (left.dateStart == right.dateStart && left.dateEnd == right.dateEnd)
            return eReportPeriodExact;

        return eReportPeriodConflict;
    }

    // 报送日期只能在双方都缺少完整报告期间时作为唯一回退，不能覆盖有效的报告期间。
    if (left.dateReported.isValid() && right.dateReported.isValid())
    {
        // 月度利润表常以 YYYY-MM 表示期间（解析为当月 1 日），资产负债表
        // 则使用当月最后一天；两者的报告身份应按会计月份而不是具体日配对。
        if (ReportDatesReferToSameMonth(left.dateReported, right.dateReported))
            return eReportDateFallback;

        return eReportPeriodConflict;
    }

    return eReportPeriodIndeterminate;
}

QString GetReportPeriodText(const ReportPeriodValue& period)
{
    if (HasCompleteReportPeriod(period))
        return period.dateStart.toString("yyyy-MM-dd") + " 至 " + period.dateEnd.toString("yyyy-MM-dd");

    if (period.dateReported.isValid())
        return "报送日期 " + period.dateReported.toString("yyyy-MM-dd");

    return "报告期间缺失";
}

// strGS can include a city, a placeholder or body text. Compare only header
// identities, using the same normalization as report-center-batch.py.
QString HeaderIssuer(const FinancialWorksheet* sheet)
{
    const QRegExp label(QStringLiteral("^(?:编制单位|核算单位|企业名称|单位名称)[:：]"));
    const QRegExp accountSet(QStringLiteral("^账套名称[:：]"));
    const QRegExp metadata(QStringLiteral("(?:会小企|小企会|会企|企会)\\d+表$|(?:金额单位|单位|日期|期间|会计期间|编制日期|报表日期|币种|表号|纳税人识别号|统一社会信用代码)[:：]"));
    QString bareName;
    for (int row = 0; row < qMin(8, sheet->lastRow()); ++row) {
        bool readNext = false, skipAccountValue = false;
        for (int col = 0; col < sheet->lastColumn(); ++col) {
            QString text = sheet->readText(row, col).remove(QRegExp("\\s"));
            if (text.isEmpty()) continue;
            if (text.startsWith("流动资产") || text.contains("营业收入") || text.contains("主营业务收入"))
                return bareName;
            // A ledger title may include a local number or year, even for
            // the same legal entity. Do not compare it to an issuer.
            if (accountSet.indexIn(text) == 0) {
                readNext = false;
                skipAccountValue = text.size() == accountSet.matchedLength();
                continue;
            }
            if (skipAccountValue) {
                skipAccountValue = false;
                if (label.indexIn(text) != 0) continue;
            }
            const bool labeled = readNext || label.indexIn(text) == 0;
            text.remove(label);
            readNext = labeled && text.isEmpty();
            if (text.isEmpty()) continue;
            if (QRegExp("^[0-9年月日季第期至一二三四./~—-]+$").exactMatch(text)) continue;
            const int end = metadata.indexIn(text);
            if (end >= 0) text.truncate(end);
            text = FinancialHeaderCompany(text).remove(QRegExp("[()（）]")).toLower();
            if (!labeled && !text.endsWith("公司")) continue;
            if (text.isEmpty() || text.contains(QRegExp("[*＊…:：]"))
                || text.contains("未识别") || text.startsWith("未知")
                || text == "元" || text == "万元" || text == "人民币" || text == "人民币元" || text == "cny"
                || text == "资产负债表" || text == "利润表" || text == "项目" || text == "行次"
                || !text.contains(QRegExp("[a-z一-龥]"))) continue;
            if (labeled) return text;
            if (!text.contains("归属于")) bareName = text;
        }
    }
    return bareName;
}

bool DifferentIssuers(const QString& left, const QString& right)
{
    return !left.isEmpty() && !right.isEmpty() && left != right;
}

bool ValidateParsedReport(CWBB& cwbb, QString& strError)
{
    if (cwbb.zcfzb.isEmpty() || cwbb.lrb.isEmpty())
        return true;

    const ReportPeriodValue balancePeriod = GetReportPeriod(cwbb.zcfzb);
    const ReportPeriodValue incomePeriod  = GetReportPeriod(cwbb.lrb);
    const ENUM_ReportPeriodMatch match = CompareReportPeriods(balancePeriod, incomePeriod);
    if (match == eReportPeriodConflict)
    {
        strError = "同一文件中的资产负债表与利润表报告期间不匹配："
                + GetReportPeriodText(balancePeriod) + "；" + GetReportPeriodText(incomePeriod);
        return false;
    }
    if (match == eReportPeriodIndeterminate)
    {
        strError = "资产负债表或利润表的报告期间缺失或不完整，无法可靠配对";
        return false;
    }

    return true;
}

bool AddParsedReport(CWBB& cwbb, vector<CWBB>& vecCWBB, const QString& balanceIssuer,
                     const QString& incomeIssuer, QHash<int, QString>& pendingIssuers, QString& strError)
{
    const bool hasBalanceSheet = !cwbb.zcfzb.isEmpty();
    const bool hasIncomeStatement = !cwbb.lrb.isEmpty();
    if (!hasBalanceSheet && !hasIncomeStatement)
    {
        strError = Message(Issue::MissingStatements);
        return false;
    }

    if (!ValidateParsedReport(cwbb, strError))
        return false;

    if (hasBalanceSheet && hasIncomeStatement)
    {
        if (DifferentIssuers(balanceIssuer, incomeIssuer)) {
            strError = Message(Issue::DifferentCompanies);
            return false;
        }
        vecCWBB.push_back(cwbb);
        return true;
    }

    vector<int> matchingIndexes;
    for (int index=0; index<static_cast<int>(vecCWBB.size()); ++index)
    {
        CWBB& existing = vecCWBB.at(index);
        ENUM_ReportPeriodMatch match = eReportPeriodIndeterminate;
        if (hasBalanceSheet && existing.zcfzb.isEmpty() && !existing.lrb.isEmpty())
            match = CompareReportPeriods(GetReportPeriod(cwbb.zcfzb), GetReportPeriod(existing.lrb));
        else if (hasIncomeStatement && existing.lrb.isEmpty() && !existing.zcfzb.isEmpty())
            match = CompareReportPeriods(GetReportPeriod(existing.zcfzb), GetReportPeriod(cwbb.lrb));
        else
            continue;

        if (match == eReportPeriodExact || match == eReportDateFallback)
            matchingIndexes.push_back(index);
    }

    if (matchingIndexes.size() > 1)
    {
        const ReportPeriodValue period = hasBalanceSheet
                ? GetReportPeriod(cwbb.zcfzb) : GetReportPeriod(cwbb.lrb);
        strError = "同一报告期间存在多份候选报表，无法唯一配对："
                + GetReportPeriodText(period);
        return false;
    }

    const QString& issuer = hasBalanceSheet ? balanceIssuer : incomeIssuer;
    if (matchingIndexes.size() == 1)
    {
        if (DifferentIssuers(issuer, pendingIssuers.take(matchingIndexes.front()))) {
            strError = Message(Issue::DifferentCompanies);
            return false;
        }
        CWBB& existing = vecCWBB.at(matchingIndexes.front());
        if (hasBalanceSheet)
            existing.zcfzb = cwbb.zcfzb;
        else
            existing.lrb = cwbb.lrb;
        return true;
    }

    pendingIssuers.insert(static_cast<int>(vecCWBB.size()), issuer);
    vecCWBB.push_back(cwbb);
    return true;
}
}

bool ParseCWTJ::ParseZCFZB(QString &strFileName, CWBB &cwbb, QString &strError)
{
    std::unique_ptr<FinancialWorkbookReader> reader = CreateDefaultFinancialWorkbookReader();
    FinancialWorkbook book;
    if (!reader->Read(strFileName, book, strError))
        return false;
    int nSheetCount = book.SheetCount();
    if (nSheetCount <= 0)
    {
        strError = strFileName + "\n该文件未包含有效的Sheet页";
        return false;
    }

    bool bHaveCWBBSheet = false;
    QString strSubError;
    for (int i=0; i<nSheetCount; ++i) // 检查每一个Sheet页的内容
    {
        const FinancialWorksheet* sheet = book.SheetAt(i);
        ENUM_CWBB_Type eType = GetSheetCWBBType(sheet);
        switch (eType)
        {
        case eCWBB_none:
            break;
        case eCWBB_zcfzb:
            if (GetZCFZB_Content(sheet, cwbb.zcfzb, strSubError))
                bHaveCWBBSheet = true;
            break;
        case eCWBB_lrb:
            /*if (GetLRB_Content(sheet, cwbb.lrb, strSubError))
                bHaveCWBBSheet = true;*/
            break;
        case eCWBB_xjllb:
            break;
        }
    }

    if (!bHaveCWBBSheet)
    {
        strError = strFileName + "\n该文件未包含有效的【资产负债表】内容";
        return false;
    }

    if (cwbb.zcfzb.isEmpty())
    {
        strError = strFileName + "\n该文件未解析出资产负债表中的元素";
        return false;
    }

    return true;
}

bool ParseCWTJ::ParseSelectFiles(vector<QString> &vecFileFullPath, vector<CWBB> &vecCWBB, QString &strError)
{
    std::unique_ptr<FinancialWorkbookReader> reader = CreateDefaultFinancialWorkbookReader();
    return ParseSelectFiles(vecFileFullPath, vecCWBB, strError, *reader);
}

bool ParseCWTJ::ParseSelectFiles(vector<QString> &vecFileFullPath,
                                 vector<CWBB> &vecCWBB,
                                 QString &strError,
                                 FinancialWorkbookReader& reader)
{
    QHash<int, QString> pendingIssuers;
    strError.clear();
    for (QString strFileName : vecFileFullPath)
    {
        FinancialWorkbook book;
        if (!reader.Read(strFileName, book, strError)) {
            vecCWBB.clear();
            return false;
        }
        int nSheetCount = book.SheetCount();
        if (nSheetCount <= 0)
        {
            strError = Message(Issue::MissingStatements);
            vecCWBB.clear();
            return false;
        }

        bool bHaveCWBBSheet = false;
        bool hasQuarterComparison = false;
        int ordinaryIncomeSheets = 0;
        const bool isPdf = strFileName.endsWith(QStringLiteral(".pdf"), Qt::CaseInsensitive);
        QString strSubError;
        QString balanceIssuer, incomeIssuer;
        CWBB cwbb;
        for (int i=0; i<nSheetCount; ++i) // 检查每一个Sheet页的内容
        {
            const FinancialWorksheet* sheet = book.SheetAt(i);
            ENUM_CWBB_Type eType = GetSheetCWBBType(sheet);
            switch (eType)
            {
            case eCWBB_none:
                break;
            case eCWBB_zcfzb:
            case eCWBB_lrb:
            {
                const bool balance = eType == eCWBB_zcfzb;
                if (isPdf && !balance && IsQuarterComparisonIncome(sheet)) {
                    hasQuarterComparison = true;
                    break;
                }
                if (!balance) ++ordinaryIncomeSheets;
                strSubError.clear();
                const bool parsed = balance ? GetZCFZB_Content(sheet, cwbb.zcfzb, strSubError)
                                            : GetLRB_Content(sheet, cwbb.lrb, strSubError);
                if (!parsed || (balance ? cwbb.zcfzb.isEmpty() : cwbb.lrb.isEmpty()))
                {
                    strError = strSubError.isEmpty()
                        ? Message(balance ? Issue::BalanceItems : Issue::IncomeAmounts) : strSubError;
                    vecCWBB.clear();
                    return false;
                }
                const QString issuer = HeaderIssuer(sheet);
                QString& previous = balance ? balanceIssuer : incomeIssuer;
                if (DifferentIssuers(previous, issuer)) {
                    strError = Message(Issue::DifferentCompanies);
                    vecCWBB.clear();
                    return false;
                }
                if (!issuer.isEmpty()) previous = issuer;
                bHaveCWBBSheet = true;
                break;
            }
            case eCWBB_xjllb:
                break;
            }
        }

        if (hasQuarterComparison && ordinaryIncomeSheets != 1)
        {
            strError = Message(Issue::MissingMainIncome);
            vecCWBB.clear();
            return false;
        }
        if (!bHaveCWBBSheet)
        {
            strError = Message(Issue::MissingStatements);
            vecCWBB.clear();
            return false;
        }

        if (!AddParsedReport(cwbb, vecCWBB, balanceIssuer, incomeIssuer, pendingIssuers, strError))
        {
            vecCWBB.clear();
            return false;
        }
    }

    if (vecCWBB.empty())
    {
        strError = "未解析到任何的财务报表数据";
        return false;
    }
    else
    {
        int balanceOnlyIndex = -1;
        int incomeOnlyIndex  = -1;
        for (int index=0; index<static_cast<int>(vecCWBB.size()); ++index)
        {
            CWBB& cwbb = vecCWBB.at(index);
            if (!cwbb.zcfzb.isEmpty() && cwbb.lrb.isEmpty())
            {
                const ReportPeriodValue period = GetReportPeriod(cwbb.zcfzb);
                if (!HasCompleteReportPeriod(period) && !period.dateReported.isValid())
                {
                    strError = "资产负债表的报告期间缺失或不完整，无法与利润表配对";
                    vecCWBB.clear();
                    return false;
                }
                if (balanceOnlyIndex < 0)
                    balanceOnlyIndex = index;
            }
            else if (cwbb.zcfzb.isEmpty() && !cwbb.lrb.isEmpty())
            {
                const ReportPeriodValue period = GetReportPeriod(cwbb.lrb);
                if (!HasCompleteReportPeriod(period) && !period.dateReported.isValid())
                {
                    strError = "利润表的报告期间缺失或不完整，无法与资产负债表配对";
                    vecCWBB.clear();
                    return false;
                }
                if (incomeOnlyIndex < 0)
                    incomeOnlyIndex = index;
            }
        }

        if (balanceOnlyIndex >= 0 && incomeOnlyIndex >= 0)
        {
            const auto balancePeriod = GetReportPeriod(vecCWBB.at(balanceOnlyIndex).zcfzb);
            const auto incomePeriod = GetReportPeriod(vecCWBB.at(incomeOnlyIndex).lrb);
            if (CompareReportPeriods(balancePeriod, incomePeriod) == eReportPeriodIndeterminate)
                strError = "资产负债表或利润表的报告期间缺失或不完整，无法可靠配对";
            else
                strError = "资产负债表与利润表报告期间不匹配：资产负债表 "
                        + GetReportPeriodText(balancePeriod) + "；利润表 " + GetReportPeriodText(incomePeriod);
            vecCWBB.clear();
            return false;
        }

        if (balanceOnlyIndex >= 0 || incomeOnlyIndex >= 0)
        {
            strError = Message(vecCWBB.size() != 1 ? Issue::UnpairedStatements
                             : balanceOnlyIndex >= 0 ? Issue::MissingIncome : Issue::MissingBalance);
            vecCWBB.clear();
            return false;
        }
    }

    return true;
}

bool ParseCWTJ::ParseSelectFiles(vector<QString>& vecFileFullPath, vector<CW3B> &vecCW3B, QString& strError)
{
    std::unique_ptr<FinancialWorkbookReader> reader = CreateDefaultFinancialWorkbookReader();
    for (QString strFileName : vecFileFullPath)
    {
        FinancialWorkbook book;
        if (!reader->Read(strFileName, book, strError))
            return false;
        int nSheetCount = book.SheetCount();
        if (nSheetCount <= 0)
        {
            strError = strFileName + "\n该文件未包含有效的Sheet页";
            return false;
        }

        bool bHaveCWBBSheet = false;
        QString strSubError;
        CW3B cw3b;
        for (int i=0; i<nSheetCount; ++i) // 检查每一个Sheet页的内容
        {
            const FinancialWorksheet* sheet = book.SheetAt(i);
            ENUM_CWBB_Type eType = GetSheetCWBBType(sheet);
            switch (eType)
            {
            case eCWBB_none:
                break;
            case eCWBB_zcfzb:
                if (GetZCFZB_Content(sheet, cw3b.zcfzb, strSubError))
                {
                    bHaveCWBBSheet = true;
                }
                break;
            case eCWBB_lrb:
                if (GetLRB_Content(sheet, cw3b.lrb, strSubError))
                {
                    bHaveCWBBSheet = true;
                }
                break;
            case eCWBB_xjllb:
                break;
            }
        }

        if (!bHaveCWBBSheet)
        {
            strError = strFileName + "\n该文件未包含有效的【资产负债表】或【利润表】内容";
            return false;
        }
    }

    return true;
}

bool ParseCWTJ::GetZCFZB_Content(const FinancialWorksheet*sheet, ZCFZB_New &zcfzb, QString &strError)
{
    QString strValue, strTemp, strLog;
    double dValue = 0.0f;
    int nTotalRow = sheet->lastRow();
    int nTotalCol = sheet->lastColumn();

    // 第一次循环：确定标题所在位置
    ZCFZB_Location rectbsrq, rectssq, rectbzdw, rectldzc, rectldfz, recthcleft, recthcright, rectzc, rectfzhsyzqy, rectqmleft, rectqmright, rectqcleft, rectqcright;
    ZCFZB_Location rectleftMaxtop; // 注意变量的命名规则，延用了pdf解析那里的风格
    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (!NormalizeReportCurrencyUnit(strValue).isEmpty())
                zcfzb.strDW = NormalizeReportCurrencyUnit(strValue);
            if (strValue.indexOf("公司")>0 && strValue.indexOf("归属于")==-1)
            {
                zcfzb.strGS = FinancialHeaderCompany(strValue);
                rectbzdw = ZCFZB_Location(i, j);
            }
            else if (strValue.indexOf("流动资产")==0 && strValue.indexOf("合计")<0 && strValue.indexOf("总计")<0)
                rectldzc = ZCFZB_Location(i, j);
            else if ((strValue.indexOf("流动负债")==0 || strValue.indexOf("短期负债")==0) && strValue.indexOf("合计")<0 && strValue.indexOf("总计")<0)
                rectldfz = ZCFZB_Location(i, j);
            else if (strValue.indexOf(":")>=0 || strValue.indexOf("：")>=0)
            {
                int nColonIndex = strValue.indexOf(":");
                if (nColonIndex < 0)
                    nColonIndex = strValue.indexOf("：");
                strTemp = strValue.right(strValue.length()-nColonIndex-1);
                if (!strTemp.isEmpty())
                {
                    if (!(CityDataManager::getInstance()->matchCity(strTemp).isEmpty()))
                    {
                        rectbzdw    = ZCFZB_Location(i, j);
                        zcfzb.strGS = strTemp;
                    }
                    else if (strValue.left(nColonIndex) == "编制单位")
                    {
                        rectbzdw    = ZCFZB_Location(i, j);
                        zcfzb.strGS = strTemp;
                    }
                }
                else
                {
                    strTemp = strValue.left(nColonIndex);
                    if (strTemp.indexOf("编制单位") >= 0)
                    {
                        rectbzdw    = ZCFZB_Location(i, j);
                        zcfzb.strGS = "***";
                    }
                }
            }
            else if (!(CityDataManager::getInstance()->matchCity(strValue).isEmpty()))
            {
                rectbzdw    = ZCFZB_Location(i, j);
                zcfzb.strGS = strValue;
            }
        }
    }
    if (rectbzdw.nrow == -1) // 不做强制校验行不行
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::BalanceMissingIssuer);
        zcfzb.strGS = "未知有限公司";
        //return false;
    }
    if (rectldzc.nrow == -1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::BalanceMissingAssets);
        strError = Message(Issue::BalanceAssets);
        return false;
    }
    if (rectldfz.nrow == -1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::BalanceMissingLiabilities);
        strError = Message(Issue::BalanceLiabilities);
        return false;
    }

    // 资产负债表的栏次标题可能是一行，也可能拆成“期末 / 余额”等多行。
    // 从“流动资产”上方就近查找包含期末栏次的实际标题行，兼容 PDF
    // 中常见的三行复合表头，同时不改变 Excel 的单行/双行处理结果。
    int amountTitleRow = -1;
    const int firstCandidateTitleRow = qMax(0, rectldzc.nrow - 6);
    for (int i=rectldzc.nrow-1; i>=firstCandidateTitleRow; --i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (strValue.indexOf("期末")==0 || strValue.indexOf("本期")==0 || strValue.indexOf("年末")==0
                     || strValue.indexOf("月末")==0 || strValue.indexOf("季末")==0 || strValue.indexOf("半年末")==0
                     || strValue.indexOf("报告期")==0 || strValue.indexOf("当期")==0 || strValue.indexOf("年终")==0 || strValue.indexOf("年度")==0)
            {
                amountTitleRow = i;
                break;
            }
        }

        if (amountTitleRow >= 0)
            break;
    }

    // 第二次循环，解析标题内容
    vector<ZCFZB_Location> veczc_Number;
    vector<ZCFZB_Location> vecfzhsyzqy_Number;
    vector<ZCFZB_Item> veczc_Item;
    vector<ZCFZB_Item> vecfzhsyzqy_Item;
    FinancialHeaderDates headerDates;
    int liabilityTotalRow = -1;
    bool hasEquityDetail = false, hasEquityTotal = false;
    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (i==amountTitleRow)
            {
                if (strValue.indexOf("期末")==0 || strValue.indexOf("本期")==0 || strValue.indexOf("年末")==0
                         || strValue.indexOf("月末")==0 || strValue.indexOf("季末")==0 || strValue.indexOf("半年末")==0
                         || strValue.indexOf("报告期")==0 || strValue.indexOf("当期")==0 || strValue.indexOf("年终")==0 || strValue.indexOf("年度")==0)
                    SetLeftRightLocation(rectqmleft, rectqmright, ZCFZB_Location(i, j));
                else if (strValue=="序号" || strValue=="行次" || strValue=="行号" || strValue=="编号")
                    SetLeftRightLocation(recthcleft, recthcright, ZCFZB_Location(i, j));
                else if (j == rectldzc.ncol)
                    rectzc = ZCFZB_Location(i, j);
                else if (j == rectldfz.ncol)
                    rectfzhsyzqy = ZCFZB_Location(i, j);
                else if (strValue.indexOf("期初")==0 || strValue.indexOf("年初")==0
                         || strValue.indexOf("月初")==0 || strValue.indexOf("季初")==0
                         || strValue.indexOf("上期")==0 || strValue.indexOf("上年")==0)
                    SetLeftRightLocation(rectqcleft, rectqcright, ZCFZB_Location(i, j));
            }

            if (i<rectldzc.nrow) headerDates.Read(strValue);

            //if (i>=rectldzc.nrow && isDigitStr(strValue) && (strValue.indexOf(".")>=0 || strValue=="0")) // 以前是这样的，但感觉判断的方式不对
            if (i>=rectldzc.nrow && isDigitStr(strValue) && (strValue.indexOf(".")>=0 || strValue=="0")) // 以前是这样的，但感觉判断的方式不对
            {
                if (j < rectldfz.ncol)
                    InsertNumber(veczc_Number, ZCFZB_Location(i, j));
                else
                    InsertNumber(vecfzhsyzqy_Number, ZCFZB_Location(i, j));
            }

            if (i>=rectldzc.nrow && IsChineseStr(strValue))
            {
                ZCFZB_Item item;
                strTemp = strValue;
                strTemp.replace("（", "(");
                strTemp.replace("）", ")");
                if (j >= rectldfz.ncol && strTemp == "负债合计") liabilityTotalRow = i;
                if (j >= rectldfz.ncol && liabilityTotalRow >= 0 && i > liabilityTotalRow
                    && (strTemp == "实收资本" || strTemp == "实收资本(或股本)" || strTemp == "股本"
                        || strTemp == "资本公积" || strTemp == "盈余公积" || strTemp == "未分配利润")) hasEquityDetail = true;
                if (j >= rectldfz.ncol && liabilityTotalRow >= 0 && i > liabilityTotalRow
                    && HasFinancialAmount(sheet, i, rectqcright.ncol)
                    && HasFinancialAmount(sheet, i, rectqmright.ncol))
                {
                    if (hasEquityDetail && strTemp == "所有者权益(或股东权益)") strTemp += "合计";
                    else if (hasEquityTotal && strTemp == "负债和所有者者权益") strTemp = "负债和所有者权益合计";
                }
                if (strTemp == "所有者权益(或股东权益)合计") hasEquityTotal = true;
                item.strName  = strTemp;
                item.rectThis.setLeft(i);
                item.rectThis.setTop(j);

                if (j < rectldfz.ncol)
                    InsertZCFZBItem(veczc_Item, item);
                else
                    InsertZCFZBItem(vecfzhsyzqy_Item, item);
            }
        }
    }
    if (!headerDates.Apply(zcfzb, strError)) {
        strError = Message(Issue::BalanceDates);
        return false;
    }

    if (rectqmleft.nrow==-1 || rectqmright.nrow==-1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::BalanceMissingClosing);
        strError = Message(Issue::BalanceClosing);
        return false;
    }
    const int titleRow = amountTitleRow >= 0 ? amountTitleRow : rectldzc.nrow - 1;
    if (rectzc.nrow == -1)
        rectzc = ZCFZB_Location(titleRow, rectldzc.ncol);
    if (rectfzhsyzqy.nrow == -1)
        rectfzhsyzqy = ZCFZB_Location(titleRow, rectldfz.ncol);
    if (rectqcleft.nrow==-1 || rectqcright.nrow==-1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::BalanceMissingOpening);
        strError = Message(Issue::BalanceOpening);
        return false;
    }

    SortZCFZB(veczc_Item, zcfzb, veczc_Number);
    SortZCFZB(vecfzhsyzqy_Item, zcfzb, vecfzhsyzqy_Number); // 到这里，资产负债表里面的几个大的合计项目都出来了，但是合计项目包含的子项没有添加进来

    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (i == titleRow)
            {
                if (j == rectqcleft.ncol)
                {
                    if (zcfzb.strQCName.isEmpty())
                        zcfzb.strQCName = strValue;
                }
                else if (j == rectqmleft.ncol)
                {
                    if (zcfzb.strQMName.isEmpty())
                        zcfzb.strQMName = strValue;
                }
            }

            strValue.remove(",");
            if (isJEStr(strValue) && strValue!="0"
                    && (j==rectqcleft.ncol || j==rectqcright.ncol || j==rectqmleft.ncol || j==rectqmright.ncol))
            {
                strValue.remove(',');
                strValue.remove(QStringLiteral("，"));

                if (i < rectldzc.nrow)
                    continue;

                if (j < rectfzhsyzqy.ncol) // 是左侧的资产部分
                {
                    if (j==rectqmleft.ncol || j==rectqmright.ncol) // 是期末内容
                        InsertItem(zcfzb, veczc_Item, strValue.toDouble(), ZCFZB_Location(i, j), true, false);
                    else
                        InsertItem(zcfzb, veczc_Item, strValue.toDouble(), ZCFZB_Location(i, j), true, true);
                }
                else if (j > rectfzhsyzqy.ncol)
                {
                    if (j==rectqmleft.ncol || j==rectqmright.ncol)
                        InsertItem(zcfzb, vecfzhsyzqy_Item, strValue.toDouble(), ZCFZB_Location(i, j), false, false);
                    else
                        InsertItem(zcfzb, vecfzhsyzqy_Item, strValue.toDouble(), ZCFZB_Location(i, j), false, true);
                }
            }
        }
    }

    for (size_t i=0; i<zcfzb.vecItem.size(); ++i)
    {
        ZCFZB_Item item = zcfzb.vecItem.at(i);
        if (item.dqc==0.0f && item.dqm==0.0f)
        {
            double dqc = 0.0f;
            double dqm = 0.0f;
            for (size_t j=0; j<item.vecSubItem.size(); ++j)
            {
                dqc += item.vecSubItem.at(j).dqc;
                dqm += item.vecSubItem.at(j).dqm;
            }

            zcfzb.vecItem.at(i).dqc = dqc;
            zcfzb.vecItem.at(i).dqm = dqm;
        }
    } // 做了防止合计部分没有值，自动取子科目的值相加

    if (zcfzb.strDW.isEmpty())
        zcfzb.strDW = QStringLiteral("元");
    return true;
}

void ParseCWTJ::InsertItem(ZCFZB_New& zcfzb, vector<ZCFZB_Item>& vecTextItem, double dValue, ZCFZB_Location rectTemp,
                           bool bzc/*=true*/, bool bqc/*=true*/)
{
    QString strName, strTemp;
    for (size_t itext=0; itext<vecTextItem.size(); ++itext)
    {
        ZCFZB_Item item = vecTextItem.at(itext);
        if (rectTemp.nrow == item.rectThis.left()) // 就认为是对应的文字
            strName += item.strName;

        if (item.rectThis.left() > rectTemp.nrow)
            break;
    }

    if (strName.isEmpty())
        return;

    strName = strName.remove(QRegExp("\\s"));
    if (strName.right(1)==":" || strName.right(1)=="：")
        strName = strName.left(strName.length()-1);
    size_t i = 0;
    for (i=0; i<zcfzb.vecItem.size(); ++i)
    {
        strTemp = zcfzb.vecItem.at(i).strName;
        if (strTemp.indexOf("负债") >= 0)
            break;
    }

    if (bzc)
    {
        for (int j=0; j<i; ++j)
        {
            ZCFZB_Item item = zcfzb.vecItem.at(j);
            if (item.strName == strName)
            {
                if (bqc)
                    zcfzb.vecItem.at(j).dqc = dValue;
                else
                    zcfzb.vecItem.at(j).dqm = dValue;
            }
            else
            {
                if (rectTemp.nrow>item.rectTop.left() && rectTemp.nrow<item.rectBottom.left()) // 是在这个区间的
                {
                    int k = 0;
                    for (; k<zcfzb.vecItem.at(j).vecSubItem.size(); ++k)
                    {
                        ZCFZB_Item subitem = zcfzb.vecItem.at(j).vecSubItem.at(k);
                        if (subitem.strName == strName)
                        {
                            if (bqc)
                                zcfzb.vecItem.at(j).vecSubItem.at(k).dqc = dValue;
                            else
                                zcfzb.vecItem.at(j).vecSubItem.at(k).dqm = dValue;
                            break;
                        }
                    }

                    if (k == zcfzb.vecItem.at(j).vecSubItem.size()) // 没找到
                    {
                        ZCFZB_Item insertitem;
                        insertitem.strName = strName;
                        if (bqc)
                            insertitem.dqc = dValue;
                        else
                            insertitem.dqm = dValue;
                        zcfzb.vecItem.at(j).vecSubItem.push_back(insertitem);
                    }
                }
            }
        }
    }
    else
    {
        for (; i<zcfzb.vecItem.size(); ++i)
        {
            ZCFZB_Item item = zcfzb.vecItem.at(i);
            if (item.strName == strName)
            {
                if (bqc)
                    zcfzb.vecItem.at(i).dqc = dValue;
                else
                    zcfzb.vecItem.at(i).dqm = dValue;
            }
            else
            {
                if (rectTemp.nrow>item.rectTop.left() && rectTemp.nrow<item.rectBottom.left()) // 是在这个区间的
                {
                    int k = 0;
                    for (; k<zcfzb.vecItem.at(i).vecSubItem.size(); ++k)
                    {
                        ZCFZB_Item subitem = zcfzb.vecItem.at(i).vecSubItem.at(k);
                        if (subitem.strName == strName)
                        {
                            if (bqc)
                                zcfzb.vecItem.at(i).vecSubItem.at(k).dqc = dValue;
                            else
                                zcfzb.vecItem.at(i).vecSubItem.at(k).dqm = dValue;
                            break;
                        }
                    }

                    if (k == zcfzb.vecItem.at(i).vecSubItem.size()) // 没找到
                    {
                        ZCFZB_Item insertitem;
                        insertitem.strName = strName;
                        if (bqc)
                            insertitem.dqc = dValue;
                        else
                            insertitem.dqm = dValue;
                        zcfzb.vecItem.at(i).vecSubItem.push_back(insertitem);
                    }
                }
            }
        }
    }
}

bool ParseCWTJ::IsInNumbers(QRect rectTemp, vector<ZCFZB_Location> &vec)
{
    for (ZCFZB_Location rc : vec)
    {
        if (rectTemp.left()==rc.nrow && rectTemp.top()==rc.ncol)
            return true;
    }
    return false;
}

void ParseCWTJ::SortZCFZB(vector<ZCFZB_Item> &vecItem, ZCFZB_New &zcfzb, vector<ZCFZB_Location> &vec)
{
    QString strBegin, strTemp;
    ZCFZB_Location rectbegin;
    for (size_t i=0; i<vecItem.size(); ++i)
    {
        ZCFZB_Item subitem = vecItem.at(i);

        if (strBegin.isEmpty())
            strBegin = subitem.strName;
        if (rectbegin.nrow == -1)
            rectbegin = ZCFZB_Location(subitem.rectThis.left(), subitem.rectThis.top());

        strTemp = subitem.strName.remove(QRegExp("\\s"));
        if ((strTemp.right(1)=="计" || strTemp.right(2)=="合计" || strTemp.right(2)=="总计" || strTemp.right(3)=="合计：" || strTemp.right(3)=="合计:"
                || strTemp.right(3)=="总计：" || strTemp.right(3)=="总计:")
                && strTemp.indexOf("归属于")==-1 && strTemp.indexOf("母公司")==-1) // 其实不管配对与不配对，都得这样处理，会有归属于母公司的情况，陶良升于2026-07-18修改
        {
            strTemp = strBegin;
            if (strTemp.right(1)==":" || strTemp.right(1)=="：")
                strTemp = strTemp.left(strTemp.length()-1);
            strTemp = strTemp.remove(QRegExp("\\s"));

            QString strName = subitem.strName;
            /*if (!IsInNumbers(subitem.rectThis, vec))
            {
                if (i > 0)
                {
                    if (!IsInNumbers(vecItem.at(i-1).rectThis, vec))
                        strName = vecItem.at(i-1).strName + strName;
                }
            } // 把名称完善，名称有可能是两行拼起来的*/

            // Some balance sheets start equity directly with paid-in capital,
            // without a separate section heading. The preceding liability total
            // and exact equity subtotal delimit that block; its first detail
            // must not be treated as a heading and discarded.
            const bool missingEquityHeading = strName == "所有者权益(或股东权益)合计"
                && (strTemp == "实收资本" || strTemp == "实收资本(或股本)" || strTemp == "股本"
                    || strTemp == "资本公积" || strTemp == "盈余公积" || strTemp == "未分配利润")
                && !zcfzb.vecItem.empty() && zcfzb.vecItem.back().strName == "负债合计";
            if (strName.indexOf(strTemp) >= 0 || missingEquityHeading)
            {
                ZCFZB_Item item;
                item.strName = strName;
                if (item.strName.right(1)==":" || item.strName.right(1)=="：")
                    item.strName = item.strName.left(item.strName.length()-1);
                item.strName = item.strName.remove(QRegExp("\\s"));
                item.rectTop.setLeft(missingEquityHeading ? zcfzb.vecItem.back().rectBottom.left() : rectbegin.nrow);
                item.rectTop.setTop(rectbegin.ncol); // = rectbegin;
                item.rectBottom.setLeft(subitem.rectThis.left());
                item.rectBottom.setTop(subitem.rectThis.top());
                // item.rectBottom = subitem.rectThis;
                zcfzb.vecItem.push_back(item); // 流动资产合计、非流动资产合计 或者 流动资产合计、长期投资合计、固定资产合计、无形资产及其他资产

                strBegin.clear();
                rectbegin.nrow = -1;
                rectbegin.ncol = -1;
                continue;
            }
            else
            {
                if (rectbegin.ncol == subitem.rectThis.top()) // 自己独成一行
                {
                    ZCFZB_Item item;
                    item.strName = strName;
                    if (item.strName.right(1)==":" || item.strName.right(1)=="：")
                        item.strName = item.strName.left(item.strName.length()-1);
                    item.strName = item.strName.remove(QRegExp("\\s"));
                    item.rectTop.setLeft(rectbegin.nrow);
                    item.rectTop.setTop(rectbegin.ncol); // = rectbegin;
                    item.rectBottom.setLeft(subitem.rectThis.left());
                    item.rectBottom.setTop(subitem.rectThis.top());
                    // item.rectBottom = subitem.rectThis;
                    zcfzb.vecItem.push_back(item); // 资产合计、负债和所有者权益（或股东权益）合计

                    strBegin.clear();
                    rectbegin.nrow = -1;
                    rectbegin.ncol = -1;
                    continue;
                }
                else // 前面没有呼应的，自己也不是独立成行，那前面有不配对的内容，这里会出现超长换行的情况吗？看似好像不会
                {
                    if (i > 0)
                    {
                        for (int j=i-1; j>=0; --j)
                        {
                            ZCFZB_Item deleitem = vecItem.at(j);
                            if (deleitem.rectThis.left() == rectbegin.nrow)
                            {
                                ZCFZB_Item item;
                                item.strName = deleitem.strName;
                                if (item.strName.right(1)==":" || item.strName.right(1)=="：")
                                    item.strName = item.strName.left(item.strName.length()-1);
                                item.strName = item.strName.remove(QRegExp("\\s"));
                                item.rectTop.setLeft(rectbegin.nrow);
                                item.rectTop.setTop(rectbegin.ncol); // = rectbegin;
                                item.rectBottom.setLeft(vecItem.at(i-1).rectThis.left());
                                item.rectBottom.setTop(vecItem.at(i-1).rectThis.top());
                                //item.rectBottom = vecItem.at(i-1).rectThis;
                                zcfzb.vecItem.push_back(item);
                                break;
                            }
                        }

                        subitem = vecItem.at(i);
                        ZCFZB_Item item2;
                        item2.strName = subitem.strName;
                        if (item2.strName.right(1)==":" || item2.strName.right(1)=="：")
                            item2.strName = item2.strName.left(item2.strName.length()-1);
                        item2.strName = item2.strName.remove(QRegExp("\\s"));
                        item2.rectTop.setLeft(subitem.rectThis.left());
                        item2.rectTop.setTop(subitem.rectThis.top());
                        //item2.rectTop = subitem.rectThis;
                        item2.rectBottom.setLeft(subitem.rectThis.left());
                        item2.rectBottom.setTop(subitem.rectThis.top());
                        //item2.rectBottom = subitem.rectThis;
                        zcfzb.vecItem.push_back(item2);

                        strBegin.clear();
                        rectbegin.nrow = -1;
                        rectbegin.ncol = -1;
                        continue;
                    }
                }
            }
        }
    }
}

void ParseCWTJ::InsertZCFZBItem(vector<ZCFZB_Item> &vecZCFZB_Item, ZCFZB_Item &item)
{
    if (vecZCFZB_Item.empty())
        vecZCFZB_Item.push_back(item);
    else
    {
        vector<ZCFZB_Item>::iterator it = vecZCFZB_Item.begin();
        for (; it!=vecZCFZB_Item.end(); ++it)
        {
            if (it->rectThis.top() > item.rectThis.top())
            {
                it = vecZCFZB_Item.insert(it, item);
                break;
            }
        }
        if (it == vecZCFZB_Item.end())
            vecZCFZB_Item.push_back(item);
    }
}

bool ParseCWTJ::IsChineseStr(QString &strValue)
{
    QString strLeft, strOne;
    for (int i=0; i<strValue.length(); ++i)
    {
        strOne = strValue.mid(i, 1);
        if (!isDigitStr(strOne) && strOne!="," && strOne!="，" && strOne!="." && strOne!="-")
            strLeft += strOne;
        else // 是数字的情况
        {
            /*if (!strLeft.isEmpty())
            {
                lstText.push_back(strLeft);
                strLeft.clear();
            }*/
            return false;
        }
    }
    if (!strLeft.isEmpty())
        return true;
    else
        return false;
}

void ParseCWTJ::InsertNumber(vector<ZCFZB_Location> &vec, ZCFZB_Location rectTemp)
{
    if (vec.empty())
        vec.push_back(rectTemp);
    else
    {
        vector<ZCFZB_Location>::iterator it = vec.begin();
        for (; it!=vec.end(); ++it)
        {
            if (it->nrow > rectTemp.nrow)
            {
                it = vec.insert(it, rectTemp);
                break;
            }
            else if (it->nrow == rectTemp.nrow)
                return;
        }

        if (it == vec.end())
            vec.push_back(rectTemp);
    }
}

void ParseCWTJ::SetLeftRightLocation(ZCFZB_Location &rectleft, ZCFZB_Location &rectright, ZCFZB_Location rectTemp)
{
    if (rectleft.ncol == -1)
        rectleft = rectTemp;
    else
    {
        if (rectTemp.ncol > rectleft.ncol)
            rectright = rectTemp;
        else
        {
            rectright = rectleft;
            rectleft  = rectTemp;
        }
    }
}

bool ParseCWTJ::GetZCFZB_Content(const FinancialWorksheet*sheet, ZCFZB &zcfzb, QString &strError)
{
    QString strValue;
    double dValue = 0.0f;
    int nTotalRow = sheet->lastRow();
    int nTotalCol = sheet->lastColumn();
    int nhbzj_row     = -1;
    int nch_row       = -1;
    int nldzchj_row   = -1;
    // 关于固定资产存在的几种情况：
    // 1）只有“固定资产”这一项内容的，如湖北百旺在电子税局导出的报表
    // 2）有“固定资产：”但是没有值，然后依次有：“固定资产原价”、“减：累计折旧”、“固定资产净值”、“减：固定资产减值准备”、“固定资产净额”，如慧晟在电子税局导出的报表
    // 3）有“固定资产原价”、“减：累计折旧”、“固定资产账面价值”，如拿到的几个小公司的报表
    int ngdzc_row     = -1;
    int ngdzcyj_row   = -1;
    int ngdzcljzj_row = -1;
    int ngdzcjz_row   = -1;
    int ngdzcjzzb_row = -1;
    int ngdzcje_row   = -1;
    int ngdzczmjz_row = -1;
    int nfldzchj_row  = -1;
    int nzchj_row     = -1;
    int nldfzhj_row   = -1;
    int ncqjk_row     = -1;
    int nyfzq_row     = -1;
    int ncqyfk_row    = -1;
    int nzxyfk_row    = -1;
    int nqtcqfz_row   = -1;
    int ncqfzhj_row   = -1;
    int nfldfzhj_row  = -1;
    int nfzhj_row     = -1;
    int nsyzqyhj_row  = -1;
    int nfzhsyzqyhj_row = -1;

    int nqm_row       = -1;
    int nqm_left_col  = -1;
    int nqm_right_col = -1;
    int nqc_left_col  = -1;
    int nqc_right_col = -1;

    int nxm_left_col  = -1;
    int nxm_right_col = -1;

    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (strValue.contains("货币资金"))
            {
                nhbzj_row    = i;
                nxm_left_col = j;
            }
            else if (strValue.contains("存货"))
                nch_row = i;
            else if (strValue.contains("流动资产合计"))
                nldzchj_row = i;
            else if (strValue == "固定资产")
                ngdzc_row = i;
            else if (strValue.contains("固定资产原价"))
                ngdzcyj_row = i;
            else if (strValue.contains("累计折旧"))
                ngdzcljzj_row = i;
            else if (strValue.contains("固定资产净值"))
                ngdzcjz_row = i;
            else if (strValue.contains("固定资产减值准备"))
                ngdzcjzzb_row = i;
            else if (strValue.contains("固定资产净额"))
                ngdzcje_row = i;
            else if (strValue.contains("固定资产账面价值"))
                ngdzczmjz_row = i;
            else if (strValue == "非流动资产合计")
                nfldzchj_row = i;
            else if (strValue == "资产合计")
                nzchj_row = i;
            else if (strValue == "流动负债合计")
                nldfzhj_row = i;
            else if (strValue == "长期借款")
                ncqjk_row = i;
            else if (strValue == "应付债券")
                nyfzq_row = i;
            else if (strValue == "长期应付款")
                ncqyfk_row = i;
            else if (strValue == "专项应付款")
                nzxyfk_row = i;
            else if (strValue == "其他长期负债")
                nqtcqfz_row = i;
            else if (strValue == "长期负债合计")
                ncqfzhj_row = i;
            else if (strValue == "非流动负债合计")
                nfldfzhj_row = i;
            else if (strValue == "负债合计")
            {
                nfzhj_row     = i;
                nxm_right_col = j;
            }
            else if (strValue=="所有者权益（或股东权益）合计" || strValue=="所有者权益(或股东权益)合计"
                     || strValue=="所有者权益（或股东权益)合计" || strValue=="所有者权益(或股东权益）合计"
                     || strValue=="所有者权益合计")
                nsyzqyhj_row = i;
            else if (strValue=="负债和所有者权益（或股东权益）合计" || strValue=="负债和所有者权益(或股东权益)合计"
                     || strValue=="负债和所有者权益（或股东权益)合计" || strValue=="负债和所有者权益(或股东权益）合计"
                     || strValue=="负债和所有者权益合计")
                nfzhsyzqyhj_row = i;
            else if (strValue.indexOf("期末") == 0)
            {
                nqm_row = i;
                if (nqm_left_col == -1)
                    nqm_left_col = j;
                else
                {
                    if (j > nqm_left_col)
                        nqm_right_col = j;
                    else
                    {
                        nqm_right_col = nqm_left_col;
                        nqm_left_col  = j;
                    }
                }
            }
        }
    }

    if (ncqfzhj_row >= 0)
        zcfzb.bUseFldfz = false; // 使用的是长期负债合计，而不是“非流动负债”

    if (nqm_row==-1 || nqm_left_col==-1 || nqm_right_col==-1) // 没有找到相应的期末内容
        return false;
    else
    {
        // 以上这3个值都有的话，那么基本可以确认是“资产负债表”了
    }

    if (nqm_left_col == nxm_right_col-1) // 找到期初、期末的内容
    {
        nqc_left_col  = nqm_left_col-1;
        nqc_right_col = nqm_right_col-1;
    }
    else
    {
        nqc_left_col  = nqm_left_col+1;
        nqc_right_col = nqm_right_col+1;
    }

    int nIndex = 0;
    QString strTemp;
    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (i<nhbzj_row && strValue.indexOf("公司")>0) // 找到了公司名称
            {
                nIndex = strValue.indexOf(":");
                if (nIndex < 0)
                    nIndex = strValue.indexOf("：");

                if (nIndex < 0)
                    zcfzb.strGS = strValue;
                else
                    zcfzb.strGS = strValue.right(strValue.length()-nIndex-1);
            }

            if (i<nhbzj_row && !strValue.isEmpty() && (strValue.indexOf("年")>0 || strValue.indexOf("-")>0 || isDigitStr(strValue)))
                GetExcelDate(strValue, zcfzb.dateBSRQ);

            if (i == nhbzj_row) // 货币资金
            {
                if (j == nqc_left_col)
                    zcfzb.dhbzj_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dhbzj_qm = strValue.toDouble();
            }
            if (i == nch_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dch_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dch_qm = strValue.toDouble();
            }
            if (i == nldzchj_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dldzchj_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dldzchj_qm = strValue.toDouble();
            }
            if (i == ngdzc_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzc_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzc_qm = strValue.toDouble();
            }
            if (i == ngdzcyj_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzcyj_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzcyj_qm = strValue.toDouble();
            }
            if (i == ngdzcljzj_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzcljzj_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzcljzj_qm = strValue.toDouble();
            }
            if (i == ngdzcjz_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzcjz_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzcjz_qm = strValue.toDouble();
            }
            if (i == ngdzcjzzb_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzcjzzb_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzcjzzb_qm = strValue.toDouble();
            }
            if (i == ngdzcje_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzcje_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzcje_qm = strValue.toDouble();
            }
            if (i == ngdzczmjz_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dgdzczmjz_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dgdzczmjz_qm = strValue.toDouble();
            }
            if (i == nfldzchj_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dfldzchj_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dfldzchj_qm = strValue.toDouble();
            }
            if (i == nzchj_row)
            {
                if (j == nqc_left_col)
                    zcfzb.dzchj_qc = strValue.toDouble();
                else if (j == nqm_left_col)
                    zcfzb.dzchj_qm = strValue.toDouble();
            }

            if (i == nldfzhj_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dldfzhj_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dldfzhj_qm = strValue.toDouble();
            }
            if (i == ncqjk_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dcqjk_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dcqjk_qm = strValue.toDouble();
            }
            if (i == nyfzq_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dyfzq_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dyfzq_qm = strValue.toDouble();
            }
            if (i == ncqyfk_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dcqyfk_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dcqyfk_qm = strValue.toDouble();
            }
            if (i == nzxyfk_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dzxyfk_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dzxyfk_qm = strValue.toDouble();
            }
            if (i == nqtcqfz_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dqtcqfz_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dqtcqfz_qm = strValue.toDouble();
            }
            if (i == ncqfzhj_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dcqfzhj_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dcqfzhj_qm = strValue.toDouble();
            }
            if (i == nfldfzhj_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dfldfzhj_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dfldfzhj_qm = strValue.toDouble();
            }
            if (i == nfzhj_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dfzhj_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dfzhj_qm = strValue.toDouble();
            }
            if (i == nsyzqyhj_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dsyzqyhj_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dsyzqyhj_qm = strValue.toDouble();
            }
            if (i == nfzhsyzqyhj_row)
            {
                if (j == nqc_right_col)
                    zcfzb.dfzhsyzqyhj_qc = strValue.toDouble();
                else if (j == nqm_right_col)
                    zcfzb.dfzhsyzqyhj_qm = strValue.toDouble();
            }
        }
    }

    return true;
}

bool ParseCWTJ::GetExcelDate(QString strValue, QDate &date)
{
    if (isDigitStr(strValue))
    {
        QString strDate = excelDateToString(strValue.toInt()); // excel的日期，但是以数字的形式呈现的
        date.setDate(strDate.left(4).toInt(), strDate.mid(4, 2).toInt(), strDate.right(2).toInt());
    }
    else
    {
        int nIndex = strValue.indexOf(":");
        if (nIndex < 0)
            nIndex = strValue.indexOf("：");

        QString strTemp;
        if (nIndex < 0)
            strTemp = strValue;
        else
            strTemp = strValue.right(strValue.length()-nIndex-1);
        strValue = strTemp;

        int year  = g_timeStart.date().year();
        int month = g_timeStart.date().month();
        int day   = 1;

        nIndex = strValue.indexOf("年");
        if (nIndex < 0)
            nIndex = strValue.indexOf("-");

        if (nIndex < 0) // 是纯数字的模式
        {
            if (strValue.left(2)=="20" && isDigitStr(strValue.left(4)))
            {
                year = strValue.left(4).toInt();
                strValue = strValue.right(strValue.length()-4);
            }
            else if (isDigitStr(strValue.left(2)))
            {
                year = 2000 + strValue.left(2).toInt();
                strValue = strValue.right(strValue.length()-2);
            }
            else
                return false;

            if (strValue.at(0).isDigit() && strValue.at(1).isDigit() && (strValue.left(1).toInt()==0 || strValue.left(1).toInt()==1))
                month = strValue.left(2).toInt();
            else if (strValue.at(0).isDigit())
                month = strValue.left(1).toInt();
            else
                return false;
        }
        else
        {
            if (isDigitStr(strValue.left(nIndex)))
                year = strValue.left(nIndex).toInt();
            else
                return false;

            strValue = strValue.right(strValue.length()-nIndex-1);
            nIndex = strValue.indexOf("月");
            if (nIndex < 0)
                nIndex = strValue.indexOf("-");

            if (nIndex<0 && isDigitStr(strValue))
                month = strValue.toInt();
            else
            {
                if (isDigitStr(strValue.left(nIndex)))
                    month = strValue.left(nIndex).toInt();
                else // 会出现这种“2025年12期”的情况
                {
                    strTemp.clear();
                    for (int i=0; i<strValue.length(); ++i)
                    {
                        if (strValue.at(i).isDigit())
                            strTemp += strValue.at(i);
                        else
                            break;
                    }
                    if (strTemp.toInt()>=1 && strTemp.toInt()<=12)
                        month = strTemp.toInt();
                    else
                        return false;
                }

                strValue = strValue.right(strValue.length()-nIndex-1);
                if (!strValue.isEmpty())
                {
                    nIndex = strValue.indexOf("日");
                    if (nIndex>0 && isDigitStr(strValue.left(nIndex)))
                        day = strValue.left(nIndex).toInt();
                    else if (isDigitStr(strValue))
                        day = strValue.toInt();
                }
            }
        }

        date.setDate(year, month, day);
    }

    return true;
}

bool ParseCWTJ::GetLRB_Content(const FinancialWorksheet*sheet, LRB &lrb, QString &strError)
{
    QString strValue;
    double dValue = 0.0f;
    int nTotalRow = sheet->lastRow();
    int nTotalCol = sheet->lastColumn();
    int nyysr_row  = -1;
    int nyycb_row  = -1;
    int nsjjfj_row = -1;
    int nxsfy_row  = -1;
    int nglfy_row  = -1;
    int nyffy_row  = -1;
    int ncwfy_row  = -1;
    int nlxfy_row  = -1;
    int ntzsy_row  = -1;
    int nyylr_row  = -1;
    int nlrze_row  = -1;
    int njlr_row   = -1;

    int nqtsy_row     = -1;
    int njcktqsy_row  = -1;
    int ngyjzbdsy_row = -1;
    int nxyjzss_row   = -1;
    int nzcjzss_row   = -1;
    int nzcczsy_row   = -1;
    int nyywsr_row    = -1;
    int nyywzc_row    = -1;
    int nsdsfy_row    = -1;
    int nywzdf_row    = -1;
    int nlxsr_row     = -1;
    int ncswhjss_row  = -1;

    // 下面是关键的要找“本期”和“上期”项目了
    int nbq_row = -1;
    int nbq_col = -1;
    int nsq_row = -1;
    int nsq_col = -1;
    int nhc_row = -1;
    int nhc_col = -1;
    int nxm_row = -1;
    int nxm_col = -1;

    int ntitle_row = -1;

    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (strValue.indexOf("营业收入") >= 0)
                nyysr_row = i;
            else if (strValue.indexOf("营业成本") >= 0)
                nyycb_row = i;
            else if (strValue.indexOf("税金及附加") >= 0)
                nsjjfj_row = i;
            else if (strValue.indexOf("城市维护建设税") >= 0)
            {
                lrb.bHaveCSWHJSS = true;
                ncswhjss_row = i;
            }
            else if (strValue.indexOf("销售费用")>=0 || strValue.indexOf("营业费用")>=0)
                nxsfy_row = i;
            else if (strValue.indexOf("管理费用") >= 0)
                nglfy_row = i;
            else if (strValue.indexOf("业务招待费") >= 0)
                nywzdf_row = i;
            else if (strValue.indexOf("研发费用")>=0 || strValue.indexOf("研究费用")>=0)
                nyffy_row = i;
            else if (strValue.indexOf("财务费用") >= 0)
                ncwfy_row = i;
            else if (strValue.indexOf("利息费用") >= 0)
                nlxfy_row = i;
            else if (strValue.indexOf("利息收入") >= 0)
                nlxsr_row = i;
            else if (strValue.indexOf("投资收益")>=0 && strValue.indexOf("企业")<0) // 有可能出现这样的科目：其中：对联营企业和合营企业的投资收益
                ntzsy_row = i;
            else if (strValue.indexOf("其他收益") >= 0)
                nqtsy_row = i;
            else if (strValue.indexOf("净敞口套期收益") >= 0)
                njcktqsy_row = i;
            else if (strValue.indexOf("公允价值变动收益") >= 0)
                ngyjzbdsy_row = i;
            else if (strValue.indexOf("信用减值损失") >= 0)
                nxyjzss_row = i;
            else if (strValue.indexOf("资产减值损失") >= 0)
                nzcjzss_row = i;
            else if (strValue.indexOf("资产处置收益") >= 0)
                nzcczsy_row = i;
            else if (strValue.indexOf("营业利润") >= 0)
                nyylr_row = i;
            else if (strValue.indexOf("营业外收入") >= 0)
                nyywsr_row = i;
            else if (strValue.indexOf("营业外支出") >= 0)
                nyywzc_row = i;
            else if (strValue.indexOf("利润总额") >= 0)
                nlrze_row = i;
            else if (strValue.indexOf("所得税费用")>=0 || strValue.right(3)=="所得税")
                nsdsfy_row = i;
            else if (strValue.indexOf("净利润")>=0 && strValue.indexOf("经营")<0) // 有可能出现这样的科目： （一）持续经营净利润（净亏损以“-”号填列）
                njlr_row = i;
            else if (strValue.indexOf("项目")==0 || strValue.indexOf("科目")==0)
                ntitle_row = i;
        }
    }

    if (nlrze_row!=-1 && njlr_row!=-1 && nlrze_row>njlr_row) // 底部有一些解释性的内容，带了有“利润总额”的关键字
    {
        for (int i=0; i<nTotalRow; ++i)
        {
            for (int j=0; j<nTotalCol; ++j)
            {
                strValue.clear();

                FinancialCellType celltype = sheet->cellType(i, j);
                switch (celltype)
                {
                case FinancialCellText:
                case FinancialCellEmpty:
                    strValue = sheet->readText(i, j);
                    break;
                case FinancialCellNumber:
                    dValue = sheet->readNumber(i, j);
                    strValue.sprintf("%.2f", dValue);
                    CutDoubleStringTailZero(strValue);
                    break;
                default:
                    strValue = sheet->readText(i, j);
                    break;
                }

                strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
                if (strValue.isEmpty())
                    continue;

                if (strValue.indexOf("利润总额")>=0 && i<njlr_row)
                    nlrze_row = i;
            }
        }
    }

    if (nyysr_row==-1 || nyycb_row==-1)
    {
        for (int i=0; i<nTotalRow; ++i)
        {
            for (int j=0; j<nTotalCol; ++j)
            {
                strValue.clear();

                FinancialCellType celltype = sheet->cellType(i, j);
                switch (celltype)
                {
                case FinancialCellText:
                case FinancialCellEmpty:
                    strValue = sheet->readText(i, j);
                    break;
                case FinancialCellNumber:
                    dValue = sheet->readNumber(i, j);
                    strValue.sprintf("%.2f", dValue);
                    CutDoubleStringTailZero(strValue);
                    break;
                default:
                    strValue = sheet->readText(i, j);
                    break;
                }

                strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
                if (strValue.isEmpty())
                    continue;

                if (strValue.indexOf("主营业务收入") >= 0)
                    nyysr_row = i;
                else if (strValue.indexOf("主营业务成本") >= 0)
                    nyycb_row = i;
            }
        }
    }

    if (nyysr_row==-1 || nyycb_row==-1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::IncomeMissingAmounts);
        strError = Message(nyysr_row == -1 && nyycb_row == -1 ? Issue::IncomeRows
                         : nyysr_row == -1 ? Issue::IncomeRevenue : Issue::IncomeCost);
        return false;
    }
    if (ntitle_row == -1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::IncomeMissingHeading);
        strError = Message(Issue::IncomeHeading);
        return false;
    }

    // 来判断是不是年报
    FinancialHeaderDates headerDates;
    bool bNB = false;
    bool bHaveSQ = false;
    for (int i=0; i<nyysr_row; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (strValue.indexOf("本年")==0 || strValue.indexOf("全年")==0) // 陶良升于2026-04-29添加了是否是年报的判断
                bNB = true;

            if (strValue.indexOf("上年")==0 || strValue.indexOf("上期")==0 || strValue.indexOf("去年")==0 || strValue.indexOf("往年")==0 || strValue.indexOf("往期")==0)
                bHaveSQ = true;

            headerDates.Read(strValue);
        }
    }
    if (!headerDates.Apply(lrb, strError)) {
        strError = Message(Issue::IncomeDates);
        return false;
    }
    if (!lrb.dateSSQStart.isValid() && lrb.dateBSRQ.isValid()) lrb.bNB = bNB;

    if (lrb.bNB && !bHaveSQ) // 判断出是年报，但是没有上期数据
        lrb.bNB = false;

    if (lrb.bNB)
        WriteLog(LegacyAnalysisHelpers::ImportEvent::AnnualIncome);
    else
        WriteLog(LegacyAnalysisHelpers::ImportEvent::InterimIncome);

    vector<LRB_Title> vecTitle;
    for (int j=0; j<nTotalCol; ++j)
    {
        strValue.clear();

        FinancialCellType celltype = sheet->cellType(/*nyysr_row-1*/ntitle_row, j);
        switch (celltype)
        {
        case FinancialCellText:
        case FinancialCellEmpty:
            strValue = sheet->readText(/*nyysr_row-1*/ntitle_row, j);
            break;
        case FinancialCellNumber:
            dValue = sheet->readNumber(/*nyysr_row-1*/ntitle_row, j);
            strValue.sprintf("%.2f", dValue);
            CutDoubleStringTailZero(strValue);
            break;
        default:
            strValue = sheet->readText(/*nyysr_row-1*/ntitle_row, j);
            break;
        }

        LRB_Title lrbtitle;
        lrbtitle.strName = strValue.remove(QRegExp("\\s")); // 去除所有空格
        lrbtitle.nrow    = /*nyysr_row-1*/ntitle_row;
        lrbtitle.ncol    = j;
        vecTitle.push_back(lrbtitle);
        //strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
        //vecTitle.push_back(strValue);
    }

    for (LRB_Title lrbtitle : vecTitle)
    {
        if (lrbtitle.strName.isEmpty())
            continue;

        if (lrbtitle.strName.indexOf("序号")>=0 || lrbtitle.strName.indexOf("行次")>=0 || lrbtitle.strName.indexOf("行号")>=0 || lrbtitle.strName.indexOf("编号")>=0)
        {
            nhc_row = lrbtitle.nrow;
            nhc_col = lrbtitle.ncol;
        }
        else if (lrbtitle.strName.indexOf("项目")>=0 || lrbtitle.strName.indexOf("科目")>=0)
        {
            nxm_row = lrbtitle.nrow;
            nxm_col = lrbtitle.ncol;
        } // 这里判断出来的 “行次” 和 “项目” 信息，在下面并没有被使用到
        else
        {
            // 要确定是月报还是年报
            // 月报已知的有：“本月数”和“本年累计数”、“本月金额”和“本年累计金额”、“本期金额”和“本年累计金额”，AI说还有“本月发生额”、“当月金额”、“本期数” 以及 “上月金额”、“上季度金额”、“上期”
            // 年报已知的有：“本年累计金额”和“上年金额”、“本期金额”和“上期金额”，AI说还有“本年金额”、“本年累计数”、“全年合计” 以及 “上年度金额”、“去年同期金额”、同期金额（上年）、上年同期金额、“去年合计”
            if (lrb.bNB) // 注意一个新成立的公司，年报中也可能出现“本月数”和“本年累计数”的情况，但这两个值是相同的
            {
                if (lrbtitle.strName.indexOf("本年")==0 || lrbtitle.strName.indexOf("本期")==0 || lrbtitle.strName.indexOf("全年")==0)
                {
                    nbq_row = lrbtitle.nrow;
                    nbq_col = lrbtitle.ncol;
                    lrb.strBQName = lrbtitle.strName;
                }
                else
                {
                    nsq_row = lrbtitle.nrow;
                    nsq_col = lrbtitle.ncol;
                    lrb.strSQName = lrbtitle.strName;
                }

                if (nbq_row!=-1 && nsq_row!=-1
                        && (lrb.strSQName.indexOf("本月")>=0||lrb.strSQName.indexOf("本期")>=0||lrb.strSQName.indexOf("当月")>=0
                            || lrb.strSQName.indexOf("本次")>=0 || lrb.strSQName.indexOf("当季")>=0 || lrb.strSQName.indexOf("本季")>=0)
                        && lrb.strBQName.indexOf("累计")>=0) // 本期和上期都找到了，但是有特殊情况
                {
                    QString strNBTem = lrb.strBQName;
                    int nNBTemp = nbq_col;
                    lrb.strBQName = lrb.strSQName;
                    nbq_col = nsq_col;
                    lrb.strSQName = strNBTem;
                    nsq_col = nNBTemp;
                    lrb.bSQIsBNLJ = true;
                }
            }
            else // 月报或者季报的情况，一般都是当期的数据+全年累计的情况
            {
                if (lrbtitle.strName.indexOf("本月")==0 || lrbtitle.strName.indexOf("本期")==0 || lrbtitle.strName.indexOf("当月")==0
                        || lrbtitle.strName.indexOf("本次")==0 || lrbtitle.strName.indexOf("当季")==0 || lrbtitle.strName.indexOf("本季")==0)
                {
                    nbq_row = lrbtitle.nrow;
                    nbq_col = lrbtitle.ncol; // 本期还是本期的数据
                    lrb.strBQName = lrbtitle.strName;
                }
                else
                {
                    nsq_row = lrbtitle.nrow;
                    nsq_col = lrbtitle.ncol; // 上期就是全年的累计数据了
                    lrb.strSQName = lrbtitle.strName;

                    if (lrbtitle.strName.indexOf("累计")>=0 || lrbtitle.strName.indexOf("合计")>=0)
                        lrb.bSQIsBNLJ = true;
                }
            }
        }
    }

    if (nbq_col == -1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::IncomeMissingCurrent);
        strError = Message(Issue::IncomeCurrent);
        return false;
    }
    if (nsq_col == -1)
    {
        WriteLog(LegacyAnalysisHelpers::ImportEvent::IncomeMissingPrevious);
        strError = Message(Issue::IncomeComparison);
        return false;
    }

    // PDF 导出的表头通常在单元格内居中，而金额是右对齐的。按文本坐标重建
    // 工作表时，两者可能落到相邻列。Excel 工作表不存在这个问题，因此只在
    // 标题列没有关键金额时，使用已识别科目行中的最近数值列进行回退。
    QVector<int> keyRows;
    keyRows << nyysr_row << nyycb_row << nsjjfj_row << nxsfy_row << nglfy_row
            << nyffy_row << ncwfy_row << ntzsy_row << nyylr_row << nlrze_row
            << nsdsfy_row << njlr_row;
    const auto columnHasKeyAmount = [&](int column) {
        if (column < 0 || column >= nTotalCol)
            return false;
        for (int row : keyRows)
        {
            if (row >= 0 && row < nTotalRow
                    && sheet->cellType(row, column) == FinancialCellNumber)
            {
                return true;
            }
        }
        return false;
    };
    if (!columnHasKeyAmount(nbq_col) || !columnHasKeyAmount(nsq_col))
    {
        QVector<int> amountColumns;
        for (int column=0; column<nTotalCol; ++column)
        {
            if (columnHasKeyAmount(column))
                amountColumns.push_back(column);
        }

        const auto nearestAmountColumn = [&](int titleColumn, int excludedColumn) {
            int bestColumn = -1;
            int bestDistance = nTotalCol + 1;
            for (int candidate : amountColumns)
            {
                if (candidate == excludedColumn)
                    continue;
                const int distance = qAbs(candidate - titleColumn);
                if (distance < bestDistance)
                {
                    bestColumn = candidate;
                    bestDistance = distance;
                }
            }
            return bestColumn;
        };

        const int resolvedBQColumn = nearestAmountColumn(nbq_col, -1);
        const int resolvedSQColumn = nearestAmountColumn(nsq_col, resolvedBQColumn);
        if (resolvedBQColumn >= 0 && resolvedSQColumn >= 0)
        {
            nbq_col = resolvedBQColumn;
            nsq_col = resolvedSQColumn;
        }
    }

#if 0
    QString strBNLJ;
    QString strSNLJ;
    for (QString str : vecTitle)
    {
        if (str.indexOf("本年累计") >= 0)
        {
            strBNLJ = str;
            break;
        }
    }
    if (strBNLJ.isEmpty()) // 没有“本年累计**”相关的项目
    {
        for (QString str : vecTitle)
        {
            if (str.indexOf("本年")>=0 || str.indexOf("本期")>=0 || str.indexOf("本次")>=0)
            {
                strBNLJ = str;
                break;
            }
        }
    }
    if (strBNLJ.isEmpty())
        return false;

    for (QString str : vecTitle)
    {
        if (str==strBNLJ || str.indexOf("项")==0 || str.indexOf("行")==0)
            continue;

        strSNLJ = str;
    }
    if (strSNLJ.isEmpty())
        return false;

    for (int j=0; j<nTotalCol; ++j)
    {
        strValue.clear();

        FinancialCellType celltype = sheet->cellType(nyysr_row-1, j);
        switch (celltype)
        {
        case FinancialCellText:
        case FinancialCellEmpty:
            strValue = sheet->readText(nyysr_row-1, j);
            break;
        case FinancialCellNumber:
            dValue = sheet->readNumber(nyysr_row-1, j);
            strValue.sprintf("%.2f", dValue);
            CutDoubleStringTailZero(strValue);
            break;
        default:
            strValue = sheet->readText(nyysr_row-1, j);
            break;
        }

        strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
        if (strValue == strBNLJ)
        {
            nbnlj_row = nyysr_row-1;
            nbnlj_col = j;
        }
        if (strValue == strSNLJ)
        {
            nsnlj_row = nyysr_row-1;
            nsnlj_col = j;
        }
    }
#endif

    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            strValue = strValue.remove(QRegExp("\\s")); // 去除所有空格
            if (strValue.isEmpty())
                continue;

            if (i<nbq_row && strValue.indexOf("公司")>0)
                lrb.strGS = FinancialHeaderCompany(strValue);

            if (i<nbq_row && !NormalizeReportCurrencyUnit(strValue).isEmpty())
            {
                lrb.strDW = NormalizeReportCurrencyUnit(strValue);
            }

            /*if (i<nbnlj_row && !strValue.isEmpty() && (strValue.indexOf("年")>0 || strValue.indexOf("-")>0 || isDigitStr(strValue)))
                GetExcelDate(strValue, lrb.dateBSRQ);*/

            if (j!=nbq_col && j!=nsq_col)
                continue;

            strValue.remove(',');
            if (j == nbq_col)
            {
                if (i == nyysr_row)
                    lrb.dyysr_bq = strValue.toDouble();
                else if (i == nyycb_row)
                    lrb.dyycb_bq = strValue.toDouble();
                else if (i == nsjjfj_row)
                    lrb.dsjjfj_bq = strValue.toDouble();
                else if (i == ncswhjss_row)
                    lrb.dcswhjss_bq = strValue.toDouble();
                else if (i == nxsfy_row)
                    lrb.dxsfy_bq = strValue.toDouble();
                else if (i == nglfy_row)
                    lrb.dglfy_bq = strValue.toDouble();
                else if (i == nywzdf_row)
                    lrb.dywzdf_bq = strValue.toDouble();
                else if (i == nyffy_row)
                    lrb.dyffy_bq = strValue.toDouble();
                else if (i == ncwfy_row)
                    lrb.dcwfy_bq = strValue.toDouble();
                else if (i == nlxfy_row)
                    lrb.dlxfy_bq = strValue.toDouble();
                else if (i == nlxsr_row)
                    lrb.dlxsr_bq = strValue.toDouble();
                else if (i == ntzsy_row)
                    lrb.dtzsy_bq = strValue.toDouble();
                else if (i == nqtsy_row)
                    lrb.dqtsy_bq = strValue.toDouble();
                else if (i == njcktqsy_row)
                    lrb.djcktqsy_bq = strValue.toDouble();
                else if (i == ngyjzbdsy_row)
                    lrb.dgyjzbdsy_bq = strValue.toDouble();
                else if (i == nxyjzss_row)
                    lrb.dxyjzss_bq = strValue.toDouble();
                else if (i == nzcjzss_row)
                    lrb.dzcjzss_bq = strValue.toDouble();
                else if (i == nzcczsy_row)
                    lrb.dzcczsy_bq = strValue.toDouble();
                else if (i == nyylr_row)
                    lrb.dyylr_bq = strValue.toDouble();
                else if (i == nyywsr_row)
                    lrb.dyywsr_bq = strValue.toDouble();
                else if (i == nyywzc_row)
                    lrb.dyywzc_bq = strValue.toDouble();
                else if (i == nlrze_row)
                    lrb.dlrze_bq = strValue.toDouble();
                else if (i == nsdsfy_row)
                    lrb.dsdsfy_bq = strValue.toDouble();
                else if (i == njlr_row)
                    lrb.djlr_bq = strValue.toDouble();
            }
            else
            {
                if (i == nyysr_row)
                    lrb.dyysr_sq = strValue.toDouble();
                else if (i == nyycb_row)
                    lrb.dyycb_sq = strValue.toDouble();
                else if (i == nsjjfj_row)
                    lrb.dsjjfj_sq = strValue.toDouble();
                else if (i == ncswhjss_row)
                    lrb.dcswhjss_sq = strValue.toDouble();
                else if (i == nxsfy_row)
                    lrb.dxsfy_sq = strValue.toDouble();
                else if (i == nglfy_row)
                    lrb.dglfy_sq = strValue.toDouble();
                else if (i == nywzdf_row)
                    lrb.dywzdf_sq = strValue.toDouble();
                else if (i == nyffy_row)
                    lrb.dyffy_sq = strValue.toDouble();
                else if (i == ncwfy_row)
                    lrb.dcwfy_sq = strValue.toDouble();
                else if (i == nlxfy_row)
                    lrb.dlxfy_sq = strValue.toDouble();
                else if (i == nlxsr_row)
                    lrb.dlxsr_sq = strValue.toDouble();
                else if (i == ntzsy_row)
                    lrb.dtzsy_sq = strValue.toDouble();
                else if (i == nqtsy_row)
                    lrb.dqtsy_sq = strValue.toDouble();
                else if (i == njcktqsy_row)
                    lrb.djcktqsy_sq = strValue.toDouble();
                else if (i == ngyjzbdsy_row)
                    lrb.dgyjzbdsy_sq = strValue.toDouble();
                else if (i == nxyjzss_row)
                    lrb.dxyjzss_sq = strValue.toDouble();
                else if (i == nzcjzss_row)
                    lrb.dzcjzss_sq = strValue.toDouble();
                else if (i == nzcczsy_row)
                    lrb.dzcczsy_sq = strValue.toDouble();
                else if (i == nyylr_row)
                    lrb.dyylr_sq = strValue.toDouble();
                else if (i == nyywsr_row)
                    lrb.dyywsr_sq = strValue.toDouble();
                else if (i == nyywzc_row)
                    lrb.dyywzc_sq = strValue.toDouble();
                else if (i == nlrze_row)
                    lrb.dlrze_sq = strValue.toDouble();
                else if (i == nsdsfy_row)
                    lrb.dsdsfy_sq = strValue.toDouble();
                else if (i == njlr_row)
                    lrb.djlr_sq = strValue.toDouble();
            }
        }
    }

    if (lrb.strDW.isEmpty())
        lrb.strDW = QStringLiteral("元");
    return true;
}

ENUM_CWBB_Type ParseCWTJ::GetSheetCWBBType(const FinancialWorksheet*sheet)
{
    ENUM_CWBB_Type eType = eCWBB_none;
    int nTotalRow = sheet->lastRow();
    int nTotalCol = sheet->lastColumn();
    if (nTotalRow<5 || nTotalCol<3)
        return eType;

    QString strValue;
    double dValue = 0.0f;
    for (int i=0; i<nTotalRow; ++i)
    {
        for (int j=0; j<nTotalCol; ++j)
        {
            strValue.clear();

            FinancialCellType celltype = sheet->cellType(i, j);
            switch (celltype)
            {
            case FinancialCellText:
            case FinancialCellEmpty:
                strValue = sheet->readText(i, j);
                break;
            case FinancialCellNumber:
                dValue = sheet->readNumber(i, j);
                strValue.sprintf("%.2f", dValue);
                CutDoubleStringTailZero(strValue);
                break;
            default:
                strValue = sheet->readText(i, j);
                break;
            }

            if (!strValue.isEmpty())
            {
                strValue = strValue.remove(" ");
                if (strValue.contains("资产负债表") ||  strValue.contains("流动资产") || strValue.contains("资产合计") || strValue.contains("资产总计"))
                {
                    eType = eCWBB_zcfzb;
                    return eType;
                }
                else if (strValue.contains("利润表") || strValue.contains("营业收入") || strValue.contains("利润总额") || strValue.contains("净利润") || strValue.contains("所得税费用"))
                {
                    eType = eCWBB_lrb;
                    return eType;
                }
                else if (strValue.contains("现金流量表"))
                {
                    eType = eCWBB_xjllb;
                    return eType;
                }
            }
        }
    }

    return eType;
}
