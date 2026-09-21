#include "historicaltaxratechart.h"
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
#include <random>
#include <limits>
QDateTime g_timeStart=QDateTime::currentDateTime();
static std::mt19937 generator;
int TaxRateOracleRandom(int maximum){return std::uniform_int_distribution<int>(0,maximum)(generator);}
bool Save(const QString& path,const QByteArray& bytes){QFile file(path);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();}

int Defaults(const QDir& root)
{
    int count=0;QString error;
    for(const QString& name:root.entryList({"case-*"},QDir::Dirs|QDir::NoDotAndDotDot))for(int kind=0;kind<3;++kind)
    {
        const QString stem=root.absoluteFilePath(name+QString("/native-%1").arg(kind));QFile file(stem+".json");
        if(!file.open(QIODevice::ReadOnly))return 31;const QJsonObject data=QJsonDocument::fromJson(file.readAll()).object();
        PresentationCartesianChart chart;chart.lines=data["lines"].toBool();chart.dark=data["dark"].toBool();
        chart.size=QSize(data["width"].toInt(),data["height"].toInt());chart.title=data["title"].toString();
        for(auto value:data["categories"].toArray())chart.categories<<value.toString();
        chart.labelOffsetPoints=data["labelOffsetPoints"].toDouble();for(auto value:data["labelOffsetsData"].toArray())chart.labelOffsetsData<<value.toDouble();
        for(auto value:data["series"].toArray())
        {
            const auto record=value.toObject();PresentationChartSeries series;series.name=record["name"].toString();
            for(auto n:record["values"].toArray())series.values<<n.toDouble();
            for(auto n:record["colors"].toArray())series.colors<<QColor(n.toString());
            for(auto n:record["labels"].toArray())series.labels<<n.toString();chart.series<<series;
        }
        QByteArray png;QFile expected(stem+".png");if(!expected.open(QIODevice::ReadOnly))return 32;
        if(!HistoricalPresentationCharts::Render(chart,png,error)||png!=expected.readAll())
        {QTextStream(stderr)<<"Default financial raster changed: "<<stem<<" "<<error<<endl;return 33;}++count;
    }
    if(count!=90)return 34;QTextStream(stdout)<<"PASS 90 byte-identical financial chart PNGs with default renderer options"<<endl;return 0;
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    if(app.arguments()[1]=="--financial-defaults")return Defaults(QDir(app.arguments()[2]));
    const QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());int count=0;
    const QStringList themes={"commercial","dark","red","green","white"};
    for(int variant=0;variant<7;++variant)for(bool hasVat:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3").arg(variant).arg(hasVat?4:3).arg(theme));
        if(!QDir().mkpath(directory+"/report/pic"))return 2;
        CWBB report;auto& income=report.lrb;income.bHaveCSWHJSS=hasVat;income.bSQIsBNLJ=variant%2;
        income.strBQName=QStringLiteral("本期金额");income.strSQName=QStringLiteral("本年累计金额");
        income.dyysr_bq=100;income.dyysr_sq=200;
        income.dyycb_bq=variant==1?100:variant==2?130:variant==3?0:variant==4?99.99:variant==6?100.00001:70;income.dyycb_sq=income.dyycb_bq*2;
        income.dsdsfy_bq=variant==1?0:variant==2?-2:variant==6?-.00001:2.5;income.dsdsfy_sq=income.dsdsfy_bq*2;
        income.dxsfy_bq=variant==1?0:variant==5?150:variant==6?-.00001:4;income.dxsfy_sq=income.dxsfy_bq*2;
        income.dcswhjss_bq=variant==1?0:.07;income.dcswhjss_sq=income.dcswhjss_bq*2;
        bool vat=false;double margin=0,vatRate=0,tax=0,expense=0;QString error;
        LegacyPptRuntime::Begin(directory);const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        if(!CWTJ_DC_SW_ppt::GenSFLPng(report,vat,margin,vatRate,tax,expense,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 3;
        std::vector<QString> original;std::vector<int> deleted;generator.seed(variant);
        if(!CWTJ_DC_SW_ppt::GenSFL(report,vat,margin,vatRate,tax,expense,original,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 4;
        generator.seed(variant);HistoricalTaxRates rates;PresentationTemplatePlan plan;
        if(!HistoricalTaxRateChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,edq_sq,rates,plan,error))return 5;
        QFile source(directory+"/chart-1.py");if(!source.open(QIODevice::ReadOnly))return 6;
        const QString program=QString::fromUtf8(source.readAll());const int start=program.indexOf("    colors1 = [");
        const QString paletteLine=program.mid(start,program.indexOf('\n',start)-start);QStringList palette;
        auto matches=QRegularExpression("\\(([0-9.]+), ([0-9.]+), ([0-9.]+), 1\\)").globalMatch(paletteLine);
        while(matches.hasNext())
        {
            auto match=matches.next();
            // The original DSL rounds RGB to three decimals. Reconstruct its
            // 8-bit palette directly, avoiding Qt 5.9's 16-bit fromRgbF/name path.
            palette<<QColor(qRound(match.captured(1).toDouble()*255),qRound(match.captured(2).toDouble()*255),qRound(match.captured(3).toDouble()*255)).name();
        }
        if(palette.size()==3)palette<<"#000000";if(palette.size()!=4)return 7;
        PresentationCartesianChart chart;PresentationChartLayout layout;QByteArray png;
        if(!HistoricalTaxRateChart::Build(rates,ehy_QT,appearance,palette,chart,error)
                ||!HistoricalPresentationCharts::Render(chart,png,error,&layout)||!HistoricalTaxRateChart::Append(rates,png,plan,error))
        {QTextStream(stderr)<<error<<endl;return 8;}
        if(!Save(directory+"/report/pic/native.png",png))return 9;
        QJsonArray series,instructions,deletions;for(auto line:original)instructions.append(line);for(int page:deleted)deletions.append(page);
        for(auto item:chart.series)
        {
            QJsonArray values,colors,alpha;for(double value:item.values)values.append(value);
            for(auto color:item.colors){colors.append(color.name());alpha.append(color.alphaF());}
            series.append(QJsonObject{{"values",values},{"colors",colors},{"alpha",alpha},{"labels",QJsonArray::fromStringList(item.labels)}});
        }
        QJsonObject model{{"theme",theme},{"title",chart.title},{"ylabel",chart.yAxisTitle},{"categories",QJsonArray::fromStringList(chart.categories)},
            {"series",series},{"lines",instructions},{"deleted",deletions},{"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}},
            {"ylim",QJsonArray{layout.yMinimum,layout.yMaximum}}};
        if(!Save(directory+"/native.json",QJsonDocument(model).toJson()))return 10;
        // Exercise the actual reusable chapter seam, not only the individual helpers.
        generator.seed(variant);PresentationTemplatePlan chapter;
        if(!HistoricalTaxRateChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,edq_sq,appearance,palette,chapter,error))return 15;
        if(chapter.images.size()!=1||chapter.images[0].png!=png)return 16;
        plan=chapter;
        for(int page=14;page<107;++page)plan.deletedSlides.append(page);
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))
        {QTextStream(stderr)<<error<<endl;return 11;}++count;
    }
    HistoricalTaxRates rates;rates.visible=true;rates.margin=std::numeric_limits<double>::quiet_NaN();
    PresentationCartesianChart old;old.title="previous";QString error;
    if(HistoricalTaxRateChart::Build(rates,ehy_QT,etheme_ppt_dark,{},old,error)||old.title!="previous"||error.isEmpty())return 12;
    PresentationTemplatePlan previous;previous.deletedSlides<<99;
    if(HistoricalTaxRateChart::Append(rates,"invalid",previous,error)||!previous.images.isEmpty()||previous.deletedSlides!=QVector<int>{99})return 13;
    rates.visible=false;if(!HistoricalTaxRateChart::Append(rates,"",previous,error)||!previous.images.isEmpty())return 14;
    CWBB report;report.lrb.dyysr_bq=100;
    if(HistoricalTaxRateChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,edq_sq,etheme_ppt_dark,{"bad"},previous,error)
            ||previous.deletedSlides!=QVector<int>{99}||!previous.replacements.isEmpty()||!previous.images.isEmpty())return 17;
    report.lrb.dyysr_bq=0;
    if(!HistoricalTaxRateChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,edq_sq,etheme_ppt_dark,{},previous,error)
            ||previous.deletedSlides.size()!=14||!previous.replacements.isEmpty()||!previous.images.isEmpty())return 18;
    rates.visible=true;rates.margin=.3;
    if(!HistoricalTaxRateChart::Build(rates,ehy_QT,etheme_ppt_dark,{},old,error))return 19;
    old.labelPointSize=std::numeric_limits<double>::quiet_NaN();QByteArray sentinel="previous";
    if(HistoricalPresentationCharts::Render(old,sentinel,error)||sentinel!="previous"||error.isEmpty())return 20;
    QTextStream(stdout)<<"PASS "<<count<<" native tax-rate chart/paragraph chapter candidates"<<endl;
}
