#ifndef ANALYSISBASISCOMPOSER_H
#define ANALYSISBASISCOMPOSER_H

#include "analysisdetailcomposer.h"
#include "financialrulereferences.h"

// Attach evidence to already selected findings. Never evaluate a rule again:
// legacy selection and prose use randomness, and remain owned by the engine.
namespace AnalysisBasisComposer
{
inline AnalysisEvidenceLink Link(const AnalysisDetailSection& section, const AnalysisDetailRow& row)
{
    return {row.id, row.label, QStringLiteral("%1：%2；%3：%4；单位：%5")
        .arg(section.previousColumn,row.previousValue,section.currentColumn,row.currentValue,
             section.unit.isEmpty() ? QStringLiteral("待核对") : section.unit)};
}

inline QStringList BalanceAliases(const QString& label)
{
    QStringList labels{label};
    if (label==QStringLiteral("所有者权益合计")) labels << QStringLiteral("所有者权益(或股东权益)合计") << QStringLiteral("股东权益合计");
    if (label==QStringLiteral("实收资本")) labels << QStringLiteral("实收资本(或股本)净额") << QStringLiteral("实收资本(或股本)");
    if (label==QStringLiteral("固定资产")) labels << QStringLiteral("固定资产账面价值") << QStringLiteral("固定资产合计") << QStringLiteral("固定资产净额");
    if (label==QStringLiteral("交易性金融资产")) labels << QStringLiteral("以公允价值计量且其变动计入当期损益的金融资产");
    if (label==QStringLiteral("预收账款")) labels << QStringLiteral("预收款项");
    if (label==QStringLiteral("预付账款")) labels << QStringLiteral("预付款项");
    if (label==QStringLiteral("应交税费")) labels << QStringLiteral("应交税金");
    return labels;
}

inline void Attach(AnalysisSummary& summary, AnalysisFinding& finding, const FinancialRuleReference& reference)
{
    for (const auto& key : reference.income)
        for (const auto& section : summary.incomeDetails)
            for (const auto& row : section.rows)
                if (row.id=="fin.is."+key) finding.evidence.append(Link(section,row));
    for (const auto& label : reference.balance) {
        const auto aliases=BalanceAliases(label);
        bool found=false;
        for (const auto& section : summary.balanceDetails)
            for (const auto& row : section.rows)
                if (aliases.contains(row.label)) { finding.evidence.append(Link(section,row)); found=true; }
        if (found) continue;
        // A missing dependency is still a reviewable destination, without a
        // fabricated cell/page locator or a zero standing in for a missing row.
        if (summary.balanceDetails.isEmpty()) continue;
        FinancialValueRow missing;
        missing.label=missing.key=label;
        missing.current.state=missing.comparison.state=FinancialValueState::MissingRow;
        const QString id="fin.bs.required-"+QString::fromLatin1(QCryptographicHash::hash(label.toUtf8(),QCryptographicHash::Sha256).toHex().left(20));
        auto& section=summary.balanceDetails.last();
        // Keep unavailable dependencies separate from the source's accounting groups.
        if (section.id!="balance-other") {
            AnalysisDetailSection other=section; other.rows.clear(); other.id="balance-other";
            other.title=QStringLiteral("其他原表项目与待核对项目"); summary.balanceDetails.append(other);
        }
        auto& destination=summary.balanceDetails.last();
        const auto detail=AnalysisDetailComposer::Comparison(summary.balanceValues,missing,id);
        destination.rows.append(detail); finding.evidence.append(Link(destination,detail));
    }
    if (reference.balance.contains(QStringLiteral("所有者权益合计")) && !summary.balanceDetails.isEmpty())
        finding.evidence.append({"balance-equity",QStringLiteral("权益明细及可能的回填来源"),QStringLiteral("旧规则在部分合计为零时使用明细合计；此处逐项展示原表，不把回填值伪装成原单元格。")});
    if (reference.id=="ecwbb_weak_hbzjjz" && !summary.balanceDetails.isEmpty())
        finding.evidence.append({"balance-assets",QStringLiteral("全部资产项目"),QStringLiteral("旧规则还比较各资产项目减少额，需逐项核对。")});
    if (reference.balance.contains(QStringLiteral("负债合计")) && !summary.balanceDetails.isEmpty())
        finding.evidence.append({"balance-liabilities",QStringLiteral("负债合计的可能回填来源"),QStringLiteral("旧规则可能以流动与非流动负债相加回填零合计，相关原表金额在此核对。")});
    if (reference.balance.contains(QStringLiteral("非流动资产合计")) && !summary.balanceDetails.isEmpty())
        finding.evidence.append({"balance-assets",QStringLiteral("非流动资产的可能回填来源"),QStringLiteral("旧规则可能以总资产减流动资产回填零合计，相关原表金额在此核对。")});
}

inline AnalysisFinding Base(const AnalysisSummary& summary)
{
    AnalysisFinding finding;
    finding.period=summary.period; finding.context=summary.context;
    finding.approvalStatus=QStringLiteral("待核准");
    finding.approvalGap=QStringLiteral("会计定义：保留源表项目名称，未附外部核准定义；行业基准：未附权威来源、生效日期及适用范围；政策依据：未关联核准文件。以下记录现有分析行为，不能替代规则核准。所列为相关原表金额，并非旧规则回填后的中间值；单位、缺项与别名回填需按来源逐项确认。涉及混合单位或本年累计列时，原结论适用性待核准。");
    return finding;
}

inline QVector<AnalysisFinding> Compose(AnalysisSummary& summary, const CWZT_RESULT& result)
{
    QVector<AnalysisFinding> findings;
    const auto append=[&](const QStringList& titles, const QStringList& explanations,
                          const vector<int>& rules, const QString& kind, const QString& functions) {
        for (int i=0;i<titles.size();++i) {
            auto finding=Base(summary);
            const auto reference=i<int(rules.size()) ? FinancialRuleReferenceFor(rules[i]) : FinancialRuleReference{};
            finding.ruleId=reference.id.isEmpty() ? QStringLiteral("untracked-%1").arg(i) : reference.id;
            finding.id="basis-"+kind+"-"+finding.ruleId; finding.kind=kind;
            finding.title=titles[i]; finding.explanation=explanations.value(i);
            finding.calculation=reference.calculation.isEmpty() ? QStringLiteral("未记录规则与取数映射，待核准；不从结论文字推断依据。") : reference.calculation;
            finding.behaviorSource="cwtjzb.cpp / "+functions+" / "+finding.ruleId;
            Attach(summary,finding,reference);
            findings.append(finding);
        }
    };
    append(result.strListAdv,result.strListAdvMS,result.advantageRuleIds,"advantage","GetAdvantage / GetAdvJJMS / GetAdvMS");
    append(result.strListWeak,result.strListWeakMS,result.weaknessRuleIds,"risk","GetWeakness / GetWeakJJMS / GetWeakMS");
    append(result.strListYD,result.strListYDMS,result.weaknessRuleIds,"action","GetWeakness / GetWeakYDJJMS / GetWeakYDMS");
    if (!result.strEnding.isEmpty()) {
        auto conclusion=Base(summary);
        conclusion.id="basis-conclusion"; conclusion.ruleId="GetEnding"; conclusion.kind="conclusion";
        conclusion.title=QStringLiteral("综合结论依据"); conclusion.explanation=result.strEnding;
        conclusion.calculation=QStringLiteral("综合结论沿用本次分析原文。主要口径：毛利率=(收入−成本)/收入×100%；净利率=净利润/收入×100%；流动比率=流动资产/流动负债；速动比率=(流动资产−存货−预付账款)/流动负债。以下列出主要相关取数；综合分支、行业阈值与百分数尺度的适用性待核准，不能据此重新推定结论。");
        conclusion.behaviorSource="cwtjzb.cpp / GetEnding";
        conclusion.evidence={{"financial",QStringLiteral("本次经营优势、问题与建议"),QStringLiteral("查看逐项依据")},
            {"balance",QStringLiteral("资产负债明细"),summary.balanceValues.period},
            {"income",QStringLiteral("利润表明细"),summary.incomeValues.period}};
        FinancialRuleReference ending;
        ending.balance=QStringList{QStringLiteral("资产合计"),QStringLiteral("负债合计"),QStringLiteral("所有者权益合计"),
            QStringLiteral("流动资产合计"),QStringLiteral("流动负债合计"),QStringLiteral("货币资金"),
            QStringLiteral("应收账款"),QStringLiteral("存货"),QStringLiteral("预付账款"),QStringLiteral("固定资产")};
        ending.income=QStringList{"dyysr","dyycb","djlr","dxsfy","dglfy","dcwfy","dyffy", "dtzsy", "dqtsy",
            "djcktqsy","dgyjzbdsy","dxyjzss","dzcjzss","dzcczsy"};
        Attach(summary,conclusion,ending);
        findings.append(conclusion);
    }
    for (const auto& metric : summary.metrics) if (metric.id=="metric-net-margin") {
        auto margin=Base(summary);
        margin.id="basis-net-margin"; margin.ruleId="metric-net-margin"; margin.kind="metric";
        margin.title=QStringLiteral("净利率取数与口径");
        margin.explanation=metric.unavailableReason.isEmpty() ? metric.value+metric.unit : metric.unavailableReason;
        margin.calculation=metric.basis;
        margin.behaviorSource="app/legacybusinessanalysisadapter.cpp / OverviewMetrics";
        margin.approvalStatus=QStringLiteral("展示口径已核对；风险阈值不适用");
        margin.approvalGap=QStringLiteral("仅展示本期金额比率，不据此新增高低判断或风险等级；会计定义、行业基准和政策依据未作外部核准。");
        Attach(summary,margin,{QString(),{}, {"djlr","dyysr"},QString()});
        findings.append(margin);
    }
    return findings;
}
}

#endif
