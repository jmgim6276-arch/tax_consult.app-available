#include "historicalpresentationnarrative.h"
#include "historicalpresentationcharts.h"
#include "legacy-ppt/cwtjdccwppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTextStream>
#include <random>

QDateTime g_timeStart = QDateTime::currentDateTime();
static std::mt19937 generator;
int NarrativeOracleRandom(int maximum)
{ return std::uniform_int_distribution<int>(0,maximum)(generator); }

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

QString Literal(const QString& text)
{
    QJsonArray a; a.append(text);
    const QString json=QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));
    return json.mid(1,json.size()-2);
}

bool Compare(const std::vector<QString>& original, const PresentationTemplateReplacement& candidate)
{
    QMap<QString,QString> values;
    for(const QString& line:original)
    {
        const int start=line.indexOf(" = {");
        if(start<0 || !line.trimmed().startsWith("replace_map")) continue;
        QJsonParseError error;
        const QJsonDocument document=QJsonDocument::fromJson(line.mid(start+3).toUtf8(),&error);
        if(error.error!=QJsonParseError::NoError || !document.isObject()) return false;
        const auto object=document.object();
        for(auto it=object.begin();it!=object.end();++it) values[it.key()]=it.value().toString();
    }
    if(values.size()!=candidate.values.size()) return false;
    for(auto it=values.begin();it!=values.end();++it)
        if(!candidate.values.contains(it.key()) || candidate.values[it.key()].text!=it.value())
        { QTextStream(stderr)<<"Text mismatch key "<<it.key()<<"\noriginal="<<it.value()<<"\nnative="<<candidate.values[it.key()].text<<endl; return false; }
    return true;
}

int main(int argc,char** argv)
{
    QApplication app(argc,argv);
    if(app.arguments().size()!=4) return 1;
    const QDir templates(app.arguments()[1]);
    const QString output=QDir(app.arguments()[2]).absolutePath();
    const QDir charts(app.arguments()[3]);
    if(!QDir().mkpath(output)) return 2;
    QFile oracle(output+"/oracle.py");
    if(!oracle.open(QIODevice::WriteOnly)) return 3;
    QTextStream script(&oracle); script.setCodec("UTF-8");
    script<<"import os\nfrom pptx import Presentation\nfrom pptx.util import Cm\n";
    const QStringList themes={"commercial","dark","red","green","white"};
    int comparisons=0,packages=0;
    for(int variant=0;variant<18;++variant) for(unsigned seed : {0u,1u,7u,19u})
    {
        CWBB report=Sample(variant%6);
        report.lrb.bSQIsBNLJ=variant>=6 && variant<12;
        if(report.lrb.bSQIsBNLJ) report.lrb.strSQName=QStringLiteral("本年累计");
        if(variant>=12)
        {
            for(auto& item:report.zcfzb.vecItem) item.dqm=item.dqc;
            if(variant%3==0) report.lrb.dlrze_bq=report.lrb.djlr_bq=report.lrb.dyylr_bq;
            if(variant%3==1) report.lrb.djlr_bq=report.lrb.dyylr_bq;
            if(variant%3==2) report.lrb.dlrze_bq=report.lrb.dyylr_bq;
        }
        generator.seed(seed);
        PresentationTemplatePlan plan;
        HistoricalPresentationNarrative::FinancialOverviews(report,plan);
        generator.seed(seed);
        std::vector<QString> lines[3]; std::vector<int> deleted; QString error;
        if(!CWTJ_DC_CW_ppt::GenZCFZB_zzcbh(report,lines[0],deleted,error,ehy_QT,etheme_ppt_commercial)
            || !CWTJ_DC_CW_ppt::GenZCFZB_zfzbh(report,lines[1],deleted,error,ehy_QT,etheme_ppt_commercial)
            || !CWTJ_DC_CW_ppt::GenLRB_whole(report,lines[2],deleted,error,ehy_QT,etheme_ppt_commercial)) return 4;
        if(plan.replacements.size()!=3 || !deleted.empty()) return 5;
        for(int i=0;i<3;++i) if(!Compare(lines[i],plan.replacements[i]))
        { QTextStream(stderr)<<"variant="<<variant<<" seed="<<seed<<" chapter="<<i<<endl; return 6; }
        ++comparisons;
        if(seed!=7 || (variant!=0 && variant!=1 && variant!=2 && variant!=6 && variant!=12 && variant!=17)) continue;
        for(int i=0;i<40;++i) if(i!=1 && i!=7 && i!=18) plan.deletedSlides.append(i);
        for(const QString& theme:themes)
        {
            const QString name=QString("%1-%2").arg(variant).arg(theme);
            const QString source=templates.absoluteFilePath("cw_"+theme+".pptx");
            if(!NativePresentationTemplate::Write(source,output+"/"+name+"-native.pptx",plan,error))
            { QTextStream(stderr)<<error<<endl; return 7; }
            script<<"def case_"<<variant<<"_"<<theme<<"():\n    prs = Presentation("<<Literal(source)<<")\n";
            for(int chapter=0;chapter<3;++chapter) for(const QString& line:lines[chapter]) script<<line<<"\n";
            for(int i=plan.deletedSlides.size()-1;i>=0;--i) script<<CWTJ_Base_ppt::DeletePage(plan.deletedSlides[i])<<"\n";
            script<<"    prs.save("<<Literal(output+"/"+name+"-original.pptx")<<")\ncase_"<<variant<<"_"<<theme<<"()\n";
            ++packages;
            if(variant<6)
            {
                PresentationTemplatePlan complete=plan;
                script<<"def combined_"<<variant<<"_"<<theme<<"():\n    prs = Presentation("<<Literal(source)<<")\n";
                for(int chapter=0;chapter<3;++chapter) for(const QString& line:lines[chapter]) script<<line<<"\n";
                const QString caseDir=charts.absoluteFilePath(QString("case-%1-%2").arg(variant%6).arg(themes.indexOf(theme)+6));
                const QStringList pictures={"zzcbh.png","zfzbh.png","lrbwhole.png"};
                for(int kind=0;kind<3;++kind)
                {
                    QFile png(caseDir+QString("/native-%1.png").arg(kind));
                    if(!png.open(QIODevice::ReadOnly)
                            || !HistoricalPresentationCharts::AppendOverviewImage(static_cast<HistoricalOverviewChart>(kind),png.readAll(),complete,error)) return 9;
                    script<<"    slide = prs.slides["<<(kind==2?18:kind==0?1:7)<<"]\n    image_path = "<<Literal(caseDir+"/report/pic/"+pictures[kind])<<"\n";
                    script<<CWTJ_Base_ppt::InsertPng("slide","image_path",kind==2?50:118,kind==2?130:122,kind==2?600:405)<<"\n";
                }
                if(!NativePresentationTemplate::Write(source,output+"/"+name+"-combined-native.pptx",complete,error)) return 10;
                for(int i=plan.deletedSlides.size()-1;i>=0;--i) script<<CWTJ_Base_ppt::DeletePage(plan.deletedSlides[i])<<"\n";
                script<<"    prs.save("<<Literal(output+"/"+name+"-combined-original.pptx")<<")\ncombined_"<<variant<<"_"<<theme<<"()\n";
            }
        }
    }
    QTextStream(stdout)<<"PASS "<<comparisons<<" controlled narrative cases (216 chapters); generated "<<packages<<" native packages"<<endl;
    return comparisons==72 && packages==30 ? 0 : 8;
}
