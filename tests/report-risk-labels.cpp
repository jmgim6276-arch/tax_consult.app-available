#include "historicaltaxpresentationsections.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <QSet>
QDateTime g_timeStart=QDateTime::currentDateTime();
int main(int argc,char** argv)
{
    QApplication app(argc,argv);
    if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(app.arguments()[2]);
    if(!QDir().mkpath(root.absolutePath()))return 2;
    QFile helper(root.filePath("risk-functions.py"));
    if(!helper.open(QIODevice::WriteOnly))return 3;
    helper.write(CWTJ_Base_ppt::RiskContinuationFunctions().toUtf8());helper.close();
    const QString separator=QStringLiteral("</p>\n                <p class=\"text-gray-600 text-lg\">");
    int cases=0,files=0;
    for(int first:{5,23,36,52,65,79,92})for(int level=0;level<=2;++level)
        for(int count:{1,2,5,7,10})
        {
            if(level==0 && count!=1)continue;
            QStringList parts;
            for(int i=1;i<count;++i)parts<<QStringLiteral("合成风险%1，中风险一词在正文中保留").arg(i);
            parts<<QStringLiteral("核对已有凭证和财务数据");
            const QString text=parts.join(separator);
            PresentationTemplatePlan plan;QString error;
            if(!HistoricalTaxPresentationSections::RiskConclusion(text,ENUM_SW_FXDJ(level),first,plan,error))
            {QTextStream(stderr)<<error<<endl;return 4;}
            std::vector<QString> lines;std::vector<int> deleted;
            CWTJ_Base_ppt::FXCL("risk_map",text,ENUM_SW_FXDJ(level),first,lines,deleted,first==65);
            QJsonArray script,removed;
            for(const auto& line:lines)script.append(line);
            for(int index:deleted)removed.append(index);
            const QString name=QString("case-%1-%2-%3").arg(first).arg(level).arg(count);
            QFile json(root.filePath(name+".json"));if(!json.open(QIODevice::WriteOnly))return 5;
            json.write(QJsonDocument(QJsonObject{{"lines",script},{"deleted",removed},{"first",first},
                {"selected",plan.replacements[0].slide},{"level",level},{"count",count}}).toJson());json.close();
            // Only the selected conclusion and its continuations are relevant.
            QSet<int> removedSet;
            for(int index:plan.deletedSlides)removedSet.insert(index);
            for(int index=0;index<107;++index)if(index!=plan.replacements[0].slide)removedSet.insert(index);
            plan.deletedSlides=removedSet.values().toVector();
            for(const QString& theme:QStringList{"commercial","dark","red","green","white"})
            {
                if(!NativePresentationTemplate::Write(templates.filePath("sw_"+theme+".pptx"),
                        root.filePath(name+"-"+theme+"-native.pptx"),plan,error))
                {QTextStream(stderr)<<name<<" "<<theme<<": "<<error<<endl;return 6;}
                ++files;
            }
            ++cases;
        }
    QTextStream(stdout)<<"PASS "<<cases<<" risk plans; "<<files<<" native decks"<<endl;
    return 0;
}
