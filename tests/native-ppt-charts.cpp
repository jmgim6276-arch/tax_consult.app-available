#include "historicalpresentationcharts.h"
#include "legacy-ppt/cwtjdccwppt.h"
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

QDateTime g_timeStart = QDateTime::currentDateTime();
bool Save(const QString& path, const QByteArray& data)
{ QFile f(path); return f.open(QIODevice::WriteOnly) && f.write(data) == data.size(); }

CWBB Sample(int variant)
{
    CWBB report;
    const double unit = variant % 2 ? 1 : 10000;
    const double sign = variant == 2 ? -1 : variant == 1 ? 0 : 1;
    report.zcfzb.strDW = report.lrb.strDW = unit == 1 ? QStringLiteral("万元") : QStringLiteral("元");
    report.zcfzb.strQCName = QStringLiteral("期初余额"); report.zcfzb.strQMName = QStringLiteral("期末余额");
    report.lrb.strSQName = QStringLiteral("上年同期金额"); report.lrb.strBQName = QStringLiteral("本期金额");
    auto add = [&](const QString& name, double a, double b) { ZCFZB_Item item; item.strName=name; item.dqc=a*unit*sign; item.dqm=b*unit*sign; report.zcfzb.vecItem.push_back(item); };
    add(QStringLiteral("资产总计"),70,variant == 4 ? 270 : 80);
    add(QStringLiteral("流动资产合计"),variant == 3 ? -20 : 20,25);
    add(QStringLiteral("非流动资产合计"),variant == 5 ? 0 : 50,variant == 5 ? 0 : 55);
    add(QStringLiteral("负债总计"),variant == 5 ? 0 : 30,40);
    add(QStringLiteral("流动负债合计"),10,15);
    add(QStringLiteral("非流动负债合计"),variant == 5 ? 0 : 20,0);
    add(QStringLiteral("长期负债合计"),20,0);
    double LRB::* a[] = {&LRB::dyysr_sq,&LRB::dyycb_sq,&LRB::dyylr_sq,&LRB::dlrze_sq,&LRB::djlr_sq};
    double LRB::* b[] = {&LRB::dyysr_bq,&LRB::dyycb_bq,&LRB::dyylr_bq,&LRB::dlrze_bq,&LRB::djlr_bq};
    for (int i=0;i<5;++i)
    {
        report.lrb.*a[i] = (100-i*20.25)*unit*sign;
        report.lrb.*b[i] = (variant == 3 && i == 4 ? -3.5 : 120-i*22.25)*unit*sign;
    }
    return report;
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);
    if (app.arguments().size()!=2) return 1;
    const QString root = QDir(app.arguments()[1]).absolutePath();
    for (int variant=0;variant<6;++variant) for (int theme=6;theme<=10;++theme)
    {
        CWBB report=Sample(variant);
        const QString job=QDir(root).filePath(QString("case-%1-%2").arg(variant).arg(theme));
        if (!QDir().mkpath(job+"/report/pic")) return 2;
        LegacyPptRuntime::Begin(job);
        QString error;
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        if (!CWTJ_DC_CW_ppt::GenZCFZB_zzcbh_png(report,error,ehy_QT,appearance)
                || !CWTJ_DC_CW_ppt::GenZCFZB_zfzbh_png(report,error,ehy_QT,appearance)
                || !CWTJ_DC_CW_ppt::GenLRB_whole_png(report,error,ehy_QT,appearance)) return 3;
        for (int kind=0;kind<3;++kind)
        {
            QFile source(job+QString("/chart-%1.py").arg(kind+1));
            if (!source.open(QIODevice::ReadOnly)) return 4;
            const QString program=QString::fromUtf8(source.readAll());
            QStringList colors;
            QRegularExpression re(kind==2 ? "color=\"(#[A-Fa-f0-9]{6})\"" : "color=\\['(#[A-Fa-f0-9]{6})', '(#[A-Fa-f0-9]{6})'");
            auto matches=re.globalMatch(program);
            for (int i=0;i<2 && matches.hasNext();++i)
            { auto match=matches.next(); colors << match.captured(1); if(kind!=2) colors << match.captured(2); }
            if(kind==2) colors << "#000000" << "#000000";
            PresentationCartesianChart chart;
            if(!HistoricalPresentationCharts::BuildOverview(report,static_cast<HistoricalOverviewChart>(kind),appearance,colors,chart,error))
            { QTextStream(stderr)<<error<<endl; return 5; }
            QByteArray png;
            PresentationChartLayout layout;
            if(!HistoricalPresentationCharts::Render(chart,png,error,&layout)) {QTextStream(stderr)<<error<<endl;return 6;}
            QJsonArray series;
            for(const auto& item:chart.series)
            {
                QJsonArray values, palette;
                for(double v:item.values) values.append(v);
                for(const QColor& color:item.colors) palette.append(color.name());
                series.append(QJsonObject{{"name",item.name},{"values",values},{"colors",palette},{"labels",QJsonArray::fromStringList(item.labels)}});
            }
            QJsonArray offsets; for(double value:chart.labelOffsetsData) offsets.append(value);
            QJsonObject model{{"lines",chart.lines},{"dark",chart.dark},{"title",chart.title},{"categories",QJsonArray::fromStringList(chart.categories)},
                {"width",chart.size.width()},{"height",chart.size.height()},{"series",series},{"labelOffsetPoints",chart.labelOffsetPoints},{"labelOffsetsData",offsets}};
            QJsonArray ticks; for(double tick:layout.ticks) ticks.append(tick);
            model["renderLayout"]=QJsonObject{{"ticks",ticks},{"tickLabels",QJsonArray::fromStringList(layout.tickLabels)},
                {"yMinimum",layout.yMinimum},{"yMaximum",layout.yMaximum},
                {"plot",QJsonArray{layout.plot.x(),layout.plot.y(),layout.plot.width(),layout.plot.height()}}};
            const QString stem=job+QString("/native-%1").arg(kind);
            if(!Save(stem+".png",png) || !Save(stem+".json",QJsonDocument(model).toJson()))return 7;
        }
        QTextStream(stdout)<<"PASS native overviews: variant="<<variant<<" theme="<<theme<<endl;
    }
    CWBB invalid=Sample(0); invalid.lrb.dyysr_bq=std::numeric_limits<double>::quiet_NaN();
    PresentationCartesianChart chart; chart.title="unchanged"; QString error;
    if(HistoricalPresentationCharts::BuildOverview(invalid,HistoricalOverviewChart::Profit,etheme_ppt_dark,{"red","blue","green","yellow"},chart,error)
            || error.isEmpty() || chart.title!="unchanged") return 8;
    QByteArray previous="previous";
    PresentationChartLayout previousLayout; previousLayout.tickLabels << "unchanged";
    if(HistoricalPresentationCharts::Render(chart,previous,error,&previousLayout) || error.isEmpty() || previous!="previous"
            || previousLayout.tickLabels!=QStringList{"unchanged"})return 9;
    return 0;
}
