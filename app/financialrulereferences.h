#ifndef FINANCIALRULEREFERENCES_H
#define FINANCIALRULEREFERENCES_H

#include "../cwtjbase.h"

// Explicit bindings to the selected legacy enum, never inferred from rendered
// finding titles. This is a navigation/source inventory, not a rule evaluator.
struct FinancialRuleReference
{
    QString id;
    QStringList balance;
    QStringList income;
    QString calculation;
};

inline FinancialRuleReference FinancialRuleReferenceFor(int rule)
{
#define REF(id, balance, income, formula) case id: return {QStringLiteral(#id), \
    QString::fromUtf8(balance).split('|',QString::SkipEmptyParts), \
    QString::fromLatin1(income).split('|',QString::SkipEmptyParts),QString::fromUtf8(formula)}
    switch (rule) {
    REF(ecwbb_adv_jlrgmd,"","djlr","净利润规模；年报/季度及单位参与现有阈值判断。");
    REF(ecwbb_adv_jlrnlq,"","dyysr|dyycb|djlr","毛利率=(收入−成本)/收入；净利率=净利润/收入；比较期按原列。");
    REF(ecwbb_adv_jlrjghl,"","dyysr|dyylr|djlr","营业利润率=营业利润/收入，结合净利润规模。");
    REF(ecwbb_adv_zcyyxlg,"资产合计","dyysr","总资产周转率=本期收入/平均总资产。");
    REF(ecwbb_adv_zcjgyh,"固定资产|资产合计","","固定资产/期末总资产。");
    REF(ecwbb_adv_zcldxq,"流动资产合计|资产合计","","流动资产/期末总资产。");
    REF(ecwbb_adv_cwwj,"负债合计|资产合计|流动负债合计","","资产负债率=负债/资产；同时核对流动负债占比。");
    REF(ecwbb_adv_fzfxd,"负债合计|资产合计|流动资产合计|流动负债合计|存货|预付账款|货币资金","","流动比率=流动资产/流动负债；旧规则速动比率=(流动资产−存货−预付账款)/流动负债，同时核对资产负债率及现金。");
    REF(ecwbb_adv_syzzz,"所有者权益合计","","比较期初和期末权益；旧规则可能以权益明细合计回填。");
    REF(ecwbb_adv_lcsygmd,"未分配利润|盈余公积","","留存收益=未分配利润+盈余公积。");
    REF(ecwbb_adv_cbkzyx,"","dyysr|dyycb","成本金额变动及毛利率=(收入−成本)/收入。");
    REF(ecwbb_adv_fykzyx,"","dyysr|dyycb|dxsfy|dglfy|dcwfy|dyffy|djlr","成本及四项期间费用之和的变动，结合净利率比较。");
    REF(ecwbb_adv_yysrzz,"","dyysr|djlr","本期/比较期收入及比较期净利润。");
    REF(ecwbb_adv_nkwy,"","djlr","本期/比较期净利润的正负变化。");
    REF(ecwbb_adv_cxyl,"","djlr","本期与比较期净利润是否均为正。");
    REF(ecwbb_adv_hknlq,"应收账款","dyysr","应收账款周转率=本期收入/平均应收账款。");
    REF(ecwbb_adv_dyhsy,"","dyysr|dqtsy|dtzsy|djcktqsy|dgyjzbdsy|dxyjzss|dzcjzss|dzcczsy|dyywsr","其他收益、投资收益及所列损益项合计/收入；缺项不能在核对时当作真实零。");
    REF(ecwbb_adv_c0to1,"","dyysr","比较期收入为零，本期收入达到旧规则金额条件。");
    REF(ecwbb_adv_dqjkto0,"短期借款","","期初借款与期末零余额。");
    REF(ecwbb_weak_ysdfxh,"","dyysr","本期与比较期收入下降幅度，按原列核对。");
    REF(ecwbb_weak_ysxh,"","dyysr","本期与比较期收入下降幅度，按原列核对。");
    REF(ecwbb_weak_ysto0,"","dyysr","本期收入规模；旧规则金额阈值适用性待核准。");
    REF(ecwbb_weak_ysis0,"","dyysr","旧模型本期收入为零；必须核对是否源表真实零。");
    REF(ecwbb_weak_yswffgcb,"","dyysr|dyycb","本期收入与营业成本比较。");
    REF(ecwbb_weak_yswffgfy,"","dyysr|dxsfy|dglfy|dcwfy|dyffy","本期收入分别与四项费用比较。");
    REF(ecwbb_weak_chjz,"存货","dyycb","存货变动与周转率=本期成本/平均存货。");
    REF(ecwbb_weak_xsfyjz,"","dyysr|dxsfy","销售费用变动及收入变动，比较期按原列。");
    REF(ecwbb_weak_glfyjz,"","dyysr|dglfy","管理费用变动及收入变动，比较期按原列。");
    REF(ecwbb_weak_xsfygg,"","dyysr|dxsfy","销售费用/本期收入。");
    REF(ecwbb_weak_glfygg,"","dyysr|dglfy","管理费用/本期收入。");
    REF(ecwbb_weak_yftrxj,"","dyffy","本期/比较期研发费用变动。");
    REF(ecwbb_weak_yfzbgg,"","dyysr|dyffy","研发费用/本期收入。");
    REF(ecwbb_weak_qtyskgg,"其他应收款|流动资产合计","","其他应收款/流动资产。");
    REF(ecwbb_weak_qtyskzj,"其他应收款","","其他应收款期初/期末变动。");
    REF(ecwbb_weak_qtyskfs,"其他应收款","","其他应收款期末负余额。");
    REF(ecwbb_weak_qtyfkgg,"其他应付款|流动负债合计","","其他应付款/流动负债。");
    REF(ecwbb_weak_qtyfkfs,"其他应付款","","其他应付款期末负余额。");
    REF(ecwbb_weak_fyjgsh,"","dyysr|dxsfy|dglfy|dcwfy","(销售费用+管理费用+财务费用)/收入；保留旧规则原口径。");
    REF(ecwbb_weak_cxks,"","djlr","本期与比较期净利润是否均为负。");
    REF(ecwbb_weak_wfplrfzz,"未分配利润","","未分配利润期初/期末差额及变动。");
    REF(ecwbb_weak_syzxj,"所有者权益合计","","权益期初/期末变动；旧规则可能以权益明细合计回填。");
    REF(ecwbb_weak_jzfx,"实收资本","","实收资本期初/期末变动；不据此认定已完成法律上的减资。");
    REF(ecwbb_weak_lrsh,"","dyysr|dqtsy|dtzsy|djcktqsy|dgyjzbdsy|dxyjzss|dzcjzss|dzcczsy|dyywsr","所列其他收益及损益合计/营业收入。");
    REF(ecwbb_weak_zcjgdy,"固定资产|无形资产","","固定资产及无形资产余额；缺项不能核对为真实零。");
    REF(ecwbb_weak_zcxldx,"应收账款|存货","dyysr","收入/平均应收账款及期末存货、应收款规模。");
    REF(ecwbb_weak_zceh,"应收账款","dyysr","应收账款变动与收入/平均应收账款的比较。");
    REF(ecwbb_weak_jrzcfx,"交易性金融资产|流动资产合计","","交易性金融资产/流动资产。");
    REF(ecwbb_weak_gdzcgmxj,"固定资产","dyysr","固定资产减少幅度，结合收入变动。");
    REF(ecwbb_weak_gdzcdfsz,"固定资产","","固定资产期初/期末增长幅度。");
    REF(ecwbb_weak_cqdtfyxj,"长期待摊费用","","长期待摊费用期初/期末减少幅度。");
    REF(ecwbb_weak_ylxldx,"","dyysr|dyycb|djlr","毛利率=(收入−成本)/收入；净利率=净利润/收入。");
    REF(ecwbb_weak_dqczyl,"流动资产合计|流动负债合计","","流动比率=流动资产/流动负债。");
    REF(ecwbb_weak_ldfzzz,"流动资产合计|流动负债合计","","流动负债与流动资产的期初/期末增加额比较。");
    REF(ecwbb_weak_ldfzzbg,"流动资产合计|流动负债合计|负债合计","","流动负债/总负债，同时核对流动资产规模。");
    REF(ecwbb_weak_hbzjbz,"流动资产合计|流动负债合计|货币资金|短期借款","","流动比率及现金与短期借款规模比较。");
    REF(ecwbb_weak_hbzjjs,"货币资金","","货币资金期初/期末减少幅度。");
    REF(ecwbb_weak_hbzjjz,"货币资金|实收资本|资本公积|负债合计|资产合计","djlr","现金增长，结合净利润、资本、负债以及各资产项目减少额；原叙述不证明具体交易。");
    REF(ecwbb_weak_ldzcjs,"流动资产合计","","流动资产期初/期末减少幅度。");
    REF(ecwbb_weak_dqczxj,"流动资产合计|流动负债合计|应付账款","","流动比率变动与应付账款增加幅度。");
    REF(ecwbb_weak_yingfzkzj,"应付账款","","应付账款期初/期末增加幅度。");
    REF(ecwbb_weak_yingfzk,"应付账款","","应付账款期初/期末减少幅度。");
    REF(ecwbb_weak_yingfzkfs,"应付账款","","应付账款期末负余额。");
    REF(ecwbb_weak_zbdz,"所有者权益合计","","期末权益负余额；旧规则可能以权益明细合计回填。");
    REF(ecwbb_weak_yuszkgg,"预收账款","dyysr","预收账款/本期收入。");
    REF(ecwbb_weak_yfzkgg,"预付账款|流动资产合计","","预付账款/流动资产。");
    REF(ecwbb_weak_yszkgg,"应收账款","dyysr","应收账款增长与收入增长/下降比较。");
    REF(ecwbb_weak_yszkyc,"应收账款","","应收账款期初/期末变动幅度。");
    REF(ecwbb_weak_yszkxj,"应收账款","","应收账款期初/期末减少幅度。");
    REF(ecwbb_weak_mlldx,"","dyysr|dyycb","毛利率=(收入−成本)/收入。");
    REF(ecwbb_weak_scdxwj,"货币资金","","期末货币资金规模；金额阈值适用性待核准。");
    REF(ecwbb_weak_ljksbw,"未分配利润","","期末未分配利润负余额；原名称/注释和阈值存在疑点，待独立核准。");
    REF(ecwbb_weak_cwggfx,"短期借款","djlr|dlxfy|dsdsfy","短期借款增长；旧口径利息保障倍数=(净利润+利息费用+所得税费用)/利息费用。");
    REF(ecwbb_weak_dqjkcx,"短期借款|流动负债合计","","期初/期末短期借款及短期借款/流动负债。");
    REF(ecwbb_weak_dqjkfs,"短期借款","","期末短期借款负余额。");
    REF(ecwbb_weak_ldxkj,"货币资金|流动负债合计|所有者权益合计","","货币资金与流动负债比较，同时核对权益负余额。");
    REF(ecwbb_weak_yjsfzz,"应交税费","","应交税费期初非正、期末转正的余额变化。");
    REF(ecwbb_weak_yjsffs,"应交税费","","应交税费期末负余额。");
    REF(ecwbb_weak_sdszz,"","dyysr|dsdsfy","所得税费用增加，结合收入不增长的条件。");
    REF(ecwbb_weak_cqgqtz,"长期股权投资|非流动资产合计","","投资期初/期末余额相同及规模条件。");
    REF(ecwbb_weak_zqtz,"债权投资|非流动资产合计","","投资期初/期末余额相同及规模条件。");
    REF(ecwbb_weak_qtzqtz,"其他债权投资|非流动资产合计","","投资期初/期末余额相同及规模条件。");
    REF(ecwbb_weak_qtqygjtz,"其他权益工具投资|非流动资产合计","","投资期初/期末余额相同及规模条件。");
    REF(ecwbb_weak_qtfldjrzc,"其他非流动金融资产|非流动资产合计","","投资期初/期末余额相同及规模条件。");
    }
#undef REF
    return {};
}

#endif
