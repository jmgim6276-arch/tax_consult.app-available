#include "historicaltaxpresentationsections.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
QDateTime g_timeStart=QDateTime::currentDateTime();
QJsonArray Instructions(const QString& text,ENUM_SW_FXDJ level,int first)
{
    std::vector<QString> lines;std::vector<int> deleted;
    CWTJ_Base_ppt::FXCL("risk_map",text,level,first,lines,deleted,first==65);
    QJsonArray array;for(const auto& line:lines)array.append(line);return array;
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3 && app.arguments().size()!=4)return 1;
    const bool multi=app.arguments().size()==4 && app.arguments()[3]=="--multi";
    if(app.arguments().size()==4 && !multi)return 1;
    const QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());
    if(!QDir().mkpath(root.absolutePath()))return 2;
    const QString separator=QStringLiteral("</p>\n                <p class=\"text-gray-600 text-lg\">");
    const QStringList themes={"commercial","dark","red","green","white"};int files=0;
    if(!multi)for(int first:{5,65,92})for(auto level:{efx_dfx,efx_gfx})for(int count:{5,8,9,17})
    {
        QStringList risks;for(int i=0;i<count;++i)risks<<QStringLiteral("风险条目%1：合成核对事项，按原顺序完整保留。").arg(i+1,2,10,QChar('0'));
        const QString advice=QStringLiteral("统一建议：逐项核对凭证与报表。本案例仅用于分页验收。");
        QStringList all=risks;all<<advice;PresentationTemplatePlan plan;QString error;
        if(!HistoricalTaxPresentationSections::RiskConclusion(all.join(separator),level,first,plan,error))return 3;
        if(plan.continuations.size()!=(count-1)/4)return 4;
        const int selected=plan.replacements[0].slide;
        plan.deletedSlides.clear();for(int i=0;i<107;++i)if(i!=0 && i!=101 && i!=selected)plan.deletedSlides.append(i);
        QJsonArray chunks;
        for(int start=0;start<count;start+=4)
        {QStringList part=risks.mid(start,4);part<<advice;chunks.append(Instructions(part.join(separator),level,first));}
        const QString name=QString("case-%1-%2-%3").arg(first).arg(int(level)).arg(count);
        QFile manifest(root.absoluteFilePath(name+".json"));if(!manifest.open(QIODevice::WriteOnly))return 5;
        manifest.write(QJsonDocument(QJsonObject{{"risks",QJsonArray::fromStringList(risks)},{"advice",advice},
                {"chunks",chunks},{"originalWhole",Instructions(all.join(separator),level,first)}}).toJson());
        for(const auto& theme:themes)
        {
            if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+".pptx"),plan,error))
            {QTextStream(stderr)<<error<<endl;return 6;}++files;
        }
    }
    if(multi)
    {
        PresentationTemplatePlan plan;QString error;QStringList allRisks;QJsonArray chunks;
        const QString advice=QStringLiteral("统一建议：逐项核对凭证与报表。本案例仅用于分页验收。");
        for(int group=0;group<2;++group)
        {
            QStringList risks;const int count=group?9:5,first=group?65:5;const auto level=group?efx_gfx:efx_dfx;
            for(int i=0;i<count;++i)risks<<QStringLiteral("板块%1风险%2：保持跨板块页面顺序。").arg(group+1).arg(i+1);
            allRisks+=risks;QStringList all=risks;all<<advice;
            if(!HistoricalTaxPresentationSections::RiskConclusion(all.join(separator),level,first,plan,error))return 10;
            for(int start=0;start<count;start+=4){QStringList part=risks.mid(start,4);part<<advice;chunks.append(Instructions(part.join(separator),level,first));}
        }
        plan.deletedSlides.clear();for(int i=0;i<107;++i)if(i!=0 && i!=101 && i!=plan.replacements[0].slide && i!=plan.replacements[1].slide)plan.deletedSlides.append(i);
        QFile manifest(root.absoluteFilePath("case-multi.json"));if(!manifest.open(QIODevice::WriteOnly))return 11;
        manifest.write(QJsonDocument(QJsonObject{{"risks",QJsonArray::fromStringList(allRisks)},{"advice",advice},{"chunks",chunks}}).toJson());
        for(const auto& theme:themes)
        {
            if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath("case-multi-"+theme+".pptx"),plan,error))return 12;
            ++files;
        }
    }
    const QString saved=root.absoluteFilePath("failure-output.pptx");QFile old(saved);
    if(!old.open(QIODevice::WriteOnly))return 7;old.write("previous");old.close();
    for(int kind=0;kind<4;++kind)
    {
        PresentationTemplatePlan plan;PresentationTemplatePlan::Continuation continuation;
        continuation.sourceSlide=kind==0?999:9;continuation.afterSlide=kind==1?999:9;
        if(kind==2)plan.deletedSlides.append(9);
        if(kind==3)continuation.values["missing-placeholder"].text="must fail";
        plan.continuations.append(continuation);QString error;
        if(NativePresentationTemplate::Write(templates.absoluteFilePath("sw_commercial.pptx"),saved,plan,error)||error.isEmpty())return 8;
        if(!old.open(QIODevice::ReadOnly)||old.readAll()!="previous")return 9;old.close();
    }
    QTextStream(stdout)<<"PASS "<<files<<" continuation reports; invalid source/anchor/replacement preserves prior output"<<endl;
}
