#include "historicaltaxassetschapter.h"
#include "assetdetailpagination.h"
#include "historicaltaxpresentationsections.h"
#include "swtjzb.h"
#include <cmath>

bool HistoricalTaxAssetsChapter::BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,ENUM_CWBB_QYSX enterprise,
    HistoricalTaxAssetsData& output,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();HistoricalTaxAssetsData data;PresentationTemplatePlan local;
    const QStringList names={QStringLiteral("存货"),QStringLiteral("固定资产"),QStringLiteral("无形资产"),QStringLiteral("递延所得税资产"),
        QStringLiteral("长期股权投资"),QStringLiteral("交易性金融资产"),QStringLiteral("以公允价值计量且其变动计入当期损益的金融资产"),
        QStringLiteral("债权投资"),QStringLiteral("其他债权投资"),QStringLiteral("其他权益工具投资"),QStringLiteral("衍生金融资产"),
        QStringLiteral("应收股利"),QStringLiteral("应收利息"),QStringLiteral("其他非流动金融资产"),QStringLiteral("可供出售金融资产")};
    const double divisor=report.zcfzb.strDW==QStringLiteral("元")?10000:1;
    for(const QString& name:names)
    {
        double amounts[2];
        for(int period=0;period<2;++period)
        {
            double value=report.zcfzb.GetValue(name,period==0);
            if(name==QStringLiteral("固定资产"))for(const QString& alias:QStringList{QStringLiteral("固定资产账面价值"),QStringLiteral("固定资产合计"),QStringLiteral("固定资产净额")})
                if(value==0)value=report.zcfzb.GetValue(alias,period==0);
            if(!std::isfinite(value)){error=QStringLiteral("资产科目金额无效");return false;}amounts[period]=value;
        }
        if(amounts[0]==0&&amounts[1]==0)continue;
        data.names<<name;data.opening<<amounts[0];data.ending<<amounts[1];
    }
    if(data.names.isEmpty()){for(int page=61;page<=74;++page)local.deletedSlides<<page;plan.deletedSlides+=local.deletedSlides;output=data;return true;}
    data.visible=true;
    data.periods<<CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQCName)<<CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQMName);
    data.table<<QStringList{QStringLiteral("资产项目"),CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQCName)+QStringLiteral("余额(万元)"),
        CWTJ_Base::GetZCFZB_SQName(report.zcfzb.strQMName)+QStringLiteral("余额(万元)"),QStringLiteral("变动金额(万元)"),QStringLiteral("变动幅度")};
    SWTJ_ZB rules;
    for(int i=0;i<data.names.size();++i)
    {
        const double a=data.opening[i],b=data.ending[i];const QString opening=CWTJ_Base::GetLocaleDouble(a/divisor),ending=CWTJ_Base::GetLocaleDouble(b/divisor);
        QString change=CWTJ_Base::GetLocaleDouble((b-a)/divisor);if(b>a)change="+"+change;
        data.table<<QStringList{data.names[i],opening,ending,change,a!=0?CWTJ_Base::GetChangeBFB(b,a):QStringLiteral("--")};
        const QStringList paragraphs=rules.GetZC_FXMS(report,data.names[i],a,b,industry,taxpayer,enterprise);
        QStringList numbered;for(int j=0;j<paragraphs.size();++j)numbered<<QString::number(j+1)+QStringLiteral("）")+paragraphs[j];
        data.details<<QStringList{data.names[i],opening,ending,a!=0?CWTJ_Base::GetChangeBFB(b,a):(b>0?QStringLiteral("+100%"):QStringLiteral("-100%")),numbered.join('\n')};
    }
    // The narrow original amount column fits eight characters at 12 pt.
    // Keep longer numeric tokens intact on full-width pages, without shrinking.
    for(const auto& row:data.table.mid(1))for(int column=1;column<row.size();++column)if(row[column].size()>8)data.wideOverview=true;
    auto edit=[](uint id,bool remove,qint64 x=-1,qint64 width=-1,bool required=true){PresentationTemplateShapeEdit value;value.slide=61;value.shapeId=id;value.remove=remove;value.x=x;value.width=width;value.required=required;return value;};
    if(data.wideOverview)
    {
        for(uint id:{9u,3u,5u})local.shapeEdits<<edit(id,true);
        local.shapeEdits<<edit(4,true,-1,-1,false)<<edit(8,false,-1,11477625);
    }
    else {PresentationTemplateTable overview;overview.slide=61;overview.rows=data.table.mid(1,5);overview.replaceRows=true;local.tables<<overview;}
    QVector<PresentationTemplateCell> headers;
    for(int column=1;column<=2;++column){PresentationTemplateCell cell;cell.slide=61;cell.column=column;cell.fallbackColor="FFFFFF";
        cell.text=data.table[0][column];cell.text.chop(4);headers<<cell;}
    if(!data.wideOverview)local.cells+=headers;
    for(int offset=data.wideOverview?1:6;offset<data.table.size();offset+=5)
    {
        PresentationTemplatePlan::Continuation continuation;continuation.sourceSlide=continuation.afterSlide=61;
        continuation.copyEditedSource=!data.wideOverview;PresentationTemplateTable table;table.rows=data.table.mid(offset,5);table.replaceRows=true;
        if(data.wideOverview)
        {
            table.columnWidths={2540000,2286000,2286000,2286000,1722120};continuation.cells=headers;
            continuation.shapeEdits<<edit(8,true)<<edit(6,true)<<edit(9,false,361950,11477625)
                <<edit(4,false,546100,11118215,false)<<edit(3,false,546100)<<edit(5,false,500380);
        }
        continuation.tables<<table;local.continuations<<continuation;
    }
    QVector<QVector<QStringList>> pages;
    if(!AssetDetailPagination::Build(data.details,pages,error))return false;
    for(int index=0;index<pages.size();++index)
    {
        PresentationTemplateTable table;table.slide=qMin(64,62+index);table.rows=pages[index];
        table.replaceRows=true;table.containPunctuation=true;
        if(index<3)local.tables<<table;
        else{PresentationTemplatePlan::Continuation continuation;continuation.sourceSlide=continuation.afterSlide=64;
            continuation.tables<<table;local.continuations<<continuation;}
    }
    for(int index=pages.size();index<3;++index)local.deletedSlides<<62+index;
    ENUM_SW_FXDJ level=efx_nofx;const QString conclusion=rules.GetZC_ZHFX(report,level,industry,taxpayer,enterprise);
    if(!HistoricalTaxPresentationSections::RiskConclusion(conclusion,level,65,local,error))return false;
    plan.tables+=local.tables;plan.cells+=local.cells;plan.rowHeights+=local.rowHeights;plan.replacements+=local.replacements;
    plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;plan.shapeEdits+=local.shapeEdits;output=data;return true;
}
