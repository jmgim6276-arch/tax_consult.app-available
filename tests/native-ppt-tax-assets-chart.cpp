#include "historicaltaxassetschart.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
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
bool Save(const QString& name,const QByteArray& bytes){QFile file(name);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();}
int CheckPaintedBounds(const QDir& root)
{
    int count=0;
    for(const QString& name:root.entryList({"case-*"},QDir::Dirs|QDir::NoDotAndDotDot))
    {
        QDir directory(root.absoluteFilePath(name));QFile input(directory.absoluteFilePath("native.json"));if(!input.open(QIODevice::ReadOnly))return 21;
        const auto model=QJsonDocument::fromJson(input.readAll()).object();HistoricalTaxAssetsChartData data;data.visible=true;
        auto& chart=data.chart;chart.size=QSize(700,600);chart.dark=model["theme"].toInt()==7;chart.lines=model["line"].toBool();
        chart.yAxisTitle=model["axisTitle"].toString();data.labelOffsetX=model["labelOffsetX"].toDouble();chart.labelOffsetPoints=model["labelOffsetPoints"].toDouble();
        for(auto item:model["categories"].toArray())chart.categories<<item.toString();
        for(auto item:model["labelOffsetsData"].toArray())chart.labelOffsetsData<<item.toDouble();
        for(auto item:model["series"].toArray())
        {
            const auto value=item.toObject();PresentationChartSeries series;
            for(auto v:value["values"].toArray())series.values<<v.toDouble();
            for(auto v:value["colors"].toArray())series.colors<<QColor(v.toString());
            for(auto v:value["labels"].toArray())series.labels<<v.toString();chart.series<<series;
        }
        QString error;QByteArray png;QVector<QRectF> boxes;
        if(!HistoricalTaxAssetsChart::Render(data,png,error,nullptr,&boxes))return 22;
        QFile prior(directory.absoluteFilePath("report/pic/native.png"));if(!prior.open(QIODevice::ReadOnly)||prior.readAll()!=png)return 23;
        QJsonArray findings;
        for(int i=0;i<boxes.size();++i)for(int j=i+1;j<boxes.size();++j)
        {
            const QRectF overlap=boxes[i].intersected(boxes[j]);
            if(overlap.width()>2&&overlap.height()>2)findings.append(QJsonObject{{"kind","amount"},{"first",i},{"second",j},{"width",overlap.width()},{"height",overlap.height()}});
        }
        if(!Save(directory.absoluteFilePath("native-label-bounds.json"),QJsonDocument(findings).toJson()))return 24;++count;
    }
    if(count!=240)return 25;QTextStream(stdout)<<"PASS 240 identical re-rendered PNGs; recorded actual native painted label intersections"<<endl;return 0;
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3&&app.arguments().size()!=4)return 1;
    const bool guards=app.arguments().size()==4&&app.arguments()[3]=="--guards-only";
    const bool bounds=app.arguments().size()==4&&app.arguments()[3]=="--bounds-only";
    if(app.arguments().size()==4&&!guards&&!bounds)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    if(bounds)return CheckPaintedBounds(root);
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList names={"存货","固定资产","无形资产","递延所得税资产","长期股权投资","交易性金融资产","以公允价值计量且其变动计入当期损益的金融资产","债权投资","其他债权投资","其他权益工具投资","衍生金融资产","应收股利","应收利息","其他非流动金融资产","可供出售金融资产"};
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0;
    if(!guards)for(int count:{1,2,5,6,10,15})for(int mode=0;mode<4;++mode)for(bool lines:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3-%4").arg(count).arg(mode).arg(lines?1:0).arg(theme));
        QDir().mkpath(directory+"/report/pic");CWBB report;const bool yuan=mode%2;const double factor=yuan?10000:1;
        report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        report.zcfzb.strQCName=mode%2?QStringLiteral("年初余额"):QStringLiteral("期初金额");report.zcfzb.strQMName=mode%2?QStringLiteral("期末余额"):QStringLiteral("期末金额");
        for(int i=0;i<count;++i)
        {
            ZCFZB_Item item;item.strName=names[i];
            item.dqc=(mode==0?10.12+i*2.33:mode==1?100+i*200:mode==2?100:-.001)*factor;
            item.dqm=(mode==0?11.23+i*3.44:mode==1?-90-i*300:mode==2?200:.001)*factor;
            report.zcfzb.vecItem.push_back(item);
        }
        report.lrb.dyysr_bq=1000*factor;report.lrb.dyysr_sq=900*factor;report.lrb.djlr_bq=100*factor;
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);QString error,script,program;std::vector<QStringList> originalTable;
        for(int attempt=0;attempt<2;++attempt)
        {
            const QString run=directory+QString("/attempt-%1").arg(attempt);QDir().mkpath(run+"/report/pic");LegacyPptRuntime::Begin(run);originalTable.clear();
            if(!CWTJ_DC_SW_ppt::GenZCPng(report,originalTable,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
            script=run+"/chart-1.py";QFile file(script);if(!file.open(QIODevice::ReadOnly))return 3;program=QString::fromUtf8(file.readAll());
            if(program.contains("ax.plot(")==lines)break;if(attempt==1)return 4;
        }
        QStringList palette;QRegularExpression expression(program.contains("ax.plot(")?"ax\\.plot\\([^\\n]+color=\"([^\"]+)\"":"color_[sb]q = \"([^\"]+)\"");
        auto matches=expression.globalMatch(program);while(matches.hasNext())palette<<matches.next().captured(1);if(palette.size()!=2)return 5;
        HistoricalTaxAssetsData subjects;PresentationTemplatePlan textPlan;generator.seed(count);
        if(!HistoricalTaxAssetsChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,subjects,textPlan,error))return 6;
        HistoricalTaxAssetsChartData data;QByteArray png;PresentationChartLayout layout;
        const auto kind=lines?HistoricalTaxAssetsChart::Lines:HistoricalTaxAssetsChart::Bars;
        if(!HistoricalTaxAssetsChart::Build(subjects,yuan,appearance,kind,palette,data,error)||!HistoricalTaxAssetsChart::Render(data,png,error,&layout))
        {QTextStream(stderr)<<directory<<": "<<error<<endl;return 7;}
        Save(directory+"/report/pic/native.png",png);generator.seed(count);std::vector<QString> instructions;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenZC(report,originalTable,instructions,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 8;
        generator.seed(count);PresentationTemplatePlan plan;
        if(!HistoricalTaxAssetsChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,kind,palette,plan,error)||plan.images.size()!=1||plan.images[0].png!=png)return 9;
        QJsonArray series,code,pages,ticks;for(auto line:instructions)code<<line;for(int page:deleted)pages<<page;for(double tick:layout.ticks)ticks<<tick;
        for(const auto& item:data.chart.series){QJsonArray values,colors;for(double value:item.values)values<<value;for(auto color:item.colors)colors<<color.name();
            series.append(QJsonObject{{"values",values},{"colors",colors},{"labels",QJsonArray::fromStringList(item.labels)}});}
        const auto& chart=data.chart;
        QJsonObject model{{"theme",theme},{"script",script},{"lines",code},{"deleted",pages},{"line",chart.lines},{"series",series},
            {"wideOverview",subjects.wideOverview},
            {"title",chart.title},{"axisTitle",chart.yAxisTitle},{"categories",QJsonArray::fromStringList(chart.categories)},
            {"labelOffsetX",data.labelOffsetX},{"labelOffsetPoints",chart.labelOffsetPoints},{"labelOffsetsData",QJsonArray{chart.labelOffsetsData[0],chart.labelOffsetsData[1]}},
            {"size",QJsonArray{700,600}},{"limits",QJsonArray{layout.yMinimum,layout.yMaximum}},{"ticks",ticks},{"tickLabels",QJsonArray::fromStringList(layout.tickLabels)},
            {"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}};
        Save(directory+"/native.json",QJsonDocument(model).toJson());
        for(int page=1;page<107;++page)if(page<61||page>74)plan.deletedSlides<<page;
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))return 10;
        ++cases;
    }
    HistoricalTaxAssetsData subjects;subjects.visible=true;subjects.names=QStringList{names[0]};subjects.opening<<100;subjects.ending<<200;
    subjects.periods<<QStringLiteral("期初")<<QStringLiteral("期末");
    subjects.table<<QStringList{"科目","期初","期末","变动","幅度"};QString error;HistoricalTaxAssetsChartData a,b;const auto automatic=HistoricalTaxAssetsChart::Automatic;
    if(!HistoricalTaxAssetsChart::Build(subjects,false,etheme_ppt_dark,automatic,{},a,error)||
       !HistoricalTaxAssetsChart::Build(subjects,false,etheme_ppt_dark,automatic,{},b,error)||a.chart.lines==b.chart.lines)return 11;
    CWBB empty;PresentationTemplatePlan plan;
    if(!HistoricalTaxAssetsChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||plan.deletedSlides.size()!=14||!plan.images.isEmpty())return 14;
    ZCFZB_Item invalid;invalid.strName=names[0];invalid.dqm=std::numeric_limits<double>::infinity();empty.zcfzb.vecItem.push_back(invalid);
    if(HistoricalTaxAssetsChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||error.isEmpty()||plan.deletedSlides.size()!=14)return 15;
    HistoricalTaxAssetsChartData malformed;QByteArray old("unchanged");
    if(HistoricalTaxAssetsChart::Render(malformed,old,error)||old!="unchanged"||error.isEmpty())return 16;
    QTextStream(stdout)<<"PASS "<<cases<<" asset chart chapters; single-subject alternation, empty and failure guards"<<endl;
}
