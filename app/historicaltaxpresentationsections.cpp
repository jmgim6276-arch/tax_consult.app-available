#include "historicaltaxpresentationsections.h"
#include <cmath>
#include <locale>
#include <sstream>

bool HistoricalTaxPresentationSections::RiskConclusion(const QString& paragraphs,ENUM_SW_FXDJ level,int firstSlide,
                                                       PresentationTemplatePlan& plan,QString& error)
{
    error.clear();
    if(!QVector<int>{5,23,36,52,65,79,92}.contains(firstSlide)
            || (level!=efx_nofx && level!=efx_dfx && level!=efx_gfx))
    {error=QStringLiteral("税务风险结论模板或等级无效");return false;}
    const bool two=firstSlide==65;
    const QString separator=QStringLiteral("</p>\n                <p class=\"text-gray-600 text-lg\">");
    // Preserve the original SplitFX boundary behavior (including a leading separator).
    QString remaining=paragraphs;QStringList parts;int index=remaining.indexOf(separator);
    while(index>0){parts<<remaining.left(index);remaining=remaining.mid(index+separator.size());index=remaining.indexOf(separator);}
    if(!remaining.isEmpty())parts<<remaining;
    if(level!=efx_nofx && parts.isEmpty())
    {error=QStringLiteral("税务风险结论缺失");return false;}
    if(level!=efx_nofx && parts.size()>5)
    {
        PresentationTemplatePlan combined;int anchor=-1;
        for(int start=0;start<parts.size()-1;start+=4)
        {
            QStringList page=parts.mid(start,qMin(4,parts.size()-1-start));page<<parts.last();
            PresentationTemplatePlan chunk;
            if(!RiskConclusion(page.join(separator),level,firstSlide,chunk,error))return false;
            if(start==0){combined=chunk;anchor=chunk.replacements[0].slide;}
            else
            {
                PresentationTemplatePlan::Continuation continuation;
                continuation.sourceSlide=chunk.replacements[0].slide;continuation.afterSlide=anchor;
                continuation.values=chunk.replacements[0].values;combined.continuations.append(continuation);
            }
        }
        plan.replacements+=combined.replacements;plan.deletedSlides+=combined.deletedSlides;plan.continuations+=combined.continuations;
        return true;
    }
    PresentationTemplateReplacement replacement;int offset=0;
    auto put=[&](const QString& key,const QString& text,int size){PresentationTemplateText value;value.text=text;value.fontSize=size;replacement.values.insert(key,value);};
    if(level==efx_nofx || parts.size()==1)
    {
        QString plain=paragraphs;plain.remove(separator);
        const bool longText=two && plain.size()>250;
        QString text=paragraphs;text.replace(separator,longText?QStringLiteral("\n"):QString());
        offset=longText?1:0;put("suggest",text+QStringLiteral("。"),0);
    }
    else
    {
        const int bullets=parts.size()-1;
        offset=(two?2:1)+(level==efx_gfx?4:0)+bullets-1;
        const bool smaller=bullets==1 && parts.last().size()>150;
        for(int i=0;i<bullets;++i)put(QString::number(i+1),parts[i],smaller?1200:0);
        put("suggest",parts.last()+QStringLiteral("。"),smaller?1100:0);
    }
    // Normalize the selected heading run without changing scores/page rules.
    if(level==efx_nofx || parts.size()==1)
        put(QStringLiteral("健康"),level==efx_nofx?QStringLiteral("无风险"):
            (level==efx_dfx?QStringLiteral("低风险"):QStringLiteral("高风险")),0);
    else if(level==efx_dfx)
        put(QStringLiteral("中风险"),QStringLiteral("低风险"),0);
    replacement.slide=firstSlide+offset;
    plan.replacements.append(replacement);
    for(int i=0;i<(two?10:9);++i)if(i!=offset)plan.deletedSlides.append(firstSlide+i);
    return true;
}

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
