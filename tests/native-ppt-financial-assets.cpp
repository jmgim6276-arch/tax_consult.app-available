#include "historicalfinancialassetschapter.h"
#include "historicalpresentationsections.h"
#include "nativepresentationwriter.h"
#include "legacy-ppt/cwtjdccwppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include "legacy-ppt/legacypptruntime.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <QRegularExpression>
#include <algorithm>
#include <limits>
#include <random>
QDateTime g_timeStart=QDateTime::currentDateTime();
static std::mt19937 generator;
int NarrativeOracleRandom(int maximum){return std::uniform_int_distribution<int>(0,maximum)(generator);}
QString Literal(const QString& value){QJsonArray a;a.append(value);QString s=QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));return s.mid(1,s.size()-2);}
CWBB Sample(int count,bool yuan,int variant)
{
    CWBB report;report.zcfzb.strGS=QStringLiteral("匿名资产章节测试");
    report.zcfzb.dateSSQStart=QDate(2026,1,1);report.zcfzb.dateSSQEnd=QDate(2026,6,30);
    report.zcfzb.strDW=yuan?QStringLiteral("元"):QStringLiteral("万元");
    report.zcfzb.strQCName=QStringLiteral("年初余额");report.zcfzb.strQMName=QStringLiteral("期末余额");
    ZCFZB_Item group;group.strName=QStringLiteral("流动资产合计");
    const QStringList names={QStringLiteral("货币资金"),QStringLiteral("应收账款"),QStringLiteral("存货"),
        QStringLiteral("其他应收款"),QStringLiteral("固定资产"),QStringLiteral("无形资产"),
        QStringLiteral("长期待摊费用"),QStringLiteral("长期股权投资"),QStringLiteral("债权投资")};
    for(int i=0;i<count;++i){ZCFZB_Item item;item.strName=names[i];
        item.dqc=(variant&&i==0?-12.5:variant&&i%2==0?0:50.25+i*4)*(yuan?10000:1);
        item.dqm=(variant&&i==2?0:55.75+i*6)*(yuan?10000:1);
        group.vecSubItem.push_back(item);group.dqc+=item.dqc;group.dqm+=item.dqm;}
    // Both-zero non-inventory and negative-closing subjects must be omitted.
    ZCFZB_Item zero;zero.strName=QStringLiteral("交易性金融资产");group.vecSubItem.push_back(zero);
    ZCFZB_Item negative;negative.strName=QStringLiteral("衍生金融资产");negative.dqc=4;negative.dqm=-2;group.vecSubItem.push_back(negative);
    report.zcfzb.vecItem.push_back(group);
    ZCFZB_Item total;total.strName=QStringLiteral("资产总计");total.dqc=group.dqc;total.dqm=group.dqm;
    report.zcfzb.vecItem.push_back(total);
    ZCFZB_Item liabilities;liabilities.strName=QStringLiteral("流动负债合计");
    liabilities.dqc=20*(yuan?10000:1);liabilities.dqm=30*(yuan?10000:1);
    report.zcfzb.vecItem.push_back(liabilities);return report;
}
bool Compare(const std::vector<QString>& lines,const PresentationTemplatePlan& plan)
{
    QMap<QString,QString> values;QVector<QStringList> rows;
    for(const QString& line:lines){const int pos=line.indexOf(" = ");if(pos<0)continue;
        if(line.trimmed().startsWith("replace_map_zzcbh_gjxm")){
            const QJsonDocument d=QJsonDocument::fromJson(line.mid(pos+3).toUtf8());if(!d.isObject())return false;
            const QJsonObject o=d.object();for(auto it=o.begin();it!=o.end();++it)values[it.key()]=it.value().toString();
        } else if(line.trimmed().startsWith("zzcbh_gjxm_table_data")){
            const QJsonDocument d=QJsonDocument::fromJson(line.mid(pos+3).toUtf8());if(!d.isArray())return false;
            for(const auto& r:d.array()){QStringList row;for(const auto& v:r.toArray())row.append(v.toString());rows.append(row);}
        }
    }
    // Archived four-card templates omit keys n-6/n-7. Its Python helper
    // ignores these map entries; compare every field that exists on that page.
    if(plan.replacements.size()==1 && plan.replacements[0].slide==5) {
        if(values.size()!=32 || plan.replacements[0].values.size()!=24)return false;
        for(int item=1;item<=4;++item)for(int field:{6,7})values.remove(QString::number(item)+"-"+QString::number(field));
    }
    QMap<QString,QString> actual;for(const auto& r:plan.replacements)for(auto it=r.values.begin();it!=r.values.end();++it)actual[it.key()]=it.value().text;
    if(values!=actual){for(auto it=values.begin();it!=values.end();++it) if(actual.value(it.key())!=it.value()) QTextStream(stderr)<<it.key()<<" original="<<it.value()<<" native="<<actual.value(it.key())<<endl;return false;}
    return rows.isEmpty()?plan.tables.isEmpty():plan.tables.size()==1&&rows==plan.tables[0].rows;
}
int main(int argc,char** argv)
{
    QApplication app(argc,argv);if(app.arguments().size()!=3)return 1;
    const QString templates=app.arguments()[1],root=QDir(app.arguments()[2]).absolutePath();
    QDir().mkpath(root);QFile scriptFile(root+"/oracle.py");if(!scriptFile.open(QIODevice::WriteOnly))return 2;
    QTextStream script(&scriptFile);script.setCodec("UTF-8");
    script<<"import os\nfrom pptx import Presentation\nfrom pptx.util import Cm,Pt,Inches\nfrom pptx.dml.color import RGBColor\nfrom pptx.oxml.ns import nsdecls\nfrom pptx.oxml import parse_xml\n"<<CWTJ_Base_ppt::InsertTableFun()<<"\n"<<CWTJ_Base_ppt::AdjustTableRowHeights()<<"\n";
    int comparisons=0,packages=0;
    for(int count=0;count<=9;++count)for(int unit=0;unit<2;++unit)for(int variant=0;variant<2;++variant)
        for(int seed:{0,7})for(int theme=6;theme<=10;++theme){
        CWBB report=Sample(count,unit!=0,variant);QString error;
        const auto appearance=static_cast<ENUM_Report_Theme>(theme);
        const QString name=QString("case-%1-%2-%3-%4-%5").arg(count).arg(unit).arg(variant).arg(seed).arg(theme);
        const QString job=root+"/"+name;QDir().mkpath(job+"/report/pic");LegacyPptRuntime::Begin(job);
        std::vector<ZCFZB_Item> selected;
        if(!CWTJ_DC_CW_ppt::GenZCFZB_zzcbh_gjxm_png(report,selected,error,ehy_QT,appearance))return 3;
        generator.seed(seed);std::vector<QString> lines;std::vector<int> deleted;
        if(!CWTJ_DC_CW_ppt::GenZCFZB_zzcbh_gjxm(report,selected,lines,deleted,error,ehy_QT,appearance))return 4;
        QStringList palette={"#336699","#cc9933","#559944","#aa4488"};
        if(count){QFile f(job+"/chart-1.py");if(!f.open(QIODevice::ReadOnly))return 13;
            const QString source=QString::fromUtf8(f.readAll());
            QRegularExpression colors("color='(#[A-Fa-f0-9]{6})', zorder=3");
            auto matches=colors.globalMatch(source);
            for(int i=0;i<2;++i){if(!matches.hasNext())return 14;palette[i]=matches.next().captured(1);}}
        generator.seed(seed);FinancialAssetsChartData chart;PresentationTemplatePlan plan;
        if(!HistoricalFinancialAssetsChapter::Build(report,ehy_QT,appearance,palette,chart,plan,error))return 5;
        QVector<int> expected;for(int n:deleted)expected.append(n);std::sort(expected.begin(),expected.end());auto actual=plan.deletedSlides;std::sort(actual.begin(),actual.end());
        if(expected!=actual||!Compare(lines,plan)){QTextStream(stderr)<<"Mismatch "<<name<<endl;return 6;}
        if(count){QFile chartSource(job+"/chart-1.py");if(!chartSource.open(QIODevice::ReadOnly))return 7;
            const QString source=QString::fromUtf8(chartSource.readAll());
            QStringList assignments;for(const QString& line:source.split('\n'))if(line.trimmed().startsWith("categories = [") || line.trimmed().startsWith(chart.openingLabel+" = [") || line.trimmed().startsWith(chart.closingLabel+" = ["))assignments.append(line.trimmed());
            if(assignments.size()<3)return 8;
            QJsonArray categories,opening,closing;
            for(const QString& v:chart.categories)categories.append(v);for(double v:chart.opening)opening.append(v);for(double v:chart.closing)closing.append(v);
            const QJsonArray arrays[]={categories,opening,closing};
            for(int i=0;i<3;++i){QString raw=assignments[i].mid(assignments[i].indexOf('['));raw.replace(", ]","]");
                if(QJsonDocument::fromJson(raw.toUtf8()).array()!=arrays[i]){QTextStream(stderr)<<name<<" data "<<i<<": "<<raw<<endl;return 9;}}
        }
        QByteArray png;
        if(count && !HistoricalFinancialAssetsChapter::Render(chart,png,error)) {
            QTextStream(stderr)<<name<<": "<<error<<endl;return 15;
        }
        ++comparisons;
        if(!count||unit!=1||variant!=1||seed!=7)continue;
        if(!HistoricalFinancialAssetsChapter::AppendImage(chart,png,plan,error)){QTextStream(stderr)<<error<<endl;return 10;}
        QFile image(job+"/report/pic/zcgjxm.png");image.open(QIODevice::WriteOnly);image.write(png);image.close();
        HistoricalPresentationSections::Cover(report,false,false,plan);
        plan.deletedSlides.clear();for(int i=1;i<40;++i)if(i!=qMin(count+1,6))plan.deletedSlides.append(i);
        const QString output=root+"/"+name+"-native.pptx";
        if(!NativePresentationWriter::Write(output,templates,false,appearance,plan,error)){QTextStream(stderr)<<error<<endl;return 11;}
        std::vector<QString> cover;CWTJ_DC_CW_ppt::GenTitle(report,false,cover,error);
        script<<"def case_"<<count<<"_"<<theme<<"():\n    prs = Presentation("<<Literal(QDir(templates).filePath(NativePresentationWriter::TemplateFileName(false,appearance)))<<")\n";
        for(const QString& line:cover)script<<line<<"\n";for(const QString& line:lines)script<<line<<"\n";
        for(auto it=plan.deletedSlides.rbegin();it!=plan.deletedSlides.rend();++it)script<<CWTJ_Base_ppt::DeletePage(*it)<<"\n";
        script<<"    prs.save("<<Literal(root+"/"+name+"-reference.pptx")<<")\ncase_"<<count<<"_"<<theme<<"()\n";
        ++packages;
    }
    CWBB invalid=Sample(1,true,0);invalid.zcfzb.vecItem[0].vecSubItem[0].dqm=std::numeric_limits<double>::infinity();
    FinancialAssetsChartData chart;chart.title="sentinel";PresentationTemplatePlan plan;plan.deletedSlides.append(39);QString error;
    if(HistoricalFinancialAssetsChapter::Build(invalid,ehy_QT,etheme_ppt_commercial,{},chart,plan,error)||chart.title!="sentinel"||plan.deletedSlides!=QVector<int>{39})return 12;
    FinancialAssetsChartData crowded;
    crowded.openingColor=Qt::blue;crowded.closingColor=Qt::red;
    for(int i=0;i<30;++i){crowded.categories.append(QStringLiteral("资产"));crowded.opening.append(0);crowded.closing.append(0);}
    QByteArray unchanged("sentinel");
    if(HistoricalFinancialAssetsChapter::Render(crowded,unchanged,error)||error.isEmpty()||unchanged!="sentinel")return 16;
    QTextStream(stdout)<<"PASS "<<comparisons<<" original chapter/data comparisons; "<<packages<<" native chapter decks; nonfinite rollback"<<endl;
    return 0;
}
