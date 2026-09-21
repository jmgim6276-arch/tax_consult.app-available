#include "historicalpresentationsections.h"
#include "legacy-ppt/cwtjdccwppt.h"
#include "legacy-ppt/cwtjdcswppt.h"
#include "legacy-ppt/cwtjbaseppt.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QJsonArray>
#include <QJsonDocument>

QDateTime g_timeStart = QDateTime::currentDateTime();

QString Literal(const QString& text)
{
    QJsonArray a; a.append(text);
    const QString json = QString::fromUtf8(QJsonDocument(a).toJson(QJsonDocument::Compact));
    return json.mid(1, json.size()-2);
}

CWBB Sample(int variant)
{
    CWBB report;
    const int lengths[] = {8,14,15,18,19,0,12,12,12,12};
    report.zcfzb.strGS = QString(lengths[variant], QChar(0x533f));
    report.zcfzb.dateSSQEnd = QDate(2026, (variant % 4 + 1) * 3, 28);
    report.zcfzb.dateBSRQ = QDate(2025, 11, 15);
    report.lrb.bNB = variant >= 6 && variant <= 8;
    if (variant >= 7) report.zcfzb.dateSSQEnd = QDate();
    if (variant == 8) report.zcfzb.dateBSRQ = QDate();
    report.lrb.strDW = variant % 2 ? QStringLiteral("万元") : QStringLiteral("元");
    report.zcfzb.strDW = variant % 2 ? QStringLiteral("元") : QStringLiteral("万元");
    report.lrb.strSQName = variant % 2 ? QStringLiteral("本年累计") : QStringLiteral("上年同期");
    report.lrb.strBQName = QStringLiteral("本期金额");
    report.zcfzb.strQCName = QStringLiteral("年初余额");
    report.zcfzb.strQMName = QStringLiteral("期末余额");
    // Distinct values identify every column; negatives and true zero included.
    double LRB::* income[] = {&LRB::dyysr_sq, &LRB::dyysr_bq, &LRB::dyycb_sq, &LRB::dyycb_bq, &LRB::dxsfy_sq, &LRB::dxsfy_bq, &LRB::dglfy_sq, &LRB::dglfy_bq, &LRB::dcwfy_sq, &LRB::dcwfy_bq, &LRB::dyffy_sq, &LRB::dyffy_bq, &LRB::dsjjfj_sq, &LRB::dsjjfj_bq, &LRB::dyylr_sq, &LRB::dyylr_bq, &LRB::dyywsr_sq, &LRB::dyywsr_bq, &LRB::dyywzc_sq, &LRB::dyywzc_bq, &LRB::dlrze_sq, &LRB::dlrze_bq, &LRB::dsdsfy_sq, &LRB::dsdsfy_bq, &LRB::djlr_sq, &LRB::djlr_bq};
    for (int i = 0; i < 26; ++i) report.lrb.*income[i] = variant == 0 ? 0.0 : (i % 3 == 0 ? -1 : 1) * (1000 * variant + i * 17.25);
    const QStringList names = {QStringLiteral("负债总计"), QStringLiteral("流动负债合计"), QStringLiteral("非流动负债合计"), QStringLiteral("长期负债合计"), QStringLiteral("流动资产合计"), QStringLiteral("存货"), QStringLiteral("预付账款"), QStringLiteral("预付款项"), QStringLiteral("资产合计"), QStringLiteral("应收账款"), QStringLiteral("短期借款"), QStringLiteral("其他应收款"), QStringLiteral("其他应付款"), QStringLiteral("交易性金融资产"), QStringLiteral("以公允价值计量且其变动计入当期损益的金融资产"), QStringLiteral("应付账款"), QStringLiteral("预收账款"), QStringLiteral("预收款项"), QStringLiteral("货币资金"), QStringLiteral("应付职工薪酬"), QStringLiteral("应付工资"), QStringLiteral("应交税费"), QStringLiteral("应交税金"), QStringLiteral("无形资产"), QStringLiteral("长期待摊费用"), QStringLiteral("长期股权投资"), QStringLiteral("债权投资"), QStringLiteral("其他债权投资"), QStringLiteral("其他权益工具投资"), QStringLiteral("其他非流动金融资产"), QStringLiteral("非流动资产合计"), QStringLiteral("在建工程"), QStringLiteral("固定资产"), QStringLiteral("固定资产账面价值"), QStringLiteral("固定资产合计"), QStringLiteral("固定资产净额"), QStringLiteral("其他流动资产"), QStringLiteral("其他非流动资产"), QStringLiteral("其他流动负债"), QStringLiteral("长期借款"), QStringLiteral("长期应付款"), QStringLiteral("其他非流动负债"), QStringLiteral("所有者权益(或股东权益)合计"), QStringLiteral("实收资本(或股本)净额"), QStringLiteral("实收资本(或股本)"), QStringLiteral("实收资本"), QStringLiteral("资本公积"), QStringLiteral("未分配利润"), QStringLiteral("盈余公积"), QStringLiteral("其他综合收益"), QStringLiteral("专项储备")};
    for (int i = 0; i < names.size(); ++i)
    {
        ZCFZB_Item item; item.strName = names[i];
        item.dqc = variant == 0 || (i + variant) % 3 == 0 ? 0.0 : (100 * variant + i * 7.25);
        item.dqm = variant == 0 || (i + variant) % 4 == 0 ? 0.0 : -(200 * variant + i * 9.75);
        report.zcfzb.vecItem.push_back(item);
    }
    return report;
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size() != 3) return 1;
    const QString templates = QDir(app.arguments()[1]).absolutePath();
    const QString output = QDir(app.arguments()[2]).absolutePath();
    if (!QDir().mkpath(output)) return 2;
    QFile oracle(QDir(output).filePath("oracle.py"));
    if (!oracle.open(QIODevice::WriteOnly)) return 3;
    QTextStream script(&oracle); script.setCodec("UTF-8");
    script << "from pptx import Presentation\nfrom pptx.util import Pt\nfrom pptx.dml.color import RGBColor\n";
    script << CWTJ_Base_ppt::ReplaceTableContent() << "\n";
    const QStringList themes = {"commercial", "dark", "red", "green", "white"};
    for (int variant = 0; variant < 10; ++variant)
        for (const QString& kind : {QString("cw"), QString("sw")})
            for (int t = 0; t < themes.size(); ++t)
            {
                CWBB report = Sample(variant);
                const auto theme = static_cast<ENUM_Report_Theme>(6 + t);
                const bool tax = kind == "sw", mask = variant == 6;
                const int income = tax ? 104 : 37, balance = income + 1;
                const QString name = QString("%1_%2_%3").arg(kind, themes[t]).arg(variant);
                const QString source = QDir(templates).filePath(kind + "_" + themes[t] + ".pptx");
                PresentationTemplatePlan plan;
                HistoricalPresentationSections::Cover(report, tax, mask, plan);
                HistoricalPresentationSections::IncomeStatement(report, income, theme, plan);
                HistoricalPresentationSections::BalanceSheet(report, balance, theme, plan);
                for (int slide = 1; slide < (tax ? 107 : 40); ++slide)
                    if (slide != income && slide != balance) plan.deletedSlides.append(slide);
                QString error;
                if (!NativePresentationTemplate::Write(source, QDir(output).filePath(name + "-native.pptx"), plan, error))
                { QTextStream(stderr) << name << ": " << error << endl; return 4; }
                std::vector<QString> lines;
                if (tax) CWTJ_DC_SW_ppt::GenTitle(report, mask, lines, error);
                else CWTJ_DC_CW_ppt::GenTitle(report, mask, lines, error);
                CWTJ_DC_SW_ppt::GenLRB(report, QString::number(income), lines, error, theme);
                CWTJ_DC_SW_ppt::GenZCFZB(report, QString::number(balance), lines, error, theme);
                script << "def case_" << name << "():\n    prs = Presentation(" << Literal(source) << ")\n";
                for (const QString& line : lines) script << line << "\n";
                for (int i = plan.deletedSlides.size()-1; i >= 0; --i)
                    script << CWTJ_Base_ppt::DeletePage(plan.deletedSlides[i]) << "\n";
                script << "    prs.save(" << Literal(QDir(output).filePath(name + "-original.pptx")) << ")\ncase_" << name << "()\n";
                QTextStream(stdout) << "PASS native statement sections: " << name << endl;
            }
    CWBB special = Sample(1);
    special.zcfzb.strGS = QStringLiteral("匿名\"引号\" & <公司>{值}\\路径");
    special.lrb.strSQName = QStringLiteral("比较期 & <原值>\"甲\"");
    PresentationTemplatePlan specialPlan;
    HistoricalPresentationSections::Cover(special, false, false, specialPlan);
    HistoricalPresentationSections::IncomeStatement(special, 37, etheme_ppt_commercial, specialPlan);
    QString error;
    if (!NativePresentationTemplate::Write(QDir(templates).filePath("cw_commercial.pptx"),
            QDir(output).filePath("special-native.pptx"), specialPlan, error)) return 5;
    return 0;
}
