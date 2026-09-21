#define main IncomeCostOracleMain
#include "native-ppt-tax-income-cost.cpp"
#undef main
#include "historicaltaxassetschapter.h"
#include "assetdetailpagination.h"
#include <QBuffer>
#include <QImage>
int main(int argc,char** argv)
{
    QApplication app(argc,argv);
    if(app.arguments().size()==2&&app.arguments()[1]=="--pagination-guards")
    {
        QVector<QVector<QStringList>> pages;pages<<QVector<QStringList>{QStringList{"previous"}};const auto previous=pages;
        QString error;QVector<QStringList> rows{QStringList{"wrong-column-count"}};
        if(AssetDetailPagination::Build(rows,pages,error)||pages!=previous||error.isEmpty())return 12;
        rows={QStringList{"asset","1","2","100%",QString(50000,QChar(0x8d22))}};
        if(AssetDetailPagination::Build(rows,pages,error)||pages!=previous||error.isEmpty())return 13;
        rows.clear();if(AssetDetailPagination::Build(rows,pages,error)||pages!=previous||error.isEmpty())return 14;
        QTextStream(stdout)<<"PASS malformed, empty and oversized asset detail guards preserve the prior page plan"<<endl;return 0;
    }
    if(app.arguments().size()!=3)return 1;QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList names={"存货","固定资产","无形资产","递延所得税资产","长期股权投资","交易性金融资产","以公允价值计量且其变动计入当期损益的金融资产",
        "债权投资","其他债权投资","其他权益工具投资","衍生金融资产","应收股利","应收利息","其他非流动金融资产","可供出售金融资产"};
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0,files=0;
    for(int count=0;count<=15;++count)for(int mode=0;mode<10;++mode)for(bool yuan:{false,true})for(int seed=0;seed<4;++seed)
    {
        CWBB report;const double factor=yuan?10000:1;report.zcfzb.strDW=report.lrb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        report.zcfzb.strQCName=QStringLiteral("年初余额");report.zcfzb.strQMName=QStringLiteral("期末余额");
        report.lrb.dyysr_bq=report.lrb.dyysr_sq=(mode==9?0:1000)*factor;report.lrb.dyycb_bq=report.lrb.dyycb_sq=700*factor;report.lrb.djlr_bq=100*factor;
        for(int i=0;i<count;++i)
        {
            if(mode==6&&i!=count-1)continue;ZCFZB_Item item;item.strName=names[i];item.dqc=(mode==2?0:10*(i+1))*factor;item.dqm=(mode==3?0:mode==4?10:20)*(i+1)*factor;
            if(mode==1){item.dqc=-item.dqc;item.dqm=-item.dqm;}
            if(i==1&&(mode==5||mode==7||mode==8))item.strName=mode==5?QStringLiteral("固定资产账面价值"):mode==7?QStringLiteral("固定资产合计"):QStringLiteral("固定资产净额");
            report.zcfzb.vecItem.push_back(item);
            if(i==1&&mode==5){ZCFZB_Item fallback;fallback.strName=QStringLiteral("固定资产净额");fallback.dqc=999*factor;fallback.dqm=777*factor;report.zcfzb.vecItem.push_back(fallback);}
        }
        const QString name=QString("case-%1-%2-%3-%4").arg(count).arg(mode).arg(yuan?1:0).arg(seed);const QString path=root.absoluteFilePath(name);
        QDir().mkpath(path+"/report/pic");LegacyPptRuntime::Begin(path);generator.seed(seed);QString error;std::vector<QStringList> original;
        const auto industry=static_cast<ENUM_CWTJ_HY>(seed%10);const auto taxpayer=static_cast<ENUM_CWBB_QYLX>(seed%2);
        if(!CWTJ_DC_SW_ppt::GenZCPng(report,original,error,industry,etheme_ppt_commercial,taxpayer,eqysx_ybqy,edq_sq))return 2;
        const auto overview=original;std::vector<QString> lines;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenZC(report,original,lines,deleted,error,industry,etheme_ppt_commercial,taxpayer,eqysx_ybqy,edq_sq))return 3;
        generator.seed(seed);HistoricalTaxAssetsData data;PresentationTemplatePlan plan;
        if(!HistoricalTaxAssetsChapter::BuildText(report,industry,taxpayer,eqysx_ybqy,data,plan,error)){QTextStream(stderr)<<name<<": "<<error<<endl;return 4;}
        if(int(overview.size())!=data.table.size())return 5;for(int i=0;i<int(overview.size());++i)if(overview[i]!=data.table[i])return 6;
        QJsonArray instructions,oldDeleted,newDeleted,replacements,tables,continuations,cells,heights;
        for(auto line:lines)instructions<<line;for(int page:deleted)oldDeleted<<page;for(int page:plan.deletedSlides)newDeleted<<page;
        for(const auto& item:plan.replacements)replacements.append(QJsonObject{{"slide",item.slide},{"values",Values(item.values)}});
        for(const auto& item:plan.tables){QJsonArray rows;for(const auto& row:item.rows)rows<<QJsonArray::fromStringList(row);tables.append(QJsonObject{{"slide",item.slide},{"rows",rows}});}
        for(const auto& item:plan.cells)cells.append(QJsonObject{{"slide",item.slide},{"table",item.table},{"row",item.row},{"column",item.column},{"text",item.text},{"color",item.fallbackColor}});
        for(const auto& item:plan.rowHeights)heights.append(QJsonObject{{"slide",item.slide},{"height",double(item.height)}});
        for(const auto& item:plan.continuations){QJsonObject entry{{"source",item.sourceSlide},{"after",item.afterSlide},{"values",Values(item.values)}};
            if(!item.tables.isEmpty()){QJsonArray rows;for(const auto& row:item.tables[0].rows)rows<<QJsonArray::fromStringList(row);entry["rows"]=rows;}continuations.append(entry);}
        const bool decks=seed==0&&!yuan&&((mode==0&&QSet<int>{0,1,4,5,6,8,9,10,11,15}.contains(count))||
            (count==2&&(mode==5||mode==7||mode==8))||(count==15&&(mode==1||mode==6||mode==9)));
        Save(root.absoluteFilePath(name+".json"),QJsonDocument(QJsonObject{{"success",true},{"lines",instructions},{"originalDeleted",oldDeleted},{"deleted",newDeleted},
            {"replacements",replacements},{"tables",tables},{"cells",cells},{"rowHeights",heights},{"continuations",continuations},{"decks",decks}}).toJson());++cases;
        if(decks){for(int page=1;page<107;++page)if(page<61||page>74)plan.deletedSlides<<page;
            for(auto theme:themes){if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error))return 7;++files;}
            if(count==15&&mode==0){QImage marker(20,20,QImage::Format_RGB32);marker.fill(Qt::blue);QByteArray png;QBuffer buffer(&png);buffer.open(QIODevice::WriteOnly);marker.save(&buffer,"PNG");
                Save(root.absoluteFilePath("continuation-marker.png"),png);PresentationTemplateImage image;image.slide=61;image.png=png;image.name="continuation-marker";
                image.x=500000;image.y=1800000;image.width=image.height=500000;plan.images<<image;
                for(auto theme:themes)if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath("image-"+theme+"-native.pptx"),plan,error))return 9;
            }}
    }
    CWBB invalid;ZCFZB_Item bad;bad.strName=names[0];bad.dqm=std::numeric_limits<double>::infinity();invalid.zcfzb.vecItem.push_back(bad);
    HistoricalTaxAssetsData old;old.names<<"unchanged";PresentationTemplatePlan plan;plan.deletedSlides<<99;QString error;
    if(HistoricalTaxAssetsChapter::BuildText(invalid,ehy_QT,eqylx_ybnsr,eqysx_ybqy,old,plan,error)||old.names!=QStringList{"unchanged"}||plan.deletedSlides!=QVector<int>{99})return 8;
    PresentationTemplatePlan broken;PresentationTemplatePlan::Continuation copy;copy.sourceSlide=copy.afterSlide=61;copy.copyEditedSource=true;
    PresentationTemplateTable badTable;badTable.replaceRows=true;badTable.rows<<QStringList{"wrong-column-count"};copy.tables<<badTable;broken.continuations<<copy;
    const QString prior=root.absoluteFilePath("failure-output.pptx");Save(prior,"previous");
    if(NativePresentationTemplate::Write(templates.absoluteFilePath("sw_commercial.pptx"),prior,broken,error)||error.isEmpty())return 10;
    QFile retained(prior);if(!retained.open(QIODevice::ReadOnly)||retained.readAll()!="previous")return 11;
    Save(root.absoluteFilePath("coverage.json"),QJsonDocument(QJsonObject{{"cases",cases},{"files",files}}).toJson());
    QTextStream(stdout)<<"PASS "<<cases<<" asset cases; "<<files<<" native chapters"<<endl;
}
