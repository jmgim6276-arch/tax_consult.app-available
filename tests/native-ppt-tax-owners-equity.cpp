#include "historicaltaxownersequitychapter.h"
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
bool Save(const QString& name,const QByteArray& bytes){QFile file(name);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());if(!QDir().mkpath(root.absolutePath()))return 2;
    if(!Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8()))return 2;
    const QStringList names={"实收资本","资本公积","未分配利润","盈余公积","其他综合收益","专项储备"};
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0,files=0;
    for(int mask=0;mask<64;++mask)for(int mode=0;mode<7;++mode)for(bool yuan:{false,true})
    {
        CWBB report;report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        report.zcfzb.strQCName=mode%2?QStringLiteral("年初余额"):QStringLiteral("期初金额");
        report.zcfzb.strQMName=mode%2?QStringLiteral("期末余额"):QStringLiteral("期末金额");
        ZCFZB_Item parent;parent.strName=QStringLiteral("所有者权益(或股东权益)合计");const double factor=yuan?10000:1;
        for(int i=0;i<6;++i)
        {
            ZCFZB_Item item;item.strName=names[i];
            item.dqc=mode==1?100:i==2&&mode>=2&&mode<=4?10+(mode-3)*.0001:0;
            item.dqm=item.dqc+((mask&(1<<i))?(mode==1?-100*(i+2):i+1):0);item.dqc*=factor;item.dqm*=factor;
            if(mode==5&&i==0)
            {
                item.strName=QStringLiteral("实收资本(或股本)");item.dqc=100*factor;item.dqm=(mask&1)?100*factor:0;parent.vecSubItem.push_back(item);
                item.strName=QStringLiteral("实收资本(或股本)净额");item.dqc=0;item.dqm=(mask&1)?50*factor:0;
            }
            parent.vecSubItem.push_back(item);
        }
        if(mode==6){ZCFZB_Item other;other.strName=QStringLiteral("其他权益工具");other.dqc=factor;other.dqm=2*factor;parent.vecSubItem.push_back(other);parent.dqc=1000*factor;parent.dqm=2000*factor;}
        report.zcfzb.vecItem.push_back(parent);report.lrb.dyysr_bq=1000*factor;report.lrb.dyysr_sq=900*factor;report.lrb.djlr_bq=100*factor;
        const QString prefix=QString("case-%1-%2-%3").arg(mask).arg(mode).arg(yuan?1:0);
        const QString directory=root.absoluteFilePath(prefix);if(!QDir().mkpath(directory+"/report/pic"))return 3;
        LegacyPptRuntime::Begin(directory);QString error;std::vector<QStringList> originalTable;
        const auto industry=static_cast<ENUM_CWTJ_HY>(mask%10);const auto taxpayer=static_cast<ENUM_CWBB_QYLX>(mode%2);const auto enterprise=static_cast<ENUM_CWBB_QYSX>(mode%3);
        if(!CWTJ_DC_SW_ppt::GenSYZPng(report,originalTable,error,industry,etheme_ppt_commercial,taxpayer,enterprise,edq_sq))return 4;
        for(int seed=0;seed<2;++seed)
        {
            generator.seed(seed);std::vector<QString> lines;std::vector<int> deleted;
            if(!CWTJ_DC_SW_ppt::GenSYZ(report,originalTable,lines,deleted,error,industry,etheme_ppt_commercial,taxpayer,enterprise,edq_sq))return 5;
            generator.seed(seed);HistoricalTaxOwnersEquityData data;PresentationTemplatePlan plan;
            if(!HistoricalTaxOwnersEquityChapter::BuildText(report,industry,taxpayer,enterprise,data,plan,error)){QTextStream(stderr)<<error<<endl;return 6;}
            if(data.table.size()!=int(originalTable.size()))return 7;
            for(int i=0;i<data.table.size();++i)if(data.table[i]!=originalTable[i]){QTextStream(stderr)<<prefix<<" table mismatch "<<i<<endl;return 7;}
            QJsonArray instructions,oldDeleted,newDeleted,replacements,tables,continuations,cells,heights;
            for(auto line:lines)instructions<<line;for(int page:deleted)oldDeleted<<page;for(int page:plan.deletedSlides)newDeleted<<page;
            for(const auto& item:plan.replacements)replacements.append(QJsonObject{{"slide",item.slide},{"values",Values(item.values)}});
            for(const auto& item:plan.tables){QJsonArray rows;for(const auto& row:item.rows)rows<<QJsonArray::fromStringList(row);tables.append(QJsonObject{{"slide",item.slide},{"rows",rows}});}
            for(const auto& item:plan.cells)cells.append(QJsonObject{{"slide",item.slide},{"table",item.table},{"row",item.row},{"column",item.column},{"text",item.text},{"color",item.fallbackColor}});
            for(const auto& item:plan.rowHeights)heights.append(QJsonObject{{"slide",item.slide},{"height",double(item.height)}});
            for(const auto& item:plan.continuations)continuations.append(QJsonObject{{"source",item.sourceSlide},{"after",item.afterSlide},{"values",Values(item.values)}});
            const bool prefixMask=(mask&(mask+1))==0;
            const bool decks=seed==0&&!yuan&&((prefixMask&&mode==0)||(mask==0&&mode>=2&&mode<=4)||(mask==63&&(mode==1||mode==5||mode==6)));
            const QString name=prefix+"-"+QString::number(seed);
            if(!Save(root.absoluteFilePath(name+".json"),QJsonDocument(QJsonObject{{"lines",instructions},{"originalDeleted",oldDeleted},{"deleted",newDeleted},
                {"replacements",replacements},{"tables",tables},{"cells",cells},{"rowHeights",heights},{"continuations",continuations},{"decks",decks}}).toJson()))return 8;++cases;
            if(!decks)continue;
            for(int page=1;page<107;++page)if(page<45||page>60)plan.deletedSlides<<page;
            for(auto theme:themes){if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error)){QTextStream(stderr)<<name<<": "<<error<<endl;return 9;}++files;}
        }
    }
    CWBB invalid;ZCFZB_Item item;item.strName=names[0];item.dqm=std::numeric_limits<double>::infinity();invalid.zcfzb.vecItem.push_back(item);
    HistoricalTaxOwnersEquityData previous;previous.names<<"unchanged";PresentationTemplatePlan plan;plan.deletedSlides<<99;QString error;
    if(HistoricalTaxOwnersEquityChapter::BuildText(invalid,ehy_QT,eqylx_ybnsr,eqysx_ybqy,previous,plan,error)||error.isEmpty()||previous.names!=QStringList{"unchanged"}||plan.deletedSlides!=QVector<int>{99}||!plan.tables.isEmpty())return 10;
    QTextStream(stdout)<<"PASS "<<cases<<" owners-equity inputs and "<<files<<" native chapters"<<endl;
}
