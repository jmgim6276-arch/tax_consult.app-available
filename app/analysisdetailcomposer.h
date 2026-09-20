#ifndef ANALYSISDETAILCOMPOSER_H
#define ANALYSISDETAILCOMPOSER_H

#include "analysisreview.h"
#include <QCryptographicHash>
#include <QSet>
#include <QtGlobal>

// Display calculations live at the Adapter boundary, never in the widget and
// never feed back into the historical report/risk model.
namespace AnalysisDetailComposer
{
inline AnalysisDetailRow Comparison(const FinancialStatementValues& statement,
    const FinancialValueRow& row, const QString& id)
{
    AnalysisDetailRow out;
    out.id=id; out.label=row.label; out.group=row.group; out.originalItem=row.originalItem;
    const QString previousReason=statement.Reason(row.comparison);
    const QString currentReason=statement.Reason(row.current);
    out.previousValue=previousReason.isEmpty() ? QString::number(row.comparison.value,'f',2) : previousReason;
    out.currentValue=currentReason.isEmpty() ? QString::number(row.current.value,'f',2) : currentReason;
    out.previousSource=statement.SourceText(row,false); out.currentSource=statement.SourceText(row,true);
    if (!previousReason.isEmpty() || !currentReason.isEmpty()) {
        out.changeReason=QStringLiteral("金额或单位未完整确认，无法计算变动");
        return out;
    }
    const double difference=row.current.value-row.comparison.value;
    if (qIsFinite(difference)) out.difference=QString::number(difference,'f',2);
    // Same numerical convention as AnalysisReportComposer::MakeRow (#21).
    if (qFuzzyIsNull(row.comparison.value)) out.changeReason=QStringLiteral("比较基数为零，变动率不可计算");
    else {
        const double rate=difference/qAbs(row.comparison.value)*100.0;
        if (qIsFinite(rate)) out.changeRate=QString::number(rate,'f',2)+QStringLiteral("%");
        else out.changeReason=QStringLiteral("变动率超出可显示范围");
    }
    return out;
}

inline QVector<AnalysisDetailSection> Balance(const FinancialStatementValues& statement)
{
    if (statement.statement.isEmpty()) return {};
    struct Expected { const char* id; const char* label; int section; };
    static const Expected expected[]={
        {"cash","货币资金",0},{"receivables","应收账款",0},{"prepayments","预付账款",0},
        {"inventory","存货",0},{"current-assets","流动资产合计",0},{"fixed-assets","固定资产",0},
        {"intangibles","无形资产",0},{"deferred-expenses","长期待摊费用",0},
        {"noncurrent-assets","非流动资产合计",0},{"assets","资产合计",0},
        {"short-loans","短期借款",1},{"payables","应付账款",1},{"taxes-payable","应交税费",1},
        {"other-payables","其他应付款",1},{"current-liabilities","流动负债合计",1},
        {"long-loans","长期借款",1},{"noncurrent-liabilities","非流动负债合计",1},{"liabilities","负债合计",1},
        {"capital","实收资本",2},{"retained-earnings","未分配利润",2},{"equity","所有者权益合计",2},
        {"liabilities-equity","负债和所有者权益合计",2}};
    QVector<AnalysisDetailSection> sections;
    const QStringList ids={"balance-assets","balance-liabilities","balance-equity","balance-other"};
    const QStringList titles={QStringLiteral("资产明细"),QStringLiteral("负债明细"),QStringLiteral("所有者权益明细"),QStringLiteral("其他原表项目")};
    for (int i=0;i<ids.size();++i) {
        AnalysisDetailSection section;
        section.id=ids[i]; section.title=titles[i]; section.period=statement.period; section.unit=statement.unit;
        section.previousColumn=QStringLiteral("期初金额 / ")+statement.comparisonColumn;
        section.currentColumn=QStringLiteral("期末金额 / ")+statement.currentColumn;
        section.comparisonBasis=QStringLiteral("差额 = 期末 − 期初；变动率 = (期末 − 期初) ÷ |期初| × 100%。沿用现有报告数值口径，不据此新增风险判断。");
        sections.append(section);
    }
    QSet<QString> found;
    int extra=0;
    for (auto row : statement.rows) {
        int section=3;
        QString id;
        // Explicit accounting label aliases; originalItem always stays intact.
        if (row.label==QStringLiteral("资产总计")) row.label=QStringLiteral("资产合计");
        if (row.label==QStringLiteral("负债总计")) row.label=QStringLiteral("负债合计");
        if (row.label==QStringLiteral("股东权益合计")) row.label=QStringLiteral("所有者权益合计");
        if (row.label==QStringLiteral("负债和股东权益总计") || row.label==QStringLiteral("负债和所有者权益总计"))
            row.label=QStringLiteral("负债和所有者权益合计");
        for (const auto& item : expected) if (row.label==QString::fromUtf8(item.label)) {
            id=QString::fromLatin1(item.id); section=item.section;
            const bool duplicate=found.contains(id);
            found.insert(id);
            if (duplicate) id+=QStringLiteral("-duplicate-%1").arg(extra++);
            break;
        }
        if (id.isEmpty()) {
            if (row.group.contains(QStringLiteral("权益"))) section=2;
            else if (row.group.contains(QStringLiteral("负债"))) section=1;
            else if (row.group.contains(QStringLiteral("资产"))) section=0;
            id="source-"+QString::fromLatin1(QCryptographicHash::hash(
                (row.group+row.key+QString::number(extra++)).toUtf8(),QCryptographicHash::Sha256).toHex().left(20));
        }
        sections[section].rows.append(Comparison(statement,row,"fin.bs."+id));
    }
    for (const auto& item : expected) {
        const QString id=QString::fromLatin1(item.id);
        if (found.contains(id)) continue;
        FinancialValueRow row;
        row.label=QString::fromUtf8(item.label); row.key=row.label;
        row.current.state=row.comparison.state=FinancialValueState::MissingRow;
        sections[item.section].rows.append(Comparison(statement,row,"fin.bs."+id));
    }
    if (sections.last().rows.isEmpty()) sections.removeLast();
    return sections;
}

inline QVector<AnalysisDetailSection> Income(const FinancialStatementValues& statement, bool comparisonIsCumulative)
{
    if (statement.statement.isEmpty()) return {};
    AnalysisDetailSection section;
    section.id="income-details"; section.title=QStringLiteral("收入、成本、费用与利润");
    section.period=statement.period; section.unit=statement.unit;
    section.previousColumn=QStringLiteral("比较期 / ")+statement.comparisonColumn;
    section.currentColumn=QStringLiteral("本期 / ")+statement.currentColumn;
    section.comparisonBasis=QStringLiteral("差额 = 本期 − 比较期；变动率 = (本期 − 比较期) ÷ |比较期| × 100%。金额保留本表单位；缺项不作为零参与计算。");
    if (comparisonIsCumulative)
        section.comparisonBasis+=QStringLiteral("比较列为本年累计口径，所列差额和变动率不代表同比或环比。");
    for (const auto& row : statement.rows)
        section.rows.append(Comparison(statement,row,"fin.is."+row.key));
    return {section};
}
}

#endif
