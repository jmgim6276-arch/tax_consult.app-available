#include "historicaltaxpayablechart.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTextStream>
#include <limits>
#include <random>
QDateTime g_timeStart=QDateTime::currentDateTime();
static std::mt19937 generator;
int TaxRateOracleRandom(int maximum){return std::uniform_int_distribution<int>(0,maximum)(generator);}
bool Save(const QString& path,const QByteArray& bytes){QFile f(path);return f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size();}
QJsonObject Model(const PresentationCartesianChart& panel,const PresentationChartLayout& layout)
{
    QJsonArray series;
    for(const auto& item:panel.series)
    {
        QJsonArray values,colors;for(double value:item.values)values<<value;for(auto color:item.colors)colors<<color.name();
        series.append(QJsonObject{{"name",item.name},{"values",values},{"colors",colors},{"labels",QJsonArray::fromStringList(item.labels)}});
    }
    return QJsonObject{{"title",panel.title},{"ylabel",panel.yAxisTitle},{"categories",QJsonArray::fromStringList(panel.categories)},
        {"series",series},{"ylim",QJsonArray{layout.yMinimum,layout.yMaximum}},
        {"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}};
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());
    QStringList themes{"commercial","dark","red","green","white"};int cases=0;
    for(int variant=0;variant<8;++variant)for(bool cumulative:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3").arg(variant).arg(cumulative?1:0).arg(theme));
        if(!QDir().mkpath(directory+"/report/pic"))return 2;
        CWBB report;auto& income=report.lrb;report.zcfzb.strDW=income.strDW=variant%2?QStringLiteral("万元"):QStringLiteral("元");
        report.zcfzb.strQCName=QStringLiteral("期初金额");report.zcfzb.strQMName=QStringLiteral("期末金额");
        income.strSQName=cumulative?QStringLiteral("本年累计金额"):QStringLiteral("上期金额");income.strBQName=QStringLiteral("本期金额");income.bSQIsBNLJ=cumulative;
        ZCFZB_Item item;item.strName=variant==5?QStringLiteral("应交税金"):QStringLiteral("应交税费");
        item.dqc=variant==0?0:variant==1?-100:variant==2?-.01:100;item.dqm=variant==3?0:variant==4?99.99:10000;
        if(variant==6){item.dqc=-100;item.dqm=-50;}
        if(variant==7){report.zcfzb.strDW=income.strDW=QStringLiteral("元");item.dqc=100;item.dqm=100.01;}
        report.zcfzb.vecItem.push_back(item);
        income.dyysr_bq=variant==0?0:variant==2?-.01:10000;income.dyysr_sq=variant==0?0:8000;
        income.dsjjfj_bq=variant==2?-.01:variant==4?99.99:500;income.dsjjfj_sq=variant==0?0:200;
        income.dsdsfy_bq=variant==1?-100:100;income.dsdsfy_sq=variant==0?0:50;
        if(variant==6){income.dyysr_bq=-10000;income.dyysr_sq=-8000;income.dsjjfj_bq=-500;income.dsjjfj_sq=-200;income.dsdsfy_bq=-100;income.dsdsfy_sq=-50;}
        if(variant==7){income.dsdsfy_sq=100;income.dsdsfy_bq=100.01;}
        QString error;LegacyPptRuntime::Begin(directory);const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        if(!CWTJ_DC_SW_ppt::GenYJSFPng(report,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 3;
        QFile source(directory+"/chart-1.py");if(!source.open(QIODevice::ReadOnly))return 4;
        const QString program=QString::fromUtf8(source.readAll());QStringList palette;
        for(const QString& name:QStringList{"yjsfqc_COLOR","yjsfqm_COLOR","yjsf_cs_sq_COLOR","yjsf_cs_bq_COLOR"})
        {auto match=QRegularExpression(name+" = \"([^\"]+)\"").match(program);if(!match.hasMatch())return 5;palette<<match.captured(1);}
        HistoricalTaxPayableChartData data;QVector<PresentationChartLayout> geometry;QByteArray png;
        if(!HistoricalTaxPayableChart::Build(report,appearance,palette,data,error)||!HistoricalTaxPayableChart::Render(data,png,error,&geometry))
        {QTextStream(stderr)<<error<<endl;return 6;}
        if(!Save(directory+"/report/pic/native.png",png))return 7;
        generator.seed(variant);std::vector<QString> lines;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenYJSF(report,lines,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 8;
        QJsonArray instructions,deletions;for(auto line:lines)instructions<<line;for(int page:deleted)deletions<<page;
        QJsonObject model{{"theme",theme},{"panels",QJsonArray{Model(data.payable,geometry[0]),Model(data.income,geometry[1])}},
                          {"lines",instructions},{"deleted",deletions}};
        if(!Save(directory+"/native.json",QJsonDocument(model).toJson()))return 9;
        generator.seed(variant);PresentationTemplatePlan plan;
        if(!HistoricalTaxPayableChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,palette,plan,error)||plan.images.size()!=1||plan.images[0].png!=png)return 10;
        for(int page=1;page<107;++page)if(page<75||page>87)plan.deletedSlides<<page;
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))return 11;
        ++cases;
    }
    CWBB empty;QString error;PresentationTemplatePlan plan;
    if(!HistoricalTaxPayableChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,{},plan,error)||plan.deletedSlides.size()!=13||!plan.images.isEmpty())return 12;
    ZCFZB_Item invalid;invalid.strName=QStringLiteral("应交税费");invalid.dqm=std::numeric_limits<double>::quiet_NaN();empty.zcfzb.vecItem.push_back(invalid);
    if(HistoricalTaxPayableChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,{},plan,error)||error.isEmpty()||plan.deletedSlides.size()!=13||!plan.images.isEmpty())return 13;
    empty.zcfzb.vecItem[0].dqm=100;
    if(HistoricalTaxPayableChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,{"invalid"},plan,error)||error.isEmpty()||plan.deletedSlides.size()!=13||!plan.images.isEmpty())return 14;
    HistoricalTaxPayableChartData malformed;malformed.visible=true;QByteArray previous("unchanged");QVector<PresentationChartLayout> layouts(1);
    if(HistoricalTaxPayableChart::Render(malformed,previous,error,&layouts)||error.isEmpty()||previous!="unchanged"||layouts.size()!=1)return 15;
    QTextStream(stdout)<<"PASS "<<cases<<" native payable chart chapters and failure/empty guards"<<endl;
}
