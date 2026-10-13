#include "historicaltaxincomecostchapter.h"
#include "historicaltaxpresentationsections.h"
#include "swtjzb.h"
#include <cmath>

namespace {
bool Read(CWBB& report,ENUM_CWTJ_HY industry,HistoricalTaxIncomeCostData& data,QString& error)
{
    const auto& l=report.lrb;
    const QVector<double> amounts={l.dyysr_sq,l.dyysr_bq,l.dyycb_sq,l.dyycb_bq,l.dsdsfy_sq,l.dsdsfy_bq,
        l.dxsfy_sq,l.dxsfy_bq,l.dglfy_sq,l.dglfy_bq,l.dcwfy_sq,l.dcwfy_bq,l.dyffy_sq,l.dyffy_bq,
        l.dywzdf_sq,l.dywzdf_bq,l.dsjjfj_sq,l.dsjjfj_bq,l.dyywzc_sq,l.dyywzc_bq,l.dlxsr_sq,l.dlxsr_bq,
        l.djlr_sq,l.djlr_bq,l.dyylr_sq,l.dyylr_bq};
    for(double value:amounts)if(!std::isfinite(value)){error=QStringLiteral("收入成本费用金额无效");return false;}
    SWTJ_ZB rules;if(!rules.GetSRCB_FXZB(report,data.findings,industry)||data.findings.size()!=2)return true;
    data.cumulative=l.bSQIsBNLJ;const double divisor=l.strDW==QStringLiteral("元")?10000:1;
    const double revenue=data.cumulative?l.dyysr_sq:l.dyysr_bq;
    QStringList header{QStringLiteral("项目"),CWTJ_Base::GetZCFZB_SQName(l.strSQName)+QStringLiteral("金额（万元）")};
    if(!data.cumulative)header<<CWTJ_Base::GetZCFZB_SQName(l.strBQName)+QStringLiteral("金额（万元）")<<QStringLiteral("变动率");
    data.incomeTable<<header;data.expenseTable<<(header+QStringList{QStringLiteral("占收入比")});
    auto row=[&](const QString& name,double comparison,double current)
    {
        QStringList result{name,CWTJ_Base::GetLocaleDouble(comparison/divisor)};
        if(!data.cumulative)result<<CWTJ_Base::GetLocaleDouble(current/divisor)<<(comparison!=0?CWTJ_Base::GetChangeBFB(current,comparison):QStringLiteral("--"));
        return result;
    };
    auto income=[&](const QString& name,double comparison,double current)
    {data.incomeTable<<row(name,comparison,current);data.incomeNames<<name;data.incomeComparison<<comparison;data.incomeCurrent<<current;};
    income(QStringLiteral("营业收入"),l.dyysr_sq,l.dyysr_bq);income(QStringLiteral("营业成本"),l.dyycb_sq,l.dyycb_bq);
    QStringList ratio{QStringLiteral("收入成本率"),l.dyysr_sq!=0?CWTJ_Base::GetBFB(l.dyycb_sq/l.dyysr_sq,1):QStringLiteral("--")};
    if(!data.cumulative)
    {
        ratio<<(l.dyysr_bq!=0?CWTJ_Base::GetBFB(l.dyycb_bq/l.dyysr_bq,1):QStringLiteral("--"));QString change=QStringLiteral("--");
        if(l.dyysr_sq!=0&&l.dyysr_bq!=0){const double current=l.dyycb_bq/l.dyysr_bq,previous=l.dyycb_sq/l.dyysr_sq;
            change=CWTJ_Base::GetBFB(current-previous,1);if(current>previous)change="+"+change;}
        ratio<<change;
    }
    data.incomeTable<<ratio;
    const auto first=data.findings[0],second=data.findings[1];
    if(first==esrcb_swfx_jlrxj)income(QStringLiteral("净利润"),l.djlr_sq,l.djlr_bq);
    else if(first==esrcb_swfx_ysxjbutyylrzj||first==esrcb_swfx_yszjbutyylrxj)income(QStringLiteral("营业利润"),l.dyylr_sq,l.dyylr_bq);
    else if(first==esrcb_swfx_sdsfyfs)income(QStringLiteral("所得税费用"),l.dsdsfy_sq,l.dsdsfy_bq);
    auto expense=[&](const QString& name,double comparison,double current)
    {
        const double value=data.cumulative?comparison:current;if(value==0)return;
        QStringList values=row(name,comparison,current);values<<(revenue!=0?CWTJ_Base::GetBFB(value,revenue):QStringLiteral("收入为0"));
        data.expenseTable<<values;data.expenseNames<<name;data.expenseComparison<<comparison;data.expenseCurrent<<current;
    };
    expense(QStringLiteral("销售费用"),l.dxsfy_sq,l.dxsfy_bq);expense(QStringLiteral("管理费用"),l.dglfy_sq,l.dglfy_bq);
    expense(QStringLiteral("财务费用"),l.dcwfy_sq,l.dcwfy_bq);expense(QStringLiteral("研发费用"),l.dyffy_sq,l.dyffy_bq);
    if(second==esrcb_swfx_glfycyysr_ywzdfnot0||second==esrcb_swfx_xsandglfycyysr_ywzdfnot0||second==esrcb_swfx_ywzdfgg)
        expense(QStringLiteral("业务招待费"),l.dywzdf_sq,l.dywzdf_bq);
    if(second==esrcb_swfx_sjjfjnot0)expense(QStringLiteral("税金及附加"),l.dsjjfj_sq,l.dsjjfj_bq);
    if(second==esrcb_swfx_yywzcnot0)expense(QStringLiteral("营业外支出"),l.dyywzc_sq,l.dyywzc_bq);
    if(second==esrcb_swfx_lxsrnot0)expense(QStringLiteral("利息收入"),l.dlxsr_sq,l.dlxsr_bq);
    if(data.expenseTable.size()==1)
    {
        QStringList emptyRow{QStringLiteral("无可展示明细")};
        while(emptyRow.size()<data.expenseTable[0].size())emptyRow<<QStringLiteral("--");
        data.expenseTable<<emptyRow;
    }
    data.incomeSlide=data.cumulative?33:32;data.expenseSlide=data.cumulative?35:34;data.visible=true;return true;
}
void Table(const QVector<QStringList>& rows,int slide,bool expense,PresentationTemplatePlan& plan)
{
    PresentationTemplateTable table;table.slide=slide;table.rows=rows.mid(1);plan.tables<<table;
    const int columns=expense?(rows[0].size()==5?2:1):(rows[0].size()==4?2:1);
    for(int column=1;column<=columns;++column)
    {
        PresentationTemplateCell cell;cell.slide=slide;cell.column=column;cell.fallbackColor="FFFFFF";cell.text=rows[0][column];
        if(expense){if(cell.text.endsWith(QStringLiteral("（万元）")))cell.text.chop(4);}
        else{cell.text.replace(QStringLiteral("（"),"(");cell.text.replace(QStringLiteral("）"),")");}
        plan.cells<<cell;
    }
    if(rows.size()>5){PresentationTemplateRowHeight height;height.slide=slide;
        height.height=qRound64((rows.size()>8?.35:rows.size()>7?.4:rows.size()>6?.5:.6)*914400);plan.rowHeights<<height;}
}
}

bool HistoricalTaxIncomeCostChapter::BuildText(CWBB& report,ENUM_CWTJ_HY industry,ENUM_CWBB_QYLX taxpayer,
    HistoricalTaxIncomeCostData& output,PresentationTemplatePlan& plan,QString& error)
{
    error.clear();HistoricalTaxIncomeCostData data;PresentationTemplatePlan local;if(!Read(report,industry,data,error))return false;
    if(!data.visible){for(int page=32;page<=44;++page)local.deletedSlides<<page;plan.deletedSlides+=local.deletedSlides;output=data;return true;}
    SWTJ_ZB rules;
    for(int part=0;part<2;++part)
    {
        const int page=part?data.expenseSlide:data.incomeSlide;Table(part?data.expenseTable:data.incomeTable,page,part!=0,local);
        local.deletedSlides<<(part?(page==34?35:34):(page==32?33:32));
        const auto finding=data.findings[part];const QStringList paragraphs=rules.GetSRCB_FXMS(report,finding,taxpayer);
        QStringList numbered;for(int i=0;i<paragraphs.size();++i)numbered<<QString::number(i+1)+QStringLiteral("）")+paragraphs[i];
        // Match the legacy concatenation's random-call order on the supported MinGW build.
        PresentationTemplateReplacement text;text.slide=page;
        text.values["2"].text=rules.GetSRCB_SubTitle(report,finding,industry);
        text.values["1"].text=rules.GetSRCB_Title(finding);text.values["3"].text=numbered.join('\n');local.replacements<<text;
    }
    ENUM_SW_FXDJ level=efx_nofx;const QString conclusion=rules.GetSRCB_ZJ(report,level,industry,taxpayer);
    if(!HistoricalTaxPresentationSections::RiskConclusion(conclusion,level,36,local,error))return false;
    plan.replacements+=local.replacements;plan.tables+=local.tables;plan.cells+=local.cells;plan.rowHeights+=local.rowHeights;
    plan.deletedSlides+=local.deletedSlides;plan.continuations+=local.continuations;output=data;return true;
}
