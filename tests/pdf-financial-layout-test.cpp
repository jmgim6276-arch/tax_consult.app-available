#include "businessworkbookreader.h"
#include "financialimportfeedback.h"
#include "parsecwtj.h"
#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QTextStream>

QDateTime g_timeStart = QDateTime::currentDateTime();

// Synthetic coordinates and amounts. No customer PDF or extracted customer text.
QJsonObject Segment(QString text, double left, double right, double y)
{
    return QJsonObject{{"text", text}, {"left", left}, {"right", right},
                       {"bottom", y}, {"top", y + 8}};
}

QJsonObject Fixture(bool reverse, bool annual, bool missingIncome, bool vertical = false, bool splitAmounts = false)
{
    QJsonArray segments;
    segments.append(Segment("资产负债表", 240, 310, 800));
    segments.append(Segment("编制单位：合成测试有限公司", 55, 220, 780));
    segments.append(Segment(annual ? "2025-01-01至2025-12-31" : "2026-01-01至2026-03-31", 240, 420, 780));
    segments.append(Segment(annual ? "单位：万元" : "单位：元（精确至分）", 500, 560, 780));
    for (int side = 0; side < 2; ++side)
    {
        const int x = side * 265;
        if (side) segments.append(Segment("负债和所有者权益", 320, 405, 760));
        else
        {
            segments.append(Segment("资", 91, 99, 760));
            segments.append(Segment("产", 115, 123, 760));
        }
        if (vertical)
        {
            segments.append(Segment("行", 165 + x, 175 + x, 766));
            segments.append(Segment("次", 165 + x, 175 + x, 754));
        }
        else segments.append(Segment("行次", 165 + x, 175 + x, 760));
        if (splitAmounts)
        {
            segments.append(Segment("期末", 205+x, 221+x, 764));
            segments.append(Segment("余额", 205+x, 221+x, 755));
            segments.append(Segment("上年年末", 256+x, 288+x, 764));
            segments.append(Segment("余额", 264+x, 280+x, 755));
            continue;
        }
        segments.append(Segment(reverse ? "年初余额" : "期末余额", 197 + x, 229 + x, 760));
        segments.append(Segment(reverse ? "期末余额" : "年初余额", 256 + x, 288 + x, 760));
    }
    const QStringList assets{"流动资产：", "货币资金", "应收账款", "流动资产合计",
        "非流动资产：", "固定资产", "非流动资产合计", "资产总计"};
    const QStringList debts{"流动负债：", "短期借款", "应交税费", "流动负债合计",
        "非流动负债：", "长期借款", "非流动负债合计", "负债合计",
        "所有者权益（或股东权益）：", "实收资本", "未分配利润", "所有者权益（或股东权益）合计",
        "负债和所有者权益（或股东权益）总"};
    const double assetOpening[] = {0, 3000, -200, 2800, 0, 2200, 2200, 5000};
    const double assetClosing[] = {0, 1500, -300, 1200, 0, 1800, 1800, 3000};
    const double debtOpening[] = {0, 3200, 0, 3200, 0, 300, 300, 3500, 0, 2000, -500, 1500, 5000};
    const double debtClosing[] = {0, 3300, 0, 3300, 0, 400, 400, 3700, 0, 2000, -2700, -700, 3000};
    for (int row = 0; row < debts.size(); ++row)
    {
        const double y = 740 - 16 * row;
        for (int side = 0; side < 2; ++side)
        {
            if (!side && row >= assets.size()) continue;
            const int sourceRow = reverse && (row == 1 || row == 2) ? 3 - row : row;
            const QString name = side ? debts[sourceRow] : assets[sourceRow];
            const int x = side * 265;
            const bool merged = side && row == 7;
            if (merged)
            {
                // A left amount's last two digits touch the right subject cell.
                QJsonObject mixed = Segment("00" + name, 293, 302 + name.size() * 8, y);
                mixed.insert("parts", QJsonArray{Segment("00", 293, 300, y),
                    Segment(name, 302, 302 + name.size() * 8, y)});
                segments.append(mixed);
            }
            else
            {
                auto label = Segment(name, 55 + x, 55 + x + name.size() * 8, y);
                if (side && row == 11)
                    label.insert("parts", QJsonArray{Segment("所有者权益", 320, 360, y),
                        Segment("（", 360, 368, y), Segment("或股东权益", 368, 408, y),
                        Segment("）", 408, 416, y), Segment("合计", 416, 432, y)});
                segments.append(label);
            }
            if (name.endsWith("：")) continue;
            segments.append(Segment(QString::number(row + 1), 168 + x, 174 + x, y));
            const double opening = side ? debtOpening[sourceRow] : assetOpening[sourceRow];
            const double closing = side ? debtClosing[sourceRow] : assetClosing[sourceRow];
            QString first = QString::number(reverse ? opening : closing, 'f', 2);
            QString second = QString::number(reverse ? closing : opening, 'f', 2);
            segments.append(Segment(first, 241 + x - first.size() * 4, 241 + x, y));
            if (!side && row == 7)
            {
                second.chop(2);
                segments.append(Segment(second, 300 - (second.size() + 2) * 4, 292, y));
            }
            else segments.append(Segment(second, 300 + x - second.size() * 4, 300 + x, y));
        }
    }
    segments.append(Segment("计", 320, 328, 740 - 16 * 12 - 8));
    QJsonArray pages{QJsonObject{{"number", 1}, {"text", "资产负债表"}, {"segments", segments}}};
    if (!missingIncome)
    {
        QJsonArray income;
        income.append(Segment("利润表", 240, 310, 800));
        income.append(Segment("编制单位：合成测试有限公司", 55, 220, 780));
        income.append(Segment(annual ? "2025-01-01至2025-12-31" : "2026-01-01至2026-03-31", 240, 420, 780));
        income.append(Segment(annual ? "单位：万元" : "单位：元（精确至分）", 500, 560, 780));
        income.append(Segment("项 目", 55, 140, 760));
        income.append(Segment("行次", 430, 445, 760));
        income.append(Segment(annual ? "本年金额" : "本月金额", 470, 500, 760));
        income.append(Segment(annual ? "上年金额" : "本年累计金额", 520, 570, 760));
        const QStringList names{"一、营业收入", "减：营业成本", "税金及附加", "销售费用", "管理费用",
            "财务费用", "二、营业利润", "加：营业外收入", "减：营业外支出", "三、利润总额", "减：所得税费用", "四、净利润"};
        const double values[] = {0,0,0,0,90,10,-100,0,0,-100,0,-100};
        for (int r = 0; r < names.size(); ++r)
        {
            const double y = 740 - 16 * r;
            income.append(Segment(names[r], 55, 55 + names[r].size() * 8, y));
            income.append(Segment(QString::number(r + 1), 434, 440, y));
            for (int c = 0; c < 2; ++c)
            {
                const QString value = QString::number(values[r], 'f', 2);
                income.append(Segment(value, 506 + c * 59 - value.size() * 4, 506 + c * 59, y));
            }
        }
        pages.append(QJsonObject{{"number", 2}, {"text", "利润表"}, {"segments", income}});
    }
    return QJsonObject{{"pages", pages}};
}

// Exercise the parser through its workbook seam without storing any customer data.
class MemoryReader : public FinancialWorkbookReader
{
public:
    FinancialWorkbook data;
    bool Read(const QString&, FinancialWorkbook& book, QString&) override { book = data; return true; }
};

FinancialWorkbook MetadataVariant(const FinancialWorkbook& source, const QString& mode)
{
    FinancialWorkbook result;
    for (int n = 0; n < source.SheetCount(); ++n)
    {
        const auto* input = source.SheetAt(n);
        FinancialWorksheet sheet(input->Name(), input->lastRow(), input->lastColumn());
        for (int r = 0; r < input->lastRow(); ++r)
            for (int c = 0; c < input->lastColumn(); ++c)
            {
                FinancialCell cell; cell.type = input->cellType(r, c);
                cell.text = input->readText(r, c); cell.number = input->readNumber(r, c);
                if (r == 1) continue; // Replace the whole metadata row, leave all body cells intact.
                if (mode.contains("alias"))
                {
                    if (cell.text == "所有者权益（或股东权益）：")
                        cell = mode.contains("numeric-heading") ? cell : FinancialCell();
                    if (cell.text == "所有者权益（或股东权益）合计") cell.text = "所有者权益(或股东权益)";
                    if (cell.text == "负债和所有者权益（或股东权益）总计") cell.text = "负债和所有者者权益";
                }
                if (mode == "broken" && (cell.text.startsWith("期末") || cell.text.startsWith("年初")))
                    cell.text = "无法识别的金额栏";
                if (mode.contains("numeric-heading") && n == 0 && input->readText(r, 4) == "所有者权益（或股东权益）：")
                {
                    if (c == 4) cell.text = "所有者权益(或股东权益)";
                    if (c >= 6) { cell.type = FinancialCellNumber; cell.number = 0; }
                }
                if (mode.contains("alias") && mode.contains("similar") && cell.text == "短期借款")
                    cell.text = "所有者权益(或股东权益)";
                if (mode.contains("alias") && (mode.contains("negative") || mode.contains("zero")) && n == 0 && c >= 6)
                {
                    if (input->readText(r, 4) == "实收资本") cell.number = mode.contains("zero") ? 0 : -2000;
                    if (input->readText(r, 4) == "未分配利润") cell.number += mode.contains("zero") ? 2000 : 4000;
                }
                sheet.SetCell(r, c, cell);
            }
        FinancialCell metadata; metadata.type = FinancialCellText;
        const QString date = mode == "invalid-date" ? "2026年02月31日" :
            mode == "missing-date" ? "" : n == 0 ? "2026年08月31日" :
            mode == "conflict-date" ? "2026年09月" : "2026年08月";
        metadata.text = "编制单位：合成测试有限公司" + date + "单位：元";
        sheet.SetCell(1, 0, metadata);
        if (mode == "alias-only" || mode == "broken")
        {
            metadata.text = "编制单位：合成测试有限公司单位：元"; sheet.SetCell(1, 0, metadata);
            metadata.text = n == 0 ? "2026年08月31日" : "2026年08月"; sheet.SetCell(1, 2, metadata);
            // Currency metadata and an empty label must not replace the issuer.
            metadata.text = "核算单位：元"; sheet.SetCell(1, 3, metadata);
            metadata.text = "核算单位："; sheet.SetCell(1, 4, metadata);
        }
        result.AddSheet(sheet);
    }
    return result;
}

// A PDF may include a horizontal four-quarter appendix beside an ordinary income statement.
FinancialWorksheet QuarterComparisonFixture(bool fourQuarters)
{
    FinancialWorksheet sheet("利润表-PDF-3", 10, 7);
    const auto put = [&](int row, int col, const QString& text) {
        FinancialCell cell; cell.type = FinancialCellText; cell.text = text; sheet.SetCell(row,col,cell);
    };
    put(0, 0, "利润表");
    for (int q = 0; q < (fourQuarters ? 4 : 3); ++q)
        put(3, q + 1, QStringLiteral("第") + QStringLiteral("一二三四").mid(q,1) + QStringLiteral("季度"));
    put(3, 5, "本年累计");
    put(5, 0, "营业收入");
    put(6, 0, "营业成本");
    put(8, 0, "净利润");
    return sheet;
}

bool TestQuarterComparison(const QString& path, BusinessWorkbookReader& reader)
{
    QString error;
    FinancialWorkbook primary;
    if (!reader.Read(path, primary, error) || primary.SheetCount() != 2) return false;
    for (const QString& mode : QStringList{"after", "before", "only", "partial", "broken", "duplicate"}) {
        MemoryReader memory;
        memory.data.AddSheet(*primary.SheetAt(0));
        const auto comparison = QuarterComparisonFixture(mode != "partial");
        if (mode == "before") memory.data.AddSheet(comparison);
        if (mode != "only") memory.data.AddSheet(*primary.SheetAt(1));
        if (mode == "broken") memory.data.AddSheet(QuarterComparisonFixture(false));
        if (mode == "duplicate") memory.data.AddSheet(*primary.SheetAt(1));
        if (mode != "before") memory.data.AddSheet(comparison);
        std::vector<QString> paths{path};
        std::vector<CWBB> reports;
        bool ok = ParseCWTJ::ParseSelectFiles(paths, reports, error, memory);
        bool expected = mode == "before" || mode == "after";
        if (ok != expected || (!ok && !reports.empty())) return false;
        if (mode == "only" && (!FinancialImportFeedback::MissingStatement(error).isEmpty()
            || FinancialImportFeedback::Guidance(error).isEmpty())) return false;
        if (ok && (reports.size() != 1 || reports[0].lrb.djlr_bq != -100
                   || reports[0].lrb.dglfy_bq != 90)) return false;
    }
    return true;
}

// Feed the same anonymous sheets through both the single-file and split-file
// paths. Verify the reason, not just that a malformed report failed somehow.
class SplitReader : public FinancialWorkbookReader
{
public:
    QHash<QString, FinancialWorkbook> files;
    bool Read(const QString& path, FinancialWorkbook& book, QString&) override
    {
        if (!files.contains(path)) return false;
        book = files.value(path);
        return true;
    }
};

FinancialWorksheet EditedSheet(const FinancialWorksheet& source, const QString& issuer,
                               const QStringList& removed, bool zeroAmounts = false)
{
    FinancialWorksheet copy("QA_PRIVATE_SHEET", source.lastRow(), source.lastColumn());
    for (int r = 0; r < source.lastRow(); ++r) {
        for (int c = 0; c < source.lastColumn(); ++c) {
            FinancialCell cell;
            cell.type = source.cellType(r, c);
            cell.text = source.readText(r, c);
            cell.number = zeroAmounts ? 0 : source.readNumber(r, c);
            QString compact = cell.text;
            compact.remove(QRegExp("\\s"));
            if (removed.contains(compact)) continue;
            if (compact.startsWith("编制单位")) cell.text = (issuer.startsWith("账套名称：") || issuer.startsWith("核算单位：")) ? issuer : "编制单位：" + issuer;
            copy.SetCell(r, c, cell);
        }
    }
    return copy;
}

bool TestImportFeedback(const QString& path, BusinessWorkbookReader& reader)
{
    QString error;
    FinancialWorkbook original;
    if (!reader.Read(path, original, error) || original.SheetCount() != 2) return false;
    const QString a = "QA_PRIVATE_A.pdf", b = "QA_PRIVATE_B.xlsx", both = "QA_PRIVATE_BOTH.xls";
    const QString issuer = "合成（A）测试有限公司";
    int index = 0;
    auto check = [&](const QString& left, const QString& right, const QStringList& removed,
                     std::vector<QString> paths, const QString& expected, bool zero = false) {
        ++index;
        SplitReader memory;
        auto balance = EditedSheet(*original.SheetAt(0), left, removed);
        auto income = EditedSheet(*original.SheetAt(1), right, removed, zero);
        memory.files[a].AddSheet(balance);
        memory.files[b].AddSheet(income);
        memory.files[both].AddSheet(balance);
        memory.files[both].AddSheet(income);
        std::vector<CWBB> reports;
        error.clear();
        const bool valid = ParseCWTJ::ParseSelectFiles(paths, reports, error, memory);
        bool ok = expected.isEmpty()
            ? valid && reports.size() == 1 && reports.front().lrb.djlr_bq == -100
            : !valid && reports.empty() && error.contains(expected)
              && !error.contains("QA_PRIVATE") && !error.contains("合成");
        if (!valid) {
            const QString missing = paths.size() == 1 && paths[0] != both
                ? (paths[0] == a ? "利润表" : "资产负债表") : "";
            const QString contaminated = "QA_PRIVATE_" + error;
            ok = ok && FinancialImportFeedback::Guidance(error) == error
                && FinancialImportFeedback::MissingStatement(error) == missing
                && FinancialImportFeedback::Guidance(contaminated).isEmpty()
                && FinancialImportFeedback::MissingStatement(contaminated).isEmpty();
        }
        if (!ok) QTextStream(stderr) << "FAIL financial diagnostic case " << index << endl;
        return ok;
    };
    const QString alias = "合 成 (a) 测试有限公司";
    if (!check(issuer, alias, {}, {a,b}, "") || !check(alias, issuer, {}, {b,a}, "")
        || !check("", issuer, {}, {a,b}, "") || !check(issuer, "***", {}, {b,a}, "")
        || !check("未知有限公司", issuer, {}, {both}, "")
        || !check(issuer, "", {}, {both}, "") || !check("****公司", issuer, {}, {a,b}, "")
        || !check(issuer, issuer, {}, {a,a}, "未配对") || !check(issuer, issuer, {}, {b,b}, "未配对")
        || !check(issuer, issuer, {}, {a}, "未识别到【利润表】")
        || !check(issuer, issuer, {}, {b}, "未识别到【资产负债表】")) return false;
    for (const auto& paths : std::vector<std::vector<QString>>{{a,b},{b,a},{both}}) {
        if (!check(issuer + "金额单位：元", issuer, {}, paths, "")
            || !check("账套名称：001-" + issuer, issuer, {}, paths, "")
            || !check("项目", issuer, {}, paths, "")
            || !check("匿名会小企01表研究有限公司", "匿名会小企02表研究有限公司", {}, paths, "企业名称不一致")
            || !check(issuer, "合成B测试有限公司", {}, paths, "企业名称不一致")
            || !check("合成甲商行", "合成乙商行", {}, paths, "企业名称不一致")
            || !check("核算单位：合成甲商行", "核算单位：合成乙商行", {}, paths, "企业名称不一致")
            || !check("核算单位：合成甲商行", "合成甲商行", {}, paths, "")
            || !check(issuer, issuer, {"流动资产："}, paths, "流动资产")
            || !check(issuer, issuer, {"流动负债："}, paths, "流动负债")
            || !check(issuer, issuer, {"期末余额"}, paths, "期末余额")
            || !check(issuer, issuer, {"年初余额"}, paths, "期初余额")
            || !check(issuer, issuer, {"一、营业收入"}, paths, "营业收入")
            || !check(issuer, issuer, {"减：营业成本"}, paths, "营业成本")
            || !check(issuer, issuer, {"一、营业收入", "减：营业成本"}, paths, "营业收入”和“营业成本")
            || !check(issuer, issuer, {"项目"}, paths, "项目")
            || !check(issuer, issuer, {"本月金额"}, paths, "本期金额")
            || !check(issuer, issuer, {"本年累计金额"}, paths, "比较期金额")
            || !check(issuer, issuer, {}, paths, "非零金额", true)) return false;
    }
    QTextStream(stdout) << "PASS: " << index << " split and single-file financial diagnostic cases" << endl;
    return true;
}

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    if (argc == 1) // Run as the PDF worker through the production process boundary.
    {
        QFile input; input.open(stdin, QIODevice::ReadOnly);
        const auto request = QJsonDocument::fromJson(input.readAll()).object();
        const QString path = request.value("path").toString();
        const QJsonObject response{{"schemaVersion", 1}, {"requestId", request.value("requestId")},
            {"status", "ok"}, {"document", Fixture(path.contains("reverse"), path.contains("annual"), path.contains("missing"), path.contains("vertical"), path.contains("split-amounts"))}};
        QFile output; output.open(stdout, QIODevice::WriteOnly);
        output.write(QJsonDocument(response).toJson(QJsonDocument::Compact));
        return 0;
    }
    QTemporaryDir dir;
    qputenv("SYY_PDF_PARSER_PATH", app.applicationFilePath().toLocal8Bit());
    BusinessWorkbookReader reader;
    if (argc < 3 || QString::fromLocal8Bit(argv[2]) == "quarter-matrix") {
        const QString matrixPath = dir.filePath("quarter-matrix.pdf");
        QFile marker(matrixPath); marker.open(QIODevice::WriteOnly); marker.close();
        if (!TestQuarterComparison(matrixPath, reader)) { QTextStream(stderr) << "FAIL quarter-matrix" << endl; return 16; }
    }
    if (argc < 3 || QString::fromLocal8Bit(argv[2]) == "feedback") {
        const QString feedbackPath = dir.filePath("feedback.pdf");
        QFile marker(feedbackPath); marker.open(QIODevice::WriteOnly); marker.close();
        if (!TestImportFeedback(feedbackPath, reader)) return 17;
    }
    for (const QString mode : {QString("quarter"), QString("annual-reverse"), QString("missing"),
            QString("split-amounts"), QString("vertical"), QString("composite-alias"), QString("alias-only"), QString("composite-alias-negative"), QString("composite-alias-zero"), QString("composite-alias-similar"), QString("composite-alias-numeric-heading"),
            QString("invalid-date"), QString("missing-date"), QString("conflict-date"), QString("broken")})
    {
        if (argc > 2 && mode != QString::fromLocal8Bit(argv[2])) continue;
        const QString path = dir.filePath(mode + ".pdf");
        QFile input(path); input.open(QIODevice::WriteOnly); input.write("%PDF-synthetic-worker-fixture"); input.close();
        vector<CWBB> reports; QString error;
        vector<QString> paths{path};
        const bool metadataCase = mode.contains("alias") || mode.endsWith("date") || mode == "broken";
        MemoryReader memory;
        FinancialWorkbook original;
        if (metadataCase)
        {
            if (!reader.Read(path, original, error)) return 9;
            memory.data = MetadataVariant(original, mode);
        }
        FinancialWorkbookReader& selected = metadataCase ? static_cast<FinancialWorkbookReader&>(memory) : reader;
        const bool parsed = ParseCWTJ::ParseSelectFiles(paths, reports, error, selected);
        if (mode.endsWith("date") || mode == "broken")
        {
            if (parsed || !reports.empty()) { QTextStream(stderr) << "FAIL accepted " << mode << endl; return 10; }
            if (mode == "broken" && (!error.contains("解析") || error.contains("未选择")))
            { QTextStream(stderr) << "FAIL misleading error: " << error << endl; return 11; }
            continue;
        }
        if (mode == "missing")
        {
            if (parsed && reports.size() == 1 && !reports[0].lrb.isEmpty()) return 5;
            continue;
        }
        if (!parsed || reports.size() != 1) { QTextStream(stderr) << "parse failed " << mode << " " << error << endl; return 2; }
        auto& b = reports[0].zcfzb;
        FinancialWorkbook workbook;
        if (!selected.Read(path, workbook, error)) return 7;
        bool zeroDetail = false, wrappedTotal = false;
        const auto* sheet = workbook.SheetAt(0);
        for (int r = 0; r < sheet->lastRow(); ++r)
        {
            if (sheet->readText(r, 4) == "应交税费")
                zeroDetail = sheet->cellType(r, 6) == FinancialCellNumber && sheet->readNumber(r, 6) == 0
                    && sheet->cellType(r, 7) == FinancialCellNumber && sheet->readNumber(r, 7) == 0;
            if (sheet->readText(r, 4) == "负债和所有者权益（或股东权益）总计") wrappedTotal = true;
        }
        if (!zeroDetail || (!metadataCase && !wrappedTotal)) return 8;
        if (metadataCase)
        {
            if (b.strGS != "合成测试有限公司" || reports[0].lrb.strGS != b.strGS
                || b.dateBSRQ != QDate(2026, 8, 31) || reports[0].lrb.dateBSRQ != QDate(2026, 8, 1)
                || b.dateSSQStart.isValid() || reports[0].lrb.dateSSQStart.isValid())
            { QTextStream(stderr) << "FAIL metadata " << mode << endl; return 12; }
        }
        vector<ZCFZB_Item> debt, equity;
        b.Get_xm(debt, ezcfz_fz); b.Get_xm(equity, ezcfz_syzqy);
        if (mode == "split-amounts")
        {
            vector<ZCFZB_Item> assets;
            b.Get_xm(assets, ezcfz_zc);
            for (const QString& subject : QStringList{"货币资金", "应收账款", "固定资产"})
                if (std::count_if(assets.begin(), assets.end(), [&](const ZCFZB_Item& item) {
                        return item.strName == subject;
                    }) != 1) return 15;
        }
        if (b.GetValue("负债合计", true) != 3500 || b.GetValue("负债合计", false) != 3700
                || b.GetValue("资产总计", true) != 5000 || b.GetValue("资产总计", false) != 3000
                || b.GetValue("所有者权益(或股东权益)合计", false) != -700
                || b.GetValue("应收账款", false) != -300 || b.GetValue("实收资本", false) != (mode.contains("zero") ? 0 : mode.contains("negative") ? -2000 : 2000) || debt.empty() || equity.empty())
        { QTextStream(stderr) << "FAIL " << mode << ": totals/negative values/details lost: "
            << b.GetValue("负债合计", true) << "," << b.GetValue("负债合计", false) << ","
            << b.GetValue("资产总计", true) << "," << b.GetValue("资产总计", false) << ","
            << b.GetValue("所有者权益(或股东权益)合计", false) << "," << b.GetValue("应收账款", false)
            << "; detail counts " << debt.size() << "," << equity.size() << endl; return 1; }
        if (metadataCase && equity.size() != (mode.contains("zero") ? 1 : 2)) return 13;
        if (mode.contains("similar"))
        {
            bool retained = false;
            for (const auto& item : debt)
                if (item.strName == "所有者权益(或股东权益)" && item.dqm == 3300) retained = true;
            if (!retained || b.vecItem.size() != 8) return 14;
        }
        if (reports[0].lrb.dglfy_bq != 90 || reports[0].lrb.dcwfy_bq != 10
            || reports[0].lrb.djlr_bq != -100 || reports[0].lrb.dyysr_bq != 0
            || (!metadataCase && (b.dateSSQStart != QDate(mode == "annual-reverse" ? 2025 : 2026, 1, 1)
            || b.dateSSQEnd != (mode == "annual-reverse" ? QDate(2025, 12, 31) : QDate(2026, 3, 31))))
            || b.strDW != (mode == "annual-reverse" ? "万元" : "元"))
        { QTextStream(stderr) << "FAIL income/period/unit " << mode << ": " << reports[0].lrb.dglfy_bq
            << "," << reports[0].lrb.dcwfy_bq << "," << reports[0].lrb.djlr_bq
            << "," << b.bNB << "," << b.strDW << endl; return 6; }
    }
    QTextStream(stdout) << "PASS: 15 layouts/metadata/aliases/equity-heading variants, periods, units, negative/zero amounts and fail-closed diagnostics" << endl;
    return 0;
}
