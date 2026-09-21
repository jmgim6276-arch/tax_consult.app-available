#include "historicaltaxprofitchart.h"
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
QJsonObject Model(const HistoricalTaxProfitChartData& data,const PresentationChartLayout& layout,const QString& script,const QString& png)
{
    const auto& chart=data.chart;QJsonArray series,ticks;for(double tick:layout.ticks)ticks<<tick;
    for(const auto& item:chart.series){QJsonArray values,colors;for(double value:item.values)values<<value;for(auto color:item.colors)colors<<color.name();
        series.append(QJsonObject{{"values",values},{"colors",colors},{"labels",QJsonArray::fromStringList(item.labels)}});}
    return QJsonObject{{"script",script},{"png",png},{"line",chart.lines},{"series",series},{"dark",chart.dark},
        {"title",chart.title},{"axisTitle",chart.yAxisTitle},{"categories",QJsonArray::fromStringList(chart.categories)},
        {"labelOffsetX",data.labelOffsetX},{"labelOffsetPoints",chart.labelOffsetPoints},{"labelOffsetsData",QJsonArray{chart.labelOffsetsData[0],chart.labelOffsetsData[1]}},
        {"size",QJsonArray{chart.size.width(),chart.size.height()}},{"limits",QJsonArray{layout.yMinimum,layout.yMaximum}},{"ticks",ticks},{"tickLabels",QJsonArray::fromStringList(layout.tickLabels)},
        {"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}};
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3&&app.arguments().size()!=4)return 1;
    const bool negativeOnly=app.arguments().size()==4&&app.arguments()[3]=="--negative-only";
    if(app.arguments().size()==4&&!negativeOnly)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0;
    for(int count:{1,2,3,5,7})for(int mode=0;mode<4;++mode)for(bool cumulative:{false,true})for(bool lines:{false,true})for(int theme=6;theme<=10;++theme)
    {
        if(lines&&count<3)continue;
        if(negativeOnly&&(!cumulative||mode!=1))continue;
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3-%4-%5").arg(count).arg(mode).arg(cumulative?1:0).arg(lines?1:0).arg(theme));
        QDir().mkpath(directory+"/report/pic");CWBB report;auto& l=report.lrb;const bool yuan=mode%2;const double factor=yuan?10000:1;
        l.strDW=report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");l.bSQIsBNLJ=cumulative;
        l.strSQName=cumulative?QStringLiteral("本年累计金额"):QStringLiteral("上年同期金额");l.strBQName=QStringLiteral("本期金额");
        l.dyysr_bq=l.dyysr_sq=1000*factor;l.djlr_bq=l.djlr_sq=100*factor;
        double* sq[]={&l.dqtsy_sq,&l.dtzsy_sq,&l.djcktqsy_sq,&l.dgyjzbdsy_sq,&l.dxyjzss_sq,&l.dzcjzss_sq,&l.dzcczsy_sq};
        double* bq[]={&l.dqtsy_bq,&l.dtzsy_bq,&l.djcktqsy_bq,&l.dgyjzbdsy_bq,&l.dxyjzss_bq,&l.dzcjzss_bq,&l.dzcczsy_bq};
        for(int i=0;i<count;++i){*sq[i]=(mode==0?10.12+i*2.33:mode==1?(cumulative?-100-i*200:100+i*200):mode==2?100:-.001)*factor;
            *bq[i]=(mode==0?11.23+i*3.44:mode==1?-90-i*300:mode==2?200:.001)*factor;}
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);QString error,script,program;std::vector<QStringList> originalTable;double selected[7]={};
        for(int attempt=0;attempt<2;++attempt)
        {
            const QString run=directory+QString("/attempt-%1").arg(attempt);QDir().mkpath(run+"/report/pic");LegacyPptRuntime::Begin(run);originalTable.clear();
            if(!CWTJ_DC_SW_ppt::GenLRCSPng(report,originalTable,selected[0],selected[1],selected[2],selected[3],selected[4],selected[5],selected[6],error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
            script=run+"/chart-1.py";QFile file(script);if(!file.open(QIODevice::ReadOnly))return 3;program=QString::fromUtf8(file.readAll());
            if(program.contains("ax.plot(")==lines)break;if(attempt==1)return 4;
        }
        QStringList palette{"#123456","#654321","#112233","#332211"},actual;
        QRegularExpression expression(lines?"ax\\.plot\\([^\\n]+color=\"([^\"]+)\"":"color_[sb]q = \"([^\"]+)\"");
        auto matches=expression.globalMatch(program);while(matches.hasNext())actual<<matches.next().captured(1);
        if(actual.size()!=(lines&&cumulative?1:2))return 5;for(int i=0;i<actual.size();++i)palette[(lines?2:0)+i]=actual[i];
        generator.seed(count);HistoricalTaxProfitAdjustmentsData subjects;PresentationTemplatePlan textPlan;
        if(!HistoricalTaxProfitAdjustments::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,subjects,textPlan,error))return 6;
        const auto kind=lines?HistoricalTaxProfitChart::Lines:HistoricalTaxProfitChart::Bars;HistoricalTaxProfitChartData chart;
        if(!HistoricalTaxProfitChart::Build(subjects,yuan,appearance,kind,palette,chart,error))return 7;
        QByteArray png;PresentationChartLayout layout;QVector<QRectF> amounts,categories;
        if(!HistoricalTaxProfitChart::Render(chart,png,error,&layout,&amounts,&categories))
        {QTextStream(stderr)<<directory<<": "<<error<<endl;return 8;}
        Save(directory+"/report/pic/lrcs.png",png);
        generator.seed(count);std::vector<QString> instructions;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenLRCS(report,originalTable,selected[0],selected[1],selected[2],selected[3],selected[4],selected[5],selected[6],instructions,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 9;
        generator.seed(count);PresentationTemplatePlan plan;
        if(!HistoricalTaxProfitChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,kind,palette,plan,error)||plan.images.size()!=1||plan.images[0].png!=png)return 10;
        QJsonArray code,pages,findings;for(auto line:instructions)code<<line;for(int page:deleted)pages<<page;
        auto inspect=[&](const QVector<QRectF>& boxes,const QString& name){for(int i=0;i<boxes.size();++i)for(int j=i+1;j<boxes.size();++j){auto overlap=boxes[i].intersected(boxes[j]);
            if(overlap.width()>2&&overlap.height()>2)findings.append(QJsonObject{{"kind",name},{"first",i},{"second",j},{"width",overlap.width()},{"height",overlap.height()}});}};
        inspect(amounts,"amount");inspect(categories,"category");
        auto model=Model(chart,layout,script,"lrcs.png");model["theme"]=theme;model["lines"]=code;model["deleted"]=pages;model["nativeIntersections"]=findings;
        Save(directory+"/native.json",QJsonDocument(model).toJson());
        for(int page=1;page<107;++page)if(page<88||page>100)plan.deletedSlides<<page;
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))return 11;
        ++cases;
    }
    QString error;HistoricalTaxProfitAdjustmentsData subjects;subjects.visible=true;subjects.names=QStringList{"one"};subjects.periods=QStringList{"previous","current"};subjects.comparison<<10;subjects.current<<20;
    HistoricalTaxProfitChartData first,second;const auto automatic=HistoricalTaxProfitChart::Automatic;
    if(!HistoricalTaxProfitChart::Build(subjects,false,etheme_ppt_dark,automatic,{},first,error)||first.chart.lines)return 12;
    subjects.names<<"two"<<"three";subjects.comparison<<11<<12;subjects.current<<21<<22;
    if(!HistoricalTaxProfitChart::Build(subjects,false,etheme_ppt_dark,automatic,{},first,error)||!first.chart.lines||
       !HistoricalTaxProfitChart::Build(subjects,false,etheme_ppt_dark,automatic,{},second,error)||second.chart.lines)return 13;
    subjects.current[2]=std::numeric_limits<double>::infinity();
    if(HistoricalTaxProfitChart::Build(subjects,false,etheme_ppt_dark,automatic,{},second,error)||second.chart.series[1].values[2]!=22)return 14;
    QByteArray prior("previous");HistoricalTaxProfitChartData bad;
    if(HistoricalTaxProfitChart::Render(bad,prior,error)||prior!="previous")return 15;
    CWBB empty;PresentationTemplatePlan plan;
    if(!HistoricalTaxProfitChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||plan.deletedSlides.size()!=13||!plan.images.isEmpty())return 16;
    QTextStream(stdout)<<"PASS "<<cases<<" profit chart chapters; automatic selection, empty and failure guards"<<endl;
}
