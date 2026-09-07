#include "analysisreportcomposer.h"

#include <QtGlobal>

namespace
{
struct BalanceValue
{
    bool found;
    double opening;
    double closing;
};

BalanceValue FindItem(const std::vector<ZCFZB_Item>& items, const QString& name)
{
    for (const ZCFZB_Item& item : items)
    {
        if (item.strName.trimmed() == name)
            return BalanceValue{true, item.dqc, item.dqm};

        const BalanceValue nested = FindItem(item.vecSubItem, name);
        if (nested.found)
            return nested;
    }
    return BalanceValue{false, 0.0, 0.0};
}

BalanceValue FindFirstItem(const CWBB& report, const QStringList& names)
{
    for (const QString& name : names)
    {
        const BalanceValue value = FindItem(report.zcfzb.vecItem, name);
        if (value.found)
            return value;
    }
    return BalanceValue{false, 0.0, 0.0};
}

QString PeriodText(const CWBB& report)
{
    QDate end = report.zcfzb.dateSSQEnd;
    if (!end.isValid())
        end = report.lrb.dateSSQEnd;
    const QDate reported = report.zcfzb.dateBSRQ.isValid()
            ? report.zcfzb.dateBSRQ : report.lrb.dateBSRQ;

    if (report.lrb.bNB)
    {
        const QDate annualDate = end.isValid() ? end : reported;
        if (annualDate.isValid())
            return QStringLiteral("%1年").arg(annualDate.year());
    }
    else if (end.isValid())
    {
        const int quarter = (end.month() - 1) / 3 + 1;
        const QStringList quarters = QStringList()
                << QStringLiteral("一季度") << QStringLiteral("二季度")
                << QStringLiteral("三季度") << QStringLiteral("四季度");
        return QStringLiteral("%1年%2").arg(end.year()).arg(quarters.at(quarter - 1));
    }
    else if (reported.isValid())
    {
        return QStringLiteral("%1年%2月份").arg(reported.year()).arg(reported.month());
    }

    return QStringLiteral("未提供");
}

double AmountScale(const CWBB& report)
{
    const QString unit = !report.zcfzb.strDW.trimmed().isEmpty()
            ? report.zcfzb.strDW.trimmed() : report.lrb.strDW.trimmed();
    return unit.contains(QStringLiteral("万")) ? 1.0 : 10000.0;
}

QString ChangeAssessment(double previousValue, double currentValue)
{
    if (qFuzzyIsNull(previousValue) && qFuzzyIsNull(currentValue))
        return QStringLiteral("无变化");
    if (qFuzzyIsNull(previousValue))
        return currentValue > 0.0 ? QStringLiteral("由零增长") : QStringLiteral("由零转负");

    const double rate = (currentValue - previousValue) / qAbs(previousValue);
    const double magnitude = qAbs(rate);
    const QString direction = rate > 0.0 ? QStringLiteral("上升") : QStringLiteral("下降");
    if (magnitude >= 0.5)
        return QStringLiteral("大幅%1").arg(direction);
    if (magnitude >= 0.3)
        return QStringLiteral("显著%1").arg(direction);
    if (magnitude >= 0.05)
        return QStringLiteral("温和%1").arg(direction);
    return QStringLiteral("基本稳定");
}

QString HistoricalAssetTitle(double opening, double closing)
{
    if (qFuzzyCompare(opening, closing))
        return QStringLiteral("资产总额保持稳定");
    if (qFuzzyIsNull(closing))
        return QStringLiteral("资产总额降至零");
    if (closing < 10000.0)
        return QStringLiteral("资产规模较小");
    if (qFuzzyIsNull(opening))
        return QStringLiteral("资产由零增长");

    const double magnitude = qAbs((closing - opening) / opening);
    const QString direction = closing > opening
            ? QStringLiteral("上升") : QStringLiteral("下降");
    if (magnitude >= 0.5)
        return QStringLiteral("资产总额大幅%1").arg(direction);
    if (magnitude >= 0.3)
        return QStringLiteral("资产总额显著%1").arg(direction);
    return QStringLiteral("资产总额温和%1").arg(direction);
}

QString HistoricalLiabilityTitle(double opening, double closing)
{
    if (qFuzzyCompare(opening, closing))
    {
        return qFuzzyIsNull(closing)
                ? QStringLiteral("无债务负担")
                : QStringLiteral("整体债务水平保持稳定");
    }
    if (qFuzzyIsNull(closing))
        return QStringLiteral("负债已清零");
    if (closing < 10000.0)
        return QStringLiteral("整体债务规模较小");
    if (qFuzzyIsNull(opening))
        return QStringLiteral("负债由零增加");

    const double magnitude = qAbs((closing - opening) / opening);
    const QString direction = closing > opening
            ? QStringLiteral("上升") : QStringLiteral("下降");
    if (magnitude >= 0.5)
        return QStringLiteral("整体债务水平大幅%1").arg(direction);
    if (magnitude >= 0.3)
        return QStringLiteral("整体债务水平显著%1").arg(direction);
    return QStringLiteral("整体债务水平未显著波动");
}

QString HistoricalEquityTitle(double opening, double closing)
{
    if (qFuzzyCompare(opening, closing))
        return QStringLiteral("总体保持稳定");
    if (qFuzzyIsNull(closing))
        return QStringLiteral("期末权益降至零");
    if (qFuzzyIsNull(opening))
        return QStringLiteral("所有者权益由零增长");
    return closing > opening
            ? QStringLiteral("总体表现为上行趋势")
            : QStringLiteral("总体表现为下行趋势");
}

ReportComparisonRow MakeRow(const QString& label,
                            double previousValue,
                            double currentValue,
                            double scale)
{
    ReportComparisonRow row;
    row.label = label;
    row.previousValue = previousValue / scale;
    row.currentValue = currentValue / scale;
    row.hasChangeRate = !qFuzzyIsNull(previousValue);
    row.changeRate = row.hasChangeRate
            ? (currentValue - previousValue) / qAbs(previousValue) : 0.0;
    row.assessment = ChangeAssessment(previousValue, currentValue);
    return row;
}

ReportComparisonRow BalanceRow(const CWBB& report,
                               const QString& label,
                               const QStringList& aliases,
                               double scale)
{
    const BalanceValue value = FindFirstItem(report, aliases);
    return MakeRow(label, value.opening, value.closing, scale);
}

ReportMetric MakeRatio(const QString& label,
                       const QString& formula,
                       double numerator,
                       double denominator,
                       const QString& lowAssessment,
                       const QString& normalAssessment,
                       const QString& highAssessment,
                       double lowBoundary,
                       double highBoundary)
{
    ReportMetric metric;
    metric.label = label;
    metric.formula = formula;
    metric.hasValue = !qFuzzyIsNull(denominator);
    metric.value = metric.hasValue ? numerator / denominator : 0.0;
    if (!metric.hasValue)
        metric.assessment = QStringLiteral("缺少有效分母，未评价");
    else if (metric.value < lowBoundary)
        metric.assessment = lowAssessment;
    else if (metric.value > highBoundary)
        metric.assessment = highAssessment;
    else
        metric.assessment = normalAssessment;
    return metric;
}

}

AnalysisReportDocument AnalysisReportComposer::Compose(const CWBB& report,
                                                       const CWZT_RESULT& financialResult,
                                                       const SWFX_RESULT& taxResult,
                                                       const QString& contextSummary)
{
    AnalysisReportDocument document;
    document.company = !report.zcfzb.strGS.trimmed().isEmpty()
            ? report.zcfzb.strGS.trimmed() : report.lrb.strGS.trimmed();
    if (document.company.isEmpty())
        document.company = QStringLiteral("企业名称未识别");
    document.period = PeriodText(report);
    document.contextSummary = contextSummary;
    document.amountUnit = QStringLiteral("万元");
    document.previousBalanceLabel = report.zcfzb.strQCName.trimmed().isEmpty()
            ? QStringLiteral("期初") : report.zcfzb.strQCName.trimmed();
    document.currentBalanceLabel = report.zcfzb.strQMName.trimmed().isEmpty()
            ? QStringLiteral("期末") : report.zcfzb.strQMName.trimmed();
    document.previousIncomeLabel = report.lrb.strSQName.trimmed().isEmpty()
            ? QStringLiteral("比较期") : report.lrb.strSQName.trimmed();
    document.currentIncomeLabel = report.lrb.strBQName.trimmed().isEmpty()
            ? QStringLiteral("本期") : report.lrb.strBQName.trimmed();
    document.financialResult = financialResult;
    document.taxResult = taxResult;

    const double scale = AmountScale(report);
    document.assetRows
            << BalanceRow(report, QStringLiteral("货币资金"), QStringList() << QStringLiteral("货币资金"), scale)
            << BalanceRow(report, QStringLiteral("应收账款"), QStringList() << QStringLiteral("应收账款"), scale)
            << BalanceRow(report, QStringLiteral("预付账款"), QStringList() << QStringLiteral("预付账款"), scale)
            << BalanceRow(report, QStringLiteral("存货"), QStringList() << QStringLiteral("存货"), scale)
            << BalanceRow(report, QStringLiteral("固定资产"), QStringList() << QStringLiteral("固定资产") << QStringLiteral("固定资产净额"), scale)
            << BalanceRow(report, QStringLiteral("无形资产"), QStringList() << QStringLiteral("无形资产"), scale)
            << BalanceRow(report, QStringLiteral("资产合计"), QStringList() << QStringLiteral("资产合计") << QStringLiteral("资产总计"), scale);

    document.liabilityRows
            << BalanceRow(report, QStringLiteral("短期借款"), QStringList() << QStringLiteral("短期借款"), scale)
            << BalanceRow(report, QStringLiteral("应付账款"), QStringList() << QStringLiteral("应付账款"), scale)
            << BalanceRow(report, QStringLiteral("预收账款"), QStringList() << QStringLiteral("预收账款") << QStringLiteral("合同负债"), scale)
            << BalanceRow(report, QStringLiteral("应交税费"), QStringList() << QStringLiteral("应交税费"), scale)
            << BalanceRow(report, QStringLiteral("其他应付款"), QStringList() << QStringLiteral("其他应付款"), scale)
            << BalanceRow(report, QStringLiteral("流动负债合计"), QStringList() << QStringLiteral("流动负债合计"), scale)
            << BalanceRow(report, QStringLiteral("非流动负债合计"), QStringList() << QStringLiteral("非流动负债合计") << QStringLiteral("长期负债合计"), scale)
            << BalanceRow(report, QStringLiteral("负债合计"), QStringList() << QStringLiteral("负债合计") << QStringLiteral("负债总计"), scale);

    document.equityRows
            << BalanceRow(report, QStringLiteral("实收资本"), QStringList() << QStringLiteral("实收资本") << QStringLiteral("股本"), scale)
            << BalanceRow(report, QStringLiteral("资本公积"), QStringList() << QStringLiteral("资本公积"), scale)
            << BalanceRow(report, QStringLiteral("未分配利润"), QStringList() << QStringLiteral("未分配利润"), scale)
            << BalanceRow(report, QStringLiteral("所有者权益合计"), QStringList() << QStringLiteral("所有者权益合计") << QStringLiteral("所有者权益（或股东权益）合计") << QStringLiteral("股东权益合计"), scale);

    document.assetSectionTitle = HistoricalAssetTitle(
            document.assetRows.last().previousValue * scale,
            document.assetRows.last().currentValue * scale);
    document.liabilitySectionTitle = HistoricalLiabilityTitle(
            document.liabilityRows.last().previousValue * scale,
            document.liabilityRows.last().currentValue * scale);
    document.equitySectionTitle = HistoricalEquityTitle(
            document.equityRows.last().previousValue * scale,
            document.equityRows.last().currentValue * scale);

    document.incomeRows
            << MakeRow(QStringLiteral("营业收入"), report.lrb.dyysr_sq, report.lrb.dyysr_bq, scale)
            << MakeRow(QStringLiteral("营业成本"), report.lrb.dyycb_sq, report.lrb.dyycb_bq, scale)
            << MakeRow(QStringLiteral("营业利润"), report.lrb.dyylr_sq, report.lrb.dyylr_bq, scale)
            << MakeRow(QStringLiteral("利润总额"), report.lrb.dlrze_sq, report.lrb.dlrze_bq, scale)
            << MakeRow(QStringLiteral("净利润"), report.lrb.djlr_sq, report.lrb.djlr_bq, scale);

    document.expenseRows
            << MakeRow(QStringLiteral("税金及附加"), report.lrb.dsjjfj_sq, report.lrb.dsjjfj_bq, scale)
            << MakeRow(QStringLiteral("销售费用"), report.lrb.dxsfy_sq, report.lrb.dxsfy_bq, scale)
            << MakeRow(QStringLiteral("管理费用"), report.lrb.dglfy_sq, report.lrb.dglfy_bq, scale)
            << MakeRow(QStringLiteral("研发费用"), report.lrb.dyffy_sq, report.lrb.dyffy_bq, scale)
            << MakeRow(QStringLiteral("财务费用"), report.lrb.dcwfy_sq, report.lrb.dcwfy_bq, scale);

    const BalanceValue assets = FindFirstItem(report, QStringList() << QStringLiteral("资产合计") << QStringLiteral("资产总计"));
    const BalanceValue liabilities = FindFirstItem(report, QStringList() << QStringLiteral("负债合计") << QStringLiteral("负债总计"));
    const BalanceValue currentAssets = FindFirstItem(report, QStringList() << QStringLiteral("流动资产合计"));
    const BalanceValue currentLiabilities = FindFirstItem(report, QStringList() << QStringLiteral("流动负债合计"));
    const BalanceValue inventory = FindFirstItem(report, QStringList() << QStringLiteral("存货"));
    document.financialMetrics
            << MakeRatio(QStringLiteral("资产负债率"), QStringLiteral("负债合计 ÷ 资产合计"), liabilities.closing, assets.closing,
                         QStringLiteral("财务杠杆较低"), QStringLiteral("负债水平处于常规区间"), QStringLiteral("负债水平偏高"), 0.2, 0.7)
            << MakeRatio(QStringLiteral("流动比率"), QStringLiteral("流动资产 ÷ 流动负债"), currentAssets.closing, currentLiabilities.closing,
                         QStringLiteral("短期偿债缓冲偏弱"), QStringLiteral("短期偿债能力基本匹配"), QStringLiteral("流动资产占用较多"), 1.0, 2.5)
            << MakeRatio(QStringLiteral("速动比率"), QStringLiteral("（流动资产 - 存货） ÷ 流动负债"), currentAssets.closing - inventory.closing, currentLiabilities.closing,
                         QStringLiteral("速动偿债能力偏弱"), QStringLiteral("速动偿债能力基本匹配"), QStringLiteral("速动资产储备较高"), 0.8, 1.8)
            << MakeRatio(QStringLiteral("毛利率"), QStringLiteral("（营业收入 - 营业成本） ÷ 营业收入"), report.lrb.dyysr_bq - report.lrb.dyycb_bq, report.lrb.dyysr_bq,
                         QStringLiteral("毛利空间偏低"), QStringLiteral("毛利空间处于常规区间"), QStringLiteral("毛利水平较高，需结合行业基准"), 0.1, 0.6)
            << MakeRatio(QStringLiteral("营业利润率"), QStringLiteral("营业利润 ÷ 营业收入"), report.lrb.dyylr_bq, report.lrb.dyysr_bq,
                         QStringLiteral("主营经营盈利能力偏弱"), QStringLiteral("主营经营保持盈利"), QStringLiteral("营业利润率较高"), 0.0, 0.3)
            << MakeRatio(QStringLiteral("净利率"), QStringLiteral("净利润 ÷ 营业收入"), report.lrb.djlr_bq, report.lrb.dyysr_bq,
                         QStringLiteral("本期净利润承压"), QStringLiteral("本期实现净盈利"), QStringLiteral("净利率较高"), 0.0, 0.25)
            << MakeRatio(QStringLiteral("期间费用率"), QStringLiteral("（销售+管理+研发+财务费用） ÷ 营业收入"),
                         report.lrb.dxsfy_bq + report.lrb.dglfy_bq + report.lrb.dyffy_bq + report.lrb.dcwfy_bq,
                         report.lrb.dyysr_bq,
                         QStringLiteral("期间费用投入较低"), QStringLiteral("期间费用率处于常规区间"), QStringLiteral("期间费用率偏高"), 0.05, 0.3);

    return document;
}
