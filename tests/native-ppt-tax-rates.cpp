#include "historicaltaxratechapter.h"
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
    CWBB report;auto& income=report.lrb;
    income.strDW=variant%2?QStringLiteral("万元"):QStringLiteral("元");
    report.zcfzb.strDW=income.strDW;
    income.strSQName=QStringLiteral("本年累计金额");income.strBQName=QStringLiteral("本期金额");
    income.bSQIsBNLJ=flags%2;income.bHaveCSWHJSS=(flags/2)%2;
    const double scale=variant%2?1:10000;
    income.dyysr_bq=(variant==0?0:variant==1?-100:100)*scale;
    income.dyysr_sq=(variant==2?0:140)*scale;
    income.dyycb_bq=(variant==3?150:variant==4?2:70)*scale;
    income.dyycb_sq=(variant==5?170:80)*scale;
    income.dsdsfy_bq=(variant==6?-2:variant==7?0:variant==8?35:2.5)*scale;
    income.dsdsfy_sq=(variant==9?40:1)*scale;
    income.dxsfy_bq=(variant==10?60:2)*scale;income.dglfy_bq=3*scale;income.dcwfy_bq=-0.5*scale;
    income.dxsfy_sq=2*scale;income.dglfy_sq=5*scale;income.dcwfy_sq=(variant==11?100:0)*scale;
    income.dcswhjss_bq=0.035*scale;income.dcswhjss_sq=0.14*scale;
    return report;
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    const QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());
    if(!QDir().mkpath(root.absolutePath()+"/reference/report/pic"))return 2;
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0,files=0;
    for(int variant=0;variant<12;++variant)for(int flags=0;flags<36;++flags)
    {
        CWBB report=Sample(variant,flags);
        const auto industry=static_cast<ENUM_CWTJ_HY>(variant%10);
        const auto taxpayer=static_cast<ENUM_CWBB_QYLX>((variant/2)%2);
        const auto enterprise=static_cast<ENUM_CWBB_QYSX>(flags/12);
        const auto region=static_cast<ENUM_CWBB_DQ>((flags/4)%3);
        bool vat=false;double margin=0,vatRate=0,tax=0,expense=0;QString error;
        LegacyPptRuntime::Begin(root.absolutePath()+"/reference");
        if(!CWTJ_DC_SW_ppt::GenSFLPng(report,vat,margin,vatRate,tax,expense,error,industry,etheme_ppt_commercial,taxpayer,enterprise,region))return 3;
        for(int seed=0;seed<2;++seed)
        {
            std::vector<QString> original;std::vector<int> deleted;generator.seed(seed);
            if(!CWTJ_DC_SW_ppt::GenSFL(report,vat,margin,vatRate,tax,expense,original,deleted,error,industry,etheme_ppt_commercial,taxpayer,enterprise,region))return 4;
            generator.seed(seed);HistoricalTaxRates rates;PresentationTemplatePlan plan;
            if(!HistoricalTaxRateChapter::BuildText(report,industry,taxpayer,enterprise,region,rates,plan,error))
            {QTextStream(stderr)<<error<<endl;return 5;}
            if(rates.hasVat!=vat || rates.margin!=margin || rates.vat!=vatRate || rates.incomeTax!=tax || rates.expense!=expense)return 6;
            const bool visible=(report.lrb.bSQIsBNLJ?report.lrb.dyysr_sq:report.lrb.dyysr_bq)!=0;
            if(rates.visible!=visible)return 7;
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
            const bool writeDecks=flags==variant*3 && seed==0;
            QFile file(root.absoluteFilePath(name+".json"));if(!file.open(QIODevice::WriteOnly))return 9;
            file.write(QJsonDocument(QJsonObject{{"lines",instructions},{"deleted",newDeleted},{"originalDeleted",oldDeleted},
                {"replacements",replacements},{"decks",writeDecks},{"visible",rates.visible},{"vat",rates.hasVat}}).toJson());++cases;
            if(!writeDecks)continue;
            // Isolate the chapter plus the original cover, retaining all selected pages.
            for(int page=14;page<107;++page)plan.deletedSlides.append(page);
            for(auto theme:themes)
            {
                if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error))
                {QTextStream(stderr)<<error<<endl;return 10;}++files;
            }
        }
    }
    CWBB invalid=Sample(3,3);invalid.lrb.dsdsfy_sq=std::numeric_limits<double>::quiet_NaN();
    HistoricalTaxRates previous;previous.margin=123;PresentationTemplatePlan unchanged;unchanged.deletedSlides.append(99);QString error;
    if(HistoricalTaxRateChapter::BuildText(invalid,ehy_QT,eqylx_ybnsr,eqysx_xwqy,edq_sq,previous,unchanged,error)
            ||error.isEmpty()||previous.margin!=123||unchanged.deletedSlides!=QVector<int>{99}||!unchanged.replacements.isEmpty())return 11;
    QTextStream(stdout)<<"PASS "<<cases<<" original/native tax-rate calculations and "<<files<<" chapter candidates"<<endl;
}
