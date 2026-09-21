#define main AssetChartOracleMain
#include "native-ppt-tax-assets-chart.cpp"
#undef main
#include "historicaltaxpresentationsections.h"
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList names={"存货","固定资产","无形资产","递延所得税资产","长期股权投资","交易性金融资产","以公允价值计量且其变动计入当期损益的金融资产","债权投资","其他债权投资","其他权益工具投资","衍生金融资产","应收股利","应收利息","其他非流动金融资产","可供出售金融资产"};
    const QStringList themes={"commercial","dark","red","green","white"};
    QStringList risks;for(int i=0;i<9;++i)risks<<QString("mixed-risk-%1").arg(i);
    const QString advice="mixed-advice";QStringList paragraphs=risks;paragraphs<<advice;
    const QString text=paragraphs.join(QStringLiteral("</p>\n                <p class=\"text-gray-600 text-lg\">"));int files=0;
    for(bool wide:{false,true})for(bool before:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3").arg(wide).arg(before).arg(theme));QDir().mkpath(directory+"/report/pic");
        CWBB report;report.zcfzb.strDW=QStringLiteral("万元");report.zcfzb.strQCName=QStringLiteral("期初金额");report.zcfzb.strQMName=QStringLiteral("期末金额");
        for(int i=0;i<15;++i){ZCFZB_Item item;item.strName=names[i];item.dqc=wide?10000+i*100:10+i;item.dqm=wide?-9000-i*200:20+i;report.zcfzb.vecItem.push_back(item);}
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);QString error;PresentationTemplatePlan plan;
        if(before&&!HistoricalTaxPresentationSections::RiskConclusion(text,efx_dfx,5,plan,error))return 2;
        generator.seed(15);
        if(!HistoricalTaxAssetsChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,HistoricalTaxAssetsChart::Bars,{"#1258aa","#ea6534"},plan,error))return 3;
        if(!before&&!HistoricalTaxPresentationSections::RiskConclusion(text,efx_dfx,5,plan,error))return 2;
        for(int page=1;page<107;++page)if((page<5||page>13)&&(page<61||page>74))plan.deletedSlides<<page;
        QVector<PresentationTemplateImage> pictures=plan.images;for(const auto& page:plan.continuations)pictures+=page.images;
        if(pictures.size()!=3)return 4;for(const auto& picture:pictures)if(!Save(directory+"/report/pic/"+picture.name,picture.png))return 5;
        const QString source=templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx");
        if(!NativePresentationTemplate::Write(source,directory+"/native.pptx",plan,error))return 6;
        LegacyPptRuntime::Begin(directory);std::vector<QStringList> table;std::vector<QString> lines;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenZCPng(report,table,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 7;
        const auto overview=table; // GenZC reuses the vector for subsequent detail tables.
        if(before)CWTJ_Base_ppt::FXCL("mixed",text,efx_dfx,5,lines,deleted);
        generator.seed(15);if(!CWTJ_DC_SW_ppt::GenZC(report,table,lines,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 8;
        if(!before)CWTJ_Base_ppt::FXCL("mixed",text,efx_dfx,5,lines,deleted);
        QJsonArray code,removed,rows;for(const auto& line:lines)code<<line;for(int page:deleted)removed<<page;
        for(int i=1;i<int(overview.size());++i)rows.append(QJsonArray::fromStringList(overview[i]));
        Save(directory+"/model.json",QJsonDocument(QJsonObject{{"theme",theme},{"wide",wide},{"lines",code},{"deleted",removed},{"rows",rows},{"risks",QJsonArray::fromStringList(risks)},{"advice",advice}}).toJson());
        for(int kind=0;kind<2;++kind)
        {
            auto broken=plan;for(auto& page:broken.continuations)if(!page.images.isEmpty())
            {if(kind)page.images[0].width=0;else page.images[0].png="invalid-png";break;}
            const QString output=directory+"/failure.pptx";Save(output,"previous");
            if(NativePresentationTemplate::Write(source,output,broken,error)||error.isEmpty())return 9;
            QFile prior(output);if(!prior.open(QIODevice::ReadOnly)||prior.readAll()!="previous")return 10;
        }
        ++files;
    }
    QTextStream(stdout)<<"PASS "<<files<<" grouped-asset/mixed-risk packages and 40 image failure preservation checks"<<endl;
}
