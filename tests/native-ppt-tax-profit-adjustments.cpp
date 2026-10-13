#define main IncomeCostOracleMain
#include "native-ppt-tax-income-cost.cpp"
#undef main
#include "historicaltaxprofitadjustments.h"
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0,files=0;
    for(int mask=0;mask<128;++mask)for(int mode=0;mode<4;++mode)for(bool cumulative:{false,true})for(bool yuan:{false,true})
    {
        const int seed=(mask+mode)%4;CWBB report=Sample(1,cumulative,yuan);auto& l=report.lrb;
        double* sq[]={&l.dqtsy_sq,&l.dtzsy_sq,&l.djcktqsy_sq,&l.dgyjzbdsy_sq,&l.dxyjzss_sq,&l.dzcjzss_sq,&l.dzcczsy_sq};
        double* bq[]={&l.dqtsy_bq,&l.dtzsy_bq,&l.djcktqsy_bq,&l.dgyjzbdsy_bq,&l.dxyjzss_bq,&l.dzcjzss_bq,&l.dzcczsy_bq};
        for(int i=0;i<7;++i){const double factor=yuan?10000:1;
            *sq[i]=(mode==1?-1:1)*(10+i)*factor;*bq[i]=(mode==1?-1:1)*(20+i)*factor;
            if(mode==2){*sq[i]=i%2?99.99:100;*bq[i]=i%2?100:99.99;}
            if(mode==3){*sq[i]=0;*bq[i]=-0.001*factor;}
            if(!(mask&(1<<i))){if(cumulative)*sq[i]=0;else *bq[i]=0;}}
        const QString name=QString("case-%1-%2-%3-%4").arg(mask).arg(mode).arg(cumulative?1:0).arg(yuan?1:0);
        const QString path=root.absoluteFilePath(name);QDir().mkpath(path+"/report/pic");LegacyPptRuntime::Begin(path);
        QString error;std::vector<QStringList> original;double selected[7]={};
        const auto industry=static_cast<ENUM_CWTJ_HY>(seed);const auto taxpayer=static_cast<ENUM_CWBB_QYLX>(seed%2);
        const auto enterprise=static_cast<ENUM_CWBB_QYSX>(seed%3);
        generator.seed(seed);
        if(!CWTJ_DC_SW_ppt::GenLRCSPng(report,original,selected[0],selected[1],selected[2],selected[3],selected[4],selected[5],selected[6],error,
            industry,etheme_ppt_commercial,taxpayer,enterprise,edq_sq))return 2;
        const auto overview=original;std::vector<QString> lines;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenLRCS(report,original,selected[0],selected[1],selected[2],selected[3],selected[4],selected[5],selected[6],lines,deleted,error,
            industry,etheme_ppt_commercial,taxpayer,enterprise,edq_sq))return 3;
        generator.seed(seed);HistoricalTaxProfitAdjustmentsData data;PresentationTemplatePlan plan;
        if(!HistoricalTaxProfitAdjustments::BuildText(report,industry,taxpayer,enterprise,data,plan,error))
        {QTextStream(stderr)<<name<<": "<<error<<endl;return 4;}
        if(int(overview.size())!=data.table.size())return 5;
        for(int i=0;i<int(overview.size());++i)if(overview[i]!=data.table[i])return 6;
        QJsonArray instructions,oldDeleted,newDeleted,replacements,tables,cells,heights,continuations;
        for(auto line:lines)instructions<<line;for(int page:deleted)oldDeleted<<page;for(int page:plan.deletedSlides)newDeleted<<page;
        for(const auto& item:plan.replacements)replacements.append(QJsonObject{{"slide",item.slide},{"values",Values(item.values)}});
        for(const auto& item:plan.tables){QJsonArray rows;for(const auto& row:item.rows)rows<<QJsonArray::fromStringList(row);tables.append(QJsonObject{{"slide",item.slide},{"rows",rows},{"containPunctuation",item.containPunctuation}});}
        for(const auto& item:plan.cells)cells.append(QJsonObject{{"slide",item.slide},{"table",item.table},{"row",item.row},{"column",item.column},{"text",item.text},{"color",item.fallbackColor}});
        for(const auto& item:plan.rowHeights)heights.append(QJsonObject{{"slide",item.slide},{"height",double(item.height)}});
        for(const auto& item:plan.continuations)continuations.append(QJsonObject{{"source",item.sourceSlide},{"after",item.afterSlide},{"values",Values(item.values)}});
        const bool decks=!yuan&&((mode==0&&QSet<int>{0,1,7,15,63,127}.contains(mask))||(mask==127&&(mode==1||mode==2)));
        Save(root.absoluteFilePath(name+".json"),QJsonDocument(QJsonObject{{"success",true},{"lines",instructions},{"originalDeleted",oldDeleted},{"deleted",newDeleted},
            {"replacements",replacements},{"tables",tables},{"cells",cells},{"rowHeights",heights},{"continuations",continuations},{"decks",decks}}).toJson());++cases;
        if(decks){for(int page=1;page<107;++page)if(page<88||page>100)plan.deletedSlides<<page;
            for(auto theme:themes){if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),root.absoluteFilePath(name+"-"+theme+"-native.pptx"),plan,error))
                {QTextStream(stderr)<<error<<endl;return 7;}++files;}}
    }
    for(double invalid:{std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()})
    {
        CWBB report;report.lrb.dqtsy_bq=invalid;HistoricalTaxProfitAdjustmentsData data;data.names<<"previous";
        PresentationTemplatePlan plan;plan.deletedSlides<<5;QString error;
        if(HistoricalTaxProfitAdjustments::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,data,plan,error)||error.isEmpty()||data.names!=QStringList{"previous"}||plan.deletedSlides!=QVector<int>{5})return 8;
    }
    Save(root.absoluteFilePath("coverage.json"),QJsonDocument(QJsonObject{{"cases",cases},{"files",files}}).toJson());
    QTextStream(stdout)<<"PASS "<<cases<<" profit adjustment cases; "<<files<<" native text chapters"<<endl;
}
