#include "historicaltaxcounterpartychapter.h"
#include "historicaltaxpresentationsections.h"
#include "swtjzb.h"
#include <cmath>

namespace {
QString Numbered(const QStringList& lines)
{
    QStringList result;
    for(int i=0;i<lines.size();++i)result<<QString::number(i+1)+QStringLiteral("）")+lines[i];
    return result.join('\n');
}
}

bool HistoricalTaxCounterpartyChapter::BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    ENUM_CWBB_QYSX enterprise,HistoricalTaxCounterpartyData& output,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();HistoricalTaxCounterpartyData data;PresentationTemplatePlan local;
    const QStringList names={QStringLiteral("应收账款"),QStringLiteral("应收票据"),QStringLiteral("预付账款"),
        QStringLiteral("其他应收款"),QStringLiteral("应付账款"),QStringLiteral("应付票据"),
        QStringLiteral("预收账款"),QStringLiteral("其他应付款"),QStringLiteral("合同负债")};
    double maximum=0;int maximumCount=0;
    for(const QString& name:names)
    {
        double value=report.zcfzb.GetValue(name,false);
        if(value==0 && name==QStringLiteral("预付账款"))value=report.zcfzb.GetValue(QStringLiteral("预付款项"),false);
        if(value==0 && name==QStringLiteral("预收账款"))value=report.zcfzb.GetValue(QStringLiteral("预收款项"),false);
        if(!std::isfinite(value)){error=QStringLiteral("往来款项金额无效");return false;}
        if(value==0)continue;
        data.names<<name;data.amounts<<value;
        const double magnitude=std::abs(value);
        if(magnitude>maximum){maximum=magnitude;maximumCount=1;data.maximumName=name;}
        else if(magnitude==maximum)++maximumCount;
    }
    const int count=data.names.size();
    if(count==0)
    {
        for(int page=14;page<=31;++page)local.deletedSlides<<page;
        plan.deletedSlides+=local.deletedSlides;output=data;return true;
    }
    if(!(count>=5 && count%2))data.maximumName.clear();
    data.overviewSlide=count<=4?13+count:count<=6?18:count<=8?19:20;
    for(int page=14;page<=20;++page)if(page!=data.overviewSlide)local.deletedSlides<<page;
    const bool yuan=report.zcfzb.strDW==QStringLiteral("元");
    SWTJ_ZB rules;PresentationTemplateReplacement overview;overview.slide=data.overviewSlide;
    for(int i=0;i<count;++i)
    {
        const QString prefix=QString::number(i+1);
        overview.values[prefix+"-1"].text=data.names[i];
        overview.values[prefix+"-2"].text=CWTJ_Base::GetLocaleDouble(data.amounts[i]/(yuan?10000.0:1.0))+QStringLiteral("万元");
        overview.values[prefix+"-3"].text=rules.GetWLZK_SubTitle(data.names[i]);
    }
    if(!data.maximumName.isEmpty())
    {
        const QString prefix=QString::number(count+1);
        overview.values[prefix+"-1"].text=QStringLiteral("关键指标");
        overview.values[prefix+"-2"].text=data.maximumName+(maximumCount>1?QStringLiteral("并列最大"):QStringLiteral("占比突出"));
        overview.values[prefix+"-3"].text=maximumCount>1?QStringLiteral("绝对金额与其他最大科目相同"):QStringLiteral("绝对金额超过其他往来款项");
        if(count>=7 && data.maximumName.size()>4)overview.values[prefix+"-2"].fontSize=2200;
    }
    local.replacements<<overview;
    const int firstCount=count<=5?count:count<=8?4:5;
    PresentationTemplateTable first,second;first.slide=21;second.slide=22;
    for(int i=0;i<count;++i)
    {
        QStringList risks,advice;rules.GetWL_FX(report,data.names[i],data.amounts[i],risks,advice,industry,taxpayer);
        QStringList row{data.names[i],CWTJ_Base::GetLocaleDouble(data.amounts[i]/(yuan?10000.0:1.0)),Numbered(risks),Numbered(advice)};
        (i<firstCount?first:second).rows<<row;
    }
    local.tables<<first;
    if(second.rows.isEmpty())local.deletedSlides<<22;else local.tables<<second;
    ENUM_SW_FXDJ level=efx_nofx;
    const QString conclusion=rules.GetWL_ZHFX(report,level,industry,taxpayer,enterprise);
    if(!HistoricalTaxPresentationSections::RiskConclusion(conclusion,level,23,local,error))return false;
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.deletedSlides+=local.deletedSlides;
    plan.continuations+=local.continuations;output=data;return true;
}
