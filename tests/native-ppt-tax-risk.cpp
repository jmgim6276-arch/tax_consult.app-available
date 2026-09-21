#include "historicaltaxpresentationsections.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <algorithm>
QDateTime g_timeStart=QDateTime::currentDateTime();
struct Sample { QString text; ENUM_SW_FXDJ level; };
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    const QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());
    if(!QDir().mkpath(root.absolutePath()))return 2;
    const QString separator=QStringLiteral("</p>\n                <p class=\"text-gray-600 text-lg\">");
    QVector<Sample> samples;
    for(int length:{0,249,250,251})samples.append({QString(length,QChar(0x5408)),efx_nofx});
    for(auto level:{efx_dfx,efx_gfx})
    {
        for(int count=1;count<=4;++count)
        {QStringList parts;for(int i=0;i<count;++i)parts<<QStringLiteral("第%1项合成风险，保留原版分级与措辞。").arg(i+1);
         parts<<QStringLiteral("建议核对凭证及对应财务数据，样例不作为税务结论");samples.append({parts.join(separator),level});}
        samples.append({QStringLiteral("单段合成说明，核对原版退回单段版式的行为"),level});
        for(int length:{150,151})samples.append({QStringLiteral("合成风险")+separator+QString(length,QChar(0x5408)),level});
    }
    // The assets block alone has two no-risk layouts; exercise actual paragraph breaks.
    samples.append({QString(130,QChar(0x5408))+separator+QString(130,QChar(0x6838)),efx_nofx});
    const QStringList themes={"commercial","dark","red","green","white"};int files=0,cases=0;
    for(int first:{5,23,36,52,65,79,92})for(int variant=0;variant<samples.size();++variant)
    {
        PresentationTemplatePlan plan;QString error;const Sample sample=samples[variant];
        if(!HistoricalTaxPresentationSections::RiskConclusion(sample.text,sample.level,first,plan,error))return 3;
        std::vector<QString> lines;std::vector<int> deleted;
        CWTJ_Base_ppt::FXCL("risk_map",sample.text,sample.level,first,lines,deleted,first==65);
        QJsonArray script,oldDeleted,newDeleted;for(const auto& line:lines)script.append(line);
        for(int page:deleted)oldDeleted.append(page);for(int page:plan.deletedSlides)newDeleted.append(page);
        QJsonObject values;for(auto it=plan.replacements[0].values.begin();it!=plan.replacements[0].values.end();++it)
            values.insert(it.key(),QJsonObject{{"text",it.value().text},{"fontSize",it.value().fontSize}});
        const QString name=QString("case-%1-%2").arg(first).arg(variant);
        QFile json(root.absoluteFilePath(name+".json"));if(!json.open(QIODevice::WriteOnly))return 4;
        json.write(QJsonDocument(QJsonObject{{"lines",script},{"originalDeleted",oldDeleted},{"deleted",newDeleted},
                   {"slide",plan.replacements[0].slide},{"values",values}}).toJson());++cases;
        if(first!=5 && variant!=3 && variant!=7 && variant!=10 && variant!=14 && variant!=18)continue;
        plan.deletedSlides.clear();for(int i=0;i<107;++i)if(i!=plan.replacements[0].slide)plan.deletedSlides.append(i);
        for(const auto& theme:themes)
        {
            if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error))
            {QTextStream(stderr)<<name<<": "<<error<<endl;return 5;}++files;
        }
    }
    PresentationTemplatePlan unchanged;PresentationTemplateReplacement marker;marker.slide=77;unchanged.replacements.append(marker);QString error;
    QStringList tooMany;for(int i=0;i<6;++i)tooMany<<QStringLiteral("合成段落%1").arg(i);
    for(const QString& text:{QString(),tooMany.join(separator)})
        if(HistoricalTaxPresentationSections::RiskConclusion(text,efx_gfx,5,unchanged,error)||error.isEmpty()||unchanged.replacements.size()!=1||!unchanged.deletedSlides.isEmpty())return 6;
    if(HistoricalTaxPresentationSections::RiskConclusion("x",static_cast<ENUM_SW_FXDJ>(99),5,unchanged,error)||error.isEmpty())return 7;
    if(HistoricalTaxPresentationSections::RiskConclusion("x",efx_nofx,0,unchanged,error)||error.isEmpty())return 8;
    QTextStream(stdout)<<"PASS "<<cases<<" risk plans and "<<files<<" native template files; invalid/overflow preserves plan"<<endl;
}
