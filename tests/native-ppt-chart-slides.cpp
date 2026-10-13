#include "historicalpresentationcharts.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QTextStream>

QDateTime g_timeStart = QDateTime::currentDateTime();
QString Literal(const QString& text)
{
    QJsonArray a; a.append(text);
    const QString json=QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));
    return json.mid(1,json.size()-2);
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);
    if(app.arguments().size()!=4) return 1;
    const QDir templates(app.arguments()[1]), charts(app.arguments()[2]);
    const QString output=QDir(app.arguments()[3]).absolutePath();
    if(!QDir().mkpath(output)) return 2;
    QFile scriptFile(output+"/oracle.py");
    if(!scriptFile.open(QIODevice::WriteOnly)) return 3;
    QTextStream script(&scriptFile); script.setCodec("UTF-8");
    script<<"import os\nfrom pptx import Presentation\nfrom pptx.util import Cm\n";
    const QStringList themes={"commercial","dark","red","green","white"};
    const QStringList originalFiles={"zzcbh.png","zfzbh.png","lrbwhole.png"};
    for(int variant=0;variant<6;++variant) for(int theme=0;theme<5;++theme)
        for(bool sameImage : {true,false})
    {
        const QString name=QString("%1-%2-%3").arg(variant).arg(theme+6).arg(sameImage?"placement":"candidate");
        const QString source=templates.absoluteFilePath("cw_"+themes[theme]+".pptx");
        const QString caseDir=charts.absoluteFilePath(QString("case-%1-%2").arg(variant).arg(theme+6));
        PresentationTemplatePlan plan; QString error;
        script<<"def case_"<<variant<<"_"<<theme<<"_"<<(sameImage?1:0)<<"():\n    prs = Presentation("<<Literal(source)<<")\n";
        for(int kind=0;kind<3;++kind)
        {
            // Placement isolates editor geometry using the same original PNG.
            // Candidate uses Qt PNG; the oracle always inserts the original PNG.
            const QString reference=caseDir+"/report/pic/"+originalFiles[kind];
            QFile png(sameImage?reference:caseDir+QString("/native-%1.png").arg(kind));
            if(!png.open(QIODevice::ReadOnly)) return 4;
            if(!HistoricalPresentationCharts::AppendOverviewImage(static_cast<HistoricalOverviewChart>(kind),png.readAll(),plan,error))
            { QTextStream(stderr)<<error<<endl; return 5; }
            const int slide=kind==2?18:kind==0?1:7;
            script<<"    slide = prs.slides["<<slide<<"]\n    image_path = "<<Literal(reference)<<"\n";
            script<<CWTJ_Base_ppt::InsertPng("slide","image_path",kind==2?50:118,kind==2?130:122,kind==2?600:405)<<"\n";
        }
        for(int i=0;i<40;++i) if(i!=1 && i!=7 && i!=18) plan.deletedSlides.append(i);
        for(int i=plan.deletedSlides.size()-1;i>=0;--i) script<<CWTJ_Base_ppt::DeletePage(plan.deletedSlides[i])<<"\n";
        if(!NativePresentationTemplate::Write(source,output+"/"+name+"-native.pptx",plan,error))
        { QTextStream(stderr)<<error<<endl; return 6; }
        script<<"    prs.save("<<Literal(output+"/"+name+"-original.pptx")<<")\ncase_"<<variant<<"_"<<theme<<"_"<<(sameImage?1:0)<<"()\n";
        QTextStream(stdout)<<"PASS native chart slides: "<<name<<endl;
    }
    PresentationTemplatePlan prior; PresentationTemplateImage marker; marker.name="unchanged"; prior.images.append(marker);
    QString error;
    if(HistoricalPresentationCharts::AppendOverviewImage(HistoricalOverviewChart::Assets,"invalid",prior,error)
            || error.isEmpty() || prior.images.size()!=1 || prior.images[0].name!="unchanged") return 7;
    return 0;
}
