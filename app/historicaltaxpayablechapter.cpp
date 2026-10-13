#include "historicaltaxpayablechapter.h"
#include "historicaltaxpresentationsections.h"
#include "swtjzb.h"
#include <cmath>

namespace {
void Card(CWBB& cwbb,int nIndex,bool bYuan,double dValue,double dbq,double dsq,
          const QString& strName,PresentationTemplateReplacement& replacement)
{
    QString strValue;
    if ((bYuan&&(qAbs(dValue)>=100.0f||dValue==0.0f)) || !bYuan)
        strValue = CWTJ_Base::GetLocaleDouble(bYuan?dValue/10000.0f:dValue) + "万";
    else
        strValue = CWTJ_Base::GetLocaleDouble(dValue) + "元";

    QString strBD, strBJ;
    if (!cwbb.lrb.bSQIsBNLJ) // 有上期本期对比情况
    {
        if (dsq != 0.0f)
        {
            if (dbq > dsq)
            {
                strBD = "↑" + CWTJ_Base::GetBFB(dbq-dsq, qAbs(dsq));
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "上升";
            }
            else if (dbq < dsq)
            {
                strBD = "↓" + CWTJ_Base::GetBFB(dsq-dbq, qAbs(dsq));
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "下降";
            }
            else
            {
                strBD = "···0%";
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "持平";
            }
        }
        else
        {
            if (dbq > dsq)
            {
                strBD = "↑" + strValue;
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "增长";
            }
            else if (dbq < dsq)
            {
                strBD = "↓" + QString(strValue).remove("-");
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "减少";
            }
            else
            {
                strBD = "···0";
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "持平";
            }
        }
    }
    else // 没有上期本期对比，是本月、本年累计的情况
    {
        if ((bYuan&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strBD = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strBD = CWTJ_Base::GetLocaleDouble(dbq) + "元";
        strBJ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "金额";
    }

    QString strIndex;
    strIndex.sprintf("%d", nIndex);
    replacement.values[strIndex+"-1"].text=strName;
    replacement.values[strIndex+"-2"].text="￥"+strValue;
    replacement.values[strIndex+"-3"].text=strBD;
    replacement.values[strIndex+"-4"].text=strBJ;
}
}

bool HistoricalTaxPayableChapter::BuildText(CWBB& cwbb,ENUM_CWTJ_HY ehy,
    ENUM_CWBB_QYLX eqylx,ENUM_CWBB_QYSX eqysx,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();PresentationTemplatePlan local;
    double dyjsf_qm = cwbb.zcfzb.GetValue("应交税费", false);
    if (dyjsf_qm == 0.0f)
        dyjsf_qm = cwbb.zcfzb.GetValue("应交税金", false);
    double dyjsf_qc = cwbb.zcfzb.GetValue("应交税费", true);
    if (dyjsf_qc == 0.0f)
        dyjsf_qc = cwbb.zcfzb.GetValue("应交税金", true);
    double dyysr  = 0.0f;
    double dsjjfj = 0.0f;
    double dsdsfy = 0.0f;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        dyysr  = cwbb.lrb.dyysr_sq;
        dsjjfj = cwbb.lrb.dsjjfj_sq;
        dsdsfy = cwbb.lrb.dsdsfy_sq;
    }
    else
    {
        dyysr  = cwbb.lrb.dyysr_bq;
        dsjjfj = cwbb.lrb.dsjjfj_bq;
        dsdsfy = cwbb.lrb.dsdsfy_bq;
    }
    bool bYuan = (cwbb.zcfzb.strDW=="元");

    for(double value:{dyjsf_qc,dyjsf_qm,cwbb.lrb.dyysr_bq,cwbb.lrb.dyysr_sq,
                      cwbb.lrb.dsjjfj_bq,cwbb.lrb.dsjjfj_sq,cwbb.lrb.dsdsfy_bq,cwbb.lrb.dsdsfy_sq})
        if(!std::isfinite(value)){error=QStringLiteral("应交税费金额无效");return false;}
    if (dyjsf_qc==0.0f && dyjsf_qm==0.0f)
    {
        local.deletedSlides.append(75);
        local.deletedSlides.append(76);
        local.deletedSlides.append(77);
        local.deletedSlides.append(78);
        local.deletedSlides.append(79);
        local.deletedSlides.append(80);
        local.deletedSlides.append(81);
        local.deletedSlides.append(82);
        local.deletedSlides.append(83);
        local.deletedSlides.append(84);
        local.deletedSlides.append(85);
        local.deletedSlides.append(86);
        local.deletedSlides.append(87);
        plan.deletedSlides+=local.deletedSlides; return true;
    }

    PresentationTemplateReplacement replacement;replacement.slide=75;
    QString strTemp, strValue;
    if ((bYuan&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        strValue = CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) + "万";
    else
        strValue = CWTJ_Base::GetLocaleDouble(dyjsf_qm) + "元";
    QString strBD, strBJ;
    if (dyjsf_qc != 0.0f)
    {
        if (dyjsf_qm > dyjsf_qc)
        {
            strBD = "↑" + CWTJ_Base::GetBFB(dyjsf_qm-dyjsf_qc, qAbs(dyjsf_qc));
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "上升";
        }
        else if (dyjsf_qm < dyjsf_qc)
        {
            strBD = "↓" + CWTJ_Base::GetBFB(dyjsf_qc-dyjsf_qm, qAbs(dyjsf_qc));
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "下降";
        }
        else
        {
            strBD = "···0%";
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "持平";
        }
    }
    else // 期初为0，那么期末是不可能为0的
    {
        if (dyjsf_qm > dyjsf_qc)
        {
            strBD = "↑" + strValue;
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "增长";
        }
        else if (dyjsf_qm < dyjsf_qc)
        {
            strBD = "↓" + QString(strValue).remove("-");
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "减少";
        }
    }
    replacement.values["1-1"].text="期末应交税费";
    replacement.values["1-2"].text="￥"+strValue;
    replacement.values["1-3"].text=strBD;
    replacement.values["1-4"].text=strBJ;

    if (cwbb.lrb.bSQIsBNLJ)
        strTemp = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
    else
        strTemp = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName);
    Card(cwbb, 2, bYuan, dyysr, cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq, strTemp+"营业收入", replacement);
    Card(cwbb, 3, bYuan, dsjjfj, cwbb.lrb.dsjjfj_bq, cwbb.lrb.dsjjfj_sq, "税金及附加", replacement);
    Card(cwbb, 4, bYuan, dsdsfy, cwbb.lrb.dsdsfy_bq, cwbb.lrb.dsdsfy_sq, "所得税费用", replacement);

    local.replacements.append(replacement);
    replacement=PresentationTemplateReplacement();
    SWTJ_ZB swtjzb;
    QStringList lstTitle, lstSubTitle;
    vector<QStringList> vecMS;
    if (swtjzb.GetYJSF_FXMS(cwbb, lstTitle, lstSubTitle, vecMS, ehy, eqylx, eqysx))
    {
        switch (lstTitle.count())
        {
        case 1:
            replacement.slide = 76;
            local.deletedSlides.append(77);
            local.deletedSlides.append(78);
            break;
        case 2:
            replacement.slide = 77;
            local.deletedSlides.append(76);
            local.deletedSlides.append(78);
            break;
        case 3:
            replacement.slide = 78;
            local.deletedSlides.append(76);
            local.deletedSlides.append(77);
            break;
        default:
            local.deletedSlides.append(76);
            local.deletedSlides.append(77);
            local.deletedSlides.append(78);
            break;
        }

        if(lstTitle.size()>3 || lstTitle.size()!=lstSubTitle.size() || lstTitle.size()!=int(vecMS.size()))
        {error=QStringLiteral("应交税费说明结构无效");return false;}
        for (int i=0; i<lstTitle.count(); ++i)
        {
            QString strIndex;
            strIndex.sprintf("%d", i+1);
            QString strMS;
            for (int j=0; j<vecMS.at(i).size(); ++j)
            {
                QString strMSIndex;
                strMSIndex.sprintf("%d", j+1);
                strMS += strMSIndex + "）" + vecMS.at(i).at(j) + "\n\n";
            }
            if (strMS.right(2) == "\n\n")
                strMS = strMS.left(strMS.length()-2);
            replacement.values[strIndex+"-1"].text=lstTitle.at(i);
            replacement.values[strIndex+"-2"].text=lstSubTitle.at(i);
            replacement.values[strIndex+"-3"].text=strMS;
        }
    }
    else
    {
        local.deletedSlides.append(76);
        local.deletedSlides.append(77);
        local.deletedSlides.append(78);
    }

    if(!replacement.values.isEmpty())local.replacements.append(replacement);
    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetYJSF_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    if(!HistoricalTaxPresentationSections::RiskConclusion(strTemp,efxdj,79,local,error))return false;
    plan.replacements+=local.replacements;plan.deletedSlides+=local.deletedSlides;
    plan.continuations+=local.continuations;

    return true;
}
