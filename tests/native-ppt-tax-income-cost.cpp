#include "historicaltaxincomecostchapter.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QTextStream>
#include <limits>
#include <random>
QDateTime g_timeStart=QDateTime::currentDateTime();static std::mt19937 generator;
int TaxRateOracleRandom(int maximum){return std::uniform_int_distribution<int>(0,maximum)(generator);}
QJsonObject Values(const QMap<QString,PresentationTemplateText>& values)
{QJsonObject result;for(auto it=values.begin();it!=values.end();++it)result[it.key()]=QJsonObject{{"text",it.value().text},{"fontSize",it.value().fontSize}};return result;}
bool Save(const QString& name,const QByteArray& bytes){QFile file(name);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();}
CWBB Sample(int scenario,bool cumulative,bool yuan)
{
    CWBB report;auto& l=report.lrb;l.bSQIsBNLJ=cumulative;l.strDW=report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
    l.strSQName=cumulative?QStringLiteral("本年累计金额"):QStringLiteral("上年同期金额");l.strBQName=QStringLiteral("本期金额");
    if(scenario==0)return report;
    l.dyysr_sq=l.dyysr_bq=1000;l.dyycb_sq=l.dyycb_bq=700;l.dsjjfj_sq=l.dsjjfj_bq=1;
    switch(scenario)
    {
    case 2:l.djlr_sq=100;l.djlr_bq=50;break;
    case 3:l.dyysr_bq=100;break;
    case 4:l.dyysr_bq=700;l.dyylr_sq=100;l.dyylr_bq=200;l.dxsfy_sq=l.dxsfy_bq=1;break;
    case 5:l.dyysr_sq=700;l.dyylr_sq=100;l.dyylr_bq=50;break;
    case 6:l.dyycb_sq=l.dyycb_bq=0;break;
    case 7:l.dyycb_sq=l.dyycb_bq=100;break;
    case 8:l.dyycb_sq=l.dyycb_bq=950;break;
    case 9:l.dyycb_sq=l.dyycb_bq=1100;break;
    case 10:l.dyycb_sq=l.dyycb_bq=1000;break;
    case 11:l.dyycb_sq=600;l.dyycb_bq=750;break;
    case 12:l.dyycb_sq=800;l.dyycb_bq=650;break;
    case 13:l.dsdsfy_sq=l.dsdsfy_bq=-10;break;
    case 15:l.dxsfy_sq=l.dxsfy_bq=200;l.dglfy_sq=l.dglfy_bq=200;break;
    case 16:l.dxsfy_sq=l.dxsfy_bq=200;l.dglfy_sq=l.dglfy_bq=100;break;
    case 17:l.dxsfy_sq=l.dxsfy_bq=1200;break;
    case 18:l.dglfy_sq=l.dglfy_bq=1200;break;
    case 19:l.dglfy_sq=l.dglfy_bq=1200;l.dywzdf_sq=l.dywzdf_bq=10;break;
    case 20:l.dxsfy_sq=l.dxsfy_bq=l.dglfy_sq=l.dglfy_bq=600;break;
    case 21:l.dxsfy_sq=l.dxsfy_bq=l.dglfy_sq=l.dglfy_bq=600;l.dywzdf_sq=l.dywzdf_bq=10;break;
    case 22:l.dywzdf_sq=l.dywzdf_bq=40;break;
    case 23:l.dyycb_sq=l.dyycb_bq=0;l.dxsfy_sq=l.dxsfy_bq=50;break;
    case 24:l.dyycb_sq=l.dyycb_bq=0;l.dglfy_sq=l.dglfy_bq=50;break;
    case 25:l.dyycb_sq=l.dyycb_bq=0;l.dxsfy_sq=l.dxsfy_bq=l.dglfy_sq=l.dglfy_bq=50;break;
    case 26:l.dsjjfj_sq=l.dsjjfj_bq=2;break;
    case 27:l.dxsfy_sq=l.dxsfy_bq=300;break;
    case 28:l.dglfy_sq=l.dglfy_bq=200;break;
    case 29:l.dxsfy_sq=l.dxsfy_bq=300;l.dglfy_sq=l.dglfy_bq=200;break;
    case 30:l.dyysr_bq=500;l.dxsfy_sq=l.dglfy_sq=10;l.dxsfy_bq=l.dglfy_bq=20;break;
    case 31:l.dyysr_bq=500;l.dxsfy_sq=10;l.dxsfy_bq=20;break;
    case 32:l.dyysr_bq=500;l.dglfy_sq=10;l.dglfy_bq=20;break;
    case 33:l.dyywzc_sq=l.dyywzc_bq=20;break;
    case 34:l.dyffy_sq=l.dyffy_bq=200;break;
    case 35:l.dcwfy_sq=l.dcwfy_bq=-5;break;
    case 36:l.dxsfy_sq=10;l.dxsfy_bq=20;break;
    case 37:l.dglfy_sq=10;l.dglfy_bq=20;break;
    case 38:l.dlxsr_sq=l.dlxsr_bq=5;break;
    case 39:l.dyysr_sq=l.dyysr_bq=0;l.dxsfy_sq=10;l.dxsfy_bq=20;break;
    case 40:l.dyysr_sq=l.dyysr_bq=-100;l.dxsfy_sq=10;l.dxsfy_bq=20;break;
    case 41:l.dxsfy_sq=10;l.dxsfy_bq=0;l.dsjjfj_sq=l.dsjjfj_bq=0;break;
    case 42:l.dyycb_sq=l.dyycb_bq=1100;l.dsjjfj_sq=l.dsjjfj_bq=0;break;
    case 43:l.dxsfy_sq=10;l.dxsfy_bq=15;l.dglfy_sq=20;l.dglfy_bq=25;l.dcwfy_sq=-2;l.dcwfy_bq=-3;l.dyffy_sq=30;l.dyffy_bq=35;break;
    }
    if(yuan)for(double* p:{&l.dyysr_sq,&l.dyysr_bq,&l.dyycb_sq,&l.dyycb_bq,&l.djlr_sq,&l.djlr_bq,&l.dyylr_sq,&l.dyylr_bq,&l.dsdsfy_sq,&l.dsdsfy_bq,
        &l.dxsfy_sq,&l.dxsfy_bq,&l.dglfy_sq,&l.dglfy_bq,&l.dcwfy_sq,&l.dcwfy_bq,&l.dyffy_sq,&l.dyffy_bq,&l.dywzdf_sq,&l.dywzdf_bq,
        &l.dsjjfj_sq,&l.dsjjfj_bq,&l.dyywzc_sq,&l.dyywzc_bq,&l.dlxsr_sq,&l.dlxsr_bq})*p*=10000;
    return report;
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList themes={"commercial","dark","red","green","white"};QSet<int> firstFindings,secondFindings;int cases=0,failures=0,files=0;
    for(int scenario=0;scenario<44;++scenario)for(bool cumulative:{false,true})for(bool yuan:{false,true})for(int seed=0;seed<32;++seed)
    {
        CWBB report=Sample(scenario,cumulative,yuan);const QString name=QString("case-%1-%2-%3-%4").arg(scenario).arg(cumulative?1:0).arg(yuan?1:0).arg(seed);
        const QString path=root.absoluteFilePath(name);QDir().mkpath(path+"/report/pic");LegacyPptRuntime::Begin(path);generator.seed(seed);
        std::vector<ENUM_CWBB_SRCB_SWFX> findings;std::vector<QStringList> income,expense;std::vector<QString> lines;std::vector<int> deleted;QString error;
        const auto industry=static_cast<ENUM_CWTJ_HY>(scenario%10);const auto taxpayer=static_cast<ENUM_CWBB_QYLX>(seed%2);
        if(!CWTJ_DC_SW_ppt::GenSRCBFYPng(report,findings,income,expense,error,industry,etheme_ppt_commercial,taxpayer,eqysx_ybqy,edq_sq))return 2;
        const bool original=CWTJ_DC_SW_ppt::GenSRCBFY(report,findings,income,expense,lines,deleted,error,industry,etheme_ppt_commercial,taxpayer,eqysx_ybqy,edq_sq);const QString oldError=error;
        generator.seed(seed);HistoricalTaxIncomeCostData data;PresentationTemplatePlan plan;
        const bool candidate=HistoricalTaxIncomeCostChapter::BuildText(report,industry,taxpayer,data,plan,error);
        if(original!=candidate||(!original&&(error!=oldError||!plan.tables.isEmpty()||!plan.deletedSlides.isEmpty())))return 3;
        ++cases;if(!original){++failures;Save(root.absoluteFilePath(name+".json"),QJsonDocument(QJsonObject{{"success",false},{"error",error}}).toJson());continue;}
        if(findings!=data.findings||int(income.size())!=data.incomeTable.size()||int(expense.size())!=data.expenseTable.size())return 4;
        for(int i=0;i<int(income.size());++i)if(income[i]!=data.incomeTable[i])return 5;
        for(int i=0;i<int(expense.size());++i)if(expense[i]!=data.expenseTable[i])return 6;
        if(findings.size()==2){firstFindings<<int(findings[0]);secondFindings<<int(findings[1]);}
        QJsonArray instructions,oldDeleted,newDeleted,replacements,tables,continuations,cells,heights;
        for(auto line:lines)instructions<<line;for(int page:deleted)oldDeleted<<page;for(int page:plan.deletedSlides)newDeleted<<page;
        for(const auto& item:plan.replacements)replacements.append(QJsonObject{{"slide",item.slide},{"values",Values(item.values)}});
        for(const auto& item:plan.tables){QJsonArray rows;for(const auto& row:item.rows)rows<<QJsonArray::fromStringList(row);tables.append(QJsonObject{{"slide",item.slide},{"rows",rows}});}
        for(const auto& item:plan.cells)cells.append(QJsonObject{{"slide",item.slide},{"table",item.table},{"row",item.row},{"column",item.column},{"text",item.text},{"color",item.fallbackColor}});
        for(const auto& item:plan.rowHeights)heights.append(QJsonObject{{"slide",item.slide},{"height",double(item.height)}});
        for(const auto& item:plan.continuations)continuations.append(QJsonObject{{"source",item.sourceSlide},{"after",item.afterSlide},{"values",Values(item.values)}});
        const bool decks=seed==0&&!yuan&&QSet<int>{0,1,2,4,5,13,19,22,26,33,38,39,42,43}.contains(scenario);
        Save(root.absoluteFilePath(name+".json"),QJsonDocument(QJsonObject{{"success",true},{"lines",instructions},{"originalDeleted",oldDeleted},{"deleted",newDeleted},
            {"replacements",replacements},{"tables",tables},{"cells",cells},{"rowHeights",heights},{"continuations",continuations},{"decks",decks}}).toJson());
        if(decks){for(int page=1;page<107;++page)if(page<32||page>44)plan.deletedSlides<<page;
            for(auto theme:themes){if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error))
                {QTextStream(stderr)<<name<<": "<<error<<endl;return 7;}++files;}}
    }
    CWBB invalid;invalid.lrb.dyysr_bq=std::numeric_limits<double>::infinity();HistoricalTaxIncomeCostData old;old.incomeNames<<"unchanged";
    PresentationTemplatePlan plan;plan.deletedSlides<<99;QString error;
    if(HistoricalTaxIncomeCostChapter::BuildText(invalid,ehy_QT,eqylx_ybnsr,old,plan,error)||error.isEmpty()||old.incomeNames!=QStringList{"unchanged"}||plan.deletedSlides!=QVector<int>{99})return 8;
    QJsonArray first,second;for(int n:firstFindings)first<<n;for(int n:secondFindings)second<<n;
    Save(root.absoluteFilePath("coverage.json"),QJsonDocument(QJsonObject{{"cases",cases},{"failures",failures},{"files",files},{"first",first},{"second",second}}).toJson());
    QTextStream(stdout)<<"PASS "<<cases<<" cases; "<<failures<<" matched failures; "<<files<<" chapters; findings "<<firstFindings.size()<<"/"<<secondFindings.size()<<endl;
}
