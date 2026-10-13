#include "historicaltaxpresentationsections.h"
#include "historicaltaxpresentationcharts.h"
#include "legacy-ppt/legacypptruntime.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <algorithm>
#include <limits>

QDateTime g_timeStart = QDateTime::currentDateTime();
QString Literal(const QString& text)
{
    QJsonArray a; a.append(text);
    const QString json=QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));
    return json.mid(1,json.size()-2);
}
SWFX_RESULT Sample(int variant,bool seven)
{
    SWFX_RESULT result;
    const int scores[]={0,59,60,79,80,100}; result.nfs=scores[variant];
    result.strFSTitle=QStringLiteral("合成等级%1").arg(variant);
    result.strFSMS=QStringLiteral("仅用于原版与原生展示对照，不作为企业税务结论。");
    result.lrsyzb.bHaveValue=seven;
    SWFX_UNIT* units[]={&result.sflzb,&result.wl,&result.srcbfy,&result.syzqy,&result.zc,&result.yjsf,&result.lrsyzb};
    const double values[]={0,0.001,0.1,0.3333,0.7999,0.9999,1};
    const double weights[]={1,1,1.5,1.5,2,seven?2.0:3.0,1};
    for(int i=0;i<7;++i) {units[i]->dfs=values[(i+variant)%7];units[i]->dqz=weights[i];}
    for(int group=0;group<2;++group) for(int i=0;i<(variant==5?0:group==0?variant:4-variant);++i)
    {
        SWFX_MS entry; entry.epart=static_cast<ENUM_SWFX_Part>(i);
        entry.strTitle=QStringLiteral("合成%1%2").arg(group==0?QStringLiteral("风险"):QStringLiteral("优势")).arg(i+1);
        entry.strMS=QStringLiteral("第%1项说明，用于核对原版段落与标点").arg(i+1);
        (group==0?result.vecWeak:result.vecAdv).push_back(entry);
    }
    return result;
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);
    if(app.arguments().size()!=3 && app.arguments().size()!=4) return 1;
    const bool gauges=app.arguments().size()==4;
    const QDir templates(app.arguments()[1]); const QString output=QDir(app.arguments()[2]).absolutePath();
    if(!QDir().mkpath(output))return 2;
    QFile file(output+"/oracle.py");if(!file.open(QIODevice::WriteOnly))return 3;
    QTextStream script(&file);script.setCodec("UTF-8");
    script<<"import os\nfrom pptx import Presentation\nfrom pptx.util import Cm, Inches\nfrom pptx.enum.shapes import MSO_SHAPE\n";
    script<<CWTJ_Base_ppt::ModifyRoundedRectangleLength()<<"\n";
    const QStringList themes={"commercial","dark","red","green","white"};
    for(int variant=0;variant<6;++variant) for(bool seven:{false,true}) for(int theme=0;theme<5;++theme)
    {
        SWFX_RESULT result=Sample(variant,seven);PresentationTemplatePlan plan;QString error;
        const QString chart=gauges?QDir(app.arguments()[3]).absoluteFilePath(QString("case-%1-%2-%3").arg(variant).arg(seven?7:6).arg(theme+6)):QString();
        if(gauges)
        {
            QFile input(chart+"/input.json");if(!input.open(QIODevice::ReadOnly))return 19;
            const QJsonObject data=QJsonDocument::fromJson(input.readAll()).object();
            const QJsonArray values=data.value("values").toArray();if(values.size()!=(seven?7:6))return 20;
            SWFX_UNIT* units[]={&result.sflzb,&result.wl,&result.srcbfy,&result.syzqy,&result.zc,&result.yjsf,&result.lrsyzb};
            for(int i=0;i<values.size();++i)units[i]->dfs=values[i].toDouble();
            result.nfs=data.value("score").toInt();
        }
        if(!HistoricalTaxPresentationSections::Summary(result,plan,error))return 4;
        const int detail=seven?103:102;
        for(int i=0;i<107;++i) if(i!=101 && i!=detail && !plan.deletedSlides.contains(i))plan.deletedSlides.append(i);
        std::sort(plan.deletedSlides.begin(),plan.deletedSlides.end());
        const QString name=QString("%1-%2-%3").arg(variant).arg(seven?7:6).arg(themes[theme]);
        if(gauges)
        {
            QFile png(chart+"/gauge-native.png");if(!png.open(QIODevice::ReadOnly))return 14;
            if(!HistoricalTaxPresentationCharts::AppendGauge(png.readAll(),plan,error))return 15;
            QFile radar(chart+"/radar-native.png");if(!radar.open(QIODevice::ReadOnly))return 21;
            if(!HistoricalTaxPresentationCharts::AppendRadar(radar.readAll(),seven,plan,error))return 22;
            const QString job=output+"/reference-"+name;
            if(!QDir().mkpath(job+"/report/pic"))return 16;
            QFile original(chart+"/report/pic/fs.png"),copy(job+"/report/pic/fs.png");
            if(!original.open(QIODevice::ReadOnly)||!copy.open(QIODevice::WriteOnly))return 17;
            const QByteArray image=original.readAll();if(copy.write(image)!=image.size())return 18;copy.close();
            QFile sourceRadar(chart+"/report/pic/radar.png"),copyRadar(job+"/report/pic/radar.png");
            if(!sourceRadar.open(QIODevice::ReadOnly)||!copyRadar.open(QIODevice::WriteOnly))return 23;
            const QByteArray radarBytes=sourceRadar.readAll();if(copyRadar.write(radarBytes)!=radarBytes.size())return 24;
            copyRadar.close();
            LegacyPptRuntime::Begin(job);
        }
        const QString source=templates.absoluteFilePath("sw_"+themes[theme]+".pptx");
        if(!NativePresentationTemplate::Write(source,output+"/"+name+"-native.pptx",plan,error))
        {QTextStream(stderr)<<error<<endl;return 5;}
        CWBB report;std::vector<QString> lines;std::vector<int> deleted;
        CWTJ_DC_SW_ppt::GenEnding1(report,result,lines,deleted,error,ehy_QT,static_cast<ENUM_Report_Theme>(6+theme),static_cast<ENUM_CWBB_QYLX>(0),static_cast<ENUM_CWBB_QYSX>(0),static_cast<ENUM_CWBB_DQ>(0));
        CWTJ_DC_SW_ppt::GenEnding2(report,result,lines,deleted,error,ehy_QT,static_cast<ENUM_Report_Theme>(6+theme),static_cast<ENUM_CWBB_QYLX>(0),static_cast<ENUM_CWBB_QYSX>(0),static_cast<ENUM_CWBB_DQ>(0));
        if(deleted.size()!=1 || deleted[0]!=(seven?102:103))return 6;
        const QString function=QString("case_%1_%2_%3").arg(variant).arg(seven?7:6).arg(theme);
        script<<"def "<<function<<"():\n    prs = Presentation("<<Literal(source)<<")\n";
        for(const auto& line:lines)script<<line<<"\n";
        for(int i=plan.deletedSlides.size()-1;i>=0;--i)script<<CWTJ_Base_ppt::DeletePage(plan.deletedSlides[i])<<"\n";
        script<<"    prs.save("<<Literal(output+"/"+name+"-original.pptx")<<")\n"<<function<<"()\n";
    }
    PresentationTemplatePlan unchanged;PresentationTemplateReplacement marker;marker.slide=77;unchanged.replacements.append(marker);
    QString error;SWFX_RESULT invalid=Sample(0,false);invalid.sflzb.dfs=std::numeric_limits<double>::quiet_NaN();
    if(HistoricalTaxPresentationSections::Summary(invalid,unchanged,error)||error.isEmpty()||unchanged.replacements.size()!=1||!unchanged.shapeWidths.isEmpty())return 7;
    invalid=Sample(4,false);invalid.vecWeak.push_back(invalid.vecWeak[0]);
    if(HistoricalTaxPresentationSections::Summary(invalid,unchanged,error)||error.isEmpty()||unchanged.replacements[0].slide!=77)return 8;
    const QString preserved=output+"/preserved.bin";QFile prior(preserved);if(!prior.open(QIODevice::WriteOnly))return 9;prior.write("previous");prior.close();
    PresentationTemplatePlan broken;PresentationTemplateShapeWidth missing;missing.slide=102;missing.shapeId=99999;missing.width=1;broken.shapeWidths.append(missing);
    if(NativePresentationTemplate::Write(templates.absoluteFilePath("sw_commercial.pptx"),preserved,broken,error)||error.isEmpty())return 10;
    if(!prior.open(QIODevice::ReadOnly)||prior.readAll()!="previous")return 11;
    prior.close();
    for(int failure=0;failure<3;++failure)
    {
        broken.shapeWidths[0].shapeId=8;
        broken.shapeWidths[0].width=failure==0?-1:1;
        broken.shapeWidths[0].expectedPreset=failure==1?QStringLiteral("ellipse"):QStringLiteral("roundRect");
        broken.shapeWidths[0].slide=failure==2?999:102;
        if(NativePresentationTemplate::Write(templates.absoluteFilePath("sw_commercial.pptx"),preserved,broken,error)||error.isEmpty())return 12;
        if(!prior.open(QIODevice::ReadOnly)||prior.readAll()!="previous")return 13;
        prior.close();
    }
    QTextStream(stdout)<<"PASS 60 native tax summary files; invalid result/shape preserves prior output"<<endl;
    return 0;
}
