#include "historicaltaxownersequitychart.h"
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
QDateTime g_timeStart=QDateTime::currentDateTime();
int TaxRateOracleRandom(int maximum){return maximum/2;}
bool Save(const QString& path,const QByteArray& bytes){QFile file(path);return file.open(QIODevice::WriteOnly)&&file.write(bytes)==bytes.size();}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()<2||app.arguments().size()>3)return 1;QDir root(QDir(app.arguments()[1]).absolutePath());
    const QStringList names={"实收资本","资本公积","未分配利润","盈余公积","其他综合收益","专项储备"};int cases=0,collisions=0;
    for(int count=1;count<=6;++count)for(int mode=0;mode<3;++mode)for(bool lines:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString path=root.absoluteFilePath(QString("case-%1-%2-%3-%4").arg(count).arg(mode).arg(lines?1:0).arg(theme));QDir().mkpath(path+"/report/pic");
        CWBB report;report.zcfzb.strDW=QStringLiteral("元");report.zcfzb.strQCName=QStringLiteral("年初余额");report.zcfzb.strQMName=QStringLiteral("期末余额");
        ZCFZB_Item parent;parent.strName=QStringLiteral("所有者权益(或股东权益)合计");
        for(int i=0;i<count;++i){ZCFZB_Item item;item.strName=names[i];const bool tiny=mode==0||(mode==1&&i==count/2);
            item.dqc=tiny?-10:(100+i*10)*10000;item.dqm=tiny?10:(200+i*20)*10000;parent.vecSubItem.push_back(item);}
        report.zcfzb.vecItem.push_back(parent);QString error,script,program;const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        for(int attempt=0;attempt<2;++attempt){const QString run=path+QString("/attempt-%1").arg(attempt);QDir().mkpath(run+"/report/pic");LegacyPptRuntime::Begin(run);
            std::vector<QStringList> table;if(!CWTJ_DC_SW_ppt::GenSYZPng(report,table,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
            script=run+"/chart-1.py";QFile file(script);if(!file.open(QIODevice::ReadOnly))return 3;program=QString::fromUtf8(file.readAll());
            if(program.contains("ax.plot(")==(lines&&count>1))break;if(attempt==1)return 4;}
        QStringList palette;QRegularExpression expression(program.contains("ax.plot(")?"ax\\.plot\\([^\\n]+color=\"([^\"]+)\"":"color_[sb]q = \"([^\"]+)\"");
        auto matches=expression.globalMatch(program);while(matches.hasNext())palette<<matches.next().captured(1);if(palette.size()!=2)return 5;
        HistoricalTaxOwnersEquityData subjects;PresentationTemplatePlan text;HistoricalTaxOwnersEquityChartData chart;QByteArray png;QVector<QRectF> bounds;
        if(!HistoricalTaxOwnersEquityChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,subjects,text,error)||
           !HistoricalTaxOwnersEquityChart::Build(subjects,true,appearance,lines?HistoricalTaxOwnersEquityChart::Lines:HistoricalTaxOwnersEquityChart::Bars,palette,chart,error)||
           !HistoricalTaxOwnersEquityChart::Render(chart,png,error,nullptr,&bounds))return 6;
        if(bounds.size()!=2*count)return 7;QJsonArray boxes,series;for(auto box:bounds)boxes.append(QJsonArray{box.x(),box.y(),box.width(),box.height()});
        for(int i=0;i<count;++i)if(chart.chart.series[0].values[i]==0&&chart.chart.series[1].values[i]==0&&bounds[i].intersects(bounds[count+i]))++collisions;
        for(const auto& item:chart.chart.series){QJsonArray values;for(double value:item.values)values<<value;
            series.append(QJsonObject{{"values",values},{"labels",QJsonArray::fromStringList(item.labels)}});}
        if(!Save(path+"/native.png",png)||!Save(path+"/model.json",QJsonDocument(QJsonObject{{"script",script},{"line",chart.chart.lines},{"series",series},{"bounds",boxes}}).toJson()))return 8;
        if(app.arguments().size()==3&&((count==3&&lines&&(mode==0||mode==2))||(count==6&&mode<2)))
        {
            PresentationTemplatePlan plan;
            if(!HistoricalTaxOwnersEquityChart::AppendChapter(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,appearance,
                lines?HistoricalTaxOwnersEquityChart::Lines:HistoricalTaxOwnersEquityChart::Bars,palette,plan,error))return 10;
            for(int page=1;page<107;++page)if(page<45||page>60)plan.deletedSlides<<page;
            const QStringList themes={"commercial","dark","red","green","white"};
            if(!NativePresentationTemplate::Write(QDir(app.arguments()[2]).absoluteFilePath("sw_"+themes[theme-6]+".pptx"),path+"/native.pptx",plan,error))return 11;
        }
        ++cases;
    }
    QTextStream(stdout)<<"cases="<<cases<<" overlapping_zero_label_pairs="<<collisions<<endl;return collisions?9:0;
}
