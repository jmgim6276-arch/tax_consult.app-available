#include "historicaltaxownersequitychapter.h"
#include "historicaltaxpresentationsections.h"
#include "swtjzb.h"
#include <cmath>
#include <set>

namespace {
bool Read(CWBB& report,HistoricalTaxOwnersEquityData& data,QString& error)
{
    std::vector<ZCFZB_Item> details;report.zcfzb.Get_xm(details,ezcfz_syzqy);
    std::set<QString> retained;
    // Preserve the original source-order prefix pruning, including net capital.
    for(const auto& item:details)
    {
        for(auto it=retained.begin();it!=retained.end();++it)if(item.strName.indexOf(*it)==0){retained.erase(it);break;}
        retained.insert(item.strName);
    }
    double openingSum=0,endingSum=0;
    for(const auto& item:details)if(retained.count(item.strName))
    {
        if(!std::isfinite(item.dqc)||!std::isfinite(item.dqm)){error=QStringLiteral("所有者权益明细金额无效");return false;}
        openingSum+=item.dqc;endingSum+=item.dqm;
    }
    data.openingTotal=report.zcfzb.GetValue(QStringLiteral("所有者权益(或股东权益)合计"),true);
    data.endingTotal=report.zcfzb.GetValue(QStringLiteral("所有者权益(或股东权益)合计"),false);
    if(data.openingTotal==0)data.openingTotal=openingSum;if(data.endingTotal==0)data.endingTotal=endingSum;
    if(!std::isfinite(data.openingTotal)||!std::isfinite(data.endingTotal)){error=QStringLiteral("所有者权益合计金额无效");return false;}
    data.names=QStringList{QStringLiteral("实收资本"),QStringLiteral("资本公积"),QStringLiteral("未分配利润"),
                          QStringLiteral("盈余公积"),QStringLiteral("其他综合收益"),QStringLiteral("专项储备")};
    for(int i=0;i<data.names.size();++i)
    {
        double values[2];
        for(int period=0;period<2;++period)
        {
            double value=report.zcfzb.GetValue(i==0?QStringLiteral("实收资本(或股本)净额"):data.names[i],period==0);
            if(i==0&&value==0)value=report.zcfzb.GetValue(QStringLiteral("实收资本(或股本)"),period==0);
            if(i==0&&value==0)value=report.zcfzb.GetValue(QStringLiteral("实收资本"),period==0);
            if(!std::isfinite(value)){error=QStringLiteral("所有者权益科目金额无效");return false;}
            values[period]=value;
        }
        data.opening<<values[0];data.ending<<values[1];
    }
    bool unchanged=true;for(int i=0;i<6;++i)unchanged=unchanged&&qFuzzyCompare(data.opening[i],data.ending[i]);
    const bool yuan=report.zcfzb.strDW==QStringLiteral("元");
    if(unchanged&&data.ending[2]<(yuan?100000.0:10.0))return true;
    data.visible=true;data.table<<QStringList{QStringLiteral("科目名称"),report.zcfzb.strQCName,report.zcfzb.strQMName};
    const double divisor=yuan?10000:1;
    for(int i=0;i<6;++i)if(data.opening[i]!=0||data.ending[i]!=0)
        data.table<<QStringList{data.names[i],CWTJ_Base::GetLocaleDouble(data.opening[i]/divisor),CWTJ_Base::GetLocaleDouble(data.ending[i]/divisor)};
    data.table<<QStringList{QStringLiteral("所有者权益合计"),CWTJ_Base::GetLocaleDouble(data.openingTotal/divisor),CWTJ_Base::GetLocaleDouble(data.endingTotal/divisor)};
    return true;
}
}

bool HistoricalTaxOwnersEquityChapter::BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_CWBB_QYSX enterprise,HistoricalTaxOwnersEquityData& output,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();HistoricalTaxOwnersEquityData data;PresentationTemplatePlan local;
    if(!Read(report,data,error))return false;
    if(!data.visible)
    {
        for(int page=45;page<=60;++page)local.deletedSlides<<page;
        plan.deletedSlides+=local.deletedSlides;output=data;return true;
    }
    PresentationTemplateTable table;table.slide=45;table.rows=data.table.mid(1);local.tables<<table;
    for(int column=1;column<=2;++column)
    {
        PresentationTemplateCell cell;cell.slide=45;cell.column=column;cell.text=data.table[0][column];cell.fallbackColor="FFFFFF";local.cells<<cell;
    }
    if(data.table.size()>6)
    {
        PresentationTemplateRowHeight height;height.slide=45;
        height.height=qRound64((data.table.size()>8?.5:data.table.size()>7?.6:.7)*914400);local.rowHeights<<height;
    }
    typedef QStringList (SWTJ_ZB::*Explain)(CWBB&,double,double,QString&,QString&,ENUM_CWTJ_HY,ENUM_CWBB_QYLX);
    const Explain methods[]={&SWTJ_ZB::GetSSZB_FXMS,&SWTJ_ZB::GetZBGJ_FXMS,&SWTJ_ZB::GetWFPLR_FXMS,
        &SWTJ_ZB::GetYYGJ_FXMS,&SWTJ_ZB::GetQTZHSY_FXMS,&SWTJ_ZB::GetZXCB_FXMS};
    SWTJ_ZB rules;PresentationTemplateReplacement explanation;int count=0;
    const bool yuan=report.zcfzb.strDW==QStringLiteral("元");
    QString title,subtitle;
    for(int i=0;i<6;++i)
    {
        if(qFuzzyCompare(data.opening[i],data.ending[i])&&!(i==2&&data.ending[i]>=(yuan?100000.0:10.0)))continue;
        const QStringList paragraphs=(rules.*methods[i])(report,data.opening[i],data.ending[i],title,subtitle,industry,taxpayer);
        QStringList numbered;for(int j=0;j<paragraphs.size();++j)numbered<<QString::number(j+1)+QStringLiteral("）")+paragraphs[j];
        const QString key=QString::number(++count);
        explanation.values[key+"-1"].text=title;explanation.values[key+"-2"].text=subtitle+QStringLiteral("：");
        explanation.values[key+"-3"].text=numbered.join('\n');
    }
    explanation.slide=45+count;
    // All five original five-item layouts have title/body only. The legacy
    // replacement loop silently ignores their absent subtitle placeholders.
    if(count==5)for(int i=1;i<=5;++i)explanation.values.remove(QString::number(i)+"-2");
    for(int page=46;page<=51;++page)if(page!=explanation.slide)local.deletedSlides<<page;
    if(count)local.replacements<<explanation;
    ENUM_SW_FXDJ level=efx_nofx;const QString conclusion=rules.GetSYZ_ZHFX(report,level,industry,taxpayer,enterprise);
    if(!HistoricalTaxPresentationSections::RiskConclusion(conclusion,level,52,local,error))return false;
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.cells+=local.cells;plan.rowHeights+=local.rowHeights;
    plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;output=data;return true;
}
