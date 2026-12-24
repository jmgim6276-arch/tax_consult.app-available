#pragma once

#include <QString>

// Only these complete, closed-set diagnostics may be reused in a prompt.
// In particular, never forward an arbitrary worker message, path or sheet name.
namespace FinancialImportFeedback {
enum class Issue {
    MissingBalance, MissingIncome, MissingMainIncome, MissingStatements, UnpairedStatements,
    BalanceAssets, BalanceLiabilities, BalanceClosing, BalanceOpening, BalanceItems,
    IncomeRevenue, IncomeCost, IncomeRows, IncomeHeading, IncomeCurrent, IncomeComparison,
    IncomeAmounts, BalanceDates, IncomeDates, DifferentCompanies, Count
};

inline QString Message(Issue issue)
{
    switch (issue) {
    case Issue::MissingBalance:
        return QStringLiteral("已识别【利润表】，未识别到【资产负债表】。请补充同一企业、同一期间的资产负债表。");
    case Issue::MissingIncome:
        return QStringLiteral("已识别【资产负债表】，未识别到【利润表】。请补充同一企业、同一期间的利润表。");
    case Issue::MissingMainIncome:
        return QStringLiteral("季度对照页不能代替本期利润表，请提供唯一一张同期间的标准利润表");
    case Issue::MissingStatements:
        return QStringLiteral("未识别到资产负债表或利润表。请检查报表名称及表头，选择原始 Excel 或可选中文字的 PDF。");
    case Issue::UnpairedStatements:
        return QStringLiteral("所选文件中有未配对的报表。请只选择一份完整报表，或分别选择同一期间的一张资产负债表和一张利润表。");
    case Issue::BalanceAssets:
        return QStringLiteral("资产负债表解析失败。未识别到“流动资产”分组，请检查报表左侧的项目名称是否完整。");
    case Issue::BalanceLiabilities:
        return QStringLiteral("资产负债表解析失败。未识别到“流动负债”或“短期负债”分组，请检查报表右侧的项目名称是否完整。");
    case Issue::BalanceClosing:
        return QStringLiteral("资产负债表解析失败。未识别到完整的“期末余额”列，请检查左右两侧的表头是否齐全。");
    case Issue::BalanceOpening:
        return QStringLiteral("资产负债表解析失败。未识别到完整的“期初余额”列，请检查左右两侧的“期初余额”或“年初余额”表头。");
    case Issue::BalanceItems:
        return QStringLiteral("资产负债表解析失败。未识别到有效的报表项目，请检查项目分组和合计行是否完整。");
    case Issue::IncomeRevenue:
        return QStringLiteral("利润表解析失败。未识别到“营业收入”行，请检查“营业收入”或“主营业务收入”行是否完整。");
    case Issue::IncomeCost:
        return QStringLiteral("利润表解析失败。未识别到“营业成本”行，请检查“营业成本”或“主营业务成本”行是否完整。");
    case Issue::IncomeRows:
        return QStringLiteral("利润表解析失败。未识别到“营业收入”和“营业成本”两行，请检查项目名称是否完整。");
    case Issue::IncomeHeading:
        return QStringLiteral("利润表解析失败。未识别到“项目”或“科目”列，请检查表头是否完整。");
    case Issue::IncomeCurrent:
        return QStringLiteral("利润表解析失败。未识别到“本期金额”列，请检查本期、本月或本年金额的表头是否完整。");
    case Issue::IncomeComparison:
        return QStringLiteral("利润表解析失败。未识别到比较期金额列，请检查上期、上年或本年累计金额的表头是否完整。");
    case Issue::IncomeAmounts:
        return QStringLiteral("利润表解析失败。未读到有效的非零金额，请核对金额列与项目行是否对齐。");
    case Issue::BalanceDates:
        return QStringLiteral("资产负债表解析失败。报告期间无效或有多组冲突日期，请核对表头中的日期。");
    case Issue::IncomeDates:
        return QStringLiteral("利润表解析失败。报告期间无效或有多组冲突日期，请核对表头中的日期。");
    case Issue::DifferentCompanies:
        return QStringLiteral("所选报表的企业名称不一致，请选择同一家企业的两张报表。");
    case Issue::Count: break;
    }
    return QString();
}

inline QString Guidance(const QString& reason)
{
    for (int i = 0; i < static_cast<int>(Issue::Count); ++i) {
        const QString known = Message(static_cast<Issue>(i));
        if (reason == known) return known;
    }
    return QString();
}

// Never relay free-form Python output, file paths or exception text.
inline QString ReportFailure(const QString& reason, bool ppt)
{
    if (reason == QStringLiteral("此模块当前无有效权限，请重新连接账号服务。"))
        return QStringLiteral("当前无法使用此功能，请重新连接账号服务。");
    if (reason.startsWith(QStringLiteral("分析结果已失效")))
        return QStringLiteral("请返回财税体检页面，重新分析后再生成报告。");
    if (reason.startsWith(QStringLiteral("无法保存")) || reason.startsWith(QStringLiteral("无法写入"))
            || reason.startsWith(QStringLiteral("无法创建")))
        return QStringLiteral("报告未能保存。请检查磁盘空间和文件夹写入权限后重试。");
    if (reason == QStringLiteral("PPT 运行环境文件缺失，请重新运行安装包修复")
            || reason == QStringLiteral("PPT 模板目录不存在，请重新运行安装包修复"))
        return QStringLiteral("PPT 组件不完整，请重新安装税参谋或联系客服。");
    return ppt ? QStringLiteral("PPT 报告未能生成，请重试。若仍无法生成，请联系客服。")
               : QStringLiteral("报告未能生成，请重试。若仍无法生成，请联系客服。");
}

inline QString MissingStatement(const QString& reason)
{
    if (reason == Message(Issue::MissingBalance)) return QStringLiteral("资产负债表");
    if (reason == Message(Issue::MissingIncome)) return QStringLiteral("利润表");
    return QString();
}
}
