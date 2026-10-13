#include "historicaltaxcounterpartychart.h"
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
bool Save(const QString& path,const QByteArray& bytes){QFile file(path);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    QDir templates(app.arguments()[1]),root(QDir(app.arguments()[2]).absolutePath());QDir().mkpath(root.absolutePath());
    Save(root.absoluteFilePath("table-helper.py"),CWTJ_Base_ppt::InsertTableFun().toUtf8());
    const QStringList names={"应收账款","应收票据","预付账款","其他应收款","应付账款","应付票据","预收账款","其他应付款","合同负债"};
    const QStringList themes={"commercial","dark","red","green","white"};int cases=0;
    for(int count=1;count<=9;++count)for(int mode=0;mode<2;++mode)for(bool lines:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3-%4").arg(count).arg(mode).arg(lines?1:0).arg(theme));
        QDir().mkpath(directory+"/report/pic");CWBB report;report.zcfzb.strDW=mode?QStringLiteral("元"):QStringLiteral("万元");
        for(int i=0;i<count;++i)
        {
            ZCFZB_Item item;item.strName=names[i];item.dqm=(count==1?0.001:count==2?100:10.12+i*29.33)*(mode?10000:1);
            if(mode&&(count%2||i%2))item.dqm=-item.dqm;
            if(mode&&i==2)item.strName=QStringLiteral("预付款项");if(mode&&i==6)item.strName=QStringLiteral("预收款项");report.zcfzb.vecItem.push_back(item);
        }
        QString error,maximum,script,program;int originalCount=0;std::vector<QString> labels;std::vector<double> amounts;
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        for(int attempt=0;attempt<2;++attempt)
        {
            const QString run=directory+QString("/attempt-%1").arg(attempt);QDir().mkpath(run+"/report/pic");LegacyPptRuntime::Begin(run);
            originalCount=0;labels.clear();amounts.clear();maximum.clear();
            if(!CWTJ_DC_SW_ppt::GenWLPng(report,originalCount,maximum,labels,amounts,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
            script=run+"/chart-1.py";QFile file(script);if(!file.open(QIODevice::ReadOnly))return 3;program=QString::fromUtf8(file.readAll());
            if(program.contains("ax.plot(")==(lines&&count<9))break;if(attempt==1)return 4;
        }
        QColor color("#316BF3");if(program.contains("ax.plot("))color=QColor(QRegularExpression("ax\\.plot\\([^\\n]+color=\"([^\"]+)\"").match(program).captured(1));
        HistoricalTaxCounterpartyData subjects;PresentationTemplatePlan textPlan;
        generator.seed(count);if(!HistoricalTaxCounterpartyChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,subjects,textPlan,error))return 5;
        HistoricalTaxCounterpartyChartData data;QByteArray png;PresentationChartLayout layout;
        const auto kind=lines?HistoricalTaxCounterpartyChart::Lines:HistoricalTaxCounterpartyChart::Bars;
        if(!HistoricalTaxCounterpartyChart::Build(subjects,mode,appearance,kind,color,data,error)||!HistoricalTaxCounterpartyChart::Render(data,png,error,&layout))
        {QTextStream(stderr)<<directory<<": "<<error<<endl;return 6;}
        Save(directory+"/report/pic/native.png",png);
        generator.seed(count);std::vector<QString> instructions;std::vector<int> deleted;
        if(!CWTJ_DC_SW_ppt::GenWL(report,originalCount,maximum,labels,amounts,instructions,deleted,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 7;
        generator.seed(count);PresentationTemplatePlan plan;
        if(!HistoricalTaxCounterpartyChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,kind,color,plan,error)||plan.images.size()!=1||plan.images[0].png!=png)return 8;
        QJsonArray values,colors,code,pages,ticks;for(double value:data.chart.series[0].values)values<<value;for(auto c:data.chart.series[0].colors)colors<<c.name();
        for(double value:layout.ticks)ticks<<value;
        for(auto line:instructions)code<<line;for(int page:deleted)pages<<page;
        QJsonObject model{{"theme",theme},{"script",script},{"lines",code},{"deleted",pages},{"horizontal",data.horizontal},{"line",data.chart.lines},
            {"title",data.chart.title},{"axisTitle",data.chart.yAxisTitle},{"categories",QJsonArray::fromStringList(data.chart.categories)},
            {"values",values},{"colors",colors},{"lineColor",data.lineColor.name()},{"labels",QJsonArray::fromStringList(data.chart.series[0].labels)},
            {"labelOffset",data.labelOffset},{"size",QJsonArray{data.chart.size.width(),data.chart.size.height()}},
            {"limits",QJsonArray{layout.yMinimum,layout.yMaximum}},{"ticks",ticks},{"tickLabels",QJsonArray::fromStringList(layout.tickLabels)},
            {"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}};
        Save(directory+"/native.json",QJsonDocument(model).toJson());
        for(int page=1;page<107;++page)if(page<14||page>31)plan.deletedSlides<<page;
        if(!NativePresentationTemplate::Write(templates.absoluteFilePath("sw_"+themes[theme-6]+".pptx"),directory+"/native.pptx",plan,error))return 9;
        ++cases;
    }
    QString error;HistoricalTaxCounterpartyData subjects;subjects.names<<names[0];subjects.amounts<<100;
    HistoricalTaxCounterpartyChartData a,b,c;const auto automatic=HistoricalTaxCounterpartyChart::Automatic;
    if(!HistoricalTaxCounterpartyChart::Build(subjects,false,etheme_ppt_dark,automatic,{},a,error)||
       !HistoricalTaxCounterpartyChart::Build(subjects,false,etheme_ppt_dark,automatic,{},b,error)||a.chart.lines==b.chart.lines)return 10;
    subjects.names=names;subjects.amounts=QVector<double>(9,100);
    if(!HistoricalTaxCounterpartyChart::Build(subjects,false,etheme_ppt_dark,automatic,{},c,error)||c.chart.lines)return 11;
    subjects.names=QStringList{names[0]};subjects.amounts=QVector<double>{100};
    if(!HistoricalTaxCounterpartyChart::Build(subjects,false,etheme_ppt_dark,automatic,{},a,error)||!a.chart.lines)return 12;
    CWBB empty;PresentationTemplatePlan plan;
    if(!HistoricalTaxCounterpartyChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||plan.deletedSlides.size()!=18||!plan.images.isEmpty())return 13;
    ZCFZB_Item invalid;invalid.strName=names[0];invalid.dqm=std::numeric_limits<double>::infinity();empty.zcfzb.vecItem.push_back(invalid);
    if(HistoricalTaxCounterpartyChart::AppendChapter(empty,ehy_QT,eqylx_ybnsr,eqysx_ybqy,etheme_ppt_dark,automatic,{},plan,error)||error.isEmpty()||plan.deletedSlides.size()!=18)return 14;
    HistoricalTaxCounterpartyChartData malformed;QByteArray old("unchanged");
    if(HistoricalTaxCounterpartyChart::Render(malformed,old,error)||old!="unchanged"||error.isEmpty())return 15;
    QTextStream(stdout)<<"PASS "<<cases<<" chart chapters; alternation, nine-subject reset, empty and failure guards"<<endl;
}
