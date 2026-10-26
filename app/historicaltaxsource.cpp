// Adapted from the archived cwtjdcsw.cpp; business rules and report branches are preserved.
#include "historicaltaxsource.h"
#include "historicalreportblocks.h"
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
#include "swtjzb.h"
using LegacyAnalysisHelpers::CutDoubleStringTailZero;

// Plain result fields enter an HTML text node inside the archived f-string
// template. Escape both boundaries, without touching source-owned rich markup.
static QString TaxTemplateText(const QString& value)
{
    QString escaped = value.toHtmlEscaped();
    escaped.replace("\\", "\\\\");
    escaped.replace("{", "{{");
    escaped.replace("}", "}}");
    return escaped;
}

// Archived func.cpp formatting, without its unrelated application dependencies.
static QString GetCutZeroDouble(double value)
{
    QString text;
    text.sprintf("%.2f", value);
    CutDoubleStringTailZero(text);
    return text == "-0" ? QStringLiteral("0") : text;
}
// Ordinary-account reports use the archived shuffled section order.

vector<ENUM_SWFX_Part> HistoricalTaxSource::s_vecPart;
SWFX_RESULT HistoricalTaxSource::s_swfxresult;

static void shuffleTaxSections(vector<ENUM_SWFX_Part>& vec)
{
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(vec.begin(), vec.end(), std::default_random_engine(seed));
}

bool HistoricalTaxSource::GenerateReport(CWBB &cwbb, SWFX_RESULT& swfxresult, bool bHideGSGjz, QString &strPyPath, QString &strHtmlPath, QString &strError,
                                ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx/*=eqylx_xgm*/, ENUM_CWBB_QYSX eqysx/*=eqysx_xwqy*/, ENUM_CWBB_DQ edq/*=edq_sq*/)
{
    s_swfxresult = swfxresult;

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
    vector<QString> vecLastContent, vecAllChart, vecAllScript;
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
    strLine = "    <title>" + strDate + "税务风险评估报告</title>";
    vecAllLine.push_back(CWTJ_Base::GetHoleSWHtml(etheme));
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</head>");
    vecAllLine.push_back("");

    CWTJ_MS cwtjms;
    vecAllLine.push_back("<body>");
    vecAllLine.push_back("    <div class=\"container\">");

#if 1
    vecAllLine.push_back("        <div class=\"header\">");
    vecAllLine.push_back("            <div class=\"logo\">" + TaxTemplateText(strGS) + "</div>");
    vecAllLine.push_back("            <div class=\"report-title\">" + strBGQ + "税务风险评估报告" + "</div>");
    vecAllLine.push_back("            <p class=\"sub-title\">—— " + cwtjms.GetSWSlogon() + " ——</p>");
    vecAllLine.push_back("        </div>");
#endif
    vecAllLine.push_back("");

    if (s_vecPart.empty())
    {
        s_vecPart.push_back(eswfx_part_sflzb);
        s_vecPart.push_back(eswfx_part_wl);
        s_vecPart.push_back(eswfx_part_srcbfy);
        s_vecPart.push_back(eswfx_part_syzqy);
        s_vecPart.push_back(eswfx_part_zc);
        s_vecPart.push_back(eswfx_part_yjsf);
    }
    if (true)
        shuffleTaxSections(s_vecPart);

#if 1
    for (ENUM_SWFX_Part epart : s_vecPart)
    {
        switch (epart)
        {
        case eswfx_part_sflzb:
            // 税负率指标相关的分析
            if (!GetSFLZB_FX(cwbb, vecAllChart, vecAllLine, strError, ehy, etheme, eqylx, eqysx, edq))
                return false;
            break;
        case eswfx_part_wl:
            // 往来款项指标相关的分析
            if (!GetWL_FX(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq))
                return false;
            break;
        case eswfx_part_srcbfy:
            // 收入成本费用相关的分析
            if (!GetSRCBFY_FX(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq))
                return false;
            break;
        case eswfx_part_syzqy:
            // 所有者权益部分的分析
            if (!GetSYZ_FX(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq))
                return false;
            break;
        case eswfx_part_zc:
            // 资产分析部分的分析
            if (!GetZC_FX(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq))
                return false;
            break;
        case eswfx_part_yjsf:
            // 应交税费的分析
            if (!GetYJSF_FX(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq))
                return false;
            break;
        default:
            break;
        }
    }
#endif

#if 1
    // 利润表相关参数的分析
    if (!GetLRCS_FX(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;
#endif

    // 总结
    if (HistoricalReportBlocks::Enabled()) {
        vecAllLine.push_back("<!--report-block:tax-score:begin-->");
        vecAllScript.push_back("<!--report-block:tax-score-script:begin-->");
    }
    GetEnding(cwbb, vecAllChart, vecAllLine, vecAllScript, strError, ehy, etheme, eqylx, eqysx, edq);
    if (HistoricalReportBlocks::Enabled()) {
        vecAllLine.push_back("<!--report-block:tax-score:end-->");
        vecAllScript.push_back("<!--report-block:tax-score-script:end-->");
    }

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
#if 1
        vecLastContent.push_back("        <div class=\"mt-12 text-center\">");
        vecLastContent.push_back("            <div class=\"w-full h-1 bg-gradient-to-r from-success via-primary to-danger rounded-full\"></div>");
        vecLastContent.push_back("            <p class=\"text-gray-400 text-sm mt-4\">税务风险评估报告 &copy; " + strBGQ.left(4)
                                 + " | 本测评结果基于企业提供的财务数据及既定AI模型生成，仅供税务风险管理参考，不构成税务鉴证意见</p>");
        vecLastContent.push_back("        </div>");
#endif
        vecLastContent.push_back("    </div>");
    }
    else
    {
        vecLastContent.push_back("    </div>");
#if 1
        vecLastContent.push_back("    <div class=\"mt-12 text-center\">");
        vecLastContent.push_back("        <div class=\"w-full h-1 bg-gradient-to-r from-success via-primary to-danger rounded-full\"></div>");
        vecLastContent.push_back("        <p class=\"text-gray-400 text-sm mt-4\">税务风险评估报告 &copy; " + strBGQ.left(4)
                                 + " | 本测评结果基于企业提供的财务数据及既定AI模型生成，仅供税务风险管理参考，不构成税务鉴证意见</p>");
        vecLastContent.push_back("    </div>");
#endif
    }

    for (QString str : vecAllScript)
    {
        vecLastContent.push_back(str);
    }

    vecLastContent.push_back("</body>");
    vecLastContent.push_back("</html>");
    // Return the archived notation and complete template to the native compiler.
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

bool HistoricalTaxSource::GetSFLZB_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError,
                         ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    double dmll    = 0.0f;
    double dzzssfl = 0.0f;
    double dsdssfl = 0.0f;
    double dfyl    = 0.0f;

    bool bHaveZZSSFL = false;
    if (cwbb.lrb.bHaveCSWHJSS && eqylx==eqylx_ybnsr)
        bHaveZZSSFL = true;

    if ((cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq==0.0f) || (!cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_bq==0.0f)) // 营业收入为0，无法分析
    {
        vecAllLine.push_back("        <div class=\"section\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
        else
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
        vecAllLine.push_back("                <i class=\"fa fa-line-chart text-primary mr-3\"></i>税负率相关指标分析");
        vecAllLine.push_back("            </h1>");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "的营业收入为0，暂无法进行税务风险关键指标分析</p>");
        else
            vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "的营业收入为0，暂无法进行税务风险关键指标分析</p>");
        vecAllLine.push_back("        </div>");
        vecAllLine.push_back("");

        return true;
    }
    else
    {
        if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
        {
            dmll = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq) / cwbb.lrb.dyysr_sq;

            if (bHaveZZSSFL)
            {
                double dsl = 0.0;
                switch (edq)
                {
                case edq_sq:
                    dsl = 0.07;
                    break;
                case edq_xcz:
                    dsl = 0.05;
                    break;
                case edq_qt:
                    dsl = 0.01;
                    break;
                default:
                    break;
                }
                if (eqysx == eqysx_xwqy)
                    dsl *= 0.5;

                dzzssfl = (cwbb.lrb.dcswhjss_sq/dsl) / cwbb.lrb.dyysr_sq;
            }

            dsdssfl = cwbb.lrb.dsdsfy_sq / cwbb.lrb.dyysr_sq;

            dfyl = (cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq) / cwbb.lrb.dyysr_sq;
        }
        else
        {
            dmll = (cwbb.lrb.dyysr_bq-cwbb.lrb.dyycb_bq) / cwbb.lrb.dyysr_bq;

            if (bHaveZZSSFL)
            {
                double dsl = 0.0;
                switch (edq)
                {
                case edq_sq:
                    dsl = 0.07;
                    break;
                case edq_xcz:
                    dsl = 0.05;
                    break;
                case edq_qt:
                    dsl = 0.01;
                    break;
                default:
                    break;
                }
                if (eqysx == eqysx_xwqy)
                    dsl *= 0.5;

                dzzssfl = (cwbb.lrb.dcswhjss_bq/dsl) / cwbb.lrb.dyysr_bq;
            }

            dsdssfl = cwbb.lrb.dsdsfy_bq / cwbb.lrb.dyysr_bq;

            dfyl = (cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq) / cwbb.lrb.dyysr_bq;
        }
    }

    QString strTemp;
    SWTJ_ZB swtjzb;
    double dmin = 0.0f;
    double dave = 0.0f;
    double dmax = 0.0f;
    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-line-chart text-primary mr-3\"></i>税负率相关指标分析");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">关键财务比率与绩效指标分析</p>");

    if (bHaveZZSSFL)
        vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-6 mb-10\">"); // 指标卡片区域
    else
        vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6 mb-10\">"); // 指标卡片区域

    vector<int> vecColorIndex;
    for (int i=1; i<=10; ++i)
    {
        vecColorIndex.push_back(i);
    }
    QStringList lstColor;
    if (etheme == etheme_dark)
        lstColor = QStringList({"#83a8fe", "#2EA3BF", "#95b20b", "#EF4444", "#ffa2ff", "#ea50f0", "#006fda", "#F59E0B", "#0bc325", "#8874ff"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2"});
    QStringList lstFa = {"credit-card", "credit-card-alt", "cny", "dollar", "cc-jcb", "money", "paypal", "cc-discover", "cc-mastercard", "google-wallet"};

    int nMLLIndex   = 0;
    int nZZSIndex   = 0;
    int nSDSIndex   = 0;
    int nFYLIndex   = 0;
    int nRandom     = 0;

    // 毛利率卡片
    nRandom   = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    nMLLIndex = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    strTemp.sprintf("%d", nMLLIndex);
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                             " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                             " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
    else
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\">");
    vecAllLine.push_back("                    <div class=\"flex justify-between items-start mb-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">毛利率</h3>\n"
                         "                            <p class=\"text-3xl font-bold text-tt" + strTemp + " mt-1\">"
                         + CWTJ_Base::GetStrDouble(dmll*100.0f) + "<span class=\"text-xl\">%</span></p>\n"
                         "                        </div>\n"
                         "                        <div class=\"w-12 h-12 rounded-full bg-tt" + strTemp + "/10 flex items-center justify-center\">\n"
                         "                            <i class=\"fa fa-" + lstFa.at(nMLLIndex-1) + " text-tt" + strTemp + " text-xl\"></i>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mt-4\">\n"
                         "                        <div class=\"w-full bg-gray-" + (QString)((etheme==etheme_dark)?"400":"200") + " rounded-full h-2.5\">\n"
                         "                            <div class=\"bg-tt" + strTemp + " h-2.5 rounded-full\" style=\"width: "
                         + CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 1, ehy)) + "%\"></div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex justify-between text-xs text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " mt-1\">\n"
                         "                            <span>0%</span>\n"
                         "                            <span>行业范围: " + swtjzb.GetMLL_HLFW(ehy) + "</span>\n"
                         "                            <span>100%</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>");
    vecAllLine.push_back("");
    if (bHaveZZSSFL)
    {
        nRandom   = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nZZSIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nZZSIndex);
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                                 " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
        else
            vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\">");
        vecAllLine.push_back("                    <div class=\"flex justify-between items-start mb-4\">\n"
                             "                        <div>\n"
                             "                            <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">增值税税负率</h3>\n"
                             "                            <p class=\"text-3xl font-bold text-tt" + strTemp + " mt-1\">"
                             + CWTJ_Base::GetStrDouble(dzzssfl*100.0f) + "<span class=\"text-xl\">%</span></p>\n"
                             "                        </div>\n"
                             "                        <div class=\"w-12 h-12 rounded-full bg-tt" + strTemp + "/10 flex items-center justify-center\">\n"
                             "                            <i class=\"fa fa-" + lstFa.at(nZZSIndex-1) + " text-tt" + strTemp + " text-xl\"></i>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                    <div class=\"mt-4\">\n"
                             "                        <div class=\"w-full bg-gray-" + (QString)((etheme==etheme_dark)?"400":"200") + " rounded-full h-2.5\">\n"
                             "                            <div class=\"bg-tt" + strTemp + " h-2.5 rounded-full\" style=\"width: "
                             + CWTJ_Base::GetStrDouble(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 1, ehy)) + "%\"></div>\n"
                             "                        </div>\n"
                             "                        <div class=\"flex justify-between text-xs text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " mt-1\">\n"
                             "                            <span>0%</span>\n"
                             "                            <span>行业范围: " + swtjzb.GetZZSSFL_HLFW(ehy) + "</span>\n"
                             "                            <span>100%</span>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                </div>");
        vecAllLine.push_back("");
    }
    nRandom   = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    nSDSIndex = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    strTemp.sprintf("%d", nSDSIndex);
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                             " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                             " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
    else
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\">");
    vecAllLine.push_back("                    <div class=\"flex justify-between items-start mb-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">所得税税负率</h3>\n"
                         "                            <p class=\"text-3xl font-bold text-tt" + strTemp + " mt-1\">"
                         + CWTJ_Base::GetStrDouble(dsdssfl*100.0f) + "<span class=\"text-xl\">%</span></p>\n"
                         "                        </div>\n"
                         "                        <div class=\"w-12 h-12 rounded-full bg-tt" + strTemp + "/10 flex items-center justify-center\">\n"
                         "                            <i class=\"fa fa-" + lstFa.at(nSDSIndex-1) + " text-tt" + strTemp + " text-xl\"></i>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mt-4\">\n"
                         "                        <div class=\"w-full bg-gray-" + (QString)((etheme==etheme_dark)?"400":"200") + " rounded-full h-2.5\">\n"
                         "                            <div class=\"bg-tt" + strTemp + " h-2.5 rounded-full\" style=\"width: "
                         + CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 1, ehy)) + "%\"></div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex justify-between text-xs text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " mt-1\">\n"
                         "                            <span>0%</span>\n"
                         "                            <span>行业范围: " + swtjzb.GetSDSSFL_HLFW(ehy) + "</span>\n"
                         "                            <span>100%</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>");
    vecAllLine.push_back("");
    nRandom   = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    nFYLIndex = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    strTemp.sprintf("%d", nFYLIndex);
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                             " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\""
                             " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
    else
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-l-4 border-tt" + strTemp + "\">");
    vecAllLine.push_back("                    <div class=\"flex justify-between items-start mb-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">费用率</h3>\n"
                         "                            <p class=\"text-3xl font-bold text-tt" + strTemp + " mt-1\">"
                         + CWTJ_Base::GetStrDouble(dfyl*100.0f) + "<span class=\"text-xl\">%</span></p>\n"
                         "                        </div>\n"
                         "                        <div class=\"w-12 h-12 rounded-full bg-tt" + strTemp + "/10 flex items-center justify-center\">\n"
                         "                            <i class=\"fa fa-" + lstFa.at(nFYLIndex-1) + " text-tt" + strTemp + " text-xl\"></i>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mt-4\">\n"
                         "                        <div class=\"w-full bg-gray-" + (QString)((etheme==etheme_dark)?"400":"200") + " rounded-full h-2.5\">\n"
                         "                            <div class=\"bg-tt" + strTemp + " h-2.5 rounded-full\" style=\"width: "
                         + CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 1, ehy)) + "%\"></div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex justify-between text-xs text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " mt-1\">\n"
                         "                            <span>0%</span>\n"
                         "                            <span>行业范围: " + swtjzb.GetFYL_HLFW(ehy) + "</span>\n"
                         "                            <span>100%</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>");
    vecAllLine.push_back("            </div>");

    vecAllLine.push_back("            {grid_sflzbfx_html}");

    ENUM_SW_FXDJ eLastfxdj = efx_nofx;
    ENUM_SW_FXDJ efxdj     = efx_nofx;
    QString strBQ;
    if (cwbb.lrb.bSQIsBNLJ)
        strBQ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
    else
        strBQ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName);
    QString strZZSCalc;
    switch (edq)
    {
    case edq_sq:
        if (eqysx == eqysx_xwqy)
            strZZSCalc = "计算方法：应交增值税÷营业收入，应交增值税=" + strBQ + "城市维护建设税÷7%÷0.5";
        else
            strZZSCalc = "计算方法：应交增值税÷营业收入，应交增值税=" + strBQ + "城市维护建设税÷7%";
        break;
    case edq_xcz:
        if (eqysx == eqysx_xwqy)
            strZZSCalc = "计算方法：应交增值税÷营业收入，应交增值税=" + strBQ + "城市维护建设税÷5%÷0.5";
        else
            strZZSCalc = "计算方法：应交增值税÷营业收入，应交增值税=" + strBQ + "城市维护建设税÷5%";
        break;
    case edq_qt:
        if (eqysx == eqysx_xwqy)
            strZZSCalc = "计算方法：应交增值税÷营业收入，应交增值税=" + strBQ + "城市维护建设税÷1%÷0.5";
        else
            strZZSCalc = "计算方法：应交增值税÷营业收入，应交增值税=" + strBQ + "城市维护建设税÷1%";
        break;
    }

    static int s_intContent_sfl = CWTJ_Base::GetRandomInt(2);
    ++s_intContent_sfl;
    if (s_intContent_sfl >= 3)
        s_intContent_sfl = 0;

    if (s_intContent_sfl == 0)
    {
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"rounded-xl p-6 card-shadow mb-6\""
                                 " style=\"margin-top: 30px; background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"rounded-xl p-6 card-shadow mb-6\""
                                 " style=\"margin-top: 30px; background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-white rounded-xl p-6 card-shadow mb-6\" style=\"margin-top: 30px;\">");
        vecAllLine.push_back("                <h3 class=\"text-lg text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-semibold mb-6 flex items-center\">");
        vecAllLine.push_back("                    <i class=\"fa fa-info-circle text-primary mr-2\"></i>指标详细说明");
        vecAllLine.push_back("                </h3>");
        if (bHaveZZSSFL)
            vecAllLine.push_back("                <div class=\"grid grid-cols-1 md:grid-cols-2 gap-6\">");
        else
            vecAllLine.push_back("                <div class=\"grid grid-cols-1 md:grid-cols-3 gap-6\">");

        strTemp.sprintf("%d", nMLLIndex);
        if (etheme == etheme_retro)
            vecAllLine.push_back("                    <div class=\"p-4 rounded-lg\" style=\"background-color: #f5efd9;\">");
        else
            vecAllLine.push_back("                    <div class=\"p-4 bg-gray-" + (QString)((etheme==etheme_dark)?"800":"50") + " rounded-lg\">");
        vecAllLine.push_back("                        <h4 class=\"font-medium text-tt" + strTemp + " mb-2\">毛利率 (" + CWTJ_Base::GetBFB(dmll, 1.0f) + ")</h4>\n"
                             "                        <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                             + swtjzb.GetMLL_FX(cwbb, dmll, efxdj, ehy) + "。</p>\n"
                             "                        <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500") + "\">");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("                            <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：(营业收入-营业成本)÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值”");
        else
            vecAllLine.push_back("                            <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：(营业收入-营业成本)÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值”");
        vecAllLine.push_back("                        </div>\n"
                             "                    </div>\n");
        if (bHaveZZSSFL)
        {
            strTemp.sprintf("%d", nZZSIndex);
            if (etheme == etheme_retro)
                vecAllLine.push_back("                    <div class=\"p-4 rounded-lg\" style=\"background-color: #f5efd9;\">");
            else
                vecAllLine.push_back("                    <div class=\"p-4 bg-gray-" + (QString)((etheme==etheme_dark)?"800":"50") + " rounded-lg\">");
            vecAllLine.push_back("                        <h4 class=\"font-medium text-tt" + strTemp + " mb-2\">增值税税负率 (" + CWTJ_Base::GetBFB(dzzssfl, 1.0f) + ")</h4>\n"
                                 "                        <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                                 + swtjzb.GetZZSSFL_FX(cwbb, dzzssfl, efxdj, ehy) + "。</p>\n"
                                 "                        <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500") + "\">");
            vecAllLine.push_back("                            <i class=\"fa fa-calculator text-success mr-1\"></i>" + strZZSCalc);
            vecAllLine.push_back("                        </div>\n"
                                 "                    </div>");
        }

        strTemp.sprintf("%d", nSDSIndex);
        if (etheme == etheme_retro)
            vecAllLine.push_back("                    <div class=\"p-4 rounded-lg\" style=\"background-color: #f5efd9;\">");
        else
            vecAllLine.push_back("                    <div class=\"p-4 bg-gray-" + (QString)((etheme==etheme_dark)?"800":"50") + " rounded-lg\">");
        vecAllLine.push_back("                        <h4 class=\"font-medium text-tt" + strTemp + " mb-2\">所得税税负率 (" + CWTJ_Base::GetBFB(dsdssfl, 1.0f) + ")</h4>\n"
                             "                        <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                             + swtjzb.GetSDSSFL_FX(cwbb, dsdssfl, efxdj, ehy) + "。</p>\n"
                             "                        <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500") + "\">");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("                            <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：所得税费用÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值”");
        else
            vecAllLine.push_back("                            <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：所得税费用÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值”");
        vecAllLine.push_back("                        </div>\n"
                             "                    </div>");

        strTemp.sprintf("%d", nFYLIndex);
        if (etheme == etheme_retro)
            vecAllLine.push_back("                    <div class=\"p-4 rounded-lg\" style=\"background-color: #f5efd9;\">");
        else
            vecAllLine.push_back("                    <div class=\"p-4 bg-gray-" + (QString)((etheme==etheme_dark)?"800":"50") + " rounded-lg\">");
        vecAllLine.push_back("                        <h4 class=\"font-medium text-tt" + strTemp + " mb-2\">费用率 (" + CWTJ_Base::GetBFB(dfyl, 1.0f) + ")</h4>\n"
                             "                        <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                             + swtjzb.GetFYL_FX(cwbb, dfyl, efxdj, ehy) + "。</p>\n"
                             "                        <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500") + "\">");
        vecAllLine.push_back("                            <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：期间费用÷营业收入，期间费用为“销管财”3类费用之和");
        vecAllLine.push_back("                        </div>\n"
                             "                    </div>");
        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");
    }
    else if (s_intContent_sfl == 1)
    {
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"rounded-xl p-6 card-shadow mb-6\""
                                 " style=\"margin-top: 30px; background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"rounded-xl p-6 card-shadow mb-6\""
                                 " style=\"margin-top: 30px; background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-white rounded-xl p-6 card-shadow mb-6\" style=\"margin-top: 30px;\">");
        vecAllLine.push_back("                <h3 class=\"text-lg text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-semibold mb-2 flex items-center\">\n"
                             "                    <i class=\"fa fa-info-circle text-primary mr-2\"></i>指标详细说明\n"
                             "                </h3>");
        if (bHaveZZSSFL)
            vecAllLine.push_back("                    <div class=\"grid grid-cols-1 md:grid-cols-2 gap-6\">");
        else
            vecAllLine.push_back("                    <div class=\"grid grid-cols-1 md:grid-cols-3 gap-6\">");

        strTemp.sprintf("%d", nMLLIndex);
        vecAllLine.push_back("					      <div class=\"rounded-xl overflow-hidden shadow-lg transition-all duration-300 hover:shadow-xl border border-gray-"
                             + (QString)((etheme==etheme_dark)?"600":"100") + "\">\n"
                             "                            <div class=\"bg-gradient-to-r from-tt" + strTemp + "/90 to-tt" + strTemp + " p-3\">\n"
                             "                                <h4 class=\"font-medium text-white\">毛利率 (" + CWTJ_Base::GetBFB(dmll, 1.0f) + ")</h4>\n"
                             "                            </div>\n"
                             "                            <div class=\"p-4\">\n"
                             "                                <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                             + swtjzb.GetMLL_FX(cwbb, dmll, efxdj, ehy) + "</p>\n"
                             "                                <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500")
                             + " mt-2 pt-2 border-t border-gray-" + (QString)((etheme==etheme_dark)?"600":"100") + "\">");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("                                    <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：(营业收入-营业成本)÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值”");
        else
            vecAllLine.push_back("                                    <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：(营业收入-营业成本)÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值”");
        vecAllLine.push_back("                                </div>\n"
                             "                            </div>\n"
                             "                        </div>");

        if (bHaveZZSSFL)
        {
            strTemp.sprintf("%d", nZZSIndex);
            vecAllLine.push_back("					      <div class=\"rounded-xl overflow-hidden shadow-lg transition-all duration-300 hover:shadow-xl border border-gray-"
                                 + (QString)((etheme==etheme_dark)?"600":"100") + "\">\n"
                                 "                            <div class=\"bg-gradient-to-r from-tt" + strTemp + "/90 to-tt" + strTemp + " p-3\">\n"
                                 "                                <h4 class=\"font-medium text-white\">增值税税负率 (" + CWTJ_Base::GetBFB(dzzssfl, 1.0f) + ")</h4>\n"
                                 "                            </div>\n"
                                 "                            <div class=\"p-4\">\n"
                                 "                                <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                                 + swtjzb.GetZZSSFL_FX(cwbb, dzzssfl, efxdj, ehy) + "</p>\n"
                                 "                                <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500")
                                 + " mt-2 pt-2 border-t border-gray-" + (QString)((etheme==etheme_dark)?"600":"100") + "\">");
            vecAllLine.push_back("                                    <i class=\"fa fa-calculator text-success mr-1\"></i>" + strZZSCalc);
            vecAllLine.push_back("                                </div>\n"
                                 "                            </div>\n"
                                 "                        </div>");
        }

        strTemp.sprintf("%d", nSDSIndex);
        vecAllLine.push_back("					      <div class=\"rounded-xl overflow-hidden shadow-lg transition-all duration-300 hover:shadow-xl border border-gray-"
                             + (QString)((etheme==etheme_dark)?"600":"100") + "\">\n"
                             "                            <div class=\"bg-gradient-to-r from-tt" + strTemp + "/90 to-tt" + strTemp + " p-3\">\n"
                             "                                <h4 class=\"font-medium text-white\">所得税税负率 (" + CWTJ_Base::GetBFB(dsdssfl, 1.0f) + ")</h4>\n"
                             "                            </div>\n"
                             "                            <div class=\"p-4\">\n"
                             "                                <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                             + swtjzb.GetSDSSFL_FX(cwbb, dsdssfl, efxdj, ehy) + "</p>\n"
                             "                                <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500")
                             + " mt-2 pt-2 border-t border-gray-" + (QString)((etheme==etheme_dark)?"600":"100") + "\">");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("                                    <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：所得税费用÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值”");
        else
            vecAllLine.push_back("                                    <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：所得税费用÷营业收入，注意是“"
                                 + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值”");
        vecAllLine.push_back("                                </div>\n"
                             "                            </div>\n"
                             "                        </div>");

        strTemp.sprintf("%d", nFYLIndex);
        vecAllLine.push_back("					      <div class=\"rounded-xl overflow-hidden shadow-lg transition-all duration-300 hover:shadow-xl border border-gray-"
                             + (QString)((etheme==etheme_dark)?"600":"100") + "\">\n"
                             "                            <div class=\"bg-gradient-to-r from-tt" + strTemp + "/90 to-tt" + strTemp + " p-3\">\n"
                             "                                <h4 class=\"font-medium text-white\">费用率 (" + CWTJ_Base::GetBFB(dfyl, 1.0f) + ")</h4>\n"
                             "                            </div>\n"
                             "                            <div class=\"p-4\">\n"
                             "                                <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm mb-3\">"
                             + swtjzb.GetFYL_FX(cwbb, dfyl, efxdj, ehy) + "</p>\n"
                             "                                <div class=\"flex items-center text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"500")
                             + " mt-2 pt-2 border-t border-gray-" + (QString)((etheme==etheme_dark)?"600":"100") + "\">");
        vecAllLine.push_back("                                    <i class=\"fa fa-calculator text-success mr-1\"></i>计算方法：期间费用÷营业收入，期间费用为“销管财”3类费用之和");
        vecAllLine.push_back("                                </div>\n"
                             "                            </div>\n"
                             "                        </div>");

        vecAllLine.push_back("                    </div>\n"
                             "                </div>");
    }
    else
    {
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"rounded-xl p-6 card-shadow mb-6\""
                                 " style=\"margin-top: 30px; background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"rounded-xl p-6 card-shadow mb-6\""
                                 " style=\"margin-top: 30px; background: linear-gradient(180deg, #F0E8CD 100%, #F0E8CD 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-white rounded-xl p-6 card-shadow mb-6\" style=\"margin-top: 30px;\">");
        vecAllLine.push_back("                <h3 class=\"text-lg text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-semibold mb-2 flex items-center\">\n"
                             "                    <i class=\"fa fa-info-circle text-primary mr-2\"></i>指标详细说明\n"
                             "                </h3>\n"
                             "                <div class=\"table-container\">\n"
                             "                    <table class=\"w-full border-collapse\">\n"
                             "                        <thead>\n"
                             "                            <tr class=\"bg-light\">\n"
                             "                                <th class=\"py-3 px-4 text-left rounded-tl-lg font-bold\">指标名称</th>\n"
                             "                                <th class=\"py-3 px-4 text-left font-bold\">值</th>\n"
                             "                                <th class=\"py-3 px-4 text-left font-bold\">说明</th>\n"
                             "                                <th class=\"py-3 px-4 text-left rounded-tr-lg font-bold\">计算方法</th>\n"
                             "                            </tr>\n"
                             "                        </thead>\n"
                             "                        <tbody>");

        strTemp.sprintf("%d", nMLLIndex);
        vecAllLine.push_back("                            <tr style=\"font-size: 0.9rem;\" class=\"hover:bg-tt" + strTemp + "/5\">\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                             + " font-medium\">毛利率</td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">\n"
                             "                                    <span class=\"inline-block px-2 py-1 bg-tt" + strTemp + "/10 text-tt" + strTemp + " rounded-full font-bold\">"
                             + CWTJ_Base::GetBFB(dmll, 1.0f) + "</span>\n"
                             "                                </td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">\n"
                             "                                    " + swtjzb.GetMLL_FX(cwbb, dmll, efxdj, ehy) + "\n"
                             "                                </td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("                                    计算方法：(营业收入-营业成本)÷营业收入，注意是“" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值”");
        else
            vecAllLine.push_back("                                    计算方法：(营业收入-营业成本)÷营业收入，注意是“" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值”");
        vecAllLine.push_back("                                </td>\n"
                             "                            </tr>");

        if (bHaveZZSSFL)
        {
            strTemp.sprintf("%d", nZZSIndex);
            vecAllLine.push_back("                            <tr style=\"font-size: 0.9rem;\" class=\"hover:bg-tt" + strTemp + "/5\">\n"
                                 "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                                 + " font-medium\">增值税税负率</td>\n"
                                 "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                                 + "\">\n"
                                 "                                    <span class=\"inline-block px-2 py-1 bg-tt" + strTemp + "/10 text-tt" + strTemp + " rounded-full font-bold\">"
                                 + CWTJ_Base::GetBFB(dzzssfl, 1.0f) + "</span>\n"
                                 "                                </td>\n"
                                 "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                                 + "\">\n"
                                 "                                    " + swtjzb.GetZZSSFL_FX(cwbb, dzzssfl, efxdj, ehy) + "\n"
                                 "                                </td>\n"
                                 "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                                 + "\">");
            vecAllLine.push_back("                                    " + strZZSCalc);
            vecAllLine.push_back("                                </td>\n"
                                 "                            </tr>");
        }

        strTemp.sprintf("%d", nSDSIndex);
        vecAllLine.push_back("                            <tr style=\"font-size: 0.9rem;\" class=\"hover:bg-tt" + strTemp + "/5\">\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                             + " font-medium\">所得税税负率</td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">\n"
                             "                                    <span class=\"inline-block px-2 py-1 bg-tt" + strTemp + "/10 text-tt" + strTemp + " rounded-full font-bold\">"
                             + CWTJ_Base::GetBFB(dsdssfl, 1.0f) + "</span>\n"
                             "                                </td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">\n"
                             "                                    " + swtjzb.GetSDSSFL_FX(cwbb, dsdssfl, efxdj, ehy) + "\n"
                             "                                </td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">");
        if (cwbb.lrb.bSQIsBNLJ)
            vecAllLine.push_back("                                    计算方法：所得税费用÷营业收入，注意是“" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "值”");
        else
            vecAllLine.push_back("                                    计算方法：所得税费用÷营业收入，注意是“" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "值”");
        vecAllLine.push_back("                                </td>\n"
                             "                            </tr>");

        strTemp.sprintf("%d", nFYLIndex);
        vecAllLine.push_back("                            <tr style=\"font-size: 0.9rem;\" class=\"hover:bg-tt" + strTemp + "/5\">\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300")
                             + " font-medium\">费用率</td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">\n"
                             "                                    <span class=\"inline-block px-2 py-1 bg-tt" + strTemp + "/10 text-tt" + strTemp + " rounded-full font-bold\">"
                             + CWTJ_Base::GetBFB(dfyl, 1.0f) + "</span>\n"
                             "                                </td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">\n"
                             "                                    " + swtjzb.GetFYL_FX(cwbb, dfyl, efxdj, ehy) + "\n"
                             "                                </td>\n"
                             "                                <td class=\"py-4 px-4 border-b border-gray-" + (QString)((etheme==etheme_dark||etheme==etheme_retro)?"500":"300") + "\">");
        vecAllLine.push_back("                                    计算方法：期间费用÷营业收入，期间费用为“销管财”3类费用之和");
        vecAllLine.push_back("                                </td>\n"
                             "                            </tr>");

        vecAllLine.push_back("                        </tbody>\n"
                             "                    </table>\n"
                             "                </div>\n"
                             "            </div>");
    }

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine;
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);

    bool bHaveNegative = false;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if (bHaveZZSSFL)
        {
            if (cwbb.lrb.dyysr_sq<0.0f || cwbb.lrb.dyycb_sq<0.0f || cwbb.lrb.dcswhjss_sq<0.0f || cwbb.lrb.dsdsfy_sq<0.0f || cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq<0.0f)
                bHaveNegative = true;
        }
        else
        {
            if (cwbb.lrb.dyysr_sq<0.0f || cwbb.lrb.dyycb_sq<0.0f || cwbb.lrb.dsdsfy_sq<0.0f || cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq<0.0f)
                bHaveNegative = true;
        }
    }
    else
    {
        if (bHaveZZSSFL)
        {
            if (cwbb.lrb.dyysr_bq<0.0f || cwbb.lrb.dyycb_bq<0.0f || cwbb.lrb.dcswhjss_bq<0.0f || cwbb.lrb.dsdsfy_bq<0.0f || cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq<0.0f)
                bHaveNegative = true;
        }
        else
        {
            if (cwbb.lrb.dyysr_bq<0.0f || cwbb.lrb.dyycb_bq<0.0f || cwbb.lrb.dsdsfy_bq<0.0f || cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq<0.0f)
                bHaveNegative = true;
        }
    }

    static int s_intTX_sfl = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_sfl;
    if (s_intTX_sfl >= 2)
        s_intTX_sfl = 0;
    if (bHaveNegative || s_intTX_sfl==0)
    {
        vecAllChart.push_back("    bar_sflzbfx = (");
        vecAllChart.push_back("        Bar()");
        if (bHaveZZSSFL)
            vecAllChart.push_back("        .add_xaxis([\"毛利率\", \"增值税税负率\", \"所得税税负率\", \"费用率\"])");
        else
            vecAllChart.push_back("        .add_xaxis([\"毛利率\", \"所得税税负率\", \"费用率\"])");
        strLine = "        .add_yaxis(\"\", [";
        strLine += CWTJ_Base::GetStrDouble(dmll*100.0f);
        strLine += ", ";
        if (bHaveZZSSFL)
        {
            strLine += CWTJ_Base::GetStrDouble(dzzssfl*100.0f);
            strLine += ", ";
        }
        strLine += CWTJ_Base::GetStrDouble(dsdssfl*100.0f);
        strLine += ", ";
        strLine += CWTJ_Base::GetStrDouble(dfyl*100.0f);
        strLine += "], ";
        vecAllChart.push_back(strLine);
        strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
        strLine += CWTJ_Base::hexToRgba(strColor1, 0.8);
        strLine += "', '";
        strLine += CWTJ_Base::hexToRgba(strColor2, 0.8);
        strLine += "', '";
        strLine += CWTJ_Base::hexToRgba(strColor3, 0.8);
        if (bHaveZZSSFL)
        {
            strLine += "', '";
            strLine += CWTJ_Base::hexToRgba(strColor4, 0.8);
        }
        strLine += "']}[params.dataIndex]; }}\"), ";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("            border_width=0),");
        strLine = "            label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\", "
                  "formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '%';}\"\"\")),)";
        vecAllChart.push_back(strLine);
        strLine = "        .add_yaxis(\"\", [";
        strLine += CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 1, ehy));
        strLine += ", ";
        if (bHaveZZSSFL)
        {
            strLine += CWTJ_Base::GetStrDouble(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 1, ehy));
            strLine += ", ";
        }
        strLine += CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 1, ehy));
        strLine += ", ";
        strLine += CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 1, ehy));
        strLine += "], ";
        vecAllChart.push_back(strLine);
        strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
        strLine += CWTJ_Base::hexToRgba(strColor1, 0.4);
        strLine += "', '";
        strLine += CWTJ_Base::hexToRgba(strColor2, 0.4);
        strLine += "', '";
        strLine += CWTJ_Base::hexToRgba(strColor3, 0.4);
        if (bHaveZZSSFL)
        {
            strLine += "', '";
            strLine += CWTJ_Base::hexToRgba(strColor4, 0.4);
        }
        strLine += "']}[params.dataIndex]; }}\"), ";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("            border_width=0),");
        strLine = "            label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\", "
                  "formatter=JsCode(\"\"\"function(params) {return '平均值\\\\n' + params.value.toLocaleString() + '%';}\"\"\")),)";
        vecAllChart.push_back(strLine);
        strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"财务指标对比\", pos_left=\"20%\", pos_top=\"1%\",), legend_opts=opts.LegendOpts(is_show=False), "
                  "yaxis_opts=opts.AxisOpts(name=\"百分比（%）\"))";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("    )");
    }
    else
    {
        vector<double> vecNumbers;
        vecNumbers.push_back(dmll*100.0f);
        vecNumbers.push_back(dzzssfl*100.0f);
        vecNumbers.push_back(dsdssfl*100.0f);
        vecNumbers.push_back(dfyl*100.0f);
        vecNumbers.push_back(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 2, ehy));
        vecNumbers.push_back(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 2, ehy));
        vecNumbers.push_back(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 2, ehy));
        vecNumbers.push_back(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 2, ehy));
        double max_val = *std::max_element(vecNumbers.begin(), vecNumbers.end());
        int n_max_val  = static_cast<int>(std::ceil(max_val / 10.0)) * 10 + 10;
        QString strMax;
        strMax.sprintf("%d", n_max_val);

        if (bHaveZZSSFL)
        {
            vecAllChart.push_back("    sflzbfx_categories = [\"毛利率\", \"增值税税负率\", \"所得税税负率\", \"费用率\"]");
            vecAllChart.push_back("    sflzbfx_values = [" + CWTJ_Base::GetStrDouble(dmll*100.0f) + ", " + CWTJ_Base::GetStrDouble(dzzssfl*100.0f) + ", "
                                  + CWTJ_Base::GetStrDouble(dsdssfl*100.0f) + ", " + CWTJ_Base::GetStrDouble(dfyl*100.0f) + "]");
            vecAllChart.push_back("    sflzbfx_min_ranges = [" + CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 0, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 0, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 0, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 0, ehy)) + "]");
            vecAllChart.push_back("    sflzbfx_max_ranges = [" + CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 2, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 2, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 2, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 2, ehy)) + "]");
        }
        else
        {
            vecAllChart.push_back("    sflzbfx_categories = [\"毛利率\", \"所得税税负率\", \"费用率\"]");
            vecAllChart.push_back("    sflzbfx_values = [" + CWTJ_Base::GetStrDouble(dmll*100.0f) + ", "
                                  + CWTJ_Base::GetStrDouble(dsdssfl*100.0f) + ", " + CWTJ_Base::GetStrDouble(dfyl*100.0f) + "]");
            vecAllChart.push_back("    sflzbfx_min_ranges = [" + CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 0, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 0, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 0, ehy)) + "]");
            vecAllChart.push_back("    sflzbfx_max_ranges = [" + CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 2, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 2, ehy)) + ", "
                                  + CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 2, ehy)) + "]");
        }
        // Expand the archived finite Python comprehensions into literal chart
        // notation. Comparisons use the same two-decimal serialized values.
        QStringList metricNames;
        metricNames << "毛利率" << "增值税税负率" << "所得税税负率" << "费用率";
        vector<double> minimums;
        minimums.push_back(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 0, ehy));
        minimums.push_back(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 0, ehy));
        minimums.push_back(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 0, ehy));
        minimums.push_back(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 0, ehy));
        vector<int> metricIndices;
        metricIndices.push_back(0);
        if (bHaveZZSSFL) metricIndices.push_back(1);
        metricIndices.push_back(2);
        metricIndices.push_back(3);
        vecAllChart.push_back("    bar_sflzbfx = Bar().add_xaxis(sflzbfx_categories)");
        QStringList markAreas;
        for (int i=0; i<static_cast<int>(metricIndices.size()); ++i)
        {
            const int metric=metricIndices[i];
            const QString value=CWTJ_Base::GetStrDouble(vecNumbers[metric]);
            const QString minimum=CWTJ_Base::GetStrDouble(minimums[metric]);
            const QString maximum=CWTJ_Base::GetStrDouble(vecNumbers[metric+4]);
            const QString color=(value.toDouble()<minimum.toDouble() || value.toDouble()>maximum.toDouble())
                    ? "rgba(243, 57, 71, 0.7)" : "rgba(75, 177, 106, 0.7)";
            QStringList points;
            for (int j=0; j<static_cast<int>(metricIndices.size()); ++j) points << (i==j ? value : "None");
            vecAllChart.push_back("    bar_sflzbfx = bar_sflzbfx.add_yaxis(\""+metricNames[metric]+"\", ["+points.join(", ")
                +"], bar_width=25, itemstyle_opts=opts.ItemStyleOpts(color=\""+color
                +"\"), label_opts=opts.LabelOpts(position=\"top\", formatter=\"{c}%\"), stack=\"stack\")");
            QString minimumLabel=GetCutZeroDouble(minimum.toDouble());
            QString maximumLabel=GetCutZeroDouble(maximum.toDouble());
            if (!minimumLabel.contains('.')) minimumLabel+=".0";
            if (!maximumLabel.contains('.')) maximumLabel+=".0";
            markAreas << QString("[{\"name\": \"%1%  ~  %2%\", \"xAxis\": %3, \"yAxis\": %4}, {\"xAxis\": %3, \"yAxis\": %5}]")
                         .arg(minimumLabel,maximumLabel).arg(i).arg(minimum,maximum);
        }
        vecAllChart.push_back("    bar_sflzbfx = bar_sflzbfx.set_series_opts(markarea_opts=opts.MarkAreaOpts(data=["
                             +markAreas.join(", ")+"], itemstyle_opts=opts.ItemStyleOpts(color=\"#F5AF1C\", opacity=0.1)))");
        vecAllChart.push_back("    bar_sflzbfx = bar_sflzbfx.set_global_opts(\n"
                              "        title_opts=opts.TitleOpts(title=\"财务指标分析(黄色为合理区间范围)\", pos_left=\"11%\", pos_top=\"1%\",),\n"
                              "        xaxis_opts=opts.AxisOpts(type_=\"category\", name=\"指标\", axislabel_opts=opts.LabelOpts(font_weight=\"bold\")),\n"
                              "        yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"数值(%)\", min_=0, max_=" + strMax + "),\n"
                              "        legend_opts=opts.LegendOpts(is_show=False),\n"
                              "        graphic_opts=[opts.GraphicText(graphic_item=opts.GraphicItem(left=\"10%\", top=\"90%\", z=100),\n"
                              "                graphic_textstyle_opts=opts.GraphicTextStyleOpts(\n"
                              "                    font=\"12px Microsoft YaHei\", graphic_basicstyle_opts=opts.GraphicBasicStyleOpts(fill=\"#666\")))]\n"
                              "    )");

    }

    QString strColor5;
    CWTJ_Base::GetRandom5ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5);
    int nDataItemCount = 0;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if (bHaveZZSSFL)
        {
            vecAllChart.push_back("    data_sflzbfx = [(\"营业收入\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq)
                    + "), (\"营业成本\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq)
                    + "), (\"城市维护建设税\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dcswhjss_sq/10000.0f:cwbb.lrb.dcswhjss_sq)
                    + "), (\"所得税费用\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq)
                    + "), (\"期间费用\", "
                    + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/10000.0f:(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq))
                    + ")]");
            vecAllChart.push_back("    labels_sflzbfx = [\"营业收入\", \"营业成本\", \"期间费用\", \"城市维护建设税\", \"所得税费用\"]");
            vecAllChart.push_back("    values_sflzbfx = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq)
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq)
                                  + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/10000.0f:(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq))
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dcswhjss_sq/10000.0f:cwbb.lrb.dcswhjss_sq)
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq)
                                  + "]");
            nDataItemCount = 5;
        }
        else
        {
            vecAllChart.push_back("    data_sflzbfx = [(\"营业收入\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq)
                    + "), (\"营业成本\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq)
                    + "), (\"所得税费用\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq)
                    + "), (\"期间费用\", "
                    + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/10000.0f:(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq))
                    + ")]");
            vecAllChart.push_back("    labels_sflzbfx = [\"营业收入\", \"营业成本\", \"期间费用\", \"所得税费用\"]");
            vecAllChart.push_back("    values_sflzbfx = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq)
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq)
                                  + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq)/10000.0f:(cwbb.lrb.dxsfy_sq+cwbb.lrb.dglfy_sq+cwbb.lrb.dcwfy_sq))
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq)
                                  + "]");
            nDataItemCount = 4;
        }
    }
    else
    {
        if (bHaveZZSSFL)
        {
            vecAllChart.push_back("    data_sflzbfx = [(\"营业收入\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq)
                    + "), (\"营业成本\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq)
                    + "), (\"城市维护建设税\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dcswhjss_bq/10000.0f:cwbb.lrb.dcswhjss_bq)
                    + "), (\"所得税费用\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq)
                    + "), (\"期间费用\", "
                    + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq)/10000.0f:(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq))
                    + ")]");
            vecAllChart.push_back("    labels_sflzbfx = [\"营业收入\", \"营业成本\", \"期间费用\", \"城市维护建设税\", \"所得税费用\"]");
            vecAllChart.push_back("    values_sflzbfx = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq)
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq)
                                  + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq)/10000.0f:(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq))
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dcswhjss_bq/10000.0f:cwbb.lrb.dcswhjss_bq)
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq)
                                  + "]");
            nDataItemCount = 5;
        }
        else
        {
            vecAllChart.push_back("    data_sflzbfx = [(\"营业收入\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq)
                    + "), (\"营业成本\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq)
                    + "), (\"所得税费用\", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq)
                    + "), (\"期间费用\", "
                    + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq)/10000.0f:(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq))
                    + ")]");
            vecAllChart.push_back("    labels_sflzbfx = [\"营业收入\", \"营业成本\", \"期间费用\", \"所得税费用\"]");
            vecAllChart.push_back("    values_sflzbfx = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq)
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq)
                                  + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq)/10000.0f:(cwbb.lrb.dxsfy_bq+cwbb.lrb.dglfy_bq+cwbb.lrb.dcwfy_bq))
                                  + ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq)
                                  + "]");
            nDataItemCount = 4;
        }
    }

    if (!bHaveNegative)
    {
        vecAllChart.push_back((QString)"    sflzbfx_custom_formatter = \"{b}\\n{c}万元\"");
        vecAllChart.push_back("    pie_sflzbfx = (");
        vecAllChart.push_back("        Pie()");
        if (nDataItemCount == 4)
            vecAllChart.push_back("        .add(\"\", data_sflzbfx, radius=[\"28%\", \"50%\"], center=[\"75%\", \"62%\"], color=[\"" + strColor1 + "\", \""
                                + strColor2 + "\", \"" + strColor3 + "\", \"" + strColor4 + "\"])");
        else
            vecAllChart.push_back("        .add(\"\", data_sflzbfx, radius=[\"28%\", \"50%\"], center=[\"75%\", \"62%\"], color=[\"" + strColor1 + "\", \""
                                + strColor2 + "\", \"" + strColor3 + "\", \"" + strColor4 + "\", \"" + strColor5 + "\"])");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"关键财务数据\", pos_left=\"69%\", pos_top=\"1%\",),");
        vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"52%\"),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
        if (nDataItemCount == 4)
            vecAllChart.push_back("        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
                                " {var colorList = ['" + strColor1 + "', '" + strColor2 + "', '" + strColor3 + "', '" + strColor4 + "'];return colorList[params.dataIndex];}\"\"\")),");
        else
            vecAllChart.push_back("        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
                                " {var colorList = ['" + strColor1 + "', '" + strColor2 + "', '" + strColor3 + "', '" + strColor4 + "', '" + strColor5
                                  + "'];return colorList[params.dataIndex];}\"\"\")),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=sflzbfx_custom_formatter, font_size=14),avoid_label_overlap=False)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_sflzbfx = (");
        vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add(bar_sflzbfx, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\"))");
        vecAllChart.push_back("        .add(pie_sflzbfx, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"0%\", pos_top=\"15%\", pos_bottom=\"0%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_sflzbfx_html = grid_sflzbfx.render_embed()");
        vecAllChart.push_back("");
    }
    else
    {
        vecAllChart.push_back("    line_sflzbfx = (");
        vecAllChart.push_back("        Line()");
        vecAllChart.push_back("        .add_xaxis(labels_sflzbfx)");
        vecAllChart.push_back("        .add_yaxis(\"\", values_sflzbfx, color=\""
                              + CWTJ_Base::hexToRgba(strColor5) + "\", label_opts=opts.LabelOpts(position='top', distance=10, font_size=12,"
                                                                  " font_weight=\"bold\", formatter=\"{c}万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3), areastyle_opts=opts.AreaStyleOpts(opacity=0.5), is_smooth=True)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"关键财务数据\", pos_left=\"69%\", pos_top=\"1%\",), "
                              "tooltip_opts=opts.TooltipOpts(trigger=\"axis\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params){return params[0].name+'<br/>'"
                              "+params[0].seriesName+': '+params[0].value+'万元<br/>'+params[1].seriesName+': '+params[1].value+'万元';}\"\"\")),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\", axislabel_opts=opts.LabelOpts(interval=0)), "
                              "legend_opts=opts.LegendOpts(pos_top=\"8%\"), toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_sflzbfx = (");
        vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"600px\"))");
        vecAllChart.push_back("        .add(bar_sflzbfx, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\"))");
        vecAllChart.push_back("        .add(line_sflzbfx, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"5%\", pos_top=\"10%\", pos_bottom=\"12%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_sflzbfx_html = grid_sflzbfx.render_embed()");
        vecAllChart.push_back("");
    }

    strTemp = swtjzb.GetSFL_ZHFX(cwbb, dmll, dzzssfl, dsdssfl, dfyl, bHaveZZSSFL, efxdj, ehy, eqylx, eqysx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    return true;
}

bool HistoricalTaxSource::GetWL_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString>& vecAllScript, QString &strError,
                          ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    double dyszk_qm  = cwbb.zcfzb.GetValue("应收账款", false);
    double dyspj_qm  = cwbb.zcfzb.GetValue("应收票据", false);
    double dyufzk_qm  = cwbb.zcfzb.GetValue("预付账款", false);
    if (dyufzk_qm == 0.0f)
        dyufzk_qm = cwbb.zcfzb.GetValue("预付款项", false);
    double dqtysk_qm = cwbb.zcfzb.GetValue("其他应收款", false);

    double dyfzk_qm  = cwbb.zcfzb.GetValue("应付账款", false);
    double dyfpj_qm  = cwbb.zcfzb.GetValue("应付票据", false);
    double dyuszk_qm = cwbb.zcfzb.GetValue("预收账款", false);
    if (dyuszk_qm == 0.0f)
        dyuszk_qm = cwbb.zcfzb.GetValue("预收款项", false);
    double dqtyfk_qm = cwbb.zcfzb.GetValue("其他应付款", false);
    double dhtfz_qm  = cwbb.zcfzb.GetValue("合同负债", false);

    bool bHaveNegative = false;
    if (dyszk_qm<0.0f || dyspj_qm<0.0f || dyufzk_qm<0.0f || dqtysk_qm<0.0f
            || dyfzk_qm<0.0f || dyfpj_qm<0.0f || dyuszk_qm<0.0f || dqtyfk_qm<0.0f || dhtfz_qm<0.0f)
        bHaveNegative = true;

    int nNotZeroCount = 0;
    vector<QString> vecAllName;
    vector<double> vecAllData;
    if (dyszk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应收账款");
        vecAllData.push_back(dyszk_qm);
    }
    if (dyspj_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应收票据");
        vecAllData.push_back(dyspj_qm);
    }
    if (dyufzk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("预付账款");
        vecAllData.push_back(dyufzk_qm);
    }
    if (dqtysk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("其他应收款");
        vecAllData.push_back(dqtysk_qm);
    }
    if (dyfzk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应付账款");
        vecAllData.push_back(dyfzk_qm);
    }
    if (dyfpj_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应付票据");
        vecAllData.push_back(dyfpj_qm);
    }
    if (dyuszk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("预收账款");
        vecAllData.push_back(dyuszk_qm);
    }
    if (dqtyfk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("其他应付款");
        vecAllData.push_back(dqtyfk_qm);
    }
    if (dhtfz_qm != 0.0f)
    {
        ++nNotZeroCount; // 最多是9个
        vecAllName.push_back("合同负债");
        vecAllData.push_back(dhtfz_qm);
    }

    if (nNotZeroCount == 0)
    {
        vecAllLine.push_back("        <div class=\"section\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
        else
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
        vecAllLine.push_back("                <i class=\"fa fa-exchange text-primary mr-3\"></i>往来款项税务风险分析");
        vecAllLine.push_back("            </h1>");
        vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "的往来款项科目期末余额均为 0，暂无需分析</p>");
        vecAllLine.push_back("        </div>");
        vecAllLine.push_back("");

        return true;
    }

    int nColCount = 0;
    if (nNotZeroCount <= 5)
        nColCount = nNotZeroCount;
    else
    {
        nColCount = nNotZeroCount/2;
        if (nNotZeroCount % 2 != 0)
            ++nColCount;
    }

    bool bAddOne = false;
    QString strMaxName;
    double dMax = 0.0f;
    if (nNotZeroCount>5 && nNotZeroCount%2==1) // 要额外补充一个
    {
        bAddOne = true;

        if (qAbs(dyszk_qm) > dMax)
        {
            dMax = qAbs(dyszk_qm);
            strMaxName = "应收账款";
        }
        if (qAbs(dyspj_qm) > dMax)
        {
            dMax = qAbs(dyspj_qm);
            strMaxName = "应收票据";
        }
        if (qAbs(dyufzk_qm) > dMax)
        {
            dMax = qAbs(dyufzk_qm);
            strMaxName = "预付账款";
        }
        if (qAbs(dqtysk_qm) > dMax)
        {
            dMax = qAbs(dqtysk_qm);
            strMaxName = "其他应收款";
        }
        if (qAbs(dyfzk_qm) > dMax)
        {
            dMax = qAbs(dyfzk_qm);
            strMaxName = "应付账款";
        }
        if (qAbs(dyfpj_qm) > dMax)
        {
            dMax = qAbs(dyfpj_qm);
            strMaxName = "应付票据";
        }
        if (qAbs(dyuszk_qm) > dMax)
        {
            dMax = qAbs(dyuszk_qm);
            strMaxName = "预收账款";
        }
        if (qAbs(dqtyfk_qm) > dMax)
        {
            dMax = qAbs(dqtyfk_qm);
            strMaxName = "其他应付款";
        }
        if (qAbs(dhtfz_qm) > dMax)
        {
            dMax = qAbs(dhtfz_qm);
            strMaxName = "合同负债";
        }
    }

    vector<int> vecColorIndex;
    for (int i=1; i<=10; ++i)
    {
        vecColorIndex.push_back(i);
    }
    QStringList lstColor;
    if (etheme == etheme_dark)
        lstColor = QStringList({"#83a8fe", "#2EA3BF", "#95b20b", "#EF4444", "#ffa2ff", "#ea50f0", "#006fda", "#F59E0B", "#0bc325", "#8874ff"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2"});
    QStringList lstFa = {"credit-card", "credit-card-alt", "cny", "dollar", "cc-jcb", "money", "paypal", "cc-discover", "cc-mastercard", "google-wallet"};

    QString strTemp;
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-exchange text-primary mr-3\"></i>企业往来款项税务风险分析");
    vecAllLine.push_back("            </h1>");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <p class=\"text-gray-100 text-lg\">往来款项明细</p>");
    else
        vecAllLine.push_back("            <p class=\"text-gray-600 text-lg\">往来款项明细</p>");
    strTemp.sprintf("%d", nColCount);
    vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-2 lg:grid-cols-" + strTemp + " gap-6 mb-10\">"); // 指标卡片区域

    SWTJ_ZB swtjzb;
    vector<int> vecUseIndex;
    int nColorIndex = 0;
    int nRandom     = 0;
    for (int i=0; i<vecAllName.size(); ++i)
    {
        nRandom     = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nColorIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nColorIndex);
        vecUseIndex.push_back(nColorIndex);

        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " p-5 rounded-xl shadow-sm hover:shadow-md\""
                                 " style=\"border: 1px solid rgba(30, 30, 30, 0.5); background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\""
                                 " style=\"border: 1px solid rgba(218, 218, 218, 0.7); background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
        else
            vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\""
                                 " style=\"border: 1px solid rgba(218, 218, 218, 0.7);\">");

        vecAllLine.push_back("                    <div class=\"flex items-center mb-3\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full flex items-center justify-center mr-3\" style=\"background-color: "
                             + CWTJ_Base::hexToRgba(lstColor.at(nColorIndex-1), 0.1) + ";\">\n"
                             "                            <i class=\"fa fa-" + lstFa.at(nColorIndex-1) + " text-tt" + strTemp + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-gray-" + ((etheme==etheme_dark)?"100":"700") + "\">" + vecAllName.at(i) + "</h3>\n"
                             "                    </div>\n"
                             "                    <p class=\"text-4xl font-bold text-tt" + strTemp + " mb-2\">"
                             + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "万元</p>\n"
                             "                    <p class=\"text-sm text-gray-" + ((etheme==etheme_dark)?"300":"600") + "\">" + swtjzb.GetWLZK_SubTitle(vecAllName.at(i)) + "</p>\n"
                             "                </div>\n");
    }
    if (bAddOne)
    {
        nRandom     = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nColorIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nColorIndex);

        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " p-5 rounded-xl shadow-sm hover:shadow-md\""
                                 " style=\"border: 1px solid rgba(30, 30, 30, 0.5); background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\""
                                 " style=\"border: 1px solid rgba(218, 218, 218, 0.7); background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
        else
            vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\""
                                 " style=\"border: 1px solid rgba(218, 218, 218, 0.7);\">");
        vecAllLine.push_back("                    <div class=\"flex items-center mb-3\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full flex items-center justify-center mr-3\" style=\"background-color: "
                             + CWTJ_Base::hexToRgba(lstColor.at(nColorIndex-1), 0.1) + ";\">\n"
                             "                            <i class=\"fa fa-" + lstFa.at(nColorIndex-1) + " text-tt" + strTemp + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-gray-" + ((etheme==etheme_dark)?"100":"700") + "\">关键指标</h3>\n"
                             "                    </div>\n"
                             "                    <p class=\"text-4xl font-bold text-tt" + strTemp + " mb-2\">" + strMaxName + "占比突出</p>\n"
                             "                    <p class=\"text-sm text-gray-" + ((etheme==etheme_dark)?"300":"600") + "\">绝对金额超过其他往来款项</p>\n"
                             "                </div>\n");
    }
    vecAllLine.push_back("            </div>");

    vecAllLine.push_back("            {wlfx_html}");

    static int s_intContent_wl = CWTJ_Base::GetRandomInt(2);
    ++s_intContent_wl;
    if (s_intContent_wl >= 3)
        s_intContent_wl = 0;
    if (s_intContent_wl == 0)
    {
        vecAllLine.push_back("            <h2 class=\"text-2xl font-bold mb-6 text-gray-" + (QString)((etheme==etheme_dark)?"100":"800") + " pb-6 gradient-underline\">\n"
                             "                <i class=\"fa fa-exclamation-triangle text-warning mr-2\"></i>税务风险分析\n"
                             "            </h2>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"rounded-xl shadow-md overflow-hidden card-shadow p-4 space-y-4\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"rounded-xl shadow-md overflow-hidden card-shadow p-4 space-y-4\""
                                 " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-white rounded-xl shadow-md overflow-hidden card-shadow p-4 space-y-4\">");
        for (int i=0; i<vecAllName.size(); ++i)
        {
            strTemp.sprintf("%d", vecUseIndex.at(i));
            vecAllLine.push_back("                <div class=\"hover-container\">");
            vecAllLine.push_back("                    <div class=\"hover-animate-title wl" + strTemp + " px-4 py-2 border-l-4 border-tt" + strTemp
                                 + " rounded-title transition-colors duration-300\">\n"
                                 "                        <h3 class=\"text-lg font-semibold flex items-center mb-0\">\n"
                                 "                            <i class=\"fa fa-exclamation-circle text-tt" + strTemp + " mr-2\"></i>" + vecAllName.at(i)
                                 + "（" + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "万元）风险\n"
                                 "                        </h3>\n"
                                 "                    </div>");
            vecAllLine.push_back("                    <div class=\"p-2\">\n"
                                 "                        <div class=\"grid grid-cols-1 md:grid-cols-2 gap-4\">\n"
                                 "                            <div>\n"
                                 "                                <h4 class=\"font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"300":"700") + " mb-1\">主要风险点：</h4>\n"
                                 "                                <ul style=\"font-size: 0.95rem;\" class=\"list-disc pl-4 space-y-1 text-gray-" + ((etheme==etheme_dark)?"400":"600") + "\">");
            QStringList lstFX, lstYD;
            swtjzb.GetWL_FX(cwbb, vecAllName.at(i), vecAllData.at(i), lstFX, lstYD, ehy, eqylx);
            for (QString str : lstFX)
            {
                vecAllLine.push_back("                                    <li>" + str + "</li>");
            }
            vecAllLine.push_back("                                </ul>\n"
                                 "                            </div>\n"
                                 "                            <div class=\"divider-vertical divider-" + strTemp + " pl-4\">\n"
                                 "                                <h4 class=\"font-semibold text-gray-" + ((etheme==etheme_dark)?"300":"700") + " mb-1\">应对措施：</h4>\n"
                                 "                                <ul style=\"font-size: 0.95rem;\" class=\"list-disc pl-4 space-y-1 text-gray-" + ((etheme==etheme_dark)?"400":"600") + "\">\n");
            for (QString str : lstYD)
            {
                vecAllLine.push_back("                                    <li>" + str + "</li>\n");
            }
            vecAllLine.push_back("                                </ul>\n"
                                 "                            </div>\n"
                                 "                        </div>\n"
                                 "                    </div>\n"
                                 "                </div>");
        }
        vecAllLine.push_back("            </div>");
    }
    else if (s_intContent_wl == 1)
    {
        vecAllLine.push_back("            <h2 class=\"text-2xl font-bold mb-6 text-gray-" + (QString)((etheme==etheme_dark)?"100":"800") + " pb-6 gradient-underline\">\n"
                             "                <i class=\"fa fa-exclamation-triangle text-warning mr-2\"></i>税务风险分析\n"
                             "            </h2>");
        vecAllLine.push_back("			  <div class=\"space-y-6\">");
        for (int i=0; i<vecAllName.size(); ++i)
        {
            QString strNameIndex;
            strNameIndex.sprintf("wlfxzb-%d", i+1);
            strTemp.sprintf("%d", vecUseIndex.at(i));
            if (etheme == etheme_dark)
                vecAllLine.push_back("				<div class=\"rounded-xl shadow-lg shadow-md hover:shadow-xl transition-all duration-300 overflow-hidden\""
                                     " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("				<div class=\"rounded-xl shadow-lg shadow-md hover:shadow-xl transition-all duration-300 overflow-hidden\""
                                     " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("				<div class=\"bg-white rounded-xl shadow-lg shadow-md hover:shadow-xl transition-all duration-300 overflow-hidden\">");
            vecAllLine.push_back("                  <div class=\"risk-card-header bg-tt" + strTemp + "/10 px-6 py-4 cursor-pointer flex justify-between items-center\" "
                                 "onclick=\"toggleRiskCard('" + strNameIndex + "')\">\n"
                                 "                      <div class=\"flex items-center\">\n"
                                 "                          <div class=\"w-10 h-10 rounded-full bg-tt" + strTemp + "/20 flex items-center justify-center mr-3\">\n"
                                 "                              <i class=\"fa fa-exclamation-circle text-tt" + strTemp + " text-xl\"></i>\n"
                                 "                          </div>\n"
                                 "                          <h3 class=\"text-lg font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + "\">" + vecAllName.at(i)
                                 + "（" + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "万元）风险</h3>\n"
                                 "                      </div>\n"
                                 "                      <i class=\"fa fa-chevron-down text-gray-500 transition-transform duration-300\" id=\"" + strNameIndex + "-icon\"></i>\n"
                                 "                  </div>\n"
                                 "                  <div class=\"risk-card-content hidden px-6 py-4\" id=\"" + strNameIndex + "-content\">\n"
                                 "                      <div class=\"grid grid-cols-1 md:grid-cols-2 gap-6\">");
            if (etheme == etheme_dark)
                vecAllLine.push_back("                          <div class=\"p-4 rounded-lg\" style=\"background: linear-gradient(to right, #293441, #293441);\">");
            else
                vecAllLine.push_back("                          <div class=\"bg-gray-50 p-4 rounded-lg\">");
            vecAllLine.push_back("                              <h4 class=\"font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"200":"700") + " mb-3 flex items-center\">\n"
                                 "                                  <i class=\"fa fa-exclamation-circle text-amber-" + (QString)((etheme==etheme_dark)?"100":"500")
                                 + " mr-2\"></i>主要风险点\n"
                                 "                              </h4>\n"
                                 "                                  <ul style=\"font-size: 0.95rem;\" class=\"list-disc pl-5 space-y-2 text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + "\">");
            QStringList lstFX, lstYD;
            swtjzb.GetWL_FX(cwbb, vecAllName.at(i), vecAllData.at(i), lstFX, lstYD, ehy, eqylx);
            for (QString str : lstFX)
            {
                vecAllLine.push_back("                                        <li>" + str + "</li>");
            }
            vecAllLine.push_back("                                </ul>\n"
                                 "                            </div>");
            if (etheme == etheme_dark)
                vecAllLine.push_back("                          <div class=\"p-4 rounded-lg\" style=\"background: linear-gradient(to right, #293441, #293441);\">");
            else
                vecAllLine.push_back("                          <div class=\"bg-gray-50 p-4 rounded-lg\">");
            vecAllLine.push_back("                                <h4 class=\"font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"200":"700") + " mb-3 flex items-center\">\n"
                                 "                                    <i class=\"fa fa-check-circle text-green-500 mr-2\"></i>应对措施\n"
                                 "                                </h4>\n"
                                 "                                    <ul style=\"font-size: 0.95rem;\" class=\"list-disc pl-5 space-y-2 text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + "\">");
            for (QString str : lstYD)
            {
                vecAllLine.push_back("                                        <li>" + str + "</li>");
            }
            vecAllLine.push_back("                                </ul>\n"
                                 "                            </div>\n"
                                 "                        </div>\n"
                                 "                    </div>\n"
                                 "                </div>");
        }
        vecAllLine.push_back("            </div>");

        vecAllScript.push_back("	<script>\n"
                               "    function toggleRiskCard(id) {{\n"
                               "        const content = document.getElementById(`${{id}}-content`);\n"
                               "        const icon = document.getElementById(`${{id}}-icon`);\n"
                               "        content.classList.toggle('hidden');\n"
                               "        icon.classList.toggle('rotate-180');}}\n"
                               "    document.addEventListener('DOMContentLoaded', function() {{toggleRiskCard('wlfxzb-1');}});\n"
                               "    </script>");
    }
    else
    {
        vecAllLine.push_back("            <h2 class=\"text-2xl font-bold mb-6 text-gray-" + (QString)((etheme==etheme_dark)?"100":"800") + " pb-6 gradient-underline\">\n"
                             "                <i class=\"fa fa-exclamation-triangle text-warning mr-2\"></i>税务风险分析\n"
                             "            </h2>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"rounded-xl shadow-md overflow-hidden card-shadow p-4 space-y-6\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"rounded-xl shadow-md overflow-hidden card-shadow p-4 space-y-6\""
                                 " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-white rounded-xl shadow-md overflow-hidden card-shadow p-4 space-y-6\">");
        vecAllLine.push_back("                <div class=\"overflow-hidden\">\n"
                             "                    <table class=\"w-full text-left border-collapse\">\n"
                             "                        <thead>\n"
                             "                            <tr class=\"bg-gray-50\">\n"
                             "                                <th class=\"px-6 py-4 text-tt12 font-semibold border-b-2 border-tt7\">科目名称</th>\n"
                             "                                <th class=\"px-6 py-4 text-tt12 font-semibold border-b-2 border-tt7\">金额(万元)</th>\n"
                             "                                <th class=\"px-6 py-4 text-tt12 font-semibold border-b-2 border-tt7\">主要风险点</th>\n"
                             "                                <th class=\"px-6 py-4 text-tt12 font-semibold border-b-2 border-tt7\">应对措施</th>\n"
                             "                            </tr>\n"
                             "                        </thead>\n"
                             "                        <tbody>");
        for (int i=0; i<vecAllName.size(); ++i)
        {
            strTemp.sprintf("%d", vecUseIndex.at(i));
            if (etheme == etheme_dark)
                vecAllLine.push_back("                            <tr class=\"custom-hover transition-colors\">");
            else
                vecAllLine.push_back("                            <tr class=\"hover:bg-gray-50 transition-colors\">");
            vecAllLine.push_back("                                <td class=\"px-6 py-4 font-medium text-tt" + strTemp
                                 + "\" style=\"border-bottom: 1px solid #83afda;\">" + vecAllName.at(i) + "</td>\n"
                                 "                                <td class=\"px-6 py-4 font-medium text-tt" + strTemp + "\" style=\"border-bottom: 1px solid #83afda;\">"
                                 + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "</td>\n"
                                 "                                <td class=\"px-6 py-4\" style=\"border-bottom: 1px solid #83afda;\">\n"
                                 "                                    <ul style=\"font-size: 0.95rem;\" class=\"list-disc pl-5 space-y-1 text-gray-"
                                 + (QString)((etheme==etheme_dark)?"300":"600") + "\">");
            QStringList lstFX, lstYD;
            swtjzb.GetWL_FX(cwbb, vecAllName.at(i), vecAllData.at(i), lstFX, lstYD, ehy, eqylx);
            for (QString str : lstFX)
            {
                vecAllLine.push_back("                                        <li>" + str + "</li>");
            }
            vecAllLine.push_back("                                    </ul>\n"
                                 "                                </td>\n"
                                 "                                <td class=\"px-6 py-4\" style=\"border-bottom: 1px solid #83afda;\">\n"
                                 "                                    <ul style=\"font-size: 0.95rem;\" class=\"list-disc pl-5 space-y-1 text-gray-"
                                 + (QString)((etheme==etheme_dark)?"300":"600") + "\">");
            for (QString str : lstYD)
            {
                vecAllLine.push_back("                                        <li>" + str + "</li>");
            }
            vecAllLine.push_back("                                    </ul>\n"
                                 "                                </td>\n"
                                 "                            </tr>");
        }
        vecAllLine.push_back("                        </tbody>\n"
                             "                    </table>\n"
                             "                </div>\n"
                             "            </div>");
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetWL_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\" style=\"margin-top: 30px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\" style=\"margin-top: 30px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\" style=\"margin-top: 30px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    static int s_intTX_wl = CWTJ_Base::GetRandomInt(1);
    int nTXTypeCount = 0;
    if (!bHaveNegative) // 没有负数，可以用3维柱状图、柱状图、折线图
        nTXTypeCount = 3;
    else // 有负数，可以用柱状图、折线图
        nTXTypeCount = 2;
    ++s_intTX_wl;
    if (s_intTX_wl >= nTXTypeCount)
        s_intTX_wl = 0;

    QString strLine;
    if (s_intTX_wl != 0)
    {
        strLine = "    wlfx_categories = [";
        for (QString str : vecAllName)
        {
            strLine += "\"" + str + "\", ";
        }
        strLine += "]";
        vecAllChart.push_back(strLine);

        strLine = "    wlfx_data = [";
        for (int i=0; i<vecAllData.size(); ++i)
        {
            strLine += CWTJ_Base::GetStrDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + ", ";
        }
        strLine += "]";
        vecAllChart.push_back(strLine);
    }
    else
    {
        strLine = "    wlfx_categories = [";
        for (int i=vecAllName.size()-1; i>=0; --i)
        {
            strLine += "\"" + vecAllName.at(i) + "\", ";
        }
        strLine += "]";
        vecAllChart.push_back(strLine);

        strLine = "    wlfx_data = [";
        for (int i=vecAllData.size()-1; i>=0; --i)
        {
            strLine += CWTJ_Base::GetStrDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + ", ";
        }
        strLine += "]";
        vecAllChart.push_back(strLine);
    }

    strLine = "    color_mapping_wlfx = JsCode(\"function(params) { return [";
    for (int i=vecUseIndex.size()-1; i>=0; --i)
    {
        strLine += "'" + lstColor.at(vecUseIndex.at(i)-1) + "', ";
    }
    strLine = strLine.left(strLine.length()-2);
    strLine += "][params.dataIndex];}\")";
    vecAllChart.push_back(strLine);

    strLine = "    wlfx_3d_data = [";
    for (int i=0; i<vecAllData.size(); ++i)
    {
        strTemp.sprintf("%d", i);
        strLine += "[" + strTemp + ", 0, " + CWTJ_Base::GetStrDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "], ";
    }
    strLine += "]";
    vecAllChart.push_back(strLine);

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    switch (s_intTX_wl)
    {
    case 0: // 柱状图
        vecAllChart.push_back("    wlfx_COLOR = \"" + strColor1 + "\"");
        vecAllChart.push_back("    wlfx_bar = (");
        vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add_xaxis(wlfx_categories)");
        vecAllChart.push_back("        .add_yaxis(\"\", wlfx_data, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=color_mapping_wlfx), label_opts=opts.LabelOpts(position='right', "
                              "distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45).reversal_axis()");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关往来科目汇总\", pos_left=\"43%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
        vecAllChart.push_back("    wlfx_html = wlfx_bar.render_embed()");
        vecAllChart.push_back("");
        break;
    case 1: // 折线图
        vecAllChart.push_back("    wlfx_line = (");
        vecAllChart.push_back("        Line(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add_xaxis(wlfx_categories)");
        vecAllChart.push_back("        .add_yaxis(\"\", wlfx_data, color=\""
                              + strColor1 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                              + "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关往来科目汇总\", pos_left=\"43%\", pos_top=\"1%\",), "
                              "tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"5%\"),toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    wlfx_html = wlfx_line.render_embed()");
        vecAllChart.push_back("");
        break;
    case 2: // 3D柱状图
    {
        vector<double> vecNumbers;
        vecNumbers.push_back(bYuan?dyszk_qm/10000.0f:dyszk_qm);
        vecNumbers.push_back(bYuan?dyspj_qm/10000.0f:dyspj_qm);
        vecNumbers.push_back(bYuan?dyufzk_qm/10000.0f:dyufzk_qm);
        vecNumbers.push_back(bYuan?dqtysk_qm/10000.0f:dqtysk_qm);
        vecNumbers.push_back(bYuan?dyfzk_qm/10000.0f:dyfzk_qm);
        vecNumbers.push_back(bYuan?dyfpj_qm/10000.0f:dyfpj_qm);
        vecNumbers.push_back(bYuan?dyuszk_qm/10000.0f:dyuszk_qm);
        vecNumbers.push_back(bYuan?dqtyfk_qm/10000.0f:dqtyfk_qm);
        vecNumbers.push_back(bYuan?dhtfz_qm/10000.0f:dhtfz_qm);
        double max_val = *std::max_element(vecNumbers.begin(), vecNumbers.end());
        int n_max_val  = static_cast<int>(std::ceil(max_val / 100.0)) * 100;

        QString strTipColor;
        if (etheme == etheme_dark)
            strTipColor = "#fff";
        else
            strTipColor = "#333";

        vecAllChart.push_back("    bar3d_wlfx_periods = [\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "金额\", ]");
        vecAllChart.push_back("    bar3d_wlfx = (");
        vecAllChart.push_back("        Bar3D(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add(series_name=\"\", data=wlfx_3d_data,");
        vecAllChart.push_back("            xaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=wlfx_categories),");
        vecAllChart.push_back("            yaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=bar3d_wlfx_periods),");
        vecAllChart.push_back("            zaxis3d_opts=opts.Axis3DOpts(type_=\"value\"),");
        vecAllChart.push_back("            grid3d_opts=opts.Grid3DOpts(width=220, height=90, depth=80),");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(opacity=1, border_width=0.0, border_color=\"rgba(255, 255, 255, 1)\"),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, position=\"top\",");
        vecAllChart.push_back("                formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '\\\\n' + period + '\\\\n' + params.data[2] + '万元';}\"\"\" % (str(wlfx_categories), "
                              "str(bar3d_wlfx_periods))),");
        vecAllChart.push_back("				   color=\"" + strTipColor + "\", font_size=14,),)");
        vecAllChart.push_back("        .set_series_opts(viewControl={\"alpha\":2, \"beta\":60, \"distance\":80})");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关往来科目汇总\", pos_left=\"43%\", pos_top=\"1%\",),");
        strTemp.sprintf("%d", n_max_val);
        vecAllChart.push_back("            visualmap_opts=opts.VisualMapOpts(max_=" + strTemp + ",");
        vecAllChart.push_back("                range_color=[\"#313695\", \"#4575b4\", \"#74add1\", \"#abd9e9\", \"#e0f3f8\", \"#ffffbf\", \"#fee090\", "
                              "\"#fdae61\", \"#f46d43\", \"#d73027\", \"#a50026\",],),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; "
                              "var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '万元';}\"\"\" % (str(wlfx_categories), "
                              "str(bar3d_wlfx_periods)))),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    wlfx_html = bar3d_wlfx.render_embed()");
        vecAllChart.push_back("");
    }
        break;
    default:
        break;
    }

    return true;
}

bool HistoricalTaxSource::GetSRCBFY_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString>& vecAllScript, QString &strError,
                              ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    SWTJ_ZB swtjzb;
    vector<ENUM_CWBB_SRCB_SWFX> vecZB;
    if (!swtjzb.GetSRCB_FXZB(cwbb, vecZB, ehy) || vecZB.size()!=2)
    {
        vecAllLine.push_back("        <div class=\"section\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
        else
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
        vecAllLine.push_back("                <i class=\"fa fa-tasks text-primary mr-3\"></i>收入、成本、费用相关税务风险分析");
        vecAllLine.push_back("            </h1>");
        vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">暂未发现风险，表现良好，无需分析</p>");
        vecAllLine.push_back("        </div>");
        vecAllLine.push_back("");

        return true;
    }

    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-tasks text-primary mr-3\"></i>收入、成本、费用相关税务风险分析");
    vecAllLine.push_back("            </h1>");

    int nColor = 0;
    QString strTemp, strValue, strLine;
    bool bYuan = (cwbb.lrb.strDW=="元");
    if (!cwbb.lrb.bSQIsBNLJ && cwbb.lrb.dyysr_bq!=0.0f && cwbb.lrb.dyysr_sq!=0.0f && cwbb.lrb.dyycb_bq!=0.0f && cwbb.lrb.dyycb_sq!=0.0f)
    {
        nColor = CWTJ_Base::GetRandomInt(9);
        ++nColor;
        strTemp.sprintf("tt%d", nColor);
        vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-3 gap-4 mb-6\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\""
                                 " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
        else
            vecAllLine.push_back("                <div class=\"bg-white p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\">");
        vecAllLine.push_back("                    <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">营业收入变动率</p>\n"
                             "                    <p class=\"text-2xl font-bold text-" + strTemp + " mt-1\">"
                             + CWTJ_Base::GetChangeBFB(cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq) + "</p>\n"
                             "                    <p class=\"text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mt-2\">"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + ": "
                             + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq) + "万元 → "
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + ": " + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq) + "万元</p>\n"
                             "                </div>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\""
                                 " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
        else
            vecAllLine.push_back("                <div class=\"bg-white p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\">");
        vecAllLine.push_back("                    <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">营业成本变动率</p>\n"
                             "                    <p class=\"text-2xl font-bold text-" + strTemp + " mt-1\">"
                             + CWTJ_Base::GetChangeBFB(cwbb.lrb.dyycb_bq, cwbb.lrb.dyycb_sq) + "</p>\n"
                             "                    <p class=\"text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mt-2\">"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + ": "
                             + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq) + "万元 → "
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + ": " + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq) + "万元</p>\n"
                             "                </div>");
        strValue = CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq/cwbb.lrb.dyysr_bq-cwbb.lrb.dyycb_sq/cwbb.lrb.dyysr_sq, 1.0f);
        if (cwbb.lrb.dyycb_bq/cwbb.lrb.dyysr_bq > cwbb.lrb.dyycb_sq/cwbb.lrb.dyysr_sq)
            strValue = "+" + strValue;
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\""
                                 " style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
        else
            vecAllLine.push_back("                <div class=\"bg-white p-4 rounded-lg card-shadow stat-card border-l-4 border-" + strTemp + "\">");
        vecAllLine.push_back("                    <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"500") + " font-medium\">"
                             + (CWTJ_Base::GetRandomInt(1)==0?"收入":"营业") + "成本率变化(营业成本÷营业收入)</p>\n"
                             "                    <p class=\"text-2xl font-bold text-" + strTemp + " mt-1\">"
                             + strValue + "</p>\n"
                             "                    <p class=\"text-xs text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mt-2\">"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + ": "
                             + CWTJ_Base::GetBFB(cwbb.lrb.dyycb_sq, cwbb.lrb.dyysr_sq) + " → " + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + ": "
                             + CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq, cwbb.lrb.dyysr_bq) + "</p>\n"
                             "                </div>");
        vecAllLine.push_back("            </div>");
    }

    double dyysr  = 0.0f;
    double dyycb  = 0.0f;
    double dsdsfy = 0.0f;
    double dxsfy  = 0.0f;
    double dglfy  = 0.0f;
    double dcwfy  = 0.0f;
    double dyffy  = 0.0f;
    double dywzdf = 0.0f;
    double dsjjfj = 0.0f;
    double dyywzc = 0.0f;
    double dlxsr  = 0.0f;
    double djlr   = 0.0f;
    double dyylr  = 0.0f;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        dyysr  = cwbb.lrb.dyysr_sq;
        dyycb  = cwbb.lrb.dyycb_sq;
        dsdsfy = cwbb.lrb.dsdsfy_sq;
        dxsfy  = cwbb.lrb.dxsfy_sq;
        dglfy  = cwbb.lrb.dglfy_sq;
        dcwfy  = cwbb.lrb.dcwfy_sq;
        dyffy  = cwbb.lrb.dyffy_sq;
        dywzdf = cwbb.lrb.dywzdf_sq;
        dsjjfj = cwbb.lrb.dsjjfj_sq;
        dyywzc = cwbb.lrb.dyywzc_sq;
        dlxsr  = cwbb.lrb.dlxsr_sq;
        djlr   = cwbb.lrb.djlr_sq;
        dyylr  = cwbb.lrb.dyylr_sq;
    }
    else
    {
        dyysr  = cwbb.lrb.dyysr_bq;
        dyycb  = cwbb.lrb.dyycb_bq;
        dsdsfy = cwbb.lrb.dsdsfy_bq;
        dxsfy  = cwbb.lrb.dxsfy_bq;
        dglfy  = cwbb.lrb.dglfy_bq;
        dcwfy  = cwbb.lrb.dcwfy_bq;
        dyffy  = cwbb.lrb.dyffy_bq;
        dywzdf = cwbb.lrb.dywzdf_bq;
        dsjjfj = cwbb.lrb.dsjjfj_bq;
        dyywzc = cwbb.lrb.dyywzc_bq;
        dlxsr  = cwbb.lrb.dlxsr_bq;
        djlr   = cwbb.lrb.djlr_bq;
        dyylr  = cwbb.lrb.dyylr_bq;
    }

    vector<QStringList> vecTContent;
    QStringList lstTable;
    vector<QString> vecSRCBTable, vecFYTable;

    lstTable.clear();
    vecTContent.clear();

    lstTable.append("项目");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "金额（万元）");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "金额（万元）");
        lstTable.append("变动率");
    }
    vecTContent.push_back(lstTable);
    lstTable.clear();

    lstTable.push_back("营业收入");
    lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq));
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq));
        if (cwbb.lrb.dyysr_sq != 0.0f)
            lstTable.push_back(CWTJ_Base::GetChangeBFB(cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq));
        else
            lstTable.push_back("--");
    }
    vecTContent.push_back(lstTable);
    lstTable.clear();

    lstTable.push_back("营业成本");
    lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq));
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq));
        if (cwbb.lrb.dyycb_sq != 0.0f)
            lstTable.push_back(CWTJ_Base::GetChangeBFB(cwbb.lrb.dyycb_bq, cwbb.lrb.dyycb_sq));
        else
            lstTable.push_back("--");
    }
    vecTContent.push_back(lstTable);
    lstTable.clear();

    lstTable.push_back("收入成本率");
    if (cwbb.lrb.dyysr_sq != 0.0f)
        lstTable.push_back(CWTJ_Base::GetBFB(cwbb.lrb.dyycb_sq/cwbb.lrb.dyysr_sq, 1.0f));
    else
        lstTable.push_back("--");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        if (cwbb.lrb.dyysr_bq != 0.0f)
            lstTable.push_back(CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq/cwbb.lrb.dyysr_bq, 1.0f));
        else
            lstTable.push_back("--");
        if (cwbb.lrb.dyysr_sq!=0.0f && cwbb.lrb.dyysr_bq!=0.0f)
        {
            strValue = CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq/cwbb.lrb.dyysr_bq-cwbb.lrb.dyycb_sq/cwbb.lrb.dyysr_sq, 1.0f);
            if (cwbb.lrb.dyycb_bq/cwbb.lrb.dyysr_bq > cwbb.lrb.dyycb_sq/cwbb.lrb.dyysr_sq)
                strValue = "+" + strValue;
        }
        else
            strValue = "--";
        lstTable.push_back(strValue);
    }
    vecTContent.push_back(lstTable);
    lstTable.clear();

    if (vecZB.at(0) == esrcb_swfx_jlrxj)
    {
        lstTable.push_back("净利润");
        lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_sq/10000.0f:cwbb.lrb.djlr_sq));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq));
            if (cwbb.lrb.djlr_sq != 0.0f)
                lstTable.push_back(CWTJ_Base::GetChangeBFB(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq));
            else
                lstTable.push_back("--");
        }
    }
    else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
    {
        lstTable.push_back("营业利润");
        lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyylr_sq/10000.0f:cwbb.lrb.dyylr_sq));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dyylr_bq/10000.0f:cwbb.lrb.dyylr_bq));
            if (cwbb.lrb.dyylr_sq != 0.0f)
                lstTable.push_back(CWTJ_Base::GetChangeBFB(cwbb.lrb.dyylr_bq, cwbb.lrb.dyylr_sq));
            else
                lstTable.push_back("--");
        }
    }
    else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
    {
        lstTable.push_back("所得税费用");
        lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq));
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq));
            if (cwbb.lrb.dsdsfy_sq != 0.0f)
                lstTable.push_back(CWTJ_Base::GetChangeBFB(cwbb.lrb.dsdsfy_bq, cwbb.lrb.dsdsfy_sq));
            else
                lstTable.push_back("--");
        }
    }
    if (!lstTable.empty())
        vecTContent.push_back(lstTable);
    lstTable.clear();

    set<int> setHighLight;
    if (!cwbb.lrb.bSQIsBNLJ)
        setHighLight.insert(4);
    vecSRCBTable = CWTJ_Base::GetRightTableHtml("", vecTContent, setHighLight, etheme);

    lstTable.clear();
    vecTContent.clear();

    QStringList lstLabels, lstSQBQName, lstData;
    lstLabels.clear();
    QString strBFB, strData, strSQData;
    lstTable.append("项目");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "金额（万元）");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "金额（万元）");
        lstTable.append("变动率");
    }
    if (dyysr != 0.0f)
        lstTable.append("占收入比");
    vecTContent.push_back(lstTable);
    int nTemp = lstTable.count();
    lstTable.clear();

    double dMin   = 100000000.0f;
    bool bMinIsSQ = false;
    int nMaxInBQ  = 0;
    int nMaxInSQ  = 0;
    if (dxsfy != 0.0f)
    {
        GetWL_Data("销售费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dxsfy, cwbb.lrb.dxsfy_sq, cwbb.lrb.dxsfy_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if (dglfy != 0.0f)
    {
        GetWL_Data("管理费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dglfy, cwbb.lrb.dglfy_sq, cwbb.lrb.dglfy_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if (dcwfy != 0.0f)
    {
        GetWL_Data("财务费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dcwfy, cwbb.lrb.dcwfy_sq, cwbb.lrb.dcwfy_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if (dyffy != 0.0f)
    {
        GetWL_Data("研发费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dyffy, cwbb.lrb.dyffy_sq, cwbb.lrb.dyffy_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if ((vecZB.at(1)==esrcb_swfx_glfycyysr_ywzdfnot0 || vecZB.at(1)==esrcb_swfx_xsandglfycyysr_ywzdfnot0 || vecZB.at(1)==esrcb_swfx_ywzdfgg) && dywzdf!=0.0f)
    {
        GetWL_Data("业务招待费", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dywzdf, cwbb.lrb.dywzdf_sq, cwbb.lrb.dywzdf_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if (vecZB.at(1)==esrcb_swfx_sjjfjnot0 && dsjjfj!=0.0f)
    {
        GetWL_Data("税金及附加", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dsjjfj, cwbb.lrb.dsjjfj_sq, cwbb.lrb.dsjjfj_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if (vecZB.at(1)==esrcb_swfx_yywzcnot0 && dyywzc!=0.0f)
    {
        GetWL_Data("营业外支出", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dyywzc, cwbb.lrb.dyywzc_sq, cwbb.lrb.dyywzc_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    if (vecZB.at(1)==esrcb_swfx_lxsrnot0 && dlxsr!=0.0f)
    {
        GetWL_Data("利息收入", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dlxsr, cwbb.lrb.dlxsr_sq, cwbb.lrb.dlxsr_bq,
                   bMinIsSQ, dMin, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTContent, strBFB);
    }

    setHighLight.clear();
    if (nTemp > 2)
        setHighLight.insert(nTemp);
    vecFYTable = CWTJ_Base::GetRightTableHtml("", vecTContent, setHighLight, etheme);

    set<ENUM_CWBB_SRCB_SWFX> setFYZB;
    setFYZB.insert(esrcb_swfx_xsfyyczz);
    setFYZB.insert(esrcb_swfx_glfyyczz);
    setFYZB.insert(esrcb_swfx_xsandglfyyczz);
    setFYZB.insert(esrcb_swfx_cwfyfs);
    setFYZB.insert(esrcb_swfx_xsfyzz);
    setFYZB.insert(esrcb_swfx_glfyzz);
    int nTXCount = 1;
    if (dxsfy>=0.0f && dglfy>=0.0f && dcwfy>=0.0f && dyffy>=0.0f
            && (((vecZB.at(1)==esrcb_swfx_glfycyysr_ywzdfnot0||vecZB.at(1)==esrcb_swfx_xsandglfycyysr_ywzdfnot0 || vecZB.at(1)==esrcb_swfx_ywzdfgg)&&dywzdf>=0.0f)||(vecZB.at(1)!=esrcb_swfx_glfycyysr_ywzdfnot0&&vecZB.at(1)!=esrcb_swfx_xsandglfycyysr_ywzdfnot0&&vecZB.at(1)!=esrcb_swfx_ywzdfgg))
            && ((vecZB.at(1)==esrcb_swfx_sjjfjnot0&&dsjjfj>=0.0f)||vecZB.at(1)!=esrcb_swfx_sjjfjnot0)
            && ((vecZB.at(1)==esrcb_swfx_yywzcnot0&&dyywzc>=0.0f)||vecZB.at(1)!=esrcb_swfx_yywzcnot0)
            && ((vecZB.at(1)==esrcb_swfx_lxsrnot0&&dlxsr>=0.0f)||vecZB.at(1)!=esrcb_swfx_lxsrnot0)
            && setFYZB.find(vecZB.at(1))==setFYZB.end() && dyysr!=0.0f) // 可以使用自绘制的样式，要排除营业收入为0的情况吗？？？其实不用排除，后面都有判断
    {
        nTXCount = 2; // 才有可能为1
    }

    static int s_intTX_srcbfy = 0;
    ++s_intTX_srcbfy;
    if (s_intTX_srcbfy >= nTXCount)
        s_intTX_srcbfy = 0;
    if (s_intTX_srcbfy == 1)
    {
        if (nColor == 0)
        {
            nColor = CWTJ_Base::GetRandomInt(9);
            ++nColor;
        }
        strTemp.sprintf("tt%d", nColor);
        //vecAllLine.push_back("        <section class=\"bg-white rounded-lg p-5 mb-6 card-shadow card-hover\">");
        vecAllLine.push_back("            <div class=\"gradient-underline\" style=\"padding-bottom: 13px; display: inline-block;\">");
        vecAllLine.push_back("                <h2 class=\"text-xl font-bold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + "\" style=\"margin-bottom: 0;\">"
                             + swtjzb.GetSRCB_Title(vecZB.at(0)) + "</h2>\n"
                             "            </div>");
        vecAllLine.push_back("            <div class=\"mb-5\">\n"
                             "                <p class=\"text-base text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mb-3 flex items-start\">\n"
                             "                    <i class=\"fa fa-exclamation-triangle text-" + strTemp + " mr-2 mt-0.5\"></i>\n"
                             "                    <span>" + swtjzb.GetSRCB_SubTitle(cwbb, vecZB.at(0), ehy) + "</span>\n"
                             "                </p>");
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">\n"
                             "                    <div class=\"flex flex-col h-full\">\n"
                             "                        <div class=\"p-3 rounded h-72 flex-grow\">\n"
                             "                            <canvas id=\"SRCBFY_bar\"></canvas>\n"
                             "                        </div>\n"
                             "                    </div>");


        for (QString str : vecSRCBTable)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");

        GetSRCBFY_HC(cwbb, vecZB.at(0), true, vecAllLine, etheme, eqylx);
#if 0
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"p-4 rounded mb-3\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"p-4 rounded mb-3\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-light p-4 rounded mb-3\">");
        vecAllLine.push_back("                <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " font-semibold mb-3 flex items-center\">\n"
                             "                    <i class=\"fa fa-search text-primary mr-2\"></i>需核查事项\n"
                             "                </h3>\n"
                             "                <ul class=\"space-y-2 text-sm\">\n");
        QStringList lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, vecZB.at(0), eqylx);
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                    <li class=\"flex\">\n"
                                 "                        <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">"
                                 + strTemp + "</span>\n"
                                 "                        <p>" + lstHCSX.at(i) + "</p>\n"
                                 "                    </li>");
        }
        vecAllLine.push_back("                </ul>\n"
                             "            </div>");
#endif

        QStringList lstSRCBLabels;
        lstSRCBLabels.append("营业收入");
        lstSRCBLabels.append("营业成本");
        if (vecZB.at(0) == esrcb_swfx_jlrxj)
            lstSRCBLabels.append("净利润");
        else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
            lstSRCBLabels.append("营业利润");
        else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
            lstSRCBLabels.append("所得税费用");
        lstSQBQName.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName));
        strTemp = CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq);
        strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq);
        if (vecZB.at(0) == esrcb_swfx_jlrxj)
            strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.djlr_sq/10000.0f:cwbb.lrb.djlr_sq);
        else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
            strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyylr_sq/10000.0f:cwbb.lrb.dyylr_sq);
        else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
            strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq);
        lstData.append(strTemp);
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            lstSQBQName.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName));
            strTemp = CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq);
            strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq);
            if (vecZB.at(0) == esrcb_swfx_jlrxj)
                strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq);
            else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
                strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyylr_bq/10000.0f:cwbb.lrb.dyylr_bq);
            else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
                strTemp += ", " + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq);
            lstData.append(strTemp);
        }
        vector<QString> vecSrcipt;
        vecSrcipt = CWTJ_Base::GetBarScript("SRCBFY_bar", lstSRCBLabels, lstSQBQName, lstData, etheme);
        for (QString str : vecSrcipt)
        {
            vecAllScript.push_back(str);
        }

        strTemp.sprintf("tt%d", nColor);
        vecAllLine.push_back("            <div class=\"gradient-underline\" style=\"padding-bottom: 13px; display: inline-block;\">");
        vecAllLine.push_back("                <h2 class=\"text-xl font-bold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + "\" style=\"margin-bottom: 0;\">"
                             + swtjzb.GetSRCB_Title(vecZB.at(1)) + "</h2>\n"
                             "            </div>");
        vecAllLine.push_back("            <div class=\"mb-5\">\n"
                             "                <p class=\"text-base text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mb-3 flex items-start\">\n"
                             "                    <i class=\"fa fa-exclamation-triangle text-" + strTemp + " mr-2 mt-0.5\"></i>\n"
                             "                    <span>" + swtjzb.GetSRCB_SubTitle(cwbb, vecZB.at(1), ehy) + "</span>\n"
                             "                </p>");
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">\n"
                             "                    <div class=\"flex flex-col h-full\">\n"
                             "                        <div class=\"p-3 rounded h-72 flex-grow\">\n"
                             "                            <canvas id=\"SRCBFY_pie\"></canvas>\n"
                             "                        </div>\n"
                             "                    </div>");


        for (QString str : vecFYTable)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");

        GetSRCBFY_HC(cwbb, vecZB.at(1), true, vecAllLine, etheme, eqylx, true);
#if 0
        // 从这个地方开始
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"p-4 rounded mb-2\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"p-4 rounded mb-2\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-light p-4 rounded mb-2\">");
        vecAllLine.push_back("                <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " font-semibold mb-3 flex items-center\">\n"
                             "                    <i class=\"fa fa-search text-primary mr-2\"></i>需核查事项\n"
                             "                </h3>\n"
                             "                <ul class=\"space-y-2 text-sm\">\n");
        lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, vecZB.at(1), eqylx);
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                    <li class=\"flex\">\n"
                                 "                        <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">"
                                 + strTemp + "</span>\n"
                                 "                        <p>" + lstHCSX.at(i) + "</p>\n"
                                 "                    </li>");
        }
        vecAllLine.push_back("                </ul>\n"
                             "            </div>");
        // 一直到这里
#endif

        if (strBFB.right(2) == ", ")
            strBFB = strBFB.left(strBFB.length()-2);
        if (strData.right(2) == ", ")
            strData = strData.left(strData.length()-2);
        vecSrcipt = CWTJ_Base::GetPieScript("SRCBFY_pie", CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName)+"相关费用情况", lstLabels, strBFB, strData, etheme);
        for (QString str : vecSrcipt)
        {
            vecAllScript.push_back(str);
        }
    }
    else
    {
        strLine = "    srcbfx_categories = [\"营业收入\", \"营业成本\"";
        strTemp = "    srcbfx_data_sq = [";
        strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq) + ", ";
        strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq) + ", ";
        if (vecZB.at(0) == esrcb_swfx_jlrxj)
        {
            strLine += ", \"净利润\", ";
            strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.djlr_sq/10000.0f:cwbb.lrb.djlr_sq) + ", ";
        }
        else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
        {
            strLine += ", \"营业利润\", ";
            strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyylr_sq/10000.0f:cwbb.lrb.dyylr_sq) + ", ";
        }
        else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
        {
            strLine += ", \"所得税费用\", ";
            strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq) + ", ";
        }
        strLine += "]";
        strTemp += "]";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back(strTemp);

        if (!cwbb.lrb.bSQIsBNLJ)
        {
            strTemp = "    srcbfx_data_bq = [";
            strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq) + ", ";
            strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq) + ", ";
            if (vecZB.at(0) == esrcb_swfx_jlrxj)
            {
                //strLine += ", \"净利润\", ";
                strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq) + ", ";
            }
            else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
            {
                //strLine += ", \"营业利润\", ";
                strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyylr_bq/10000.0f:cwbb.lrb.dyylr_bq) + ", ";
            }
            else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
            {
                //strLine += ", \"所得税费用\", ";
                strTemp += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq) + ", ";
            }
            strTemp += "]";
            vecAllChart.push_back(strTemp);
        }

        QString strColor1, strColor2, strColor3, strColor4;
        CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
        vecAllChart.push_back("    srcbfx_COLOR_sq = \"" + strColor1 + "\"");
        vecAllChart.push_back("    srcbfx_COLOR_bq = \"" + strColor2 + "\"");
        vecAllChart.push_back("    srcbfx_bar = (");
        vecAllChart.push_back("	   Bar()");
        vecAllChart.push_back("        .add_xaxis(srcbfx_categories)");
        vecAllChart.push_back("        .add_yaxis(\"\", srcbfx_data_sq, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=srcbfx_COLOR_sq), label_opts=opts.LabelOpts(position='top', distance=2, "
                              "font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                              + "\\\\n' + params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            vecAllChart.push_back("        .add_yaxis(\"\", srcbfx_data_bq, ");
            vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=srcbfx_COLOR_bq), label_opts=opts.LabelOpts(position='top', distance=2, "
                                  "font_size=14, font_weight=\"bold\",");
            vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName)
                                  + "\\\\n' + params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
        }
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"收入成本相关数据\", pos_left=\"18%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");

        strLine = "    srcbfx_fy_categories = [";
        for (int i=0; i<lstLabels.count(); ++i)
        {
            strLine += "\"" + lstLabels.at(i) + "\", ";
        }
        strLine += "]";
        vecAllChart.push_back(strLine);
        strLine = "    srcbfx_fy_data = [" + strData + "]";
        vecAllChart.push_back(strLine);
        if (!cwbb.lrb.bSQIsBNLJ)
            vecAllChart.push_back("    srcbfx_fy_data_sq = [" + strSQData + "]");

        vecAllChart.push_back("    srcbfx_line = (");
        vecAllChart.push_back("        Line()");
        vecAllChart.push_back("        .add_xaxis(srcbfx_fy_categories)");
        if (cwbb.lrb.bSQIsBNLJ || (!cwbb.lrb.bSQIsBNLJ&&(nMaxInBQ>nMaxInSQ||((nMaxInBQ==nMaxInSQ)&&bMinIsSQ))))
            strTemp = "top";
        else
            strTemp = "bottom";
        vecAllChart.push_back("        .add_yaxis(\"" + (cwbb.lrb.bSQIsBNLJ?CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName):CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName))
                              + "\", srcbfx_fy_data, color=\""
                              + strColor1 + "\", label_opts=opts.LabelOpts(position='" + strTemp + "', distance=3, font_size=13, font_weight=\"bold\", "
                                            "formatter=JsCode(\"function(params) {return '"
                              + (cwbb.lrb.bSQIsBNLJ?CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName):CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName))
                              + "\\\\n' + params.value + '万';}\")),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            if (nMaxInBQ>nMaxInSQ || (nMaxInBQ==nMaxInSQ&&bMinIsSQ))
                strTemp = "bottom";
            else
                strTemp = "top";
            vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                                  + "\", srcbfx_fy_data_sq, color=\""
                                  + strColor2 + "\", label_opts=opts.LabelOpts(position='" + strTemp + "', distance=3, font_size=13, font_weight=\"bold\", "
                                                "formatter=JsCode(\"function(params) {return '"
                                  + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                                  + "\\\\n' + params.value + '万';}\")),");
            vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        }
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关费用支出汇总\", pos_left=\"67%\", pos_top=\"1%\",), tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"7%\", pos_left=\"67%\"), toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");

        vecAllChart.push_back("    grid_srcbfx = (");
        vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add(srcbfx_bar, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\", pos_bottom=\"8%\"))");
        vecAllChart.push_back("        .add(srcbfx_line, grid_opts=opts.GridOpts(pos_left=\"54%\", pos_right=\"5%\", pos_top=\"12%\", pos_bottom=\"8%\"))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    grid_srcbfx_html = grid_srcbfx.render_embed()");
        vecAllChart.push_back("");

        vecAllLine.push_back("            {grid_srcbfx_html}");

        if (nColor == 0)
        {
            nColor = CWTJ_Base::GetRandomInt(9);
            ++nColor;
        }
        strTemp.sprintf("tt%d", nColor);
        vecAllLine.push_back("            <div class=\"mb-3\">");
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">");
        for (QString str : vecSRCBTable)
        {
            vecAllLine.push_back(str);
        }
        for (QString str : vecFYTable)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");

        vecAllLine.push_back("            <div class=\"mb-1\">");
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">");
        vecAllLine.push_back("                    <p class=\"text-base text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mb-1 flex items-start\">\n"
                             "                        <i class=\"fa fa-exclamation-triangle text-" + strTemp + " mr-2 mt-0.5\"></i>\n"
                             "                        <span>" + swtjzb.GetSRCB_SubTitle(cwbb, vecZB.at(0), ehy) + "</span>\n"
                             "                    </p>");
        vecAllLine.push_back("                    <p class=\"text-base text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + " mb-1 flex items-start\">\n"
                             "                        <i class=\"fa fa-exclamation-triangle text-" + strTemp + " mr-2 mt-0.5\"></i>\n"
                             "                        <span>" + swtjzb.GetSRCB_SubTitle(cwbb, vecZB.at(1), ehy) + "</span>\n"
                             "                    </p>");
        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");

        vecAllLine.push_back("            <div class=\"mb-3\">");
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">");

        GetSRCBFY_HC(cwbb, vecZB.at(0), false, vecAllLine, etheme, eqylx);
        GetSRCBFY_HC(cwbb, vecZB.at(1), false, vecAllLine, etheme, eqylx, true);
#if 0
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"p-4 rounded\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"p-4 rounded\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-light p-4 rounded\">");
        vecAllLine.push_back("                        <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " font-semibold mb-3 flex items-center\">\n"
                             "                            <i class=\"fa fa-search text-primary mr-2\"></i>需核查事项\n"
                             "                        </h3>\n"
                             "                        <ul class=\"space-y-2 text-sm\">\n");
        QStringList lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, vecZB.at(0), eqylx);
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                            <li class=\"flex\">\n"
                                 "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center "
                                 "mr-2 mt-0.5 text-xs\">" + strTemp + "</span>\n"
                                 "                                <p>" + lstHCSX.at(i) + "</p>\n"
                                 "                            </li>");
        }
        vecAllLine.push_back("                        </ul>\n"
                             "                    </div>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"p-4 rounded\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"p-4 rounded\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-light p-4 rounded\">");
        vecAllLine.push_back("                        <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " font-semibold mb-3 flex items-center\">\n"
                             "                            <i class=\"fa fa-search text-primary mr-2\"></i>需核查事项\n"
                             "                        </h3>\n"
                             "                        <ul class=\"space-y-2 text-sm\">\n");
        lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, vecZB.at(1), eqylx);
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                            <li class=\"flex\">\n"
                                 "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center "
                                 "mr-2 mt-0.5 text-xs\">" + strTemp + "</span>\n"
                                 "                                <p>" + lstHCSX.at(i) + "</p>\n"
                                 "                            </li>");
        }
        vecAllLine.push_back("                        </ul>\n"
                             "                    </div>");
#endif

        vecAllLine.push_back("                </div>");
        vecAllLine.push_back("            </div>");
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetSRCB_ZJ(cwbb, efxdj, ehy, eqylx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\" style=\"margin-top: 15px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\" style=\"margin-top: 15px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\" style=\"margin-top: 15px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    return true;
}

void HistoricalTaxSource::GetSRCBFY_HC(CWBB& cwbb, ENUM_CWBB_SRCB_SWFX esrcbfx, bool bmb, vector<QString>& vecAllLine, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, bool bLastOne)
{
    SWTJ_ZB swtjzb;
    QStringList lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, esrcbfx, eqylx);
    QString strTemp;

    static int s_intContent_srcbfy = CWTJ_Base::GetRandomInt(2);
    if (s_intContent_srcbfy == 0)
    {
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"p-4 rounded" + (QString)(bmb?" mb-2":"") + "\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"p-4 rounded" + (QString)(bmb?" mb-2":"") + "\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-light p-4 rounded" + (QString)(bmb?" mb-2":"") + "\">");
        vecAllLine.push_back("                <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " font-semibold mb-3 flex items-center\">\n"
                             "                    <i class=\"fa fa-search text-primary mr-2\"></i>需核查事项\n"
                             "                </h3>\n"
                             "                <ul class=\"space-y-2 text-sm\">");
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                    <li class=\"flex\">\n"
                                 "                        <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">"
                                 + strTemp + "</span>\n"
                                 "                        <p>" + lstHCSX.at(i) + "</p>\n"
                                 "                    </li>");
        }
        vecAllLine.push_back("                </ul>\n"
                             "            </div>");
    }
    else if (s_intContent_srcbfy == 1)
    {
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div style=\"background-color: #001624; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #03263c;"
                                 " box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div style=\"background-color: #F0E8CB; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #bdaca4;"
                                 " box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">");
        else
            vecAllLine.push_back("            <div style=\"background-color: #fafaf7; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #bdaca4;"
                                 " box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <h3 style=\"color: #467eff; font-weight: 600; font-size: 1.0rem; margin-bottom: 1rem; display: flex; align-items: center;\">");
        else
            vecAllLine.push_back("                <h3 style=\"color: #1e40af; font-weight: 600; font-size: 1.0rem; margin-bottom: 1rem; display: flex; align-items: center;\">");
        vecAllLine.push_back("                    <i class=\"fa fa-search text-primary mr-2\" style=\"font-size: 1.2rem;\"></i>需核查事项\n"
                             "                </h3>\n"
                             "                <div style=\"padding-left: 0.25rem;\">");
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                    <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                                 "                        <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center "
                                 "justify-center mr-2 mt-0.5 text-xs\">" + strTemp + "</span>");
            if (etheme == etheme_dark)
                vecAllLine.push_back("                        <p style=\"margin: 0; color: #b6b6b6; font-size: 0.95rem;\">" + lstHCSX.at(i) + "</p>");
            else
                vecAllLine.push_back("                        <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">" + lstHCSX.at(i) + "</p>");
            vecAllLine.push_back("                    </div>");
        }
        vecAllLine.push_back("                </div>\n"
                             "            </div>");
    }
    else
    {
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <div class=\"p-3 rounded-lg card-shadow stat-card border-l-4 border-tt12" + (QString)(bmb?" mb-2":"") + "\""
                                 " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("            <div class=\"p-3 rounded-lg card-shadow stat-card border-l-4 border-tt12" + (QString)(bmb?" mb-2":"") + "\""
                                 " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        else
            vecAllLine.push_back("            <div class=\"bg-white p-3 rounded-lg card-shadow stat-card border-l-4 border-tt12" + (QString)(bmb?" mb-2":"") + "\">");
        vecAllLine.push_back("                <h3 style=\"color: " + (QString)((etheme==etheme_dark)?"#00BCD4":"#467eff")
                             + "; font-size: 1.0rem; margin-bottom: 10px; font-weight: 600;\">需核查事项</h3>\n"
                             "                    <div style=\"padding-left: 8px;\">");
        for (int i=0; i<lstHCSX.count(); ++i)
        {
            strTemp.sprintf("%d", i+1);
            vecAllLine.push_back("                        <div style=\"display: flex; margin-bottom: 12px; font-size: 0.9rem;\">\n"
                                 "                            <span style=\"color: #3b82f6; font-weight: bold; margin-right: 10px; min-width: 20px;\">" + strTemp + ".</span>\n"
                                 "                            <span style=\"color: " + (QString)((etheme==etheme_dark)?"#b6b6b6":"#475569")
                                 + "; line-height: 1.5;\">" + lstHCSX.at(i) + "</span>\n"
                                 "                        </div>");
        }
        vecAllLine.push_back("                    </div>\n"
                             "                </div>");
    }

    if (bLastOne)
        ++s_intContent_srcbfy;
    if (s_intContent_srcbfy >= 3)
        s_intContent_srcbfy = 0;
}

void HistoricalTaxSource::GetWL_Data(QString strName, bool bYuan, bool bSQIsBNLJ, double dyysr, double dValue, double dValue_sq, double dValue_bq,
                            bool& bMinIsSQ, double &dMin, int &nMaxInBQ, int &nMaxInSQ, QStringList &lstLabels, QString &strData, QString &strSQData,
                            QStringList &lstTable, vector<QStringList> &vecTContent, QString &strBFB)
{
    lstLabels.append(strName);
    strData += CWTJ_Base::GetStrDouble(bYuan?dValue/10000.0f:dValue) + ", ";
    if (dValue < dMin)
    {
        dMin = dValue;
        bMinIsSQ = false;
    }

    lstTable.push_back(strName);
    lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?dValue_sq/10000.0f:dValue_sq));
    if (!bSQIsBNLJ)
    {
        strSQData += CWTJ_Base::GetStrDouble(bYuan?dValue_sq/10000.0f:dValue_sq) + ", ";
        if (dValue_sq < dMin)
        {
            dMin = dValue_sq;
            bMinIsSQ = true;
        }
        if (dValue_bq > dValue_sq)
            ++nMaxInBQ;
        else
            ++nMaxInSQ;

        lstTable.push_back(CWTJ_Base::GetLocaleDouble(bYuan?dValue_bq/10000.0f:dValue_bq));
        if (dValue_sq != 0.0f)
            lstTable.push_back(CWTJ_Base::GetChangeBFB(dValue_bq, dValue_sq));
        else
            lstTable.push_back("--");
    }
    if (dyysr != 0.0f)
    {
        lstTable.push_back(CWTJ_Base::GetBFB(dValue, dyysr));
        strBFB += CWTJ_Base::GetBFB(dValue, dyysr).remove("%") + ", ";
    }
    vecTContent.push_back(lstTable);
    lstTable.clear();
}

bool HistoricalTaxSource::GetSYZ_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString>& vecAllScript, QString &strError,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    vector<ZCFZB_Item> vecsyzqyxm;
    cwbb.zcfzb.Get_xm(vecsyzqyxm, ezcfz_syzqy);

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

    QString strTemp;
    for (auto it=vecsyzqyxm.begin(); it!=vecsyzqyxm.end(); )
    {
        if (it->dqc==0.0f && it->dqm==0.0f)
            it = vecsyzqyxm.erase(it);
        else
            ++it;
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
    double dsszb_qm  = cwbb.zcfzb.GetValue("实收资本(或股本)净额", false);
    double dsszb_qc  = cwbb.zcfzb.GetValue("实收资本(或股本)净额", true);
    if (dsszb_qm == 0.0f)
        dsszb_qm = cwbb.zcfzb.GetValue("实收资本(或股本)", false);
    if (dsszb_qc == 0.0f)
        dsszb_qc = cwbb.zcfzb.GetValue("实收资本(或股本)", true);
    if (dsszb_qm == 0.0f)
        dsszb_qm = cwbb.zcfzb.GetValue("实收资本", false);
    if (dsszb_qc == 0.0f)
        dsszb_qc = cwbb.zcfzb.GetValue("实收资本", true);
    double dzbgj_qm   = cwbb.zcfzb.GetValue("资本公积", false);
    double dzbgj_qc   = cwbb.zcfzb.GetValue("资本公积", true);
    double dwfplr_qm  = cwbb.zcfzb.GetValue("未分配利润", false);
    double dwfplr_qc  = cwbb.zcfzb.GetValue("未分配利润", true);
    double dyygj_qm   = cwbb.zcfzb.GetValue("盈余公积", false);
    double dyygj_qc   = cwbb.zcfzb.GetValue("盈余公积", true);
    double dqtzhsy_qm = cwbb.zcfzb.GetValue("其他综合收益", false);
    double dqtzhsy_qc = cwbb.zcfzb.GetValue("其他综合收益", true);
    double dzxcb_qm   = cwbb.zcfzb.GetValue("专项储备", false);
    double dzxcb_qc   = cwbb.zcfzb.GetValue("专项储备", true);
    double dother_qc  = dsyzqyhj_qc-dsszb_qc-dzbgj_qc-dyygj_qc-dwfplr_qc-dqtzhsy_qc-dzxcb_qc;
    double dother_qm  = dsyzqyhj_qm-dsszb_qm-dzbgj_qm-dyygj_qm-dwfplr_qm-dqtzhsy_qm-dzxcb_qm;
    QStringList lstOtherName;
    for (ZCFZB_Item item : vecsyzqyxm)
    {
        if (item.strName.indexOf("实收资本")<0 && item.strName.indexOf("资本公积")<0 && item.strName.indexOf("未分配利润")<0
                && item.strName.indexOf("盈余公积")<0 && item.strName.indexOf("其他综合收益")<0 && item.strName.indexOf("专项储备")<0)
            lstOtherName.append(item.strName);
    }

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    if (qFuzzyCompare(dsszb_qc, dsszb_qm) && qFuzzyCompare(dzbgj_qc, dzbgj_qm) && qFuzzyCompare(dwfplr_qc, dwfplr_qm) && qFuzzyCompare(dyygj_qc, dyygj_qm)
            && qFuzzyCompare(dqtzhsy_qc, dqtzhsy_qm) && qFuzzyCompare(dzxcb_qc, dzxcb_qm) && dwfplr_qm<(bYuan?100000.0f:10.0f))
    {
        vecAllLine.push_back("        <div class=\"section\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
        else
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
        vecAllLine.push_back("                <i class=\"fa fa-address-card-o text-primary mr-3\"></i>所有者权益相关税务风险分析");
        vecAllLine.push_back("            </h1>");
        vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">期初期末数据未发生变动，暂无需分析</p>");
        vecAllLine.push_back("        </div>");
        vecAllLine.push_back("");

        return true;
    }

    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-address-card-o text-primary mr-3\"></i>所有者权益相关税务风险分析");
    vecAllLine.push_back("            </h1>");

    vecAllLine.push_back("            <div class=\"grid grid-cols-1 lg:grid-cols-3 gap-6\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"lg:col-span-2 rounded-xl p-5 card-shadow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"lg:col-span-2 rounded-xl p-5 card-shadow\">");
    else
        vecAllLine.push_back("                <div class=\"lg:col-span-2 bg-white rounded-xl p-5 card-shadow\">");
    vecAllLine.push_back("                    <h2 class=\"text-lg font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " mb-4 flex items-center\">\n"
                         "                        <i class=\"fa fa-line-chart text-primary mr-2\"></i>变动趋势分析（单位：万元）\n"
                         "                    </h2>\n"
                         "                    <div class=\"h-80\">\n"
                         "                        <canvas id=\"SYZ_qcqm\"></canvas>\n"
                         "                    </div>\n"
                         "                </div>");
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"rounded-xl p-5 card-shadow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"rounded-xl p-5 card-shadow\">");
    else
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-5 card-shadow\">");
    vecAllLine.push_back("                    <h2 class=\"text-lg font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " mb-4 flex items-center\">\n"
                         "                        <i class=\"fa fa-table text-primary mr-2\"></i>详细数据（单位：万元）\n"
                         "                    </h2>");

    vector<QStringList> vecTContent;
    QStringList lstTable;
    QString strSQName, strBQName, strLabels, strSQData, strBQData;
    strSQName = CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName);
    strBQName = CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName);

    lstTable.append("科目名称");
    lstTable.append(cwbb.zcfzb.strQCName);
    lstTable.append(cwbb.zcfzb.strQMName);
    vecTContent.push_back(lstTable);
    lstTable.clear();

    int nMaxInQC  = 0;
    int nMaxInQM  = 0;
    double dMin   = 1000000000.0f;
    bool bMinIsQC = false;
    if (dsszb_qc!=0.0f || dsszb_qm!=0.0f)
        GetSYZ_Data("实收资本", bYuan, dsszb_qc, dsszb_qm, bMinIsQC, dMin, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    if (dzbgj_qc!=0.0f || dzbgj_qm!=0.0f)
        GetSYZ_Data("资本公积", bYuan, dzbgj_qc, dzbgj_qm, bMinIsQC, dMin, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    if (dwfplr_qc!=0.0f || dwfplr_qm!=0.0f)
        GetSYZ_Data("未分配利润", bYuan, dwfplr_qc, dwfplr_qm, bMinIsQC, dMin, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    if (dyygj_qc!=0.0f || dyygj_qm!=0.0f)
        GetSYZ_Data("盈余公积", bYuan, dyygj_qc, dyygj_qm, bMinIsQC, dMin, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    if (dqtzhsy_qc!=0.0f || dqtzhsy_qm!=0.0f)
        GetSYZ_Data("其他综合收益", bYuan, dqtzhsy_qc, dqtzhsy_qm, bMinIsQC, dMin, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    if (dzxcb_qc!=0.0f || dzxcb_qm!=0.0f)
        GetSYZ_Data("专项储备", bYuan, dzxcb_qc, dzxcb_qm, bMinIsQC, dMin, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    lstTable.append("所有者权益合计");
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qc/10000.0f:dsyzqyhj_qc));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qm/10000.0f:dsyzqyhj_qm));
    vecTContent.push_back(lstTable);
    lstTable.clear();
    vector<QString> vecTable = CWTJ_Base::GetSYZTablHtml("", vecTContent, etheme);
    for (QString str : vecTable)
    {
        vecAllLine.push_back(str);
    }
    vecAllLine.push_back("                </div>\n"
                         "            </div>");

    if (strLabels.right(2) == ", ")
        strLabels = strLabels.left(strLabels.length()-2);
    if (strSQData.right(2) == ", ")
        strSQData = strSQData.left(strSQData.length()-2);
    if (strBQData.right(2) == ", ")
        strBQData = strBQData.left(strBQData.length()-2);
    bool bQCTop = true;
    if (nMaxInQM > nMaxInQC)
        bQCTop = false;
    else if (nMaxInQC == nMaxInQM)
    {
        if (bMinIsQC)
            bQCTop = false;
    }
    vector<QString> vecScript;
    if (nMaxInQC+nMaxInQM > 2)
        vecScript = CWTJ_Base::GetLineScript("SYZ_qcqm", bQCTop, strLabels, strSQName, strSQData, strBQName, strBQData, etheme);
    else
        vecScript = CWTJ_Base::GetBarScript("SYZ_qcqm", strLabels, strSQName, strSQData, strBQName, strBQData, etheme);
    for (QString str : vecScript)
    {
        vecAllScript.push_back(str);
    }

    vecAllLine.push_back("            <section class=\"mb-2\">\n"
                         "                <h3 class=\"text-xl font-bold mt-4 mb-2 flex items-center text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + "\">\n"
                         "                    <i class=\"fa fa-exclamation-triangle text-warning mr-2\"></i>相关税务风险\n"
                         "                </h3>");

    int nChangeCount = 0;
    if (!qFuzzyCompare(dsszb_qc, dsszb_qm))
        ++nChangeCount;
    if (!qFuzzyCompare(dzbgj_qc, dzbgj_qm))
        ++nChangeCount;
    if (!qFuzzyCompare(dwfplr_qc, dwfplr_qm))
        ++nChangeCount;
    if (!qFuzzyCompare(dyygj_qc, dyygj_qm))
        ++nChangeCount;
    if (!qFuzzyCompare(dqtzhsy_qc, dqtzhsy_qm))
        ++nChangeCount;
    if (!qFuzzyCompare(dzxcb_qc, dzxcb_qm))
        ++nChangeCount;
    if (qFuzzyCompare(dwfplr_qc, dwfplr_qm) && dwfplr_qm>=(bYuan?100000.0f:10.0f)) // 长期不分红的风险
        ++nChangeCount;

    if (nChangeCount > 1)
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 md:grid-cols-2 gap-6\">");
    else
        vecAllLine.push_back("                <div class=\"grid grid-cols-1 md:grid-cols-1 gap-6\">");

    int nColor = CWTJ_Base::GetRandomInt(9);
    ++nColor;
    QString strColor;
    strColor.sprintf("tt%d", nColor);
    QStringList lstColor;
    if (etheme == etheme_dark)
        lstColor = QStringList({"#83a8fe", "#2EA3BF", "#95b20b", "#EF4444", "#ffa2ff", "#ea50f0", "#006fda", "#F59E0B", "#0bc325", "#8874ff"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2"});
    QString strDWColor = lstColor.at(nColor-1);
    int nUseChangeCount = 0;
    QString strTitle, strSubTitle;
    QStringList lstFX;
    SWTJ_ZB swtjzb;
    QStringList lstFa = {"credit-card", "credit-card-alt", "cny", "dollar", "cc-jcb", "money", "paypal", "cc-discover", "cc-mastercard", "google-wallet"};
    static int s_intTX_syz = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_syz;
    if (s_intTX_syz >= 2)
        s_intTX_syz = 0;

    if (!qFuzzyCompare(dsszb_qc, dsszb_qm))
    {
        lstFX = swtjzb.GetSSZB_FXMS(cwbb, dsszb_qc, dsszb_qm, strTitle, strSubTitle, ehy, eqylx);
        GetSYZ_Card(nChangeCount, nUseChangeCount, lstFa, vecAllLine, lstFX, strTitle, strSubTitle, strColor, strDWColor, etheme, s_intTX_syz);
    }
    if (!qFuzzyCompare(dzbgj_qc, dzbgj_qm))
    {
        lstFX = swtjzb.GetZBGJ_FXMS(cwbb, dzbgj_qc, dzbgj_qm, strTitle, strSubTitle, ehy, eqylx);
        GetSYZ_Card(nChangeCount, nUseChangeCount, lstFa, vecAllLine, lstFX, strTitle, strSubTitle, strColor, strDWColor, etheme, s_intTX_syz);
    }
    if (!qFuzzyCompare(dwfplr_qc, dwfplr_qm) || (qFuzzyCompare(dwfplr_qc, dwfplr_qm)&&dwfplr_qm>=(bYuan?100000.0f:10.0f)))
    {
        lstFX = swtjzb.GetWFPLR_FXMS(cwbb, dwfplr_qc, dwfplr_qm, strTitle, strSubTitle, ehy, eqylx);
        GetSYZ_Card(nChangeCount, nUseChangeCount, lstFa, vecAllLine, lstFX, strTitle, strSubTitle, strColor, strDWColor, etheme, s_intTX_syz);
    }
    if (!qFuzzyCompare(dyygj_qc, dyygj_qm))
    {
        lstFX = swtjzb.GetYYGJ_FXMS(cwbb, dyygj_qc, dyygj_qm, strTitle, strSubTitle, ehy, eqylx);
        GetSYZ_Card(nChangeCount, nUseChangeCount, lstFa, vecAllLine, lstFX, strTitle, strSubTitle, strColor, strDWColor, etheme, s_intTX_syz);
    }
    if (!qFuzzyCompare(dqtzhsy_qc, dqtzhsy_qm))
    {
        lstFX = swtjzb.GetQTZHSY_FXMS(cwbb, dqtzhsy_qc, dqtzhsy_qm, strTitle, strSubTitle, ehy, eqylx);
        GetSYZ_Card(nChangeCount, nUseChangeCount, lstFa, vecAllLine, lstFX, strTitle, strSubTitle, strColor, strDWColor, etheme, s_intTX_syz);
    }
    if (!qFuzzyCompare(dzxcb_qc, dzxcb_qm))
    {
        lstFX = swtjzb.GetZXCB_FXMS(cwbb, dzxcb_qc, dzxcb_qm, strTitle, strSubTitle, ehy, eqylx);
        GetSYZ_Card(nChangeCount, nUseChangeCount, lstFa, vecAllLine, lstFX, strTitle, strSubTitle, strColor, strDWColor, etheme, s_intTX_syz);
    }
    vecAllLine.push_back("                </div>\n"
                         "            </section>");

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetSYZ_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    return true;
}

void HistoricalTaxSource::GetSYZ_Card(int nChangeCount, int &nUseChangeCount, QStringList& lstFa, vector<QString> &vecAllLine, QStringList lstFX, QString strTitle,
                             QString strSubTitle, QString strColor, QString strDWColor, ENUM_Report_Theme etheme, int nTXType)
{
    int nRandom = CWTJ_Base::GetRandomInt(lstFa.count()-1);
    QString strFa = lstFa.at(nRandom);
    lstFa.removeAt(nRandom);

    if (nTXType == 0)
    {
        if (etheme == etheme_dark)
        {
            if (nChangeCount>1 && nChangeCount%2==1 && nUseChangeCount==nChangeCount-1) // 奇数情况的最后一个
                vecAllLine.push_back("                    <div class=\"rounded-xl card-shadow p-6 hover-lift border-t-4 border-" + strColor + " md:col-span-2\""
                                     " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else
                vecAllLine.push_back("                    <div class=\"rounded-xl card-shadow p-6 hover-lift border-t-4 border-" + strColor + "\""
                                     " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        }
        else if (etheme == etheme_retro)
        {
            if (nChangeCount>1 && nChangeCount%2==1 && nUseChangeCount==nChangeCount-1) // 奇数情况的最后一个
                vecAllLine.push_back("                    <div class=\"rounded-xl card-shadow p-6 hover-lift border-t-4 border-" + strColor + " md:col-span-2\""
                                     " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("                    <div class=\"rounded-xl card-shadow p-6 hover-lift border-t-4 border-" + strColor + "\""
                                     " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
        }
        else
        {
            if (nChangeCount>1 && nChangeCount%2==1 && nUseChangeCount==nChangeCount-1) // 奇数情况的最后一个
                vecAllLine.push_back("                    <div class=\"bg-white rounded-xl card-shadow p-6 hover-lift border-t-4 border-" + strColor + " md:col-span-2\">");
            else
                vecAllLine.push_back("                    <div class=\"bg-white rounded-xl card-shadow p-6 hover-lift border-t-4 border-" + strColor + "\">");
        }

        vecAllLine.push_back("                        <div class=\"flex items-start mb-4\">\n"
                             "                            <div class=\"bg-" + strColor + "/10 p-3 rounded-full mr-4\">\n"
                             "                                <i class=\"fa fa-" + strFa + " text-" + strColor + " text-xl\"></i>\n"
                             "                            </div>\n"
                             "                            <div>\n"
                             "                                <h4 class=\"font-bold text-lg text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " mb-1\">" + strTitle + "</h4>\n"
                             "                                <p class=\"text-neutral text-sm\">" + strSubTitle + "：</p>\n"
                             "                            </div>\n"
                             "                        </div>");
        if ((nChangeCount>1 && nChangeCount%2==1 && nUseChangeCount==nChangeCount-1) || nChangeCount==1) // 奇数情况的最后一个
            vecAllLine.push_back("                        <ul class=\"text-sm grid grid-cols-1 md:grid-cols-2 gap-3\">");
        else
            vecAllLine.push_back("                        <ul class=\"space-y-3 text-sm\">");
        for (int i=0; i<lstFX.count(); ++i)
        {
            vecAllLine.push_back("                            <li class=\"flex items-start text-gray-" + (QString)((etheme==etheme_dark)?"400":"600") + "\">\n"
                                 "                                <i class=\"fa fa-angle-right text-" + strColor + " mt-1 mr-2\"></i>\n"
                                 "                                <span>" + lstFX.at(i) + "</span>\n"
                                 "                            </li>");
        }
        vecAllLine.push_back("                        </ul>\n"
                             "                    </div>");
    }
    else if (nTXType == 1)
    {
        if (etheme == etheme_dark)
        {
            if (nChangeCount>1 && nChangeCount%2==1 && nUseChangeCount==nChangeCount-1) // 奇数情况的最后一个
                vecAllLine.push_back("                    <div class=\"md:col-span-2\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d); border-radius: 12px;"
                                     " padding: 25px; box-shadow: 0 8px 20px rgba(255, 102, 0, 0.08); transition: all 0.3s ease; border: 1px solid #06283a;\">");
            else
                vecAllLine.push_back("                    <div style=\"background: linear-gradient(to right, #0f1d2d, #07203d); border-radius: 12px;"
                                     " padding: 25px; box-shadow: 0 8px 20px rgba(255, 102, 0, 0.08); transition: all 0.3s ease; border: 1px solid #06283a;\">");
        }
        else
        {
            if (nChangeCount>1 && nChangeCount%2==1 && nUseChangeCount==nChangeCount-1) // 奇数情况的最后一个
                vecAllLine.push_back("                    <div class=\"bg-" + strColor + "/2 md:col-span-2 rounded-xl border border-" + strColor + "/50\" style=\""
                                                     " padding: 25px; box-shadow: 0 8px 20px " + CWTJ_Base::hexToRgba(strDWColor, 0.08) + "; transition: all 0.3s ease;\">");
            else
                vecAllLine.push_back("                    <div class=\"bg-" + strColor + "/2 rounded-xl border border-" + strColor + "/50\" style=\";"
                                     " padding: 25px; box-shadow: 0 8px 20px " + CWTJ_Base::hexToRgba(strDWColor, 0.08) + "; transition: all 0.3s ease;\">");
                /*vecAllLine.push_back("                    <div class=\"md:col-span-2\" style=\"background: linear-gradient(135deg, #fff8f0 0%, #fff0e0 100%); border-radius: 12px;"
                                     " padding: 25px; box-shadow: 0 8px 20px rgba(255, 102, 0, 0.08); transition: all 0.3s ease; border: 1px solid #ffe6cc;\">");
            else
                vecAllLine.push_back("                    <div style=\"background: linear-gradient(135deg, #fff8f0 0%, #fff0e0 100%); border-radius: 12px;"
                                     " padding: 25px; box-shadow: 0 8px 20px rgba(255, 102, 0, 0.08); transition: all 0.3s ease; border: 1px solid #ffe6cc;\">");*/
        }
        vecAllLine.push_back("                        <div style=\"display: flex; margin-bottom: 18px;\">\n"
                             "                            <div style=\"width: 50px; height: 50px; background-color: "
                             + CWTJ_Base::hexToRgba(strDWColor, (etheme==etheme_dark)?0.2:0.2) + "; "
                             "border-radius: 8px; display: flex; align-items: center; justify-content: center; margin-right: 15px; flex-shrink: 0;\">");
        vecAllLine.push_back("                                <i class=\"fa fa-" + strFa + " text-" + strColor + " text-xl\"></i>");
        vecAllLine.push_back("                            </div>\n"
                             "                            <div>\n"
                             "                                <h4 style=\"font-size: 18px; font-weight: 600; color: " + strDWColor + "; margin: 0 0 5px 0;\">" + strTitle + "</h4>\n"
                             "                                <p style=\"font-size: 14px; color: " + (QString)((etheme==etheme_dark)?"#d0d0d0":"#4B5563")
                             + "; margin: 0;\">" + strSubTitle + "：</p>\n"
                             "                            </div>\n"
                             "                        </div>\n"
                             "                        <ul style=\"padding-left: 65px; margin: 0; list-style-type: none;\">");
        for (int i=0; i<lstFX.count(); ++i)
        {
            vecAllLine.push_back("                            <li style=\"margin-bottom: 12px; font-size: 15px; color: " + (QString)((etheme==etheme_dark)?"#aaaaaa":"#1F2937")
                                 + "; position: relative;\">\n"
                                 "                                <span style=\"position: absolute; left: -25px; top: 3px; color: " + strDWColor + ";\">•</span>\n"
                                 "                                " + lstFX.at(i) + "\n"
                                 "                            </li>");
        }
        vecAllLine.push_back("                        </ul>\n"
                             "                    </div>");
    }

    ++nUseChangeCount;
}

void HistoricalTaxSource::GetSYZ_Data(QString strName, bool bYuan, double dqc, double dqm,
                             bool &bMinIsQC, double &dMin, int &nMaxInQC, int &nMaxInQM,
                             QString& strLabels, QString &strSQData, QString &strBQData, QStringList &lstTable, vector<QStringList> &vecTContent)
{
    lstTable.append(strName);
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm));
    vecTContent.push_back(lstTable);
    lstTable.clear();

    strLabels += "'" + strName + "', ";
    strSQData += CWTJ_Base::GetStrDouble(bYuan?dqc/10000.0f:dqc) + ", ";
    strBQData += CWTJ_Base::GetStrDouble(bYuan?dqm/10000.0f:dqm) + ", ";

    if (dqc > dqm)
        ++nMaxInQC;
    else
        ++nMaxInQM;

    if (dqc < dMin)
    {
        dMin = dqc;
        bMinIsQC = true;
    }
    if (dqm < dMin)
    {
        dMin = dqm;
        bMinIsQC = false;
    }
}

bool HistoricalTaxSource::GetZC_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError,
                          ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    // 1）存货的税务风险
    double dch_qm = cwbb.zcfzb.GetValue("存货", false);
    double dch_qc = cwbb.zcfzb.GetValue("存货", true);

    // 2）固定资产
    double dgdzc_qc = cwbb.zcfzb.GetValue("固定资产", true);
    if (dgdzc_qc == 0.0f)
        dgdzc_qc = cwbb.zcfzb.GetValue("固定资产账面价值", true);
    if (dgdzc_qc == 0.0f)
        dgdzc_qc = cwbb.zcfzb.GetValue("固定资产合计", true);
    if (dgdzc_qc == 0.0f)
        dgdzc_qc = cwbb.zcfzb.GetValue("固定资产净额", true); // AI说应该看固定资产净额
    double dgdzc_qm = cwbb.zcfzb.GetValue("固定资产", false);
    if (dgdzc_qm == 0.0f)
        dgdzc_qm = cwbb.zcfzb.GetValue("固定资产账面价值", false);
    if (dgdzc_qm == 0.0f)
        dgdzc_qm = cwbb.zcfzb.GetValue("固定资产合计", false);
    if (dgdzc_qm == 0.0f)
        dgdzc_qm = cwbb.zcfzb.GetValue("固定资产净额", false);

    // 3）无形资产
    double dwxzc_qc = cwbb.zcfzb.GetValue("无形资产", true);
    double dwxzc_qm = cwbb.zcfzb.GetValue("无形资产", false);

    // 4）投资类资产
    double dcqgqtz_qc    = cwbb.zcfzb.GetValue("长期股权投资", true);
    double dcqgqtz_qm    = cwbb.zcfzb.GetValue("长期股权投资", false);
    double djyxjrzc_qc   = cwbb.zcfzb.GetValue("交易性金融资产", true);
    double djyxjrzc_qm   = cwbb.zcfzb.GetValue("交易性金融资产", false);
    double djrzc_qc      = cwbb.zcfzb.GetValue("以公允价值计量且其变动计入当期损益的金融资产", true);
    double djrzc_qm      = cwbb.zcfzb.GetValue("以公允价值计量且其变动计入当期损益的金融资产", false);
    double dzqtz_qc      = cwbb.zcfzb.GetValue("债权投资", true);
    double dzqtz_qm      = cwbb.zcfzb.GetValue("债权投资", false);
    double dqtzqtz_qc    = cwbb.zcfzb.GetValue("其他债权投资", true);
    double dqtzqtz_qm    = cwbb.zcfzb.GetValue("其他债权投资", false);
    double dqtqygjtz_qc  = cwbb.zcfzb.GetValue("其他权益工具投资", true);
    double dqtqygjtz_qm  = cwbb.zcfzb.GetValue("其他权益工具投资", false);
    double dysjrzc_qc    = cwbb.zcfzb.GetValue("衍生金融资产", true);
    double dysjrzc_qm    = cwbb.zcfzb.GetValue("衍生金融资产", false);
    double dysgl_qc      = cwbb.zcfzb.GetValue("应收股利", true);
    double dysgl_qm      = cwbb.zcfzb.GetValue("应收股利", false);
    double dyslx_qc      = cwbb.zcfzb.GetValue("应收利息", true);
    double dyslx_qm      = cwbb.zcfzb.GetValue("应收利息", false);
    double dqtfldjrzc_qc = cwbb.zcfzb.GetValue("其他非流动金融资产", true);
    double dqtfldjrzc_qm = cwbb.zcfzb.GetValue("其他非流动金融资产", false);
    double dkgcsjrzc_qc  = cwbb.zcfzb.GetValue("可供出售金融资产", true);
    double dkgcsjrzc_qm  = cwbb.zcfzb.GetValue("可供出售金融资产", false);

    // 5）递延所得税资产
    double ddysdszc_qc = cwbb.zcfzb.GetValue("递延所得税资产", true);
    double ddysdszc_qm = cwbb.zcfzb.GetValue("递延所得税资产", false);

    if (dch_qc==0.0f && dch_qm==0.0f && dgdzc_qc==0.0f && dgdzc_qm==0.0f && dwxzc_qc==0.0f && dwxzc_qm==0.0f && ddysdszc_qc==0.0f && ddysdszc_qm==0.0f
            && dcqgqtz_qc==0.0f && dcqgqtz_qm==0.0f && djyxjrzc_qc==0.0f && djyxjrzc_qm==0.0f && djrzc_qc==0.0f && djrzc_qm==0.0f && dzqtz_qc==0.0f && dzqtz_qm==0.0f
            && dqtzqtz_qc==0.0f && dqtzqtz_qm==0.0f && dqtqygjtz_qc==0.0f && dqtqygjtz_qm==0.0f && dysjrzc_qc==0.0f && dysjrzc_qm==0.0f && dysgl_qc==0.0f && dysgl_qm==0.0f
            && dyslx_qc==0.0f && dyslx_qm==0.0f && dqtfldjrzc_qc==0.0f && dqtfldjrzc_qm==0.0f && dkgcsjrzc_qc==0.0f && dkgcsjrzc_qm==0.0f)
    /*if (qFuzzyCompare(dch_qc, dch_qm) && qFuzzyCompare(dgdzc_qc, dgdzc_qm) && qFuzzyCompare(dwxzc_qc, dwxzc_qm) && qFuzzyCompare(ddysdszc_qc, ddysdszc_qm)
            && qFuzzyCompare(dcqgqtz_qc, dcqgqtz_qm) && qFuzzyCompare(djyxjrzc_qc, djyxjrzc_qm) && qFuzzyCompare(djrzc_qc, djrzc_qm) && qFuzzyCompare(dzqtz_qc, dzqtz_qm)
            && qFuzzyCompare(dqtzqtz_qc, dqtzqtz_qm) && qFuzzyCompare(dqtqygjtz_qc, dqtqygjtz_qm) && qFuzzyCompare(dysjrzc_qc, dysjrzc_qm) && qFuzzyCompare(dysgl_qc, dysgl_qm)
            && qFuzzyCompare(dyslx_qc, dyslx_qm) && qFuzzyCompare(dqtfldjrzc_qc, dqtfldjrzc_qm) && qFuzzyCompare(dkgcsjrzc_qc, dkgcsjrzc_qm))*/
    {
        vecAllLine.push_back("        <div class=\"section\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
        else
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
        vecAllLine.push_back("                <i class=\"fa fa-bank text-primary mr-3\"></i>资产类科目税务风险分析");
        vecAllLine.push_back("            </h1>");
        vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">资产类相关科目未发生变动，暂无需分析</p>");
        vecAllLine.push_back("        </div>");
        vecAllLine.push_back("");
        return true;
    }

    bool bHaveNegative = false;
    if (dch_qc<0.0f || dch_qm<0.0f || dgdzc_qc<0.0f || dgdzc_qm<0.0f || dwxzc_qc<0.0f || dwxzc_qm<0.0f || ddysdszc_qc<0.0f || ddysdszc_qm<0.0f
            || dcqgqtz_qc<0.0f || dcqgqtz_qm<0.0f || djyxjrzc_qc<0.0f || djyxjrzc_qm<0.0f || djrzc_qc<0.0f || djrzc_qm<0.0f || dzqtz_qc<0.0f || dzqtz_qm<0.0f
            || dqtzqtz_qc<0.0f || dqtzqtz_qm<0.0f || dqtqygjtz_qc<0.0f || dqtqygjtz_qm<0.0f || dysjrzc_qc<0.0f || dysjrzc_qm<0.0f || dysgl_qc<0.0f || dysgl_qm<0.0f
            || dyslx_qc<0.0f || dyslx_qm<0.0f || dqtfldjrzc_qc<0.0f || dqtfldjrzc_qm<0.0f || dkgcsjrzc_qc<0.0f || dkgcsjrzc_qm<0.0f)
        bHaveNegative = true;

    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-bank text-primary mr-3\"></i>资产类科目税务风险分析");
    vecAllLine.push_back("            </h1>");

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLabel, strQCData, strQMData, strTemp;
    strLabel  = "    zcfx_categories = [";
    strQCData = "    zcfx_qcdata = [";
    strQMData = "    zcfx_qmdata = [";
    vecAllChart.push_back("    zcfx_3ddata = [");
    int n3DIndex = 0;
    vector<double> vecNumbers;
    QStringList lstTable;
    vector<QStringList> vecTContent;
    lstTable.append("资产项目");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "余额(万元)");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "余额(万元)");
    lstTable.append("变动金额(万元)");
    lstTable.append("变动幅度");
    vecTContent.push_back(lstTable);
    lstTable.clear();
    if (/*!qFuzzyCompare(dch_qc, dch_qm)*/dch_qc!=0.0f || dch_qm!=0.0f)
        GetZC_Data("存货", bYuan, dch_qc, dch_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dgdzc_qc, dgdzc_qm)*/dgdzc_qc!=0.0f || dgdzc_qm!=0.0f)
        GetZC_Data("固定资产", bYuan, dgdzc_qc, dgdzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dwxzc_qc, dwxzc_qm)*/dwxzc_qc!=0.0f || dwxzc_qm!=0.0f)
        GetZC_Data("无形资产", bYuan, dwxzc_qc, dwxzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(ddysdszc_qc, ddysdszc_qm)*/ddysdszc_qc!=0.0f || ddysdszc_qm!=0.0f)
        GetZC_Data("递延所得税资产", bYuan, ddysdszc_qc, ddysdszc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dcqgqtz_qc, dcqgqtz_qm)*/dcqgqtz_qc!=0.0f || dcqgqtz_qm!=0.0f)
        GetZC_Data("长期股权投资", bYuan, dcqgqtz_qc, dcqgqtz_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(djyxjrzc_qc, djyxjrzc_qm)*/djyxjrzc_qc!=0.0f || djyxjrzc_qm!=0.0f)
        GetZC_Data("交易性金融资产", bYuan, djyxjrzc_qc, djyxjrzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(djrzc_qc, djrzc_qm)*/djrzc_qc!=0.0f || djrzc_qm!=0.0f)
        GetZC_Data("以公允价值计量且其变动计入当期损益的金融资产", bYuan, djrzc_qc, djrzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dzqtz_qc, dzqtz_qm)*/dzqtz_qc!=0.0f || dzqtz_qm!=0.0f)
        GetZC_Data("债权投资", bYuan, dzqtz_qc, dzqtz_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dqtzqtz_qc, dqtzqtz_qm)*/dqtzqtz_qc!=0.0f || dqtzqtz_qm!=0.0f)
        GetZC_Data("其他债权投资", bYuan, dqtzqtz_qc, dqtzqtz_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dqtqygjtz_qc, dqtqygjtz_qm)*/dqtqygjtz_qc!=0.0f || dqtqygjtz_qm!=0.0f)
        GetZC_Data("其他权益工具投资", bYuan, dqtqygjtz_qc, dqtqygjtz_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dysjrzc_qc, dysjrzc_qm)*/dysjrzc_qc!=0.0f || dysjrzc_qm!=0.0f)
        GetZC_Data("衍生金融资产", bYuan, dysjrzc_qc, dysjrzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dysgl_qc, dysgl_qm)*/dysgl_qc!=0.0f || dysgl_qm!=0.0f)
        GetZC_Data("应收股利", bYuan, dysgl_qc, dysgl_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dyslx_qc, dyslx_qm)*/dyslx_qc!=0.0f || dyslx_qm!=0.0f)
        GetZC_Data("应收利息", bYuan, dyslx_qc, dyslx_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dqtfldjrzc_qc, dqtfldjrzc_qm)*/dqtfldjrzc_qc!=0.0f || dqtfldjrzc_qm!=0.0f)
        GetZC_Data("其他非流动金融资产", bYuan, dqtfldjrzc_qc, dqtfldjrzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    if (/*!qFuzzyCompare(dkgcsjrzc_qc, dkgcsjrzc_qm)*/dkgcsjrzc_qc!=0.0f || dkgcsjrzc_qm!=0.0f)
        GetZC_Data("可供出售金融资产", bYuan, dkgcsjrzc_qc, dkgcsjrzc_qm, strLabel, strQCData, strQMData, n3DIndex, vecAllChart, vecNumbers, vecTContent);
    vecAllChart.push_back("    ]");
    strLabel  += "]";
    strQCData += "]";
    strQMData += "]";
    vecAllChart.push_back(strLabel);
    vecAllChart.push_back(strQCData);
    vecAllChart.push_back(strQMData);
    vecAllChart.push_back("    bar3d_zc_periods = [\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "金额\", \""
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) +"金额\"]");

    double max_val = *std::max_element(vecNumbers.begin(), vecNumbers.end());
    int n_max_val  = static_cast<int>(std::ceil(max_val / 100.0)) * 100;

    QString strTipColor;
    if (etheme == etheme_dark)
        strTipColor = "#fff";
    else
        strTipColor = "#333";

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    static int s_intTX_zc = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_zc;
    if (s_intTX_zc >= 2)
        s_intTX_zc = 0;
    if (!bHaveNegative && s_intTX_zc==0)
    {
        vecAllChart.push_back("    bar3d_zc = (");
        vecAllChart.push_back("        Bar3D(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add(series_name=\"\", data=zcfx_3ddata,");
        vecAllChart.push_back("            xaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=zcfx_categories),");
        vecAllChart.push_back("            yaxis3d_opts=opts.Axis3DOpts(type_=\"category\", data=bar3d_zc_periods),");
        vecAllChart.push_back("            zaxis3d_opts=opts.Axis3DOpts(type_=\"value\"),");
        vecAllChart.push_back("            grid3d_opts=opts.Grid3DOpts(width=150, height=70, depth=150),");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(opacity=1, border_width=0.0, border_color=\"rgba(255, 255, 255, 1)\"),");
        vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, position=\"top\",");
        vecAllChart.push_back("                formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '\\\\n' + period + '\\\\n' + params.data[2] + '万';}\"\"\" % (str(zcfx_categories), str(bar3d_zc_periods))),");
        vecAllChart.push_back("				   color=\"" + strTipColor + "\", font_size=14,),)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"资产期初期末对比情况\", pos_top=\"1%\", pos_left=\"42%\"),");
        strTemp.sprintf("%d", n_max_val);
        vecAllChart.push_back("            visualmap_opts=opts.VisualMapOpts(max_=" + strTemp + ",");
        vecAllChart.push_back("                range_color=[\"#313695\", \"#4575b4\", \"#74add1\", \"#abd9e9\", \"#e0f3f8\", \"#ffffbf\", \"#fee090\", \"#fdae61\", \"#f46d43\", \"#d73027\", \"#a50026\",],),");
        vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=JsCode(\"\"\"function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];");
        vecAllChart.push_back("                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '万';}\"\"\" % (str(zcfx_categories), str(bar3d_zc_periods)))),)");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("    zcfx_html = bar3d_zc.render_embed()");
    }
    else
    {
        vecAllChart.push_back("    zcfxqc_COLOR = \"" + strColor1 + "\"");
        vecAllChart.push_back("    zcfxqm_COLOR = \"" + strColor3 + "\"");
        vecAllChart.push_back("    zcfx_bar = (");
        vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add_xaxis(zcfx_categories)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", zcfx_qcdata, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=zcfxqc_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\", zcfx_qmdata, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=zcfxqm_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关资产科目汇总\", pos_left=\"43%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"63%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
        vecAllChart.push_back("    zcfx_html = zcfx_bar.render_embed()");
    }
    vecAllChart.push_back("");

    vecAllLine.push_back("            {zcfx_html}");
    vector<QString> vecTable = CWTJ_Base::GetSWZCTableHtml("", vecTContent, etheme);
    for (QString str : vecTable)
    {
        vecAllLine.push_back(str);
    }

    vecAllLine.push_back("			<h2 class=\"text-xl font-bold text-" + (QString)((etheme==etheme_dark)?"base-200":"primary") + " mt-4 mb-3 flex items-center\">\n"
                         "                <i class=\"fa fa-exclamation-triangle mr-3 text-xl text-primary\"></i>资产类税务风险分析\n"
                         "			</h2>");
    if (n3DIndex == 1)
        vecAllLine.push_back("			<div class=\"grid md:grid-cols-1 gap-6\">");
    else
        vecAllLine.push_back("			<div class=\"grid md:grid-cols-2 gap-6\">");

    int nCurrentIndex = 0;
    int nTotalCount   = n3DIndex;
    static int s_intContent_zc = CWTJ_Base::GetRandomInt(1);
    ++s_intContent_zc;
    if (s_intContent_zc >= 2)
        s_intContent_zc = 0;
    if (/*!qFuzzyCompare(dch_qc, dch_qm)*/dch_qc!=0.0f || dch_qm!=0.0f)
        GetZC_XM(cwbb, "存货", bYuan, dch_qc, dch_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dgdzc_qc, dgdzc_qm)*/dgdzc_qc!=0.0f || dgdzc_qm!=0.0f)
        GetZC_XM(cwbb, "固定资产", bYuan, dgdzc_qc, dgdzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dwxzc_qc, dwxzc_qm)*/dwxzc_qc!=0.0f || dwxzc_qm!=0.0f)
        GetZC_XM(cwbb, "无形资产", bYuan, dwxzc_qc, dwxzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(ddysdszc_qc, ddysdszc_qm)*/ddysdszc_qc!=0.0f || ddysdszc_qm!=0.0f)
        GetZC_XM(cwbb, "递延所得税资产", bYuan, ddysdszc_qc, ddysdszc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dcqgqtz_qc, dcqgqtz_qm)*/dcqgqtz_qc!=0.0f || dcqgqtz_qm!=0.0f)
        GetZC_XM(cwbb, "长期股权投资", bYuan, dcqgqtz_qc, dcqgqtz_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(djyxjrzc_qc, djyxjrzc_qm)*/djyxjrzc_qc!=0.0f || djyxjrzc_qm!=0.0f)
        GetZC_XM(cwbb, "交易性金融资产", bYuan, djyxjrzc_qc, djyxjrzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(djrzc_qc, djrzc_qm)*/djrzc_qc!=0.0f || djrzc_qm!=0.0f)
        GetZC_XM(cwbb, "以公允价值计量且其变动计入当期损益的金融资产", bYuan, djrzc_qc, djrzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dzqtz_qc, dzqtz_qm)*/dzqtz_qc!=0.0f || dzqtz_qm!=0.0f)
        GetZC_XM(cwbb, "债权投资", bYuan, dzqtz_qc, dzqtz_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dqtzqtz_qc, dqtzqtz_qm)*/dqtzqtz_qc!=0.0f || dqtzqtz_qm!=0.0f)
        GetZC_XM(cwbb, "其他债权投资", bYuan, dqtzqtz_qc, dqtzqtz_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dqtqygjtz_qc, dqtqygjtz_qm)*/dqtqygjtz_qc!=0.0f || dqtqygjtz_qm!=0.0f)
        GetZC_XM(cwbb, "其他权益工具投资", bYuan, dqtqygjtz_qc, dqtqygjtz_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dysjrzc_qc, dysjrzc_qm)*/dysjrzc_qc!=0.0f || dysjrzc_qm!=0.0f)
        GetZC_XM(cwbb, "衍生金融资产", bYuan, dysjrzc_qc, dysjrzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dysgl_qc, dysgl_qm)*/dysgl_qc!=0.0f || dysgl_qm!=0.0f)
        GetZC_XM(cwbb, "应收股利", bYuan, dysgl_qc, dysgl_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dyslx_qc, dyslx_qm)*/dyslx_qc!=0.0f || dyslx_qm!=0.0f)
        GetZC_XM(cwbb, "应收利息", bYuan, dyslx_qc, dyslx_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dqtfldjrzc_qc, dqtfldjrzc_qm)*/dqtfldjrzc_qc!=0.0f || dqtfldjrzc_qm!=0.0f)
        GetZC_XM(cwbb, "其他非流动金融资产", bYuan, dqtfldjrzc_qc, dqtfldjrzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    if (/*!qFuzzyCompare(dkgcsjrzc_qc, dkgcsjrzc_qm)*/dkgcsjrzc_qc!=0.0f || dkgcsjrzc_qm!=0.0f)
        GetZC_XM(cwbb, "可供出售金融资产", bYuan, dkgcsjrzc_qc, dkgcsjrzc_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx);
    GetZC_XM(cwbb, "存货", bYuan, dch_qc, dch_qm, nCurrentIndex, nTotalCount, vecAllLine, s_intContent_zc, etheme, ehy, eqylx, eqysx, true);
    vecAllLine.push_back("            </div>");

    ENUM_SW_FXDJ efxdj = efx_nofx;
    SWTJ_ZB swtjzb;
    strTemp = swtjzb.GetZC_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    return true;
}

void HistoricalTaxSource::GetZC_XM(CWBB& cwbb, QString strName, bool bYuan, double dqc, double dqm, int& nCurrentIndex, int nTotalCount, vector<QString>& vecAllLine, int nTXType,
                          ENUM_Report_Theme etheme, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, bool bLastOne/*=false*/)
{
    static vector<int> vecColorIndex;
    if (bLastOne)
    {
        vecColorIndex.clear();
        return;
    }
    if (vecColorIndex.empty())
    {
        for (int i=1; i<=15; ++i)
        {
            vecColorIndex.push_back(i);
        }
    }
    int nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    int nColor  = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    QString strColor;
    strColor.sprintf("tt%d", nColor);

    QStringList lstColor;
    if (etheme == etheme_dark)
        lstColor = QStringList({"#83a8fe", "#2EA3BF", "#95b20b", "#EF4444", "#ffa2ff", "#ea50f0", "#006fda", "#F59E0B", "#0bc325", "#8874ff", "#8f40f2", "#036d64", "#ffeb3b", "#a22200", "#2196f3"});
    else if (etheme == etheme_retro)
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2", "#8f40f2", "#0e1a79", "#9a5f0a", "#a22200", "#2196f3"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2", "#8f40f2", "#036d64", "#9a5f0a", "#a22200", "#2196f3"});
    QString strRealColor = lstColor.at(nColor-1);

    QStringList lstFa = {"credit-card", "credit-card-alt", "cny", "dollar", "cc-jcb", "money", "paypal", "cc-discover", "cc-mastercard", "google-wallet", "imdb"};
    static vector<QString> vecTX;
    if (vecTX.empty())
    {
        for (int i=0; i<lstFa.count(); ++i)
            vecTX.push_back(lstFa.at(i));
    }
    QString strTX;
    if (strName == "存货")
        strTX = "cubes";
    else if (strName == "固定资产")
        strTX = "building";
    else if (strName == "无形资产")
        strTX = "clone";
    else if (strName == "递延所得税资产")
        strTX = "history";
    else
    {
        nRandom = CWTJ_Base::GetRandomInt(vecTX.size()-1);
        strTX   = vecTX.at(nRandom);
        vecTX.erase(vecTX.begin()+nRandom);
    }

    ++nCurrentIndex;
    QStringList lstFX;
    SWTJ_ZB swtjzb;
    lstFX = swtjzb.GetZC_FXMS(cwbb, strName, dqc, dqm, ehy, eqylx, eqysx);

    if (nTXType == 0)
    {
        if (nTotalCount>1 && nTotalCount%2==1 && nCurrentIndex==nTotalCount) // 奇数的最后1个
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("			    <div class=\"rounded-xl p-5 card-shadow hover-lift md:col-span-2\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("			    <div class=\"rounded-xl p-5 card-shadow hover-lift md:col-span-2\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("			    <div class=\"bg-white rounded-xl p-5 card-shadow hover-lift md:col-span-2\">");
        }
        else
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("			    <div class=\"rounded-xl p-5 card-shadow hover-lift\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("			    <div class=\"rounded-xl p-5 card-shadow hover-lift\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("			    <div class=\"bg-white rounded-xl p-5 card-shadow hover-lift\">");
        }

        vecAllLine.push_back("			        <div class=\"flex items-center mb-4\">\n"
                             "			            <div class=\"w-12 h-12 rounded-full bg-" + strColor + "/10 flex items-center justify-center text-" + strColor + " mr-4\">\n"
                             "			                <i class=\"fa fa-" + strTX + " text-xl\"></i>\n"
                             "			            </div>\n"
                             "			            <h3 class=\"text-xl font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " \">" + strName + "</h3>\n"
                             "			        </div>\n"
                             "			        <div class=\"mb-4\">\n"
                             "			            <div class=\"flex justify-between items-center mb-2\">\n"
                             "			                <span class=\"text-neutral\">变动幅度</span>");
        if (dqc != 0.0f)
        {
            if (dqm > dqc)
                vecAllLine.push_back("			                <span class=\"text-2xl font-bold text-success\">" + CWTJ_Base::GetChangeBFB(dqm, dqc) + "</span>");
            else
                vecAllLine.push_back("			                <span class=\"text-2xl font-bold text-danger\">" + CWTJ_Base::GetChangeBFB(dqm, dqc) + "</span>");
        }
        else
        {
            if (dqm > 0.0f)
                vecAllLine.push_back("			                <span class=\"text-2xl font-bold text-success\">+100%</span>");
            else
                vecAllLine.push_back("			                <span class=\"text-2xl font-bold text-danger\">-100%</span>");
        }
        vecAllLine.push_back("			            </div>\n"
                             "			            <div class=\"w-full bg-gray-" + (QString)((etheme==etheme_dark)?"400":"200") + " rounded-full h-2.5\">");
        if (dqc != 0.0f)
        {
            if (qAbs(dqm-dqc)/qAbs(dqc) >= 1.0f)
            {
                if (dqm > dqc)
                    vecAllLine.push_back("			                <div class=\"bg-success h-2.5 rounded-full\" style=\"width: 100%\"></div>");
                else
                    vecAllLine.push_back("			                <div class=\"bg-danger h-2.5 rounded-full\" style=\"width: 100%\"></div>");
            }
            else
            {
                if (dqm > dqc)
                    vecAllLine.push_back("			                <div class=\"bg-success h-2.5 rounded-full\" style=\"width: "
                                         + CWTJ_Base::GetBFB(dqm-dqc, qAbs(dqc)) + "\"></div>");
                else
                    vecAllLine.push_back("			                <div class=\"bg-danger h-2.5 rounded-full\" style=\"width: "
                                         + CWTJ_Base::GetBFB(dqc-dqm, qAbs(dqc)) + "\"></div>");
            }
        }
        else
        {
            if (dqm > dqc)
                vecAllLine.push_back("			                <div class=\"bg-success h-2.5 rounded-full\" style=\"width: 100%\"></div>");
            else
                vecAllLine.push_back("			                <div class=\"bg-danger h-2.5 rounded-full\" style=\"width: 100%\"></div>");
        }
        vecAllLine.push_back("			            </div>\n"
                             "			            <div class=\"flex justify-between text-xs text-neutral mt-1\">\n"
                             "			                <span>" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + ": "
                             + CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc) + "万</span>\n"
                             "			                <span>" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + ": "
                             + CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm) + "万</span>\n"
                             "			            </div>\n"
                             "			        </div>\n"
                             "			        <h4 class=\"font-medium text-" + (QString)((etheme==etheme_dark)?"gray-300":"dark") + " mb-3 flex items-center\">\n"
                             "			            <i class=\"fa fa-exclamation-circle text-" + strColor + " mr-2\"></i>主要税务风险\n"
                             "			        </h4>\n"
                             "			        <ul style=\"font-size: 0.95rem;\" class=\"space-y-2 text-gray-" + (QString)((etheme==etheme_dark)?"400":"600") + "\">");
        for (int i=0; i<lstFX.count(); ++i)
        {
            vecAllLine.push_back("			            <li class=\"flex items-start\">\n"
                                 "			                <i class=\"fa fa-angle-right text-" + strColor + " mt-1 mr-2\"></i>\n"
                                 "			                <span>" + lstFX.at(i) + "。</span>\n"
                                 "			            </li>");
        }
        vecAllLine.push_back("			        </ul>\n"
                             "			    </div>");
    }
    else
    {
        if (nTotalCount>1 && nTotalCount%2==1 && nCurrentIndex==nTotalCount) // 奇数的最后1个
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("            <div class=\"md:col-span-2\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d); border-radius: 12px; "
                                     "padding: 25px; border: 1px solid #001624; box-shadow: 0 8px 20px rgba(27, 46, 69, 0.15);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("            <div class=\"md:col-span-2\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%); border-radius: 12px; "
                                     "padding: 25px; border: 1px solid #e9d8ab; box-shadow: 0 8px 20px rgba(235, 220, 170, 0.15);\">");
            else
                vecAllLine.push_back("            <div class=\"bg-" + strColor + "/5 rounded-xl border border-" + strColor + "/50 md:col-span-2\" style=\""
                                     "padding: 25px; box-shadow: 0 8px 20px " + CWTJ_Base::hexToRgba(strRealColor, 0.15) + ";\">");
        }
        else
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("            <div style=\"background: linear-gradient(to right, #0f1d2d, #07203d); border-radius: 12px; "
                                     "padding: 25px; border: 1px solid #001624; box-shadow: 0 8px 20px rgba(27, 46, 69, 0.15);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("            <div style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%); border-radius: 12px; "
                                     "padding: 25px; border: 1px solid #e9d8ab; box-shadow: 0 8px 20px rgba(235, 220, 170, 0.15);\">");
            else
                vecAllLine.push_back("            <div class=\"bg-" + strColor + "/5 rounded-xl border border-" + strColor + "/50\" style=\""
                                     "padding: 25px; box-shadow: 0 8px 20px " + CWTJ_Base::hexToRgba(strRealColor, 0.15) + ";\">");
        }

        vecAllLine.push_back("                <div style=\"display: flex; align-items: center; margin-bottom: 20px; border-bottom: 2px solid "
                             + CWTJ_Base::hexToRgba(strRealColor, 0.5) + "; padding-bottom: 10px;\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                    <div style=\"width: 50px; height: 50px; border-radius: 50%; background-color: #4c5770; display: flex; "
                                 "align-items: center; justify-content: center; margin-right: 15px;\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                    <div style=\"width: 50px; height: 50px; border-radius: 50%; background-color: #d7d3b7; display: flex; "
                                 "align-items: center; justify-content: center; margin-right: 15px;\">");
        else
            vecAllLine.push_back("                    <div class=\"bg-" + strColor + "/20\" style=\"width: 50px; height: 50px; border-radius: 50%; display: flex; "
                                 "align-items: center; justify-content: center; margin-right: 15px;\">");

        vecAllLine.push_back("                         <i class=\"fa fa-" + strTX + " text-2xl text-" + strColor + "\"></i>\n"
                             "                    </div>\n"
                             "                    <h3 style=\"font-size: 1.4rem; font-weight: 600; color: " + strRealColor + ";\">" + strName + "</h3>\n"
                             "                </div>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div style=\"background: linear-gradient(180deg, rgba(22,39,75,0.9) 0%, rgba(10,40,104,0.6) 100%); border-radius: 10px; "
                                 "padding: 15px; margin-bottom: 20px; backdrop-filter: blur(5px); border: 1px solid rgba(5,22,60,0.8); box-shadow: 0 3px 10px rgba(0,0,0,0.03);\">");
        else
            vecAllLine.push_back("                <div style=\"background: linear-gradient(180deg, rgba(255,255,255,0.9) 0%, rgba(255,255,255,0.6) 100%); border-radius: 10px; "
                                 "padding: 15px; margin-bottom: 20px; backdrop-filter: blur(5px); border: 1px solid rgba(255,255,255,0.8); box-shadow: 0 3px 10px rgba(0,0,0,0.03);\">");
        vecAllLine.push_back("                    <div style=\"display: flex; justify-content: space-between; align-items: center; margin-bottom: 12px;\">\n"
                             "                        <span class=\"text-" + strColor + "\" style=\"font-weight: 500; font-size: 0.95rem;\">变动幅度</span>");
        if (dqc != 0.0f)
        {
            if (dqm > dqc)
                vecAllLine.push_back("                        <span style=\"font-size: 1.4rem; font-weight: 600; color: #52c41a; text-shadow: 0 1px 2px rgba(82, 196, 26, 0.2);\">"
                                     + CWTJ_Base::GetChangeBFB(dqm, dqc) + "</span>");
            else
                vecAllLine.push_back("                        <span style=\"font-size: 1.4rem; font-weight: 600; color: #f5222d; text-shadow: 0 1px 2px rgba(82, 196, 26, 0.2);\">"
                                     + CWTJ_Base::GetChangeBFB(dqm, dqc) + "</span>");
        }
        else
        {
            if (dqm > 0.0f)
                vecAllLine.push_back("                        <span style=\"font-size: 1.4rem; font-weight: 600; color: #52c41a; text-shadow: 0 1px 2px rgba(82, 196, 26, 0.2);\">+100%</span>");
            else
                vecAllLine.push_back("                        <span style=\"font-size: 1.4rem; font-weight: 600; color: #f5222d; text-shadow: 0 1px 2px rgba(82, 196, 26, 0.2);\">-100%</span>");
        }
        vecAllLine.push_back("                    </div>\n"
                             "                    <div style=\"height: 7px; background-color: rgba(150, 220, 150, 0.2); border-radius: 4px; overflow: hidden;\">");
        if (dqc != 0.0f)
        {
            if (qAbs(dqm-dqc)/qAbs(dqc) >= 1.0f)
            {
                if (dqm > dqc)
                    vecAllLine.push_back("			                <div style=\"height: 100%; background: linear-gradient(90deg, #52c41a 0%, #7ccc55 100%); width: 100%; border-radius: "
                                         "3px; transition: width 1s ease-in-out;\"></div>");
                else
                    vecAllLine.push_back("			                <div style=\"height: 100%; background: linear-gradient(90deg, #f5222d 0%, #ff6b6b 100%); width: 100%; border-radius: "
                                         "3px; transition: width 1s ease-in-out;\"></div>");
            }
            else
            {
                if (dqm > dqc)
                    vecAllLine.push_back("			                <div style=\"height: 100%; background: linear-gradient(90deg, #52c41a 0%, #7ccc55 100%); width: "
                                         + CWTJ_Base::GetBFB(dqm-dqc, qAbs(dqc)) + "; border-radius: 3px; transition: width 1s ease-in-out;\"></div>");
                else
                    vecAllLine.push_back("			                <div style=\"height: 100%; background: linear-gradient(90deg, #f5222d 0%, #ff6b6b 100%); width: "
                                         + CWTJ_Base::GetBFB(dqc-dqm, qAbs(dqc)) + "; border-radius: 3px; transition: width 1s ease-in-out;\"></div>");
            }
        }
        else
        {
            if (dqm > dqc)
                vecAllLine.push_back("			                <div style=\"height: 100%; background: linear-gradient(90deg, #52c41a 0%, #7ccc55 100%); width: 100%; border-radius: "
                                     "3px; transition: width 1s ease-in-out;\"></div>");
            else
                vecAllLine.push_back("			                <div style=\"height: 100%; background: linear-gradient(90deg, #f5222d 0%, #ff6b6b 100%); width: 100%; border-radius: "
                                     "3px; transition: width 1s ease-in-out;\"></div>");
        }
        vecAllLine.push_back("                      </div>\n"
                             "                      <div class=\"text-" + strColor + "\" style=\"display: flex; justify-content: space-between; margin-top: 10px; font-size: 0.85rem; "
                                                                                     "opacity: 0.8;\">\n"
                             "                          <span style=\"display: flex; align-items: center;\"><i class=\"fa fa-calendar-o mr-1\"></i>"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + ": "
                             + CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc) + "万</span>\n"
                             "                          <span style=\"display: flex; align-items: center;\"><i class=\"fa fa-calendar-check-o mr-1\"></i>"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + ": "
                             + CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm) + "万</span>\n"
                             "                      </div>\n"
                             "                  </div>\n"
                             "                  <div>\n"
                             "                      <h4 class=\"text-" + strColor + "\"style=\"font-weight: 600; margin-bottom: 12px; display: flex; align-items: center;\">\n"
                             "                          <i class=\"fa fa-exclamation-circle mr-2\"></i>主要税务风险\n"
                             "                      </h4>\n"
                             "                      <ul class=\"text-gray-" + (QString)((etheme==etheme_dark)?"400":"600") + "\" style=\"padding-left: 0; margin: 0; font-size: 0.95rem;\">");
        for (int i=0; i<lstFX.count(); ++i)
        {
            vecAllLine.push_back("                          <li style=\"list-style-type: none; margin-bottom: 10px; padding-left: 24px; position: relative;\">\n"
                                 "                              <i class=\"fa fa-circle text-xs text-" + strColor + "\" style=\"position: absolute; left: 0; top: 6px;\"></i>\n"
                                 "                              <span>" + lstFX.at(i) + "。</span>\n"
                                 "                          </li>");
        }
        vecAllLine.push_back("                      </ul>\n"
                             "                  </div>\n"
                             "              </div>");
    }
}

void HistoricalTaxSource::GetZC_Data(QString strName, bool bYuan, double dqc, double dqm,
                            QString &strLabel, QString &strQCData, QString &strQMData, int &n3DIndex,
                            vector<QString> &vecAllChart, vector<double> &vecNumbers, vector<QStringList> &vecTContent)
{
    strLabel  += "\"" + strName + "\", ";
    strQCData += CWTJ_Base::GetStrDouble(bYuan?dqc/10000.0f:dqc) + ", ";
    strQMData += CWTJ_Base::GetStrDouble(bYuan?dqm/10000.0f:dqm) + ", ";
    QString strTemp;
    strTemp.sprintf("%d", n3DIndex++);
    vecAllChart.push_back("        [" + strTemp + ", 0, " + CWTJ_Base::GetStrDouble(bYuan?dqm/10000.0f:dqm) + "],");
    vecAllChart.push_back("        [" + strTemp + ", 1, " + CWTJ_Base::GetStrDouble(bYuan?dqc/10000.0f:dqc) + "],");
    vecNumbers.push_back(bYuan?dqm/10000.0f:dqm);
    vecNumbers.push_back(bYuan?dqc/10000.0f:dqc);

    QStringList lstTable;
    lstTable.append(strName);
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm));
    strTemp = CWTJ_Base::GetLocaleDouble(bYuan?(dqm-dqc)/10000.0f:(dqm-dqc));
    if (dqm > dqc)
        strTemp = "+" + strTemp;
    lstTable.append(strTemp);
    if (dqc != 0.0f)
        lstTable.append(CWTJ_Base::GetChangeBFB(dqm, dqc));
    else
        lstTable.append("--");
    vecTContent.push_back(lstTable);
}

bool HistoricalTaxSource::GetYJSF_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError,
                            ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    double dyjsf_qm = cwbb.zcfzb.GetValue("应交税费", false);
    if (dyjsf_qm == 0.0f)
        dyjsf_qm = cwbb.zcfzb.GetValue("应交税金", false);
    double dyjsf_qc = cwbb.zcfzb.GetValue("应交税费", true);
    if (dyjsf_qc == 0.0f)
        dyjsf_qc = cwbb.zcfzb.GetValue("应交税金", true);
    double dyysr  = 0.0f;
    double dsjjfj = 0.0f;
    double dsdsfy = 0.0f;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        dyysr  = cwbb.lrb.dyysr_sq;
        dsjjfj = cwbb.lrb.dsjjfj_sq;
        dsdsfy = cwbb.lrb.dsdsfy_sq;
    }
    else
    {
        dyysr  = cwbb.lrb.dyysr_bq;
        dsjjfj = cwbb.lrb.dsjjfj_bq;
        dsdsfy = cwbb.lrb.dsdsfy_bq;
    }
    bool bYuan = (cwbb.zcfzb.strDW=="元");

    if (dyjsf_qc==0.0f && dyjsf_qm==0.0f)
    {
        vecAllLine.push_back("        <div class=\"section\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
        else
            vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
        vecAllLine.push_back("                <i class=\"fa fa-external-link-square text-primary mr-3\"></i>应交税费税务风险分析");
        vecAllLine.push_back("            </h1>");
        vecAllLine.push_back("            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"200":"600") + " text-lg\">应交税费期初期末均为 0，暂无需分析</p>");
        vecAllLine.push_back("        </div>");
        vecAllLine.push_back("");

        return true;
    }

    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-external-link-square text-primary mr-3\"></i>应交税费税务风险分析");
    vecAllLine.push_back("            </h1>");

    vecAllLine.push_back("            <section class=\"mb-2\">\n"
                         "                <h2 class=\"text-2xl font-bold mb-6 text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " flex items-center\">\n"
                         "                    <i class=\"fa fa-flag text-primary mr-3\"></i>核心数据概览\n"
                         "                </h2>");
    vecAllLine.push_back("                <div class=\"grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-6\">");

    vector<int> vecColorIndex;
    for (int i=1; i<=10; ++i)
    {
        vecColorIndex.push_back(i);
    }
    int nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    int nColorIndex = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    QString strColor;
    strColor.sprintf("tt%d", nColorIndex);
    QStringList lstFa = {"calculator", "check-square-o", "area-chart", "random"};
    nRandom = CWTJ_Base::GetRandomInt(lstFa.count()-1);
    QString strFa = lstFa.at(nRandom);
    lstFa.removeAt(nRandom);

    QString strTemp, strValue;
    if ((bYuan&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        strValue = CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) + "万";
    else
        strValue = CWTJ_Base::GetLocaleDouble(dyjsf_qm) + "元";
    if (etheme == etheme_dark)
        vecAllLine.push_back("                    <div class=\"rounded-xl p-6 card-shadow hover-lift\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                    <div class=\"rounded-xl p-6 card-shadow hover-lift\" style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
    else
        vecAllLine.push_back("                    <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">");
    vecAllLine.push_back("                        <div class=\"flex justify-between items-start mb-4\">\n"
                         "                            <div>\n"
                         "                                <p class=\"text-gray-500 font-medium\">期末应交税费</p>\n"
                         "                                <h3 class=\"text-3xl font-bold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " mt-1\">¥" + strValue + "</h3>\n"
                         "                            </div>\n"
                         "                            <div class=\"bg-" + strColor + "/10 p-3 rounded-lg\">\n"
                         "                                <i class=\"fa fa-" + strFa + " text-" + strColor + " text-xl\"></i>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-center\">");
    if (dyjsf_qc != 0.0f)
    {
        if (dyjsf_qm > dyjsf_qc)
        {
            vecAllLine.push_back("                            <span class=\"text-success font-medium flex items-center\">\n"
                                 "                                <i class=\"fa fa-arrow-up mr-1\"></i>" + CWTJ_Base::GetBFB(dyjsf_qm-dyjsf_qc, qAbs(dyjsf_qc)) + "\n"
                                 "                            </span>\n"
                                 "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "上升</span>");
        }
        else if (dyjsf_qm < dyjsf_qc)
        {
            vecAllLine.push_back("                            <span class=\"text-danger font-medium flex items-center\">\n"
                                 "                                <i class=\"fa fa-arrow-down mr-1\"></i>" + CWTJ_Base::GetBFB(dyjsf_qc-dyjsf_qm, qAbs(dyjsf_qc)) + "\n"
                                 "                            </span>\n"
                                 "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "下降</span>");
        }
        else
        {
            vecAllLine.push_back("                            <span class=\"text-primary font-medium flex items-center\">\n"
                                 "                                <i class=\"fa fa-ellipsis-h mr-1\"></i>0%\n"
                                 "                            </span>\n"
                                 "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "持平</span>");
        }
    }
    else // 期初为0，那么期末是不可能为0的
    {
        if (dyjsf_qm > dyjsf_qc)
        {
            vecAllLine.push_back("                            <span class=\"text-success font-medium flex items-center\">\n"
                                 "                                <i class=\"fa fa-arrow-up mr-1\"></i>" + strValue + "\n"
                                 "                            </span>\n"
                                 "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "增长</span>");
        }
        else if (dyjsf_qm < dyjsf_qc)
        {
            vecAllLine.push_back("                            <span class=\"text-danger font-medium flex items-center\">\n"
                                 "                                <i class=\"fa fa-arrow-down mr-1\"></i>" + strValue.remove("-") + "\n"
                                 "                            </span>\n"
                                 "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "减少</span>");
        }
    }
    vecAllLine.push_back("                        </div>\n"
                         "                    </div>");

    if (cwbb.lrb.bSQIsBNLJ)
        strTemp = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
    else
        strTemp = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName);
    GetYJSF_Card(cwbb, bYuan, dyysr, cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq, strTemp+"营业收入", vecAllLine, vecColorIndex, lstFa, etheme);
    GetYJSF_Card(cwbb, bYuan, dsjjfj, cwbb.lrb.dsjjfj_bq, cwbb.lrb.dsjjfj_sq, "税金及附加", vecAllLine, vecColorIndex, lstFa, etheme);
    GetYJSF_Card(cwbb, bYuan, dsdsfy, cwbb.lrb.dsdsfy_bq, cwbb.lrb.dsdsfy_sq, "所得税费用", vecAllLine, vecColorIndex, lstFa, etheme);
    vecAllLine.push_back("                </div>\n"
                         "            </section>");

    vecAllLine.push_back("            <section class=\"mb-2\">\n"
                         "                <h2 class=\"text-2xl font-bold mb-2 mt-6 text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " flex items-center\">\n"
                         "                    <i class=\"fa fa-area-chart text-primary mr-3\"></i>相关数据变动分析\n"
                         "                </h2>\n"
                         "                {yjsf_html}");
    vecAllLine.push_back("            </section>");

    SWTJ_ZB swtjzb;
    QStringList lstTitle, lstSubTitle;
    vector<QStringList> vecMS;
    QStringList lstColor;
    if (etheme == etheme_dark)
        lstColor = QStringList({"#83a8fe", "#2EA3BF", "#95b20b", "#EF4444", "#ffa2ff", "#ea50f0", "#006fda", "#F59E0B", "#0bc325", "#8874ff", "#8f40f2", "#036d64", "#ffeb3b", "#a22200", "#2196f3"});
    else if (etheme == etheme_retro)
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2", "#8f40f2", "#0e1a79", "#9a5f0a", "#a22200", "#2196f3"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2", "#8f40f2", "#036d64", "#9a5f0a", "#a22200", "#2196f3"});

    if (swtjzb.GetYJSF_FXMS(cwbb, lstTitle, lstSubTitle, vecMS, ehy, eqylx, eqysx))
    {
        vecColorIndex.clear();
        for (int i=1; i<=10; ++i)
            vecColorIndex.push_back(i);

        strTemp.sprintf("%d", lstTitle.count());
        vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-" + strTemp + " gap-8\">");

        static int s_intContent_yjsf = CWTJ_Base::GetRandomInt(2);
        ++s_intContent_yjsf;
        if (s_intContent_yjsf >= 3)
            s_intContent_yjsf = 0;
        QStringList lstInfo = {"重点关注", "异常分析", "专项分析", "风险分析"};
        QString strInfo = lstInfo.at(CWTJ_Base::GetRandomInt(lstInfo.count()-1));

        if (s_intContent_yjsf == 0)
        {
            for (int i=0; i<lstTitle.count(); ++i)
            {
                nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
                nColorIndex = vecColorIndex.at(nRandom);
                vecColorIndex.erase(vecColorIndex.begin()+nRandom);
                strColor.sprintf("%d", nColorIndex);

                if (etheme == etheme_dark)
                    vecAllLine.push_back("                <div class=\"rounded-2xl overflow-hidden shadow-lg card-hover flex flex-col h-full border border-gray-800\">");
                else if (etheme == etheme_retro)
                    vecAllLine.push_back("                <div class=\"rounded-2xl overflow-hidden shadow-lg card-hover flex flex-col h-full border border-gray-300\">");
                else
                    vecAllLine.push_back("                <div class=\"rounded-2xl overflow-hidden shadow-lg card-hover flex flex-col h-full border border-gray-100\">");
                vecAllLine.push_back("                    <div class=\"card-header-" + strColor + " p-6 text-" + (QString)((etheme==etheme_dark)?"gray-50":"white") + "\">\n"
                                     "                        <h3 class=\"text-[clamp(1rem,1.5vw,1.2rem)] font-bold\">" + lstTitle.at(i) + "</h3>\n"
                                     "                    </div>");
                if (etheme == etheme_dark)
                    vecAllLine.push_back("                    <div class=\"p-6 flex-grow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
                else if (etheme == etheme_retro)
                    vecAllLine.push_back("                    <div class=\"p-6 flex-grow\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
                else
                    vecAllLine.push_back("                    <div class=\"bg-white p-6 flex-grow\">");
                vecAllLine.push_back("                        <h3 class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"700")
                                     + " text-base font-medium mb-4 mt-[-8px]\">" + lstSubTitle.at(i) + "</h3>\n"
                                     "                        <div class=\"space-y-3\">");
                for (int j=0; j<vecMS.at(i).size(); ++j)
                {
                    vecAllLine.push_back("                            <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"400":"600") + " text-sm flex items-start\">\n"
                                         "                                <i class=\"fa fa-check-circle mt-1 mr-2 text-primary\"></i>\n"
                                         "                                " + vecMS.at(i).at(j) + "\n"
                                         "                            </p>");
                }
                vecAllLine.push_back("                        </div>\n"
                                     "                    </div>\n"
                                     "                </div>");
            }
        }
        else if (s_intContent_yjsf == 1)
        {
            for (int i=0; i<lstTitle.count(); ++i)
            {
                nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
                nColorIndex = vecColorIndex.at(nRandom);
                vecColorIndex.erase(vecColorIndex.begin()+nRandom);
                strColor.sprintf("%d", nColorIndex);
                QString strRandomColor = lstColor.at(nColorIndex);

                vecAllLine.push_back("                <div style=\"border: 3px double " + CWTJ_Base::hexToRgba(strRandomColor, 0.8) + ";"
                                     " background: " + CWTJ_Base::hexToRgba(strRandomColor, 0.03) + "; padding: 1.5rem; margin: 1rem 0; border-radius: 0; position: relative;\">");
                vecAllLine.push_back("                    <div style=\"position: absolute; top: 0; right: 0; background: " + strRandomColor + "; color: white; "
                                     "padding: 0.25rem 1rem; font-size: 0.8rem;\">" + strInfo + "</div>");
                vecAllLine.push_back("                    <h3 style=\"color: " + strRandomColor + "; font-size: 1.15rem; margin: 1rem 0 0.5rem; letter-spacing: 0.05rem;\">"
                                     + lstTitle.at(i) + "</h3>");
                vecAllLine.push_back("                    <p style=\"color: " + (QString)((etheme==etheme_dark)?"#e3e3e3":"#3c3e41") + ";"
                                     " margin-bottom: 1rem; font-size: 1.0rem\">" + lstSubTitle.at(i) + "</p>");
                vecAllLine.push_back("                    <div style=\"padding-left: 1.5rem; border-left: 2px solid " + CWTJ_Base::hexToRgba(strRandomColor, 0.5) + ";\">");
                for (int j=0; j<vecMS.at(i).size(); ++j)
                {
                    QString strIndex;
                    strIndex.sprintf("%d", j+1);
                    vecAllLine.push_back("                        <p style=\"margin: 0.5rem 0; font-size: 0.9rem; color: " + (QString)((etheme==etheme_dark)?"#c4c4c4":"#727477") + ";\">"
                                         + strIndex + ". " + vecMS.at(i).at(j) + "。</p>");
                }
                vecAllLine.push_back("                    </div>\n"
                                     "                </div>");
            }
        }
        else
        {
            for (int i=0; i<lstTitle.count(); ++i)
            {
                nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
                nColorIndex = vecColorIndex.at(nRandom);
                vecColorIndex.erase(vecColorIndex.begin()+nRandom);
                strColor.sprintf("%d", nColorIndex);
                QString strRandomColor = lstColor.at(nColorIndex);

                vecAllLine.push_back("                <div style=\"border: 3px solid " + CWTJ_Base::hexToRgba(strRandomColor, 0.8) + ";"
                                     " background: " + CWTJ_Base::hexToRgba(strRandomColor, 0.03) + "; padding: 1.5rem; margin: 1rem 0; border-radius: 0; position: relative;\">");
                vecAllLine.push_back("                    <div style=\"position: absolute; bottom: 0; left: 0; right: 0; background: " + strRandomColor + "; color: white; "
                                     "padding: 0.25rem 1rem; font-size: 0.8rem; text-align: center;\">" + strInfo + "</div>");
                vecAllLine.push_back("                    <h3 style=\"color: " + strRandomColor + "; font-size: 1.15rem; margin: 0 0 0.5rem; font-weight: 700;\">"
                                     + lstTitle.at(i) + "</h3>");
                vecAllLine.push_back("                    <p style=\"color: " + (QString)((etheme==etheme_dark)?"#e3e3e3":"#3c3e41") + ";"
                                     " margin-bottom: 1rem;; font-size: 1.0rem\">" + lstSubTitle.at(i) + "</p>");
                vecAllLine.push_back("                    <div style=\"padding-left: 1.5rem; border-left: 2px solid " + CWTJ_Base::hexToRgba(strRandomColor, 0.5) + ";\">");
                for (int j=0; j<vecMS.at(i).size(); ++j)
                {
                    QString strIndex;
                    strIndex.sprintf("%d", j+1);
                    vecAllLine.push_back("                        <p style=\"margin: 0.5rem 0; font-size: 0.9rem; color: " + (QString)((etheme==etheme_dark)?"#c4c4c4":"#727477") + ";\">"
                                         + strIndex + ". " + vecMS.at(i).at(j) + "。</p>");
                }
                vecAllLine.push_back("                    </div>\n"
                                     "                </div>");
            }
        }

        vecAllLine.push_back("            </div>");
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetYJSF_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);

    vecAllChart.push_back("    yjsf_categories = [\"应交税费\"]");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
    {
        vecAllChart.push_back("    yjsf_qcdata = [" + CWTJ_Base::GetStrDouble(bYuan?dyjsf_qc/10000.0f:dyjsf_qc)+ "]");
        vecAllChart.push_back("    yjsf_qmdata = [" + CWTJ_Base::GetStrDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm)+ "]");
    }
    else
    {
        vecAllChart.push_back("    yjsf_qcdata = [" + CWTJ_Base::GetStrDouble(dyjsf_qc)+ "]");
        vecAllChart.push_back("    yjsf_qmdata = [" + CWTJ_Base::GetStrDouble(dyjsf_qm)+ "]");
    }
    vecAllChart.push_back("    yjsfqc_COLOR = \"" + strColor1 + "\"");
    vecAllChart.push_back("    yjsfqm_COLOR = \"" + strColor2 + "\"");
    vecAllChart.push_back("    yjsf_bar = (");
    vecAllChart.push_back("	   Bar()");
    vecAllChart.push_back("        .add_xaxis(yjsf_categories)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", yjsf_qcdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=yjsfqc_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\",");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    else
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '元';}\"\"\")), bar_max_width=45)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\", yjsf_qmdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=yjsfqm_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\",");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    else
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '元';}\"\"\")), bar_max_width=45)");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"应交税费期初期末对比\", pos_left=\"17%\", pos_top=\"1%\"),");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    else
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");

    vecAllChart.push_back("    yjsf_cs_categories = [\"营业收入\", \"税金及附加\", \"所得税费用\"]");
    QString strDW;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if ((bYuan&&(qAbs(cwbb.lrb.dyysr_sq)>=100.0f||cwbb.lrb.dyysr_sq==0.0f)&&(qAbs(cwbb.lrb.dsjjfj_sq)>=100.0f||cwbb.lrb.dsjjfj_sq==0.0f)
             &&(qAbs(cwbb.lrb.dsdsfy_sq)>=100.0f||cwbb.lrb.dsdsfy_sq==0.0f)) || !bYuan)
        {
            strDW = "万";
            vecAllChart.push_back("    yjsf_cs_sqdata = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsjjfj_sq/10000.0f:cwbb.lrb.dsjjfj_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq) + "]");
        }
        else
        {
            strDW = "元";
            vecAllChart.push_back("    yjsf_cs_sqdata = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(cwbb.lrb.dsjjfj_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(cwbb.lrb.dsdsfy_sq) + "]");
        }
    }
    else
    {
        if ((bYuan&&(qAbs(cwbb.lrb.dyysr_bq)>=100.0f||cwbb.lrb.dyysr_bq==0.0f)&&(qAbs(cwbb.lrb.dsjjfj_bq)>=100.0f||cwbb.lrb.dsjjfj_bq==0.0f)
             &&(qAbs(cwbb.lrb.dsdsfy_bq)>=100.0f||cwbb.lrb.dsdsfy_bq==0.0f)&&(qAbs(cwbb.lrb.dyysr_sq)>=100.0f||cwbb.lrb.dyysr_sq==0.0f)
             &&(qAbs(cwbb.lrb.dsjjfj_sq)>=100.0f||cwbb.lrb.dsjjfj_sq==0.0f)&&(qAbs(cwbb.lrb.dsdsfy_sq)>=100.0f||cwbb.lrb.dsdsfy_sq==0.0f)) || !bYuan)
        {
            strDW = "万";
            vecAllChart.push_back("    yjsf_cs_bqdata = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsjjfj_bq/10000.0f:cwbb.lrb.dsjjfj_bq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq) + "]");
            vecAllChart.push_back("    yjsf_cs_sqdata = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsjjfj_sq/10000.0f:cwbb.lrb.dsjjfj_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq) + "]");
        }
        else
        {
            strDW = "元";
            vecAllChart.push_back("    yjsf_cs_bqdata = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq) + ", "
                                  + CWTJ_Base::GetStrDouble(cwbb.lrb.dsjjfj_bq) + ", "
                                  + CWTJ_Base::GetStrDouble(cwbb.lrb.dsdsfy_bq) + "]");
            vecAllChart.push_back("    yjsf_cs_sqdata = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(cwbb.lrb.dsjjfj_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(cwbb.lrb.dsdsfy_sq) + "]");
        }
    }
    vecAllChart.push_back("    yjsf_cs_sq_COLOR = \"" + strColor3 + "\"");
    vecAllChart.push_back("    yjsf_cs_bq_COLOR = \"" + strColor4 + "\"");
    vecAllChart.push_back("    yjsf_cs_bar = (");
    vecAllChart.push_back("	   Bar()");
    vecAllChart.push_back("        .add_xaxis(yjsf_cs_categories)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\", yjsf_cs_sqdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=yjsf_cs_sq_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, "
                          "font_weight=\"bold\",");
    vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '" + strDW + "';}\"\"\")), bar_max_width=45)");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\", yjsf_cs_bqdata, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=yjsf_cs_bq_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, "
                              "font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '" + strDW + "';}\"\"\")), bar_max_width=45)");
    }
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"其他相关数据\", pos_left=\"68%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(" + strDW + ")\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"79%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
    vecAllChart.push_back("    grid_yjsf = (");
    vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
    vecAllChart.push_back("        .add(yjsf_bar, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\"))");
    vecAllChart.push_back("        .add(yjsf_cs_bar, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"3%\", pos_top=\"12%\", pos_bottom=\"14%\"))");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    yjsf_html = grid_yjsf.render_embed()");
    vecAllChart.push_back("");

    return true;
}

// 得到应交税费的卡片样式
void HistoricalTaxSource::GetYJSF_Card(CWBB &cwbb, bool bYuan, double dValue, double dbq, double dsq, QString strName, vector<QString> &vecAllLine, vector<int>& vecColorIndex, QStringList& lstFa,
                              ENUM_Report_Theme etheme)
{
    QString strValue;
    if ((bYuan&&(qAbs(dValue)>=100.0f||dValue==0.0f)) || !bYuan)
        strValue = CWTJ_Base::GetLocaleDouble(bYuan?dValue/10000.0f:dValue) + "万";
    else
        strValue = CWTJ_Base::GetLocaleDouble(dValue) + "元";

    int nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    int nColor  = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    QString strColor;
    strColor.sprintf("tt%d", nColor);

    nRandom = CWTJ_Base::GetRandomInt(lstFa.count()-1);
    QString strFa;
    strFa = lstFa.at(nRandom);
    lstFa.removeAt(nRandom);

    if (etheme == etheme_dark)
        vecAllLine.push_back("                    <div class=\"rounded-xl p-6 card-shadow hover-lift\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                    <div class=\"rounded-xl p-6 card-shadow hover-lift\" style=\"background: linear-gradient(180deg, #efebe6 30%, #e6ddce 100%);\">");
    else
        vecAllLine.push_back("                    <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">");
    vecAllLine.push_back("                        <div class=\"flex justify-between items-start mb-4\">\n"
                         "                            <div>\n"
                         "                                <p class=\"text-gray-500 font-medium\">" + strName + "</p>\n"
                         "                                <h3 class=\"text-3xl font-bold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " mt-1\">¥" + strValue + "</h3>\n"
                         "                            </div>\n"
                         "                            <div class=\"bg-" + strColor + "/10 p-3 rounded-lg\">\n"
                         "                                <i class=\"fa fa-" + strFa + " text-" + strColor + " text-xl\"></i>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-center\">");
    if (!cwbb.lrb.bSQIsBNLJ) // 有上期本期对比情况
    {
        if (dsq != 0.0f)
        {
            if (dbq > dsq)
            {
                vecAllLine.push_back("                            <span class=\"text-success font-medium flex items-center\">\n"
                                     "                                <i class=\"fa fa-arrow-up mr-1\"></i>"
                                     + CWTJ_Base::GetBFB(dbq-dsq, qAbs(dsq)) + "\n"
                                     "                            </span>\n"
                                     "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "上升</span>");
            }
            else if (dbq < dsq)
            {
                vecAllLine.push_back("                            <span class=\"text-danger font-medium flex items-center\">\n"
                                     "                                <i class=\"fa fa-arrow-down mr-1\"></i>"
                                     + CWTJ_Base::GetBFB(dsq-dbq, qAbs(dsq)) + "\n"
                                     "                            </span>\n"
                                     "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "下降</span>");
            }
            else
            {
                vecAllLine.push_back("                            <span class=\"text-primary font-medium flex items-center\">\n"
                                     "                                <i class=\"fa fa-ellipsis-h mr-1\"></i>0%\n"
                                     "                            </span>\n"
                                     "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "持平</span>");
            }
        }
        else
        {
            if (dbq > dsq)
            {
                vecAllLine.push_back("                            <span class=\"text-success font-medium flex items-center\">\n"
                                     "                                <i class=\"fa fa-arrow-up mr-1\"></i>" + strValue + "\n"
                                     "                            </span>\n"
                                     "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "增长</span>");
            }
            else if (dbq < dsq)
            {
                vecAllLine.push_back("                            <span class=\"text-danger font-medium flex items-center\">\n"
                                     "                                <i class=\"fa fa-arrow-down mr-1\"></i>" + strValue.remove("-") + "\n"
                                     "                            </span>\n"
                                     "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "减少</span>");
            }
            else
            {
                vecAllLine.push_back("                            <span class=\"text-primary font-medium flex items-center\">\n"
                                     "                                <i class=\"fa fa-ellipsis-h mr-1\"></i>0\n"
                                     "                            </span>\n"
                                     "                            <span class=\"text-gray-500 text-sm ml-2\">较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "持平</span>");
            }
        }
    }
    else // 没有上期本期对比，是本月、本年累计的情况
    {
        if ((bYuan&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strValue = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strValue = CWTJ_Base::GetLocaleDouble(dbq) + "元";
        vecAllLine.push_back("                            <span class=\"text-primary font-medium flex items-center\">\n"
                             "                                <i class=\"fa fa-ellipsis-h mr-1\"></i>" + strValue + "\n"
                             "                            </span>\n"
                             "                            <span class=\"text-gray-500 text-sm ml-2\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "金额</span>");
    }
    vecAllLine.push_back("                        </div>\n"
                         "                    </div>");
}

// 利润表相关参数的分析
bool HistoricalTaxSource::GetLRCS_FX(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError,
                            ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    int nHaveValueCount = 0;
    QStringList lstLabels, lstSQBQName, lstData; // 自绘图形用的
    QString strTemp, strValue, strLine;
    bool bYuan = (cwbb.lrb.strDW=="元");
    lstSQBQName.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName));
    if (!cwbb.lrb.bSQIsBNLJ)
        lstSQBQName.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName));
    vector<QStringList> vecTContent;
    QStringList lstTable;
    lstTable.append("科目名称");
    lstTable.append(cwbb.lrb.strSQName);
    lstTable.append(cwbb.lrb.strBQName);
    vecTContent.push_back(lstTable);
    double dTotalSQ  = 0.0f;
    double dTotalBQ  = 0.0f;
    double dqtsy     = 0.0f;
    double dtzsy     = 0.0f;
    double djcktqsy  = 0.0f;
    double dgyjzbdsy = 0.0f;
    double dxyjzss   = 0.0f;
    double dzcjzss   = 0.0f;
    double dzcczsy   = 0.0f;

    QString strSQ, strBQ;
    GetLRCS_Data(cwbb, "其他收益", bYuan, cwbb.lrb.dqtsy_sq, cwbb.lrb.dqtsy_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dqtsy);
    GetLRCS_Data(cwbb, "投资收益", bYuan, cwbb.lrb.dtzsy_sq, cwbb.lrb.dtzsy_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dtzsy);
    GetLRCS_Data(cwbb, "净敞口套期收益", bYuan, cwbb.lrb.djcktqsy_sq, cwbb.lrb.djcktqsy_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, djcktqsy);
    GetLRCS_Data(cwbb, "公允价值变动收益", bYuan, cwbb.lrb.dgyjzbdsy_sq, cwbb.lrb.dgyjzbdsy_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dgyjzbdsy);
    GetLRCS_Data(cwbb, "信用减值损失", bYuan, cwbb.lrb.dxyjzss_sq, cwbb.lrb.dxyjzss_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dxyjzss);
    GetLRCS_Data(cwbb, "资产减值损失", bYuan, cwbb.lrb.dzcjzss_sq, cwbb.lrb.dzcjzss_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dzcjzss);
    GetLRCS_Data(cwbb, "资产处置收益", bYuan, cwbb.lrb.dzcczsy_sq, cwbb.lrb.dzcczsy_bq, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dzcczsy);

    if (strSQ.right(2) == ", ")
        strSQ = strSQ.left(strSQ.length()-2);
    if (strBQ.right(2) == ", ")
        strBQ = strBQ.left(strBQ.length()-2);
    lstData.append(strSQ);
    if (!cwbb.lrb.bSQIsBNLJ)
        lstData.append(strBQ);
    lstTable.clear();
    lstTable.append("合计");
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dTotalSQ/10000.0f:dTotalSQ));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dTotalBQ/10000.0f:dTotalBQ));
    vecTContent.push_back(lstTable);

    if (nHaveValueCount == 0)
        return true;

    vecAllLine.push_back("        <div class=\"section\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-100 mb-2 flex items-center\">");
    else
        vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-magnet text-primary mr-3\"></i>利润表相关收益指标税务风险分析");
    vecAllLine.push_back("            </h1>");

    static int s_intTX_lrcs = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_lrcs;
    if (s_intTX_lrcs >= 2)
        s_intTX_lrcs = 0;
    if (nHaveValueCount<=2 || s_intTX_lrcs==0)
    {
        vector<QString> vecSrcipt;
        vecSrcipt = CWTJ_Base::GetBarScript("LRCS_bar", lstLabels, lstSQBQName, lstData, etheme);
        for (QString str : vecSrcipt)
        {
            vecAllScript.push_back(str);
        }

        vecAllLine.push_back("            <div class=\"grid grid-cols-1 lg:grid-cols-3 gap-6\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"lg:col-span-2 rounded-xl p-5 card-shadow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"lg:col-span-2 rounded-xl p-5 card-shadow\">");
        else
            vecAllLine.push_back("                <div class=\"lg:col-span-2 bg-white rounded-xl p-5 card-shadow\">");
        vecAllLine.push_back("                    <h2 class=\"text-lg font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " mb-4 flex items-center\">\n"
                             "                        <i class=\"fa fa-line-chart text-primary mr-2\"></i>相关指标（单位：万元）\n"
                             "                    </h2>\n"
                             "                    <div class=\"h-80\">\n"
                             "                        <canvas id=\"LRCS_bar\"></canvas>\n"
                             "                    </div>\n"
                             "                </div>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                <div class=\"rounded-xl p-5 card-shadow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                <div class=\"rounded-xl p-5 card-shadow\">");
        else
            vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-5 card-shadow\">");
        vecAllLine.push_back("                    <h2 class=\"text-lg font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " mb-4 flex items-center\">\n"
                             "                        <i class=\"fa fa-table text-primary mr-2\"></i>详细数据（单位：万元）\n"
                             "                    </h2>");
        vector<QString> vecTable = CWTJ_Base::GetSYZTablHtml("", vecTContent, etheme);
        for (QString str : vecTable)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>\n"
                             "            </div>");
    }
    else
    {
        strLine = "    lrcs_categories = [";
        for (int i=0; i<lstLabels.count(); ++i)
        {
            strLine += "\"" + lstLabels.at(i) + "\", ";
        }
        strLine += "]";
        vecAllChart.push_back(strLine);
        strLine = "    lrcs_sq_data = [";
        strLine += lstData.at(0);
        strLine += "]";
        vecAllChart.push_back(strLine);
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            strLine = "    lrcs_bq_data = [";
            strLine += lstData.at(1);
            strLine += "]";
            vecAllChart.push_back(strLine);
        }

        QString strColor1, strColor2, strColor3, strColor4;
        CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
        vecAllChart.push_back("    lrcs_sq_COLOR = \"" + strColor1 + "\"");
        vecAllChart.push_back("    lrcs_bq_COLOR = \"" + strColor2 + "\"");
        vecAllChart.push_back("    lrcs_bar = (");
        vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1100px\", height=\"500px\"))");
        vecAllChart.push_back("        .add_xaxis(lrcs_categories)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\", lrcs_sq_data, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=lrcs_sq_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)");
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\", lrcs_bq_data, ");
            vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=lrcs_bq_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\",");
            vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)");
        }
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关指标汇总\", pos_left=\"45%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"57%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
        vecAllChart.push_back("    lrcs_html = lrcs_bar.render_embed()");
        vecAllChart.push_back("");

        vecAllLine.push_back("            {lrcs_html}");
    }

    vecAllLine.push_back("            <h3 class=\"text-xl font-bold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " mb-3 mt-4 flex items-center\">\n"
                         "                <i class=\"fa fa-list-alt mr-2 text-primary\"></i>重点科目税务风险分析\n"
                         "            </h3>");

    QStringList lstFa = {"credit-card", "credit-card-alt", "cny", "dollar", "cc-jcb", "money", "paypal", "cc-discover", "cc-mastercard", "google-wallet"};
    int nCurrentIndex = 0;
    if (etheme == etheme_dark)
        vecAllLine.push_back("            <div class=\"rounded-xl p-5 mb-3 card-shadow hover-lift transition-all duration-300\""
                             " style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("            <div class=\"rounded-xl p-5 mb-3 card-shadow hover-lift transition-all duration-300\""
                             " style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
    else
        vecAllLine.push_back("            <div class=\"bg-white rounded-xl p-5 mb-3 card-shadow hover-lift transition-all duration-300\">");

    vector<int> vecColorIndex;
    for (int i=0; i<7; ++i)
    {
        vecColorIndex.push_back(i);
    }
    static int s_intContent_lrcs = CWTJ_Base::GetRandomInt(1);
    ++s_intContent_lrcs;
    if (s_intContent_lrcs >= 2)
        s_intContent_lrcs = 0;
    if (dqtsy != 0.0f)
        GetLRCS_XM(cwbb, "其他收益", bYuan, cwbb.lrb.dqtsy_bq, cwbb.lrb.dqtsy_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    if (dtzsy != 0.0f)
        GetLRCS_XM(cwbb, "投资收益", bYuan, cwbb.lrb.dtzsy_bq, cwbb.lrb.dtzsy_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    if (djcktqsy != 0.0f)
        GetLRCS_XM(cwbb, "净敞口套期收益", bYuan, cwbb.lrb.djcktqsy_bq, cwbb.lrb.djcktqsy_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    if (dgyjzbdsy != 0.0f)
        GetLRCS_XM(cwbb, "公允价值变动收益", bYuan, cwbb.lrb.dgyjzbdsy_bq, cwbb.lrb.dgyjzbdsy_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    if (dxyjzss != 0.0f)
        GetLRCS_XM(cwbb, "信用减值损失", bYuan, cwbb.lrb.dxyjzss_bq, cwbb.lrb.dxyjzss_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    if (dzcjzss != 0.0f)
        GetLRCS_XM(cwbb, "资产减值损失", bYuan, cwbb.lrb.dzcjzss_bq, cwbb.lrb.dzcjzss_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    if (dzcczsy != 0.0f)
        GetLRCS_XM(cwbb, "资产处置收益", bYuan, cwbb.lrb.dzcczsy_bq, cwbb.lrb.dzcczsy_sq, nCurrentIndex, nHaveValueCount, vecAllLine, lstFa,
                   s_intContent_lrcs, vecColorIndex, ehy, etheme, eqylx, eqysx);
    vecAllLine.push_back("            </div>");

    ENUM_SW_FXDJ efxdj = efx_nofx;
    SWTJ_ZB swtjzb;
    strTemp = swtjzb.GetLRCS_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    switch (efxdj)
    {
    case efx_nofx:
        vecAllLine.push_back("            <div class=\"risk-safe\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-leaf mr-2\" style=\"color: #16a113;\"></i>税务风险等级：健康</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_dfx:
        vecAllLine.push_back("            <div class=\"risk-alert\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-warning mr-2\" style=\"color: #e1951c;\"></i>税务风险等级：低风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    case efx_gfx:
        vecAllLine.push_back("            <div class=\"risk-danger\" style=\"margin-top: 20px;\">");
        vecAllLine.push_back("                <div class=\"gradient-underline\">");
        vecAllLine.push_back("                    <h2><i class=\"fa fa-ambulance mr-2\" style=\"color: #d21e10;\"></i>税务风险等级：高风险</h2>");
        vecAllLine.push_back("                </div>");
        break;
    }
    vecAllLine.push_back("                <p class=\"text-gray-600 text-lg\">" + strTemp + "。</p>");
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    return true;
}

void HistoricalTaxSource::GetLRCS_Data(CWBB &cwbb, QString strName, bool bYuan, double dsq, double dbq,
                              QStringList &lstLabels, QString &strSQ, QString &strBQ, int &nHaveValueCount,
                              vector<QStringList> &vecTContent, double &dTotalSQ, double &dTotalBQ, double &dValue)
{
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if (dsq != 0.0f)
        {
            lstLabels.append(strName);
            strSQ += CWTJ_Base::GetStrDouble(bYuan?dsq/10000.0f:dsq) + ", ";
            ++nHaveValueCount;

            QStringList lstTable;
            lstTable.append(strName);
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dsq/10000.0f:dsq));
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq));
            vecTContent.push_back(lstTable);
            dTotalSQ += dsq;
            dTotalBQ += dbq;

            dValue = dsq;
        }
    }
    else
    {
        if (dbq != 0.0f)
        {
            lstLabels.append(strName);
            strSQ += CWTJ_Base::GetStrDouble(bYuan?dsq/10000.0f:dsq) + ", ";
            strBQ += CWTJ_Base::GetStrDouble(bYuan?dbq/10000.0f:dbq) + ", ";
            ++nHaveValueCount;

            QStringList lstTable;
            lstTable.append(strName);
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dsq/10000.0f:dsq));
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq));
            vecTContent.push_back(lstTable);
            dTotalSQ += dsq;
            dTotalBQ += dbq;

            dValue = dbq;
        }
    }
}

void HistoricalTaxSource::GetLRCS_XM(CWBB &cwbb, QString strName, bool bYuan, double dbq, double dsq, int &nCurrentIndex, int nTotalCount, vector<QString> &vecAllLine, QStringList& lstFa,
                            int nContentType, vector<int>& vecColorIndex, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx)
{
    QString strXH;
    strXH.sprintf("%d", nCurrentIndex+1);
    int nCol = 0;
    if (!cwbb.lrb.bSQIsBNLJ)
        nCol = 3;
    else
    {
        if (cwbb.lrb.dyysr_sq<=0.0f && cwbb.lrb.dlrze_sq<=0.0f)
            nCol = 2;
        else
            nCol = 3;
    }
    QString strCol;
    strCol.sprintf("%d", nCol);
    QString strValue1, strValue2;
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strValue1 = CWTJ_Base::GetLocaleDouble(bYuan?dsq/10000.0f:dsq) + "万";
        else
            strValue1 = CWTJ_Base::GetLocaleDouble(dsq) + "元";

        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strValue2 = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strValue2 = CWTJ_Base::GetLocaleDouble(dbq) + "元";
    }
    else
    {
        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)&&(qAbs(dbq-dsq)>=100.0f||qFuzzyCompare(dbq, dsq))) || !bYuan)
            strValue1 = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strValue1 = CWTJ_Base::GetLocaleDouble(dbq) + "元";

        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)&&(qAbs(dbq-dsq)>=100.0f||qFuzzyCompare(dbq, dsq))) || !bYuan)
            strValue2 = CWTJ_Base::GetLocaleDouble(bYuan?dsq/10000.0f:dsq) + "万";
        else
            strValue2 = CWTJ_Base::GetLocaleDouble(dsq) + "元";
    }
    if (strValue1.left(1) == "-")
        strValue1 += "（损失）";
    else if (strName=="信用减值损失" || strName=="资产减值损失")
        strValue1 += "（转回/收益）";
    if (strValue2.left(1) == "-")
        strValue2 += "（损失）";
    else if (strName=="信用减值损失" || strName=="资产减值损失")
        strValue2 += "（转回/收益）";
    QString strBDName, strBD, strTemp;
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        strBDName = "同比变动";
        if ((bYuan&&(qAbs(dsq)>=100.0f||dsq==0.0f)&&(qAbs(dbq)>=100.0f||dbq==0.0f)&&(qAbs(dbq-dsq)>=100.0f||qFuzzyCompare(dbq, dsq))) || !bYuan)
            strTemp = CWTJ_Base::GetLocaleDouble(bYuan?(dbq-dsq)/10000.0f:(dbq-dsq)) + "万";
        else
            strTemp = CWTJ_Base::GetLocaleDouble(dbq-dsq) + "元";
        if (strTemp.left(1) != "-")
            strTemp = "+" + strTemp;
        strBD = strTemp;
        if (dsq != 0.0f)
        {
            strTemp = CWTJ_Base::GetBFB(dbq-dsq, qAbs(dsq));
            if (strTemp.left(1) != "-")
                strTemp = "+" + strTemp;
            strBD += "（" + strTemp + "）";
        }
    }
    else
    {
        if (cwbb.lrb.dlrze_sq > 0.0f)
        {
            strBDName = "在利润总额中占比";
            strBD = CWTJ_Base::GetBFB(dsq, cwbb.lrb.dlrze_sq);
        }
        else if (cwbb.lrb.dyysr_sq > 0.0f)
        {
            strBDName = "在营业收入中占比";
            strBD = CWTJ_Base::GetBFB(dsq, cwbb.lrb.dyysr_sq);
        }
    }
    SWTJ_ZB swtjzb;
    QStringList lstFX, lstYD;
    if (strName == "其他收益")
        swtjzb.GetQTSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "投资收益")
        swtjzb.GetTZSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "净敞口套期收益")
        swtjzb.GetJCKTQSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "公允价值变动收益")
        swtjzb.GetGYJZBDSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "信用减值损失")
        swtjzb.GetXYJZSS_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "资产减值损失")
        swtjzb.GetZCJZSS_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);
    else if (strName == "资产处置收益")
        swtjzb.GetZCCZSY_FX(cwbb, lstFX, lstYD, ehy, eqylx, eqysx);

    int nFa = CWTJ_Base::GetRandomInt(lstFa.count()-1);
    QString strFa = lstFa.at(nFa);
    lstFa.removeAt(nFa);

    if (nContentType == 0)
    {
        vecAllLine.push_back("                <div class=\"flex flex-col md:flex-row md:items-center justify-between gap-3 mb-2\">\n"
                             "                    <h4 class=\"text-lg font-semibold text-secondary flex items-center\">\n"
                             "                        <i class=\"fa fa-" + strFa + " mr-2\"></i>" + strXH + ". " + strName + "\n"
                             "                    </h4>\n"
                             "                </div>\n"
                             "                <div class=\"grid grid-cols-1 md:grid-cols-" + strCol + " gap-5 mb-3\">");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                    <div class=\"rounded-lg p-3 text-center\" style=\"background: linear-gradient(to right, #1d3f6a, #063a7a);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                    <div class=\"rounded-lg p-3 text-center\" style=\"background: linear-gradient(to right, #EDE8CB, #dcd4a6);\">");
        else
            vecAllLine.push_back("                    <div class=\"bg-light rounded-lg p-3 text-center\">");
        vecAllLine.push_back("                        <p class=\"text-normal text-sm mb-1\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strSQName:cwbb.lrb.strBQName)
                             + "金额</p>\n"
                             "                        <p class=\"text-lg font-bold text-dark\">" + strValue1 + "</p>\n"
                             "                    </div>");
        if (etheme == etheme_dark)
            vecAllLine.push_back("                    <div class=\"rounded-lg p-3 text-center\" style=\"background: linear-gradient(to right, #1d3f6a, #063a7a);\">");
        else if (etheme == etheme_retro)
            vecAllLine.push_back("                    <div class=\"rounded-lg p-3 text-center\" style=\"background: linear-gradient(to right, #EDE8CB, #dcd4a6);\">");
        else
            vecAllLine.push_back("                    <div class=\"bg-light rounded-lg p-3 text-center\">");
        vecAllLine.push_back("                        <p class=\"text-normal text-sm mb-1\">" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strBQName:cwbb.lrb.strSQName)
                             + "金额</p>\n"
                             "                        <p class=\"text-lg font-bold text-dark\">" + strValue2 + "</p>\n"
                             "                    </div>");
        if (nCol == 3)
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("                    <div class=\"rounded-lg p-3 text-center\" style=\"background: linear-gradient(to right, #1d3f6a, #063a7a);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("                    <div class=\"rounded-lg p-3 text-center\" style=\"background: linear-gradient(to right, #EDE8CB, #dcd4a6);\">");
            else
                vecAllLine.push_back("                    <div class=\"bg-light rounded-lg p-3 text-center\">");
            vecAllLine.push_back("                        <p class=\"text-normal text-sm mb-1\">" + strBDName + "</p>");
            if (strBD.left(1) == "+")
                vecAllLine.push_back("                        <p class=\"text-lg font-bold text-success\">" + strBD + "</p>");
            else if (strBD.left(1) == "-")
                vecAllLine.push_back("                        <p class=\"text-lg font-bold text-danger\">" + strBD + "</p>");
            else
                vecAllLine.push_back("                        <p class=\"text-lg font-bold text-warning\">" + strBD + "</p>");
            vecAllLine.push_back("                    </div>");
        }
        vecAllLine.push_back("                </div>\n"
                             "                <div class=\"mb-3\">\n"
                             "                    <h5 class=\"font-semibold mb-2 text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + "\">"
                             "<i class=\"fa fa-search text-success mr-2\"></i>风险分析：</h5>\n"
                             "                    <ul class=\"list-disc list-inside text-gray-" + (QString)((etheme==etheme_dark)?"400":"600")
                             + " leading-relaxed pl-2 text-sm space-y-1\">");
        for (int i=0; i<lstFX.count(); ++i)
        {
            vecAllLine.push_back("                        <li>" + lstFX.at(i) + "。</li>");
        }
        vecAllLine.push_back("                    </ul>\n"
                             "                </div>\n"
                             "                <div>\n"
                             "                    <h5 class=\"font-semibold mb-2 text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + "\">"
                             "<i class=\"fa fa-lightbulb-o text-secondary mr-2\"></i>应对建议：</h5>\n"
                             "                    <ul class=\"list-disc list-inside text-gray-" + (QString)((etheme==etheme_dark)?"400":"600")
                             + " leading-relaxed pl-2 text-sm space-y-1\">");
        for (int i=0; i<lstYD.count(); ++i)
        {
            vecAllLine.push_back("                        <li>" + lstYD.at(i) + "。</li>");
        }
        vecAllLine.push_back("                    </ul>\n"
                             "                </div>");

        if (nCurrentIndex != nTotalCount-1)
        {
            vecAllLine.push_back("                <div class=\"mt-3 mb-6 relative\">\n"
                                 "                    <div class=\"absolute inset-0 flex items-center\">\n"
                                 "                        <div class=\"w-full border-t border-gray-200\"></div>\n"
                                 "                    </div>\n"
                                 "                </div>");
        }
    }
    else
    {
        int nRandomNo = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        int nColorIndex = vecColorIndex.at(nRandomNo);
        vecColorIndex.erase(vecColorIndex.begin()+nRandomNo);
        QString strColor1, strColor2, strColor3;
        strColor1.sprintf("%d", nColorIndex+1);
        strColor2.sprintf("%d", nColorIndex+2);
        strColor3.sprintf("%d", nColorIndex+3);

        vecAllLine.push_back("                <div class=\"rounded-lg p-6 mb-6 card-bor" + strColor1 + " border-l-4 border-tt" + strColor1 + "\">\n"
                             "                    <div class=\"flex items-center mb-4\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full bg-tt" + strColor1 + "/10 flex items-center justify-center mr-3\">\n"
                             "                            <i class=\"fa fa-" + strFa + " text-tt" + strColor1 + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h4 class=\"text-lg font-bold text-tt" + strColor1 + "\">" + strXH + ". " + strName + "</h4>\n"
                             "                    </div>\n"
                             "                    <div class=\"grid grid-cols-1 md:grid-cols-" + strCol + " gap-4 mb-5\">");
        vecAllLine.push_back("                        <div class=\"bg-tt" + strColor1 + "/5 rounded-lg p-4 border border-tt" + strColor1 + "/10\">\n"
                             "                            <p class=\"text-sm mb-1\">"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strSQName:cwbb.lrb.strBQName) + "金额</p>\n"
                             "                            <p class=\"text-xl font-bold text-dark\">" + strValue1 + "</p>\n"
                             "                        </div>");
        vecAllLine.push_back("                        <div class=\"bg-tt" + strColor2 + "/5 rounded-lg p-4 border border-tt" + strColor2 + "/10\">\n"
                             "                            <p class=\"text-sm mb-1\">"
                             + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strBQName:cwbb.lrb.strSQName) + "金额</p>\n"
                             "                            <p class=\"text-xl font-bold text-dark\">" + strValue2 + "</p>\n"
                             "                        </div>");
        if (nCol == 3)
        {
            vecAllLine.push_back("                        <div class=\"bg-tt" + strColor3 + "/5 rounded-lg p-4 border border-tt" + strColor3 + "/10\">\n"
                                 "                            <p class=\"text-sm mb-1\">" + strBDName + "</p>");
            if (strBD.left(1) == "+")
                vecAllLine.push_back("                            <p class=\"text-xl font-bold text-success\">" + strBD + "</p>");
            else if (strBD.left(1) == "-")
                vecAllLine.push_back("                            <p class=\"text-xl font-bold text-danger\">" + strBD + "</p>");
            else
                vecAllLine.push_back("                            <p class=\"text-xl font-bold text-warning\">" + strBD + "</p>");
            vecAllLine.push_back("                        </div>");
        }
        vecAllLine.push_back("                    </div>\n"
                             "                    <div class=\"mb-4\">\n"
                             "                        <h5 class=\"font-semibold mb-2 text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " flex items-center\">\n"
                             "                            <i class=\"fa fa-search text-red-600 mr-2\"></i>风险分析：\n"
                             "                        </h5>\n"
                             "                        <ul class=\"list-disc list-inside text-gray-" + (QString)((etheme==etheme_dark)?"400":"600")
                             + " leading-relaxed pl-2 text-sm space-y-1\">");
        for (int i=0; i<lstFX.count(); ++i)
        {
            vecAllLine.push_back("                            <li>" + lstFX.at(i) + "。</li>");
        }
        vecAllLine.push_back("                        </ul>\n"
                             "                    </div>\n"
                             "                    <div>\n"
                             "                        <h5 class=\"font-semibold mb-2 text-gray-" + (QString)((etheme==etheme_dark)?"300":"800") + " flex items-center\">\n"
                             "                            <i class=\"fa fa-lightbulb-o text-blue-600 mr-2\"></i>应对建议：\n"
                             "                        </h5>\n"
                             "                        <ul class=\"list-disc list-inside text-gray-" + (QString)((etheme==etheme_dark)?"400":"600")
                             + " leading-relaxed pl-2 text-sm space-y-1\">");
        for (int i=0; i<lstYD.count(); ++i)
        {
            vecAllLine.push_back("                            <li>" + lstYD.at(i) + "。</li>");
        }
        vecAllLine.push_back("                        </ul>\n"
                             "                    </div>\n"
                             "                </div>");
    }

    ++nCurrentIndex;
}

QString HistoricalTaxSource::GetEnding_Fa(ENUM_SWFX_Part epart)
{
    QString strReturn;
    switch (epart)
    {
    case eswfx_part_sflzb:
        strReturn = "line-chart";
        break;
    case eswfx_part_wl:
        strReturn = "exchange";
        break;
    case eswfx_part_srcbfy:
        strReturn = "tasks";
        break;
    case eswfx_part_syzqy:
        strReturn = "address-card-o";
        break;
    case eswfx_part_zc:
        strReturn = "bank";
        break;
    case eswfx_part_yjsf:
        strReturn = "external-link-square";
        break;
    case eswfx_part_lrsyzb:
        strReturn = "magnet";
        break;
    default:
        break;
    }
    return strReturn;
}

void HistoricalTaxSource::GetEnding(CWBB &cwbb, vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    vecAllLine.push_back("        <div class=\"section\">");

    SWTJ_ZB swtjzb;
    SWFX_RESULT swfxresult = s_swfxresult;
    //swtjzb.GetZHFXZB(cwbb, swfxresult, ehy, eqylx, eqysx, edq);
    QString strFS;
    strFS.sprintf("%d", swfxresult.nfs);
    QString strScore, strFSColor;

#if 1
    if (swfxresult.nfs >= 80)
    {
        strScore   = "score-green";
        strFSColor = "success";
    }
    else if (swfxresult.nfs >= 60)
    {
        strScore   = "score-yellow";
        strFSColor = "warning";
    }
    else
    {
        strScore   = "score-red";
        strFSColor = "danger";
    }

    vecAllLine.push_back("            <h2 class=\"text-xl md:text-2xl font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800")
                         + " mb-6 flex items-center pb-6 gradient-underline\">\n"
                         "                <i class=\"fa fa-tachometer text-primary mr-2\"></i> 税务健康度得分\n"
                         "            </h2>\n"
                         "            <div class=\"grid grid-cols-1 lg:grid-cols-3 gap-6 items-center\">\n"
                         "                <div class=\"col-span-1 flex flex-col items-center\">\n"
                         "                    <div class=\"relative inline-block " + strScore + "\">\n"
                         "                        <canvas id=\"overallScoreChart\" width=\"260\" height=\"260\"></canvas>\n"
                         "                        <div class=\"absolute inset-0 flex flex-col justify-center items-center\">\n"
                         "                            <span id=\"overallScore\" class=\"text-6xl md:text-6xl font-bold text-" + strFSColor + "\">" + strFS + "</span>\n"
                         "                            <span class=\"text-neutral text-sm mt-1\">满分100分</span>\n"
                         "                        </div>\n"
                         "                    </div>");
    if (swfxresult.vecWeak.size()<=2 && swfxresult.vecAdv.size()<=2)
        vecAllLine.push_back("                    <div class=\"mt-2 w-full\">");
    else if (swfxresult.vecWeak.size()>2 && swfxresult.vecAdv.size()>2)
        vecAllLine.push_back("                    <div class=\"mt-16 w-full\">");
    else
        vecAllLine.push_back("                    <div class=\"mt-12 w-full\">");
    if (swfxresult.nfs >= 80)
        vecAllLine.push_back("                        <h4 class=\"font-semibold text-green-800 text-lg\">" + TaxTemplateText(swfxresult.strFSTitle) + "</h4>\n"
                             "                        <div class=\"my-2 h-px bg-green-200\"></div>\n"
                             "                        <p class=\"text-green-700 text-sm\">" + TaxTemplateText(swfxresult.strFSMS) + "。</p>");
    else if (swfxresult.nfs >= 60)
        vecAllLine.push_back("                        <h4 class=\"font-semibold text-yellow-800 text-lg\">" + TaxTemplateText(swfxresult.strFSTitle) + "</h4>\n"
                             "                        <div class=\"my-2 h-px bg-yellow-200\"></div>\n"
                             "                        <p class=\"text-yellow-700 text-sm\">" + TaxTemplateText(swfxresult.strFSMS) + "。</p>");
    else
        vecAllLine.push_back("                        <h4 class=\"font-semibold text-red-800 text-lg\">" + TaxTemplateText(swfxresult.strFSTitle) + "</h4>\n"
                             "                        <div class=\"my-2 h-px bg-red-200\"></div>\n"
                             "                        <p class=\"text-red-700 text-sm\">" + TaxTemplateText(swfxresult.strFSMS) + "。</p>");
    vecAllLine.push_back("                    </div>\n"
                         "                </div>");
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"col-span-1 lg:col-span-2 space-y-3 p-6 rounded-xl card-shadow\""
                             " style=\"background: linear-gradient(to right, #212e3d, #212e3d);\">");
    else
        vecAllLine.push_back("                <div class=\"col-span-1 lg:col-span-2 space-y-3 p-6 rounded-xl card-shadow\">");
    vecAllLine.push_back("                    <div>\n"
                         "                        <h3 class=\"font-medium text-warning flex items-center text-lg mb-2\">\n"
                         "                            <i class=\"fa fa-arrow-down mr-2\"></i> 需要关注的维度\n"
                         "                        </h3>\n"
                         "                        <div class=\"grid grid-cols-1 md:grid-cols-2 gap-4\">");
    for (int i=0; i<swfxresult.vecWeak.size(); ++i)
    {
        if (swfxresult.vecWeak.size()%2==1 && i==swfxresult.vecWeak.size()-1)
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border border-danger/50 "
                                     "hover:border-danger/100 transition-all duration-300 md:col-span-2\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border border-danger/50 "
                                     "hover:border-danger/100 transition-all duration-300 md:col-span-2\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 bg-white rounded-lg border border border-danger/50 "
                                     "hover:border-danger/100 transition-all duration-300 md:col-span-2\">");
        }
        else
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border border-danger/50 "
                                     "hover:border-danger/100 transition-all duration-300\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border border-danger/50 "
                                     "hover:border-danger/100 transition-all duration-300\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 bg-white rounded-lg border border border-danger/50 "
                                     "hover:border-danger/100 transition-all duration-300\">");
        }
        vecAllLine.push_back("                                <div class=\"flex items-center mb-2\">\n"
                             "                                    <i class=\"fa fa-" + GetEnding_Fa(swfxresult.vecWeak.at(i).epart) + " text-red-500 text-xl mr-2\"></i>\n"
                             "                                    <span class=\"text-danger font-medium\">" + TaxTemplateText(swfxresult.vecWeak.at(i).strTitle) + "</span>\n"
                             "                                </div>\n"
                             "                                <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm\">"
                             + TaxTemplateText(swfxresult.vecWeak.at(i).strMS) + "。</p>\n"
                             "                            </div>");
    }
    vecAllLine.push_back("                       </div>\n"
                         "                   </div>\n"
                         "                   <div>");
    if (swfxresult.vecWeak.size()<=2 && swfxresult.vecAdv.size()<=2)
        vecAllLine.push_back("                       <h3 class=\"font-medium text-green-600 flex items-center text-lg mb-2 mt-8\">");
    else
        vecAllLine.push_back("                       <h3 class=\"font-medium text-green-600 flex items-center text-lg mb-2\">");
    vecAllLine.push_back("                           <i class=\"fa fa-arrow-up mr-2\"></i> 表现优秀的维度\n"
                         "                       </h3>\n"
                         "                       <div class=\"grid grid-cols-1 md:grid-cols-2 gap-4\">");
    for (int i=0; i<swfxresult.vecAdv.size(); ++i)
    {
        if (swfxresult.vecAdv.size()%2==1 && i==swfxresult.vecAdv.size()-1)
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border-success/50 "
                                     "hover:border-success/100 transition-all duration-300 md:col-span-2\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border-success/50 "
                                     "hover:border-success/100 transition-all duration-300 md:col-span-2\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 bg-white rounded-lg border border-success/50 "
                                     "hover:border-success/100 transition-all duration-300 md:col-span-2\">");
        }
        else
        {
            if (etheme == etheme_dark)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border-success/50 "
                                     "hover:border-success/100 transition-all duration-300\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
            else if (etheme == etheme_retro)
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 rounded-lg border border-success/50 "
                                     "hover:border-success/100 transition-all duration-300\" style=\"background: linear-gradient(180deg, #f9f6ef 100%, #f0e9d7 100%);\">");
            else
                vecAllLine.push_back("                            <div class=\"flex flex-col p-3 bg-white rounded-lg border border-success/50 "
                                     "hover:border-success/100 transition-all duration-300\">");
        }
        vecAllLine.push_back("                                <div class=\"flex items-center mb-2\">\n"
                             "                                    <i class=\"fa fa-" + GetEnding_Fa(swfxresult.vecAdv.at(i).epart) + " text-green-500 text-xl mr-2\"></i>\n"
                             "                                    <span class=\"text-green-500 font-medium\">" + TaxTemplateText(swfxresult.vecAdv.at(i).strTitle) + "</span>\n"
                             "                                </div>\n"
                             "                                <p class=\"text-gray-" + (QString)((etheme==etheme_dark)?"300":"600") + " text-sm\">"
                             + TaxTemplateText(swfxresult.vecAdv.at(i).strMS) + "。</p>\n"
                             "                            </div>");
    }
    vecAllLine.push_back("                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");

    vecAllLine.push_back("            <h2 class=\"text-xl md:text-2xl font-semibold text-gray-" + (QString)((etheme==etheme_dark)?"200":"800")
                         + " mb-6 flex items-center pb-6 gradient-underline\">\n"
                         "                <i class=\"fa fa-pie-chart text-primary mr-2\"></i> 各维度分值分布\n"
                         "            </h2>\n"
                         "            <div class=\"grid grid-cols-1 lg:grid-cols-3 gap-6\">");
    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"lg:col-span-1 rounded-xl p-6 card-shadow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"lg:col-span-1 rounded-xl p-6 card-shadow\">");
    else
        vecAllLine.push_back("                <div class=\"lg:col-span-1 bg-white rounded-xl p-6 card-shadow\">");
    vecAllLine.push_back("                    <h3 class=\"text-lg font-medium text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " mb-4\">各维度得分分布</h3>\n"
                         "                    <div class=\"aspect-square\">\n"
                         "                        <canvas id=\"radarChart\"></canvas>\n"
                         "                    </div>\n"
                         "                </div>");

    if (etheme == etheme_dark)
        vecAllLine.push_back("                <div class=\"lg:col-span-2 rounded-xl p-6 card-shadow\" style=\"background: linear-gradient(to right, #0f1d2d, #07203d);\">");
    else if (etheme == etheme_retro)
        vecAllLine.push_back("                <div class=\"lg:col-span-2 rounded-xl p-6 card-shadow\">");
    else
        vecAllLine.push_back("                <div class=\"lg:col-span-2 bg-white rounded-xl p-6 card-shadow\">");
#endif

    vecAllLine.push_back("                    <h3 class=\"text-lg font-medium text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + " mb-6\">详细得分情况</h3>");
    if (swfxresult.lrsyzb.bHaveValue)
        vecAllLine.push_back("                    <div class=\"space-y-6\">");
    else
        vecAllLine.push_back("                    <div class=\"space-y-8\">");
    vector<int> vecColorIndex;
    for (int i=1; i<=10; ++i)
    {
        vecColorIndex.push_back(i);
    }
    int nIndex = 0;
    QString strLabels;
    QString strTotalFS, strTemp;
    for (ENUM_SWFX_Part epart : s_vecPart)
    {
        switch (epart)
        {
        case eswfx_part_sflzb:
            GetEnding_ZB(nIndex, "税负率相关指标", swfxresult.sflzb.dfs, swfxresult.sflzb.dqz, vecColorIndex, vecAllLine, etheme);
            strLabels += "'税负率相关指标', ";
            strTemp = GetCutZeroDouble(swfxresult.sflzb.dfs*10.0f);
            strTotalFS += strTemp + ", ";
            break;
        case eswfx_part_wl:
            GetEnding_ZB(nIndex, "往来款风险", swfxresult.wl.dfs, swfxresult.wl.dqz, vecColorIndex, vecAllLine, etheme);
            strLabels += "'往来款风险', ";
            strTemp = GetCutZeroDouble(swfxresult.wl.dfs*10.0f);
            strTotalFS += strTemp + ", ";
            break;
        case eswfx_part_srcbfy:
            GetEnding_ZB(nIndex, "成本费用列支风险", swfxresult.srcbfy.dfs, swfxresult.srcbfy.dqz, vecColorIndex, vecAllLine, etheme);
            strLabels += "'成本费用列支风险', ";
            strTemp = GetCutZeroDouble(swfxresult.srcbfy.dfs*10.0f);
            strTotalFS += strTemp + ", ";
            break;
        case eswfx_part_syzqy:
            GetEnding_ZB(nIndex, "所有者权益风险", swfxresult.syzqy.dfs, swfxresult.syzqy.dqz, vecColorIndex, vecAllLine, etheme);
            strLabels += "'所有者权益风险', ";
            strTemp = GetCutZeroDouble(swfxresult.syzqy.dfs*10.0f);
            strTotalFS += strTemp + ", ";
            break;
        case eswfx_part_zc:
            GetEnding_ZB(nIndex, "资产类风险", swfxresult.zc.dfs, swfxresult.zc.dqz, vecColorIndex, vecAllLine, etheme);
            strLabels += "'资产类风险', ";
            strTemp = GetCutZeroDouble(swfxresult.zc.dfs*10.0f);
            strTotalFS += strTemp + ", ";
            break;
        case eswfx_part_yjsf:
            GetEnding_ZB(nIndex, "应交税费风险", swfxresult.yjsf.dfs, swfxresult.yjsf.dqz, vecColorIndex, vecAllLine, etheme);
            strLabels += "'应交税费风险', ";
            strTemp = GetCutZeroDouble(swfxresult.yjsf.dfs*10.0f);
            strTotalFS += strTemp + ", ";
            break;
        default:
            break;
        }
    }
    if (swfxresult.lrsyzb.bHaveValue)
        GetEnding_ZB(nIndex, "利润收益指标", swfxresult.lrsyzb.dfs, swfxresult.lrsyzb.dqz, vecColorIndex, vecAllLine, etheme);
    vecAllLine.push_back("                    </div>\n"
                         "                </div>");

#if 1
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");
#endif
    vecAllLine.push_back("");

    if (strLabels.right(2) == ", ")
        strLabels = strLabels.left(strLabels.length()-2);
    if (strTotalFS.right(2) == ", ")
        strTotalFS = strTotalFS.left(strTotalFS.length()-2);
    if (swfxresult.lrsyzb.bHaveValue)
    {
        strLabels += ", '利润收益指标'";
        strTotalFS += ", ";
        strTemp = GetCutZeroDouble(swfxresult.lrsyzb.dfs*10.0f);
        strTotalFS += strTemp;
    }

#if 1
    vector<QString> vecReturn = CWTJ_Base::GetFSScript("overallScoreChart", "radarChart", strLabels, strTotalFS, swfxresult.nfs, etheme);
    for (QString str : vecReturn)
    {
        vecAllScript.push_back(str);
    }
#endif
}

void HistoricalTaxSource::GetEnding_ZB(int& nIndex, QString strName, double dfs, double dqz, vector<int> &vecColorIndex, vector<QString>& vecAllLine, ENUM_Report_Theme etheme)
{
    QString strIndex;
    strIndex.sprintf("%d", ++nIndex);
    int nRandom = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
    int nColorIndex = vecColorIndex.at(nRandom);
    vecColorIndex.erase(vecColorIndex.begin()+nRandom);
    QString strColorIndex;
    strColorIndex.sprintf("tt%d", nColorIndex);
    QString strFS;
    strFS.sprintf("%.2f", dfs*10.0f);
    CutDoubleStringTailZero(strFS);
    strFS += "/10";
    QString strQZ;
    strQZ.sprintf("%.2f", dqz/10.0f*100.0f);
    CutDoubleStringTailZero(strQZ);
    strQZ += "%";
    QString strWidth = CWTJ_Base::GetBFB(dfs, 1.0f);

    vecAllLine.push_back("                        <div>\n"
                         "                            <div class=\"flex justify-between items-center mb-3\">\n"
                         "                                <div class=\"flex items-center\">\n"
                         "                                    <span class=\"w-2 h-2 rounded-full bg-" + strColorIndex + " mr-2\"></span>\n"
                         "                                    <h4 class=\"font-medium text-gray-" + (QString)((etheme==etheme_dark)?"200":"800") + "\">"
                         + strIndex + ". " + strName + "</h4>\n"
                         "                                </div>\n"
                         "                                <div class=\"flex items-center space-x-3\">\n"
                         "                                    <span class=\"text-sm font-bold text-" + strColorIndex + "\">得分：" + strFS + "</span>\n"
                         "                                    <span class=\"text-xs bg-" + strColorIndex + "/10 text-" + strColorIndex + " px-2 py-1 rounded-full\">权重："
                         + strQZ + "</span>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"progress-bar\">\n"
                         "                                <div class=\"progress-value bg-" + strColorIndex + "\" style=\"width: " + strWidth + "\"></div>\n"
                         "                            </div>\n"
                         "                        </div>");
}
