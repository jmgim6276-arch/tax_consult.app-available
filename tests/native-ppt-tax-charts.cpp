#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include "historicaltaxpresentationcharts.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <QRegularExpression>
#include <limits>

QDateTime g_timeStart=QDateTime::currentDateTime();
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=2)return 1;
    const QDir root(QDir(app.arguments()[1]).absolutePath());
    const int scores[]={0,59,60,79,80,100};
    for(int variant=0;variant<6;++variant)for(bool seven:{false,true})for(int theme=6;theme<=10;++theme)
    {
        SWFX_RESULT result;result.nfs=scores[variant];result.lrsyzb.bHaveValue=seven;
        SWFX_UNIT* units[]={&result.sflzb,&result.wl,&result.srcbfy,&result.syzqy,&result.zc,&result.yjsf,&result.lrsyzb};
        const double mixed[]={0,0.1,0.35,0.7999,0.95,1,0.6};
        for(int i=0;i<7;++i)units[i]->dfs=variant==0?0:variant==1?1:variant==2?mixed[i]:variant==3?0.2:variant==4?(i==0?0.01:0):0.9999;
        const QString directory=root.absoluteFilePath(QString("case-%1-%2-%3").arg(variant).arg(seven?7:6).arg(theme));
        if(!QDir().mkpath(directory+"/report/pic"))return 2;
        LegacyPptRuntime::Begin(directory);CWBB report;QString error;
        if(!CWTJ_DC_SW_ppt::GenEnding_FSPng(report,result,error,ehy_QT,static_cast<ENUM_Report_Theme>(theme),static_cast<ENUM_CWBB_QYLX>(0),static_cast<ENUM_CWBB_QYSX>(0),static_cast<ENUM_CWBB_DQ>(0))
                ||!CWTJ_DC_SW_ppt::GenEnding_RadarPng(report,result,error,ehy_QT,static_cast<ENUM_Report_Theme>(theme),static_cast<ENUM_CWBB_QYLX>(0),static_cast<ENUM_CWBB_QYSX>(0),static_cast<ENUM_CWBB_DQ>(0)))return 3;
        QJsonArray values;for(int i=0;i<(seven?7:6);++i)values.append(units[i]->dfs);
        QFile model(directory+"/input.json");if(!model.open(QIODevice::WriteOnly))return 4;
        model.write(QJsonDocument(QJsonObject{{"score",result.nfs},{"values",values},{"theme",theme}}).toJson());
        QFile script(directory+"/chart-2.py");if(!script.open(QIODevice::ReadOnly))return 5;
        const auto match=QRegularExpression("color='(#[A-Fa-f0-9]{6})'").match(QString::fromUtf8(script.readAll()));
        if(!match.hasMatch())return 6;
        TaxPresentationChartModel native;
        if(!HistoricalTaxPresentationCharts::Build(result,static_cast<ENUM_Report_Theme>(theme),match.captured(1),native,error))return 7;
        QByteArray png;if(!HistoricalTaxPresentationCharts::Gauge(native,png,error))return 8;
        QFile image(directory+"/gauge-native.png");if(!image.open(QIODevice::WriteOnly)||image.write(png)!=png.size())return 9;
        if(!HistoricalTaxPresentationCharts::Radar(native,png,error)){QTextStream(stderr)<<error<<endl;return 14;}
        QFile radarImage(directory+"/radar-native.png");if(!radarImage.open(QIODevice::WriteOnly)||radarImage.write(png)!=png.size())return 15;
        QJsonArray radar;for(double value:native.radarValues)radar.append(value);
        QFile evidence(directory+"/native.json");if(!evidence.open(QIODevice::WriteOnly))return 10;
        evidence.write(QJsonDocument(QJsonObject{{"score",native.score},{"needleAngle",native.needleAngle},{"needleColor",native.needleColor.name()},
            {"radarLabels",QJsonArray::fromStringList(native.radarLabels)},{"radarValues",radar},{"radarColor",native.radarColor.name()},{"textColor",native.textColor.name()}}).toJson());
    }
    TaxPresentationChartModel invalid;invalid.score=101;QByteArray previous="previous";QString error;
    if(HistoricalTaxPresentationCharts::Gauge(invalid,previous,error)||error.isEmpty()||previous!="previous")return 11;
    SWFX_RESULT bad;bad.sflzb.dfs=std::numeric_limits<double>::quiet_NaN();invalid.score=17;
    if(HistoricalTaxPresentationCharts::Build(bad,etheme_ppt_commercial,"red",invalid,error)||error.isEmpty()||invalid.score!=17)return 12;
    PresentationTemplatePlan plan;PresentationTemplateImage marker;marker.name="previous";plan.images.append(marker);
    if(HistoricalTaxPresentationCharts::AppendGauge("invalid",plan,error)||error.isEmpty()||plan.images.size()!=1||plan.images[0].name!="previous")return 13;
    if(HistoricalTaxPresentationCharts::Radar(invalid,previous,error)||error.isEmpty()||previous!="previous")return 16;
    if(HistoricalTaxPresentationCharts::AppendRadar("invalid",false,plan,error)||error.isEmpty()||plan.images.size()!=1)return 17;
    invalid.radarLabels=QStringList{"a","b","c","d","e","f"};invalid.radarValues=QVector<double>(6,0);
    invalid.radarColor=Qt::red;invalid.textColor=Qt::black;
    for(double value:{-1.0,10.01,std::numeric_limits<double>::quiet_NaN()})
    {
        invalid.radarValues[0]=value;
        if(HistoricalTaxPresentationCharts::Radar(invalid,previous,error)||error.isEmpty()||previous!="previous")return 18;
    }
    QTextStream(stdout)<<"PASS 60 original tax chart programs, native gauges/radars and score models"<<endl;
    return 0;
}
