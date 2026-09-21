#include "historicaltaxassetschart.h"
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
    QApplication app(argc,argv);if(app.arguments().size()!=2)return 1;QDir root(QDir(app.arguments()[1]).absolutePath());
    const QStringList names={"存货","固定资产","无形资产","递延所得税资产","长期股权投资","交易性金融资产","以公允价值计量且其变动计入当期损益的金融资产","债权投资","其他债权投资","其他权益工具投资","衍生金融资产","应收股利","应收利息","其他非流动金融资产","可供出售金融资产"};int cases=0,collisions=0;
    for(int count:{1,2,5,6,10,15})for(int mode=0;mode<3;++mode)for(bool lines:{false,true})for(int theme=6;theme<=10;++theme)
    {
        const QString path=root.absoluteFilePath(QString("case-%1-%2-%3-%4").arg(count).arg(mode).arg(lines?1:0).arg(theme));QDir().mkpath(path+"/report/pic");
        CWBB report;report.zcfzb.strDW=QStringLiteral("元");report.zcfzb.strQCName=QStringLiteral("年初余额");report.zcfzb.strQMName=QStringLiteral("期末余额");

        for(int i=0;i<count;++i){ZCFZB_Item item;item.strName=names[i];const bool tiny=mode==0||(mode==1&&i==count/2);
            item.dqc=tiny?-10:(100+i*10)*10000;item.dqm=tiny?10:(200+i*20)*10000;report.zcfzb.vecItem.push_back(item);}
        QString error,script,program;const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        for(int attempt=0;attempt<2;++attempt){const QString run=path+QString("/attempt-%1").arg(attempt);QDir().mkpath(run+"/report/pic");LegacyPptRuntime::Begin(run);
            std::vector<QStringList> table;if(!CWTJ_DC_SW_ppt::GenZCPng(report,table,error,ehy_QT,appearance,eqylx_ybnsr,eqysx_ybqy,edq_sq))return 2;
            script=run+"/chart-1.py";QFile file(script);if(!file.open(QIODevice::ReadOnly))return 3;program=QString::fromUtf8(file.readAll());
            if(program.contains("ax.plot(")==lines)break;if(attempt==1)return 4;}
        QStringList palette;QRegularExpression expression(program.contains("ax.plot(")?"ax\\.plot\\([^\\n]+color=\"([^\"]+)\"":"color_[sb]q = \"([^\"]+)\"");
        auto matches=expression.globalMatch(program);while(matches.hasNext())palette<<matches.next().captured(1);if(palette.size()!=2)return 5;
        HistoricalTaxAssetsData subjects;PresentationTemplatePlan text;QVector<HistoricalTaxAssetsChartData> groups;
        if(!HistoricalTaxAssetsChapter::BuildText(report,ehy_QT,eqylx_ybnsr,eqysx_ybqy,subjects,text,error)||
           !HistoricalTaxAssetsChart::BuildPages(subjects,true,appearance,lines?HistoricalTaxAssetsChart::Lines:HistoricalTaxAssetsChart::Bars,palette,groups,error))return 6;
        for(int group=0;group<groups.size();++group)
        {
        const auto& chart=groups[group];const int count=chart.chart.categories.size();QByteArray png;QVector<QRectF> bounds;
        if(!HistoricalTaxAssetsChart::Render(chart,png,error,nullptr,&bounds))return 6;
        const QString output=path+QString("-group%1").arg(group);QDir().mkpath(output);
        const QString groupScript=QFileInfo(script).dir().absoluteFilePath(QString("chart-%1.py").arg(group+1));
        if(bounds.size()!=2*count)return 7;QJsonArray boxes,series;for(auto box:bounds)boxes.append(QJsonArray{box.x(),box.y(),box.width(),box.height()});
        for(int i=0;i<count;++i)if(chart.chart.series[0].values[i]==0&&chart.chart.series[1].values[i]==0&&bounds[i].intersects(bounds[count+i]))++collisions;
        for(const auto& item:chart.chart.series){QJsonArray values;for(double value:item.values)values<<value;
            series.append(QJsonObject{{"values",values},{"labels",QJsonArray::fromStringList(item.labels)}});}
        if(!Save(output+"/native.png",png)||!Save(output+"/model.json",QJsonDocument(QJsonObject{{"script",groupScript},{"line",chart.chart.lines},{"series",series},{"bounds",boxes}}).toJson()))return 8;
        ++cases;
        }
    }
    QTextStream(stdout)<<"cases="<<cases<<" overlapping_zero_label_pairs="<<collisions<<endl;return collisions?9:0;
}
