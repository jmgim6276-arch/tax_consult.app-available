#ifndef EQUITYREPORTSECTION_H
#define EQUITYREPORTSECTION_H
#include "cwtjbase.h"

// Issue #13: presentation-only compatibility; parsing and tax rules are unchanged.
namespace EquityReportSection {
inline void Items(ZCFZB_New& balance, std::vector<ZCFZB_Item>& items)
{
    balance.Get_xm(items, ezcfz_syzqy);
    if (!items.empty()) return;
    // Some reports label the same existing group "股东权益". Read its children
    // without reclassifying the source model or inventing detail from totals.
    for (const ZCFZB_Item& group : balance.vecItem)
    {
        if (group.strName.contains(QStringLiteral("股东权益"))
                && !group.strName.contains(QStringLiteral("负债")))
            items.insert(items.end(), group.vecSubItem.begin(), group.vecSubItem.end());
    }
}
inline QString Notice()
{
    return QStringLiteral("本次未取得可分析的所有者权益明细，权益构成及明细变动分析暂不展示。请结合原始资产负债表核对。");
}
inline QString Summary(const ZCFZB_New& balance)
{
    for (const ZCFZB_Item& group : balance.vecItem)
    {
        if ((group.strName.startsWith(QStringLiteral("所有者权益")) || group.strName.startsWith(QStringLiteral("股东权益")))
                && group.strName.endsWith(QStringLiteral("计")))
        {
            const double divisor = balance.strDW == QStringLiteral("元") ? 10000.0 : 1.0;
            return QStringLiteral("已识别的权益合计（万元）：期初 %1，期末 %2。")
                    .arg(CWTJ_Base::GetLocaleDouble(group.dqc / divisor), CWTJ_Base::GetLocaleDouble(group.dqm / divisor));
        }
    }
    return QString(); // No total row: do not derive or fabricate a zero total.
}
inline void HtmlNotice(const ZCFZB_New& balance, std::vector<QString>& lines)
{
    lines.push_back(QStringLiteral("        <div class=\"section\">"));
    lines.push_back(QStringLiteral("            <h2 class=\"sub-title\">1.3、所有者权益</h2>"));
    lines.push_back(QStringLiteral("            <p><b>权益明细说明：</b>") + Notice() + QStringLiteral("</p>"));
    if (!Summary(balance).isEmpty()) lines.push_back(QStringLiteral("            <p>") + Summary(balance) + QStringLiteral("</p>"));
}
}
#endif
