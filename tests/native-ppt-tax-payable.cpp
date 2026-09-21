#include "historicaltaxpayablechapter.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <random>
#include <limits>

QDateTime g_timeStart=QDateTime::currentDateTime();
static std::mt19937 generator;
int TaxRateOracleRandom(int maximum)
{return std::uniform_int_distribution<int>(0,maximum)(generator);}

CWBB Sample(int variant,int flags)
{
    const double amounts[]={-10000,-100.01,-100,-99.99,-.01,0,.01,99.99,100,100.01,10000};
    const double previous[]={0,100,-100};
    CWBB report;auto& income=report.lrb;
    income.strDW=report.zcfzb.strDW=flags%2?QStringLiteral("元"):QStringLiteral("万元");
    report.zcfzb.strQCName=QStringLiteral("期初金额");report.zcfzb.strQMName=QStringLiteral("期末金额");
    income.bSQIsBNLJ=(flags/2)%2;
    income.strSQName=income.bSQIsBNLJ?QStringLiteral("本年累计金额"):QStringLiteral("上期金额");
    income.strBQName=QStringLiteral("本期金额");
    ZCFZB_Item item;item.strName=flags/12?QStringLiteral("应交税金"):QStringLiteral("应交税费");
    item.dqc=previous[(flags/4)%3];item.dqm=amounts[variant];report.zcfzb.vecItem.push_back(item);
    income.dyysr_bq=amounts[variant];income.dyysr_sq=previous[(flags/4)%3];
    income.dsjjfj_bq=variant%2?amounts[variant]:0;income.dsjjfj_sq=previous[(flags/4)%3];
    income.dsdsfy_bq=variant%3?amounts[variant]:0;income.dsdsfy_sq=previous[(flags/4)%3];
    return report;
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    const QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());
    if(!QDir().mkpath(root.absolutePath()+"/reference/report/pic"))return 2;
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0,files=0;
    for(int variant=0;variant<11;++variant)for(int flags=0;flags<24;++flags)
    {
        CWBB report=Sample(variant,flags);
        const auto industry=static_cast<ENUM_CWTJ_HY>(variant%10);
        const auto taxpayer=static_cast<ENUM_CWBB_QYLX>((variant/2)%2);
        const auto enterprise=static_cast<ENUM_CWBB_QYSX>((flags/8)%3);
        const auto region=static_cast<ENUM_CWBB_DQ>((flags/4)%3);
        QString error;LegacyPptRuntime::Begin(root.absolutePath()+"/reference");
        for(int seed=0;seed<2;++seed)
        {
            std::vector<QString> original;std::vector<int> deleted;generator.seed(seed);
            if(!CWTJ_DC_SW_ppt::GenYJSF(report,original,deleted,error,industry,etheme_ppt_commercial,taxpayer,enterprise,region))return 4;
            generator.seed(seed);PresentationTemplatePlan plan;
            if(!HistoricalTaxPayableChapter::BuildText(report,industry,taxpayer,enterprise,plan,error))
            {QTextStream(stderr)<<error<<endl;return 5;}
            QJsonArray instructions,oldDeleted,newDeleted,replacements;
            for(auto line:original)instructions.append(line);for(int page:deleted)oldDeleted.append(page);for(int page:plan.deletedSlides)newDeleted.append(page);
            for(auto replacement:plan.replacements)
            {
                QJsonObject values;for(auto it=replacement.values.begin();it!=replacement.values.end();++it)
                    values[it.key()]=QJsonObject{{"text",it.value().text},{"fontSize",it.value().fontSize}};
                replacements.append(QJsonObject{{"slide",replacement.slide},{"values",values}});
            }
            if(!plan.continuations.isEmpty())return 8; // This rule's fixture branches fit its original layouts.
            const QString name=QString("case-%1-%2-%3").arg(variant).arg(flags).arg(seed);
            const bool writeDecks=(flags==variant*2 || (variant==5 && flags==0) || (variant==10 && flags==14)) && seed==0;
            QFile file(root.absoluteFilePath(name+".json"));if(!file.open(QIODevice::WriteOnly))return 9;
            file.write(QJsonDocument(QJsonObject{{"lines",instructions},{"deleted",newDeleted},{"originalDeleted",oldDeleted},
                {"replacements",replacements},{"decks",writeDecks}}).toJson());++cases;
            if(!writeDecks)continue;
            // Isolate the chapter plus the original cover, retaining all selected pages.
            for(int page=1;page<107;++page)if(page<75||page>87)plan.deletedSlides.append(page);
            for(auto theme:themes)
            {
                if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error))
                {QTextStream(stderr)<<error<<endl;return 10;}++files;
            }
        }
    }
    CWBB invalid=Sample(3,3);invalid.lrb.dsdsfy_sq=std::numeric_limits<double>::quiet_NaN();
    PresentationTemplatePlan unchanged;unchanged.deletedSlides.append(99);QString error;
    if(HistoricalTaxPayableChapter::BuildText(invalid,ehy_QT,eqylx_ybnsr,eqysx_xwqy,unchanged,error)
       ||error.isEmpty()||unchanged.deletedSlides!=QVector<int>{99}||!unchanged.replacements.isEmpty())return 11;
    QTextStream(stdout)<<"PASS "<<cases<<" original/native payable branches and "<<files<<" chapter candidates"<<endl;
}
