#include "app/historicaltaxsource.h"
#include "archivedtaxsource.h"
#include "app/historicaltaxrenderer.h"
#include "app/historicalhtmlrenderer.h"
#include "swtjzb.h"
#include <random>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
static std::set<int> observedEnums;
void OracleEnum(int value){observedEnums.insert(value);}
static QString capturedSpec,capturedTemplate;
void OracleCapture(const QString& spec,const QString& html){capturedSpec=spec;capturedTemplate=html;}
static std::mt19937 oracleRandom(1);
static unsigned oracleSeed=1;
unsigned OracleSeed(){return oracleSeed;}
int OracleInt(int max){return std::uniform_int_distribution<int>(0,max)(oracleRandom);}
void Reset(unsigned seed){oracleSeed=seed;oracleRandom.seed(seed);}
QDateTime g_timeStart=QDateTime::currentDateTime();
void AddBalanceRow(CWBB& report, const QString& name, double opening, double closing)
{
    ZCFZB_Item item;
    item.strName = name;
    item.dqc = opening;
    item.dqm = closing;
    report.zcfzb.vecItem.push_back(item);
}


bool Write(QString file,QString data){QFile f(file);return f.open(QIODevice::WriteOnly)&&f.write(data.toUtf8())>=0;}
int main(int argc,char**argv){QApplication app(argc,argv);if(app.arguments().size()<2 || app.arguments().size()>3)return 1;
const bool focused=app.arguments().size()==3 && app.arguments()[2]=="--focused";
if(app.arguments().size()==3 && !focused)return 1;
QDir().mkpath(app.arguments()[1]);QDir::setCurrent(app.arguments()[1]);
    CWBB report;
    report.zcfzb.strGS = QStringLiteral("匿名测试企业");
    report.zcfzb.dateSSQStart = QDate(2026, 1, 1);
    report.zcfzb.dateSSQEnd = QDate(2026, 6, 30);
    report.zcfzb.strQCName = QStringLiteral("期初金额");
    report.zcfzb.strQMName = QStringLiteral("期末金额");
    report.zcfzb.strDW = QStringLiteral("元");
    AddBalanceRow(report, QStringLiteral("货币资金"), 200000.0, 260000.0);
    AddBalanceRow(report, QStringLiteral("应收账款"), 120000.0, 150000.0);
    AddBalanceRow(report, QStringLiteral("预付账款"), 20000.0, 18000.0);
    AddBalanceRow(report, QStringLiteral("存货"), 80000.0, 72000.0);
    AddBalanceRow(report, QStringLiteral("流动资产合计"), 420000.0, 500000.0);
    AddBalanceRow(report, QStringLiteral("固定资产"), 280000.0, 260000.0);
    AddBalanceRow(report, QStringLiteral("无形资产"), 30000.0, 25000.0);
    AddBalanceRow(report, QStringLiteral("非流动资产合计"), 330000.0, 300000.0);
    AddBalanceRow(report, QStringLiteral("资产合计"), 750000.0, 800000.0);
    AddBalanceRow(report, QStringLiteral("短期借款"), 100000.0, 90000.0);
    AddBalanceRow(report, QStringLiteral("应付账款"), 70000.0, 88000.0);
    AddBalanceRow(report, QStringLiteral("应交税费"), 18000.0, 21000.0);
    AddBalanceRow(report, QStringLiteral("其他应付款"), 12000.0, 9000.0);
    AddBalanceRow(report, QStringLiteral("流动负债合计"), 240000.0, 250000.0);
    AddBalanceRow(report, QStringLiteral("非流动负债合计"), 60000.0, 50000.0);
    AddBalanceRow(report, QStringLiteral("负债合计"), 300000.0, 300000.0);
    AddBalanceRow(report, QStringLiteral("实收资本"), 300000.0, 300000.0);
    AddBalanceRow(report, QStringLiteral("未分配利润"), 150000.0, 200000.0);
    AddBalanceRow(report, QStringLiteral("所有者权益合计"), 450000.0, 500000.0);

    // Match the parser's grouped model: detail rows belong to the following
    // subtotal. The historical renderer reads these groups via Get_xm().
    std::vector<ZCFZB_Item> grouped, details;
    for (ZCFZB_Item item : report.zcfzb.vecItem)
    {
        if (!item.strName.contains(QStringLiteral("合计")))
            details.push_back(item);
        else
        {
            item.vecSubItem = details;
            details.clear();
            grouped.push_back(item);
        }
    }
    report.zcfzb.vecItem = grouped;

    report.lrb.strBQName = QStringLiteral("本期金额");
    report.lrb.strSQName = QStringLiteral("上期金额");
    report.lrb.strDW = QStringLiteral("元");
    report.lrb.bNB = false;
    report.lrb.dyysr_bq = 1200000.0;
    report.lrb.dyysr_sq = 1000000.0;
    report.lrb.dyycb_bq = 720000.0;
    report.lrb.dyycb_sq = 650000.0;
    report.lrb.dsjjfj_bq = 18000.0;
    report.lrb.dsjjfj_sq = 15000.0;
    report.lrb.dxsfy_bq = 90000.0;
    report.lrb.dxsfy_sq = 80000.0;
    report.lrb.dglfy_bq = 110000.0;
    report.lrb.dglfy_sq = 100000.0;
    report.lrb.dyffy_bq = 60000.0;
    report.lrb.dyffy_sq = 45000.0;
    report.lrb.dcwfy_bq = 12000.0;
    report.lrb.dcwfy_sq = 14000.0;
    report.lrb.dyylr_bq = 190000.0;
    report.lrb.dyylr_sq = 130000.0;
    report.lrb.dlrze_bq = 195000.0;
    report.lrb.dlrze_sq = 132000.0;
    report.lrb.dsdsfy_bq = 32000.0;
    report.lrb.dsdsfy_sq = 22000.0;
    report.lrb.djlr_bq = 163000.0;
    report.lrb.djlr_sq = 110000.0;



QString resourceError;if(!QFile::exists("assets/historical/echarts.min.js") && !HistoricalHtmlRenderer::WriteAssets(QDir::currentPath(),resourceError)){QTextStream(stderr)<<resourceError;return 8;}
for(int sample=0;sample<(focused?4:5);++sample)for(int seed=0;seed<(focused?4:8);++seed)for(int theme=0;theme<6;++theme){
CWBB input=report;if(!focused && sample==1){input.lrb.djlr_bq=-50000;input.lrb.dlrze_bq=-45000;input.lrb.dsdsfy_bq=-3000;}
if(!focused && sample==2){input.lrb.dyysr_bq=0;input.lrb.dyysr_sq=0;}
if(!focused && sample==3){
 input.lrb.bNB=true; input.zcfzb.dateSSQEnd=QDate(2026,12,31);
 for(auto& group:input.zcfzb.vecItem)for(auto& item:group.vecSubItem){
  if(item.strName==QStringLiteral("货币资金"))item.dqm=-25000;
  if(item.strName==QStringLiteral("应收账款"))item.dqm=-35000;
  if(item.strName==QStringLiteral("未分配利润"))item.dqm=-50000;
 }
}
if(!focused && sample==4){
 input.zcfzb.strDW=QStringLiteral("万元");input.lrb.strDW=QStringLiteral("万元");
 for(auto& group:input.zcfzb.vecItem){group.dqc/=10000;group.dqm/=10000;for(auto& item:group.vecSubItem){item.dqc/=10000;item.dqm/=10000;}}
 double* amounts[]={&input.lrb.dyysr_bq,&input.lrb.dyysr_sq,&input.lrb.dyycb_bq,&input.lrb.dyycb_sq,
 &input.lrb.dsjjfj_bq,&input.lrb.dsjjfj_sq,&input.lrb.dxsfy_bq,&input.lrb.dxsfy_sq,
 &input.lrb.dglfy_bq,&input.lrb.dglfy_sq,&input.lrb.dyffy_bq,&input.lrb.dyffy_sq,
 &input.lrb.dcwfy_bq,&input.lrb.dcwfy_sq,&input.lrb.dyylr_bq,&input.lrb.dyylr_sq,
 &input.lrb.dlrze_bq,&input.lrb.dlrze_sq,&input.lrb.dsdsfy_bq,&input.lrb.dsdsfy_sq,
 &input.lrb.djlr_bq,&input.lrb.djlr_sq};for(double* amount:amounts)*amount/=10000;
}
input.lrb.bHaveCSWHJSS=(seed%2==0);
if(focused){
 input.lrb.bHaveCSWHJSS=false;
 input.lrb.dsdsfy_bq=18000;
 // Stable, deliberately synthetic retail inputs; all findings come from the engine.
 for(auto& group:input.zcfzb.vecItem)for(auto& item:group.vecSubItem)
  if(item.strName==QStringLiteral("应交税费"))item.dqc=item.dqm=12000;
 if(sample==1){input.lrb.dyycb_bq=120000; input.lrb.dxsfy_bq=input.lrb.dglfy_bq=input.lrb.dcwfy_bq=1000;input.lrb.dsdsfy_bq=120000;}
 if(sample==2){input.lrb.dyycb_bq=1188000;input.lrb.dxsfy_bq=600000;input.lrb.dglfy_bq=300000;input.lrb.dsdsfy_bq=0;}
 if(sample==3){input.lrb.dyysr_bq=input.lrb.dyysr_sq=0;}
}
QString spec,html,error,py,archivedHtml;
SWFX_RESULT result;
SWTJ_ZB engine; Reset(seed+1);
const auto enterprise=focused?eqysx_xwqy:static_cast<ENUM_CWBB_QYSX>(seed%3);
const auto taxpayer=focused?eqylx_ybnsr:((seed%2==0)?eqylx_ybnsr:eqylx_xgm);
const auto region=focused?edq_sq:static_cast<ENUM_CWBB_DQ>(seed%3);
observedEnums.clear();
if(!engine.GetZHFXZB(input,result,ehy_KXP_LSY,taxpayer,enterprise,region))return 10;
QJsonArray enumCoverage;for(int value:observedEnums)enumCoverage.append(value);
if(focused){
 const int required[]={-1,eswfx_gmll_dfyl_gsfl,eswfx_dmll_gfyl_dsfl,eswfx_yysris0_yycbg};
 if((sample>0 && (!observedEnums.count(required[sample]) || result.nfs>=100))
   || (sample==0 && result.nfs!=100)){
  QTextStream(stderr)<<"Unexpected focused state "<<sample<<" score="<<result.nfs<<" weak="<<result.vecWeak.size()<<" enums="<<QString::fromUtf8(QJsonDocument(enumCoverage).toJson());
  for(const auto& weak:result.vecWeak)QTextStream(stderr)<<" weak-part="<<int(weak.epart);
  return 12;
 }
}
ArchivedTaxSource::s_vecPart.clear(); HistoricalTaxSource::s_vecPart.clear();
Reset(seed+1);
if(!ArchivedTaxSource::GenerateReport(input,result,false,py,archivedHtml,error,ehy_KXP_LSY,static_cast<ENUM_Report_Theme>(theme),taxpayer,enterprise,region))return 4;
QFile f(py);if(!f.open(QIODevice::ReadOnly))return 5;QString original=QString::fromUtf8(f.readAll());f.close();
const int htmlStart=original.lastIndexOf("<!DOCTYPE html>");const int htmlEnd=original.indexOf("</html>",htmlStart)+7;
Reset(seed+1);
QString finalHtml;
if(!HistoricalTaxRenderer::Build(input,result,ehy_KXP_LSY,static_cast<ENUM_Report_Theme>(theme),taxpayer,enterprise,region,finalHtml,error)){QTextStream(stderr)<<error;return 2;}
spec=capturedSpec;html=capturedTemplate;
QString name=QString("case-%1-%2-%3").arg(sample).arg(seed).arg(theme);if(html.trimmed()!=original.mid(htmlStart,htmlEnd-htmlStart).trimmed()){Write(name+".expected.html",original.mid(htmlStart,htmlEnd-htmlStart));Write(name+".actual.html",html);QTextStream(stderr)<<"template mismatch: "<<name;return 6;}
int chartStart=original.lastIndexOf("def generate_webpage():")+QString("def generate_webpage():").size();int chartEnd=original.lastIndexOf("    html_template =");
if(!Write(name+".spec",spec)||!Write(name+".template",html)||!Write(name+".archived-spec",original.mid(chartStart,chartEnd-chartStart)))return 3;
if(!Write(name+".native.html",finalHtml))return 9;
QJsonObject meta{{"sample",sample},{"seed",seed},{"theme",theme},{"score",result.nfs}};
if(focused){meta.insert("enums",enumCoverage);meta.insert("risk",result.nfs<100);meta.insert("publicRenderer",true);}
if(!Write(name+".meta.json",QString::fromUtf8(QJsonDocument(meta).toJson())))return 11;
}QTextStream(stdout)<<"PASS: "<<(focused?96:240)<<" archived/native tax templates identical; public renderer HTML generated";}
