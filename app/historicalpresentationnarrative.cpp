#include "historicalpresentationnarrative.h"
#include "cwtjms.h"

// Source-derived business text. Only the output boundary changes from Python
// replacement maps to typed template replacements; wording/branches stay intact.
namespace {
PresentationTemplateReplacement Assets(CWBB& cwbb)
{
    PresentationTemplateReplacement text; text.slide = 1;
    double dzchj_qm    = cwbb.zcfzb.GetValue("资产总计", false);
    double dzchj_qc    = cwbb.zcfzb.GetValue("资产总计", true);
    double dldzchj_qc  = cwbb.zcfzb.GetValue("流动资产合计", true);
    double dldzchj_qm  = cwbb.zcfzb.GetValue("流动资产合计", false);
    double dfldzchj_qc = cwbb.zcfzb.GetValue("非流动资产合计", true);
    double dfldzchj_qm = cwbb.zcfzb.GetValue("非流动资产合计", false);
    if (dzchj_qm-dldzchj_qm!=dfldzchj_qm && dfldzchj_qm==0.0f)
        dfldzchj_qm = dzchj_qm - dldzchj_qm;
    if (dzchj_qc-dldzchj_qc!=dfldzchj_qc && dfldzchj_qc==0.0f)
        dfldzchj_qc = dzchj_qc - dldzchj_qc;

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    if (qFuzzyCompare(dzchj_qc, dzchj_qm)) // 总资产未产生变化
    {
        strLine = "总资产相比于";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName); // 注意这里对上期名称的特殊处理
        strLine += cwtjms.GetSame();
        strLine += "，";

        if (qFuzzyCompare(dldzchj_qc, dldzchj_qm) && qFuzzyCompare(dfldzchj_qc, dfldzchj_qm)) // 其中的流动资产、非流动资产也没有任何变化
        {
            strLine += "且其中的流动资产、非流动资产均";
            strLine += cwtjms.GetSame();
            strLine += "。";
        }
        else // 绝对是一个减少，一个增加，然后两个变化的值中和了。
        {
            strLine += "但其中的流动资产，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dldzchj_qc/10000.0f:dldzchj_qc);
            strLine += "万元";
            if (dldzchj_qm < dldzchj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dldzchj_qm/10000.0f:dldzchj_qm);
            strLine += "万元";
            if (dldzchj_qm < dldzchj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dldzchj_qm < dldzchj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qc - dldzchj_qm)/10000.0f:(dldzchj_qc - dldzchj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qm - dldzchj_qc)/10000.0f:(dldzchj_qm - dldzchj_qc));
            strLine += "万元";
            strLine += "；";

            strLine += "非流动资产，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc);
            strLine += "万元";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm);
            strLine += "万元";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qc - dfldzchj_qm)/10000.0f:(dfldzchj_qc - dfldzchj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qm - dfldzchj_qc)/10000.0f:(dfldzchj_qm - dfldzchj_qc));
            strLine += "万元";
            strLine += "。";
        }
    }
    else
    {
        strLine = "总资产从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?dzchj_qc/10000.0f:dzchj_qc);
        strLine += "万元";
        if (dzchj_qm < dzchj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至期末的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?dzchj_qm/10000.0f:dzchj_qm);
        strLine += "万元";
        strLine += "，";
        if (dzchj_qm < dzchj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (dzchj_qm < dzchj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dzchj_qc-dzchj_qm)/10000.0f:(dzchj_qc-dzchj_qm));
        else
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dzchj_qm-dzchj_qc)/10000.0f:(dzchj_qm-dzchj_qc));
        strLine += "万元";
        if (!qFuzzyCompare(dzchj_qc, 0.0f))
        {
            strLine += "（";
            strLine += CWTJ_Base::GetChangeBFB(dzchj_qm, dzchj_qc);
            strLine += "）";
        }
        if (!qFuzzyCompare(dldzchj_qc, dldzchj_qm) && !qFuzzyCompare(dfldzchj_qc, dfldzchj_qm))
            strLine += "，主要由";
        else
            strLine += "，全部由";
        if (dzchj_qm < dzchj_qc) // 整体是下降的，看谁降得多，最起码有一个是下降的，另一个可能是下降或者上升
        {
            if (dldzchj_qc-dldzchj_qm > dfldzchj_qc-dfldzchj_qm)
                strLine += "流动资产" + cwtjms.GetChangeTo();
            else
                strLine += "非流动资产" + cwtjms.GetChangeTo();
        }
        else // 整体是上升的，看谁升得多
        {
            if (dldzchj_qm-dldzchj_qc > dfldzchj_qm-dfldzchj_qc)
                strLine += "流动资产" + cwtjms.GetChangeTo();
            else
                strLine += "非流动资产" + cwtjms.GetChangeTo();
        }

        if (qFuzzyCompare(dldzchj_qc, dldzchj_qm)) // 流动资产未产生变化
        {
            strLine += "（流动资产";
            strLine += cwtjms.GetSame();
            strLine += "，";
        }
        else
        {
            if (dldzchj_qm < dldzchj_qc) // 减少了
            {
                strLine += "（流动资产合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qc-dldzchj_qm)/10000.0f:(dldzchj_qc-dldzchj_qm));
                strLine += "万元";
                strLine += "，";
            }
            else
            {
                strLine += "（流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qm-dldzchj_qc)/10000.0f:(dldzchj_qm-dldzchj_qc));
                strLine += "万元";
                strLine += "，";
            }
        }

        if (qFuzzyCompare(dfldzchj_qc, dfldzchj_qm)) // 流动资产未产生变化
        {
            strLine += "非流动资产";
            strLine += cwtjms.GetSame();
            strLine += "）。";
        }
        else
        {
            if (dfldzchj_qm < dfldzchj_qc) // 减少了
            {
                strLine += "非流动资产合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qc-dfldzchj_qm)/10000.0f:(dfldzchj_qc-dfldzchj_qm));
                strLine += "万元";
                strLine += "）。";
            }
            else
            {
                strLine += "非流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qm-dfldzchj_qc)/10000.0f:(dfldzchj_qm-dfldzchj_qc));
                strLine += "万元";
                strLine += "）。";
            }
        }
    }

    text.values[QStringLiteral("1")].text = strLine;
    return text;
}

PresentationTemplateReplacement Liabilities(CWBB& cwbb)
{
    PresentationTemplateReplacement text; text.slide = 7;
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

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    if (qFuzzyCompare(dfzhj_qc, dfzhj_qm))
    {
        strLine = "总负债相比于";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName);
        strLine += cwtjms.GetSame();
        strLine += "，";

        if (qFuzzyCompare(dldfzhj_qc, dldfzhj_qm) && qFuzzyCompare(dfldfzhj_qc, dfldfzhj_qm)) // 其中的流动资产、非流动资产也没有任何变化
        {
            strLine += "且其中的流动负债、非流动负债均";
            strLine += cwtjms.GetSame();
            strLine += "。";
        }
        else // 绝对是一个减少，一个增加，然后两个变化的值中和了。
        {
            strLine += "但其中的流动负债，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldfzhj_qc/10000.0f):dldfzhj_qc);
            strLine += "万元";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldfzhj_qm/10000.0f):dldfzhj_qm);
            strLine += "万元";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qc - dldfzhj_qm)/10000.0f):(dldfzhj_qc - dldfzhj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qm - dldfzhj_qc)/10000.0f):(dldfzhj_qm - dldfzhj_qc));
            strLine += "万元";
            strLine += "；";

            strLine += "非流动负债，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldfzhj_qc/10000.0f):dfldfzhj_qc);
            strLine += "万元";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldfzhj_qm/10000.0f):dfldfzhj_qm);
            strLine += "万元";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qc - dfldfzhj_qm)/10000.0f):(dfldfzhj_qc - dfldfzhj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qm - dfldfzhj_qc)/10000.0f):(dfldfzhj_qm - dfldfzhj_qc));
            strLine += "万元";
            strLine += "。";
        }
    }
    else
    {
        strLine = "总负债从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qc/10000.0f):dfzhj_qc);
        strLine += "万元";
        if (dfzhj_qm < dfzhj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至本期末的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qm/10000.0f):dfzhj_qm);
        strLine += "万元";
        strLine += "，";
        if (dfzhj_qm < dfzhj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (dfzhj_qm < dfzhj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfzhj_qc-dfzhj_qm)/10000.0f):(dfzhj_qc-dfzhj_qm));
        else
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfzhj_qm-dfzhj_qc)/10000.0f):(dfzhj_qm-dfzhj_qc));
        strLine += "万元";
        if (!qFuzzyCompare(dfzhj_qc, 0.0f))
        {
            strLine += "（";
            strLine += CWTJ_Base::GetChangeBFB(dfzhj_qm, dfzhj_qc);
            strLine += "）";
        }
        if (!qFuzzyCompare(dldfzhj_qc, dldfzhj_qm) && !qFuzzyCompare(dfldfzhj_qc, dfldfzhj_qm))
            strLine += "，主要由";
        else
            strLine += "，全部由";
        if (dfzhj_qm < dfzhj_qc) // 整体是下降的，看谁降得多
        {
            if (dldfzhj_qc-dldfzhj_qm > dfldfzhj_qc-dfldfzhj_qm)
                strLine += "流动负债" + cwtjms.GetChangeTo();
            else
                strLine += "非流动负债" + cwtjms.GetChangeTo();
        }
        else // 整体是上升的，看谁升得多
        {
            if (dldfzhj_qm-dldfzhj_qc > dfldfzhj_qm-dfldfzhj_qc)
                strLine += "流动负债" + cwtjms.GetChangeTo();
            else
                strLine += "非流动负债" + cwtjms.GetChangeTo();
        }

        if (qFuzzyCompare(dldfzhj_qc, dldfzhj_qm)) // 流动负债未产生变化
        {
            strLine += "（流动负债";
            strLine += cwtjms.GetSame();
            strLine += "，";
        }
        else
        {
            if (dldfzhj_qm < dldfzhj_qc) // 减少了
            {
                strLine += "（流动负债合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qc-dldfzhj_qm)/10000.0f):(dldfzhj_qc-dldfzhj_qm));
                strLine += "万元";
                strLine += "，";
            }
            else
            {
                strLine += "（流动负债合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qm-dldfzhj_qc)/10000.0f):(dldfzhj_qm-dldfzhj_qc));
                strLine += "万元";
                strLine += "，";
            }
        }

        if (qFuzzyCompare(dfldfzhj_qc, dfldfzhj_qm)) // 流动负债未产生变化
        {
            strLine += "非流动负债";
            strLine += cwtjms.GetSame();
            strLine += "）。";
        }
        else
        {
            if (dfldfzhj_qm < dfldfzhj_qc) // 减少了
            {
                strLine += "非流动负债合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qc-dfldfzhj_qm)/10000.0f):(dfldfzhj_qc-dfldfzhj_qm));
                strLine += "万元";
                strLine += "）。";
            }
            else
            {
                strLine += "非流动负债合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qm-dfldfzhj_qc)/10000.0f):(dfldfzhj_qm-dfldfzhj_qc));
                strLine += "万元";
                strLine += "）。";
            }
        }
    }

    text.values[QStringLiteral("1")].text = strLine;
    return text;
}

PresentationTemplateReplacement Profit(CWBB& cwbb)
{
    PresentationTemplateReplacement text; text.slide = 18;
    bool bYuan = (cwbb.lrb.strDW=="元");
    CWTJ_MS cwtjms;
    QString strLine;
    if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
    {
        strLine = "营业收入为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元";
        if (cwbb.lrb.dyysr_sq != 0.0f)
        {
            strLine += "；同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq)) + "万元";
        }
        text.values[QStringLiteral("1")].text = strLine;

        strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业成本为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元";
        if (cwbb.lrb.dyycb_sq != 0.0f)
        {
            strLine += "；同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq)) + "万元";
        }
        text.values[QStringLiteral("2")].text = strLine;

        strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业利润为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元";
        if (cwbb.lrb.dyylr_sq != 0.0f)
        {
            strLine += "；" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq)) + "万元";
        }
        text.values[QStringLiteral("3")].text = strLine;

        if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq) && qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq))
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额与净利润，和营业利润一致";
        else if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq)) // 利润总额和营业利润一致，净利润
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额与营业利润一致；净利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元";
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq)) // 利润总额与营业利润一致，净利润不一致
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元"
                    + "；净利润与营业利润一致";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元";
            }
        }
        else
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元"
                    + "；净利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元";
            }
        }
        text.values[QStringLiteral("4")].text = strLine;
    }
    else // 同期对比的情况
    {
        if (qFuzzyCompare(cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq)) // 营业收入不变
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元；";
        }
        else
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元，相比于"
                    + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq)) + "万元，";
            if (cwbb.lrb.dyysr_bq > cwbb.lrb.dyysr_sq) // 本期是上涨的
            {
                strLine += cwtjms.GetIncrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)) + "万元";
            }
            else // 本期是下降的
            {
                strLine += cwtjms.GetDecrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq)) + "万元";
            }
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                strLine += "，同比" + ((cwbb.lrb.dyysr_bq>cwbb.lrb.dyysr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                        + ((cwbb.lrb.dyysr_bq>cwbb.lrb.dyysr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq, qAbs(cwbb.lrb.dyysr_sq)));

            }
        }
        text.values[QStringLiteral("1")].text = strLine;

        if (qFuzzyCompare(cwbb.lrb.dyycb_bq, cwbb.lrb.dyycb_sq)) // 营业成本不变
        {
            strLine = "营业成本与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元；";
        }
        else
        {
            strLine = "营业成本为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元，相比于"
                    + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq)) + "万元，";
            if (cwbb.lrb.dyycb_bq > cwbb.lrb.dyycb_sq) // 本期是上涨的
            {
                strLine += cwtjms.GetIncrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq)) + "万元";
            }
            else // 本期是下降的
            {
                strLine += cwtjms.GetDecrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq)) + "万元";
            }
            if (cwbb.lrb.dyycb_sq != 0.0f)
            {
                strLine += "，同比" + ((cwbb.lrb.dyycb_bq>cwbb.lrb.dyycb_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                        + ((cwbb.lrb.dyycb_bq>cwbb.lrb.dyycb_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq, qAbs(cwbb.lrb.dyycb_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq, qAbs(cwbb.lrb.dyycb_sq)));

            }
        }
        text.values[QStringLiteral("2")].text = strLine;

        if (qFuzzyCompare(cwbb.lrb.dyylr_bq, cwbb.lrb.dyylr_sq)) // 营业利润不变
        {
            strLine = "营业利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元；";
        }
        else
        {
            strLine = "营业利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元，相比于"
                    + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq)) + "万元，";
            if (cwbb.lrb.dyylr_bq > cwbb.lrb.dyylr_sq) // 本期是上涨的
            {
                strLine += cwtjms.GetIncrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq)) + "万元";
            }
            else // 本期是下降的
            {
                strLine += cwtjms.GetDecrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq)) + "万元";
            }
            if (cwbb.lrb.dyylr_sq != 0.0f)
            {
                strLine += "，同比" + ((cwbb.lrb.dyylr_bq>cwbb.lrb.dyylr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                        + ((cwbb.lrb.dyylr_bq>cwbb.lrb.dyylr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq, qAbs(cwbb.lrb.dyylr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq, qAbs(cwbb.lrb.dyylr_sq)));

            }
        }
        text.values[QStringLiteral("3")].text = strLine;

        if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq) && qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq))
        {
            strLine = "利润总额、净利润与营业利润一致";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "，其中净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "也" +
                            cwtjms.GetSame();
            }
            else
            {
                strLine += "，其中净利润相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq)) // 利润总额与营业利润保持一致，但是净利润不一致
        {
            strLine = "利润总额与营业利润保持一致；";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                            cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            }
            else
            {
                strLine += "净利润" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq)) // 净利润一致，但利润总额不一致
        {
            strLine = "利润总额" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元；";
            strLine += "净利润" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "与营业利润保持一致，";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "并且净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "也" +
                            cwtjms.GetSame();
            }
            else
            {
                strLine += "相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        else
        {
            strLine = "利润总额" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元；";
            strLine += "净利润为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元，";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                            cwtjms.GetSame();
            }
            else
            {
                strLine += "相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        text.values[QStringLiteral("4")].text = strLine;
    }

    return text;
}

}

void HistoricalPresentationNarrative::FinancialOverviews(CWBB& report, PresentationTemplatePlan& plan)
{
    plan.replacements.append(Assets(report));
    plan.replacements.append(Liabilities(report));
    plan.replacements.append(Profit(report));
}
