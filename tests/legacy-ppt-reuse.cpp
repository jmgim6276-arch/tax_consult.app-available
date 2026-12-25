#include "legacypresentationrenderer.h"
#include "legacyfinancialanalysisengine.h"
#include "swtjzb.h"
#include <QApplication>
#include <QDir>
#include <QTextStream>
#include <QFileInfo>
#include <QFile>
#include <QTemporaryDir>
#include "legacy-ppt/cwtjbaseppt.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

// Exercise the actual replacement map. Embedded punctuation must stay text.
static bool RiskParagraphs()
{
    const QString risk = QStringLiteral("检查\"项目\"及反斜杠\\路径");
    const QString advice = QStringLiteral("第一步\n第二步");
    for (const QString& gap : QStringList{QString(), QStringLiteral("\n                "), QStringLiteral("\r\n\t")}) {
        const QString separator = QStringLiteral("</p>") + gap + QStringLiteral("<p class=\"text-gray-600 text-lg\">");
        for (const auto level : {efx_nofx, efx_dfx, efx_gfx}) {
            std::vector<QString> lines;
            std::vector<int> removed;
            CWTJ_Base_ppt::FXCL("risk_map", risk + separator + advice, level, 23, lines, removed);
            if (lines.size() < 2 || !lines[1].startsWith("    risk_map = ")) return false;
            const auto map = QJsonDocument::fromJson(lines[1].mid(lines[1].indexOf('{')).toUtf8()).object();
            if (level != efx_nofx && map["1"].toString() != risk) return false;
            const QString expected = (level == efx_nofx ? risk : QString()) + advice + QStringLiteral("。");
            if (map["suggest"].toString() != expected) return false;
        }
        QStringList many;
        for (int i = 0; i < 6; ++i) many << risk + QString::number(i);
        many << advice;
        std::vector<QString> lines;
        std::vector<int> removed;
        CWTJ_Base_ppt::FXCL("risk_map", many.join(separator), efx_gfx, 23, lines, removed);
        if (lines.size() != 1 || !lines[0].contains("queue_tax_risk_pages")) return false;
        const int at = lines[0].indexOf('[');
        if (at < 0 || QJsonDocument::fromJson(lines[0].mid(at, lines[0].lastIndexOf(']') - at + 1).toUtf8())
                .array() != QJsonArray::fromStringList(many)) return false;
    }
    return true;
}

QDateTime g_timeStart = QDateTime::currentDateTime();
void AddBalanceRow(CWBB& report, const QString& name, double opening, double closing)
{
    ZCFZB_Item item;
    item.strName = name;
    item.dqc = opening;
    item.dqm = closing;
    report.zcfzb.vecItem.push_back(item);
}

int main(int argc, char** argv) {
 QApplication app(argc,argv);
 if(app.arguments().size()!=6) return 1;
 LegacyPresentationOptions options;
 options.pythonPath=app.arguments()[1];
 options.templateDirectory=app.arguments()[2];
 const QString output=app.arguments()[3];
 const int theme=app.arguments()[4].toInt();
 options.financialTheme=static_cast<ENUM_Report_Theme>(theme);
 options.taxTheme=options.financialTheme;
 const QString mode=app.arguments()[5];
 if(!QDir().mkpath(output))return 2;
    CWBB report;
    report.zcfzb.strGS = QStringLiteral("匿名测试企业");
    report.zcfzb.dateSSQStart = QDate(2026, 1, 1);
    report.zcfzb.dateSSQEnd = QDate(2026, 6, 30);
    report.zcfzb.strQCName = QStringLiteral("期初金额");
    report.zcfzb.strQMName = QStringLiteral("期末金额");
    if (mode==QStringLiteral("unit-headings")) {
        report.zcfzb.strQCName = QStringLiteral("年初余额（元）");
        report.zcfzb.strQMName = QStringLiteral("期末余额（元）");
    }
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
    // Offset the debit balance with a payable. Keep both statements balanced.
    const bool compactRisk = mode == QStringLiteral("compact-risk");
    if (compactRisk && !RiskParagraphs()) return 7;
    AddBalanceRow(report, QStringLiteral("应付账款"), 70000.0, compactRisk ? 597000.0 : 88000.0);
    AddBalanceRow(report, QStringLiteral("应交税费"), 18000.0, 21000.0);
    AddBalanceRow(report, QStringLiteral("其他应付款"), 12000.0, compactRisk ? -500000.0 : 9000.0);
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


 // Dense fixture exercises the original nine-subject financial table and chart.
 if(mode==QStringLiteral("dense")) {
  const QStringList names={QStringLiteral("其他应收款"),QStringLiteral("长期待摊费用"),
                          QStringLiteral("长期股权投资"),QStringLiteral("债权投资")};
  double opening=0,closing=0;
  for(int i=0;i<names.size();++i){ZCFZB_Item item;item.strName=names[i];
   item.dqc=10000.0*(i+1);item.dqm=12000.0*(i+1);
   report.zcfzb.vecItem[0].vecSubItem.push_back(item);opening+=item.dqc;closing+=item.dqm;}
  report.zcfzb.vecItem[0].dqc+=opening;report.zcfzb.vecItem[0].dqm+=closing;
  for(auto& item:report.zcfzb.vecItem) {
   if(item.strName==QStringLiteral("资产合计")||item.strName==QStringLiteral("所有者权益合计")){
    item.dqc+=opening;item.dqm+=closing;
    for(auto& detail:item.vecSubItem)if(detail.strName==QStringLiteral("未分配利润")){
     detail.dqc+=opening;detail.dqm+=closing;
    }
   }
  }
 }
 CWZT_RESULT financial;
 SWFX_RESULT tax;
 QString error;
 if(!LegacyFinancialAnalysisEngine::Analyze(report,ehy_QT,financial,error))return 3;
 SWTJ_ZB rules;
 rules.GetZHFXZB(report,tax,ehy_QT,eqylx_ybnsr,eqysx_ybqy,edq_sq);
 if(mode==QStringLiteral("empty-summary")) financial=CWZT_RESULT();
 if(mode==QStringLiteral("special")) {
  report.zcfzb.strGS=QStringLiteral("匿名\"A\"\\测试{1+2}");
  financial.strEnding=QStringLiteral("引号'与\"及{1+2}\n第二行");
 }
 if(mode==QStringLiteral("missing-runtime"))options.pythonPath+=QStringLiteral(".missing");
 if(mode==QStringLiteral("missing-template"))options.templateDirectory+=QStringLiteral("/missing");
 QTemporaryDir oneTemplate;
 if(mode==QStringLiteral("missing-tax-template")) {
  if(!oneTemplate.isValid() || !QFile::copy(QDir(options.templateDirectory).filePath(QStringLiteral("cw_commercial.pptx")),
       QDir(oneTemplate.path()).filePath(QStringLiteral("cw_commercial.pptx"))))return 6;
  options.templateDirectory=oneTemplate.path();
 }
 if(mode==QStringLiteral("timeout"))options.timeoutMs=1;
 const QString cw=QDir(output).filePath(QStringLiteral("financial.pptx"));
 const QString sw=QDir(output).filePath(QStringLiteral("tax.pptx"));
 bool ok=LegacyPresentationRenderer::Render(report,financial,tax,ehy_QT,eqylx_ybnsr,eqysx_ybqy,edq_sq,options,compactRisk ? QString() : cw,sw,error);
 bool expectedFailure=mode.startsWith(QStringLiteral("missing-"))||mode==QStringLiteral("timeout");
 if(expectedFailure) {
  if(ok||error.isEmpty()||QFileInfo::exists(cw)||QFileInfo::exists(sw))return 4;
  QTextStream(stdout)<<"PASS explicit failure, no partial outputs: "<<mode<<endl;
 } else {
  if(!ok){QTextStream(stderr)<<error<<endl;return 5;}
  QTextStream(stdout)<<"PASS archived financial/tax runtime: "<<mode<<" theme="<<theme<<" score="<<tax.nfs<<endl;
 }
 return 0;
}
