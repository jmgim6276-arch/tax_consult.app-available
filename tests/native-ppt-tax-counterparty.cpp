#include "historicaltaxcounterpartychapter.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <limits>
#include <random>
QDateTime g_timeStart=QDateTime::currentDateTime();
static std::mt19937 generator;
int TaxRateOracleRandom(int maximum){return std::uniform_int_distribution<int>(0,maximum)(generator);}
QJsonObject Values(const QMap<QString,PresentationTemplateText>& values)
{QJsonObject result;for(auto it=values.begin();it!=values.end();++it)result[it.key()]=QJsonObject{{"text",it.value().text},{"fontSize",it.value().fontSize}};return result;}
bool Save(const QString& name,const QByteArray& bytes){QFile f(name);return f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size();}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());if(!QDir().mkpath(root.absolutePath()))return 2;
    if(!Save(root.absoluteFilePath("table-helper.py"),CWTJ_Base_ppt::InsertTableFun().toUtf8()))return 2;
    const QStringList names={"应收账款","应收票据","预付账款","其他应收款","应付账款","应付票据","预收账款","其他应付款","合同负债"};
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0,files=0;
    for(int mask=0;mask<512;++mask)for(int mode=0;mode<3;++mode)for(bool yuan:{false,true})
    {
        CWBB report;report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        for(int i=0;i<9;++i)if(mask&(1<<i))
        {
            ZCFZB_Item item;item.strName=names[i];
            if(mode==1&&i==2)item.strName=QStringLiteral("预付款项");if(mode==1&&i==6)item.strName=QStringLiteral("预收款项");
            item.dqm=(mode==2?100:i==3?1000:10+i)*(mode==1?-1:1)*(yuan?10000:1);report.zcfzb.vecItem.push_back(item);
        }
        const QString prefix=QString("case-%1-%2-%3").arg(mask).arg(mode).arg(yuan?1:0);
        if(!QDir().mkpath(root.absoluteFilePath(prefix+"/report/pic")))return 3;
        LegacyPptRuntime::Begin(root.absoluteFilePath(prefix));QString error,maximum;int count=0;std::vector<QString> labels;std::vector<double> amounts;
        const auto industry=static_cast<ENUM_CWTJ_HY>(mask%10);const auto taxpayer=static_cast<ENUM_CWBB_QYLX>(mode%2);
        const auto enterprise=static_cast<ENUM_CWBB_QYSX>(mode);
        if(!CWTJ_DC_SW_ppt::GenWLPng(report,count,maximum,labels,amounts,error,industry,etheme_ppt_commercial,taxpayer,enterprise,edq_sq))return 4;
        for(int seed=0;seed<2;++seed)
        {
            std::vector<QString> lines;std::vector<int> deleted;generator.seed(seed);
            if(!CWTJ_DC_SW_ppt::GenWL(report,count,maximum,labels,amounts,lines,deleted,error,industry,etheme_ppt_commercial,taxpayer,enterprise,edq_sq))return 5;
            generator.seed(seed);HistoricalTaxCounterpartyData data;PresentationTemplatePlan plan;
            if(!HistoricalTaxCounterpartyChapter::BuildText(report,industry,taxpayer,enterprise,data,plan,error)){QTextStream(stderr)<<error<<endl;return 6;}
            if(data.names.size()!=count||data.maximumName!=maximum||data.amounts.size()!=int(amounts.size()))return 7;
            for(int i=0;i<count;++i)if(data.names[i]!=labels[i]||data.amounts[i]!=amounts[i])return 7;
            QJsonArray instructions,oldDeleted,newDeleted,replacements,tables,continuations;
            for(auto line:lines)instructions<<line;for(int page:deleted)oldDeleted<<page;for(int page:plan.deletedSlides)newDeleted<<page;
            for(const auto& item:plan.replacements)replacements.append(QJsonObject{{"slide",item.slide},{"values",Values(item.values)}});
            for(const auto& item:plan.tables){QJsonArray rows;for(const auto& row:item.rows)rows<<QJsonArray::fromStringList(row);tables.append(QJsonObject{{"slide",item.slide},{"rows",rows}});}
            for(const auto& item:plan.continuations)continuations.append(QJsonObject{{"source",item.sourceSlide},{"after",item.afterSlide},{"values",Values(item.values)}});
            const bool prefixMask=(mask&(mask+1))==0;
            const bool decks=seed==0&&!yuan&&((prefixMask&&mode==0)||(mask==511&&mode>0));
            const QString name=prefix+"-"+QString::number(seed);
            if(!Save(root.absoluteFilePath(name+".json"),QJsonDocument(QJsonObject{{"lines",instructions},{"originalDeleted",oldDeleted},{"deleted",newDeleted},
                {"replacements",replacements},{"tables",tables},{"continuations",continuations},{"decks",decks}}).toJson()))return 8;++cases;
            if(!decks)continue;
            for(int page=1;page<107;++page)if(page<14||page>31)plan.deletedSlides<<page;
            for(auto theme:themes){if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error)){QTextStream(stderr)<<error<<endl;return 9;}++files;}
        }
    }
    CWBB invalid;ZCFZB_Item item;item.strName=names[0];item.dqm=std::numeric_limits<double>::infinity();invalid.zcfzb.vecItem.push_back(item);
    HistoricalTaxCounterpartyData previous;previous.maximumName="unchanged";PresentationTemplatePlan plan;plan.deletedSlides<<99;QString error;
    if(HistoricalTaxCounterpartyChapter::BuildText(invalid,ehy_QT,eqylx_ybnsr,eqysx_ybqy,previous,plan,error)||error.isEmpty()||previous.maximumName!="unchanged"||plan.deletedSlides!=QVector<int>{99}||!plan.tables.isEmpty())return 10;
    QTextStream(stdout)<<"PASS "<<cases<<" actual counterparty inputs and "<<files<<" native chapters"<<endl;
}
