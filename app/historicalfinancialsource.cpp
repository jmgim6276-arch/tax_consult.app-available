// Adapted from 财报分析相关代码.zip/cwtjdccw.cpp.
// Report calculations, branch conditions, wording and themes are preserved.
#include "historicalfinancialsource.h"
#include "historicalreportblocks.h"
#include "equityreportsection.h"
#include <QCoreApplication>
#include <QFileInfo>
#include <QDir>
#include <vector>
#include "cwtjms.h"
#include <QLocale>
#include <QTextStream>
#include <random>
#include "cwtjbase.h"
#include <QtGlobal>
#include "cwtjzb.h"
#include <cmath>
#include "analysishelpers.h"
#include <QDebug>

int HistoricalFinancialSource::s_nMSType = 0;
CWZT_RESULT HistoricalFinancialSource::s_cwztresult;

bool HistoricalFinancialSource::GenerateReport(CWBB &cwbb, CWZT_RESULT& cwztresult, bool bHideGSGjz, QString &strPyPath, QString &strHtmlPath,
                                QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme/*=etheme_random*/)
{
    s_nMSType = CWTJ_Base::GetRandomInt(5);
    s_cwztresult = cwztresult;

    double dzchj_qc = cwbb.zcfzb.GetValue("资产合计", true);
    double dzchj_qm = cwbb.zcfzb.GetValue("资产合计", false);
    if (qFuzzyCompare(dzchj_qc, 0.0f) && qFuzzyCompare(dzchj_qm, 0.0f))
    {
        strError = "该报表中企业的资产合计期初、期末均为0\n"
                   "属于 未开展经营 或 已注销 的企业\n"
                   "无需生成财务报告";
        return false;
    }
    double dfzhj_qm    = cwbb.zcfzb.GetValue("负债总计", false);
    double dfzhj_qc    = cwbb.zcfzb.GetValue("负债总计", true);
    double dldfzhj_qc  = cwbb.zcfzb.GetValue("流动负债合计", true);
    double dldfzhj_qm  = cwbb.zcfzb.GetValue("流动负债合计", false);
    double dfldfzhj_qc = cwbb.zcfzb.GetValue("非流动负债合计", true);
    double dfldfzhj_qm = cwbb.zcfzb.GetValue("非流动负债合计", false);
    if (dfldfzhj_qc == 0.0f)
        dfldfzhj_qc = cwbb.zcfzb.GetValue("长期负债合计", true);
    if (dfldfzhj_qm == 0.0f)
        dfldfzhj_qm = cwbb.zcfzb.GetValue("长期负债合计", false);
    if (dfldfzhj_qc==0.0f && dfzhj_qc!=0.0f && dfzhj_qc-dldfzhj_qc!=0.0f)
        dfldfzhj_qc = dfzhj_qc-dldfzhj_qc;
    if (dfldfzhj_qm==0.0f && dfzhj_qm!=0.0f && dfzhj_qm-dldfzhj_qm!=0.0f)
        dfldfzhj_qm = dfzhj_qm-dldfzhj_qm;
    if (dfzhj_qc==0.0f && (dldfzhj_qc!=0.0f || dfldfzhj_qc!=0.0f))
        dfzhj_qc = dldfzhj_qc + dfldfzhj_qc;
    if (dfzhj_qm==0.0f && (dldfzhj_qm!=0.0f || dfldfzhj_qm!=0.0f))
        dfzhj_qm = dldfzhj_qm + dfldfzhj_qm;

    QString strGS = cwbb.zcfzb.strGS;
    if (strGS.isEmpty())
        strGS = "****公司";
    else if (bHideGSGjz)
        strGS = CWTJ_Base::MaskCompanyName(strGS);
    QString strBGQ;   // 报告期
    if (cwbb.lrb.bNB) // 资产负债表中其实也有这个值，是一样的
    {
        if (!cwbb.zcfzb.dateSSQEnd.isNull())
            strBGQ.sprintf("%04d年", cwbb.zcfzb.dateSSQEnd.year());
        else if (!cwbb.zcfzb.dateBSRQ.isNull())
            strBGQ.sprintf("%04d年", cwbb.zcfzb.dateBSRQ.year());
    }
    else
    {
        if (!cwbb.zcfzb.dateSSQEnd.isNull())
        {
            strBGQ.sprintf("%04d年", cwbb.zcfzb.dateSSQEnd.year());
            if (cwbb.zcfzb.dateSSQEnd.month() <= 3)
                strBGQ += "一季度";
            else if (cwbb.zcfzb.dateSSQEnd.month() <= 6)
                strBGQ += "二季度";
            else if (cwbb.zcfzb.dateSSQEnd.month() <= 9)
                strBGQ += "三季度";
            else
                strBGQ += "四季度";
        }
        else if (!cwbb.zcfzb.dateBSRQ.isNull())
            strBGQ.sprintf("%04d年%d月份", cwbb.zcfzb.dateBSRQ.year(), cwbb.zcfzb.dateBSRQ.month());
    }

    QString strDate; // 期末日期或者编制报送日期
    if (!cwbb.zcfzb.dateSSQEnd.isNull())
        strDate.sprintf("%04d-%02d-%02d", cwbb.zcfzb.dateSSQEnd.year(), cwbb.zcfzb.dateSSQEnd.month(), cwbb.zcfzb.dateSSQEnd.day());
    else if (!cwbb.zcfzb.dateBSRQ.isNull())
        strDate.sprintf("%04d-%02d-%02d", cwbb.zcfzb.dateBSRQ.year(), cwbb.zcfzb.dateBSRQ.month(), cwbb.zcfzb.dateBSRQ.day());

    QString strLine;
    vector<QString> vecLastContent, vecAllChart;
    vecLastContent.push_back("from pyecharts import options as opts");
    vecLastContent.push_back("from pyecharts.charts import Bar, Line, Pie, Grid, Scatter, Liquid, Gauge, Radar, Tree, TreeMap, WordCloud, Bar3D");
    vecLastContent.push_back("from pyecharts.commons.utils import JsCode");
    vecLastContent.push_back("from pyecharts.options import ComponentTitleOpts");
    vecLastContent.push_back("from pyecharts.components import Table");
    vecLastContent.push_back("from pyecharts.globals import SymbolType, ThemeType");
    vecLastContent.push_back("");
    vecLastContent.push_back("def generate_webpage():");

    vector<QString> vecAllLine;
    vecAllLine.push_back("    html_template = f\"\"\"");
    vecAllLine.push_back("<!DOCTYPE html>");
    vecAllLine.push_back("<html lang=\"zh-CN\">");
    vecAllLine.push_back("");
    vecAllLine.push_back("<head>");
    vecAllLine.push_back("    <meta charset=\"UTF-8\">");
    strLine = "    <title>" + strDate + "财务状况分析报告</title>";
    vecAllLine.push_back(CWTJ_Base::GetHoleYSHtml(etheme));
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</head>");
    vecAllLine.push_back("");

    CWTJ_MS cwtjms;
    vecAllLine.push_back("<body>");
    vecAllLine.push_back("    <div class=\"container\">");
    vecAllLine.push_back("        <div class=\"header\">");
    vecAllLine.push_back("            <div class=\"logo\">" + strGS + "</div>");
    vecAllLine.push_back("            <div class=\"report-title\">" + strBGQ + "财务状况分析报告" + "</div>");
    vecAllLine.push_back("            <p class=\"sub-title\">—— " + cwtjms.GetSlogon() + " ——</p>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

#if 1
    // 资产的分析
    if (!GetZCFZB_zzcbh(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (dzchj_qc!=0.0f || dzchj_qm!=0.0f) // 只有资产合计的期初和期末有变化时，才分析这些指标的变化？？
    {
        if (!GetZCFZB_zzcbh_gjxm(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
            return false;
    }
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    // 负债的分析
    if (!GetZCFZB_zfzbh(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    bool bHaveFZZB = false;
    if (!GetZCFZB_zfzbh_zb(cwbb, vecAllChart, vecAllLine, strError, bHaveFZZB, ehy, etheme))
        return false;
    if (dfzhj_qc!=0.0f || dfzhj_qm!=0.0f)
    {
        if (!GetZCFZB_zfzbh_gjxm(cwbb, vecAllChart, vecAllLine, bHaveFZZB, strError, ehy, etheme))
            return false;
    }
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");
#endif

    // 所有者权益的分析
    if (!GetZCFZB_syzqybh(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (dzchj_qc-dfzhj_qc!=0.0f || dzchj_qm-dfzhj_qm!=0.0f)
    {
        if (!GetZCFZB_syzqybh_gjxm(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
            return false;
    }
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

#if 1
    // 利润表收入分析
    if (!GetLRB_whole(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (!GetLRB_srcb(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (!GetLRB_zb(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (!GetLRB_zbfx(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    // 财务指标分析
    if (!GetCWZB_fx(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    // 总结
    if (HistoricalReportBlocks::Enabled()) vecAllLine.push_back("<!--report-block:financial-summary:begin-->");
    if (!GetSummary(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (!GetEnding(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme))
        return false;
    if (HistoricalReportBlocks::Enabled()) vecAllLine.push_back("<!--report-block:financial-summary:end-->");
#endif

    // 最后收尾的部分
    for (QString str : vecAllChart)
    {
        vecLastContent.push_back(str);
    }
    for (QString str : vecAllLine)
    {
        vecLastContent.push_back(str);
    }
    if (etheme!=etheme_official && etheme!=etheme_random)
    {
        vecLastContent.push_back("        <div class=\"mt-12 text-center\">");
        vecLastContent.push_back("            <div class=\"w-full h-1 bg-gradient-to-r from-success via-primary to-danger rounded-full\"></div>");
        vecLastContent.push_back("            <p class=\"text-gray-400 text-sm mt-4\">财务状况分析报告 &copy; " + strBGQ.left(4) + "</p>");
        vecLastContent.push_back("        </div>");
        vecLastContent.push_back("    </div>");
    }
    else
    {
        vecLastContent.push_back("    </div>");
        vecLastContent.push_back("    <div class=\"mt-12 text-center\">");
        vecLastContent.push_back("        <div class=\"w-full h-1 bg-gradient-to-r from-success via-primary to-danger rounded-full\"></div>");
        vecLastContent.push_back("        <p class=\"text-gray-400 text-sm mt-4\">财务状况分析报告 &copy; " + strBGQ.left(4) + "</p>");
        vecLastContent.push_back("    </div>");
    }
    vecLastContent.push_back("</body>");
    vecLastContent.push_back("</html>");
    // Preserve the archived chart notation and HTML template; the native
    // compiler below this boundary performs no Python execution or file writes.
    strPyPath.clear();
    for (const QString& line : vecAllChart) strPyPath += line + "\n";
    strHtmlPath.clear();
    bool inHtml = false;
    for (const QString& line : vecLastContent)
    {
        if (line == "<!DOCTYPE html>") inHtml = true;
        if (inHtml) strHtmlPath += line + "\n";
    }
    return true;
}

// 得到总结
bool HistoricalFinancialSource::GetSummary(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    CWTJ_ZB cwtjzb;
#if 0
    vector<ENUM_CWBB_TD> vecAdv, vecWeak;
    if (cwbb.lrb.djlr_bq > 0.0f)
    {
        cwtjzb.GetAdvantage(cwbb, vecAdv, ehy);
        if (vecAdv.empty())
        {
            strError = "提取优势与亮点异常";
            return false;
        }
    }
    cwtjzb.GetWeakness(cwbb, vecWeak, ehy);
    if (vecWeak.empty())
    {
        strError = "提取风险与威胁异常";
        return false;
    }

    QStringList strListAdv, strListWeak, strListYD;
    for (ENUM_CWBB_TD etd : vecAdv)
    {
        strListAdv.append(cwtjzb.GetAdvJJMS(cwbb, etd, ehy));
    }
    for (ENUM_CWBB_TD etd : vecWeak)
    {
        strListWeak.append(cwtjzb.GetWeakJJMS(cwbb, etd, ehy));
    }
    for (ENUM_CWBB_TD etd : vecWeak)
    {
        strListYD.append(cwtjzb.GetWeakYDJJMS(cwbb, etd, ehy));
    }
#endif

    if (s_cwztresult.strListAdv.empty() && s_cwztresult.strListWeak.empty() && s_cwztresult.strListYD.empty())
        return true;

    //qDebug() << "共有：" << vecAdv.size() << "个优势(" << strListAdv << ")，" << vecWeak.size()
    //         << "个风险(" << strListWeak << ")，" << strListYD.count() << "个应对方式(" << strListYD << ")";

    QStringList strList;
    for (int i=0; i<s_cwztresult.strListAdv.count(); ++i)
    {
        strList.append(s_cwztresult.strListAdv.at(i));
    }
    for (int i=0; i<s_cwztresult.strListWeak.count(); ++i)
    {
        strList.append(s_cwztresult.strListWeak.at(i));
    }
    for (int i=0; i<s_cwztresult.strListYD.count(); ++i)
    {
        strList.append(s_cwztresult.strListYD.at(i));
    }

    QString strLine, strTemp;
    vecAllChart.push_back("    wordclound_keywords = [");
    for (int i=0; i<strList.count(); ++i)
    {
        strLine = "		(\"" + strList.at(i) + "\", ";
        if (strList.at(i).length() > 5)
            strTemp.sprintf("%d", 15+CWTJ_Base::GetRandomInt(20));
        else
            strTemp.sprintf("%d", 30+CWTJ_Base::GetRandomInt(20));
        strLine += strTemp + "), ";

        if (i == strList.count()-1)
            strLine += "]";

        vecAllChart.push_back(strLine);
    }

    vecAllChart.push_back("    wordclound_summary = (");
    vecAllChart.push_back("        WordCloud(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"600px\"))");
    vecAllChart.push_back("        .add(series_name=\"总结关键词\", data_pair=wordclound_keywords, shape=SymbolType.RECT, word_size_range=[20, 50], word_gap=5, rotate_step=45)");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"财务状况关键词汇总\", subtitle=\"财务状况总结\",");
    vecAllChart.push_back("                title_textstyle_opts={\"font_size\": 24}, subtitle_textstyle_opts={\"font_size\": 14}),");
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c}\"),");
    vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    wordclound_summary_html = wordclound_summary.render_embed()");
    // vecAllChart.push_back("    wordclound_summary_html = wordclound_summary_html.replace(\"textStyle: {}\", \"textStyle: {color: '#FFFFFF'}\",)");
    vecAllChart.push_back("");

    CWTJ_MS cwtjms;
    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 style=\"font-size: 24px; color: white;\">4、总结</h1>");
    else
        vecAllLine.push_back("            <h1 style=\"font-size: 24px;\">4、总结</h1>");
    vecAllLine.push_back("            {wordclound_summary_html}");

    if (CWTJ_Base::GetRandomInt(1) == 1) // 横板排列
    {
        vecAllLine.push_back("            <div class=\"cy-h-container\">");
        vecAllLine.push_back("                <section class=\"bg-white rounded-xl p-6 card-shadow section-transition border border-gray-100\">");
        if (!s_cwztresult.strListAdv.empty())
        {
            vecAllLine.push_back("                    <div class=\"flex items-center mb-5\">");
            vecAllLine.push_back("                        <div class=\"w-10 h-10 rounded-full bg-success/10 flex items-center justify-center mr-3\">");
            vecAllLine.push_back("                            <i class=\"fa fa-line-chart text-success text-xl\"></i>");
            vecAllLine.push_back("                        </div>");
            vecAllLine.push_back("                        <h2 class=\"text-xl font-bold text-success\">优势与亮点</h2>");
            vecAllLine.push_back("                    </div>");
            vecAllLine.push_back("                    <div class=\"bottom-stripe\"></div>");

            vecAllLine.push_back("                    <ul class=\"space-y-3\">");
            for (int i=0; i<s_cwztresult.strListAdv.count(); ++i)
            {
                vecAllLine.push_back("                        <li class=\"flex\">");
                vecAllLine.push_back("                            <div class=\"mr-4 mt-1 text-success\">");
                vecAllLine.push_back("                                <i class=\"fa fa-check-circle\"></i>");
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                            <div>");
                if (etheme == etheme_dark)
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-0.5 text-white\">" + s_cwztresult.strListAdv.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-sm\" style=\"color: #cdcdcd;\">"
                                         + /*cwtjzb.GetAdvMS(cwbb, vecAdv.at(i), ehy)*/s_cwztresult.strListAdvMS.at(i) + "。</p>");
                }
                else
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-0.5\">" + s_cwztresult.strListAdv.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-gray-600 text-sm\">"
                                         + /*cwtjzb.GetAdvMS(cwbb, vecAdv.at(i), ehy)*/s_cwztresult.strListAdvMS.at(i) + "。</p>");
                }
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                        </li>");
            }
            vecAllLine.push_back("                    </ul>");
        }

        if (!s_cwztresult.strListWeak.empty())
        {
            vecAllLine.push_back("                    <div class=\"flex items-center mb-5\">");
            vecAllLine.push_back("                        <div class=\"w-10 h-10 rounded-full bg-danger/10 flex items-center justify-center mr-3\">");
            vecAllLine.push_back("                            <i class=\"fa fa-exclamation-triangle text-danger text-xl\"></i>");
            vecAllLine.push_back("                        </div>");
            vecAllLine.push_back("                        <h2 class=\"text-xl font-bold text-danger\">风险与挑战</h2>");
            vecAllLine.push_back("                    </div>");
            vecAllLine.push_back("                    <div class=\"bottom-stripe\"></div>");

            vecAllLine.push_back("                    <ul class=\"space-y-3\">");
            for (int i=0; i<s_cwztresult.strListWeak.count(); ++i)
            {
                vecAllLine.push_back("                        <li class=\"flex\">");
                vecAllLine.push_back("                            <div class=\"mr-4 mt-1 text-danger\">");
                vecAllLine.push_back("                                <i class=\"fa fa-exclamation-circle\"></i>");
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                            <div>");
                if (etheme == etheme_dark)
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-0.5 text-white\">" + s_cwztresult.strListWeak.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-sm\" style=\"color: #cdcdcd;\">"
                                         + /*cwtjzb.GetWeakMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListWeakMS.at(i) + "。</p>");
                }
                else
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-0.5\">" + s_cwztresult.strListWeak.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-gray-600 text-sm\">"
                                         + /*cwtjzb.GetWeakMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListWeakMS.at(i) + "。</p>");
                }
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                        </li>");
            }
            vecAllLine.push_back("                    </ul>");
        }

        if (!s_cwztresult.strListYD.empty())
        {
            vecAllLine.push_back("                    <div class=\"flex items-center mb-5\">");
            vecAllLine.push_back("                        <div class=\"w-10 h-10 rounded-full bg-primary/10 flex items-center justify-center mr-3\">");
            vecAllLine.push_back("                            <i class=\"fas fa-lightbulb text-primary text-xl\"></i>");
            vecAllLine.push_back("                        </div>");
            vecAllLine.push_back("                        <h2 class=\"text-xl font-bold text-primary\">建议方向</h2>");
            vecAllLine.push_back("                    </div>");
            vecAllLine.push_back("                    <div class=\"bottom-stripe\"></div>");

            vecAllLine.push_back("                    <ul class=\"space-y-3\">");
            for (int i=0; i<s_cwztresult.strListYD.count(); ++i)
            {
                vecAllLine.push_back("                        <li class=\"flex\">");
                vecAllLine.push_back("                            <div class=\"mr-4 mt-1 text-primary\">");
                vecAllLine.push_back("                                <i class=\"fa fa-arrow-circle-right\"></i>");
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                            <div>");
                if (etheme == etheme_dark)
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-0.5 text-white\">" + s_cwztresult.strListYD.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-sm\" style=\"color: #cdcdcd;\">"
                                         + /*cwtjzb.GetWeakYDMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListYDMS.at(i) + "。</p>");
                }
                else
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-0.5\">" + s_cwztresult.strListYD.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-gray-600 text-sm\">"
                                         + /*cwtjzb.GetWeakYDMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListYDMS.at(i) + "。</p>");
                }
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                        </li>");
            }
            vecAllLine.push_back("                    </ul>");
        }

        vecAllLine.push_back("                </section>");
        vecAllLine.push_back("            </div>");
    }
    else
    {
        vecAllLine.push_back("            <div class=\"cy-h-container\">");
        if (!s_cwztresult.strListAdv.empty())
        {
            vecAllLine.push_back("                <section class=\"bg-white rounded-xl p-6 card-shadow section-transition border border-gray-100\">");
            vecAllLine.push_back("                    <div class=\"flex items-center mb-5\">");
            vecAllLine.push_back("                        <div class=\"w-10 h-10 rounded-full bg-success/10 flex items-center justify-center mr-3\">");
            vecAllLine.push_back("                            <i class=\"fa fa-line-chart text-success text-xl\"></i>");
            vecAllLine.push_back("                        </div>");
            vecAllLine.push_back("                        <h2 class=\"text-xl font-bold text-success\">优势与亮点</h2>");
            vecAllLine.push_back("                    </div>");
            vecAllLine.push_back("                    <ul class=\"space-y-5\">");
            for (int i=0; i<s_cwztresult.strListAdv.count(); ++i)
            {
                vecAllLine.push_back("                        <li class=\"flex\">");
                vecAllLine.push_back("                            <div class=\"mr-4 mt-1 text-success\">");
                vecAllLine.push_back("                                <i class=\"fa fa-check-circle\"></i>");
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                            <div>");
                if (etheme == etheme_dark)
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-1 text-white\">" + s_cwztresult.strListAdv.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-sm\" style=\"color: #cdcdcd;\">"
                                         + /*cwtjzb.GetAdvMS(cwbb, vecAdv.at(i), ehy)*/s_cwztresult.strListAdvMS.at(i) + "。</p>");
                }
                else
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-1\">" + s_cwztresult.strListAdv.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-gray-600 text-sm\">"
                                         + /*cwtjzb.GetAdvMS(cwbb, vecAdv.at(i), ehy)*/s_cwztresult.strListAdvMS.at(i) + "。</p>");
                }
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                        </li>");
            }
            vecAllLine.push_back("                    </ul>");
            vecAllLine.push_back("                </section>");
        }

        if (!s_cwztresult.strListWeak.empty())
        {
            vecAllLine.push_back("                <section class=\"bg-white rounded-xl p-6 card-shadow section-transition border border-gray-100\">");
            vecAllLine.push_back("                    <div class=\"flex items-center mb-5\">");
            vecAllLine.push_back("                        <div class=\"w-10 h-10 rounded-full bg-danger/10 flex items-center justify-center mr-3\">");
            vecAllLine.push_back("                            <i class=\"fa fa-exclamation-triangle text-danger text-xl\"></i>");
            vecAllLine.push_back("                        </div>");
            vecAllLine.push_back("                        <h2 class=\"text-xl font-bold text-danger\">风险与挑战</h2>");
            vecAllLine.push_back("                    </div>");
            vecAllLine.push_back("                    <ul class=\"space-y-5\">");
            for (int i=0; i<s_cwztresult.strListWeak.count(); ++i)
            {
                vecAllLine.push_back("                        <li class=\"flex\">");
                vecAllLine.push_back("                            <div class=\"mr-4 mt-1 text-danger\">");
                vecAllLine.push_back("                                <i class=\"fa fa-exclamation-circle\"></i>");
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                            <div>");
                if (etheme == etheme_dark)
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-1 text-white\">" + s_cwztresult.strListWeak.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-sm\" style=\"color: #cdcdcd;\">"
                                         + /*cwtjzb.GetWeakMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListWeakMS.at(i) + "。</p>");
                }
                else
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-1\">" + s_cwztresult.strListWeak.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-gray-600 text-sm\">"
                                         + /*cwtjzb.GetWeakMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListWeakMS.at(i) + "。</p>");
                }
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                        </li>");
            }
            vecAllLine.push_back("                    </ul>");
            vecAllLine.push_back("                </section>");
        }

        if (!s_cwztresult.strListYD.empty())
        {
            vecAllLine.push_back("                <section class=\"bg-white rounded-xl p-6 card-shadow section-transition border border-gray-100\">");
            vecAllLine.push_back("                    <div class=\"flex items-center mb-5\">");
            vecAllLine.push_back("                        <div class=\"w-10 h-10 rounded-full bg-primary/10 flex items-center justify-center mr-3\">");
            vecAllLine.push_back("                            <i class=\"fas fa-lightbulb text-primary text-xl\"></i>");
            vecAllLine.push_back("                        </div>");
            vecAllLine.push_back("                        <h2 class=\"text-xl font-bold text-primary\">建议方向</h2>");
            vecAllLine.push_back("                    </div>");
            vecAllLine.push_back("                    <ul class=\"space-y-5\">");
            for (int i=0; i<s_cwztresult.strListYD.count(); ++i)
            {
                vecAllLine.push_back("                        <li class=\"flex\">");
                vecAllLine.push_back("                            <div class=\"mr-4 mt-1 text-primary\">");
                vecAllLine.push_back("                                <i class=\"fa fa-arrow-circle-right\"></i>");
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                            <div>");
                if (etheme == etheme_dark)
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-1 text-white\">" + s_cwztresult.strListYD.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-sm\" style=\"color: #cdcdcd;\">"
                                         + /*cwtjzb.GetWeakYDMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListYDMS.at(i) + "。</p>");
                }
                else
                {
                    vecAllLine.push_back("                                <h3 class=\"font-semibold mb-1\">" + s_cwztresult.strListYD.at(i) + "</h3>");
                    vecAllLine.push_back("                                <p class=\"text-gray-600 text-sm\">"
                                         + /*cwtjzb.GetWeakYDMS(cwbb, vecWeak.at(i), ehy)*/s_cwztresult.strListYDMS.at(i) + "。</p>");
                }
                vecAllLine.push_back("                            </div>");
                vecAllLine.push_back("                        </li>");
            }
            vecAllLine.push_back("                    </ul>");
            vecAllLine.push_back("                </section>");
        }

        vecAllLine.push_back("            </div>");
    }

    return true;
}

// 最后的部分
bool HistoricalFinancialSource::GetEnding(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    CWTJ_ZB cwtjzb;
    QString strEnding = /*cwtjzb.GetEnding(cwbb, ehy)*/s_cwztresult.strEnding;
    if (strEnding.isEmpty())
        return true;

    vecAllLine.push_back("            <div class=\"cy-h-container\">");
    vecAllLine.push_back("                <section class=\"mt-5 bg-white rounded-xl p-6 card-shadow section-transition border border-gray-100\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("                    <h2 class=\"text-xl text-white font-bold text-neutral mb-4 flex items-center\">");
    else
        vecAllLine.push_back("                    <h2 class=\"text-xl font-bold text-neutral mb-4 flex items-center\">");
    vecAllLine.push_back("                        <i class=\"fa fa-bar-chart text-primary mr-2\"></i>");
    vecAllLine.push_back("                        综合分析");
    vecAllLine.push_back("                    </h2>");
    if (etheme == etheme_retro)
        vecAllLine.push_back("                    <div class=\"border-t border-amber-500 pt-4\">");
    else
        vecAllLine.push_back("                    <div class=\"border-t border-gray-100 pt-4\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("                        <p class=\"leading-relaxed\" style=\"color: #cdcdcd;\">");
    else
        vecAllLine.push_back("                        <p class=\"text-gray-600 leading-relaxed\">");
    vecAllLine.push_back("                            " + strEnding + "。");
    vecAllLine.push_back("                        </p>");
    vecAllLine.push_back("                    </div>");
    vecAllLine.push_back("                </section>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

// 得到财务指标的分析
bool HistoricalFinancialSource::GetCWZB_fx(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    double dfzhj_qm    = cwbb.zcfzb.GetValue("负债总计", false);
    double dfzhj_qc    = cwbb.zcfzb.GetValue("负债总计", true);
    double dldfzhj_qc  = cwbb.zcfzb.GetValue("流动负债合计", true);
    double dldfzhj_qm  = cwbb.zcfzb.GetValue("流动负债合计", false);
    double dfldfzhj_qc = cwbb.zcfzb.GetValue("非流动负债合计", true);
    double dfldfzhj_qm = cwbb.zcfzb.GetValue("非流动负债合计", false);
    if (dfldfzhj_qc == 0.0f)
        dfldfzhj_qc = cwbb.zcfzb.GetValue("长期负债合计", true);
    if (dfldfzhj_qm == 0.0f)
        dfldfzhj_qm = cwbb.zcfzb.GetValue("长期负债合计", false);
    if (dfldfzhj_qc==0.0f && dfzhj_qc!=0.0f && dfzhj_qc-dldfzhj_qc!=0.0f)
        dfldfzhj_qc = dfzhj_qc-dldfzhj_qc;
    if (dfldfzhj_qm==0.0f && dfzhj_qm!=0.0f && dfzhj_qm-dldfzhj_qm!=0.0f)
        dfldfzhj_qm = dfzhj_qm-dldfzhj_qm;
    if (dfzhj_qc==0.0f && (dldfzhj_qc!=0.0f || dfldfzhj_qc!=0.0f))
        dfzhj_qc = dldfzhj_qc + dfldfzhj_qc;
    if (dfzhj_qm==0.0f && (dldfzhj_qm!=0.0f || dfldfzhj_qm!=0.0f))
        dfzhj_qm = dldfzhj_qm + dfldfzhj_qm;

    double dldzchj_qc = cwbb.zcfzb.GetValue("流动资产合计", true);
    double dldzchj_qm = cwbb.zcfzb.GetValue("流动资产合计", false);
    double dch_qm     = cwbb.zcfzb.GetValue("存货", false);
    double dch_qc     = cwbb.zcfzb.GetValue("存货", true);
    double dyfzk_qm   = cwbb.zcfzb.GetValue("预付账款", false);
    if (dyfzk_qm == 0.0f)
        dyfzk_qm = cwbb.zcfzb.GetValue("预付款项", false);
    double dyfzk_qc   = cwbb.zcfzb.GetValue("预付账款", true);
    if (dyfzk_qc == 0.0f)
        dyfzk_qc = cwbb.zcfzb.GetValue("预付款项", true);
    double dzchj_qm   = cwbb.zcfzb.GetValue("资产合计", false);
    double dzchj_qc   = cwbb.zcfzb.GetValue("资产合计", true);
    double dyszk_qm   = cwbb.zcfzb.GetValue("应收账款", false);
    double dyszk_qc   = cwbb.zcfzb.GetValue("应收账款", true);

    // 偿债能力
    bool bldbl  = false;
    bool bsdbl  = false;
    bool bzcfzl = false;
    double dldbl  = 0.0f;
    double dsdbl  = 0.0f;
    double dzcfzl = 0.0f;
    if (dldfzhj_qm != 0.0f)
    {
        dldbl = dldzchj_qm / dldfzhj_qm;
        dsdbl = (dldzchj_qm-dch_qm-dyfzk_qm) / dldfzhj_qm;
        bldbl = true;
        bsdbl = true;
    }
    if (dzchj_qm != 0.0f)
    {
        dzcfzl = dfzhj_qm / dzchj_qm * 100.0f;
        bzcfzl = true;
    }

    // 盈利能力
    bool bmll = false;
    bool blrl = false;
    bool bjll = false;
    bool bjzcsyl = false;
    double dmll = 0.0f;
    double dlrl = 0.0f;
    double djll = 0.0f;
    double djzcsyl = 0.0f; // 净资产收益率，ROE
    if (cwbb.lrb.dyysr_bq != 0.0f)
    {
        dmll = (cwbb.lrb.dyysr_bq-cwbb.lrb.dyycb_bq)/cwbb.lrb.dyysr_bq*100.0f;
        dlrl = cwbb.lrb.dyylr_bq/cwbb.lrb.dyysr_bq*100.0f;
        djll = cwbb.lrb.djlr_bq/cwbb.lrb.dyysr_bq*100.0f;
        bmll = true;
        blrl = true;
        bjll = true;
    }
    if (dzchj_qc+dzchj_qm != 0.0f)
    {
        djzcsyl = cwbb.lrb.djlr_bq / ((dzchj_qc+dzchj_qm)/2) * 100.0f;
        bjzcsyl = true;
    }

    // 运营效率
    bool byszkzzl = false;
    bool bchzzl   = false;
    double dyszkzzl = 0.0f; // 应收账款周转率
    double dchzzl   = 0.0f; // 存货周转率
    if (dyszk_qc+dyszk_qm != 0.0f)
    {
        dyszkzzl = cwbb.lrb.dyysr_bq / ((dyszk_qc+dyszk_qm)/2);
        byszkzzl = true;
    }
    if (dch_qc+dch_qm != 0.0f)
    {
        dchzzl = cwbb.lrb.dyycb_bq / ((dch_qc+dch_qm)/2);
        bchzzl = true;
    }

    // 费用控制
    bool byyfyl = false;
    bool bfysrb = false;
    double dyyfyl = 0.0f; // 营业费用率
    double dfysrb = 0.0f; // 费用收入比，陶良升于2029-08-17将营业成本剔除了
    if (cwbb.lrb.dyysr_bq != 0.0f)
    {
        dyyfyl = (cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq)/cwbb.lrb.dyysr_bq * 100.0f; // 营业费用即“3费：销售费用+管理费用+财务费用”
        byyfyl = true;
        dfysrb = (cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq+cwbb.lrb.dyycb_bq)/cwbb.lrb.dyysr_bq * 100.0f; // 这里包含了营业成本，但是没包含研发费用
        bfysrb = true;
    }

    // 收益质量
    bool btzsyzb = false;
    bool blxbzbs = false;
    double dtzsyzb = 0.0f; // 投资收益占比
    double dlxbzbs = 0.0f; // 利息保障倍数
    if (cwbb.lrb.dyysr_bq!=0.0f && cwbb.lrb.dtzsy_bq!=0.0f)
    {
        dtzsyzb = cwbb.lrb.dtzsy_bq / cwbb.lrb.dyysr_bq * 100.0f;
        btzsyzb = true;
    }
    if (cwbb.lrb.dlxfy_bq != 0.0f)
    {
        dlxbzbs = (cwbb.lrb.djlr_bq+cwbb.lrb.dlxfy_bq+cwbb.lrb.dsdsfy_bq) / cwbb.lrb.dlxfy_bq;
        blxbzbs = true;
    }

    if (!bldbl && !bsdbl && !bzcfzl && !bmll && !blrl && !bjll && !bjzcsyl && !byszkzzl && !bchzzl && !byyfyl && !bfysrb && !btzsyzb && !blxbzbs)
        return true;

    int nTypeMode = CWTJ_Base::GetRandomInt(1);
    QString strColor1, strColor2, strColor3, strColor4, strColor5;
    CWTJ_Base::GetRandom5ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5);

    QString strLine;
    vecAllChart.push_back("    cwzb_fx_data = {");
    vecAllChart.push_back("        \"name\": \"财务指标\", \"children\": [");
    int nWD = 0;
    if (bldbl || bsdbl || bzcfzl)
    {
        ++nWD;
        strLine = "            {\"name\": \"偿债能力指标\", \"children\": [";
        if (bldbl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"流动比率: " + CWTJ_Base::GetStrDouble(dldbl) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"流动比率\\n" + CWTJ_Base::GetStrDouble(dldbl) + "\"}, ";
        }
        if (bsdbl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"速动比率: " + CWTJ_Base::GetStrDouble(dsdbl) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"速动比率\\n" + CWTJ_Base::GetStrDouble(dsdbl) + "\"}, ";
        }
        if (bzcfzl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"资产负债率: " + CWTJ_Base::GetBFB(dzcfzl, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"资产负债率\\n" + CWTJ_Base::GetBFB(dzcfzl, 100.0f) + "\"}, ";
        }
        strLine += "],";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("				\"itemStyle\": {\"color\": \"" + strColor1 + "\"}},");
    }

    if (bmll || blrl || bjll || bjzcsyl)
    {
        ++nWD;
        strLine = "            {\"name\": \"盈利能力指标\", \"children\": [";
        if (bmll)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"毛利率: " + CWTJ_Base::GetBFB(dmll, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"毛利率\\n" + CWTJ_Base::GetBFB(dmll, 100.0f) + "\"}, ";
        }
        if (blrl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"利润率: " + CWTJ_Base::GetBFB(dlrl, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"利润率\\n" + CWTJ_Base::GetBFB(dlrl, 100.0f) + "\"}, ";
        }
        if (bjll)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"净利率: " + CWTJ_Base::GetBFB(djll, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"净利率\\n" + CWTJ_Base::GetBFB(djll, 100.0f) + "\"}, ";
        }
        if (bjzcsyl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"净资产收益率: " + CWTJ_Base::GetBFB(djzcsyl, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"净资产收益率\\n" + CWTJ_Base::GetBFB(djzcsyl, 100.0f) + "\"}, ";
        }
        strLine += "],";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("				\"itemStyle\": {\"color\": \"" + strColor2 + "\"}},");
    }

    if (byszkzzl || bchzzl)
    {
        ++nWD;
        strLine = "            {\"name\": \"运营效率指标\", \"children\": [";
        if (byszkzzl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"应收账款周转率: " + CWTJ_Base::GetStrDouble(dyszkzzl) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"应收账款周转率\\n" + CWTJ_Base::GetStrDouble(dyszkzzl) + "\"}, ";
        }
        if (bchzzl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"存货周转率: " + CWTJ_Base::GetStrDouble(dchzzl) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"存货周转率\\n" + CWTJ_Base::GetStrDouble(dchzzl) + "\"}, ";
        }
        strLine += "],";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("				\"itemStyle\": {\"color\": \"" + strColor3 + "\"}},");
    }

    if (byyfyl || bfysrb)
    {
        ++nWD;
        strLine = "            {\"name\": \"费用控制指标\", \"children\": [";
        if (byyfyl)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"营业费用率: " + CWTJ_Base::GetBFB(dyyfyl, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"营业费用率\\n" + CWTJ_Base::GetBFB(dyyfyl, 100.0f) + "\"}, ";
        }
        if (bfysrb)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"费用收入比: " + CWTJ_Base::GetBFB(dfysrb, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"费用收入比\\n" + CWTJ_Base::GetBFB(dfysrb, 100.0f) + "\"}, ";
        }
        strLine += "],";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("				\"itemStyle\": {\"color\": \"" + strColor4 + "\"}},");
    }

    if (btzsyzb || blxbzbs)
    {
        ++nWD;
        strLine = "            {\"name\": \"收益质量指标\", \"children\": [";
        if (btzsyzb)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"投资收益占比: " + CWTJ_Base::GetBFB(dtzsyzb, 100.0f) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"投资收益占比\\n" + CWTJ_Base::GetBFB(dtzsyzb, 100.0f) + "\"}, ";
        }
        if (blxbzbs)
        {
            if (nTypeMode == 0)
                strLine += "{\"name\": \"利息保障倍数: " + CWTJ_Base::GetStrDouble(dlxbzbs) + "\"}, ";
            else
                strLine += "{\"value\": 10, \"name\": \"利息保障倍数\\n" + CWTJ_Base::GetStrDouble(dlxbzbs) + "\"}, ";
        }
        strLine += "],";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("				\"itemStyle\": {\"color\": \"" + strColor5 + "\"}},");
    }
    vecAllChart.push_back("		]");
    vecAllChart.push_back("    }");

    strLine.sprintf("%d", nWD);
    if (nTypeMode == 0)
    {
        int nOri = CWTJ_Base::GetRandomInt(1);
        QString strOri;
        if (nOri == 0)
            strOri = "TB";
        else
            strOri = "LR";
        vecAllChart.push_back("    cwzb_fx_tree = (");
        vecAllChart.push_back("        Tree(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1050px\", height=\"600px\"))");
        vecAllChart.push_back("        .add(series_name=\"\", data=[cwzb_fx_data], orient=\"" + strOri + "\", symbol=\"roundRect\", symbol_size=13,"); // LR从左到右
        if (etheme == etheme_dark)
            vecAllChart.push_back("            label_opts=opts.LabelOpts(position=\"right\", formatter=\"{b}\", font_size=14, color=\"#fff\", rotate=40),");
        else
            vecAllChart.push_back("            label_opts=opts.LabelOpts(position=\"right\", formatter=\"{b}\", font_size=14, color=\"#333\", rotate=40),");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(border_width=2, border_color=\"#999\"),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{b}\"),");
        vecAllChart.push_back("            initial_tree_depth=3, layout=\"compact\", pos_left=\"3%\", pos_top=\"20%\")");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"财务指标树状图\", subtitle=\"" + strLine + "大维度分类展示\", pos_left=\"center\", pos_top=\"3%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    cwzb_fx_html = cwzb_fx_tree.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        vecAllChart.push_back("    cwzb_fx_treemap = (");
        vecAllChart.push_back("        TreeMap(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"610px\"))");
        vecAllChart.push_back("        .add(series_name=\"\", data=[cwzb_fx_data],");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(position=\"inside\", font_size=14, font_weight=\"bold\"),");
        if (etheme == etheme_dark)
            vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(border_width=1, border_color=\"#293441\"),");
        else if (etheme == etheme_retro)
            vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(border_width=1, border_color=\"#EDE8CB\"),");
        else
            vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(border_width=1, border_color=\"#fff\"),");
        vecAllChart.push_back("            roam=False, square_ratio=1,)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"财务指标矩形树图\", subtitle=\"" + strLine + "大维度分类展示\", pos_left=\"center\", pos_top=\"3%\",),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{b}: {c}\"),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False)))");
        vecAllChart.push_back("    cwzb_fx_html = cwzb_fx_treemap.render_embed()");
        vecAllChart.push_back("");
    }

    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 style=\"font-size: 24px; color: white;\">3、关键财务指标分析</h1>");
    else
        vecAllLine.push_back("            <h1 style=\"font-size: 24px;\">3、关键财务指标分析</h1>");
    vecAllLine.push_back("            {cwzb_fx_html}");

    vector<QString> vecTable;
    QStringList lstTable;
    lstTable.append("指标");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值");
        lstTable.append("变动趋势");
    }
    lstTable.append("行业参考");
    lstTable.append("评价");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    CWTJ_ZB cwtjzb;
    QString strTemp;
    double dsq = 0.0f;
    if (bldbl)
    {
        dsq = 0.0f;
        lstTable.append("流动比率");
        lstTable.append(CWTJ_Base::GetStrDouble(dldbl));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (dldfzhj_qc != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetStrDouble(dldzchj_qc/dldfzhj_qc));
                dsq = dldzchj_qc/dldfzhj_qc;
                strTemp = CWTJ_Base::GetChangeBFB(dldbl, dldzchj_qc/dldfzhj_qc);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.append("--");
                if (dldbl > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetStrDouble(dldbl));
                else if (dldbl < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetStrDouble(dldbl));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetLDBL_HLZ(ehy));
        lstTable.append(cwtjzb.GetLDBL_PJ(cwbb, dldbl, !cwbb.lrb.bSQIsBNLJ&&dldfzhj_qc!=0.0f, dsq, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bsdbl)
    {
        dsq = 0.0f;
        lstTable.append("速动比率");
        lstTable.append(CWTJ_Base::GetStrDouble(dsdbl));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (dldfzhj_qc != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetStrDouble((dldzchj_qc-dch_qc-dyfzk_qc) / dldfzhj_qc));
                dsq = (dldzchj_qc-dch_qc-dyfzk_qc) / dldfzhj_qc;
                strTemp = CWTJ_Base::GetChangeBFB(dsdbl, (dldzchj_qc-dch_qc-dyfzk_qc) / dldfzhj_qc);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.append("--");
                if (dsdbl > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetStrDouble(dsdbl));
                else if (dsdbl < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetStrDouble(dsdbl));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetSDBL_HLZ(ehy));
        lstTable.append(cwtjzb.GetSDBL_PJ(cwbb, dsdbl, !cwbb.lrb.bSQIsBNLJ&&dldfzhj_qc!=0.0f, dsq, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bzcfzl)
    {
        dsq = 0.0f;
        lstTable.append("资产负债率");
        lstTable.append(CWTJ_Base::GetBFB(dzcfzl, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (dzchj_qc != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB(dfzhj_qc/dzchj_qc, 1.0f));
                dsq = dfzhj_qc/dzchj_qc*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(dzcfzl, dfzhj_qc/dzchj_qc*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.append("--");
                if (dzcfzl > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(dzcfzl, 100.0f));
                else if (dzcfzl < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(dzcfzl, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetZCFZL_HLZ(ehy));
        lstTable.append(cwtjzb.GetZCFZL_PJ(cwbb, dzcfzl/100.0f, !cwbb.lrb.bSQIsBNLJ&&dzchj_qc!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bmll)
    {
        dsq = 0.0f;
        lstTable.append("毛利率");
        lstTable.append(CWTJ_Base::GetBFB(dmll, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB((cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq)/cwbb.lrb.dyysr_sq, 1.0f));
                dsq = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq)/cwbb.lrb.dyysr_sq*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(dmll, (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq)/cwbb.lrb.dyysr_sq*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.append("--");
                if (dmll > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(dmll, 100.0f));
                else if (dmll < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(dmll, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetMLL_HLZ(ehy));
        lstTable.append(cwtjzb.GetMLL_PJ(cwbb, dmll/100.0f, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (blrl)
    {
        dsq = 0.0f;
        lstTable.append("利润率");
        lstTable.append(CWTJ_Base::GetBFB(dlrl, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB(cwbb.lrb.dyylr_sq/cwbb.lrb.dyysr_sq, 1.0f));
                dsq = cwbb.lrb.dyylr_sq/cwbb.lrb.dyysr_sq*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(dlrl, cwbb.lrb.dyylr_sq/cwbb.lrb.dyysr_sq*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.append("--");
                if (dlrl > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(dlrl, 100.0f));
                else if (dlrl < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(dlrl, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetLRL_HLZ(ehy));
        lstTable.append(cwtjzb.GetLRL_PJ(cwbb, dlrl/100.0f, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bjll)
    {
        dsq = 0.0f;
        lstTable.append("净利率");
        lstTable.append(CWTJ_Base::GetBFB(djll, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq/cwbb.lrb.dyysr_sq, 1.0f));
                dsq = cwbb.lrb.djlr_sq/cwbb.lrb.dyysr_sq*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(djll, cwbb.lrb.djlr_sq/cwbb.lrb.dyysr_sq*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.append("--");
                if (djll > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(djll, 100.0f));
                else if (djll < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(djll, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetJLL_HLZ(ehy));
        lstTable.append(cwtjzb.GetJLL_PJ(cwbb, djll/100.0f, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bjzcsyl)
    {
        dsq = 0.0f;
        lstTable.append("净资产收益率");
        lstTable.append(CWTJ_Base::GetBFB(djzcsyl, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstTable.append(CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq / ((dzchj_qc+dzchj_qm)/2), 1.0f));
            dsq = cwbb.lrb.djlr_sq / ((dzchj_qc+dzchj_qm)/2)*100.0f;
            strTemp = CWTJ_Base::GetChangeBFB(djzcsyl, cwbb.lrb.djlr_sq / ((dzchj_qc+dzchj_qm)/2)*100.0f);
            strTemp.replace("+", "↑");
            strTemp.replace("-", "↓");
            lstTable.append(strTemp);
        }
        lstTable.append(cwtjzb.GetJZCSYL_HLZ(ehy));
        lstTable.append(cwtjzb.GetJZCSYL_PJ(cwbb, djzcsyl/100.0f, !cwbb.lrb.bSQIsBNLJ, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (byszkzzl)
    {
        dsq = 0.0f;
        lstTable.append("应收账款周转率");
        lstTable.append(CWTJ_Base::GetStrDouble(dyszkzzl));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstTable.append(CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq / ((dyszk_qc+dyszk_qm)/2)));
            dsq = cwbb.lrb.dyysr_sq / ((dyszk_qc+dyszk_qm)/2);
            strTemp = CWTJ_Base::GetChangeBFB(dyszkzzl, cwbb.lrb.dyysr_sq / ((dyszk_qc+dyszk_qm)/2));
            strTemp.replace("+", "↑");
            strTemp.replace("-", "↓");
            lstTable.append(strTemp);
        }
        lstTable.append(cwtjzb.GetYSZKZZL_HLZ(ehy));
        lstTable.append(cwtjzb.GetYSZKZZL_PJ(cwbb, dyszkzzl, !cwbb.lrb.bSQIsBNLJ, dsq, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bchzzl)
    {
        dsq = 0.0f;
        lstTable.append("存货周转率");
        lstTable.append(CWTJ_Base::GetStrDouble(dchzzl));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstTable.append(CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_sq / ((dch_qc+dch_qm)/2)));
            dsq = cwbb.lrb.dyycb_sq / ((dch_qc+dch_qm)/2);
            strTemp = CWTJ_Base::GetChangeBFB(dchzzl, cwbb.lrb.dyycb_sq / ((dch_qc+dch_qm)/2));
            strTemp.replace("+", "↑");
            strTemp.replace("-", "↓");
            lstTable.append(strTemp);
        }
        lstTable.append(cwtjzb.GetCHZZL_HLZ(ehy));
        lstTable.append(cwtjzb.GetCHZZL_PJ(cwbb, dchzzl, !cwbb.lrb.bSQIsBNLJ, dsq, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (byyfyl)
    {
        dsq = 0.0f;
        lstTable.append("营业费用率");
        lstTable.append(CWTJ_Base::GetBFB(dyyfyl, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB((cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/cwbb.lrb.dyysr_sq, 1.0f));
                dsq = (cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/cwbb.lrb.dyysr_sq*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(dyyfyl, (cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/cwbb.lrb.dyysr_sq*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.push_back("--");
                if (dyyfyl > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(dyyfyl, 100.0f));
                else if (dyyfyl < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(dyyfyl, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetYYFYL_HLZ(ehy));
        lstTable.append(cwtjzb.GetYYFYL_PJ(cwbb, dyyfyl/100.0f, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (bfysrb)
    {
        dsq = 0.0f;
        lstTable.append("费用收入比");
        lstTable.append(CWTJ_Base::GetBFB(dfysrb, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB((cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq+cwbb.lrb.dyycb_sq)/cwbb.lrb.dyysr_sq, 1.0f));
                dsq = (cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq+cwbb.lrb.dyycb_sq)/cwbb.lrb.dyysr_sq*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(dfysrb, (cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq+cwbb.lrb.dyycb_sq)/cwbb.lrb.dyysr_sq*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.push_back("--");
                if (dfysrb > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(dfysrb, 100.0f));
                else if (dfysrb < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(dfysrb, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetFYSRB_HLZ(ehy));
        lstTable.append(cwtjzb.GetFYSRB_PJ(cwbb, dfysrb/100.0f, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (btzsyzb)
    {
        dsq = 0.0f;
        lstTable.append("投资收益占比");
        lstTable.append(CWTJ_Base::GetBFB(dtzsyzb, 100.0f));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dyysr_sq!=0.0f && cwbb.lrb.dtzsy_sq!=0.0f)
            {
                lstTable.append(CWTJ_Base::GetBFB(cwbb.lrb.dtzsy_sq / cwbb.lrb.dyysr_sq, 1.0f));
                dsq = cwbb.lrb.dtzsy_sq / cwbb.lrb.dyysr_sq*100.0f;
                strTemp = CWTJ_Base::GetChangeBFB(dtzsyzb, cwbb.lrb.dtzsy_sq / cwbb.lrb.dyysr_sq*100.0f);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.push_back("--");
                if (dtzsyzb > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetBFB(dtzsyzb, 100.0f));
                else if (dtzsyzb < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetBFB(dtzsyzb, 100.0f));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetTZSYZB_HLZ(ehy));
        lstTable.append(cwtjzb.GetTZSYZB_PJ(cwbb, dtzsyzb/100.0f, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq!=0.0f&&cwbb.lrb.dtzsy_sq!=0.0f, dsq/100.0f, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    if (blxbzbs)
    {
        dsq = 0.0f;
        lstTable.append("利息保障倍数");
        lstTable.append(CWTJ_Base::GetStrDouble(dlxbzbs));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (cwbb.lrb.dlxfy_sq != 0.0f)
            {
                lstTable.append(CWTJ_Base::GetStrDouble((cwbb.lrb.djlr_sq+cwbb.lrb.dlxfy_sq+cwbb.lrb.dsdsfy_sq) / cwbb.lrb.dlxfy_sq));
                dsq = (cwbb.lrb.djlr_sq+cwbb.lrb.dlxfy_sq+cwbb.lrb.dsdsfy_sq) / cwbb.lrb.dlxfy_sq;
                strTemp = CWTJ_Base::GetChangeBFB(dlxbzbs, (cwbb.lrb.djlr_sq+cwbb.lrb.dlxfy_sq+cwbb.lrb.dsdsfy_sq) / cwbb.lrb.dlxfy_sq);
                strTemp.replace("+", "↑");
                strTemp.replace("-", "↓");
                lstTable.append(strTemp);
            }
            else
            {
                lstTable.push_back("--");
                if (dlxbzbs > 0.0f)
                    lstTable.append("↑" + CWTJ_Base::GetStrDouble(dlxbzbs));
                else if (dlxbzbs < 0.0f)
                    lstTable.append("↓" + CWTJ_Base::GetStrDouble(dlxbzbs));
                else
                    lstTable.append("--");
            }
        }
        lstTable.append(cwtjzb.GetLXBZBS_HLZ(ehy));
        lstTable.append(cwtjzb.GetLXBZBS_PJ(cwbb, dlxbzbs, !cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dlxfy_sq!=0.0f, dsq, ehy));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }

    set<int> setHighLight;
    setHighLight.insert(2);
    vecTable = CWTJ_Base::GetTableHtml("关键财务指标", vecTContent, setHighLight, etheme);
    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    return true;
}

// 利润表的指标分析
// 净利润 55.22 万元，较上期（195.99 万元）减少 140.77 万元（-71.82%），主因营收腰斩及投资收益增长有限，营业利润占利润总额 99.45%，营业外收支影响小，但主业营收下滑导致利润承压，需关注后续收入修复能力
// 净利润 69.39 万元，较 2022 年 Q1（55.22 万元）增长 25.66%，主因费用大幅缩减及无上年同期投资收益基数影响；营业利润占利润总额 100%，主业扭亏为盈（2022 年 Q1 营业利润依赖投资收益），盈利真实性提升
// 季度内亏损 9.05 万元，亏损率 24.73%，主因营业费用超支，无有效盈利模式
// 1136.30 万元（上年 - 415.63 万元），主因营收增长及费用优化；1108.28 万元，净利率 16.96%，盈利质量高，彻底扭转上年亏损局面
// 投资收益从 60 万元增至 410.06 万元（增幅 583.43%），成为利润重要支撑，推动利润总额从 1177.15 万元降至 988.16 万元（降幅 16.05%），净利润从 1108.28 万元降至 883.77 万元（降幅 20.26%），降幅小于营收和营业利润，显示投资业务对利润的缓冲作用
// 营业利润：1433.75 万元，同比增长 91.91%，主因成本下降与投资收益增加。净利润：1525.05 万元，同比增长 72.56%，净利率 21.83%（上年 13.86%），盈利质量与效率双提升
// 利润总额从盈利 1655.66 万元转为亏损 417.03 万元，净利润亏损 262.35 万元，主要因营收萎缩叠加资产减值冲击，经营造血能力骤降
// 营业利润：535.87 万元，上年为 - 417.56 万元，主因信用减值损失减少（81.77 万元 vs. 上年 - 561.31 万元）及公允价值收益注入。净利润：428.47 万元，净利率 9.97%，盈利质量依赖金融资产相关收益，主业造血能力仍需观察
// 净利润从 428.47 万元降至 307.79 万元（降幅 28.17%），主要因营收萎缩及投资收益增幅有限（同比增 9.82%）
// 营业利润：398.40 万元，同比增长 30.11%，主因成本下降及信用减值损失减少（31.64 万元 vs. 上年 - 52.89 万元）。净利润：385.83 万元，净利率 16.87%，虽同比增长 25.35%，但营收规模过小，利润绝对值仍偏低，盈利可持续性依赖投资收益
// 净利润 310.73 万元（上年 385.83 万元）同比下降 19.47%，依赖非经常性损益维持表面盈利
// 营业利润：-221.19 万元，上年为盈利 385.85 万元，由盈转亏主因营收崩塌及信用减值损失（-1.54 万元）。净利润：-220.08 万元，净利率 - 75.37%，每百元收入亏损 75 元，持续经营能力存疑
// 本季度净利润 - 34.34 万元，本年累计 - 67.83 万元，亏损主要源于收入不足与费用失控，无投资收益等缓冲来源
// 营业利润：2205.11 万元，上年为 - 273.91 万元，主因投资收益注入，主业实际亏损（营业收入 - 成本费用 =-2233.68 万元）。净利润：2206.27 万元，净利率 1970.98%，盈利质量低，缺乏主业支撑
// 净亏损 5.11 万元，亏损率 - 4,693%，每产生 1 元收入伴随 46.93 元亏损，初创期投入与收入严重不匹配，尚未找到盈利路径
// 净利润：7.01 万元，净利率 0.27%，虽扭亏为盈但盈利水平极低，需提升收入规模或压缩成本
// 营业利润从 8.07 万元转为亏损 1.62 万元，利润总额 - 1.61 万元，净利润 - 1.67 万元，主要因营收萎缩叠加财务费用上升（利息支出增加）
// 净利润：13.92 万元，净利率 0.88%，虽持续盈利但水平极低，需扩大收入规模或进一步降本
// 净利润 - 45.42 万元，较上年 - 13.92 万元亏损扩大 226.30%，主业已无法实现盈利，依赖非经常性损益缺失
// 营业利润：-39.36 万元，上年为盈利 51.09 万元，由盈转亏主因收入暴跌。净利润：-41.70 万元，净利率 - 20.48%，每百元收入亏损 20.48 元，持续经营能力存疑
// 营业利润 - 54.95 万元，利润总额 - 54.65 万元，净利润 - 54.65 万元，亏损额较 2019 年（-45.42 万元）进一步扩大 20.32%
// 净利润：-49.18 万元，上年为 - 41.70 万元，亏损扩大 17.93%，主因管理费用反弹及收入规模不足，盈利模式未改善
// 1.净利润 - 45.50 万元，较上年（-49.18 万元）收窄 7.58%，主要因营业外收入 1678.48 元（政府补助）和财务费用利息收入 196.22 元缓冲，但营业利润 - 45.67 万元，主业亏损持续；销售净利率 - 15.79%，每百元收入亏损 15.79 元，商业模式缺乏盈利逻辑
bool HistoricalFinancialSource::GetLRB_zbfx(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    QString strTemp, strLine;
    vecAllLine.push_back("            <div class=\"blue-rounded-box\">\n"
                         "                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");

    QString strTextColor;
    if (etheme == etheme_dark)
        strTextColor = "#cdcdcd";
    else
        strTextColor = "#121212";

    CWTJ_MS cwtjms;
    CWTJ_ZB cwtjzb;
    bool bYuan = (cwbb.lrb.strDW=="元");
    if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
    {
        strLine = "                    <li style=\"color: " + strTextColor + "\">本期净利润 " + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq) + " 万元";
        strTemp = cwtjzb.GetJLR_MS(cwbb, ehy);
        if (!strTemp.isEmpty())
        {
            strLine += "，";
            strLine += strTemp;
        }
        strLine += "</li>";
        vecAllLine.push_back(strLine);
    }
    else // 可以同比的情况
    {
        strLine = "                    <li style=\"color: " + strTextColor + "\">净利润 " + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq) + " 万元，";
        if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq))
        {
            strLine += "与上期" + cwtjms.GetSame();
        }
        else
        {
            strLine += "较上期（" + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_sq/10000.0f:cwbb.lrb.djlr_sq) + " 万元）";
            if (cwbb.lrb.djlr_bq < cwbb.lrb.djlr_sq)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "了";
            if (cwbb.lrb.djlr_bq < cwbb.lrb.djlr_sq)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f:(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f:(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq));
            strLine += " 万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "（";
                strLine += CWTJ_Base::GetChangeBFB(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq);
                strLine += "）";
            }
        }
        strTemp = cwtjzb.GetJLR_MS(cwbb, ehy);
        if (!strTemp.isEmpty())
        {
            strLine += "，";
            strLine += strTemp;
        }
        strLine += "</li>";
        vecAllLine.push_back(strLine);
    }

    strLine = "                    <li style=\"color: " + strTextColor + "\">毛利率：" + cwtjzb.GetMLL_FX(cwbb, ehy) + "</li>";
    vecAllLine.push_back(strLine);

    strLine = "                    <li style=\"color: " + strTextColor + "\">利润率：" + cwtjzb.GetLRL_FX(cwbb, ehy) + "</li>";
    vecAllLine.push_back(strLine);

    strLine = "                    <li style=\"color: " + strTextColor + "\">净利率：" + cwtjzb.GetJLL_FX(cwbb, ehy) + "</li>";
    vecAllLine.push_back(strLine);

    vecAllLine.push_back("                </ul>\n"
                         "            </div>");
    return true;
}

// 利润表的相关指标的分析
bool HistoricalFinancialSource::GetLRB_zb(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    double dmll_bq = 0.0f;
    double dlrl_bq = 0.0f;
    double djll_bq = 0.0f;
    if (cwbb.lrb.dyysr_bq != 0.0f)
    {
        dmll_bq = (cwbb.lrb.dyysr_bq-cwbb.lrb.dyycb_bq)/cwbb.lrb.dyysr_bq*100.0f;
        dlrl_bq = cwbb.lrb.dyylr_bq/cwbb.lrb.dyysr_bq*100.0f;
        djll_bq = cwbb.lrb.djlr_bq/cwbb.lrb.dyysr_bq*100.0f;
    }

    if (dmll_bq>0.0f && dlrl_bq>0.0f && djll_bq>0.0f) // 全部都大于0，直接绘制这3个指标
    {
        int nTypeMode = CWTJ_Base::GetRandomInt(1);
        vecAllChart.push_back("    gauge_mll = (");
        vecAllChart.push_back("        Gauge()");
        vecAllChart.push_back("        .add(series_name=\"毛利率\", data_pair=[(\"\", " + CWTJ_Base::GetStrDouble(dmll_bq)
                              + ")], min_=0, max_=100, center=[\"20%\", \"51%\"], radius=\"80%\", split_number=10,");
        if (nTypeMode == 0)
            vecAllChart.push_back("            axisline_opts=opts.AxisLineOpts(linestyle_opts=opts.LineStyleOpts(color=[(0.3, \"#316BF3\"), (0.7, \"#B4D802\"), (1, \"#EA7CCC\")], width=20)),");
        // vecAllChart.push_back("			   axistick_opts=opts.AxisTickOpts(is_show=True, length=10, linestyle_opts=opts.LineStyleOpts(color=\"#cdcdcd\", width=2)),"); // 让刻度变色
        if (etheme == etheme_dark)
            vecAllChart.push_back("            axislabel_opts=opts.LabelOpts(color=\"#cdcdcd\", font_size=12),");
        vecAllChart.push_back("            detail_label_opts=opts.LabelOpts(formatter=\"{value}%\", font_size=23, color=\"#37a2da\"),");
        vecAllChart.push_back("            title_label_opts=opts.LabelOpts(font_size=30, color=\"#cdcdcd\"))");
        if (etheme == etheme_dark)
            vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"毛利率\", pos_left=\"17%\", pos_top=\"54%\", title_textstyle_opts=opts.TextStyleOpts(color=\"#cdcdcd\")), legend_opts=opts.LegendOpts(is_show=False))");
        else
            vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"毛利率\", pos_left=\"17%\", pos_top=\"54%\"), legend_opts=opts.LegendOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    gauge_lrl = (");
        vecAllChart.push_back("        Gauge()");
        vecAllChart.push_back("        .add(series_name=\"利润率\", data_pair=[(\"\", " + CWTJ_Base::GetStrDouble(dlrl_bq)
                              + ")], min_=0, max_=100, center=[\"50%\", \"51%\"], radius=\"80%\", split_number=10,");
        if (nTypeMode == 0)
            vecAllChart.push_back("            axisline_opts=opts.AxisLineOpts(linestyle_opts=opts.LineStyleOpts(color=[(0.3, \"#67e0e3\"), (0.7, \"#37a2da\"), (1, \"#fd666d\")], width=20)),");
        if (etheme == etheme_dark)
            vecAllChart.push_back("            axislabel_opts=opts.LabelOpts(color=\"#cdcdcd\", font_size=12),");
        vecAllChart.push_back("            detail_label_opts=opts.LabelOpts(formatter=\"{value}%\", font_size=23, color=\"#37a2da\"),");
        vecAllChart.push_back("            title_label_opts=opts.LabelOpts(font_size=30, color=\"#0c2b60\"))");
        if (etheme == etheme_dark)
            vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"利润率\", pos_left=\"47%\", pos_top=\"54%\", title_textstyle_opts=opts.TextStyleOpts(color=\"#cdcdcd\")), legend_opts=opts.LegendOpts(is_show=False))");
        else
            vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"利润率\", pos_left=\"47%\", pos_top=\"54%\"), legend_opts=opts.LegendOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    gauge_jll = (");
        vecAllChart.push_back("        Gauge()");
        vecAllChart.push_back("        .add(series_name=\"净利率\", data_pair=[(\"\", " + CWTJ_Base::GetStrDouble(djll_bq)
                              + ")], min_=0, max_=100, center=[\"80%\", \"51%\"], radius=\"80%\", split_number=10,");
        if (nTypeMode == 0)
            vecAllChart.push_back("            axisline_opts=opts.AxisLineOpts(linestyle_opts=opts.LineStyleOpts(color=[(0.3, \"#800080\"), (0.7, \"#0C4C8A\"), (1, \"#FC8452\")], width=20)),");
        if (etheme == etheme_dark)
            vecAllChart.push_back("            axislabel_opts=opts.LabelOpts(color=\"#cdcdcd\", font_size=12),");
        vecAllChart.push_back("            detail_label_opts=opts.LabelOpts(formatter=\"{value}%\", font_size=23, color=\"#37a2da\"),");
        vecAllChart.push_back("            title_label_opts=opts.LabelOpts(font_size=30, color=\"#0c2b60\"))");
        if (etheme == etheme_dark)
            vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"净利率\", pos_left=\"77%\", pos_top=\"54%\", title_textstyle_opts=opts.TextStyleOpts(color=\"#cdcdcd\")), legend_opts=opts.LegendOpts(is_show=False))");
        else
            vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"净利率\", pos_left=\"77%\", pos_top=\"54%\"), legend_opts=opts.LegendOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    lrb_zb_grid = (Grid(init_opts=opts.InitOpts(width=\"1000px\", height=\"300px\"))");
        vecAllChart.push_back("        .add(gauge_mll, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"65%\"))");
        vecAllChart.push_back("        .add(gauge_lrl, grid_opts=opts.GridOpts(pos_left=\"35%\", pos_right=\"35%\"))");
        vecAllChart.push_back("        .add(gauge_jll, grid_opts=opts.GridOpts(pos_left=\"65%\", pos_right=\"5%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_lrb_zb_html = lrb_zb_grid.render_embed()");
        vecAllChart.push_back("");

        vecAllLine.push_back("            {grid_lrb_zb_html}");
        return true;
    }

    if (cwbb.lrb.bSQIsBNLJ) // 是本年累计的情况
    {
        vecAllLine.push_back("            <div class=\"data-metric\">");
        vecAllLine.push_back("                <div class=\"data-card\">");
        if (cwbb.lrb.djlr_bq > 0.0f) // 净利润
        {
            if (cwbb.lrb.strDW == "元")
                vecAllLine.push_back("                    <span class=\"highlight-red\">" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f)+ "万元</span>");
            else
                vecAllLine.push_back("                    <span class=\"highlight-red\">" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)+ "万元</span>");
        }
        else if (cwbb.lrb.djlr_bq < 0.0f)
        {
            if (cwbb.lrb.strDW == "元")
                vecAllLine.push_back("                    <span class=\"highlight-green\">" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f)+ "万元</span>");
            else
                vecAllLine.push_back("                    <span class=\"highlight-green\">" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)+ "万元</span>");
        }
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00万元</span>");
        QString strSQName = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
        vecAllLine.push_back("                    <p><b>净利润</b></p>");
        if (cwbb.lrb.strDW == "元")
            vecAllLine.push_back("                    <small>" + strSQName + "净利润：" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f)+ "万元</small>");
        else
            vecAllLine.push_back("                    <small>" + strSQName + "净利润：" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)+ "万元</small>");
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("                <div class=\"data-card\">");
        double dmll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dmll_sq = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq) / cwbb.lrb.dyysr_sq * 100.0f;
        if (dmll_bq > 0.0f)
            vecAllLine.push_back("                    <span class=\"highlight-red\">" + CWTJ_Base::GetBFB(dmll_bq, 100.0f)+ "</span>");
        else if (dmll_bq < 0.0f)
            vecAllLine.push_back("                    <span class=\"highlight-green\">" + CWTJ_Base::GetBFB(dmll_bq, 100.0f)+ "</span>");
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        vecAllLine.push_back("                    <p><b>毛利率</b></p>");
        vecAllLine.push_back("                    <small>" + strSQName + "毛利率：" + CWTJ_Base::GetBFB(dmll_sq, 100.0f)+ "</small>");
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("                <div class=\"data-card\">");
        double dlrl_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dlrl_sq = cwbb.lrb.dyylr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (dlrl_bq > 0.0f)
            vecAllLine.push_back("                    <span class=\"highlight-red\">" + CWTJ_Base::GetBFB(dlrl_bq, 100.0f)+ "</span>");
        else if (dlrl_bq < 0.0f)
            vecAllLine.push_back("                    <span class=\"highlight-green\">" + CWTJ_Base::GetBFB(dlrl_bq, 100.0f)+ "</span>");
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        vecAllLine.push_back("                    <p><b>利润率</b></p>");
        vecAllLine.push_back("                    <small>" + strSQName + "利润率：" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f)+ "</small>");
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("                <div class=\"data-card\">");
        double djll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            djll_sq = cwbb.lrb.djlr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (djll_bq > 0.0f)
            vecAllLine.push_back("                    <span class=\"highlight-red\">" + CWTJ_Base::GetBFB(djll_bq, 100.0f)+ "</span>");
        else if (djll_bq < 0.0f)
            vecAllLine.push_back("                    <span class=\"highlight-green\">" + CWTJ_Base::GetBFB(djll_bq, 100.0f)+ "</span>");
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        vecAllLine.push_back("                    <p><b>净利率</b></p>");
        vecAllLine.push_back("                    <small>" + strSQName + "净利率：" + CWTJ_Base::GetBFB(djll_sq, 100.0f)+ "</small>");
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("            </div>");
    }
    else // 是和往年同期对比
    {
        vecAllLine.push_back("            <div class=\"data-metric\">");
        vecAllLine.push_back("                <div class=\"data-card\">");
        if (cwbb.lrb.djlr_sq != 0.0f)
        {
            if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 净利润上涨
                vecAllLine.push_back("                    <span class=\"highlight-red\">↑" + CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq))+ "</span>");
            else
                vecAllLine.push_back("                    <span class=\"highlight-green\">↓" + CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq))+ "</span>");
        }
        else
        {
            if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 净利润上涨
                vecAllLine.push_back("                    <span class=\"highlight-red\">↑100.00%</span>");
            else if (cwbb.lrb.djlr_bq < cwbb.lrb.djlr_sq)
                vecAllLine.push_back("                    <span class=\"highlight-green\">↓100.00%</span>");
            else
                vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        }
        vecAllLine.push_back("                    <p><b>净利润</b></p>");
        if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq)
        {
            if (cwbb.lrb.strDW == "元")
                vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "万元升至"
                                     + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq/10000.0f) + "万元</small>");
            else
                vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "万元升至"
                                     + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq) + "万元</small>");
        }
        else if (cwbb.lrb.djlr_bq < cwbb.lrb.djlr_sq)
        {
            if (cwbb.lrb.strDW == "元")
                vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "万元降至"
                                     + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq/10000.0f) + "万元</small>");
            else
                vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "万元降至"
                                     + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq) + "万元</small>");
        }
        else
        {
            if (cwbb.lrb.strDW == "元")
                vecAllLine.push_back("                    <small>保持" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "万元/small>");
            else
                vecAllLine.push_back("                    <small>保持" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "万元</small>");
        }
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("                <div class=\"data-card\">");
        double dmll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dmll_sq = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq) / cwbb.lrb.dyysr_sq * 100.0f;
        if (dmll_bq > dmll_sq)
            vecAllLine.push_back("                    <span class=\"highlight-red\">↑" + CWTJ_Base::GetBFB(dmll_bq-dmll_sq, 100.0f)+ "</span>");
        else if (dmll_bq < dmll_sq)
            vecAllLine.push_back("                    <span class=\"highlight-green\">↓" + CWTJ_Base::GetBFB(dmll_sq-dmll_bq, 100.0f)+ "</span>");
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        vecAllLine.push_back("                    <p><b>毛利率</b></p>");
        if (dmll_bq > dmll_sq)
            vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetBFB(dmll_sq, 100.0f) + "升至"
                                 + CWTJ_Base::GetBFB(dmll_bq, 100.0f) + "</small>");
        else if (dmll_bq < dmll_sq)
            vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetBFB(dmll_sq, 100.0f) + "降至"
                                 + CWTJ_Base::GetBFB(dmll_bq, 100.0f) + "</small>");
        else
            vecAllLine.push_back("                    <small>保持" + CWTJ_Base::GetBFB(dmll_sq, 100.0f) + "不变</small>");
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("                <div class=\"data-card\">");
        double dlrl_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dlrl_sq = cwbb.lrb.dyylr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (dlrl_bq > dlrl_sq)
            vecAllLine.push_back("                    <span class=\"highlight-red\">↑" + CWTJ_Base::GetBFB(dlrl_bq-dlrl_sq, 100.0f)+ "</span>");
        else if (dlrl_bq < dlrl_sq)
            vecAllLine.push_back("                    <span class=\"highlight-green\">↓" + CWTJ_Base::GetBFB(dlrl_sq-dlrl_bq, 100.0f)+ "</span>");
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        vecAllLine.push_back("                    <p><b>利润率</b></p>");
        if (dlrl_bq > dlrl_sq)
            vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f) + "升至"
                                 + CWTJ_Base::GetBFB(dlrl_bq, 100.0f) + "</small>");
        else if (dlrl_bq < dlrl_sq)
            vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f) + "降至"
                                 + CWTJ_Base::GetBFB(dlrl_bq, 100.0f) + "</small>");
        else
            vecAllLine.push_back("                    <small>保持" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f) + "不变</small>");
        vecAllLine.push_back("                </div>");

        vecAllLine.push_back("                <div class=\"data-card\">");
        double djll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            djll_sq = cwbb.lrb.djlr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (djll_bq > djll_sq)
            vecAllLine.push_back("                    <span class=\"highlight-red\">↑" + CWTJ_Base::GetBFB(djll_bq-djll_sq, 100.0f)+ "</span>");
        else if (djll_bq < djll_sq)
            vecAllLine.push_back("                    <span class=\"highlight-green\">↓" + CWTJ_Base::GetBFB(djll_sq-djll_bq, 100.0f)+ "</span>");
        else
            vecAllLine.push_back("                    <span class=\"highlight-green\">0.00%</span>");
        vecAllLine.push_back("                    <p><b>净利率</b></p>");
        if (djll_bq > djll_sq)
            vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetBFB(djll_sq, 100.0f) + "升至"
                                 + CWTJ_Base::GetBFB(djll_bq, 100.0f) + "</small>");
        else if (djll_bq < djll_sq)
            vecAllLine.push_back("                    <small>从" + CWTJ_Base::GetBFB(djll_sq, 100.0f) + "降至"
                                 + CWTJ_Base::GetBFB(djll_bq, 100.0f) + "</small>");
        else
            vecAllLine.push_back("                    <small>保持" + CWTJ_Base::GetBFB(djll_sq, 100.0f) + "不变</small>");
        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");
    }

    return true;
}

// 利润表收入成本组成分析
bool HistoricalFinancialSource::GetLRB_srcb(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    const bool noIncome = cwbb.lrb.dyysr_bq==0.0f&&cwbb.lrb.dqtsy_bq==0.0f&&cwbb.lrb.dtzsy_bq==0&&cwbb.lrb.djcktqsy_bq==0.0f&&cwbb.lrb.dgyjzbdsy_bq==0.0f
            &&cwbb.lrb.dxyjzss_bq==0.0f&&cwbb.lrb.dzcjzss_bq==0.0f&&cwbb.lrb.dzcczsy_bq==0.0f;
    const bool noCost = cwbb.lrb.dyycb_bq==0.0f&&cwbb.lrb.dsjjfj_bq==0.0f&&cwbb.lrb.dxsfy_bq==0.0f&&cwbb.lrb.dglfy_bq==0.0f&&cwbb.lrb.dyffy_bq==0.0f
            &&cwbb.lrb.dcwfy_bq==0.0f;
    if (noIncome || noCost)
    {
        QStringList names;
        if (noIncome && noCost)
        {
            vecAllLine.push_back("            <p class=\"notice\">本期收入及成本费用均为零，无可分析的本期组成金额。</p>");
            return true;
        }
        if (noIncome)
        {
            vecAllLine.push_back("            <p class=\"notice\">本期收入合计为零，收入占比不适用；已发生的成本费用继续列示如下。</p>");
            const double total = cwbb.lrb.dyycb_bq + cwbb.lrb.dsjjfj_bq + cwbb.lrb.dxsfy_bq
                + cwbb.lrb.dglfy_bq + cwbb.lrb.dyffy_bq + cwbb.lrb.dcwfy_bq;
            return GetLRB_cbfx(cwbb, vecAllChart, vecAllLine, names, total, strError, ehy, etheme);
        }
        vecAllLine.push_back("            <p class=\"notice\">本期成本费用均为零，成本费用占比不适用；已发生的收入继续列示如下。</p>");
        const double total = cwbb.lrb.dyysr_bq + cwbb.lrb.dqtsy_bq + cwbb.lrb.dtzsy_bq + cwbb.lrb.djcktqsy_bq
            + cwbb.lrb.dgyjzbdsy_bq + cwbb.lrb.dxyjzss_bq + cwbb.lrb.dzcjzss_bq + cwbb.lrb.dzcczsy_bq;
        return GetLRB_srfx(cwbb, vecAllChart, vecAllLine, names, total, strError, ehy, etheme);
    }

    QStringList lstSR, lstCB;
    double dTotalSR = 0.0f;
    double dTotalCB = 0.0f;
    lstSR.append("营业收入");
    lstCB.append("营业成本");
    bool bHaveNegative = false;
    QString strSRLabels, strCBLabels, strSRValues, strCBValues;
    strSRLabels = "    srcb_sr_labels = [\"营业收入\"";
    strSRValues = "    srcb_sr_values = [";
    if (cwbb.lrb.strDW == "元")
        strSRValues += CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq/10000.0f);
    else
        strSRValues += CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq);
    if (cwbb.lrb.dyysr_bq < 0.0f)
        bHaveNegative = true;
    dTotalSR += cwbb.lrb.dyysr_bq;
    if (cwbb.lrb.dqtsy_bq != 0.0f)
    {
        lstSR.append("其他收益");
        strSRLabels += ", \"其他收益\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dqtsy_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dqtsy_bq);
        dTotalSR += cwbb.lrb.dqtsy_bq;
        if (cwbb.lrb.dqtsy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dtzsy_bq != 0.0f)
    {
        lstSR.append("投资收益");
        strSRLabels += ", \"投资收益\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dtzsy_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dtzsy_bq);
        dTotalSR += cwbb.lrb.dtzsy_bq;
        if (cwbb.lrb.dtzsy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.djcktqsy_bq != 0.0f)
    {
        lstSR.append("净敞口套期收益");
        strSRLabels += ", \"净敞口套期收益\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.djcktqsy_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.djcktqsy_bq);
        dTotalSR += cwbb.lrb.djcktqsy_bq;
        if (cwbb.lrb.djcktqsy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dgyjzbdsy_bq != 0.0f)
    {
        lstSR.append("公允价值变动收益");
        strSRLabels += ", \"公允价值变动收益\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dgyjzbdsy_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dgyjzbdsy_bq);
        dTotalSR += cwbb.lrb.dgyjzbdsy_bq;
        if (cwbb.lrb.dgyjzbdsy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dxyjzss_bq != 0.0f)
    {
        lstSR.append("信用减值损失");
        strSRLabels += ", \"信用减值损失\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dxyjzss_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dxyjzss_bq);
        dTotalSR += cwbb.lrb.dxyjzss_bq;
        if (cwbb.lrb.dxyjzss_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dzcjzss_bq != 0.0f)
    {
        lstSR.append("资产减值损失");
        strSRLabels += ", \"资产减值损失\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dzcjzss_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dzcjzss_bq);
        dTotalSR += cwbb.lrb.dzcjzss_bq;
        if (cwbb.lrb.dzcjzss_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dzcczsy_bq != 0.0f)
    {
        lstSR.append("资产处置收益");
        strSRLabels += ", \"资产处置收益\"";
        if (cwbb.lrb.strDW == "元")
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dzcczsy_bq/10000.0f);
        else
            strSRValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dzcczsy_bq);
        dTotalSR += cwbb.lrb.dzcczsy_bq;
        if (cwbb.lrb.dzcczsy_bq < 0.0f)
            bHaveNegative = true;
    }
    strSRLabels += "]";
    strSRValues += "]";

    strCBLabels = "    srcb_cb_labels = [\"营业成本\"";
    strCBValues = "    srcb_cb_values = [";
    if (cwbb.lrb.strDW == "元")
        strCBValues += CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_bq/10000.0f);
    else
        strCBValues += CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_bq);
    dTotalCB += cwbb.lrb.dyycb_bq;
    if (cwbb.lrb.dyycb_bq < 0.0f)
        bHaveNegative = true;
    if (cwbb.lrb.dsjjfj_bq != 0.0f)
    {
        lstCB.append("税金及附加");
        strCBLabels += ", \"税金及附加\"";
        if (cwbb.lrb.strDW == "元")
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dsjjfj_bq/10000.0f);
        else
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dsjjfj_bq);
        dTotalCB += cwbb.lrb.dsjjfj_bq;
        if (cwbb.lrb.dsjjfj_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dxsfy_bq != 0.0f)
    {
        lstCB.append("销售费用");
        strCBLabels += ", \"销售费用\"";
        if (cwbb.lrb.strDW == "元")
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dxsfy_bq/10000.0f);
        else
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dxsfy_bq);
        dTotalCB += cwbb.lrb.dxsfy_bq;
        if (cwbb.lrb.dxsfy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dglfy_bq != 0.0f)
    {
        lstCB.append("管理费用");
        strCBLabels += ", \"管理费用\"";
        if (cwbb.lrb.strDW == "元")
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dglfy_bq/10000.0f);
        else
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dglfy_bq);
        dTotalCB += cwbb.lrb.dglfy_bq;
        if (cwbb.lrb.dglfy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dcwfy_bq != 0.0f)
    {
        lstCB.append("财务费用");
        strCBLabels += ", \"财务费用\"";
        if (cwbb.lrb.strDW == "元")
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dcwfy_bq/10000.0f);
        else
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dcwfy_bq);
        dTotalCB += cwbb.lrb.dcwfy_bq;
        if (cwbb.lrb.dcwfy_bq < 0.0f)
            bHaveNegative = true;
    }
    if (cwbb.lrb.dyffy_bq != 0.0f)
    {
        lstCB.append("研发费用");
        strCBLabels += ", \"研发费用\"";
        if (cwbb.lrb.strDW == "元")
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dyffy_bq/10000.0f);
        else
            strCBValues += ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dyffy_bq);
        dTotalCB += cwbb.lrb.dyffy_bq;
        if (cwbb.lrb.dyffy_bq < 0.0f)
            bHaveNegative = true;
    }
    strCBLabels += "]";
    strCBValues += "]";

    vecAllChart.push_back(strSRLabels);
    vecAllChart.push_back(strSRValues);
    vecAllChart.push_back(strCBLabels);
    vecAllChart.push_back(strCBValues);

    if (bHaveNegative)
    {
        QString strColor1, strColor2, strColor3, strColor4;
        CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
        vecAllChart.push_back("    srcb_sr_COLOR = \"" + strColor1 + "\"");
        vecAllChart.push_back("    srcb_cb_COLOR = \"" + strColor3 + "\"");
        vecAllChart.push_back("    srcb_sr_bar = (");
        vecAllChart.push_back("	   Bar()");
        vecAllChart.push_back("        .add_xaxis(srcb_sr_labels)");
        vecAllChart.push_back("        .add_yaxis(\"收入组成(万元)\", srcb_sr_values, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=srcb_sr_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"收入组成\", pos_left=\"1%\", pos_top=\"0%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=15))))");
        vecAllChart.push_back("    srcb_cb_bar = (");
        vecAllChart.push_back("	   Bar()");
        vecAllChart.push_back("        .add_xaxis(srcb_cb_labels)");
        vecAllChart.push_back("        .add_yaxis(\"成本组成(万元)\", srcb_cb_values, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=srcb_cb_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"成本组成\", pos_left=\"51%\", pos_top=\"0%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"85%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=15))))");
        vecAllChart.push_back("    grid_srcb = (Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"400px\"))");
        vecAllChart.push_back("        .add(srcb_sr_bar, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\"))");
        vecAllChart.push_back("        .add(srcb_cb_bar, grid_opts=opts.GridOpts(pos_left=\"55%\", pos_right=\"5%\")))");
        vecAllChart.push_back("    grid_srcb_html = grid_srcb.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        vecAllChart.push_back((QString)"    lrb_srcb_custom_formatter = \"{b}\\n{c}" + "万元" + "\\n({d}%)\"");
        vecAllChart.push_back("    lrb_srcb_sr_pie = (");
        vecAllChart.push_back("        Pie()");
        vecAllChart.push_back((QString)"        .add(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "收入组成" + "\", [list(z) for z in zip(srcb_sr_labels, srcb_sr_values)], "
                              "radius=[\"0%\", \"50%\"], center=[\"25%\", \"55%\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "收入组成\", "
                              "pos_left=\"0%\", pos_top=\"3%\",), "
                              "legend_opts=opts.LegendOpts(orient=\"horizontal\", pos_top=\"12%\", pos_left=\"0%\"),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("        .set_series_opts(label_opts=opts.LabelOpts(formatter=lrb_srcb_custom_formatter),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    lrb_srcb_cb_pie = (");
        vecAllChart.push_back("        Pie()");
        vecAllChart.push_back("        .add(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName)
                              + "成本组成\", [list(z) for z in zip(srcb_cb_labels, srcb_cb_values)], radius=[\"0%\", \"50%\"], center=[\"75%\", \"55%\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName)
                              + "成本组成\", pos_left=\"52%\", pos_top=\"3%\",), "
                              "legend_opts=opts.LegendOpts(orient=\"horizontal\", pos_top=\"12%\", pos_left=\"52%\"),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("        .set_series_opts(label_opts=opts.LabelOpts(formatter=lrb_srcb_custom_formatter),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_srcb = (");
        vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"400px\"))");
        vecAllChart.push_back("        .add(lrb_srcb_sr_pie, grid_opts=opts.GridOpts(pos_left=\"0%\", pos_right=\"50%\", pos_top=\"35%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("        .add(lrb_srcb_cb_pie, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"0%\", pos_top=\"35%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_srcb_html = grid_srcb.render_embed()");
        vecAllChart.push_back("");
    }

    vecAllLine.push_back("            {grid_srcb_html}");
    GetLRB_srfx(cwbb, vecAllChart, vecAllLine, lstSR, dTotalSR, strError, ehy, etheme);
    GetLRB_cbfx(cwbb, vecAllChart, vecAllLine, lstCB, dTotalCB, strError, ehy, etheme);

    return true;
}

// 利润表的成本分析
bool HistoricalFinancialSource::GetLRB_cbfx(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QStringList& lstCB, double dTotalCB, QString &strError,
                             ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<QString> vecTable;
    QStringList lstTable;
    lstTable.append("项目");
    lstTable.append(cwbb.lrb.strBQName);
    lstTable.append("占比");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.append(cwbb.lrb.strSQName);
        lstTable.append("变动幅度");
    }
    lstTable.append("评价");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    QString strLine, strTemp;
    bool bYuan = (cwbb.lrb.strDW=="元");
    AddSRCBItem(cwbb, "营业成本", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dyycb_bq, cwbb.lrb.dyycb_sq, dTotalCB, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dsjjfj_bq != 0.0f)
        AddSRCBItem(cwbb, "税金及附加", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dsjjfj_bq, cwbb.lrb.dsjjfj_sq, dTotalCB, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dxsfy_bq != 0.0f)
        AddSRCBItem(cwbb, "销售费用", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dxsfy_bq, cwbb.lrb.dxsfy_sq, dTotalCB, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dglfy_bq != 0.0f)
        AddSRCBItem(cwbb, "管理费用", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dglfy_bq, cwbb.lrb.dglfy_sq, dTotalCB, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dcwfy_bq != 0.0f)
        AddSRCBItem(cwbb, "财务费用", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dcwfy_bq, cwbb.lrb.dcwfy_sq, dTotalCB, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dyffy_bq != 0.0f)
        AddSRCBItem(cwbb, "研发费用", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dyffy_bq, cwbb.lrb.dyffy_sq, dTotalCB, lstTable, vecTContent, ehy);

    set<int> setHighLight;
    if (!cwbb.lrb.bSQIsBNLJ)
        setHighLight.insert(5);
    setHighLight.insert(3);
    vecTable = CWTJ_Base::GetTableHtml("成本项目变动情况说明（<b>单位：万元</b>）", vecTContent, setHighLight, etheme);

    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    return true;
}

// 利润表的收入分析
bool HistoricalFinancialSource::GetLRB_srfx(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QStringList& lstSR, double dTotalSR, QString &strError,
                             ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<QString> vecTable;
    QStringList lstTable;
    lstTable.append("项目");
    lstTable.append(cwbb.lrb.strBQName);
    lstTable.append("占比");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.append(cwbb.lrb.strSQName);
        lstTable.append("变动幅度");
    }
    lstTable.append("评价");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    QString strLine, strTemp;
    bool bYuan = (cwbb.lrb.strDW=="元");
    AddSRCBItem(cwbb, "营业收入", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dqtsy_bq != 0.0f)
        AddSRCBItem(cwbb, "其他收益", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dqtsy_bq, cwbb.lrb.dqtsy_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dtzsy_bq != 0.0f)
        AddSRCBItem(cwbb, "投资收益", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dtzsy_bq, cwbb.lrb.dtzsy_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.djcktqsy_bq != 0.0f)
        AddSRCBItem(cwbb, "净敞口套期收益", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.djcktqsy_bq, cwbb.lrb.djcktqsy_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dgyjzbdsy_bq != 0.0f)
        AddSRCBItem(cwbb, "公允价值变动收益", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dgyjzbdsy_bq, cwbb.lrb.dgyjzbdsy_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dxyjzss_bq != 0.0f)
        AddSRCBItem(cwbb, "信用减值损失", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dxyjzss_bq, cwbb.lrb.dxyjzss_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dzcjzss_bq != 0.0f)
        AddSRCBItem(cwbb, "资产减值损失", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dzcjzss_bq, cwbb.lrb.dzcjzss_sq, dTotalSR, lstTable, vecTContent, ehy);

    if (cwbb.lrb.dzcczsy_bq != 0.0f)
        AddSRCBItem(cwbb, "资产处置收益", cwbb.lrb.bSQIsBNLJ, bYuan, cwbb.lrb.dzcczsy_bq, cwbb.lrb.dzcczsy_sq, dTotalSR, lstTable, vecTContent, ehy);

    set<int> setHighLight;
    if (!cwbb.lrb.bSQIsBNLJ)
        setHighLight.insert(5);
    setHighLight.insert(3);
    vecTable = CWTJ_Base::GetTableHtml("收入项目变动情况说明（<b>单位：万元</b>）", vecTContent, setHighLight, etheme);

    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    return true;
}

void HistoricalFinancialSource::AddSRCBItem(CWBB& cwbb, QString strName, bool bSQIsBNLJ, bool bYuan, double dbq, double dsq, double dTotal, QStringList& lstTable,
                             vector<QStringList>& vecTContent, ENUM_CWTJ_HY ehy)
{
    lstTable.append(strName);
    lstTable.append(bYuan?CWTJ_Base::GetLocaleDouble(dbq/10000.0f):CWTJ_Base::GetLocaleDouble(dbq));
    lstTable.append(CWTJ_Base::GetBFB(dbq, dTotal));
    QString strLine, strTemp;
    if (!bSQIsBNLJ)
    {
        lstTable.append(bYuan?CWTJ_Base::GetLocaleDouble(dsq/10000.0f):CWTJ_Base::GetLocaleDouble(dsq));
        if (qFuzzyCompare(dbq, dsq))
            strLine = "--";
        else
        {
            if (dsq != 0.0f)
            {
                strTemp = CWTJ_Base::GetChangeBFB(dbq, dsq);
                if (strTemp.left(1) == "+")
                    strTemp.replace("+", "↑");
                else if (strTemp.left(1) == "-")
                    strTemp.replace("-", "↓");
                strLine = strTemp;
            }
            else
            {
                if (dbq > 0.0f)
                    strLine = "↑" + (bYuan?CWTJ_Base::GetLocaleDouble(dbq/10000.0f):CWTJ_Base::GetLocaleDouble(dbq));
                else
                    strLine = "↓" + (bYuan?CWTJ_Base::GetLocaleDouble(dbq/10000.0f):CWTJ_Base::GetLocaleDouble(dbq));
            }
        }
        lstTable.append(strLine);
    }
    CWTJ_ZB cwtjzb;
    lstTable.append(cwtjzb.GetLRB_SRCBFX(cwbb, strName, dbq, dsq, dTotal, ehy));
    vecTContent.push_back(lstTable);
    lstTable.clear();
}

// 所有者权益的变化
// 中小企业当中，出现“其他权益工具”、“减：库存股”的概率极低，AI的回答
bool HistoricalFinancialSource::GetZCFZB_syzqybh(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> vecsyzqyxm;
    EquityReportSection::Items(cwbb.zcfzb, vecsyzqyxm);
    if (vecsyzqyxm.empty()) // 这种情况应该是不可能发生的
    {
        EquityReportSection::HtmlNotice(cwbb.zcfzb, vecAllLine);
        return true;
    }

    // 有可能出现：实收资本（或股本）/减：已归还投资/实收资本（或股本）净额的模式
    set<QString> setName;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); ++it)
    {
        for (auto itset=setName.begin(); itset!=setName.end(); ++itset)
        {
            if (it->strName.indexOf(*itset) == 0)
            {
                setName.erase(itset);
                break;
            }
        }
        setName.insert(it->strName);
    }
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (setName.find(it->strName) == setName.end())
            it = vecsyzqyxm.erase(it);
        else
            ++it;
    }

    QString strLine, strTemp;
    CWTJ_ZB cwtjzb;
    bool bHaveNegative = false;
    bool bMinInQM      = true;
    double dMinValue   = 10000000000.0f;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (it->dqm<0.0f || it->dqc<0.0f)
        {
            bHaveNegative = true;
            if (it->dqc < dMinValue)
            {
                dMinValue = it->dqc;
                bMinInQM  = false;
            }
            if (it->dqm < dMinValue)
            {
                dMinValue = it->dqm;
                bMinInQM  = true;
            }
        }

        if (it->dqc==0.0f && it->dqm==0.0f)
            it = vecsyzqyxm.erase(it);
        else
            ++it;
    }
    if (vecsyzqyxm.empty()) // 这种情况应该是不可能发生的
    {
        EquityReportSection::HtmlNotice(cwbb.zcfzb, vecAllLine);
        return true;
    }

    double dsyzqyhj_qc = cwbb.zcfzb.GetValue("所有者权益(或股东权益)合计", true);
    double dsyzqyhj_qm = cwbb.zcfzb.GetValue("所有者权益(或股东权益)合计", false);
    if (dsyzqyhj_qc == 0.0f)
    {
        for (ZCFZB_Item item : vecsyzqyxm)
        {
            dsyzqyhj_qc += item.dqc;
        }
    }
    if (dsyzqyhj_qm == 0.0f)
    {
        for (ZCFZB_Item item : vecsyzqyxm)
        {
            dsyzqyhj_qm += item.dqm;
        }
    }

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLabels, strIniValues, strFinalValues;
    strLabels      = "    syzqy_labels = [";
    strIniValues   = "    syzqy_initial_values = [";
    strFinalValues = "    syzqy_final_values = [";
    for (ZCFZB_Item item : vecsyzqyxm)
    {
        if (item.strName.indexOf("(") < 0)
            strTemp = item.strName;
        else
            strTemp = item.strName.left(item.strName.indexOf("("));
        strLabels += "\"" + strTemp + "\", ";

        strIniValues += CWTJ_Base::GetStrDouble(bYuan?item.dqc/10000.0f:item.dqc);
        strIniValues += ", ";

        strFinalValues += CWTJ_Base::GetStrDouble(bYuan?item.dqm/10000.0f:item.dqm);
        strFinalValues += ", ";
    }
    if (strLabels.right(2) == ", ")
        strLabels = strLabels.left(strLabels.length()-2);
    if (strIniValues.right(2) == ", ")
        strIniValues = strIniValues.left(strIniValues.length()-2);
    if (strFinalValues.right(2) == ", ")
        strFinalValues = strFinalValues.left(strFinalValues.length()-2);
    strLabels += "]";
    strIniValues += "]";
    strFinalValues += "]";
    if (!bHaveNegative) // 全部都是正数
    {
        vecAllChart.push_back(strLabels);
        vecAllChart.push_back(strIniValues);
        vecAllChart.push_back(strFinalValues);
        vecAllChart.push_back((QString)"    syzqy_custom_formatter = \"{b}\\n{c}" + /*cwbb.zcfzb.strDW +*/ "万元\\n({d}%)\"");
        vecAllChart.push_back("    syzqy_initial_pie = (");
        vecAllChart.push_back("        Pie()");
        vecAllChart.push_back("        .add(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", [list(z) for z in zip(syzqy_labels, syzqy_initial_values)], "
                              "radius=[\"0%\", \"50%\"], center=[\"25%\", \"55%\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "所有者权益合计（"
                              + CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qc/10000.0f:dsyzqyhj_qc) + /*cwbb.zcfzb.strDW +*/ "万元）\", "
                              "pos_left=\"0%\", pos_top=\"3%\",), "
                              "legend_opts=opts.LegendOpts(orient=\"horizontal\", pos_top=\"12%\", pos_left=\"0%\"),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("        .set_series_opts(label_opts=opts.LabelOpts(formatter=syzqy_custom_formatter, font_size=14),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    syzqy_final_pie = (");
        vecAllChart.push_back("        Pie()");
        vecAllChart.push_back("        .add(\"期末\", [list(z) for z in zip(syzqy_labels, syzqy_final_values)], radius=[\"0%\", \"50%\"], center=[\"75%\", \"55%\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"期末所有者权益合计（"
                              + CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qm/10000.0f:dsyzqyhj_qm) + /*cwbb.zcfzb.strDW +*/ "万元）\", pos_left=\"52%\", pos_top=\"3%\",), "
                              "legend_opts=opts.LegendOpts(orient=\"horizontal\", pos_top=\"12%\", pos_left=\"52%\"),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("        .set_series_opts(label_opts=opts.LabelOpts(formatter=syzqy_custom_formatter, font_size=14),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_syzqy = (");
        vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"400px\"))");
        vecAllChart.push_back("        .add(syzqy_initial_pie, grid_opts=opts.GridOpts(pos_left=\"0%\", pos_right=\"50%\", pos_top=\"35%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("        .add(syzqy_final_pie, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"0%\", pos_top=\"35%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_syzqy_html = grid_syzqy.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        QString strColor1, strColor2, strColor3, strColor4;
        CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
        vecAllChart.push_back(strLabels);
        vecAllChart.push_back(strIniValues);
        vecAllChart.push_back(strFinalValues);
        vecAllChart.push_back("    syzqy_line = (");
        vecAllChart.push_back("        Line(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\"))");
        vecAllChart.push_back("        .add_xaxis(syzqy_labels)");
        if (bMinInQM)
            strTemp = "top";
        else
            strTemp = "bottom";
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", syzqy_initial_values, color=\""
                              + strColor1 + "\", label_opts=opts.LabelOpts(position='" + strTemp + "', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                              + /*cwbb.zcfzb.strDW +*/ "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5))");
        if (bMinInQM)
            strTemp = "bottom";
        else
            strTemp = "top";
        vecAllChart.push_back("        .add_yaxis(\"期末\", syzqy_final_values, color=\"" + strColor2 + "\", label_opts=opts.LabelOpts(position='"
                              + strTemp + "', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}" + /*cwbb.zcfzb.strDW +*/ "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5))");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"所有者权益变化趋势（"
                              + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "：" + CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qc/10000.0f:dsyzqyhj_qc)
                              + /*cwbb.zcfzb.strDW +*/ "万元 ~ " + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName)
                              + "：" + CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qm/10000.0f:dsyzqyhj_qm) /*+ cwbb.zcfzb.strDW*/
                              + "万元）\"), tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"5%\"),toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    syzqy_line_html = syzqy_line.render_embed()");
        vecAllChart.push_back("");
    }

    vecAllLine.push_back("        <div class=\"section\">");
    strLine = "            <h2 class=\"sub-title\">1.3、所有者权益：";
    strLine += cwtjzb.GetSYZQY_Title(cwbb, ehy);
    strLine += "</h2>";
    vecAllLine.push_back(strLine);
    if (!bHaveNegative)
        vecAllLine.push_back("            {grid_syzqy_html}");
    else
        vecAllLine.push_back("            {syzqy_line_html}");

    return true;
}

// 所有者权益中的关键项目的变化
bool HistoricalFinancialSource::GetZCFZB_syzqybh_gjxm(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> vecsyzqyxm;
    EquityReportSection::Items(cwbb.zcfzb, vecsyzqyxm);
    if (vecsyzqyxm.empty()) // 这种情况应该是不可能发生的
    {
        return true; // The preceding equity section already explains missing detail.
    }

    // 有可能出现：实收资本（或股本）/减：已归还投资/实收资本（或股本）净额的模式
    set<QString> setName;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); ++it)
    {
        for (auto itset=setName.begin(); itset!=setName.end(); ++itset)
        {
            if (it->strName.indexOf(*itset) == 0)
            {
                setName.erase(itset);
                break;
            }
        }
        setName.insert(it->strName);
    }
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (setName.find(it->strName) == setName.end())
            it = vecsyzqyxm.erase(it);
        else
            ++it;
    } // 把名称有问题，有子项的去除掉

    QString strLine, strTemp;
    CWTJ_ZB cwtjzb;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (it->dqc==0.0f && it->dqm==0.0f)
            it = vecsyzqyxm.erase(it);
        else
            ++it;
    } // 把全部为0的去除掉
    if (vecsyzqyxm.empty()) // 这种情况应该是不可能发生的
    {
        return true;
    }

    QList<QString> lstxm = {"实收资本", "实收资本(或股本)", "实收资本(或股本)净额", "未分配利润", "其他综合收益", "专项储备"};
    vector<ZCFZB_Item> vecsyzqy_change;
    for (ZCFZB_Item item : vecsyzqyxm)
    {
        if (lstxm.contains(item.strName)) // 起码有一个不为0
            vecsyzqy_change.push_back(item);
    }
    if (vecsyzqy_change.empty())
        return true;

    vector<QString> vecTable;
    QStringList lstTable;
    lstTable.append("项目");
    lstTable.append(cwbb.zcfzb.strQCName);
    lstTable.append(cwbb.zcfzb.strQMName);
    lstTable.append("变动幅度");
    lstTable.append("评价");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    double dzbgj_qm = cwbb.zcfzb.GetValue("资本公积", false);
    double dzbgj_qc = cwbb.zcfzb.GetValue("资本公积", true);
    double dyygj_qm = cwbb.zcfzb.GetValue("盈余公积", false);
    double dyygj_qc = cwbb.zcfzb.GetValue("盈余公积", true);

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    for (int i=0; i<vecsyzqy_change.size(); ++i)
    {
        ZCFZB_Item item = vecsyzqy_change.at(i);
        lstTable.clear();

        if (item.strName.indexOf("实收资本") >= 0)
        {
            strTemp = "实收资本";
            if (dzbgj_qc!=0.0f || dzbgj_qm!=0.0f)
                strTemp += "+资本公积";
            lstTable.append(strTemp);
            if (dzbgj_qc!=0.0f || dzbgj_qm!=0.0f)
            {
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc)+"+"+CWTJ_Base::GetLocaleDouble(bYuan?dzbgj_qc/10000.0f:dzbgj_qc));
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm)+"+"+CWTJ_Base::GetLocaleDouble(bYuan?dzbgj_qm/10000.0f:dzbgj_qm));
                if (qFuzzyCompare(item.dqc+dzbgj_qc, item.dqm+dzbgj_qm))
                    strLine = "--";
                else
                {
                    if (item.dqc+dzbgj_qc != 0.0f)
                    {
                        strTemp = CWTJ_Base::GetChangeBFB(item.dqm+dzbgj_qm, item.dqc+dzbgj_qc);
                        if (strTemp.left(1) == "+")
                            strTemp.replace("+", "↑");
                        else if (strTemp.left(1) == "-")
                            strTemp.replace("-", "↓");
                        strLine = strTemp;
                    }
                    else
                    {
                        if (item.dqm+dzbgj_qm > 0.0f)
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dzbgj_qm)/10000.0f:(item.dqm+dzbgj_qm));
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dzbgj_qm)/10000.0f:(item.dqm+dzbgj_qm));
                    }
                }
                lstTable.append(strLine);
            }
            else
            {
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc));
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm));
                if (qFuzzyCompare(item.dqc, item.dqm))
                    strLine = "--";
                else
                {
                    if (item.dqc != 0.0f)
                    {
                        strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                        if (strTemp.left(1) == "+")
                            strTemp.replace("+", "↑");
                        else if (strTemp.left(1) == "-")
                            strTemp.replace("-", "↓");
                        strLine = strTemp;
                    }
                    else
                    {
                        if (item.dqm > 0.0f)
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm);
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm);
                    }
                }
                lstTable.append(strLine);
            }
        }
        else if (item.strName.indexOf("未分配利润") == 0)
        {
            strTemp = "未分配利润";
            if (dyygj_qc!=0.0f || dyygj_qm!=0.0f)
                strTemp += "+盈余公积";
            lstTable.append(strTemp);
            if (dyygj_qc!=0.0f || dyygj_qm!=0.0f)
            {
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc)+"+"+CWTJ_Base::GetLocaleDouble(bYuan?dyygj_qc/10000.0f:dyygj_qc));
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm)+"+"+CWTJ_Base::GetLocaleDouble(bYuan?dyygj_qm/10000.0f:dyygj_qm));
                if (qFuzzyCompare(item.dqc+dyygj_qc, item.dqm+dyygj_qm))
                    strLine = "--";
                else
                {
                    if (item.dqc+dyygj_qc != 0.0f)
                    {
                        strTemp = CWTJ_Base::GetChangeBFB(item.dqm+dyygj_qm, item.dqc+dyygj_qc);
                        if (strTemp.left(1) == "+")
                            strTemp.replace("+", "↑");
                        else if (strTemp.left(1) == "-")
                            strTemp.replace("-", "↓");
                        strLine = strTemp;
                    }
                    else
                    {
                        if (item.dqm+dyygj_qm > 0.0f)
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dyygj_qm)/10000.0f:(item.dqm+dyygj_qm));
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dyygj_qm)/10000.0f:(item.dqm+dyygj_qm));
                    }
                }
                lstTable.append(strLine);
            }
            else
            {
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc));
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm));
                if (qFuzzyCompare(item.dqc, item.dqm))
                    strLine = "--";
                else
                {
                    if (item.dqc != 0.0f)
                    {
                        strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                        if (strTemp.left(1) == "+")
                            strTemp.replace("+", "↑");
                        else if (strTemp.left(1) == "-")
                            strTemp.replace("-", "↓");
                        strLine = strTemp;
                    }
                    else
                    {
                        if (item.dqm > 0.0f)
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm);
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm);
                    }
                }
                lstTable.append(strLine);
            }
        }
        else
        {
            strTemp = item.strName;
            lstTable.append(strTemp);
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc));
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm));
            if (qFuzzyCompare(item.dqc, item.dqm))
                strLine = "--";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strLine = strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm);
                    else
                        strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm);
                }
            }
            lstTable.append(strLine);
        }
        lstTable.append(cwtjzb.GetSYZQYFX(cwbb, item, ehy));
        vecTContent.push_back(lstTable);
    }

    set<int> setHighLight;
    setHighLight.insert(4);
    vecTable = CWTJ_Base::GetTableHtml("所有者权益关键项目变动情况说明（<b>单位：万元</b>）", vecTContent, setHighLight, etheme);

    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    return true;
}

// 总负债中的关键项目变化
bool HistoricalFinancialSource::GetZCFZB_zfzbh_gjxm(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, bool bHaveFZZB, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> vecfzxm;
    cwbb.zcfzb.Get_xm(vecfzxm, ezcfz_fz);
    if (vecfzxm.empty()) // 这种情况应该是不可能发生的
    {
        vecAllLine.push_back("            <p class=\"notice\">未提供可用的负债明细，无法展示负债关键项目表；不以零值补齐。</p>");
        return true;
    }

    QList<QString> lstxm = {"应付账款", "应付款项", "合同负债", "应付职工薪酬", "应付工资", "递延所得税负债", "应交税金", "应交税费", "应交税款", "应付税金", "应付税费", "应付税款",
                            "其他应付款", "其他应交款", "预收账款", "预收款项", "短期借款"};
    vector<ZCFZB_Item> vecfz_change;
    for (ZCFZB_Item item : vecfzxm)
    {
        if (lstxm.contains(item.strName)) // 保留来源中真实存在的零余额项目
            vecfz_change.push_back(item);
    }
    if (vecfz_change.empty())
    {
        vecAllLine.push_back("            <p class=\"notice\">已提供负债汇总，但未提供可匹配的负债关键项目明细；不以零值补齐。</p>");
        return true;
    }

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 generator(seed);
    std::shuffle(vecfz_change.begin(), vecfz_change.end(), generator); // 将顺序打乱

    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    CWTJ_ZB cwtjzb;

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    int nXMIndex = 0;
    vector<QString> vecTable;
    // 明细表始终输出，说明模式只影响后续文字。
    {
        QStringList lstTable;
        lstTable.append("项目");
        lstTable.append(cwbb.zcfzb.strQCName);
        lstTable.append(cwbb.zcfzb.strQMName);
        lstTable.append("变动幅度");
        lstTable.append("评价");
        vector<QStringList> vecTContent;
        vecTContent.push_back(lstTable);
        lstTable.clear();

        nXMIndex = 0;
        for (int i=vecfz_change.size()-1; i>=0; --i)
        {
            ZCFZB_Item item = vecfz_change.at(i);
            ++nXMIndex;
            lstTable.clear();

            lstTable.append(item.strName);
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc));
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm));
            if (qFuzzyCompare(item.dqc, item.dqm))
                strLine = "--";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strLine = strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                    else
                        strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                }
            }
            lstTable.append(strLine);
            lstTable.append(cwtjzb.GetFZZBFX(cwbb, item, ehy));
            vecTContent.push_back(lstTable);
        }

        set<int> setHighLight;
        setHighLight.insert(4);
        vecTable = CWTJ_Base::GetTableHtml("负债类关键项目变动情况说明（<b>单位：万元</b>）", vecTContent, setHighLight, etheme);
    }

    if (bHaveFZZB)
        vecAllLine.push_back("            <p><b>1.2.3、关键项目</b>：</p>");
    else
        vecAllLine.push_back("            <p><b>1.2.2、关键项目</b>：</p>");
    vecAllLine.push_back("            {bar_zcfzb_zfzbh_gjxm_html}");
    // 明细表始终输出，说明模式只影响后续文字。
    {
        for (QString str1 : vecTable)
        {
            vecAllLine.push_back(str1);
        }
    }

    QString strTextColor;
    if (etheme == etheme_dark)
        strTextColor = "#cdcdcd";
    else
        strTextColor = "#121212";

    if (s_nMSType == 1)
    {
        vecAllLine.push_back("            <div class=\"blue-rounded-box\">\n"
                             "                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
        nXMIndex = 0;
        for (size_t i=0; i<vecfz_change.size(); ++i)
        {
            ZCFZB_Item item = vecfz_change.at(i);

            strLine = "                    <li style=\"color: " + strTextColor + "\">";
            if (vecfz_change.size() > 1)
            {
                strTemp.sprintf("%d）", ++nXMIndex);
                strLine += strTemp;
            }
            strLine += item.strName;

            if (!qFuzzyCompare(item.dqc, item.dqm))
            {
                strLine += "：从";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc);
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                if (item.dqm > item.dqc) // 上升了
                    strLine += cwtjms.GetIncrease();
                else
                    strLine += cwtjms.GetDecrease();
                strLine += "到";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "，";

                if (qFuzzyCompare(item.dqm, 0.0f)) // 期末降为0了
                    strLine += /*cwtjms.GetTo0MS(item.strName)*/cwtjzb.GetFZZBFX(cwbb, vecfz_change.at(i), ehy);
                else
                {
                    if (item.dqm > item.dqc) // 上升了
                        strLine += cwtjms.GetIncrease();
                    else
                        strLine += cwtjms.GetDecrease();
                    strLine += "了";
                    strLine += CWTJ_Base::GetLocaleDouble(bYuan?((item.dqm-item.dqc)/10000.0f):(item.dqm-item.dqc)).remove('-');
                    strLine += /*cwbb.zcfzb.strDW*/"万元";
                    if (item.dqc != 0.0f)
                    {
                        strLine += "（";
                        strLine += CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                        strLine += "），";
                    }
                    else
                        strLine += "，";

                    strLine += cwtjzb.GetFZZBFX(cwbb, vecfz_change.at(i), ehy);
                }
            }
            else
            {
                strLine += "：";
                QString strReturn = cwtjzb.GetFZZBFX(cwbb, vecfz_change.at(i), ehy);
                if (!strReturn.isEmpty())
                    strLine += strReturn;
                else
                    strLine += "期初与期末的值" + cwtjms.GetSame();
            }
            strLine += "。</li>";
            vecAllLine.push_back(strLine);
        }
        vecAllLine.push_back("                </ul>\n"
                             "            </div>");
    }

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    vecAllChart.push_back("    bar_zcfzb_zfzbh_gjxm = (");
    strLine = "        Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\"))";
    vecAllChart.push_back(strLine);
    strLine = "        .add_xaxis([";
    for (int i=vecfz_change.size()-1; i>=0; --i)
    {
        strLine += "\"";
        strLine += vecfz_change.at(i).strName;
        strLine += "\"";
        if (i != 0)
            strLine += ", ";
    }
    strLine += "])";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(\"";
    strLine += cwbb.zcfzb.strQCName;
    strLine += "\", [";
    for (int i=vecfz_change.size()-1; i>=0; --i)
    {
        strLine += CWTJ_Base::GetStrDouble(bYuan?(vecfz_change.at(i).dqc/10000.0f):vecfz_change.at(i).dqc);
        if (i != 0)
            strLine += ", ";
    }
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=\"";
    strLine += strColor2;
    strLine += "\", border_width=0),";
    //strLine += "border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = (QString)"            label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\", "
                       "formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString();}\"\"\")))";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(\"";
    strLine += cwbb.zcfzb.strQMName;
    strLine += "\", [";
    for (int i=vecfz_change.size()-1; i>=0; --i)
    {
        strLine += CWTJ_Base::GetStrDouble(bYuan?(vecfz_change.at(i).dqm/10000.0f):vecfz_change.at(i).dqm);
        if (i != 0)
            strLine += ", ";
    }
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=\"";
    strLine += strColor4;
    strLine += "\", border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = (QString)"            label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"))"; // , bar_width=" + ((nXMIndex<=5)?"25":"15") + "
    // strLine += ".reversal_axis()";
    vecAllChart.push_back(strLine);
    strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"负债重点项目" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和期末对比情况\", subtitle=\"单位：";
    strLine += /*cwbb.zcfzb.strDW +*/ "万元\"), xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=15)))";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    bar_zcfzb_zfzbh_gjxm_html = bar_zcfzb_zfzbh_gjxm.render_embed()");
    vecAllChart.push_back("");

    return true;
}

// 负债中的指标分析
// 流动比率：流动资产÷流动负债；速度比率：(流动资产-存货)÷流动负债；资产负债率：总负债÷总资产×100%
bool HistoricalFinancialSource::GetZCFZB_zfzbh_zb(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, bool& bHaveFZZB, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    double dfzhj_qm    = cwbb.zcfzb.GetValue("负债总计", false);
    double dfzhj_qc    = cwbb.zcfzb.GetValue("负债总计", true);
    double dldfzhj_qc  = cwbb.zcfzb.GetValue("流动负债合计", true);
    double dldfzhj_qm  = cwbb.zcfzb.GetValue("流动负债合计", false);
    double dfldfzhj_qc = cwbb.zcfzb.GetValue("非流动负债合计", true);
    double dfldfzhj_qm = cwbb.zcfzb.GetValue("非流动负债合计", false);
    if (dfldfzhj_qc == 0.0f)
        dfldfzhj_qc = cwbb.zcfzb.GetValue("长期负债合计", true);
    if (dfldfzhj_qm == 0.0f)
        dfldfzhj_qm = cwbb.zcfzb.GetValue("长期负债合计", false);
    if (dfldfzhj_qc==0.0f && dfzhj_qc!=0.0f && dfzhj_qc-dldfzhj_qc!=0.0f)
        dfldfzhj_qc = dfzhj_qc-dldfzhj_qc;
    if (dfldfzhj_qm==0.0f && dfzhj_qm!=0.0f && dfzhj_qm-dldfzhj_qm!=0.0f)
        dfldfzhj_qm = dfzhj_qm-dldfzhj_qm;
    if (dfzhj_qc==0.0f && (dldfzhj_qc!=0.0f || dfldfzhj_qc!=0.0f))
        dfzhj_qc = dldfzhj_qc + dfldfzhj_qc;
    if (dfzhj_qm==0.0f && (dldfzhj_qm!=0.0f || dfldfzhj_qm!=0.0f))
        dfzhj_qm = dldfzhj_qm + dfldfzhj_qm;

    double dldzchj_qm = cwbb.zcfzb.GetValue("流动资产合计", false);
    double dch_qm     = cwbb.zcfzb.GetValue("存货", false);
    double dyfzk_qm   = cwbb.zcfzb.GetValue("预付账款", false);
    if (dyfzk_qm == 0.0f)
        dyfzk_qm = cwbb.zcfzb.GetValue("预付款项", false);
    double dzchj_qm   = cwbb.zcfzb.GetValue("资产合计", false);

    if (dldfzhj_qm==0.0f || dzchj_qm==0.0f) // 分母为0了，直接退出
    {
        bHaveFZZB = false;
        return true;
    }

    double dldbl  = dldzchj_qm / dldfzhj_qm; // 流动比率
    double dsdbl  = (dldzchj_qm-dch_qm-dyfzk_qm) / dldfzhj_qm;
    double dzcfzl = dfzhj_qm / dzchj_qm;
    QString strTemp;
    strTemp.sprintf("%.4f", dzcfzl);
    LegacyAnalysisHelpers::CutDoubleStringTailZero(strTemp);

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    if (s_nMSType%2 == 0)
    {
        vecAllChart.push_back("    zfzbh_zb_indicators = [{\"name\": \"流动比率：" + CWTJ_Base::GetStrDouble(dldbl)
                              + "\", \"max\": " + CWTJ_Base::GetStrDouble(std::ceil((dldbl+0.5f)*2.0/2.0)) + "}, {\"name\": \"速动比率："
                              + CWTJ_Base::GetStrDouble(dsdbl) + "\", \"max\": " + CWTJ_Base::GetStrDouble(std::ceil((dsdbl+0.5f)*2.0/2.0))
                              + "}, {\"name\": \"资产负债率：" + CWTJ_Base::GetBFB(dfzhj_qm, dzchj_qm) + "\", \"max\": 100}]");
        vecAllChart.push_back("    zfzbh_zb_values = [" + CWTJ_Base::GetStrDouble(dldbl) + ", " + CWTJ_Base::GetStrDouble(dsdbl) + ", "
                              + CWTJ_Base::GetStrDouble(dzcfzl*100.0f) + "]");
        vecAllChart.push_back("    zfzbh_zb_radar = (");
        vecAllChart.push_back("        Radar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"400px\"))");
        vecAllChart.push_back("        .add_schema(schema=zfzbh_zb_indicators, center=[\"50%\", \"65%\"], "
                              "splitarea_opt=opts.SplitAreaOpts(is_show=True, areastyle_opts=opts.AreaStyleOpts(opacity=1)), "
                              "textstyle_opts=opts.TextStyleOpts(color=\"#333\"),)");
        vecAllChart.push_back("        .add(series_name=\"财务指标\", data=[zfzbh_zb_values], linestyle_opts=opts.LineStyleOpts(color=\"" + strColor1 + "\", width=3), "
                              "areastyle_opts=opts.AreaStyleOpts(opacity=0.5, color=\"" + strColor1 + "\"),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, font_size=14, font_weight=\"bold\", formatter=\"{c}\"),)");
        vecAllChart.push_back("        .set_series_opts(label_opts=opts.LabelOpts(is_show=False))");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"偿债指标雷达图\", pos_left=\"center\", pos_top=\"6%\"), legend_opts=opts.LegendOpts(is_show=False),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    radar_zfzbh_zb_html = zfzbh_zb_radar.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        vecAllChart.push_back("    zfzbh_zb_current_ratio = " + CWTJ_Base::GetStrDouble(dldbl));
        vecAllChart.push_back("    zfzbh_zb_quick_ratio = " + CWTJ_Base::GetStrDouble(dsdbl));
        vecAllChart.push_back("    zfzbh_zb_debt_ratio = " + strTemp);
        vecAllChart.push_back("    scatter_zfzbh_zb = (");
        vecAllChart.push_back("        Scatter()");
        vecAllChart.push_back("        .add_xaxis([\"流动比率\", \"速动比率\"])");
        vecAllChart.push_back("        .add_yaxis(\"短期偿债能力指标\", [zfzbh_zb_current_ratio, zfzbh_zb_quick_ratio], label_opts=opts.LabelOpts(formatter=\"{c}\", font_size=14, font_weight=\"bold\"), symbol_size=30,");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor1 + "\"))");
        vecAllChart.push_back("       .set_global_opts(title_opts=opts.TitleOpts(title=\"流动比率与速动比率\", pos_left=\"10%\"), yaxis_opts=opts.AxisOpts(name=\"比率值\", min_=0, max_="
                              + CWTJ_Base::GetStrDouble((dldbl>dsdbl)?(std::ceil((dldbl+0.5f)*2.0/2.0)):(std::ceil((dsdbl+0.5f)*2.0/2.0))) + "),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=\"{c}\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"horizontal\", pos_left=\"10%\", pos_top=\"8%\", align=\"left\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    liquid_zfzbh_zb = (");
        vecAllChart.push_back("        Liquid()");
        vecAllChart.push_back("        .add(\"资产负债率\", [zfzbh_zb_debt_ratio], center=[\"75%\", \"57%\"], is_outline_show=True,");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(font_size=36, formatter=JsCode(\"function (param) { return (param.value * 100).toFixed(2) + '%'; }\"), "
                              "position=\"inside\",), color=[\"" + strColor3 + "\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"资产负债率\", pos_left=\"70%\"),  ");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=JsCode(\"\"\"function(params) {");
        vecAllChart.push_back("                        if (typeof params.value === 'number') {return '资产负债率: ' + (params.value * 100).toFixed(2) + '%';}");
        vecAllChart.push_back("                        else if (typeof params.rawData === 'number') {return '资产负债率: ' + (params.rawData * 100).toFixed(2) + '%';}");
        vecAllChart.push_back("                        return '资产负债率: 未知';}\"\"\")),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_zfzbh_zb = (Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"400px\"))");
        vecAllChart.push_back("        .add(scatter_zfzbh_zb, grid_opts=opts.GridOpts(pos_left=\"10%\", pos_right=\"49%\", pos_top=\"25%\", pos_bottom=\"8%\"))");
        vecAllChart.push_back("        .add(liquid_zfzbh_zb, grid_opts=opts.GridOpts(pos_left=\"90%\", pos_right=\"0%\", pos_bottom=\"0%\")))");
        vecAllChart.push_back("    grid_zfzbh_zb_html = grid_zfzbh_zb.render_embed()");
        vecAllChart.push_back("");
    }

    CWTJ_ZB cwtjzb;
    vector<QString> vecTable;
    QString strLine;
    QStringList lstTable;
    lstTable.append("名称");
    lstTable.append("定义");
    lstTable.append("计算方法");
    lstTable.append("合理值");
    lstTable.append("当前值");
    lstTable.append("评价");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    lstTable.append("流动比率");
    lstTable.append(cwtjzb.GetLDBLDY());
    lstTable.append("=流动资产÷流动负债");
    lstTable.append(cwtjzb.GetLDBL_HLZ(ehy));
    lstTable.append(CWTJ_Base::GetStrDouble(dldbl));
    lstTable.append(cwtjzb.GetLDBLFX(dldbl, dch_qm, ehy));
    vecTContent.push_back(lstTable);
    lstTable.clear();

    lstTable.append("速动比率");
    lstTable.append(cwtjzb.GetSDBLDY());
    lstTable.append("=(流动资产-存货-预付账款)÷流动负债");
    lstTable.append(cwtjzb.GetSDBL_HLZ(ehy));
    lstTable.append(CWTJ_Base::GetStrDouble(dsdbl));
    lstTable.append(cwtjzb.GetSDBLFX(dsdbl, ehy));
    vecTContent.push_back(lstTable);
    lstTable.clear();

    lstTable.append("资产负债率");
    lstTable.append(cwtjzb.GetZCFZLDY());
    lstTable.append("=负债总额÷资产总额×100%");
    lstTable.append(cwtjzb.GetZCFZL_HLZ(ehy));
    lstTable.append(CWTJ_Base::GetBFB(dfzhj_qm, dzchj_qm));
    lstTable.append(cwtjzb.GetZCFZLFX(dzcfzl, ehy));
    vecTContent.push_back(lstTable);
    lstTable.clear();

    set<int> setHighLight;
    setHighLight.insert(5);
    vecTable = CWTJ_Base::GetTableHtml("指标数据说明", vecTContent, setHighLight, etheme);
#if 0
    vecTable.push_back("    table_zfzbh_zb = Table()");
    strLine = "    headers_zfzbh_zb = [\"名称\", \"定义\", \"计算方法\", \"合理值\", \"当前值\", \"评价\"]";
    vecTable.push_back(strLine);
    vecTable.push_back("    rows_zfzbh_zb = [");

    strLine = "        [\"流动比率\", \"" + cwtjzb.GetLDBLDY() + "\", \"=流动资产÷流动负债\", \"" + cwtjzb.GetLDBL_HLZ() + "\", \""
            + CWTJ_Base::GetStrDouble(dldbl) + "\", \"" + cwtjzb.GetLDBLFX(dldbl, dch_qm) + "\"],";
    vecTable.push_back(strLine);
    strLine = "        [\"速动比率\", \"" + cwtjzb.GetSDBLDY() + "\", \"=(流动资产-存货-预付账款)÷流动负债\", \"" + cwtjzb.GetSDBL_HLZ() + "\", \""
            + CWTJ_Base::GetStrDouble(dsdbl) + "\", \"" + cwtjzb.GetSDBLFX(dsdbl) + "\"],";
    vecTable.push_back(strLine);
    strLine = "        [\"资产负债率\", \"" + cwtjzb.GetZCFZLDY() + "\", \"=负债总额÷资产总额×100%\", \"" + cwtjzb.GetZCFZL_HLZ() + "\", \""
            + CWTJ_Base::GetBFB(dfzhj_qm, dzchj_qm) + "\", \"" + cwtjzb.GetZCFZLFX(dzcfzl) + "\"],";
    vecTable.push_back(strLine);

    vecTable.push_back("    ]");
    vecTable.push_back("    table_zfzbh_zb.add(headers_zfzbh_zb, rows_zfzbh_zb)");
    vecTable.push_back("    table_zfzbh_zb_html = table_zfzbh_zb.render_embed().replace('<table',"
                           " '<table class=\"zfzbh-zb-table\"')");
    vecTable.push_back("");

    for (QString str1 : vecTable)
    {
        vecAllChart.push_back(str1);
    }
#endif

    vecAllLine.push_back("            <p><b>1.2.2、偿债指标分析</b>：</p>");
    if (s_nMSType%2 == 0)
        vecAllLine.push_back("            {radar_zfzbh_zb_html}");
    else
        vecAllLine.push_back("            {grid_zfzbh_zb_html}");
    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    bHaveFZZB = true;
    return true;
}

// 总资产变化中的关键项目变化
bool HistoricalFinancialSource::GetZCFZB_zzcbh_gjxm(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> veczcxm;
    cwbb.zcfzb.Get_xm(veczcxm, ezcfz_zc);
    if (veczcxm.empty()) // 这种情况应该是不可能发生的
    {
        vecAllLine.push_back("            <p class=\"notice\">未提供可用的资产明细，无法展示资产关键项目表；不以零值补齐。</p>");
        return true;
    }

    // 要重点分析的项目
    QList<QString> lstxm;
    lstxm.append("货币资金");
    lstxm.append("应收账款");
    lstxm.append("存货");
    lstxm.append("其他应收款");
    lstxm.append("固定资产");
    lstxm.append("固定资产合计");
    lstxm.append("固定资产总计");
    lstxm.append("固定资产账面价值");
    lstxm.append("固定资产净额");
    lstxm.append("无形资产");
    lstxm.append("长期待摊费用");
    lstxm.append("交易性金融资产");
    lstxm.append("以公允价值计量且其变动计入当期损益的金融资产");
    lstxm.append("衍生金融资产");
    lstxm.append("长期股权投资");
    lstxm.append("债权投资");
    lstxm.append("债券投资");
    lstxm.append("其他债权投资");
    lstxm.append("其他债券投资");
    lstxm.append("其他权益工具投资");
    lstxm.append("投资性房地产");
    lstxm.append("其他非流动金融资产");
    vector<ZCFZB_Item> veczc_change;
    for (ZCFZB_Item item : veczcxm)
    {
        if (/*(veczcxm.at(i).dqc!=0.0f || veczcxm.at(i).dqm!=0.0f) && */lstxm.contains(item.strName)) // 如果期初、期末都为0，像存货是可以分析一下的
            veczc_change.push_back(item);
    }
    if (veczc_change.empty())
    {
        vecAllLine.push_back("            <p class=\"notice\">已提供资产汇总，但未提供可匹配的资产关键项目明细；不以零值补齐。</p>");
        return true;
    }

    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::mt19937 generator(seed);
    std::shuffle(veczc_change.begin(), veczc_change.end(), generator); // 将顺序打乱

    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    CWTJ_ZB cwtjzb;
    int nXMIndex = 0;
    for (ZCFZB_Item item : veczc_change)
    {
        ++nXMIndex;
    }
    if (nXMIndex == 0)
        return true;

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    vector<QString> vecTable;
    // 保留已解析的零值和负数，不由说明模式决定明细是否可见。
    {
        QStringList lstTable;
        lstTable.append("项目");
        lstTable.append(cwbb.zcfzb.strQCName);
        lstTable.append(cwbb.zcfzb.strQMName);
        lstTable.append("变动幅度");
        lstTable.append("评价");
        vector<QStringList> vecTContent;
        vecTContent.push_back(lstTable);
        lstTable.clear();

        nXMIndex = 0;
        for (int i=veczc_change.size()-1; i>=0; --i)
        {
            ZCFZB_Item item = veczc_change.at(i);
            ++nXMIndex;
            lstTable.clear();

            lstTable.append(item.strName);
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc));
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm));
            if (qFuzzyCompare(item.dqc, item.dqm))
                strLine = "--";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strLine = strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                    else
                        strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                }
            }
            lstTable.append(strLine);
            lstTable.append(cwtjzb.GetZCZBFX(cwbb, item, ehy));
            vecTContent.push_back(lstTable);
        }

        set<int> setHighLight;
        setHighLight.insert(4);
        vecTable = CWTJ_Base::GetTableHtml("资产类关键项目变动情况说明（<b>单位：万元</b>）", vecTContent, setHighLight, etheme);
    }

    vecAllLine.push_back("            <p><b>1.1.2、关键项目</b>：</p>");
    vecAllLine.push_back("            {bar_zcfzb_zzcbh_gjxm_html}");
    // 保留已解析的零值和负数，不由说明模式决定明细是否可见。
    {
        for (QString str1 : vecTable)
        {
            vecAllLine.push_back(str1);
        }
    }

    QString strTextColor;
    if (etheme == etheme_dark)
        strTextColor = "#cdcdcd";
    else
        strTextColor = "#121212";

    if (s_nMSType == 1)
    {
        vecAllLine.push_back("            <div class=\"blue-rounded-box\">\n"
                             "                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
        nXMIndex = 0;
        for (size_t i=0; i<veczc_change.size(); ++i)
        {
            ZCFZB_Item item = veczc_change.at(i);
            strLine = "                    <li style=\"color: " + strTextColor + "\">";
            if (veczc_change.size() > 1)
            {
                strTemp.sprintf("%d）", ++nXMIndex);
                strLine += strTemp;
            }
            strLine += item.strName;

            if (!qFuzzyCompare(item.dqc, item.dqm))
            {
                strLine += "：从";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc);
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                if (item.dqm > item.dqc) // 上升了
                    strLine += cwtjms.GetIncrease();
                else
                    strLine += cwtjms.GetDecrease();
                strLine += "到";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "，";

                if (qFuzzyCompare(item.dqm, 0.0f)) // 期末降为0了
                    strLine += cwtjms.GetTo0MS(item.strName);
                else
                {
                    if (item.dqm > item.dqc) // 上升了
                        strLine += cwtjms.GetIncrease();
                    else
                        strLine += cwtjms.GetDecrease();
                    strLine += "了";
                    strLine += CWTJ_Base::GetLocaleDouble(bYuan?((item.dqm-item.dqc)/10000.0f):(item.dqm-item.dqc)).remove('-');
                    strLine += /*cwbb.zcfzb.strDW*/"万元";
                    if (item.dqc != 0.0f)
                    {
                        strLine += "（";
                        strLine += CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                        strLine += "），";
                    }
                    else
                        strLine += "，";

                    strLine += cwtjzb.GetZCZBFX(cwbb, veczc_change.at(i), ehy);
                }
            }
            else
            {
                strLine += "：";
                /*strLine += cwtjms.GetSame();*/
                QString strReturn = cwtjzb.GetZCZBFX(cwbb, veczc_change.at(i), ehy);
                if (!strReturn.isEmpty())
                    strLine += strReturn;
                else
                    strLine += "期初与期末的值" + cwtjms.GetSame();
            }
            strLine += "。</li>";
            vecAllLine.push_back(strLine);
        }
        vecAllLine.push_back("                </ul>\n"
                             "            </div>");
    }

    if (veczc_change.size() == 1) // 只有1个指标产生了变化，然后要看资产是不是全部来自于这个指标
    {
        double dzchj_qm = cwbb.zcfzb.GetValue("资产总计", false);
        if (qFuzzyCompare(veczc_change.at(0).dqm, dzchj_qm)) // 资产全部来自某个指标
        {
            strLine = "            <p><b>" + veczc_change.at(0).strName + "在资产总计中占比100%</b>，";
            strLine += cwtjms.GetDepend1MS(veczc_change.at(0).strName);
            strLine += "。</p>";
            vecAllLine.push_back(strLine);
         }
    }

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    vecAllChart.push_back("    bar_zcfzb_zzcbh_gjxm = (");
    strLine = "        Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\"))";
    vecAllChart.push_back(strLine);
    strLine = "        .add_xaxis([";
    for (size_t i=0; i<veczc_change.size(); ++i)
    {
        strLine += "\"";
        strLine += veczc_change.at(i).strName;
        strLine += "\"";
        if (i != veczc_change.size()-1)
            strLine += ", ";
    }
    strLine += "])";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(\"";
    strLine += cwbb.zcfzb.strQCName;
    strLine += "\", [";
    for (size_t i=0; i<veczc_change.size(); ++i)
    {
        strLine += CWTJ_Base::GetStrDouble(bYuan?(veczc_change.at(i).dqc/10000.0f):veczc_change.at(i).dqc);
        if (i != veczc_change.size()-1)
            strLine += ", ";
    }
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=\"";
    strLine += strColor2;
    strLine += "\", border_width=0),";
    //strLine += "border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = (QString)"            label_opts=opts.LabelOpts(position='right', distance=2, font_size=14, font_weight=\"bold\"))"; // , bar_width=" + ((nXMIndex<=5)?"25":"15") + "
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(\"";
    strLine += cwbb.zcfzb.strQMName;
    strLine += "\", [";
    for (size_t i=0; i<veczc_change.size(); ++i)
    {
        strLine += CWTJ_Base::GetStrDouble(bYuan?(veczc_change.at(i).dqm/10000.0f):veczc_change.at(i).dqm);
        if (i != veczc_change.size()-1)
            strLine += ", ";
    }
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=\"";
    strLine += strColor4;
    strLine += "\", border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = (QString)"            label_opts=opts.LabelOpts(position='right', distance=2, font_size=14, font_weight=\"bold\"))"; // , bar_width=" + ((nXMIndex<=5)?"25":"15") + "
    strLine += ".reversal_axis()";
    vecAllChart.push_back(strLine);
    strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"资产重点项目" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和期末对比情况\", subtitle=\"单位：";
    strLine += /*cwbb.zcfzb.strDW +*/ "万元\"))";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    bar_zcfzb_zzcbh_gjxm_html = bar_zcfzb_zzcbh_gjxm.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool HistoricalFinancialSource::GetZCFZB_zfzbh(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    double dfzhj_qm    = cwbb.zcfzb.GetValue("负债总计", false);
    double dfzhj_qc    = cwbb.zcfzb.GetValue("负债总计", true);
    double dldfzhj_qc  = cwbb.zcfzb.GetValue("流动负债合计", true);
    double dldfzhj_qm  = cwbb.zcfzb.GetValue("流动负债合计", false);
    double dfldfzhj_qc = cwbb.zcfzb.GetValue("非流动负债合计", true);
    double dfldfzhj_qm = cwbb.zcfzb.GetValue("非流动负债合计", false);
    if (dfldfzhj_qc == 0.0f)
        dfldfzhj_qc = cwbb.zcfzb.GetValue("长期负债合计", true);
    if (dfldfzhj_qm == 0.0f)
        dfldfzhj_qm = cwbb.zcfzb.GetValue("长期负债合计", false);
    if (dfldfzhj_qc==0.0f && dfzhj_qc!=0.0f && dfzhj_qc-dldfzhj_qc!=0.0f)
        dfldfzhj_qc = dfzhj_qc-dldfzhj_qc;
    if (dfldfzhj_qm==0.0f && dfzhj_qm!=0.0f && dfzhj_qm-dldfzhj_qm!=0.0f)
        dfldfzhj_qm = dfzhj_qm-dldfzhj_qm;
    if (dfzhj_qc==0.0f && (dldfzhj_qc!=0.0f || dfldfzhj_qc!=0.0f))
        dfzhj_qc = dldfzhj_qc + dfldfzhj_qc;
    if (dfzhj_qm==0.0f && (dldfzhj_qm!=0.0f || dfldfzhj_qm!=0.0f))
        dfzhj_qm = dldfzhj_qm + dfldfzhj_qm;

    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    vecAllLine.push_back("        <div class=\"section\">");
    if (qFuzzyCompare(dfzhj_qc, dfzhj_qm)) // 没有变化的情况
    {
        strLine = "            <h2 class=\"sub-title\">1.2、负债端：";
        if (qFuzzyCompare(dfzhj_qc, 0.0f)) // 期初和期末都为0
            strLine += cwtjms.GetFZIs0();
        else
            strLine += cwtjms.GetFZSame();
        strLine += "</h2>";
    }
    else
    {
        strLine = "            <h2 class=\"sub-title\">1.2、负债端：";
        if (qFuzzyCompare(dfzhj_qm, 0.0f)) // 期末的负债为0
            strLine += cwtjms.GetFZTo0();
        else if (dfzhj_qm < 10000.0f)
            strLine += cwtjms.GetFZDJX(); // 负债端极小
        else if (qFuzzyCompare(dfzhj_qc, 0.0f)/* || qFuzzyCompare(dldfzhj_qc, 0.0f) || qFuzzyCompare(dfldfzhj_qc, 0.0f)*/) // 无法进行比较了，期初为0
            strLine = strLine.left(strLine.length()-1);
        else
        {
            if (dfzhj_qm < dfzhj_qc) // 负债处于下降态势
            {
                if (CWTJ_Base::isDFChange(dfzhj_qm, dfzhj_qc)) // 大幅变化
                    strLine += cwtjms.GetFZDFXJ();
                else if (CWTJ_Base::isXZChange(dfzhj_qm, dfzhj_qc)) // 显著
                    strLine += cwtjms.GetFZXZXJ();
                else // 只是轻微的下降
                    strLine += cwtjms.GetFZQWXJ();
            }
            else // 负债处于上涨态势
            {
                if (CWTJ_Base::isDFChange(dfzhj_qm, dfzhj_qc)) // 大幅变化
                    strLine += cwtjms.GetFZDFSZ();
                else if (CWTJ_Base::isXZChange(dfzhj_qm, dfzhj_qc)) // 显著
                    strLine += cwtjms.GetFZXZSZ();
                else // 只是轻微的
                    strLine += cwtjms.GetFZQWSZ();
            }
        }
        strLine += "</h2>";
    }
    vecAllLine.push_back(strLine);

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    vecAllLine.push_back("            <p><b>1.2.1、负债合计</b>：</p>");
    vecAllLine.push_back("            {grid_zcfzb_zfzbh_html}");
    if (qFuzzyCompare(dfzhj_qc, dfzhj_qm))
    {
        strLine = "            <p>总负债相比于";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName);
        strLine += cwtjms.GetSame();
        strLine += "，";

        if (qFuzzyCompare(dldfzhj_qc, dldfzhj_qm) && qFuzzyCompare(dfldfzhj_qc, dfldfzhj_qm)) // 其中的流动资产、非流动资产也没有任何变化
        {
            strLine += "且其中的流动负债、非流动负债均";
            strLine += cwtjms.GetSame();
            strLine += "。";
        }
        else // 绝对是一个减少，一个增加，然后两个变化的值中和了。
        {
            strLine += "但其中的流动负债，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldfzhj_qc/10000.0f):dldfzhj_qc);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldfzhj_qm/10000.0f):dldfzhj_qm);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qc - dldfzhj_qm)/10000.0f):(dldfzhj_qc - dldfzhj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qm - dldfzhj_qc)/10000.0f):(dldfzhj_qm - dldfzhj_qc));
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            strLine += "；";

            strLine += "非流动负债，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldfzhj_qc/10000.0f):dfldfzhj_qc);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldfzhj_qm/10000.0f):dfldfzhj_qm);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qc - dfldfzhj_qm)/10000.0f):(dfldfzhj_qc - dfldfzhj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qm - dfldfzhj_qc)/10000.0f):(dfldfzhj_qm - dfldfzhj_qc));
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            strLine += "。";
        }
    }
    else
    {
        strLine = "            <p>总负债从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qc/10000.0f):dfzhj_qc);
        strLine += /*cwbb.zcfzb.strDW*/"万元";
        if (dfzhj_qm < dfzhj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至本期末的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qm/10000.0f):dfzhj_qm);
        strLine += /*cwbb.zcfzb.strDW*/"万元";
        strLine += "，";
        if (dfzhj_qm < dfzhj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (dfzhj_qm < dfzhj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfzhj_qc-dfzhj_qm)/10000.0f):(dfzhj_qc-dfzhj_qm));
        else
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfzhj_qm-dfzhj_qc)/10000.0f):(dfzhj_qm-dfzhj_qc));
        strLine += /*cwbb.zcfzb.strDW*/"万元";
        if (!qFuzzyCompare(dfzhj_qc, 0.0f))
        {
            strLine += "（";
            strLine += CWTJ_Base::GetChangeBFB(dfzhj_qm, dfzhj_qc);
            strLine += "）";
        }
        if (!qFuzzyCompare(dldfzhj_qc, dldfzhj_qm) && !qFuzzyCompare(dfldfzhj_qc, dfldfzhj_qm))
            strLine += "，主要由";
        else
            strLine += "，全部由";
        if (dfzhj_qm < dfzhj_qc) // 整体是下降的，看谁降得多
        {
            if (dldfzhj_qc-dldfzhj_qm > dfldfzhj_qc-dfldfzhj_qm)
                strLine += "流动负债" + cwtjms.GetChangeTo();
            else
                strLine += "非流动负债" + cwtjms.GetChangeTo();
        }
        else // 整体是上升的，看谁升得多
        {
            if (dldfzhj_qm-dldfzhj_qc > dfldfzhj_qm-dfldfzhj_qc)
                strLine += "流动负债" + cwtjms.GetChangeTo();
            else
                strLine += "非流动负债" + cwtjms.GetChangeTo();
        }

        if (qFuzzyCompare(dldfzhj_qc, dldfzhj_qm)) // 流动负债未产生变化
        {
            strLine += "（流动负债";
            strLine += cwtjms.GetSame();
            strLine += "，";
        }
        else
        {
            if (dldfzhj_qm < dldfzhj_qc) // 减少了
            {
                strLine += "（流动负债合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qc-dldfzhj_qm)/10000.0f):(dldfzhj_qc-dldfzhj_qm));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "，";
            }
            else
            {
                strLine += "（流动负债合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qm-dldfzhj_qc)/10000.0f):(dldfzhj_qm-dldfzhj_qc));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "，";
            }
        }

        if (qFuzzyCompare(dfldfzhj_qc, dfldfzhj_qm)) // 流动负债未产生变化
        {
            strLine += "非流动负债";
            strLine += cwtjms.GetSame();
            strLine += "）。";
        }
        else
        {
            if (dfldfzhj_qm < dfldfzhj_qc) // 减少了
            {
                strLine += "非流动负债合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qc-dfldfzhj_qm)/10000.0f):(dfldfzhj_qc-dfldfzhj_qm));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "）。";
            }
            else
            {
                strLine += "非流动负债合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qm-dfldfzhj_qc)/10000.0f):(dfldfzhj_qm-dfldfzhj_qc));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "）。";
            }
        }
    }
    strLine += "</p>";
    vecAllLine.push_back(strLine);

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);

    if (dfzhj_qc>0.0f && dfzhj_qm>0.0f && dldfzhj_qc>0.0f && dldfzhj_qm>0.0f && dfldfzhj_qc>0.0f && dfldfzhj_qm>0.0f
            && CWTJ_Base::GetRandomInt(1)==0)
    {
        vector<double> vecNumbers;
        vecNumbers.push_back(bYuan?dfzhj_qm/10000.0f:dfzhj_qm);
        vecNumbers.push_back(bYuan?dldfzhj_qm/10000.0f:dldfzhj_qm);
        vecNumbers.push_back(bYuan?dfldfzhj_qm/10000.0f:dfldfzhj_qm);
        vecNumbers.push_back(bYuan?dfzhj_qc/10000.0f:dfzhj_qc);
        vecNumbers.push_back(bYuan?dldfzhj_qc/10000.0f:dldfzhj_qc);
        vecNumbers.push_back(bYuan?dfldfzhj_qc/10000.0f:dfldfzhj_qc);
        double max_val = *std::max_element(vecNumbers.begin(), vecNumbers.end());
        int n_max_val  = static_cast<int>(std::ceil(max_val / 100.0)) * 100;

        QString strTipColor;
        if (etheme == etheme_dark)
            strTipColor = "#fff";
        else
            strTipColor = "#333";

        vecAllChart.push_back("    bar3d_fz_categories = [\"负债合计\", \"流动负债\", \"非流动负债\"]");
        vecAllChart.push_back("    bar3d_fz_periods = [\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "金额\", \""
                              + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) +"金额\"]");
        vecAllChart.push_back("    bar3d_fz_data = [");
        vecAllChart.push_back("        [0, 0, " + CWTJ_Base::GetStrDouble(bYuan?dfzhj_qm/10000.0f:dfzhj_qm) + "],");
        vecAllChart.push_back("        [0, 1, " + CWTJ_Base::GetStrDouble(bYuan?dfzhj_qc/10000.0f:dfzhj_qc) + "],");
        vecAllChart.push_back("        [1, 0, " + CWTJ_Base::GetStrDouble(bYuan?dldfzhj_qm/10000.0f:dldfzhj_qm) + "],");
        vecAllChart.push_back("        [1, 1, " + CWTJ_Base::GetStrDouble(bYuan?dldfzhj_qc/10000.0f:dldfzhj_qc) + "],");
        vecAllChart.push_back("        [2, 0, " + CWTJ_Base::GetStrDouble(bYuan?dfldfzhj_qm/10000.0f:dfldfzhj_qm) + "],");
        vecAllChart.push_back("        [2, 1, " + CWTJ_Base::GetStrDouble(bYuan?dfldfzhj_qc/10000.0f:dfldfzhj_qc) + "],");
        vecAllChart.push_back("    ]");
        vecAllChart.push_back("    bar3d_zcfzb_zfzbh = (");
        vecAllChart.push_back("        Bar3D(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"500px\"))");
        vecAllChart.push_back("        .add(series_name=\"负债金额\", data=bar3d_fz_data,");
        vecAllChart.push_back("            xaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=bar3d_fz_categories),");
        vecAllChart.push_back("            yaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=bar3d_fz_periods),");
        vecAllChart.push_back("            zaxis3d_opts=opts.Axis3DOpts(type_=\"value\"),");
        vecAllChart.push_back("            grid3d_opts=opts.Grid3DOpts(width=150, height=70, depth=150),");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(opacity=1, border_width=0.0, border_color=\"rgba(255, 255, 255, 1)\"),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, position=\"top\",");
        vecAllChart.push_back("                formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '\\\\n' + period + '\\\\n' + params.data[2] + '万元';}\"\"\" % (str(bar3d_fz_categories), str(bar3d_fz_periods))),");
        vecAllChart.push_back("				   color=\"" + strTipColor + "\", font_size=14,),)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"负债" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和期末对比情况\", subtitle=\"单位：万元\"),");
        strTemp.sprintf("%d", n_max_val);
        vecAllChart.push_back("            visualmap_opts=opts.VisualMapOpts(max_=" + strTemp + ",");
        vecAllChart.push_back("                range_color=[\"#313695\", \"#4575b4\", \"#74add1\", \"#abd9e9\", \"#e0f3f8\", \"#ffffbf\", \"#fee090\", \"#fdae61\", \"#f46d43\", \"#d73027\", \"#a50026\",],),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '万元';}\"\"\" % (str(bar3d_fz_categories), str(bar3d_fz_periods)))),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_zcfzb_zfzbh_html = bar3d_zcfzb_zfzbh.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        vecAllChart.push_back("    data_zcfzb_zfzbh_qc = [(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "流动负债\", "
                              + CWTJ_Base::GetStrDouble(bYuan?(dldfzhj_qc/10000.0f):dldfzhj_qc) + "), (\"" + "" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName)
                              + "非流动负债" + "\", " + CWTJ_Base::GetStrDouble(bYuan?(dfldfzhj_qc/10000.0f):dfldfzhj_qc) + ")]");
        vecAllChart.push_back("    data_zcfzb_zfzbh_qm = [(\"期末流动负债\", "
                              + CWTJ_Base::GetStrDouble(bYuan?(dldfzhj_qm/10000.0f):dldfzhj_qm) + "), (\"" + "期末非流动负债" + "\", "
                              + CWTJ_Base::GetStrDouble(bYuan?(dfldfzhj_qm/10000.0f):dfldfzhj_qm) + ")]");
        vecAllChart.push_back((QString)"    zfzbh_custom_formatter = \"{b}\\n{c}" + "万元" + "\\n({d}%)\"");
        vecAllChart.push_back("    pie_zcfzb_zfzbh_qc = (");
        vecAllChart.push_back("        Pie()");
        vecAllChart.push_back("        .add(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "负债\", data_zcfzb_zfzbh_qc, radius=[\"30%\", \"45%\"], center=[\"30%\", \"60%\"], color=[\"" + strColor1 + "\", \"" + strColor2 + "\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "负债合计："
                              + CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qc/10000.0f):dfzhj_qc) + /*cwbb.zcfzb.strDW*/"万元" + "\", pos_left=\"15%\", pos_top=\"1%\",),");
        vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"2%\"),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
        vecAllChart.push_back("        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
                              " {var colorList = ['" + strColor1 + "', '" + strColor2 + "'];return colorList[params.dataIndex];}\"\"\")),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=zfzbh_custom_formatter, font_size=14),avoid_label_overlap=False)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    pie_zcfzb_zfzbh_qm = (");
        vecAllChart.push_back("        Pie()");
        vecAllChart.push_back("        .add(\"期末负债\", data_zcfzb_zfzbh_qm, radius=[\"30%\", \"45%\"], center=[\"75%\", \"60%\"], color=[\"" + strColor3 + "\", \"" + strColor4 + "\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"期末负债合计："
                              + CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qm/10000.0f):dfzhj_qm) + /*cwbb.zcfzb.strDW*/"万元" + "\", pos_left=\"65%\", pos_top=\"1%\",),");
        vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"52%\"),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
        vecAllChart.push_back("        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
                              " {var colorList = ['" + strColor3 + "', '" + strColor4 + "'];return colorList[params.dataIndex];}\"\"\")),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=zfzbh_custom_formatter, font_size=14),avoid_label_overlap=False)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_zcfzb_zfzbh = (");
        vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"400px\"))");
        vecAllChart.push_back("        .add(pie_zcfzb_zfzbh_qc, grid_opts=opts.GridOpts(pos_left=\"0%\", pos_right=\"50%\", pos_top=\"15%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("        .add(pie_zcfzb_zfzbh_qm, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"0%\", pos_top=\"15%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_zcfzb_zfzbh_html = grid_zcfzb_zfzbh.render_embed()");
        vecAllChart.push_back("");
    }

    return true;
}

// 利润表中的营业利润：营业收入-营业成本-税金及附加-销售费用-管理费用-研发费用-财务费用+投资收益+其他收益+净敞口套期收益+公允价值变动收益+信用减值损失+资产减值损失+资产处置收益
// 注意其中的“信用减值损失”、“资产减值损失”项目，为负值时，相当于损失减少，会增加利润
bool HistoricalFinancialSource::GetLRB_whole(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    CWTJ_MS cwtjms;
    QString strTemp, strLine;
    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 style=\"font-size: 24px; color: white;\">2、利润表分析</h1>");
    else
        vecAllLine.push_back("            <h1 style=\"font-size: 24px;\">2、利润表分析</h1>");
    vecAllLine.push_back("            {lrb_line_html}");
    vecAllLine.push_back("            <div class=\"blue-rounded-box\">\n"
                         "                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");

    QString strTextColor;
    if (etheme == etheme_dark)
        strTextColor = "#cdcdcd";
    else
        strTextColor = "#121212";

    bool bYuan = (cwbb.lrb.strDW=="元");
    if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
    {
        strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元";
        if (cwbb.lrb.dyysr_sq != 0.0f)
        {
            strLine += "；同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq)) + "万元</li>";
        }
        else
            strLine += "</li>";
        vecAllLine.push_back(strLine);

        strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业成本为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元";
        if (cwbb.lrb.dyycb_sq != 0.0f)
        {
            strLine += "；同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq)) + "万元</li>";
        }
        else
            strLine += "</li>";
        vecAllLine.push_back(strLine);

        strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业利润为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元";
        if (cwbb.lrb.dyylr_sq != 0.0f)
        {
            strLine += "；" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq)) + "万元</li>";
        }
        else
            strLine += "</li>";
        vecAllLine.push_back(strLine);

        if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq) && qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq))
            strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额与净利润，和营业利润一致</li>";
        else if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq)) // 利润总额和营业利润一致，净利润
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额与营业利润一致；净利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元</li>";
            }
            else
                strLine += "</li>";
        }
        else if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq)) // 利润总额与营业利润一致，净利润不一致
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元"
                    + "；净利润与营业利润一致";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元</li>";
            }
            else
                strLine += "</li>";
        }
        else
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元"
                    + "；净利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元</li>";
            }
            else
                strLine += "</li>";
        }
        vecAllLine.push_back(strLine);
    }
    else // 同期对比的情况
    {
        if (qFuzzyCompare(cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq)) // 营业收入不变
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元；";
        }
        else
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元，相比于"
                    + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq)) + "万元，";
            if (cwbb.lrb.dyysr_bq > cwbb.lrb.dyysr_sq) // 本期是上涨的
            {
                strLine += cwtjms.GetIncrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)) + "万元";
            }
            else // 本期是下降的
            {
                strLine += cwtjms.GetDecrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq)) + "万元";
            }
            if (cwbb.lrb.dyysr_sq != 0.0f)
            {
                strLine += "，同比" + ((cwbb.lrb.dyysr_bq>cwbb.lrb.dyysr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                        + ((cwbb.lrb.dyysr_bq>cwbb.lrb.dyysr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq, qAbs(cwbb.lrb.dyysr_sq)))
                        + "</li>";

            }
            else
                strLine += "</li>";
        }
        vecAllLine.push_back(strLine);

        if (qFuzzyCompare(cwbb.lrb.dyycb_bq, cwbb.lrb.dyycb_sq)) // 营业成本不变
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">营业成本与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元；";
        }
        else
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">营业成本为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元，相比于"
                    + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq)) + "万元，";
            if (cwbb.lrb.dyycb_bq > cwbb.lrb.dyycb_sq) // 本期是上涨的
            {
                strLine += cwtjms.GetIncrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq)) + "万元";
            }
            else // 本期是下降的
            {
                strLine += cwtjms.GetDecrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq)) + "万元";
            }
            if (cwbb.lrb.dyycb_sq != 0.0f)
            {
                strLine += "，同比" + ((cwbb.lrb.dyycb_bq>cwbb.lrb.dyycb_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                        + ((cwbb.lrb.dyycb_bq>cwbb.lrb.dyycb_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq, qAbs(cwbb.lrb.dyycb_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq, qAbs(cwbb.lrb.dyycb_sq)))
                        + "</li>";

            }
            else
                strLine += "</li>";
        }
        vecAllLine.push_back(strLine);

        if (qFuzzyCompare(cwbb.lrb.dyylr_bq, cwbb.lrb.dyylr_sq)) // 营业利润不变
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">营业利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元；";
        }
        else
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">营业利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元，相比于"
                    + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq)) + "万元，";
            if (cwbb.lrb.dyylr_bq > cwbb.lrb.dyylr_sq) // 本期是上涨的
            {
                strLine += cwtjms.GetIncrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq)) + "万元";
            }
            else // 本期是下降的
            {
                strLine += cwtjms.GetDecrease() + "了"
                        + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq)) + "万元";
            }
            if (cwbb.lrb.dyylr_sq != 0.0f)
            {
                strLine += "，同比" + ((cwbb.lrb.dyylr_bq>cwbb.lrb.dyylr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                        + ((cwbb.lrb.dyylr_bq>cwbb.lrb.dyylr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq, qAbs(cwbb.lrb.dyylr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq, qAbs(cwbb.lrb.dyylr_sq)))
                        + "</li>";

            }
            else
                strLine += "</li>";
        }
        vecAllLine.push_back(strLine);

        if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq) && qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq))
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">利润总额、净利润与营业利润一致";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "，其中净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "也" +
                            cwtjms.GetSame() + "</li>";
            }
            else
            {
                strLine += "，其中净利润相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)))
                            + "</li>";

                }
                else
                    strLine += "</li>";
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq)) // 利润总额与营业利润保持一致，但是净利润不一致
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">利润总额与营业利润保持一致；";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                            cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元</li>";
            }
            else
            {
                strLine += "净利润" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)))
                            + "</li>";

                }
                else
                    strLine += "</li>";
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq)) // 净利润一致，但利润总额不一致
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">利润总额" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元；";
            strLine += "净利润" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "与营业利润保持一致，";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "并且净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "也" +
                            cwtjms.GetSame() + "</li>";
            }
            else
            {
                strLine += "相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)))
                            + "</li>";

                }
                else
                    strLine += "</li>";
            }
        }
        else
        {
            strLine = "                    <li style=\"color: " + strTextColor + "\">利润总额" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元；";
            strLine += "净利润为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元，";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                            cwtjms.GetSame() + "</li>";
            }
            else
            {
                strLine += "相比于"
                        + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元，";
                if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 本期是上涨的
                {
                    strLine += cwtjms.GetIncrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq)) + "万元";
                }
                else // 本期是下降的
                {
                    strLine += cwtjms.GetDecrease() + "了"
                            + (bYuan?CWTJ_Base::GetLocaleDouble((cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq)) + "万元";
                }
                if (cwbb.lrb.djlr_sq != 0.0f)
                {
                    strLine += "，同比" + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?cwtjms.GetIncrease():cwtjms.GetDecrease())
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)))
                            + "</li>";

                }
                else
                    strLine += "</li>";
            }
        }
        vecAllLine.push_back(strLine);
    }
    vecAllLine.push_back("                </ul>\n"
                         "            </div>");

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    QString strLabels, strIniValues, strFinalValues;
    int nSQBig = 0;
    int nBQBig = 0;
    if (cwbb.lrb.dyysr_sq > cwbb.lrb.dyysr_bq)
        ++nSQBig;
    else if (cwbb.lrb.dyysr_sq < cwbb.lrb.dyysr_bq)
        ++nBQBig;
    if (cwbb.lrb.dyycb_sq > cwbb.lrb.dyycb_bq)
        ++nSQBig;
    else if (cwbb.lrb.dyycb_sq < cwbb.lrb.dyycb_bq)
        ++nBQBig;
    if (cwbb.lrb.dyylr_sq > cwbb.lrb.dyylr_bq)
        ++nSQBig;
    else if (cwbb.lrb.dyylr_sq < cwbb.lrb.dyylr_bq)
        ++nBQBig;
    if (cwbb.lrb.dlrze_sq > cwbb.lrb.dlrze_bq)
        ++nSQBig;
    else if (cwbb.lrb.dlrze_sq < cwbb.lrb.dlrze_bq)
        ++nBQBig;
    if (cwbb.lrb.djlr_sq > cwbb.lrb.djlr_bq)
        ++nSQBig;
    else if (cwbb.lrb.djlr_sq < cwbb.lrb.djlr_bq)
        ++nBQBig;
    bool bSQBig = true;
    if (nSQBig >= nBQBig)
        bSQBig = true;
    else
        bSQBig = false;
    strLabels      = "    lrb_labels = [\"营业收入\", \"营业成本\", \"营业利润\", \"利润总额\", \"净利润\"]";
    if (cwbb.lrb.strDW == "元")
    {
        strIniValues   = "    lrb_initial_values = [\"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq/10000.0f) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_sq/10000.0f) + "\", \""
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_sq/10000.0f) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_sq/10000.0f) + "\", \""
                + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "\"]";
        strFinalValues = "    lrb_final_values = [\"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq/10000.0f) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_bq/10000.0f) + "\", \""
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_bq/10000.0f) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_bq/10000.0f) + "\", \""
                + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq/10000.0f) + "\"]";
    }
    else
    {
        strIniValues   = "    lrb_initial_values = [\"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_sq) + "\", \""
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_sq) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_sq) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "\"]";
        strFinalValues = "    lrb_final_values = [\"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_bq) + "\", \""
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_bq) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_bq) + "\", \"" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq) + "\"]";
    }
    vecAllChart.push_back(strLabels);
    vecAllChart.push_back(strIniValues);
    vecAllChart.push_back(strFinalValues);
    vecAllChart.push_back("    lrb_line = (");
    vecAllChart.push_back("        Line(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\"))");
    vecAllChart.push_back("        .add_xaxis(lrb_labels)");
    if (bSQBig)
        strTemp = "right";
    else
        strTemp = "left";
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\", lrb_initial_values, color=\""
                          + CWTJ_Base::hexToRgba(strColor1) + "\", label_opts=opts.LabelOpts(position='"
                          + strTemp + "', distance=10, rotate=30, font_size=15, font_weight=\"bold\", formatter=\"{@[1]}万元\"),");
    vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=5))");
    if (bSQBig)
        strTemp = "left";
    else
        strTemp = "right";
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\", lrb_final_values, color=\""
                          + CWTJ_Base::hexToRgba(strColor2) + "\", label_opts=opts.LabelOpts(position='"
                          + strTemp + "', distance=10, rotate=30, font_size=15, font_weight=\"bold\", formatter=\"{@[1]}万元\"),");
    vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=5))");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"利润表重点项目对比\"), tooltip_opts=opts.TooltipOpts(trigger=\"axis\",");
    vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params){return params[0].name+'<br/>'"
                          "+params[0].seriesName+': '+params[0].value+'万元<br/>'+params[1].seriesName+': '+params[1].value+'万元';}\"\"\")),");
    vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\", axislabel_opts=opts.LabelOpts(interval=0)), "
                          "legend_opts=opts.LegendOpts(pos_top=\"8%\"), toolbox_opts=opts.ToolboxOpts(is_show=False))");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    lrb_line_html = lrb_line.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool HistoricalFinancialSource::GetZCFZB_zzcbh(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    double dzchj_qm    = cwbb.zcfzb.GetValue("资产总计", false);
    double dzchj_qc    = cwbb.zcfzb.GetValue("资产总计", true);
    double dldzchj_qc  = cwbb.zcfzb.GetValue("流动资产合计", true);
    double dldzchj_qm  = cwbb.zcfzb.GetValue("流动资产合计", false);
    double dfldzchj_qc = cwbb.zcfzb.GetValue("非流动资产合计", true);
    double dfldzchj_qm = cwbb.zcfzb.GetValue("非流动资产合计", false);
    if (dzchj_qm-dldzchj_qm!=dfldzchj_qm && dfldzchj_qm==0.0f)
        dfldzchj_qm = dzchj_qm - dldzchj_qm;
    if (dzchj_qc-dldzchj_qc!=dfldzchj_qc && dfldzchj_qc==0.0f)
        dfldzchj_qc = dzchj_qc - dldzchj_qc;

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 style=\"font-size: 24px; color: white;\">1、资产负债表分析</h1>");
    else
        vecAllLine.push_back("            <h1 style=\"font-size: 24px;\">1、资产负债表分析</h1>");
    if (qFuzzyCompare(dzchj_qc, dzchj_qm)) // 没有变化的情况，且期初和期末都不为0
    {
        strLine = "            <h2 class=\"sub-title\">1.1、资产端：";
        strLine += cwtjms.GetZCSame();
        strLine += "</h2>";
    }
    else
    {
        strLine = "            <h2 class=\"sub-title\">1.1、资产端：";
        if (qFuzzyCompare(dzchj_qm, 0.0f))
            strLine += cwtjms.GetZCTo0();
        else if (dzchj_qm < 10000.0f)
            strLine += cwtjms.GetZCDKJ();
        else if (qFuzzyCompare(dzchj_qc, 0.0f)) // 无法进行比较了
            strLine += cwtjms.GetZCFrom0(cwbb);
        else
        {
            if (dzchj_qm < dzchj_qc) // 资产处于下降态势
            {
                if (CWTJ_Base::isDFChange(dzchj_qm, dzchj_qc)) // 大幅变化
                    strLine += cwtjms.GetZCDFXJ();
                else if (CWTJ_Base::isXZChange(dzchj_qm, dzchj_qc)) // 显著
                    strLine += cwtjms.GetZCXZXJ();
                else // 只是轻微的下降
                    strLine += cwtjms.GetZCQWXJ();
            }
            else // 资产处于上涨态势
            {
                if (CWTJ_Base::isDFChange(dzchj_qm, dzchj_qc)) // 大幅变化
                    strLine += cwtjms.GetZCDFSZ();
                else if (CWTJ_Base::isXZChange(dzchj_qm, dzchj_qc)) // 显著
                    strLine += cwtjms.GetZCXZSZ();
                else // 只是轻微的
                    strLine += cwtjms.GetZCQWSZ();
            }
        }
        strLine += "</h2>";
    }
    vecAllLine.push_back(strLine);

    vecAllLine.push_back("            <p><b>1.1.1、总资产变化</b>：</p>");
    vecAllLine.push_back("            {bar_zcfzb_zzcbh_html}");
    if (qFuzzyCompare(dzchj_qc, dzchj_qm)) // 总资产未产生变化
    {
        strLine = "            <p>总资产相比于";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName); // 注意这里对上期名称的特殊处理
        strLine += cwtjms.GetSame();
        strLine += "，";

        if (qFuzzyCompare(dldzchj_qc, dldzchj_qm) && qFuzzyCompare(dfldzchj_qc, dfldzchj_qm)) // 其中的流动资产、非流动资产也没有任何变化
        {
            strLine += "且其中的流动资产、非流动资产均";
            strLine += cwtjms.GetSame();
            strLine += "。";
        }
        else // 绝对是一个减少，一个增加，然后两个变化的值中和了。
        {
            strLine += "但其中的流动资产，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dldzchj_qc/10000.0f:dldzchj_qc);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dldzchj_qm < dldzchj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dldzchj_qm/10000.0f:dldzchj_qm);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dldzchj_qm < dldzchj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dldzchj_qm < dldzchj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qc - dldzchj_qm)/10000.0f:(dldzchj_qc - dldzchj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qm - dldzchj_qc)/10000.0f:(dldzchj_qm - dldzchj_qc));
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            strLine += "；";

            strLine += "非流动资产，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm);
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qc - dfldzchj_qm)/10000.0f:(dfldzchj_qc - dfldzchj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qm - dfldzchj_qc)/10000.0f:(dfldzchj_qm - dfldzchj_qc));
            strLine += /*cwbb.zcfzb.strDW*/"万元";
            strLine += "。";
        }
    }
    else
    {
        strLine = "            <p>总资产从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?dzchj_qc/10000.0f:dzchj_qc);
        strLine += /*cwbb.zcfzb.strDW*/"万元";
        if (dzchj_qm < dzchj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至期末的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?dzchj_qm/10000.0f:dzchj_qm);
        strLine += /*cwbb.zcfzb.strDW*/"万元";
        strLine += "，";
        if (dzchj_qm < dzchj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (dzchj_qm < dzchj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dzchj_qc-dzchj_qm)/10000.0f:(dzchj_qc-dzchj_qm));
        else
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dzchj_qm-dzchj_qc)/10000.0f:(dzchj_qm-dzchj_qc));
        strLine += /*cwbb.zcfzb.strDW*/"万元";
        if (!qFuzzyCompare(dzchj_qc, 0.0f))
        {
            strLine += "（";
            strLine += CWTJ_Base::GetChangeBFB(dzchj_qm, dzchj_qc);
            strLine += "）";
        }
        if (!qFuzzyCompare(dldzchj_qc, dldzchj_qm) && !qFuzzyCompare(dfldzchj_qc, dfldzchj_qm))
            strLine += "，主要由";
        else
            strLine += "，全部由";
        if (dzchj_qm < dzchj_qc) // 整体是下降的，看谁降得多，最起码有一个是下降的，另一个可能是下降或者上升
        {
            if (dldzchj_qc-dldzchj_qm > dfldzchj_qc-dfldzchj_qm)
                strLine += "流动资产" + cwtjms.GetChangeTo();
            else
                strLine += "非流动资产" + cwtjms.GetChangeTo();
        }
        else // 整体是上升的，看谁升得多
        {
            if (dldzchj_qm-dldzchj_qc > dfldzchj_qm-dfldzchj_qc)
                strLine += "流动资产" + cwtjms.GetChangeTo();
            else
                strLine += "非流动资产" + cwtjms.GetChangeTo();
        }

        if (qFuzzyCompare(dldzchj_qc, dldzchj_qm)) // 流动资产未产生变化
        {
            strLine += "（流动资产";
            strLine += cwtjms.GetSame();
            strLine += "，";
        }
        else
        {
            if (dldzchj_qm < dldzchj_qc) // 减少了
            {
                strLine += "（流动资产合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qc-dldzchj_qm)/10000.0f:(dldzchj_qc-dldzchj_qm));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "，";
            }
            else
            {
                strLine += "（流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qm-dldzchj_qc)/10000.0f:(dldzchj_qm-dldzchj_qc));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "，";
            }
        }

        if (qFuzzyCompare(dfldzchj_qc, dfldzchj_qm)) // 流动资产未产生变化
        {
            strLine += "非流动资产";
            strLine += cwtjms.GetSame();
            strLine += "）。";
        }
        else
        {
            if (dfldzchj_qm < dfldzchj_qc) // 减少了
            {
                strLine += "非流动资产合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qc-dfldzchj_qm)/10000.0f:(dfldzchj_qc-dfldzchj_qm));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "）。";
            }
            else
            {
                strLine += "非流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qm-dfldzchj_qc)/10000.0f:(dfldzchj_qm-dfldzchj_qc));
                strLine += /*cwbb.zcfzb.strDW*/"万元";
                strLine += "）。";
            }
        }
    }
    strLine += "</p>";
    vecAllLine.push_back(strLine);

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);

    if (dzchj_qc>0.0f && dzchj_qm>0.0f && dldzchj_qc>0.0f && dldzchj_qm>0.0f && dfldzchj_qc>0.0f && dfldzchj_qm>0.0f
            && CWTJ_Base::GetRandomInt(2)!=0)
    {
        vector<double> vecNumbers;
        vecNumbers.push_back(bYuan?dzchj_qm/10000.0f:dzchj_qm);
        vecNumbers.push_back(bYuan?dldzchj_qm/10000.0f:dldzchj_qm);
        vecNumbers.push_back(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm);
        vecNumbers.push_back(bYuan?dzchj_qc/10000.0f:dzchj_qc);
        vecNumbers.push_back(bYuan?dldzchj_qc/10000.0f:dldzchj_qc);
        vecNumbers.push_back(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc);
        double max_val = *std::max_element(vecNumbers.begin(), vecNumbers.end());
        int n_max_val  = static_cast<int>(std::ceil(max_val / 100.0)) * 100;

        QString strTipColor;
        if (etheme == etheme_dark)
            strTipColor = "#fff";
        else
            strTipColor = "#333";

        vecAllChart.push_back("    bar3d_categories = [\"资产合计\", \"流动资产\", \"非流动资产\"]");
        vecAllChart.push_back("    bar3d_periods = [\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "金额\", \""
                              + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) +"金额\"]");
        vecAllChart.push_back("    bar3d_data = [");
        vecAllChart.push_back("        [0, 0, " + CWTJ_Base::GetStrDouble(bYuan?dzchj_qm/10000.0f:dzchj_qm) + "],");
        vecAllChart.push_back("        [0, 1, " + CWTJ_Base::GetStrDouble(bYuan?dzchj_qc/10000.0f:dzchj_qc) + "],");
        vecAllChart.push_back("        [1, 0, " + CWTJ_Base::GetStrDouble(bYuan?dldzchj_qm/10000.0f:dldzchj_qm) + "],");
        vecAllChart.push_back("        [1, 1, " + CWTJ_Base::GetStrDouble(bYuan?dldzchj_qc/10000.0f:dldzchj_qc) + "],");
        vecAllChart.push_back("        [2, 0, " + CWTJ_Base::GetStrDouble(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm) + "],");
        vecAllChart.push_back("        [2, 1, " + CWTJ_Base::GetStrDouble(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc) + "],");
        vecAllChart.push_back("    ]");
        vecAllChart.push_back("    bar3d_zcfzb_zzcbh = (");
        vecAllChart.push_back("        Bar3D(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\", height=\"500px\"))");
        vecAllChart.push_back("        .add(series_name=\"资产金额\", data=bar3d_data,");
        vecAllChart.push_back("            xaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=bar3d_categories),");
        vecAllChart.push_back("            yaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=bar3d_periods),");
        vecAllChart.push_back("            zaxis3d_opts=opts.Axis3DOpts(type_=\"value\"),");
        vecAllChart.push_back("            grid3d_opts=opts.Grid3DOpts(width=150, height=70, depth=150),");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(opacity=1, border_width=0.0, border_color=\"rgba(255, 255, 255, 1)\"),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, position=\"top\",");
        vecAllChart.push_back("                formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '\\\\n' + period + '\\\\n' + params.data[2] + '万元';}\"\"\" % (str(bar3d_categories), str(bar3d_periods))),");
        vecAllChart.push_back("				   color=\"" + strTipColor + "\", font_size=14,),)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"资产" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和期末对比情况\", subtitle=\"单位：万元\"),");
        strTemp.sprintf("%d", n_max_val);
        vecAllChart.push_back("            visualmap_opts=opts.VisualMapOpts(max_=" + strTemp + ",");
        vecAllChart.push_back("                range_color=[\"#313695\", \"#4575b4\", \"#74add1\", \"#abd9e9\", \"#e0f3f8\", \"#ffffbf\", \"#fee090\", \"#fdae61\", \"#f46d43\", \"#d73027\", \"#a50026\",],),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '万元';}\"\"\" % (str(bar3d_categories), str(bar3d_periods)))),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    bar_zcfzb_zzcbh_html = bar3d_zcfzb_zzcbh.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        vecAllChart.push_back("    bar_zcfzb_zzcbh = (");
        strLine = "        Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1000px\"))";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("        .add_xaxis([\"资产合计\", \"流动资产合计\", \"非流动资产合计\"])");
        strLine = "        .add_yaxis(\"\", [";
        strLine += CWTJ_Base::GetStrDouble(bYuan?dzchj_qc/10000.0f:dzchj_qc);
        strLine += ", ";
        strLine += CWTJ_Base::GetStrDouble(bYuan?dldzchj_qc/10000.0f:dldzchj_qc);
        strLine += ", ";
        strLine += CWTJ_Base::GetStrDouble(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc);
        strLine += "], ";
        vecAllChart.push_back(strLine);
        strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
        strLine += strColor1;
        strLine += "', '";
        strLine += strColor3;
        strLine += "', '";
        strLine += strColor3;
        strLine += "']}[params.dataIndex]; }}\"), border_width=0),";
        vecAllChart.push_back(strLine);
        strLine = "            label_opts=opts.LabelOpts(position='left', distance=2, font_size=13, font_weight=\"bold\", formatter=JsCode(\"\"\"function(params) {return '";
        strLine += cwbb.zcfzb.strQCName;
        strLine += "\\\\n' + params.value.toLocaleString();}\"\"\")), bar_width=35)";
        vecAllChart.push_back(strLine);
        strLine = "        .add_yaxis(\"\", [";
        strLine += CWTJ_Base::GetStrDouble(bYuan?dzchj_qm/10000.0f:dzchj_qm);
        strLine += ", ";
        strLine += CWTJ_Base::GetStrDouble(bYuan?dldzchj_qm/10000.0f:dldzchj_qm);
        strLine += ", ";
        strLine += CWTJ_Base::GetStrDouble(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm);
        strLine += "], ";
        vecAllChart.push_back(strLine);
        strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
        strLine += strColor2;
        strLine += "', '";
        strLine += strColor4;
        strLine += "', '";
        strLine += strColor4;
        strLine += "']}[params.dataIndex]; }}\"), border_width=0),";
        vecAllChart.push_back(strLine);
        strLine = "            label_opts=opts.LabelOpts(position='right', distance=2, font_size=13, font_weight=\"bold\", formatter=JsCode(\"\"\"function(params) {return '";
        strLine += cwbb.zcfzb.strQMName;
        strLine += "\\\\n' + params.value.toLocaleString();}\"\"\")), bar_width=35)";
        vecAllChart.push_back(strLine);
        strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"资产" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和期末对比情况\", subtitle=\"单位：";
        strLine += /*cwbb.zcfzb.strDW + */ "万元\"), legend_opts=opts.LegendOpts(is_show=False))";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    bar_zcfzb_zzcbh_html = bar_zcfzb_zzcbh.render_embed()");
        vecAllChart.push_back("");
    }

    return true;
}


