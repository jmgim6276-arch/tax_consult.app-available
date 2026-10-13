#define main AssetChartOracleMain
#include "native-ppt-tax-assets-chart.cpp"
#undef main
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList names={"存货","固定资产","无形资产","递延所得税资产","长期股权投资","交易性金融资产","以公允价值计量且其变动计入当期损益的金融资产","债权投资","其他债权投资","其他权益工具投资","衍生金融资产","应收股利","应收利息","其他非流动金融资产","可供出售金融资产"};
    const QStringList themes={"commercial","dark","red","green","white"};int files=0;
    for(int sign:{-1,1})
    {
        const QString directory=root.absoluteFilePath(sign>0?"positive":"negative");QDir().mkpath(directory+"/report/pic");
        CWBB report;report.zcfzb.strDW="万元";report.zcfzb.strQCName="年初余额";report.zcfzb.strQMName="期末余额";
        for(int i=0;i<names.size();++i){ZCFZB_Item item;item.strName=names[i];item.dqc=-sign*999999999999.99;item.dqm=sign*999999999999.99;report.zcfzb.vecItem.push_back(item);}
        LegacyPptRuntime::Begin(directory);QString error;std::vector<QStringList> old;std::vector<QString> code;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenZCPng(report,old,error,ehy_QT,etheme_ppt_commercial,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
        generator.seed(7);if(!CWTJ_DC_SW_ppt::GenZC(report,old,code,deleted,error,ehy_QT,etheme_ppt_commercial,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 3;
        HistoricalTaxAssetsData data;PresentationTemplatePlan plan;generator.seed(7);
        if(!HistoricalTaxAssetsChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,data,plan,error)||!data.wideOverview)return 4;
        QJsonArray instructions,pages,rows;for(auto line:code)instructions<<line;for(int page:deleted)pages<<page;
        for(const auto& row:data.table.mid(1))rows<<QJsonArray::fromStringList(row);
        Save(directory+"/model.json",QJsonDocument(QJsonObject{{"lines",instructions},{"deleted",pages},{"rows",rows}}).toJson());
        for(int page=1;page<107;++page)if(page<61||page>74)plan.deletedSlides<<page;
        for(const auto& theme:themes){if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+theme+".pptx"),directory+"/"+theme+"-native.pptx",plan,error)){QTextStream(stderr)<<error<<endl;return 5;}++files;}
    }
    const QString prior=root.absoluteFilePath("failure-output.pptx");Save(prior,"previous");
    for(int kind=0;kind<3;++kind)
    {
        PresentationTemplatePlan plan;PresentationTemplateShapeEdit edit;edit.slide=61;edit.shapeId=kind==0?9999:8;edit.width=kind==1?0:100;plan.shapeEdits<<edit;
        if(kind==2){PresentationTemplateTable table;table.slide=61;table.columnWidths={0,1,2,3,4};plan.tables<<table;}
        QString error;if(NativePresentationTemplate::Write(templates.absoluteFilePath("sw_dark.pptx"),prior,plan,error)||error.isEmpty())return 6;
        QFile old(prior);if(!old.open(QIODevice::ReadOnly)||old.readAll()!="previous")return 7;
    }
    QTextStream(stdout)<<"PASS "<<files<<" large-amount text chapters and atomic shape/column failures"<<endl;
}
