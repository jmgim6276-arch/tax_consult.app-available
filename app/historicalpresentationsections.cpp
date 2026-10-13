#include "historicalpresentationsections.h"
#include <set>

bool HistoricalPresentationSections::FinancialSummary(const CWZT_RESULT& result, PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    const QStringList titles[] = {result.strListAdv, result.strListWeak, result.strListYD};
    const QStringList details[] = {result.strListAdvMS, result.strListWeakMS, result.strListYDMS};
    for (int group = 0; group < 3; ++group)
        if (titles[group].size() > 3 || titles[group].size() != details[group].size())
        { error = QStringLiteral("总结标题与说明数量不匹配或超过原模板容量"); return false; }
    if (titles[0].isEmpty() && titles[1].isEmpty() && titles[2].isEmpty())
    {
        plan.deletedSlides << 35 << 36;
        return true;
    }
    const int slide = titles[0].isEmpty() ? 36 : 35;
    plan.deletedSlides << (slide == 35 ? 36 : 35);
    PresentationTemplateReplacement text;
    text.slide = slide;
    for (int group = 0; group < 3; ++group)
    {
        // Page 36 has no advantage group. Risk/advice slots do exist on both
        // variants and must be cleared even when their input lists are empty.
        if (group == 0 && titles[group].isEmpty()) continue;
        for (int row = 0; row < 3; ++row)
        {
            const QString prefix = QString::number(group+1) + '-';
            text.values[prefix + QString::number(row*2+1)].text = row < titles[group].size() ? titles[group][row] : QString();
            text.values[prefix + QString::number(row*2+2)].text = row < titles[group].size() ? details[group][row] + QStringLiteral("。") : QString();
        }
    }
    text.values["end"].text = result.strEnding.isEmpty() ? QString() : result.strEnding + QStringLiteral("。");
    plan.replacements.append(text);
    return true;
}

bool HistoricalPresentationSections::FinancialIndicatorsTable(const CWBB& report, const std::vector<QStringList>& rows,
                                                               PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    if (rows.empty() || rows.size() > 10000 || (rows[0].size() != 4 && rows[0].size() != 6))
    { error = QStringLiteral("财务指标数据为空、超过大小限制或列数异常"); return false; }
    const bool single = rows[0].size() == 4;
    for (const auto& row : rows)
        if (row.size() != rows[0].size())
        { error = QStringLiteral("财务指标数据列数不一致"); return false; }
    PresentationTemplateTable table;
    table.slide = single ? 33 : 34;
    const int half = single ? 4 : 5;
    for (size_t index = 0; index < rows.size(); index += 2)
    {
        QStringList output;
        for (size_t item = index; item < index+2; ++item)
        {
            if (item >= rows.size()) { for (int c = 0; c < half; ++c) output.append(QString()); continue; }
            const auto& row = rows[item];
            if (single) output << row[0] << row[1] << row[2] << row[3];
            else output << row[0] << row[2] << row[1] << row[4] << row[5];
        }
        table.rows.append(output);
    }
    plan.tables.append(table);
    plan.deletedSlides << (single ? 34 : 33);
    auto header = [&](int column, const QString& name) {
        PresentationTemplateCell cell;
        cell.slide = table.slide; cell.column = column;
        cell.text = CWTJ_Base::GetZCFZB_SQName(name); cell.fallbackColor = "FFFFFF";
        plan.cells.append(cell);
    };
    if (single) { header(1, report.lrb.strBQName); header(5, report.lrb.strBQName); }
    else
    {
        header(1, report.lrb.strSQName); header(6, report.lrb.strSQName);
        header(2, report.lrb.strBQName); header(7, report.lrb.strBQName);
    }
    if (rows.size() >= 9 && rows.size() <= 12)
    {
        PresentationTemplateRowHeight height;
        height.slide = table.slide;
        height.height = rows.size() <= 10 ? 914400 : 822960;
        plan.rowHeights.append(height);
    }
    return true;
}

namespace {
void Cell(PresentationTemplatePlan& plan, int slide, int row, int column, const QString& text, ENUM_Report_Theme theme)
{
    PresentationTemplateCell cell;
    cell.slide = slide; cell.row = row; cell.column = column; cell.text = text;
    cell.fallbackColor = theme == etheme_ppt_dark ? "BDD7EE" : "0070C0";
    plan.cells.append(cell);
}
}

// Adapted from original CWTJ_DC_SW_ppt::GenLRB / GenZCFZB.
// Keep the original aliases and zero-triggered fallbacks; no new tax decisions.

void HistoricalPresentationSections::IncomeStatement(CWBB& cwbb, int slide, ENUM_Report_Theme theme, PresentationTemplatePlan& plan)
{
    PresentationTemplateReplacement unit;
    unit.slide = slide;
    unit.values[QStringLiteral("元")].text = cwbb.lrb.strDW;
    plan.replacements.append(unit);
    Cell(plan, slide, 0, 1, cwbb.lrb.strSQName, theme);
    Cell(plan, slide, 0, 2, cwbb.lrb.strBQName, theme);
    Cell(plan, slide, 1, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq), theme);
    Cell(plan, slide, 1, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq), theme);
    Cell(plan, slide, 2, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq), theme);
    Cell(plan, slide, 2, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq), theme);
    Cell(plan, slide, 3, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dxsfy_sq), theme);
    Cell(plan, slide, 3, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dxsfy_bq), theme);
    Cell(plan, slide, 4, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dglfy_sq), theme);
    Cell(plan, slide, 4, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dglfy_bq), theme);
    Cell(plan, slide, 5, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dcwfy_sq), theme);
    Cell(plan, slide, 5, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dcwfy_bq), theme);
    Cell(plan, slide, 6, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyffy_sq), theme);
    Cell(plan, slide, 6, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyffy_bq), theme);
    Cell(plan, slide, 7, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsjjfj_sq), theme);
    Cell(plan, slide, 7, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsjjfj_bq), theme);
    Cell(plan, slide, 8, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq), theme);
    Cell(plan, slide, 8, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq), theme);
    Cell(plan, slide, 9, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywsr_sq), theme);
    Cell(plan, slide, 9, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywsr_bq), theme);
    Cell(plan, slide, 10, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywzc_sq), theme);
    Cell(plan, slide, 10, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywzc_bq), theme);
    Cell(plan, slide, 11, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_sq), theme);
    Cell(plan, slide, 11, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq), theme);
    Cell(plan, slide, 12, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsdsfy_sq), theme);
    Cell(plan, slide, 12, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsdsfy_bq), theme);
    Cell(plan, slide, 13, 1, CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq), theme);
    Cell(plan, slide, 13, 2, CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq), theme);
}

void HistoricalPresentationSections::BalanceSheet(CWBB& cwbb, int slide, ENUM_Report_Theme theme, PresentationTemplatePlan& plan)
{
    PresentationTemplateReplacement unit;
    unit.slide = slide;
    unit.values[QStringLiteral("元")].text = cwbb.zcfzb.strDW;
    plan.replacements.append(unit);
    double dfzhj_qm    = cwbb.zcfzb.GetValue("负债总计", false);
    double dfzhj_qc    = cwbb.zcfzb.GetValue("负债总计", true);
    double dldfzhj_qc  = cwbb.zcfzb.GetValue("流动负债合计", true);
    double dldfzhj_qm  = cwbb.zcfzb.GetValue("流动负债合计", false);
    double dfldfzhj_qc = cwbb.zcfzb.GetValue("非流动负债合计", true);
    double dfldfzhj_qm = cwbb.zcfzb.GetValue("非流动负债合计", false);
    if (dfldfzhj_qc == 0.0f)
        dfldfzhj_qc = cwbb.zcfzb.GetValue("长期负债合计", true);
    if (dfldfzhj_qm == 0.0f)
        dfldfzhj_qm = cwbb.zcfzb.GetValue("长期负债合计", false);
    if (dfldfzhj_qc==0.0f && dfzhj_qc!=0.0f && dfzhj_qc-dldfzhj_qc!=0.0f)
        dfldfzhj_qc = dfzhj_qc-dldfzhj_qc;
    if (dfldfzhj_qm==0.0f && dfzhj_qm!=0.0f && dfzhj_qm-dldfzhj_qm!=0.0f)
        dfldfzhj_qm = dfzhj_qm-dldfzhj_qm;
    if (dfzhj_qc==0.0f && (dldfzhj_qc!=0.0f || dfldfzhj_qc!=0.0f))
        dfzhj_qc = dldfzhj_qc + dfldfzhj_qc;
    if (dfzhj_qm==0.0f && (dldfzhj_qm!=0.0f || dfldfzhj_qm!=0.0f))
        dfzhj_qm = dldfzhj_qm + dfldfzhj_qm;

    double dldzchj_qc = cwbb.zcfzb.GetValue("流动资产合计", true);
    double dldzchj_qm = cwbb.zcfzb.GetValue("流动资产合计", false);
    double dch_qm     = cwbb.zcfzb.GetValue("存货", false);
    double dch_qc     = cwbb.zcfzb.GetValue("存货", true);
    double dyfzk_qm   = cwbb.zcfzb.GetValue("预付账款", false);
    if (dyfzk_qm == 0.0f)
        dyfzk_qm = cwbb.zcfzb.GetValue("预付款项", false);
    double dyfzk_qc   = cwbb.zcfzb.GetValue("预付账款", true);
    if (dyfzk_qc == 0.0f)
        dyfzk_qc = cwbb.zcfzb.GetValue("预付款项", true);
    double dzchj_qm   = cwbb.zcfzb.GetValue("资产合计", false);
    double dzchj_qc   = cwbb.zcfzb.GetValue("资产合计", true);
    double dyszk_qm   = cwbb.zcfzb.GetValue("应收账款", false);
    double dyszk_qc   = cwbb.zcfzb.GetValue("应收账款", true);
    double ddqjk_qm   = cwbb.zcfzb.GetValue("短期借款", false);
    double ddqjk_qc   = cwbb.zcfzb.GetValue("短期借款", true);
    double dqtysk_qc  = cwbb.zcfzb.GetValue("其他应收款", true);
    double dqtysk_qm  = cwbb.zcfzb.GetValue("其他应收款", false);
    double dqtyfk_qc  = cwbb.zcfzb.GetValue("其他应付款", true);
    double dqtyfk_qm  = cwbb.zcfzb.GetValue("其他应付款", false);
    double djyxjrzc_qc = cwbb.zcfzb.GetValue("交易性金融资产", true);
    double djyxjrzc_qm = cwbb.zcfzb.GetValue("交易性金融资产", false);
    if (djyxjrzc_qc == 0.0f)
        djyxjrzc_qc = cwbb.zcfzb.GetValue("以公允价值计量且其变动计入当期损益的金融资产", true);
    if (djyxjrzc_qm == 0.0f)
        djyxjrzc_qm = cwbb.zcfzb.GetValue("以公允价值计量且其变动计入当期损益的金融资产", false);
    double dyingfzk_qc = cwbb.zcfzb.GetValue("应付账款", true);
    double dyingfzk_qm = cwbb.zcfzb.GetValue("应付账款", false);
    double dyuszk_qm   = cwbb.zcfzb.GetValue("预收账款", false);
    if (dyuszk_qm == 0.0f)
        dyuszk_qm = cwbb.zcfzb.GetValue("预收款项", false);
    double dyuszk_qc   = cwbb.zcfzb.GetValue("预收账款", true);
    if (dyuszk_qc == 0.0f)
        dyuszk_qc = cwbb.zcfzb.GetValue("预收款项", true);
    double dhbzj_qc = cwbb.zcfzb.GetValue("货币资金", true);
    double dhbzj_qm = cwbb.zcfzb.GetValue("货币资金", false);
    double dyfzgxc_qc = cwbb.zcfzb.GetValue("应付职工薪酬", true);
    if (dyfzgxc_qc == 0.0f)
        dyfzgxc_qc = cwbb.zcfzb.GetValue("应付工资", true);
    double dyfzgxc_qm = cwbb.zcfzb.GetValue("应付职工薪酬", false);
    if (dyfzgxc_qm == 0.0f)
        dyfzgxc_qm = cwbb.zcfzb.GetValue("应付工资", false);
    double dyjsf_qc = cwbb.zcfzb.GetValue("应交税费", true);
    if (dyjsf_qc == 0.0f)
        dyjsf_qc = cwbb.zcfzb.GetValue("应交税金", true);
    double dyjsf_qm = cwbb.zcfzb.GetValue("应交税费", false);
    if (dyjsf_qm == 0.0f)
        dyjsf_qm = cwbb.zcfzb.GetValue("应交税金", false);
    double dwxzc_qc   = cwbb.zcfzb.GetValue("无形资产", true);
    double dwxzc_qm   = cwbb.zcfzb.GetValue("无形资产", false);
    double dcqdtfy_qc = cwbb.zcfzb.GetValue("长期待摊费用", true);
    double dcqdtfy_qm = cwbb.zcfzb.GetValue("长期待摊费用", false);
    double dcqgqtz_qc = cwbb.zcfzb.GetValue("长期股权投资", true);
    double dcqgqtz_qm = cwbb.zcfzb.GetValue("长期股权投资", false);
    double dzqtz_qc   = cwbb.zcfzb.GetValue("债权投资", true);
    double dzqtz_qm   = cwbb.zcfzb.GetValue("债权投资", false);
    double dqtzqtz_qc = cwbb.zcfzb.GetValue("其他债权投资", true);
    double dqtzqtz_qm = cwbb.zcfzb.GetValue("其他债权投资", false);
    double dqtqygjtz_qc = cwbb.zcfzb.GetValue("其他权益工具投资", true);
    double dqtqygjtz_qm = cwbb.zcfzb.GetValue("其他权益工具投资", false);
    double dqtfldjrzc_qc = cwbb.zcfzb.GetValue("其他非流动金融资产", true);
    double dqtfldjrzc_qm = cwbb.zcfzb.GetValue("其他非流动金融资产", false);
    double dfldzchj_qc = cwbb.zcfzb.GetValue("非流动资产合计", true);
    double dfldzchj_qm = cwbb.zcfzb.GetValue("非流动资产合计", false);
    if (dzchj_qm-dldzchj_qm!=dfldzchj_qm && dfldzchj_qm==0.0f)
        dfldzchj_qm = dzchj_qm - dldzchj_qm;
    if (dzchj_qc-dldzchj_qc!=dfldzchj_qc && dfldzchj_qc==0.0f)
        dfldzchj_qc = dzchj_qc - dldzchj_qc;
    double dzjgc_qc = cwbb.zcfzb.GetValue("在建工程", true);
    double dzjgc_qm = cwbb.zcfzb.GetValue("在建工程", false);

    double dgdzc_qc = cwbb.zcfzb.GetValue("固定资产", true);
    if (dgdzc_qc == 0.0f)
        dgdzc_qc = cwbb.zcfzb.GetValue("固定资产账面价值", true);
    if (dgdzc_qc == 0.0f)
        dgdzc_qc = cwbb.zcfzb.GetValue("固定资产合计", true);
    if (dgdzc_qc == 0.0f)
        dgdzc_qc = cwbb.zcfzb.GetValue("固定资产净额", true); // AI说应该看固定资产净额
    double dgdzc_qm = cwbb.zcfzb.GetValue("固定资产", false);
    if (dgdzc_qm == 0.0f)
        dgdzc_qm = cwbb.zcfzb.GetValue("固定资产账面价值", false);
    if (dgdzc_qm == 0.0f)
        dgdzc_qm = cwbb.zcfzb.GetValue("固定资产合计", false);
    if (dgdzc_qm == 0.0f)
        dgdzc_qm = cwbb.zcfzb.GetValue("固定资产净额", false);

    double dqtldzc_qc  = cwbb.zcfzb.GetValue("其他流动资产", true);
    double dqtldzc_qm  = cwbb.zcfzb.GetValue("其他流动资产", false);
    double dqtfldzc_qc = cwbb.zcfzb.GetValue("其他非流动资产", true);
    double dqtfldzc_qm = cwbb.zcfzb.GetValue("其他非流动资产", false);
    double dqtldfz_qc  = cwbb.zcfzb.GetValue("其他流动负债", true);
    double dqtldfz_qm  = cwbb.zcfzb.GetValue("其他流动负债", false);
    double dcqjk_qc    = cwbb.zcfzb.GetValue("长期借款", true);
    double dcqjk_qm    = cwbb.zcfzb.GetValue("长期借款", false);
    double dcqyfk_qc   = cwbb.zcfzb.GetValue("长期应付款", true);
    double dcqyfk_qm   = cwbb.zcfzb.GetValue("长期应付款", false);
    double dqtfldfz_qc = cwbb.zcfzb.GetValue("其他非流动负债", true);
    double dqtfldfz_qm = cwbb.zcfzb.GetValue("其他非流动负债", false);

    vector<ZCFZB_Item> vecsyzqyxm;
    cwbb.zcfzb.Get_xm(vecsyzqyxm, ezcfz_syzqy);

    // 有可能出现：实收资本（或股本）/减：已归还投资/实收资本（或股本）净额的模式
    set<QString> setName;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); ++it)
    {
        for (auto itset=setName.begin(); itset!=setName.end(); ++itset)
        {
            if (it->strName.indexOf(*itset) == 0)
            {
                setName.erase(itset);
                break;
            }
        }
        setName.insert(it->strName);
    }
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (setName.find(it->strName) == setName.end())
            it = vecsyzqyxm.erase(it);
        else
            ++it;
    }

    QString strTemp;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (it->dqc==0.0f && it->dqm==0.0f)
            it = vecsyzqyxm.erase(it);
        else
            ++it;
    }

    double dsyzqyhj_qc = cwbb.zcfzb.GetValue("所有者权益(或股东权益)合计", true);
    double dsyzqyhj_qm = cwbb.zcfzb.GetValue("所有者权益(或股东权益)合计", false);
    if (dsyzqyhj_qc == 0.0f)
    {
        for (ZCFZB_Item item : vecsyzqyxm)
        {
            dsyzqyhj_qc += item.dqc;
        }
    }
    if (dsyzqyhj_qm == 0.0f)
    {
        for (ZCFZB_Item item : vecsyzqyxm)
        {
            dsyzqyhj_qm += item.dqm;
        }
    }
    double dsszb_qm  = cwbb.zcfzb.GetValue("实收资本(或股本)净额", false);
    double dsszb_qc  = cwbb.zcfzb.GetValue("实收资本(或股本)净额", true);
    if (dsszb_qm == 0.0f)
        dsszb_qm = cwbb.zcfzb.GetValue("实收资本(或股本)", false);
    if (dsszb_qc == 0.0f)
        dsszb_qc = cwbb.zcfzb.GetValue("实收资本(或股本)", true);
    if (dsszb_qm == 0.0f)
        dsszb_qm = cwbb.zcfzb.GetValue("实收资本", false);
    if (dsszb_qc == 0.0f)
        dsszb_qc = cwbb.zcfzb.GetValue("实收资本", true);
    double dzbgj_qm   = cwbb.zcfzb.GetValue("资本公积", false);
    double dzbgj_qc   = cwbb.zcfzb.GetValue("资本公积", true);
    double dwfplr_qm  = cwbb.zcfzb.GetValue("未分配利润", false);
    double dwfplr_qc  = cwbb.zcfzb.GetValue("未分配利润", true);
    double dyygj_qm   = cwbb.zcfzb.GetValue("盈余公积", false);
    double dyygj_qc   = cwbb.zcfzb.GetValue("盈余公积", true);
    double dqtzhsy_qm = cwbb.zcfzb.GetValue("其他综合收益", false);
    double dqtzhsy_qc = cwbb.zcfzb.GetValue("其他综合收益", true);
    double dzxcb_qm   = cwbb.zcfzb.GetValue("专项储备", false);
    double dzxcb_qc   = cwbb.zcfzb.GetValue("专项储备", true);
    Cell(plan, slide, 0, 1, cwbb.zcfzb.strQCName, theme);
    Cell(plan, slide, 0, 4, cwbb.zcfzb.strQCName, theme);
    Cell(plan, slide, 0, 2, cwbb.zcfzb.strQMName, theme);
    Cell(plan, slide, 0, 5, cwbb.zcfzb.strQMName, theme);
    Cell(plan, slide, 1, 1, CWTJ_Base::GetLocaleDouble(dldzchj_qc), theme);
    Cell(plan, slide, 1, 2, CWTJ_Base::GetLocaleDouble(dldzchj_qm), theme);
    Cell(plan, slide, 2, 1, CWTJ_Base::GetLocaleDouble(dhbzj_qc), theme);
    Cell(plan, slide, 2, 2, CWTJ_Base::GetLocaleDouble(dhbzj_qm), theme);
    Cell(plan, slide, 3, 1, CWTJ_Base::GetLocaleDouble(dyszk_qc), theme);
    Cell(plan, slide, 3, 2, CWTJ_Base::GetLocaleDouble(dyszk_qm), theme);
    Cell(plan, slide, 4, 1, CWTJ_Base::GetLocaleDouble(dyfzk_qc), theme);
    Cell(plan, slide, 4, 2, CWTJ_Base::GetLocaleDouble(dyfzk_qm), theme);
    Cell(plan, slide, 5, 1, CWTJ_Base::GetLocaleDouble(dqtysk_qc), theme);
    Cell(plan, slide, 5, 2, CWTJ_Base::GetLocaleDouble(dqtysk_qm), theme);
    Cell(plan, slide, 6, 1, CWTJ_Base::GetLocaleDouble(dch_qc), theme);
    Cell(plan, slide, 6, 2, CWTJ_Base::GetLocaleDouble(dch_qm), theme);
    Cell(plan, slide, 7, 1, CWTJ_Base::GetLocaleDouble(dqtldzc_qc), theme);
    Cell(plan, slide, 7, 2, CWTJ_Base::GetLocaleDouble(dqtldzc_qm), theme);
    Cell(plan, slide, 8, 1, CWTJ_Base::GetLocaleDouble(dfldzchj_qc), theme);
    Cell(plan, slide, 8, 2, CWTJ_Base::GetLocaleDouble(dfldzchj_qm), theme);
    Cell(plan, slide, 9, 1, CWTJ_Base::GetLocaleDouble(dgdzc_qc), theme);
    Cell(plan, slide, 9, 2, CWTJ_Base::GetLocaleDouble(dgdzc_qm), theme);
    Cell(plan, slide, 10, 1, CWTJ_Base::GetLocaleDouble(dwxzc_qc), theme);
    Cell(plan, slide, 10, 2, CWTJ_Base::GetLocaleDouble(dwxzc_qm), theme);
    Cell(plan, slide, 11, 1, CWTJ_Base::GetLocaleDouble(dcqdtfy_qc), theme);
    Cell(plan, slide, 11, 2, CWTJ_Base::GetLocaleDouble(dcqdtfy_qm), theme);
    Cell(plan, slide, 12, 1, CWTJ_Base::GetLocaleDouble(dqtfldzc_qc), theme);
    Cell(plan, slide, 12, 2, CWTJ_Base::GetLocaleDouble(dqtfldzc_qm), theme);
    Cell(plan, slide, 13, 1, CWTJ_Base::GetLocaleDouble(dzchj_qc), theme);
    Cell(plan, slide, 13, 2, CWTJ_Base::GetLocaleDouble(dzchj_qm), theme);
    Cell(plan, slide, 1, 4, CWTJ_Base::GetLocaleDouble(dldfzhj_qc), theme);
    Cell(plan, slide, 1, 5, CWTJ_Base::GetLocaleDouble(dldfzhj_qm), theme);
    Cell(plan, slide, 2, 4, CWTJ_Base::GetLocaleDouble(ddqjk_qc), theme);
    Cell(plan, slide, 2, 5, CWTJ_Base::GetLocaleDouble(ddqjk_qm), theme);
    Cell(plan, slide, 3, 4, CWTJ_Base::GetLocaleDouble(dyingfzk_qc), theme);
    Cell(plan, slide, 3, 5, CWTJ_Base::GetLocaleDouble(dyingfzk_qm), theme);
    Cell(plan, slide, 4, 4, CWTJ_Base::GetLocaleDouble(dyfzgxc_qc), theme);
    Cell(plan, slide, 4, 5, CWTJ_Base::GetLocaleDouble(dyfzgxc_qm), theme);
    Cell(plan, slide, 5, 4, CWTJ_Base::GetLocaleDouble(dyjsf_qc), theme);
    Cell(plan, slide, 5, 5, CWTJ_Base::GetLocaleDouble(dyjsf_qm), theme);
    Cell(plan, slide, 6, 4, CWTJ_Base::GetLocaleDouble(dqtyfk_qc), theme);
    Cell(plan, slide, 6, 5, CWTJ_Base::GetLocaleDouble(dqtyfk_qm), theme);
    Cell(plan, slide, 7, 4, CWTJ_Base::GetLocaleDouble(dqtldfz_qc), theme);
    Cell(plan, slide, 7, 5, CWTJ_Base::GetLocaleDouble(dqtldfz_qm), theme);
    Cell(plan, slide, 8, 4, CWTJ_Base::GetLocaleDouble(dfldfzhj_qc), theme);
    Cell(plan, slide, 8, 5, CWTJ_Base::GetLocaleDouble(dfldfzhj_qm), theme);
    Cell(plan, slide, 9, 4, CWTJ_Base::GetLocaleDouble(dcqjk_qc), theme);
    Cell(plan, slide, 9, 5, CWTJ_Base::GetLocaleDouble(dcqjk_qm), theme);
    Cell(plan, slide, 10, 4, CWTJ_Base::GetLocaleDouble(dcqyfk_qc), theme);
    Cell(plan, slide, 10, 5, CWTJ_Base::GetLocaleDouble(dcqyfk_qm), theme);
    Cell(plan, slide, 11, 4, CWTJ_Base::GetLocaleDouble(dqtfldfz_qc), theme);
    Cell(plan, slide, 11, 5, CWTJ_Base::GetLocaleDouble(dqtfldfz_qm), theme);
    Cell(plan, slide, 12, 4, CWTJ_Base::GetLocaleDouble(dfzhj_qc), theme);
    Cell(plan, slide, 12, 5, CWTJ_Base::GetLocaleDouble(dfzhj_qm), theme);
    Cell(plan, slide, 13, 4, CWTJ_Base::GetLocaleDouble(dsyzqyhj_qc), theme);
    Cell(plan, slide, 13, 5, CWTJ_Base::GetLocaleDouble(dsyzqyhj_qm), theme);
    Cell(plan, slide, 14, 4, CWTJ_Base::GetLocaleDouble(dsszb_qc), theme);
    Cell(plan, slide, 14, 5, CWTJ_Base::GetLocaleDouble(dsszb_qm), theme);
    Cell(plan, slide, 15, 4, CWTJ_Base::GetLocaleDouble(dzbgj_qc), theme);
    Cell(plan, slide, 15, 5, CWTJ_Base::GetLocaleDouble(dzbgj_qm), theme);
    Cell(plan, slide, 16, 4, CWTJ_Base::GetLocaleDouble(dyygj_qc), theme);
    Cell(plan, slide, 16, 5, CWTJ_Base::GetLocaleDouble(dyygj_qm), theme);
    Cell(plan, slide, 17, 4, CWTJ_Base::GetLocaleDouble(dwfplr_qc), theme);
    Cell(plan, slide, 17, 5, CWTJ_Base::GetLocaleDouble(dwfplr_qm), theme);
}

void HistoricalPresentationSections::Cover(CWBB& cwbb, bool tax, bool maskCompany, PresentationTemplatePlan& plan)
{
    QString strGS = cwbb.zcfzb.strGS;
    if (strGS.isEmpty())
        strGS = "****公司";
    else if (maskCompany)
        strGS = CWTJ_Base::MaskCompanyName(strGS);

    QString strBGQ;   // 报告期
    if (cwbb.lrb.bNB) // 资产负债表中其实也有这个值，是一样的
    {
        if (!cwbb.zcfzb.dateSSQEnd.isNull())
            strBGQ.sprintf("%04d年", cwbb.zcfzb.dateSSQEnd.year());
        else if (!cwbb.zcfzb.dateBSRQ.isNull())
            strBGQ.sprintf("%04d年", cwbb.zcfzb.dateBSRQ.year());
    }
    else
    {
        if (!cwbb.zcfzb.dateSSQEnd.isNull())
        {
            strBGQ.sprintf("%04d年", cwbb.zcfzb.dateSSQEnd.year());
            if (cwbb.zcfzb.dateSSQEnd.month() <= 3)
                strBGQ += "一季度";
            else if (cwbb.zcfzb.dateSSQEnd.month() <= 6)
                strBGQ += "二季度";
            else if (cwbb.zcfzb.dateSSQEnd.month() <= 9)
                strBGQ += "三季度";
            else
                strBGQ += "四季度";
        }
        else if (!cwbb.zcfzb.dateBSRQ.isNull())
            strBGQ.sprintf("%04d年%d月份", cwbb.zcfzb.dateBSRQ.year(), cwbb.zcfzb.dateBSRQ.month());
    }
    strBGQ += tax ? QStringLiteral("税务风险分析报告") : QStringLiteral("财务状况分析报告");
    PresentationTemplateReplacement title;
    title.values["1"].text = strGS;
    title.values["2"].text = strBGQ;
    if (strGS.length() > 14)
    {
        title.values["1"].fontSize = strGS.length() <= 18 ? 4000 : 3200;
        title.values["2"].fontSize = 2000;
    }
    plan.replacements.append(title);
    PresentationTemplateReplacement reporter;
    reporter.required = false; // Some themes contain neither optional label.
    reporter.values[QStringLiteral("汇报人：岁月云")].text = QStringLiteral("汇报人：***");
    reporter.values[QStringLiteral("岁月云")].text = QStringLiteral("***");
    plan.replacements.append(reporter);
}
