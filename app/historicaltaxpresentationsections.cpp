#include "historicaltaxpresentationsections.h"
#include <cmath>
#include <locale>
#include <sstream>

namespace {
QString Trim(double value)
{
    QString text=QString::number(value,'f',2);
    while(text.endsWith('0')) text.chop(1);
    if(text.endsWith('.')) text.chop(1);
    return text==QStringLiteral("-0")?QStringLiteral("0"):text;
}
qint64 Inches(const QString& value)
{
    std::istringstream input(value.toStdString()); input.imbue(std::locale::classic());
    double inches=0; input>>inches;
    const volatile double emus=inches*914400.0;
    return qint64(emus);
}
}

bool HistoricalTaxPresentationSections::Summary(const SWFX_RESULT& result, PresentationTemplatePlan& plan, QString& error)
{
    error.clear();
    if(result.nfs<0 || result.nfs>100 || result.vecWeak.size()>4 || result.vecAdv.size()>4)
    { error=QStringLiteral("税务汇总分数或优劣势数量超出原模板范围"); return false; }
    const SWFX_UNIT units[]={result.sflzb,result.wl,result.srcbfy,result.syzqy,result.zc,result.yjsf,result.lrsyzb};
    const int count=result.lrsyzb.bHaveValue?7:6;
    for(int i=0;i<count;++i)
        if(!std::isfinite(units[i].dfs) || units[i].dfs<0 || units[i].dfs>1
                || !std::isfinite(units[i].dqz) || units[i].dqz<0 || units[i].dqz>10)
        { error=QStringLiteral("税务分项得分或权重无效"); return false; }
    PresentationTemplateReplacement summary; summary.slide=101;
    summary.values[QStringLiteral("score")].text=QString::number(result.nfs)+QStringLiteral("分");
    summary.values[QStringLiteral("status")].text=result.strFSTitle;
    summary.values[QStringLiteral("comment")].text=result.strFSMS;
    for(int group=0;group<2;++group)
    {
        const auto& entries=group==0?result.vecWeak:result.vecAdv;
        for(int i=0;i<4;++i)
        {
            const QString key=QString(group==0?'A':'B')+QString::number(i+1);
            summary.values[key+QStringLiteral("-1")].text=i<int(entries.size())?entries[i].strTitle:QStringLiteral(" ");
            summary.values[key+QStringLiteral("-2")].text=i<int(entries.size())?entries[i].strMS+QStringLiteral("。"):QStringLiteral(" ");
        }
    }
    PresentationTemplateReplacement detail; detail.slide=count==7?103:102;
    // IDs selected by the original rounded-rectangle ordinal helper in all
    // five supplied tax templates. Exact IDs avoid affecting grouped shapes.
    const uint shapeIds[]={8,21,29,37,45,53,43};
    QVector<PresentationTemplateShapeWidth> widths;
    for(int i=0;i<count;++i)
    {
        const QString key=QString::number(i+1);
        detail.values[key+QStringLiteral("-1")].text=QStringLiteral("得分：")+Trim(units[i].dfs*10.0)+QStringLiteral("/10");
        detail.values[key+QStringLiteral("-2")].text=QStringLiteral("权重：")+Trim(units[i].dqz/10.0*100.0)+QStringLiteral("%");
        PresentationTemplateShapeWidth bar;
        bar.slide=detail.slide; bar.shapeId=shapeIds[i]; bar.expectedPreset=QStringLiteral("roundRect");
        bar.width=Inches(Trim(units[i].dfs/1.0f*6.66f));
        widths.append(bar);
    }
    plan.replacements.append(summary); plan.replacements.append(detail);
    plan.shapeWidths+=widths;
    plan.deletedSlides.append(count==7?102:103);
    return true;
}
