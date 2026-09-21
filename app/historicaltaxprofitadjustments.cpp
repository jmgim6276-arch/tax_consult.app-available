#include "historicaltaxprofitadjustments.h"
#include "historicaltaxpresentationsections.h"
#include "swtjzb.h"
#include <cmath>

namespace {
// Adapted from GetLRCS_XM: preserve amount units, loss labels and rule call order.
void Detail(CWBB &cwbb, QString strName, bool bYuan, double dbq, double dsq, vector<QStringList>& vecTContent,
            ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx)
{
    QString strValue1, strValue2;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strValue1 = CWTJ_Base::GetLocaleDouble(bYuan?dsq/10000.0f:dsq) + "万";
        else
            strValue1 = CWTJ_Base::GetLocaleDouble(dsq) + "元";

        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strValue2 = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strValue2 = CWTJ_Base::GetLocaleDouble(dbq) + "元";
    }
    else
    {
        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)&&(qAbs(dbq-dsq)>=100.0f||qFuzzyCompare(dbq, dsq))) || !bYuan)
            strValue1 = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strValue1 = CWTJ_Base::GetLocaleDouble(dbq) + "元";

        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)&&(qAbs(dbq-dsq)>=100.0f||qFuzzyCompare(dbq, dsq))) || !bYuan)
            strValue2 = CWTJ_Base::GetLocaleDouble(bYuan?dsq/10000.0f:dsq) + "万";
        else
            strValue2 = CWTJ_Base::GetLocaleDouble(dsq) + "元";
    }
    if (strValue1.left(1) == "-")
        strValue1 += "（损失）";
    else if (strName=="信用减值损失" || strName=="资产减值损失")
        strValue1 += "（转回/收益）";
    if (strValue2.left(1) == "-")
        strValue2 += "（损失）";
    else if (strName=="信用减值损失" || strName=="资产减值损失")
        strValue2 += "（转回/收益）";

    SWTJ_ZB swtjzb;
    QStringList lstFX, lstYD;
    if (strName == "其他收益")
        swtjzb.GetQTSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "投资收益")
        swtjzb.GetTZSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "净敞口套期收益")
        swtjzb.GetJCKTQSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "公允价值变动收益")
        swtjzb.GetGYJZBDSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "信用减值损失")
        swtjzb.GetXYJZSS_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "资产减值损失")
        swtjzb.GetZCJZSS_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "资产处置收益")
        swtjzb.GetZCCZSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);

    QStringList lstTable;
    lstTable.append(strName);
    lstTable.append(strValue1);
    lstTable.append(strValue2);

    QString strFX, strYD;
    for (int i=0; i<lstFX.count(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", i+1);
        strFX += strIndex + "）" + lstFX.at(i) + "\n";
    }
    if (strFX.endsWith('\n'))
        strFX.chop(1);
    lstTable.append(strFX);

    for (int i=0; i<lstYD.count(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", i+1);
        strYD += strIndex + "）" + lstYD.at(i) + "\n";
    }
    if (strYD.endsWith('\n'))
        strYD.chop(1);
    lstTable.append(strYD);

    vecTContent.push_back(lstTable);
}

}

bool HistoricalTaxProfitAdjustments::BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_CWBB_QYSX enterprise,HistoricalTaxProfitAdjustmentsData& output,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();HistoricalTaxProfitAdjustmentsData data;PresentationTemplatePlan local;
    const auto& l=report.lrb;data.cumulative=l.bSQIsBNLJ;data.periods=QStringList{l.strSQName,l.strBQName};
    const QStringList names={QStringLiteral("其他收益"),QStringLiteral("投资收益"),QStringLiteral("净敞口套期收益"),
        QStringLiteral("公允价值变动收益"),QStringLiteral("信用减值损失"),QStringLiteral("资产减值损失"),QStringLiteral("资产处置收益")};
    const QVector<double> previous={l.dqtsy_sq,l.dtzsy_sq,l.djcktqsy_sq,l.dgyjzbdsy_sq,l.dxyjzss_sq,l.dzcjzss_sq,l.dzcczsy_sq};
    const QVector<double> current={l.dqtsy_bq,l.dtzsy_bq,l.djcktqsy_bq,l.dgyjzbdsy_bq,l.dxyjzss_bq,l.dzcjzss_bq,l.dzcczsy_bq};
    const bool yuan=l.strDW==QStringLiteral("元");const double divisor=yuan?10000:1;double totalPrevious=0,totalCurrent=0;
    data.table<<QStringList{QStringLiteral("科目名称"),l.strSQName,l.strBQName};
    for(int i=0;i<names.size();++i)
    {
        if(!std::isfinite(previous[i])||!std::isfinite(current[i])){error=QStringLiteral("利润收益金额无效");return false;}
        if((data.cumulative?previous[i]:current[i])==0)continue;
        data.names<<names[i];data.comparison<<previous[i];data.current<<current[i];
        data.table<<QStringList{names[i],CWTJ_Base::GetLocaleDouble(previous[i]/divisor),CWTJ_Base::GetLocaleDouble(current[i]/divisor)};
        totalPrevious+=previous[i];totalCurrent+=current[i];
    }
    if(!std::isfinite(totalPrevious)||!std::isfinite(totalCurrent)){error=QStringLiteral("利润收益合计超出范围");return false;}
    if(data.names.isEmpty())
    {for(int page=88;page<=100;++page)local.deletedSlides<<page;plan.deletedSlides+=local.deletedSlides;output=data;return true;}
    data.visible=true;data.table<<QStringList{QStringLiteral("合计"),CWTJ_Base::GetLocaleDouble(totalPrevious/divisor),CWTJ_Base::GetLocaleDouble(totalCurrent/divisor)};
    PresentationTemplateTable overview;overview.slide=88;overview.rows=data.table.mid(1);overview.containPunctuation=true;local.tables<<overview;
    for(int column=1;column<=2;++column){PresentationTemplateCell cell;cell.slide=88;cell.column=column;
        cell.text=data.table[0][column];cell.fallbackColor="FFFFFF";local.cells<<cell;}
    if(data.table.size()>6){PresentationTemplateRowHeight height;height.slide=88;
        height.height=qRound64((data.table.size()>8?.5:data.table.size()>7?.6:.7)*914400);local.rowHeights<<height;}
    vector<QStringList> details;
    for(int i=0;i<data.names.size();++i)Detail(report,data.names[i],yuan,data.current[i],data.comparison[i],details,industry,taxpayer,enterprise);
    for(const auto& row:details)data.details<<row;
    for(int part=0;part<3;++part)
    {
        const int slide=89+part;if(part*3>=data.details.size()){local.deletedSlides<<slide;continue;}
        PresentationTemplateTable table;table.slide=slide;table.rows=data.details.mid(part*3,3);table.containPunctuation=true;local.tables<<table;
        for(int column=1;column<=2;++column){PresentationTemplateCell cell;cell.slide=slide;cell.column=column;
            cell.text=(data.cumulative==(column==1))?l.strSQName:l.strBQName;cell.fallbackColor="FFFFFF";local.cells<<cell;}
    }
    SWTJ_ZB rules;ENUM_SW_FXDJ level=efx_nofx;
    const QString conclusion=rules.GetLRCS_ZHFX(report,level,industry,taxpayer,enterprise);
    if(!HistoricalTaxPresentationSections::RiskConclusion(conclusion,level,92,local,error))return false;
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.cells+=local.cells;plan.rowHeights+=local.rowHeights;
    plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;output=data;return true;
}
