#include "historicaltaxownersequitychart.h"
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
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),(CWTJ_Base_ppt::InsertTableFun()+"\n"+CWTJ_Base_ppt::ReplaceTableContent()+"\n"+CWTJ_Base_ppt::AdjustTableRowHeights()).toUtf8());
    const QStringList names={"实收资本","资本公积","未分配利润","盈余公积","其他综合收益","专项储备"};
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0;
    for(int count=1;count<=6;++count)for(int mode=0;mode<4;++mode)for(bool lines:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3-%4").arg(count).arg(mode).arg(lines?1:0).arg(theme));
        QDir().mkpath(directory+"/report/pic");CWBB report;const bool yuan=mode%2;const double factor=yuan?10000:1;
        report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
        report.zcfzb.strQCName=mode%2?QStringLiteral("年初余额"):QStringLiteral("期初金额");report.zcfzb.strQMName=mode%2?QStringLiteral("期末余额"):QStringLiteral("期末金额");
        ZCFZB_Item parent;parent.strName=QStringLiteral("所有者权益(或股东权益)合计");
        for(int i=0;i<count;++i)
        {
            ZCFZB_Item item;item.strName=names[i];
            item.dqc=(mode==0?10.12+i*2.33:mode==1?100+i*200:mode==2?100:-.001)*factor;
            item.dqm=(mode==0?11.23+i*3.44:mode==1?-90-i*300:mode==2?200:.001)*factor;
            parent.vecSubItem.push_back(item);
        }
        report.zcfzb.vecItem.push_back(parent);report.lrb.dyysr_bq=1000*factor;report.lrb.dyysr_sq=900*factor;report.lrb.djlr_bq=100*factor;
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);QString error,script,program;std::vector<QStringList> originalTable;
        for(int attempt=0;attempt<2;++attempt)
        {
            const QString run=directory+QString("/attempt-%1").arg(attempt);QDir().mkpath(run+"/report/pic");LegacyPptRuntime::Begin(run);originalTable.clear();
            if(!CWTJ_DC_SW_ppt::GenSYZPng(report,originalTable,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
            script=run+"/chart-1.py";QFile file(script);if(!file.open(QIODevice::ReadOnly))return 3;program=QString::fromUtf8(file.readAll());
            if(program.contains("ax.plot(")==(lines&&count>1))break;if(attempt==1)return 4;
        }
        QStringList palette;QRegularExpression expression(program.contains("ax.plot(")?"ax\\.plot\\([^\\n]+color=\"([^\"]+)\"":"color_[sb]q = \"([^\"]+)\"");
        auto matches=expression.globalMatch(program);while(matches.hasNext())palette<<matches.next().captured(1);if(palette.size()!=2)return 5;
        HistoricalTaxOwnersEquityData subjects;PresentationTemplatePlan textPlan;generator.seed(count);
        if(!HistoricalTaxOwnersEquityChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,subjects,textPlan,error))return 6;
        HistoricalTaxOwnersEquityChartData data;QByteArray png;PresentationChartLayout layout;
        const auto kind=lines?HistoricalTaxOwnersEquityChart::Lines:HistoricalTaxOwnersEquityChart::Bars;
        if(!HistoricalTaxOwnersEquityChart::Build(subjects,yuan,appearance,kind,palette,data,error)||!HistoricalTaxOwnersEquityChart::Render(data,png,error,&layout))
        {QTextStream(stderr)<<directory<<": "<<error<<endl;return 7;}
        Save(directory+"/report/pic/native.png",png);generator.seed(count);std::vector<QString> instructions;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenSYZ(report,originalTable,instructions,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 8;
        generator.seed(count);PresentationTemplatePlan plan;
        if(!HistoricalTaxOwnersEquityChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,kind,palette,plan,error)||plan.images.size()!=1||plan.images[0].png!=png)return 9;
        QJsonArray series,code,pages,ticks;for(auto line:instructions)code<<line;for(int page:deleted)pages<<page;for(double tick:layout.ticks)ticks<<tick;
        for(const auto& item:data.chart.series){QJsonArray values,colors;for(double value:item.values)values<<value;for(auto color:item.colors)colors<<color.name();
            series.append(QJsonObject{{"values",values},{"colors",colors},{"labels",QJsonArray::fromStringList(item.labels)}});}
        const auto& chart=data.chart;
        QJsonObject model{{"theme",theme},{"script",script},{"lines",code},{"deleted",pages},{"line",chart.lines},{"series",series},
            {"title",chart.title},{"axisTitle",chart.yAxisTitle},{"categories",QJsonArray::fromStringList(chart.categories)},
            {"labelOffsetX",data.labelOffsetX},{"labelOffsetPoints",chart.labelOffsetPoints},{"labelOffsetsData",QJsonArray{chart.labelOffsetsData[0],chart.labelOffsetsData[1]}},
            {"size",QJsonArray{700,600}},{"limits",QJsonArray{layout.yMinimum,layout.yMaximum}},{"ticks",ticks},{"tickLabels",QJsonArray::fromStringList(layout.tickLabels)},
            {"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}};
        Save(directory+"/native.json",QJsonDocument(model).toJson());
        for(int page=1;page<107;++page)if(page<45||page>60)plan.deletedSlides<<page;
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))return 10;
        ++cases;
    }
    HistoricalTaxOwnersEquityData subjects;subjects.visible=true;subjects.names=names;subjects.opening=QVector<double>(6,100);subjects.ending=QVector<double>(6,200);
    subjects.table<<QStringList{"科目名称","期初","期末"};QString error;HistoricalTaxOwnersEquityChartData a,b,c;const auto automatic=HistoricalTaxOwnersEquityChart::Automatic;
    if(!HistoricalTaxOwnersEquityChart::Build(subjects,false,etheme_ppt_dark,automatic,{},a,error)||
       !HistoricalTaxOwnersEquityChart::Build(subjects,false,etheme_ppt_dark,automatic,{},b,error)||a.chart.lines==b.chart.lines)return 11;
    for(int i=1;i<6;++i)subjects.opening[i]=subjects.ending[i]=0;
    if(!HistoricalTaxOwnersEquityChart::Build(subjects,false,etheme_ppt_dark,automatic,{},c,error)||c.chart.lines)return 12;
    subjects.opening[1]=100;
    if(!HistoricalTaxOwnersEquityChart::Build(subjects,false,etheme_ppt_dark,automatic,{},a,error)||!a.chart.lines)return 13;
    CWBB empty;PresentationTemplatePlan plan;
    if(!HistoricalTaxOwnersEquityChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||plan.deletedSlides.size()!=16||!plan.images.isEmpty())return 14;
    ZCFZB_Item invalid;invalid.strName=names[0];invalid.dqm=std::numeric_limits<double>::infinity();empty.zcfzb.vecItem.push_back(invalid);
    if(HistoricalTaxOwnersEquityChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||error.isEmpty()||plan.deletedSlides.size()!=16)return 15;
    HistoricalTaxOwnersEquityChartData malformed;QByteArray old("unchanged");
    if(HistoricalTaxOwnersEquityChart::Render(malformed,old,error)||old!="unchanged"||error.isEmpty())return 16;
    QTextStream(stdout)<<"PASS "<<cases<<" chart chapters; alternation, single-subject reset, empty and failure guards"<<endl;
}
