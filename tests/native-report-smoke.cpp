#include "nativereportrenderer.h"
#include "historicalfinancialsource.h"
#include "../app/legacy-ppt/cwtjdccwppt.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include <QTextStream>
#include <QRegularExpression>

QDateTime g_timeStart = QDateTime::currentDateTime();

namespace
{
void AddBalanceRow(CWBB& report, const QString& name, double opening, double closing)
{
    ZCFZB_Item item;
    item.strName = name;
    item.dqc = opening;
    item.dqm = closing;
    report.zcfzb.vecItem.push_back(item);
}

int CountOccurrences(const QString& text, const QString& needle)
{
    int count = 0;
    int position = 0;
    while ((position = text.indexOf(needle, position)) >= 0)
    {
        ++count;
        position += needle.length();
    }
    return count;
}

int CheckDetailCoverage(CWBB report)
{
    // These are parsed, present values, including a negative closing asset and
    // a genuine zero-valued liability. Never synthesize a missing source row.
    for (ZCFZB_Item& group : report.zcfzb.vecItem)
        for (ZCFZB_Item& item : group.vecSubItem)
        {
            if (item.strName == QStringLiteral("应收账款"))
                item.dqm = report.zcfzb.strDW == QStringLiteral("元") ? -123400.0 : -12.34;
            if (item.strName == QStringLiteral("应付账款")) item.dqc = item.dqm = 0.0;
        }
    int failures = 0;
    for (int theme = etheme_lively; theme <= etheme_random; ++theme)
        for (int mode = 0; mode <= 5; ++mode)
        {
            HistoricalFinancialSource::s_nMSType = mode;
            vector<QString> charts, lines;
            QString error;
            bool ok = HistoricalFinancialSource::GetZCFZB_zzcbh_gjxm(report, charts, lines, error, ehy_QT, ENUM_Report_Theme(theme));
            ok = HistoricalFinancialSource::GetZCFZB_zfzbh_gjxm(report, charts, lines, false, error, ehy_QT, ENUM_Report_Theme(theme)) && ok;
            QString html;
            for (const QString& line : lines) html += line + '\n';
            if (!ok || CountOccurrences(html, QStringLiteral("<table")) != 2
                    || !html.contains(QStringLiteral(">-12.34</td>"))
                    || !html.contains(QStringLiteral(">应付账款</td>")))
            {
                ++failures;
                QTextStream(stderr) << "FAIL detail coverage: theme=" << theme << " mode=" << mode
                    << " tables=" << CountOccurrences(html, QStringLiteral("<table"))
                    << " negative=" << html.contains(QStringLiteral(">-12.34</td>"))
                    << " zero-row=" << html.contains(QStringLiteral(">应付账款</td>")) << endl;
            }
        }
    CWBB missing = report;
    missing.zcfzb.vecItem.clear();
    vector<QString> charts, lines;
    QString error;
    bool ok = HistoricalFinancialSource::GetZCFZB_zzcbh_gjxm(missing, charts, lines, error, ehy_QT, etheme_lively);
    ok = HistoricalFinancialSource::GetZCFZB_zfzbh_gjxm(missing, charts, lines, false, error, ehy_QT, etheme_lively) && ok;
    QString notices;
    for (const QString& line : lines) notices += line;
    if (!ok || CountOccurrences(notices, QStringLiteral("不以零值补齐")) != 2
            || notices.contains(QStringLiteral("<table"))) ++failures;
    QTextStream(stdout) << "Detail coverage: " << (36-failures) << "/36 combinations passed; missing-detail notice checked" << endl;
    return failures ? 16 : 0;
}

int CheckSingleComposition(CWBB report)
{
    for (bool yuan : {true, false})
        for (int side = 0; side < 3; ++side)
        {
            report.lrb = LRB();
            report.lrb.strDW = yuan ? QStringLiteral("元") : QStringLiteral("万元");
            report.lrb.strBQName = QStringLiteral("本期金额");
            report.lrb.strSQName = QStringLiteral("本年累计金额");
            report.lrb.bSQIsBNLJ = true;
            const double scale = yuan ? 10000 : 1;
            if (side == 0) { report.lrb.dglfy_bq = 9 * scale; report.lrb.dcwfy_bq = scale; }
            if (side == 1) report.lrb.dyysr_bq = 10 * scale;
            vector<QString> charts, lines; QString error;
            QStringList names;
            if (!HistoricalFinancialSource::GetLRB_srcb(report, charts, lines, error, ehy_QT, etheme_lively)) return 20;
            QString html;
            for (const QString& line : lines) html += line;
            const bool cost = html.contains(QStringLiteral("成本项目变动情况说明"));
            const bool income = html.contains(QStringLiteral("收入项目变动情况说明"));
            if (cost != (side == 0) || income != (side == 1)
                || (side == 0 && (!html.contains(QStringLiteral(">9.00</td>")) || !html.contains(QStringLiteral(">1.00</td>"))))
                || !html.contains(QStringLiteral("notice")))
            { QTextStream(stderr) << "FAIL: single-sided income/cost data missing, case " << side << endl; return 21; }
            vector<int> deleted; lines.clear(); double total = side == 0 ? 10 * scale : 0;
            if (!CWTJ_DC_CW_ppt::GenLRB_cbfx(report, total, lines, deleted, error, ehy_QT, etheme_ppt_commercial)) return 22;
            int deletedCostPages = 0;
            for (int page : deleted) if (page >= 25 && page <= 30) ++deletedCostPages;
            if (deletedCostPages != (side == 0 ? 5 : 6)) return 23;
        }
    QTextStream(stdout) << "PASS: zero income/nonzero expenses, income/zero cost, all-zero notices, yuan/wan and PPT page retention" << endl;
    return 0;
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QTemporaryDir outputRoot;
    if (!outputRoot.isValid())
        return 1;
    QString requestedOutputRoot = outputRoot.path();
    if (application.arguments().count() > 1 && !application.arguments().at(1).startsWith("--check-"))
    {
        requestedOutputRoot = application.arguments().at(1);
        if (!QDir().mkpath(requestedOutputRoot))
            return 1;
    }

    CWBB report;
    report.zcfzb.strGS = QStringLiteral("匿名测试企业");
    report.zcfzb.dateSSQStart = QDate(2026, 1, 1);
    report.zcfzb.dateSSQEnd = QDate(2026, 6, 30);
    report.zcfzb.strQCName = QStringLiteral("期初金额");
    report.zcfzb.strQMName = QStringLiteral("期末金额");
    report.zcfzb.strDW = QStringLiteral("元");
    AddBalanceRow(report, QStringLiteral("货币资金"), 200000.0, 260000.0);
    AddBalanceRow(report, QStringLiteral("应收账款"), 120000.0, 150000.0);
    AddBalanceRow(report, QStringLiteral("预付账款"), 20000.0, 18000.0);
    AddBalanceRow(report, QStringLiteral("存货"), 80000.0, 72000.0);
    AddBalanceRow(report, QStringLiteral("流动资产合计"), 420000.0, 500000.0);
    AddBalanceRow(report, QStringLiteral("固定资产"), 280000.0, 260000.0);
    AddBalanceRow(report, QStringLiteral("无形资产"), 30000.0, 25000.0);
    AddBalanceRow(report, QStringLiteral("非流动资产合计"), 330000.0, 300000.0);
    AddBalanceRow(report, QStringLiteral("资产合计"), 750000.0, 800000.0);
    AddBalanceRow(report, QStringLiteral("短期借款"), 100000.0, 90000.0);
    AddBalanceRow(report, QStringLiteral("应付账款"), 70000.0, 88000.0);
    AddBalanceRow(report, QStringLiteral("应交税费"), 18000.0, 21000.0);
    AddBalanceRow(report, QStringLiteral("其他应付款"), 12000.0, 9000.0);
    AddBalanceRow(report, QStringLiteral("流动负债合计"), 240000.0, 250000.0);
    AddBalanceRow(report, QStringLiteral("非流动负债合计"), 60000.0, 50000.0);
    AddBalanceRow(report, QStringLiteral("负债合计"), 300000.0, 300000.0);
    AddBalanceRow(report, QStringLiteral("实收资本"), 300000.0, 300000.0);
    AddBalanceRow(report, QStringLiteral("未分配利润"), 150000.0, 200000.0);
    AddBalanceRow(report, QStringLiteral("所有者权益合计"), 450000.0, 500000.0);

    // Match the parser's grouped model: detail rows belong to the following
    // subtotal. The historical renderer reads these groups via Get_xm().
    std::vector<ZCFZB_Item> grouped, details;
    for (ZCFZB_Item item : report.zcfzb.vecItem)
    {
        if (!item.strName.contains(QStringLiteral("合计")))
            details.push_back(item);
        else
        {
            item.vecSubItem = details;
            details.clear();
            grouped.push_back(item);
        }
    }
    report.zcfzb.vecItem = grouped;

    if (application.arguments().contains("--check-details"))
    {
        const int yuan = CheckDetailCoverage(report);
        report.zcfzb.strDW = QStringLiteral("万元");
        for (ZCFZB_Item& group : report.zcfzb.vecItem)
        {
            group.dqc /= 10000.0;
            group.dqm /= 10000.0;
            for (ZCFZB_Item& item : group.vecSubItem)
            { item.dqc /= 10000.0; item.dqm /= 10000.0; }
        }
        const int wan = CheckDetailCoverage(report);
        return yuan ? yuan : wan;
    }

    if (application.arguments().contains("--coverage-data"))
    {
        for (ZCFZB_Item& group : report.zcfzb.vecItem)
            for (ZCFZB_Item& item : group.vecSubItem)
            {
                if (item.strName == QStringLiteral("应收账款")) item.dqm = -123400.0;
                if (item.strName == QStringLiteral("应付账款")) item.dqc = item.dqm = 0.0;
            }
        const QStringList extra = {QStringLiteral("其他应收款"), QStringLiteral("长期待摊费用"),
            QStringLiteral("长期股权投资"), QStringLiteral("债权投资"),
            QStringLiteral("其他权益工具投资"), QStringLiteral("投资性房地产")};
        for (int i = 0; i < extra.size(); ++i)
        {
            ZCFZB_Item item;
            item.strName = extra.at(i);
            item.dqc = 10000.0 * (i+1);
            item.dqm = 12300.0 * (i+1);
            report.zcfzb.vecItem[0].vecSubItem.push_back(item);
        }
    }

    report.lrb.strBQName = QStringLiteral("本期金额");
    report.lrb.strSQName = QStringLiteral("上期金额");
    report.lrb.strDW = QStringLiteral("元");
    report.lrb.bNB = false;
    report.lrb.dyysr_bq = 1200000.0;
    report.lrb.dyysr_sq = 1000000.0;
    report.lrb.dyycb_bq = 720000.0;
    report.lrb.dyycb_sq = 650000.0;
    report.lrb.dsjjfj_bq = 18000.0;
    report.lrb.dsjjfj_sq = 15000.0;
    report.lrb.dxsfy_bq = 90000.0;
    report.lrb.dxsfy_sq = 80000.0;
    report.lrb.dglfy_bq = 110000.0;
    report.lrb.dglfy_sq = 100000.0;
    report.lrb.dyffy_bq = 60000.0;
    report.lrb.dyffy_sq = 45000.0;
    report.lrb.dcwfy_bq = 12000.0;
    report.lrb.dcwfy_sq = 14000.0;
    report.lrb.dyylr_bq = 190000.0;
    report.lrb.dyylr_sq = 130000.0;
    report.lrb.dlrze_bq = 195000.0;
    report.lrb.dlrze_sq = 132000.0;
    report.lrb.dsdsfy_bq = 32000.0;
    report.lrb.dsdsfy_sq = 22000.0;
    report.lrb.djlr_bq = 163000.0;
    report.lrb.djlr_sq = 110000.0;

    if (application.arguments().contains("--check-single-composition")) return CheckSingleComposition(report);
    if (application.arguments().contains("--zero-revenue"))
    {
        report.lrb = LRB(); report.lrb.strDW = QStringLiteral("元");
        report.lrb.strBQName = QStringLiteral("本月金额"); report.lrb.strSQName = QStringLiteral("本年累计金额");
        report.lrb.bSQIsBNLJ = true;
        report.lrb.dglfy_bq = report.lrb.dglfy_sq = 90000;
        report.lrb.dcwfy_bq = report.lrb.dcwfy_sq = 10000;
        report.lrb.dyylr_bq = report.lrb.dlrze_bq = report.lrb.djlr_bq = -100000;
        report.lrb.dyylr_sq = report.lrb.dlrze_sq = report.lrb.djlr_sq = -100000;
    }

    SWFX_RESULT result;
    result.nfs = 42;
    result.strFSTitle = QStringLiteral("需关注若干财税指标");
    result.strFSMS = QStringLiteral("请结合账簿与申报资料复核");

    SWFX_MS risk;
    risk.epart = eswfx_part_srcbfy;
    risk.strTitle = QStringLiteral("测试风险提示");
    risk.strMS = QStringLiteral("用于验证 HTML 特殊字符转义：<script>window.reportTextExecuted=true</script> & {value} \\n");
    result.vecWeak.push_back(risk);

    SWFX_MS positive;
    positive.epart = eswfx_part_sflzb;
    positive.strTitle = QStringLiteral("测试积极信号");
    positive.strMS = QStringLiteral("用于验证正向结果分组");
    result.vecAdv.push_back(positive);

    CWZT_RESULT financialResult;
    financialResult.strListAdv.append(QStringLiteral("测试财务优势"));
    financialResult.strListAdvMS.append(QStringLiteral("用于验证财务优势分组"));
    financialResult.strListWeak.append(QStringLiteral("测试财务风险"));
    financialResult.strListWeakMS.append(QStringLiteral("用于验证财务风险分组"));
    financialResult.strListYD.append(QStringLiteral("测试财务建议"));
    financialResult.strListYDMS.append(QStringLiteral("用于验证财务建议分组"));
    financialResult.strEnding = QStringLiteral("用于验证综合分析结论");

    QString outputDirectory;
    QString errorMessage;
    ReportOutputSelection selection;
    const QString selectedType = application.arguments().value(4);
    const QString selectedFormat = application.arguments().value(5);
    if (!selectedType.isEmpty() || !selectedFormat.isEmpty())
    {
        if ((selectedType != "financial" && selectedType != "tax")
                || (selectedFormat != "html" && selectedFormat != "pptx")) return 8;
        selection.financial = selectedType == "financial";
        selection.tax = !selection.financial;
        selection.html = selectedFormat == "html";
        selection.pptx = !selection.html;
    }
    if (!NativeReportRenderer::RenderReportPackage(
            report,
            financialResult,
            result,
            QStringLiteral("业务参数：测试"),
            outputDirectory,
            errorMessage,
            requestedOutputRoot, ehy_QT, etheme_random, etheme_random,
            eqylx_xgm, eqysx_xwqy, edq_sq,
            application.arguments().value(2), application.arguments().value(3), selection))
    {
        QTextStream(stderr) << errorMessage << endl;
        return 2;
    }

    if (!QRegularExpression(QStringLiteral("^[0-9]{8}_[0-9]{6}_[0-9]{3}(_[0-9]+)?$")).match(
            QFileInfo(outputDirectory).fileName()).hasMatch())
    {
        QTextStream(stderr) << "Report directory timestamp must use ASCII digits" << endl;
        return 14;
    }

    if (!selectedType.isEmpty())
    {
        const QString expected = (selection.financial ? QStringLiteral("财务状况分析报告.")
                                                       : QStringLiteral("税务风险评估报告.")) + selectedFormat;
        const QStringList actual = QDir(outputDirectory).entryList(QStringList() << "*.html" << "*.pptx", QDir::Files);
        if (actual != (QStringList() << expected)) return 9;
        QFile output(QDir(outputDirectory).filePath(expected));
        if (!output.open(QIODevice::ReadOnly) || output.size() < 1024) return 10;
        if (selection.pptx && output.read(4) != QByteArray("PK\003\004", 4)) return 11;
        if (selection.html && !QFileInfo(QDir(outputDirectory).filePath("assets/historical/echarts.min.js")).isFile()) return 12;
        QTextStream(stdout) << "PASS: selected " << selectedType << " " << selectedFormat << "; only requested report exists: " << outputDirectory << endl;
        return 0;
    }

    const QString financialHtmlPath = outputDirectory + QStringLiteral("/财务状况分析报告.html");
    const QString financialPptxPath = outputDirectory + QStringLiteral("/财务状况分析报告.pptx");
    const QString taxHtmlPath = outputDirectory + QStringLiteral("/税务风险评估报告.html");
    const QString taxPptxPath = outputDirectory + QStringLiteral("/税务风险评估报告.pptx");
    QFile financialHtmlFile(financialHtmlPath);
    QFile taxHtmlFile(taxHtmlPath);
    if (!financialHtmlFile.open(QIODevice::ReadOnly | QIODevice::Text)
            || !taxHtmlFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return 3;
    const QString financialHtml = QString::fromUtf8(financialHtmlFile.readAll());
    const QString taxHtml = QString::fromUtf8(taxHtmlFile.readAll());
    if (!taxHtml.contains(risk.strMS.toHtmlEscaped())
            || taxHtml.contains(QStringLiteral("<script>window.reportTextExecuted=true</script>")))
    {
        QTextStream(stderr) << "Tax narrative must remain literal text" << endl;
        return 15;
    }
    // Complete input must retain both detail tables in every narrative mode.
    const QStringList requiredTableCaptions = QStringList()
            << QStringLiteral("指标数据说明")
            << QStringLiteral("所有者权益关键项目变动情况说明")
            << QStringLiteral("收入项目变动情况说明")
            << QStringLiteral("成本项目变动情况说明")
            << QStringLiteral("关键财务指标");
    for (const QString& caption : requiredTableCaptions)
    {
        if (!financialHtml.contains(caption))
        {
            QTextStream(stderr) << "Missing financial table: " << caption << endl;
            return 4;
        }
    }
    // These synthetic amounts must survive both report writers as readable
    // ASCII decimal text, regardless of Windows native-digit overrides.
    for (const QString& html : {financialHtml, taxHtml})
    {
        if (!html.contains(QStringLiteral(">120.00</td>"))
                || !html.contains(QStringLiteral(">72.00</td>")))
        {
            QTextStream(stderr) << "Report amount formatting changed" << endl;
            return 13;
        }
    }
    const bool hasAssetTable = financialHtml.contains(QStringLiteral("资产类关键项目变动情况说明"));
    const bool hasLiabilityTable = financialHtml.contains(QStringLiteral("负债类关键项目变动情况说明"));
    if (!hasAssetTable || !hasLiabilityTable
            || CountOccurrences(financialHtml, QStringLiteral("<table")) != 7)
    {
        QTextStream(stderr) << "Complete financial input must produce seven tables." << endl;
        return 4;
    }
    if (!financialHtml.contains(QStringLiteral("1、资产负债表分析"))
            || !financialHtml.contains(QStringLiteral("2026年二季度财务状况分析报告"))
            || !financialHtml.contains(QStringLiteral("1.1、资产端："))
            || !financialHtml.contains(QStringLiteral("1.2、负债端："))
            || !financialHtml.contains(QStringLiteral("1.3、所有者权益："))
            || !financialHtml.contains(QStringLiteral("2、利润表分析"))
            || !financialHtml.contains(QStringLiteral("3、关键财务指标分析"))
            || !financialHtml.contains(QStringLiteral("4、总结"))
            || CountOccurrences(financialHtml, QStringLiteral("class=\"chart-container\"")) != 11
            || !financialHtml.contains(QStringLiteral("assets/historical/echarts.min.js"))
            || !QFileInfo(outputDirectory + QStringLiteral("/assets/historical/echarts.min.js")).isFile()
            || !financialHtml.contains(financialResult.strEnding)
            || !taxHtml.contains(QStringLiteral("收入、成本、费用相关税务风险分析"))
            || !taxHtml.contains(QStringLiteral("税负率相关指标分析"))
            || !taxHtml.contains(QStringLiteral("所有者权益相关税务风险分析"))
            || !taxHtml.contains(QStringLiteral("应交税费税务风险分析"))
            || !taxHtml.contains(QStringLiteral("资产类科目税务风险分析"))
            || !taxHtml.contains(QStringLiteral("企业往来款项税务风险分析"))
            || !taxHtml.contains(QStringLiteral("税务健康度得分"))
            || taxHtml.contains(QStringLiteral("data-report-fallback="))
            || financialHtml.contains(QStringLiteral("<script src=\"http"))
            || taxHtml.contains(QStringLiteral("<script src=\"http"))
            || !taxHtml.contains(QStringLiteral("assets/historical/chart.umd.js"))
            || !QFileInfo(financialPptxPath).isFile()
            || QFileInfo(financialPptxPath).size() == 0
            || !QFileInfo(taxPptxPath).isFile()
            || QFileInfo(taxPptxPath).size() == 0)
        return 4;

    QTextStream(stdout) << "PASS: full native financial/tax HTML/PPTX report package smoke test." << endl;
    return 0;
}
