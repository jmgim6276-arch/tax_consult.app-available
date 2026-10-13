#include "historicaltaxratechapter.h"
#include "historicaltaxpresentationsections.h"
#include "analysishelpers.h"
#include "swtjzb.h"
#include <cmath>

namespace {
QString CutNumber(double value)
{
    QString text=QString::number(value,'f',2);
    LegacyAnalysisHelpers::CutDoubleStringTailZero(text);
    return text==QStringLiteral("-0")?QStringLiteral("0"):text;
}
}

bool HistoricalTaxRateChapter::BuildText(CWBB& cwbb,ENUM_CWTJ_HY ehy,ENUM_CWBB_QYLX eqylx,
                                    ENUM_CWBB_QYSX eqysx,ENUM_CWBB_DQ edq,
                                    HistoricalTaxRates& rates,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();
    PresentationTemplatePlan local;
    HistoricalTaxRates result;
    const double revenue=cwbb.lrb.bSQIsBNLJ?cwbb.lrb.dyysr_sq:cwbb.lrb.dyysr_bq;
    if(!std::isfinite(revenue)){error=QStringLiteral("税负率收入无效");return false;}
    if(revenue==0)
    {
        for(int page=1;page<=13;++page)local.deletedSlides.append(page);
        plan.deletedSlides+=local.deletedSlides;rates=result;return true;
    }
    if(edq!=edq_sq && edq!=edq_xcz && edq!=edq_qt)
    {error=QStringLiteral("税负率地区无效");return false;}
    bool bHaveZZSSFL=false;
    double dmll=0,dzzssfl=0,dsdssfl=0,dfyl=0;
    if (cwbb.lrb.bHaveCSWHJSS && eqylx==eqylx_ybnsr)
        bHaveZZSSFL = true;

    if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
    {
        dmll = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq) / cwbb.lrb.dyysr_sq;

        if (bHaveZZSSFL)
        {
            double dsl = 0.0;
            switch (edq)
            {
            case edq_sq:
                dsl = 0.07;
                break;
            case edq_xcz:
                dsl = 0.05;
                break;
            case edq_qt:
                dsl = 0.01;
                break;
            default:
                break;
            }
            if (eqysx == eqysx_xwqy)
                dsl *= 0.5;

            dzzssfl = (cwbb.lrb.dcswhjss_sq/dsl) / cwbb.lrb.dyysr_sq;
        }

        dsdssfl = cwbb.lrb.dsdsfy_sq / cwbb.lrb.dyysr_sq;

        dfyl = (cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq) / cwbb.lrb.dyysr_sq;
    }
    else
    {
        dmll = (cwbb.lrb.dyysr_bq-cwbb.lrb.dyycb_bq) / cwbb.lrb.dyysr_bq;

        if (bHaveZZSSFL)
        {
            double dsl = 0.0;
            switch (edq)
            {
            case edq_sq:
                dsl = 0.07;
                break;
            case edq_xcz:
                dsl = 0.05;
                break;
            case edq_qt:
                dsl = 0.01;
                break;
            default:
                break;
            }
            if (eqysx == eqysx_xwqy)
                dsl *= 0.5;

            dzzssfl = (cwbb.lrb.dcswhjss_bq/dsl) / cwbb.lrb.dyysr_bq;
        }

        dsdssfl = cwbb.lrb.dsdsfy_bq / cwbb.lrb.dyysr_bq;

        dfyl = (cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq) / cwbb.lrb.dyysr_bq;
    }

    for(double value:{dmll,dzzssfl,dsdssfl,dfyl})if(!std::isfinite(value))
    {error=QStringLiteral("税负率指标无法计算");return false;}
    PresentationTemplateReplacement replacement;replacement.slide=bHaveZZSSFL?2:1;
    local.deletedSlides.append(bHaveZZSSFL?1:2);
    SWTJ_ZB swtjzb;
    QString strFY, strMS1, strMS2, strZB;
    strFY  = "行业参考范围: " + swtjzb.GetMLL_HLFW(ehy);
    strMS1 = "计算方法：(营业收入-营业成本)÷营业收入";
    QString strBQ;
    if (cwbb.lrb.bSQIsBNLJ)
        strBQ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
    else
        strBQ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName);
    strMS2 = "注意是“" + strBQ + "值”";
    strZB  = CutNumber(dmll*100.0f) + "%";
    if (bHaveZZSSFL)
        { replacement.values[QStringLiteral("1-1")].text = strFY; replacement.values[QStringLiteral("1-2")].text = strMS1 + "，" + strMS2; replacement.values[QStringLiteral("1-4")].text = strZB; }
    else
        { replacement.values[QStringLiteral("1-1")].text = strFY; replacement.values[QStringLiteral("1-2")].text = strMS1; replacement.values[QStringLiteral("1-3")].text = strMS2; replacement.values[QStringLiteral("1-4")].text = strZB; }

    if (bHaveZZSSFL)
    {
        strFY  = "行业参考范围: " + swtjzb.GetZZSSFL_HLFW(ehy);
        strMS1 = "计算方法：应交增值税÷营业收入";
        switch (edq)
        {
        case edq_sq:
            if (eqysx == eqysx_xwqy)
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷7%÷0.5";
            else
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷7%";
            break;
        case edq_xcz:
            if (eqysx == eqysx_xwqy)
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷5%÷0.5";
            else
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷5%";
            break;
        case edq_qt:
            if (eqysx == eqysx_xwqy)
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷1%÷0.5";
            else
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷1%";
            break;
        }
        strZB = CutNumber(dzzssfl*100.0f) + "%";
        { replacement.values[QStringLiteral("2-1")].text = strFY; replacement.values[QStringLiteral("2-2")].text = strMS1 + "，" + strMS2; replacement.values[QStringLiteral("2-4")].text = strZB; }
    }

    strFY  = "行业参考范围: " + swtjzb.GetSDSSFL_HLFW(ehy);
    strMS1 = "计算方法：所得税费用÷营业收入";
    strMS2 = "注意是“" + strBQ + "值”";
    strZB  = CutNumber(dsdssfl*100.0f) + "%";
    if (bHaveZZSSFL)
        { replacement.values[QStringLiteral("3-1")].text = strFY; replacement.values[QStringLiteral("3-2")].text = strMS1 + "，" + strMS2; replacement.values[QStringLiteral("3-4")].text = strZB; }
    else
        { replacement.values[QStringLiteral("3-1")].text = strFY; replacement.values[QStringLiteral("3-2")].text = strMS1; replacement.values[QStringLiteral("3-3")].text = strMS2; replacement.values[QStringLiteral("3-4")].text = strZB; }

    strFY  = "行业参考范围: " + swtjzb.GetFYL_HLFW(ehy);
    strMS1 = "计算方法：期间费用÷营业收入";
    strMS2 = "期间费用为“销管财”3类费用之和";
    strZB  = CutNumber(dfyl*100.0f) + "%";
    if (bHaveZZSSFL)
        { replacement.values[QStringLiteral("4-1")].text = strFY; replacement.values[QStringLiteral("4-2")].text = strMS1 + "，" + strMS2; replacement.values[QStringLiteral("4-4")].text = strZB; }
    else
        { replacement.values[QStringLiteral("4-1")].text = strFY; replacement.values[QStringLiteral("4-2")].text = strMS1; replacement.values[QStringLiteral("4-3")].text = strMS2; replacement.values[QStringLiteral("4-4")].text = strZB; }

    local.replacements.append(replacement);
    replacement = PresentationTemplateReplacement();

    if (bHaveZZSSFL)
    {
        replacement.slide = 4;
        local.deletedSlides.append(3);
    }
    else
    {
        replacement.slide = 3;
        local.deletedSlides.append(4);
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strZB  = CWTJ_Base::GetBFB(dmll, 1.0f);
    strMS1 = swtjzb.GetMLL_FX(cwbb, dmll, efxdj, ehy) + "。";
    { replacement.values[QStringLiteral("1-1")].text = strZB; replacement.values[QStringLiteral("1-2")].text = strMS1; }

    if (bHaveZZSSFL)
    {
        strZB  = CWTJ_Base::GetBFB(dzzssfl, 1.0f);
        strMS1 = swtjzb.GetZZSSFL_FX(cwbb, dzzssfl, efxdj, ehy) + "。";
        { replacement.values[QStringLiteral("2-1")].text = strZB; replacement.values[QStringLiteral("2-2")].text = strMS1; }
    }

    strZB  = CWTJ_Base::GetBFB(dsdssfl, 1.0f);
    strMS1 = swtjzb.GetSDSSFL_FX(cwbb, dsdssfl, efxdj, ehy) + "。";
    { replacement.values[QStringLiteral("3-1")].text = strZB; replacement.values[QStringLiteral("3-2")].text = strMS1; }

    strZB  = CWTJ_Base::GetBFB(dfyl, 1.0f);
    strMS1 = swtjzb.GetFYL_FX(cwbb, dfyl, efxdj, ehy) + "。";
    { replacement.values[QStringLiteral("4-1")].text = strZB; replacement.values[QStringLiteral("4-2")].text = strMS1; }

    local.replacements.append(replacement);

    QString strTemp = swtjzb.GetSFL_ZHFX(cwbb, dmll, dzzssfl, dsdssfl, dfyl, bHaveZZSSFL, efxdj, ehy, eqylx, eqysx);
    if(!HistoricalTaxPresentationSections::RiskConclusion(strTemp,efxdj,5,local,error))return false;

    result.visible=true;result.hasVat=bHaveZZSSFL;
    result.margin=dmll;result.vat=dzzssfl;result.incomeTax=dsdssfl;result.expense=dfyl;
    plan.replacements+=local.replacements;plan.deletedSlides+=local.deletedSlides;
    plan.continuations+=local.continuations;rates=result;
    return true;
}
