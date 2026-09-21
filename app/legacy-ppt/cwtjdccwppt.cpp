#include "cwtjdccwppt.h"
#include "../equityreportsection.h"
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
#include "legacypptruntime.h"
#include <QDebug>
#include "swtjzb.h"
#include "cwtjbaseppt.h"
#include <algorithm>
#include <stdexcept>
#include "cwtjdcswppt.h"

CWZT_RESULT CWTJ_DC_CW_ppt::s_cwztresult;

namespace {
void EquityNotice(const ZCFZB_New& balance, vector<QString>& lines, vector<int>& deletePages, ENUM_Report_Theme theme)
{
    // Reuse the original one-item equity slide and its theme/title. Clear its
    // example content; never leave template numbers or request a missing chart.
    deletePages.push_back(15);
    deletePages.push_back(16);
    deletePages.push_back(17);
    lines.push_back("    equity_slide = prs.slides[14]");
    lines.push_back("    for shape in list(equity_slide.shapes):\n"
                    "        if shape.top >= Inches(0.9):\n"
                    "            shape._element.getparent().remove(shape._element)");
    lines.push_back("    equity_note = equity_slide.shapes.add_textbox(Inches(1.1), Inches(1.8), prs.slide_width-Inches(2.2), Inches(3.5))");
    lines.push_back("    equity_note.text_frame.word_wrap = True");
    const QString summary = EquityReportSection::Summary(balance);
    lines.push_back("    equity_note.text_frame.text = '权益明细说明\\n" + EquityReportSection::Notice()
                   + (summary.isEmpty() ? QString() : "\\n" + summary) + "'");
    lines.push_back("    for paragraph in equity_note.text_frame.paragraphs:\n"
                    "        paragraph.font.name = 'Microsoft YaHei'\n"
                    "        paragraph.font.size = Pt(22)\n"
                    "        paragraph.space_after = Pt(18)");
    lines.push_back(theme == etheme_ppt_dark
            ? "        paragraph.font.color.rgb = RGBColor(255, 255, 255)"
            : "        paragraph.font.color.rgb = RGBColor(51, 51, 51)");
    lines.push_back("    equity_note.text_frame.paragraphs[0].font.bold = True");
}
}

double CWTJ_DC_CW_ppt::GetMaxMinDif(vector<double> &vec)
{
    double dReturn = 0.0f;
    if (vec.empty())
        return dReturn;

    auto min_it = std::min_element(vec.begin(), vec.end());
    auto max_it = std::max_element(vec.begin(), vec.end());
    return qAbs(*max_it - *min_it);
}

bool CWTJ_DC_CW_ppt::GenerateReport(CWBB &cwbb, CWZT_RESULT& cwztresult, bool bHideGSGjz, QString &strPyPath, QString &strPPTPath, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    s_cwztresult = cwztresult;

    strPPTPath = LegacyPptRuntime::ApplicationDirectory() + "/report/财务报告_";
    QDateTime curDateTime = QDateTime::currentDateTime();
    QString strDesPPTName, strTemp;
    strDesPPTName.sprintf("%02d%02d%02d%02d%02d%d.pptx", curDateTime.date().month(), curDateTime.date().day(),
                          curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second(), curDateTime.time().msec());
    strPPTPath += strDesPPTName;

    QString strSrcPPTName;
    switch (etheme)
    {
    case etheme_ppt_commercial:
        strSrcPPTName += "cw_commercial.pptx";
        break;
    case etheme_ppt_dark:
        strSrcPPTName += "cw_dark.pptx";
        break;
    case etheme_ppt_red:
        strSrcPPTName += "cw_red.pptx";
        break;
    case etheme_ppt_green:
        strSrcPPTName += "cw_green.pptx";
        break;
    case etheme_ppt_white:
        strSrcPPTName += "cw_white.pptx";
        break;
    case etheme_ppt_color:
        strSrcPPTName += "cw_color.pptx";
        break;
    default:
        strSrcPPTName += "cw_commercial.pptx";
        break;
    }

    QString strLine;
    vector<QString> vecLastContent;
    vecLastContent.push_back("from pptx import Presentation\n"
                             "import os\n"
                             "from pptx.oxml.ns import nsdecls\n"
                             "from pptx.oxml import parse_xml\n"
                             "from pptx.util import Cm, Pt, Inches\n"
                             "from pptx.enum.text import PP_ALIGN\n"
                             "from pptx.dml.color import RGBColor\n"
                             "from pptx.enum.shapes import MSO_SHAPE\n"
                             "import copy");
    vecLastContent.push_back("");
    vecLastContent.push_back(CWTJ_Base_ppt::InsertTableFun());
    vecLastContent.push_back("");
    vecLastContent.push_back(CWTJ_Base_ppt::ReplaceTableContent());
    vecLastContent.push_back("");
    vecLastContent.push_back(CWTJ_Base_ppt::ModifyRoundedRectangleLength());
    vecLastContent.push_back("");
    vecLastContent.push_back(CWTJ_Base_ppt::AdjustTableRowHeights());
    vecLastContent.push_back("");
    vecLastContent.push_back("def generate_webpage():");
    strTemp = LegacyPptRuntime::ApplicationDirectory() + "/report/tempt/";
    strTemp.replace("/", "\\\\");
    vecLastContent.push_back("    input_ppt = os.path.join(\"" + strTemp + "\", \"" + strSrcPPTName + "\")");
    strTemp = LegacyPptRuntime::ApplicationDirectory() + "/report/";
    strTemp.replace("/", "\\\\");
    vecLastContent.push_back("    output_ppt = os.path.join(\"" + strTemp + "\", \"财务报告_" + strDesPPTName + "\")");
    vecLastContent.push_back("    prs = Presentation(input_ppt)");
    vecLastContent.push_back("");

    vector<QString> vecAllLine;
    vector<int> vecDeletePage;

#if 1
    if (!GenTitle(cwbb, bHideGSGjz, vecAllLine, strError))
        return false;

    if (!GenZCFZB_zzcbh_png(cwbb, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_zzcbh(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    vector<ZCFZB_Item> veczc_change;
    if (!GenZCFZB_zzcbh_gjxm_png(cwbb, veczc_change, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_zzcbh_gjxm(cwbb, veczc_change, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_zfzbh_png(cwbb, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_zfzbh(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;
#endif

    bool bHaveFZZB = true;
    double dldbl=0.0f, dsdbl=0.0f, dzcfzl=0.0f;
    if (!GenZCFZB_zfzbh_zb_png(cwbb, bHaveFZZB, dldbl, dsdbl, dzcfzl, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_zfzbh_zb(cwbb, bHaveFZZB, dldbl, dsdbl, dzcfzl, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    vector<ZCFZB_Item> vecfz_change;
    if (!GenZCFZB_zfzbh_gjxm_png(cwbb, vecfz_change, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_zfzbh_gjxm(cwbb, vecfz_change, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_syzqybh_png(cwbb, strError, ehy, etheme))
        return false;

    if (!GenZCFZB_syzqybh(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!GenLRB_whole_png(cwbb, strError, ehy, etheme))
        return false;

    if (!GenLRB_whole(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    double dTotalSR=0.0f, dTotalCB=0.0f;
    if (!GenLRB_srcb_png(cwbb, dTotalSR, dTotalCB, strError, ehy, etheme))
        return false;

    if (!GenLRB_srfx(cwbb, dTotalSR, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!GenLRB_cbfx(cwbb, dTotalCB, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!GenLRB_zb(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    vector<QStringList> vecCWZBTContent;
    if (!GenCWZB_fx_png(cwbb, vecCWZBTContent, strError, ehy, etheme))
        return false;

    if (!GenCWZB_fx(cwbb, vecCWZBTContent, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!GenSummaryAndEnding(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme))
        return false;

    if (!CWTJ_DC_SW_ppt::GenLRB(cwbb, "37", vecAllLine, strError, etheme))
        return false;

    if (!CWTJ_DC_SW_ppt::GenZCFZB(cwbb, "38", vecAllLine, strError, etheme))
        return false;

    for (QString str : vecAllLine)
    {
        vecLastContent.push_back(str);
    }

    if (vecDeletePage.size() > 1)
        std::sort(vecDeletePage.begin(), vecDeletePage.end(), std::greater<int>());
    for (int i : vecDeletePage)
    {
        vecLastContent.push_back(CWTJ_Base_ppt::DeletePage(i));
        vecLastContent.push_back("");
    }

    vecLastContent.push_back("    prs.save(output_ppt)");
    vecLastContent.push_back("if __name__ == \"__main__\":");
    vecLastContent.push_back("    generate_webpage()");

    LegacyPptRuntime::GetFilePath("dc_cw_ppt", strPyPath);
    QFile file(strPyPath);
    if (!file.open(QIODevice::WriteOnly|QIODevice::Append))
    {
        strError = "无法创建报告文件";
        return false;
    }
    QTextStream out(&file);
    out.setCodec("UTF-8");  // 显式设置UTF-8编码
    for (QString str : vecLastContent)
    {
        out << str << "\n";
    }
    file.close();
    return true;
}

bool CWTJ_DC_CW_ppt::GenTitle(CWBB &cwbb, bool bHideGSGjz, vector<QString> &vecAllLine, QString &strError)
{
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
    strBGQ += "财务状况分析报告";

    vecAllLine.push_back("    slide0 = prs.slides[0]");
    if (strGS.length() <= 14) // 字号48
    {
        vecAllLine.push_back("    replace_map0 = {\"1\": \"" + strGS + "\", \"2\": \"" + strBGQ + "\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide0", "replace_map0"));
    }
    else if (strGS.length() <= 18) // 字号40
    {
        vecAllLine.push_back("    replace_map0 = {\"1\": {\"text\": \"" + strGS + "\", \"font_size\": 40},\n"
                             "        \"2\": {\"text\": \"" + strBGQ + "\", \"font_size\": 20}}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceTextAndSetSize("slide0", "replace_map0"));
    }
    else // 字号32
    {
        vecAllLine.push_back("    replace_map0 = {\"1\": {\"text\": \"" + strGS + "\", \"font_size\": 32},\n"
                             "        \"2\": {\"text\": \"" + strBGQ + "\", \"font_size\": 20}}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceTextAndSetSize("slide0", "replace_map0"));
    }
    vecAllLine.push_back("");

    vecAllLine.push_back("    replace_map0_1 = {\"汇报人：岁月云\": \"汇报人：***\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide0", "replace_map0_1"));
    vecAllLine.push_back("    replace_map0_2 = {\"岁月云\": \"***\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide0", "replace_map0_2"));

    return true;
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zzcbh_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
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
    vector<double> vecShowData;
    vecShowData.push_back(dzchj_qc);
    vecShowData.push_back(dzchj_qm);
    vecShowData.push_back(dldzchj_qc);
    vecShowData.push_back(dldzchj_qm);
    vecShowData.push_back(dfldzchj_qc);
    vecShowData.push_back(dfldzchj_qm);
    double dDif = GetMaxMinDif(vecShowData);

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    // 这里的柱子宽度比较粗，所以标注内容重叠的概率很小
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vector<QString> vecAllChart;
    vecAllChart.push_back("    categories = [\"资产合计\", \"流动资产合计\", \"非流动资产合计\"]");
    vecAllChart.push_back("    initial_balances = [" + CWTJ_Base::GetStrDouble(bYuan?dzchj_qc/10000.0f:dzchj_qc) + ", "
                          + CWTJ_Base::GetStrDouble(bYuan?dldzchj_qc/10000.0f:dldzchj_qc) + ", " + CWTJ_Base::GetStrDouble(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc) + "]");
    vecAllChart.push_back("    ending_balances = [" + CWTJ_Base::GetStrDouble(bYuan?dzchj_qm/10000.0f:dzchj_qm) + ", "
                          + CWTJ_Base::GetStrDouble(bYuan?dldzchj_qm/10000.0f:dldzchj_qm) + ", " + CWTJ_Base::GetStrDouble(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm) + "]");
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(11.7, 4.3))\n"
                          "    x = np.arange(len(categories))\n"
                          "    width = 0.35\n"
                          "    rects1 = ax.bar(x - width/2, initial_balances, width, label='', color=['" + strColor1 + "', '" + strColor2 + "', '" + strColor2 + "'])\n"
                          "    rects2 = ax.bar(x + width/2, ending_balances, width, label='', color=['" + strColor3 + "', '" + strColor4 + "', '" + strColor4 + "'])\n"
                          "    ax.set_ylabel('金额（万元）')\n"
                          "    ax.set_title('资产" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName)
                          + "对比情况'" + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(categories)\n"
                          "    def add_labels(rects, position='left'):\n"
                          "        for rect in rects:\n"
                          "            height = rect.get_height()\n"
                          "            if position == 'left':\n"
                          "                ax.annotate(f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) +
                          "\\n{height:,.2f}万', xy=(rect.get_x()+rect.get_width()/2, height), xytext=(-" + (((bYuan?dDif/10000.0f:dDif)>=100)?"15":"1.5") +
                          ", 0), textcoords=\"offset points\", ha='center', va='bottom', rotation=0, fontsize=10, color=\"" + strTextColor + "\")\n"
                          "            else:\n"
                          "                ax.annotate(f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) +
                          "\\n{height:,.2f}万', xy=(rect.get_x()+rect.get_width()/2, height), xytext=(" + (((bYuan?dDif/10000.0f:dDif)>=100)?"15":"1.5") +
                          ", 0), textcoords=\"offset points\", ha='center', va='bottom', rotation=0, fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    add_labels(rects1, 'left')\n"
                          "    add_labels(rects2, 'right')\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "zzcbh.png");
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zzcbh(CWBB &cwbb, vector<QString> &vecAllLine, vector<int>& vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vecAllLine.push_back("    slide1 = prs.slides[1]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    zzcbh_png_path = os.path.join(\"" + strDir + "\", \"zzcbh.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng("slide1", "zzcbh_png_path", 118.0f, 122.0f, 405.0f));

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
    if (qFuzzyCompare(dzchj_qc, dzchj_qm)) // 总资产未产生变化
    {
        strLine = "总资产相比于";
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
            strLine += "万元";
            if (dldzchj_qm < dldzchj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dldzchj_qm/10000.0f:dldzchj_qm);
            strLine += "万元";
            if (dldzchj_qm < dldzchj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dldzchj_qm < dldzchj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qc - dldzchj_qm)/10000.0f:(dldzchj_qc - dldzchj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qm - dldzchj_qc)/10000.0f:(dldzchj_qm - dldzchj_qc));
            strLine += "万元";
            strLine += "；";

            strLine += "非流动资产，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dfldzchj_qc/10000.0f:dfldzchj_qc);
            strLine += "万元";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?dfldzchj_qm/10000.0f:dfldzchj_qm);
            strLine += "万元";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dfldzchj_qm < dfldzchj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qc - dfldzchj_qm)/10000.0f:(dfldzchj_qc - dfldzchj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qm - dfldzchj_qc)/10000.0f:(dfldzchj_qm - dfldzchj_qc));
            strLine += "万元";
            strLine += "。";
        }
    }
    else
    {
        strLine = "总资产从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?dzchj_qc/10000.0f:dzchj_qc);
        strLine += "万元";
        if (dzchj_qm < dzchj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至期末的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?dzchj_qm/10000.0f:dzchj_qm);
        strLine += "万元";
        strLine += "，";
        if (dzchj_qm < dzchj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (dzchj_qm < dzchj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dzchj_qc-dzchj_qm)/10000.0f:(dzchj_qc-dzchj_qm));
        else
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dzchj_qm-dzchj_qc)/10000.0f:(dzchj_qm-dzchj_qc));
        strLine += "万元";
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
                strLine += "万元";
                strLine += "，";
            }
            else
            {
                strLine += "（流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldzchj_qm-dldzchj_qc)/10000.0f:(dldzchj_qm-dldzchj_qc));
                strLine += "万元";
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
                strLine += "万元";
                strLine += "）。";
            }
            else
            {
                strLine += "非流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldzchj_qm-dfldzchj_qc)/10000.0f:(dfldzchj_qm-dfldzchj_qc));
                strLine += "万元";
                strLine += "）。";
            }
        }
    }

    vecAllLine.push_back("    replace_map1 = {\"1\": \"" + strLine + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide1", "replace_map1"));
    return true;
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zzcbh_gjxm_png(CWBB &cwbb, vector<ZCFZB_Item>& veczc_change, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> veczcxm;
    cwbb.zcfzb.Get_xm(veczcxm, ezcfz_zc);
    if (veczcxm.empty()) // 这种情况应该是不可能发生的
    {
        strError = "资产负债表中未解析到任何资产项目";
        return false;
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
    for (ZCFZB_Item item : veczcxm)
    {
        if (lstxm.contains(item.strName)) // 如果期初、期末都为0，像存货是可以分析一下的
            veczc_change.push_back(item);
    }
    if (veczc_change.empty())
        return true;

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strCategories = "    categories = [";
    QString strQCData = "    " + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + " = [";
    QString strQMData = "    " + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + " = [";
    vector<ZCFZB_Item> veczcChange2 = veczc_change;
    std::reverse(veczcChange2.begin(), veczcChange2.end());
    for (size_t i=0; i<veczcChange2.size(); ++i)
    {
        if ((veczcChange2.at(i).dqc==0.0f && veczcChange2.at(i).dqm==0.0f && veczcChange2.at(i).strName!="存货") || veczcChange2.at(i).dqm<0.0f)
            continue;

        strCategories += "\"" + veczcChange2.at(i).strName + "\", ";
        strQCData += CWTJ_Base::GetStrDouble(bYuan?(veczcChange2.at(i).dqc/10000.0f):veczcChange2.at(i).dqc) + ", ";
        strQMData += CWTJ_Base::GetStrDouble(bYuan?(veczcChange2.at(i).dqm/10000.0f):veczcChange2.at(i).dqm) + ", ";
    }
    if (strCategories.right(2) != ", ")
    {
        veczc_change.clear();
        return true;
    }
    strCategories += "]";
    strQCData += "]";
    strQMData += "]";

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    vector<QString> vecAllChart;
    vecAllChart.push_back(strCategories);
    vecAllChart.push_back(strQCData);
    vecAllChart.push_back(strQMData);
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(6.5, 6.5))\n"
                          "    fig.patch.set_alpha(0)\n"
                          "    ax.patch.set_alpha(0)\n"
                          "    bar_width = 0.35\n"
                          "    y_pos = np.arange(len(categories))\n"
                          "    bars1 = ax.barh(y_pos + bar_width/2, " + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + ", bar_width, label='"
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "', color='" + strColor1 + "', zorder=3)\n"
                          "    bars2 = ax.barh(y_pos - bar_width/2, " + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + ", bar_width, label='"
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "', color='" + strColor2 + "', zorder=3)\n"
                          "    for bar in bars1:\n"
                          "        width = bar.get_width()\n"
                          "        ax.text(width, bar.get_y() + bar.get_height()/2, f'{width:.2f}万', va='center', zorder=4, fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    for bar in bars2:\n"
                          "        width = bar.get_width()\n"
                          "        ax.text(width, bar.get_y() + bar.get_height()/2, f'{width:.2f}万', va='center', zorder=4, fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    ax.set_yticks(y_pos)\n"
                          "    ax.set_yticklabels(categories)\n"
                          "    ax.set_xlabel('金额（万元）')\n"
                          "    ax.set_title('资产重点项目" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和期末对比情况', fontsize=12" + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax.legend(loc='upper left', fontsize=10, bbox_to_anchor=(0.03, 0.95), bbox_transform=fig.transFigure)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)\n"
                          "    ax.grid(axis='x', linestyle='--', alpha=0.7, zorder=0)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_xlabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "zcgjxm.png");
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zzcbh_gjxm(CWBB &cwbb, vector<ZCFZB_Item>& veczc_change, vector<QString> &vecAllLine, vector<int>& vecDeletePage, QString &strError,
                                         ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if (veczc_change.empty())
    {
        vecDeletePage.push_back(2);
        vecDeletePage.push_back(3);
        vecDeletePage.push_back(4);
        vecDeletePage.push_back(5);
        vecDeletePage.push_back(6);
        return true;
    }

    int nZCXMCount = 0;
    for (size_t i=0; i<veczc_change.size(); ++i)
    {
        ZCFZB_Item item = veczc_change.at(i);
        if ((item.dqc==0.0f && item.dqm==0.0f && item.strName!="存货") || item.dqm<0.0f)
            continue;

        ++nZCXMCount;
    }

    QString strSlideName, strSlide;
    switch (nZCXMCount)
    {
    case 1:
        strSlide = "2";
        strSlideName = "slide2";
        vecAllLine.push_back("    slide2 = prs.slides[2]");
        vecDeletePage.push_back(3);
        vecDeletePage.push_back(4);
        vecDeletePage.push_back(5);
        vecDeletePage.push_back(6);
        break;
    case 2:
        strSlide = "3";
        strSlideName = "slide3";
        vecAllLine.push_back("    slide3 = prs.slides[3]");
        vecDeletePage.push_back(2);
        vecDeletePage.push_back(4);
        vecDeletePage.push_back(5);
        vecDeletePage.push_back(6);
        break;
    case 3:
        strSlide = "4";
        strSlideName = "slide4";
        vecAllLine.push_back("    slide4 = prs.slides[4]");
        vecDeletePage.push_back(2);
        vecDeletePage.push_back(3);
        vecDeletePage.push_back(5);
        vecDeletePage.push_back(6);
        break;
    case 4:
        strSlide = "5";
        strSlideName = "slide5";
        vecAllLine.push_back("    slide5 = prs.slides[5]");
        vecDeletePage.push_back(2);
        vecDeletePage.push_back(3);
        vecDeletePage.push_back(4);
        vecDeletePage.push_back(6);
        break;
    default:
        strSlide = "6";
        strSlideName = "slide6";
        vecAllLine.push_back("    slide6 = prs.slides[6]");
        vecDeletePage.push_back(2);
        vecDeletePage.push_back(3);
        vecDeletePage.push_back(4);
        vecDeletePage.push_back(5);
        break;
    }

    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    zzcbh_gjxm_png_path = os.path.join(\"" + strDir + "\", \"zcgjxm.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "zzcbh_gjxm_png_path", ((nZCXMCount==2||nZCXMCount==3)?53.0f:21.0f), 103.0f, 636.0f));

    CWTJ_MS cwtjms;
    CWTJ_ZB cwtjzb;
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine, strIndex, strBDFD, strTemp;
    int nIndex = 0;
    if (nZCXMCount <= 4)
    {
        for (size_t i=0; i<veczc_change.size(); ++i)
        {
            ZCFZB_Item item = veczc_change.at(i);
            if ((item.dqc==0.0f && item.dqm==0.0f && item.strName!="存货") || item.dqm<0.0f)
                continue;

            if (qFuzzyCompare(item.dqc, item.dqm))
                strBDFD = "--";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strBDFD = strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strBDFD = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm) + "万";
                    else
                        strBDFD = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm) + "万";
                }
            }

            strIndex.sprintf("%d", ++nIndex);
            strLine = "    replace_map_zzcbh_gjxm = {\"" + strIndex + "-1\": \"" + item.strName + "\", \"" + strIndex + "-2\": \"" + cwbb.zcfzb.strQCName + "\", \""
                    + strIndex + "-3\": \"" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc) + "万\", \"" + strIndex + "-4\": \"" + cwbb.zcfzb.strQMName + "\", \""
                    + strIndex + "-5\": \"" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm) + "万\", \"" + strIndex + "-6\": \"变动幅度\", \""
                    + strIndex + "-7\": \"" + strBDFD + "\", \"" + strIndex + "-8\": \"" + cwtjzb.GetZCZBFX(cwbb, item, ehy) + "\"}";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_zzcbh_gjxm"));
        }
    }
    else
    {
        strLine = "    zzcbh_gjxm_table_data = [";
        for (size_t i=0; i<veczc_change.size(); ++i)
        {
            ZCFZB_Item item = veczc_change.at(i);
            if ((item.dqc==0.0f && item.dqm==0.0f && item.strName!="存货") || item.dqm<0.0f)
                continue;

            strLine += "[\"" + veczc_change.at(i).strName + "\", \"";
            if (!qFuzzyCompare(item.dqc, item.dqm))
            {
                strLine += "从";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc);
                strLine += "万元";
                if (item.dqm > item.dqc) // 上升了
                    strLine += cwtjms.GetIncrease();
                else
                    strLine += cwtjms.GetDecrease();
                strLine += "到";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                strLine += "万元";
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
                    strLine += "万元";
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
                QString strReturn = cwtjzb.GetZCZBFX(cwbb, veczc_change.at(i), ehy);
                if (!strReturn.isEmpty())
                    strLine += strReturn;
                else
                    strLine += "期初与期末的值" + cwtjms.GetSame();
            }

            strLine += "\"], ";
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", zzcbh_gjxm_table_data)");

        switch (nZCXMCount)
        {
        case 5:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=1.058)");
            break;
        case 6:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.908)");
            break;
        case 7:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.799)");
            break;
        case 8:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.705)");
            break;
        default:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.605)");
            break;
        }
    }

    return true;
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zfzbh_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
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
    vector<double> vecShowData;
    vecShowData.push_back(dfzhj_qc);
    vecShowData.push_back(dfzhj_qm);
    vecShowData.push_back(dldfzhj_qc);
    vecShowData.push_back(dldfzhj_qm);
    vecShowData.push_back(dfldfzhj_qc);
    vecShowData.push_back(dfldfzhj_qm);
    double dDif = GetMaxMinDif(vecShowData);

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vector<QString> vecAllChart;
    vecAllChart.push_back("    categories = [\"负债合计\", \"流动负债合计\", \"非流动负债合计\"]");
    vecAllChart.push_back("    initial_balances = [" + CWTJ_Base::GetStrDouble(bYuan?dfzhj_qc/10000.0f:dfzhj_qc) + ", "
                          + CWTJ_Base::GetStrDouble(bYuan?dldfzhj_qc/10000.0f:dldfzhj_qc) + ", " + CWTJ_Base::GetStrDouble(bYuan?dfldfzhj_qc/10000.0f:dfldfzhj_qc) + "]");
    vecAllChart.push_back("    ending_balances = [" + CWTJ_Base::GetStrDouble(bYuan?dfzhj_qm/10000.0f:dfzhj_qm) + ", "
                          + CWTJ_Base::GetStrDouble(bYuan?dldfzhj_qm/10000.0f:dldfzhj_qm) + ", " + CWTJ_Base::GetStrDouble(bYuan?dfldfzhj_qm/10000.0f:dfldfzhj_qm) + "]");
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(11.7, 4.3))\n"
                          "    x = np.arange(len(categories))\n"
                          "    width = 0.35\n"
                          "    rects1 = ax.bar(x - width/2, initial_balances, width, label='', color=['" + strColor1 + "', '" + strColor2 + "', '" + strColor2 + "'])\n"
                          "    rects2 = ax.bar(x + width/2, ending_balances, width, label='', color=['" + strColor3 + "', '" + strColor4 + "', '" + strColor4 + "'])\n"
                          "    ax.set_ylabel('金额（万元）')\n"
                          "    ax.set_title('负债" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "和" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "对比情况'"
                          + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(categories)\n"
                          "    def add_labels(rects, position='left'):\n"
                          "        for rect in rects:\n"
                          "            height = rect.get_height()\n"
                          "            if position == 'left':\n"
                          "                ax.annotate(f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) +
                          "\\n{height:,.2f}万', xy=(rect.get_x()+rect.get_width()/2, height), xytext=(-" + (((bYuan?dDif/10000.0f:dDif)>=100)?"15":"1.5") +
                          ", 0), textcoords=\"offset points\", ha='center', va='bottom', rotation=0, fontsize=10, color=\"" + strTextColor + "\")\n"
                          "            else:\n"
                          "                ax.annotate(f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) +
                          "\\n{height:,.2f}万', xy=(rect.get_x()+rect.get_width()/2, height), xytext=(" + (((bYuan?dDif/10000.0f:dDif)>=100)?"15":"1.5") +
                          ", 0), textcoords=\"offset points\", ha='center', va='bottom', rotation=0, fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    add_labels(rects1, 'left')\n"
                          "    add_labels(rects2, 'right')\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "zfzbh.png");
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zfzbh(CWBB &cwbb, vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vecAllLine.push_back("    slide7 = prs.slides[7]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    zfzbh_png_path = os.path.join(\"" + strDir + "\", \"zfzbh.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng("slide7", "zfzbh_png_path", 118.0f, 122.0f, 405.0f));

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

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    if (qFuzzyCompare(dfzhj_qc, dfzhj_qm))
    {
        strLine = "总负债相比于";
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
            strLine += "万元";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dldfzhj_qm/10000.0f):dldfzhj_qm);
            strLine += "万元";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dldfzhj_qm < dldfzhj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qc - dldfzhj_qm)/10000.0f):(dldfzhj_qc - dldfzhj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qm - dldfzhj_qc)/10000.0f):(dldfzhj_qm - dldfzhj_qc));
            strLine += "万元";
            strLine += "；";

            strLine += "非流动负债，从";
            strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldfzhj_qc/10000.0f):dfldfzhj_qc);
            strLine += "万元";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += cwtjms.GetDecrease();
            else
                strLine += cwtjms.GetIncrease();
            strLine += "到期末的";
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfldfzhj_qm/10000.0f):dfldfzhj_qm);
            strLine += "万元";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += "，" + cwtjms.GetDecrease() + "了";
            else
                strLine += "，" + cwtjms.GetIncrease() + "了";
            if (dfldfzhj_qm < dfldfzhj_qc)
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qc - dfldfzhj_qm)/10000.0f):(dfldfzhj_qc - dfldfzhj_qm));
            else
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qm - dfldfzhj_qc)/10000.0f):(dfldfzhj_qm - dfldfzhj_qc));
            strLine += "万元";
            strLine += "。";
        }
    }
    else
    {
        strLine = "总负债从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qc/10000.0f):dfzhj_qc);
        strLine += "万元";
        if (dfzhj_qm < dfzhj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至本期末的";
        strLine += CWTJ_Base::GetLocaleDouble(bYuan?(dfzhj_qm/10000.0f):dfzhj_qm);
        strLine += "万元";
        strLine += "，";
        if (dfzhj_qm < dfzhj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (dfzhj_qm < dfzhj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfzhj_qc-dfzhj_qm)/10000.0f):(dfzhj_qc-dfzhj_qm));
        else
            strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfzhj_qm-dfzhj_qc)/10000.0f):(dfzhj_qm-dfzhj_qc));
        strLine += "万元";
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
                strLine += "万元";
                strLine += "，";
            }
            else
            {
                strLine += "（流动负债合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dldfzhj_qm-dldfzhj_qc)/10000.0f):(dldfzhj_qm-dldfzhj_qc));
                strLine += "万元";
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
                strLine += "万元";
                strLine += "）。";
            }
            else
            {
                strLine += "非流动负债合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?((dfldfzhj_qm-dfldfzhj_qc)/10000.0f):(dfldfzhj_qm-dfldfzhj_qc));
                strLine += "万元";
                strLine += "）。";
            }
        }
    }

    vecAllLine.push_back("    replace_map7 = {\"1\": \"" + strLine + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide7", "replace_map7"));
    return true;
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zfzbh_zb_png(CWBB &cwbb, bool& bHaveFZZB, double& dldbl, double& dsdbl, double& dzcfzl,
                                           QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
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

    bHaveFZZB = true;
    dldbl  = dldzchj_qm / dldfzhj_qm; // 流动比率
    dsdbl  = (dldzchj_qm-dch_qm-dyfzk_qm) / dldfzhj_qm;
    dzcfzl = dfzhj_qm / dzchj_qm;
    QString strZCFZL;
    strZCFZL.sprintf("%.4f", dzcfzl);
    CutDoubleStringTailZero(strZCFZL);

    vector<QString> vecAllChart;
    QString strLabels = "    labels = [";
    QString strValue  = "    values = [";
    strLabels += "\"流动比率\", ";
    strValue += CWTJ_Base::GetStrDouble(dldbl) + ", ";
    strLabels += "\"速动比率\", ";
    strValue += CWTJ_Base::GetStrDouble(dsdbl) + ", ";
    strLabels += "\"资产负债率\", ";
    strValue += strZCFZL + ", ";
    strLabels += "]";
    strValue += "]";
    vecAllChart.push_back(strLabels);
    vecAllChart.push_back(strValue);

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#333";
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vecAllChart.push_back("    max_values = [3, 2, 10]\n"
                          "    num_vars = len(labels)\n"
                          "    angles = np.linspace(0, 2 * np.pi, num_vars, endpoint=False).tolist()\n"
                          "    values_closed = np.concatenate((values, [values[0]]))\n"
                          "    angles_closed = angles + [angles[0]]");
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(5, 4.2), subplot_kw=dict(polar=True))"); // 原来大小是6， 5
    vecAllChart.push_back("    ax.fill(angles_closed, values_closed, color='" + strColor1 + "', alpha=0.5)\n"
                          "    ax.plot(angles_closed, values_closed, color='" + strColor1 + "', linewidth=1.5)\n"
                          "    ax.set_yticklabels([])\n"
                          "    ax.set_xticks(angles)\n"
                          "    ax.set_xticklabels(labels, color='" + strTextColor + "', fontsize=10)\n"
                          "    ax.grid(True, color='#f0f0f0', linestyle='-', alpha=0.5)\n"
                          "    ax.spines['polar'].set_color('#c7c7c7')\n"
                          "    ax.spines['polar'].set_alpha(0.5)\n"
                          "    ax.spines['polar'].set_linewidth(1)\n"
                          "    for angle, value, label in zip(angles, values, labels):\n"
                          "        if label == \"资产负债率\":\n"
                          "            ax.text(angle+0.12, value + 0.05, f'{value*100.0:.2f}%', ha='center', va='center', fontsize=13, color=\"" + strTextColor + "\")\n"
                          "        else:\n"
                          "            ax.text(angle+0.12, value + 0.05, f'{value}', ha='center', va='center', fontsize=13, color=\"" + strTextColor + "\")\n"
                          "    plt.tight_layout()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "fzradar.png");
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zfzbh_zb(CWBB &cwbb, bool &bHaveFZZB, double &dldbl, double &dsdbl, double &dzcfzl,
                                       vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if (!bHaveFZZB)
    {
        vecDeletePage.push_back(8);
        return true;
    }

    vecAllLine.push_back("    slide8 = prs.slides[8]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    zfzbh_zb_png_path = os.path.join(\"" + strDir + "\", \"fzradar.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng("slide8", "zfzbh_zb_png_path", 498.0f, (etheme==etheme_ppt_red)?108.0f:115.0f, 370.0f));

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

    CWTJ_ZB cwtjzb;
    vecAllLine.push_back("    replace_zfzbh_sdbl = {\"1-1\": \"" + CWTJ_Base::GetStrDouble(dsdbl) + "\", \"1-2\": \"" + cwtjzb.GetSDBL_HLZ(ehy) + "\", \"1-3\": \""
                         + cwtjzb.GetSDBLFX(dsdbl, ehy) + "\", \"1-4\": \"" + cwtjzb.GetSDBLDY() + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide8", "replace_zfzbh_sdbl"));
    vecAllLine.push_back("    replace_zfzbh_ldbl = {\"2-1\": \"" + CWTJ_Base::GetStrDouble(dldbl) + "\", \"2-2\": \"" + cwtjzb.GetLDBL_HLZ(ehy) + "\", \"2-3\": \""
                         + cwtjzb.GetLDBLFX(dldbl, dch_qm, ehy) + "\", \"2-4\": \"" + cwtjzb.GetLDBLDY() + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide8", "replace_zfzbh_ldbl"));
    vecAllLine.push_back("    replace_zfzbh_zcfzl = {\"3-1\": \"" + CWTJ_Base::GetBFB(dfzhj_qm, dzchj_qm) + "\", \"3-2\": \"" + cwtjzb.GetZCFZL_HLZ(ehy) + "\", \"3-3\": \""
                         + cwtjzb.GetZCFZLFX(dzcfzl, ehy) + "\", \"3-4\": \"" + cwtjzb.GetZCFZLDY() + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide8", "replace_zfzbh_zcfzl"));
#if 0
    vecAllLine.push_back("    defaultcolor_zfzbh_zb = RGBColor(2, 2, 40)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetLDBLDY() + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 1, 1, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"=流动资产÷流动负债\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 1, 2, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetLDBL_HLZ(ehy) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 1, 3, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + CWTJ_Base::GetStrDouble(dldbl) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 1, 4, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetLDBLFX(dldbl, dch_qm, ehy) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 1, 5, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");

    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetSDBLDY() + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 2, 1, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"=(流动资产-存货-预付账款)÷流动负债\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 2, 2, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetSDBL_HLZ(ehy) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 2, 3, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + CWTJ_Base::GetStrDouble(dsdbl) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 2, 4, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetSDBLFX(dsdbl, ehy) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 2, 5, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");

    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetZCFZLDY() + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 3, 1, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"=负债总额÷资产总额×100%\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 3, 2, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetZCFZL_HLZ(ehy) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 3, 3, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + CWTJ_Base::GetBFB(dfzhj_qm, dzchj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 3, 4, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
    vecAllLine.push_back("    table_cell_zfzbh_zb = \"" + cwtjzb.GetZCFZLFX(dzcfzl, ehy) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, 4, 0, 3, 5, table_cell_zfzbh_zb, defaultcolor_zfzbh_zb)");
#endif

    return true;
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zfzbh_gjxm_png(CWBB &cwbb, vector<ZCFZB_Item> &vecfz_change, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> vecfzxm;
    cwbb.zcfzb.Get_xm(vecfzxm, ezcfz_fz);
    if (vecfzxm.empty()) // 这种情况应该是不可能发生的
    {
        strError = "资产负债表中未解析到任何负债项目";
        return false;
    }

    QList<QString> lstxm = {"应付账款", "应付款项", "合同负债", "应付职工薪酬", "应付工资", "递延所得税负债", "应交税金", "应交税费", "应交税款", "应付税金", "应付税费", "应付税款",
                            "其他应付款", "其他应交款", "预收账款", "预收款项", "短期借款"};
    vector<double> vecShowData;
    for (ZCFZB_Item item : vecfzxm)
    {
        if ((item.dqc!=0.0f || item.dqm!=0.0f) && lstxm.contains(item.strName)) // 起码有一个不为0
        {
            vecfz_change.push_back(item);
            vecShowData.push_back(item.dqc);
            vecShowData.push_back(item.dqm);
        }
    }
    if (vecfz_change.empty())
        return true;

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    double dDif = GetMaxMinDif(vecShowData);
    vector<QString> vecAllChart;
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strCategories = "    categories = [";
    QString strQCData = "    data_qc = [";
    QString strQMData = "    data_qm = [";
    for (size_t i=0; i<vecfz_change.size(); ++i)
    {
        strCategories += "\"" + vecfz_change.at(i).strName + "\", ";
        strQCData += CWTJ_Base::GetStrDouble(bYuan?(vecfz_change.at(i).dqc/10000.0f):vecfz_change.at(i).dqc) + ", ";
        strQMData += CWTJ_Base::GetStrDouble(bYuan?(vecfz_change.at(i).dqm/10000.0f):vecfz_change.at(i).dqm) + ", ";
    }
    strCategories += "]";
    strQCData += "]";
    strQMData += "]";
    vecAllChart.push_back(strCategories);
    vecAllChart.push_back(strQCData);
    vecAllChart.push_back(strQMData);
    vecAllChart.push_back("    color_qc = \"" + strColor1 + "\"\n"
                          "    color_qm = \"" + strColor2 + "\"\n"
                          "    fig, ax = plt.subplots(figsize=(12, 3))\n"
                          "    x = np.arange(len(categories))\n"
                          "    width = 0.25\n"
                          "    rects1 = ax.bar(x - width/2, data_qc, width, color=color_qc, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "')\n"
                          "    rects2 = ax.bar(x + width/2, data_qm, width, color=color_qm, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "')\n"
                          "    ax.set_ylabel('金额（万元）')\n"
                          "    ax.set_title('', pad=0, loc='left')\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(categories)\n"
                          "    def autolabel(rects, label_prefix, x_offset=0):\n"
                          "        for rect in rects:\n"
                          "            height = rect.get_height()\n"
                          "            ax.annotate(f'{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(x_offset, 0.0),\n"
                          "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "', " + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"-15":"-1.5") + ")\n"
                          "    autolabel(rects2, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "', " + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"15":"1.5") + ")\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.legend(loc='upper right', fontsize=10, bbox_to_anchor=(0.97, 0.95), bbox_transform=fig.transFigure)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "fzgjxm.png");
}

bool CWTJ_DC_CW_ppt::GenZCFZB_zfzbh_gjxm(CWBB &cwbb, vector<ZCFZB_Item> &vecfz_change,
                                         vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if (vecfz_change.empty())
    {
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(12);
        vecDeletePage.push_back(13);
        return true;
    }

    QString strSlideName, strSlide;
    switch (vecfz_change.size())
    {
    case 1:
        strSlide = "9";
        strSlideName = "slide9";
        vecAllLine.push_back("    slide9 = prs.slides[9]");
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(12);
        vecDeletePage.push_back(13);
        break;
    case 2:
        strSlide = "10";
        strSlideName = "slide10";
        vecAllLine.push_back("    slide10 = prs.slides[10]");
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(12);
        vecDeletePage.push_back(13);
        break;
    case 3:
        strSlide = "11";
        strSlideName = "slide11";
        vecAllLine.push_back("    slide11 = prs.slides[11]");
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(12);
        vecDeletePage.push_back(13);
        break;
    case 4:
        strSlide = "12";
        strSlideName = "slide12";
        vecAllLine.push_back("    slide12 = prs.slides[12]");
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(13);
        break;
    default:
        strSlide = "13";
        strSlideName = "slide13";
        vecAllLine.push_back("    slide13 = prs.slides[13]");
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(12);
        break;
    }

    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    zfzbh_gjxm_png_path = os.path.join(\"" + strDir + "\", \"fzgjxm.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "zfzbh_gjxm_png_path", 66.0f, 108.0f, 295.0f));

    CWTJ_MS cwtjms;
    CWTJ_ZB cwtjzb;
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine, strIndex, strBDFD, strTemp;
    int nIndex = 0;
    if (vecfz_change.size() <= 4)
    {
        for (size_t i=0; i<vecfz_change.size(); ++i)
        {
            ZCFZB_Item item = vecfz_change.at(i);

            if (qFuzzyCompare(item.dqc, item.dqm))
                strBDFD = "--";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strBDFD = strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strBDFD = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm) + "万";
                    else
                        strBDFD = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm) + "万";
                }
            }

            strIndex.sprintf("%d", ++nIndex);
            strLine = "    replace_map_zfzbh_gjxm = {\"" + strIndex + "-1\": \"" + item.strName + "\", \"" + strIndex + "-2\": \"" + cwbb.zcfzb.strQCName + "\", \""
                    + strIndex + "-3\": \"" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc) + "万\", \"" + strIndex + "-4\": \"" + cwbb.zcfzb.strQMName + "\", \""
                    + strIndex + "-5\": \"" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm) + "万\", \"" + strIndex + "-6\": \"变动幅度\", \""
                    + strIndex + "-7\": \"" + strBDFD + "\", \"" + strIndex + "-8\": \"" + cwtjzb.GetFZZBFX(cwbb, item, ehy) + "\"}";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_zfzbh_gjxm"));
        }
    }
    else
    {
        strLine = "    zfzbh_gjxm_table_data = [";
        for (size_t i=0; i<vecfz_change.size(); ++i)
        {
            ZCFZB_Item item = vecfz_change.at(i);

            if (i%2 == 0)
                strLine += "[\"" + item.strName + "\", \"";
            else
                strLine += "\"" + item.strName + "\", \"";

            if (!qFuzzyCompare(item.dqc, item.dqm))
            {
                strLine += "从";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqc/10000.0f):item.dqc);
                strLine += "万元";
                if (item.dqm > item.dqc) // 上升了
                    strLine += cwtjms.GetIncrease();
                else
                    strLine += cwtjms.GetDecrease();
                strLine += "到";
                strLine += CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm/10000.0f):item.dqm);
                strLine += "万元";
                strLine += "，";

                if (qFuzzyCompare(item.dqm, 0.0f)) // 期末降为0了
                    strLine += cwtjzb.GetFZZBFX(cwbb, vecfz_change.at(i), ehy);
                else
                {
                    if (item.dqm > item.dqc) // 上升了
                        strLine += cwtjms.GetIncrease();
                    else
                        strLine += cwtjms.GetDecrease();
                    strLine += "了";
                    strLine += CWTJ_Base::GetLocaleDouble(bYuan?((item.dqm-item.dqc)/10000.0f):(item.dqm-item.dqc)).remove('-');
                    strLine += "万元";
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
                QString strReturn = cwtjzb.GetFZZBFX(cwbb, vecfz_change.at(i), ehy);
                if (!strReturn.isEmpty())
                    strLine += strReturn;
                else
                    strLine += "期初与期末的值" + cwtjms.GetSame();
            }

            if (i%2 == 1)
                strLine += "\"], ";
            else
                strLine += "\", ";
        }
        if (vecfz_change.size()%2 == 1)
            strLine += "\"\", \"\"]]";
        else
        {
            if (strLine.right(2) == ", ")
                strLine = strLine.left(strLine.length()-2);
            strLine += "]";
        }
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", zfzbh_gjxm_table_data)");

        if (vecfz_change.size() <= 6)
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.795)");
        else if (vecfz_change.size() <= 8)
        {

        }
        else
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.55)"); // 经过验证
    }

    return true;
}

bool CWTJ_DC_CW_ppt::GenZCFZB_syzqybh_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> vecsyzqyxm;
    EquityReportSection::Items(cwbb.zcfzb, vecsyzqyxm);
    if (vecsyzqyxm.empty()) // 这种情况应该是不可能发生的
    {
        return true; // The slide generator emits a data-availability note.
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
        //strError = "资产负债表中未解析到任何有效的所有者权益项目";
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
    strLabels      = "    syz_categories = [";
    strIniValues   = "    syz_data_sq = [";
    strFinalValues = "    syz_data_bq = [";
    vector<double> vecShowData;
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

        vecShowData.push_back(item.dqc);
        vecShowData.push_back(item.dqm);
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

    double dDif = GetMaxMinDif(vecShowData);
    QString strLineVSepQC, strLineVSepQM;
    strLineVSepQC.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/30.0f);
    strLineVSepQM.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/15.0f);
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vector<QString> vecAllChart;
    vecAllChart.push_back(strLabels);
    vecAllChart.push_back(strIniValues);
    vecAllChart.push_back(strFinalValues);
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(12, 3))\n"
                          "    x = np.arange(len(syz_categories))\n"
                          "    ax.plot(x, syz_data_sq, color=\"" + strColor1 + "\", linewidth=3.5, marker='o', markersize=8, label='"
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "')\n"
                          "    ax.plot(x, syz_data_bq, color=\"" + strColor2 + "\", linewidth=3.5, marker='o', markersize=8, label='"
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "')\n"
                          "    for i, v in enumerate(syz_data_sq):\n"
                          "        ax.text(i-" + (QString)((vecsyzqyxm.size()>3)?"0.2":"0.05") + ", v+"
                          + strLineVSepQC + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\\n{v}万', "
                          "ha='center', fontsize=10, color=\"" + strColor1 + "\")\n"
                          "    for i, v in enumerate(syz_data_bq):\n"
                          "        ax.text(i+" + (QString)((vecsyzqyxm.size()>3)?"0.2":"0.05") + ", v-"
                          + strLineVSepQM + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\\n{v}万', "
                          "ha='center', fontsize=10, color=\"" + strColor2 + "\")\n"
                          "    ax.set_title('', pad=0, fontsize=14)\n"
                          "    ax.set_ylabel('金额（万元）', fontsize=12)\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(syz_categories)\n"
                          "    ax.legend(loc='upper right', fontsize=10, bbox_to_anchor=(0.97, 0.95), bbox_transform=fig.transFigure)\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "syzbh.png");
}

bool CWTJ_DC_CW_ppt::GenZCFZB_syzqybh(CWBB &cwbb, vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vector<ZCFZB_Item> vecsyzqyxm;
    EquityReportSection::Items(cwbb.zcfzb, vecsyzqyxm);
    if (vecsyzqyxm.empty()) // 这种情况应该是不可能发生的
    {
        EquityNotice(cwbb.zcfzb, vecAllLine, vecDeletePage, etheme);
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
        EquityNotice(cwbb.zcfzb, vecAllLine, vecDeletePage, etheme);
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
    {
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        return true;
    }

    vector<QString> vecTable;
    QStringList lstTable;
    vector<QStringList> vecTContent;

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
                lstTable.append(cwbb.zcfzb.strQCName);
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc)+"+"+CWTJ_Base::GetLocaleDouble(bYuan?dzbgj_qc/10000.0f:dzbgj_qc));
                lstTable.append(cwbb.zcfzb.strQMName);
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
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dzbgj_qm)/10000.0f:(item.dqm+dzbgj_qm)) + "万";
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dzbgj_qm)/10000.0f:(item.dqm+dzbgj_qm)) + "万";
                    }
                }
                lstTable.append("变动幅度");
                lstTable.append(strLine);
            }
            else
            {
                lstTable.append(cwbb.zcfzb.strQCName);
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc));
                lstTable.append(cwbb.zcfzb.strQMName);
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
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm) + "万";
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm) + "万";
                    }
                }
                lstTable.append("变动幅度");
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
                lstTable.append(cwbb.zcfzb.strQCName);
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc)+"+"+CWTJ_Base::GetLocaleDouble(bYuan?dyygj_qc/10000.0f:dyygj_qc));
                lstTable.append(cwbb.zcfzb.strQMName);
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
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dyygj_qm)/10000.0f:(item.dqm+dyygj_qm)) + "万";
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?(item.dqm+dyygj_qm)/10000.0f:(item.dqm+dyygj_qm)) + "万";
                    }
                }
                lstTable.append("变动幅度");
                lstTable.append(strLine);
            }
            else
            {
                lstTable.append(cwbb.zcfzb.strQCName);
                lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc));
                lstTable.append(cwbb.zcfzb.strQMName);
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
                            strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm) + "万";
                        else
                            strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm) + "万";
                    }
                }
                lstTable.append("变动幅度");
                lstTable.append(strLine);
            }
        }
        else
        {
            strTemp = item.strName;
            lstTable.append(strTemp);
            lstTable.append(cwbb.zcfzb.strQCName);
            lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?item.dqc/10000.0f:item.dqc));
            lstTable.append(cwbb.zcfzb.strQMName);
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
                        strLine = "↑" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm) + "万";
                    else
                        strLine = "↓" + CWTJ_Base::GetLocaleDouble(bYuan?item.dqm/10000.0f:item.dqm) + "万";
                }
            }
            lstTable.append("变动幅度");
            lstTable.append(strLine);
        }
        lstTable.append(cwtjzb.GetSYZQYFX(cwbb, item, ehy));
        vecTContent.push_back(lstTable);
    }

    int nIndex = 0;
    QString strIndex;
    for (size_t i=0; i<vecTContent.size(); ++i)
    {
        lstTable = vecTContent.at(i);

        strIndex.sprintf("%d", i+1);
        strLine = "    replace_syzmap_" + strIndex + " = {";
        for (int j=0; j<lstTable.count(); ++j)
        {
            strTemp.sprintf("%d", j+1);
            strLine += "\"" + strIndex + "-" + strTemp + "\": \"" + lstTable.at(j);
            if (j==2 || j==4)
                strLine += "万";
            strLine += "\", ";
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "}";
        vecAllLine.push_back(strLine);
    }

    QString strSlideName;
    switch (vecTContent.size())
    {
    case 1:
        vecAllLine.push_back("    slide14 = prs.slides[14]");
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        strSlideName = "slide14";
        break;
    case 2:
        vecAllLine.push_back("    slide15 = prs.slides[15]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        strSlideName = "slide15";
        break;
    case 3:
        vecAllLine.push_back("    slide16 = prs.slides[16]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(17);
        strSlideName = "slide16";
        break;
    case 4:
        vecAllLine.push_back("    slide17 = prs.slides[17]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        strSlideName = "slide17";
        break;
    default:
        break;
    }
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    syzqybh_png_path = os.path.join(\"" + strDir + "\", \"syzbh.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "syzqybh_png_path", 66.0f, 108.0f, 295.0f));

    for (int i=0; i<vecTContent.size(); ++i)
    {
        strIndex.sprintf("%d", i+1);
        strTemp = "replace_syzmap_" + strIndex;
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, strTemp));
    }

    return true;
}

bool CWTJ_DC_CW_ppt::GenLRB_whole_png(CWBB &cwbb, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    QString strLabels, strIniValues, strFinalValues;
    strLabels      = "    lrb_labels = [\"营业收入\", \"营业成本\", \"营业利润\", \"利润总额\", \"净利润\"]";
    vector<double> vecShowData;
    bool bYuan = (cwbb.lrb.strDW=="元");
    if (cwbb.lrb.strDW == "元")
    {
        strIniValues   = "    lrb_initial_values = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq/10000.0f) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_sq/10000.0f) + ", "
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_sq/10000.0f) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_sq/10000.0f) + ", "
                + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "]";
        strFinalValues = "    lrb_final_values = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq/10000.0f) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_bq/10000.0f) + ", "
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_bq/10000.0f) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_bq/10000.0f) + ", "
                + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq/10000.0f) + "]";
    }
    else
    {
        strIniValues   = "    lrb_initial_values = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_sq) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_sq) + ", "
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_sq) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_sq) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "]";
        strFinalValues = "    lrb_final_values = [" + CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dyycb_bq) + ", "
                + CWTJ_Base::GetStrDouble(cwbb.lrb.dyylr_bq) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.dlrze_bq) + ", " + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq) + "]";
    }
    vector<QString> vecAllChart;
    vecAllChart.push_back(strLabels);
    vecAllChart.push_back(strIniValues);
    vecAllChart.push_back(strFinalValues);

    vecShowData.push_back(cwbb.lrb.dyysr_sq);
    vecShowData.push_back(cwbb.lrb.dyycb_sq);
    vecShowData.push_back(cwbb.lrb.dyylr_sq);
    vecShowData.push_back(cwbb.lrb.dlrze_sq);
    vecShowData.push_back(cwbb.lrb.djlr_sq);
    vecShowData.push_back(cwbb.lrb.dyysr_bq);
    vecShowData.push_back(cwbb.lrb.dyycb_bq);
    vecShowData.push_back(cwbb.lrb.dyylr_bq);
    vecShowData.push_back(cwbb.lrb.dlrze_bq);
    vecShowData.push_back(cwbb.lrb.djlr_bq);
    double dDif = GetMaxMinDif(vecShowData);
    QString strLineVSepQC, strLineVSepQM;
    strLineVSepQC.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/30.0f);
    strLineVSepQM.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/15.0f);

    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(8, 6.2))\n"
                          "    x = np.arange(len(lrb_labels))\n"
                          "    ax.plot(x, lrb_initial_values, color=\"" + strColor1 + "\", linewidth=3.5, marker='o', markersize=8, label='"
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "')\n"
                          "    ax.plot(x, lrb_final_values, color=\"" + strColor2 + "\", linewidth=3.5, marker='o', markersize=8, label='"
                          + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "')\n"
                          "    for i, v in enumerate(lrb_initial_values):\n"
                          "        ax.text(i-0.2, v+" + strLineVSepQC + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\\n{v}万', "
                          "ha='center', fontsize=10, color=\"" + strColor1 + "\")\n"
                          "    for i, v in enumerate(lrb_final_values):\n"
                          "        ax.text(i+0.2, v-" + strLineVSepQM + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\\n{v}万', "
                          "ha='center', fontsize=10, color=\"" + strColor2 + "\")\n"
                          "    ax.set_title('', pad=0, fontsize=14)\n"
                          "    ax.set_ylabel('金额（万元）', fontsize=12)\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(lrb_labels)\n"
                          "    ax.legend(loc='upper right', fontsize=10, bbox_to_anchor=(0.97, 0.95), bbox_transform=fig.transFigure)\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "lrbwhole.png");
}

bool CWTJ_DC_CW_ppt::GenLRB_whole(CWBB &cwbb, vector<QString>& vecAllLine, vector<int>& vecDeletePage,
                                  QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    vecAllLine.push_back("    slide18 = prs.slides[18]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    lrbwhole_png_path = os.path.join(\"" + strDir + "\", \"lrbwhole.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng("slide18", "lrbwhole_png_path", 50.0f, 130.0f, 600.0f));

    bool bYuan = (cwbb.lrb.strDW=="元");
    CWTJ_MS cwtjms;
    QString strLine, strYYSR, strYYCB, strYYLR, strLRZEJLR;
    strYYSR = "    replace_map_lrb_yysr = {\"1\": \"";
    strYYCB = "    replace_map_lrb_yycb = {\"2\": \"";
    strYYLR = "    replace_map_lrb_yylr = {\"3\": \"";
    strLRZEJLR = "    replace_map_lrb_lrzejlr = {\"4\": \"";
    if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
    {
        strLine = "营业收入为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元";
        if (cwbb.lrb.dyysr_sq != 0.0f)
        {
            strLine += "；同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq)) + "万元";
        }
        strYYSR += strLine + "\"}";
        vecAllLine.push_back(strYYSR);

        strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业成本为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元";
        if (cwbb.lrb.dyycb_sq != 0.0f)
        {
            strLine += "；同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq)) + "万元";
        }
        strYYCB += strLine + "\"}";
        vecAllLine.push_back(strYYCB);

        strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业利润为"
                + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元";
        if (cwbb.lrb.dyylr_sq != 0.0f)
        {
            strLine += "；" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq)) + "万元";
        }
        strYYLR += strLine + "\"}";
        vecAllLine.push_back(strYYLR);

        if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq) && qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq))
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额与净利润，和营业利润一致";
        else if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq)) // 利润总额和营业利润一致，净利润
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额与营业利润一致；净利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元";
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq)) // 利润总额与营业利润一致，净利润不一致
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元"
                    + "；净利润与营业利润一致";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元";
            }
        }
        else
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "利润总额为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元"
                    + "；净利润为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
            if (cwbb.lrb.djlr_sq != 0.0f)
            {
                strLine += "，同时" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "净利润为"
                        + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)) + "万元";
            }
        }
        strLRZEJLR += strLine + "\"}";
        vecAllLine.push_back(strLRZEJLR);
    }
    else // 同期对比的情况
    {
        if (qFuzzyCompare(cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq)) // 营业收入不变
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq)) + "万元；";
        }
        else
        {
            strLine = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "营业收入为"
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
                        + ((cwbb.lrb.dyysr_bq>cwbb.lrb.dyysr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyysr_sq-cwbb.lrb.dyysr_bq, qAbs(cwbb.lrb.dyysr_sq)));

            }
        }
        strYYSR += strLine + "\"}";
        vecAllLine.push_back(strYYSR);

        if (qFuzzyCompare(cwbb.lrb.dyycb_bq, cwbb.lrb.dyycb_sq)) // 营业成本不变
        {
            strLine = "营业成本与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq)) + "万元；";
        }
        else
        {
            strLine = "营业成本为"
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
                        + ((cwbb.lrb.dyycb_bq>cwbb.lrb.dyycb_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyycb_bq-cwbb.lrb.dyycb_sq, qAbs(cwbb.lrb.dyycb_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyycb_sq-cwbb.lrb.dyycb_bq, qAbs(cwbb.lrb.dyycb_sq)));

            }
        }
        strYYCB += strLine + "\"}";
        vecAllLine.push_back(strYYCB);

        if (qFuzzyCompare(cwbb.lrb.dyylr_bq, cwbb.lrb.dyylr_sq)) // 营业利润不变
        {
            strLine = "营业利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                        cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq)) + "万元；";
        }
        else
        {
            strLine = "营业利润为"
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
                        + ((cwbb.lrb.dyylr_bq>cwbb.lrb.dyylr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.dyylr_bq-cwbb.lrb.dyylr_sq, qAbs(cwbb.lrb.dyylr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.dyylr_sq-cwbb.lrb.dyylr_bq, qAbs(cwbb.lrb.dyylr_sq)));

            }
        }
        strYYLR += strLine + "\"}";
        vecAllLine.push_back(strYYLR);

        if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq) && qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq))
        {
            strLine = "利润总额、净利润与营业利润一致";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "，其中净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "也" +
                            cwtjms.GetSame();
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
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.dlrze_bq, cwbb.lrb.dyylr_bq)) // 利润总额与营业利润保持一致，但是净利润不一致
        {
            strLine = "利润总额与营业利润保持一致；";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                            cwtjms.GetSame() + "，为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元";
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
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        else if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.dyylr_bq)) // 净利润一致，但利润总额不一致
        {
            strLine = "利润总额" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元；";
            strLine += "净利润" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "与营业利润保持一致，";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "并且净利润与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "也" +
                            cwtjms.GetSame();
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
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        else
        {
            strLine = "利润总额" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "为"
                    + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq)) + "万元；";
            strLine += "净利润为" + (bYuan?CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f):CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)) + "万元，";
            if (qFuzzyCompare(cwbb.lrb.djlr_bq, cwbb.lrb.djlr_sq)) // 净利润不变
            {
                strLine += "与" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) +
                            cwtjms.GetSame();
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
                            + ((cwbb.lrb.djlr_bq>cwbb.lrb.djlr_sq)?CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq)):CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq)));

                }
            }
        }
        strLRZEJLR += strLine + "\"}";
        vecAllLine.push_back(strLRZEJLR);
    }
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide18", "replace_map_lrb_yysr"));
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide18", "replace_map_lrb_yycb"));
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide18", "replace_map_lrb_yylr"));
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide18", "replace_map_lrb_lrzejlr"));

    return true;
}

bool CWTJ_DC_CW_ppt::GenLRB_srcb_png(CWBB &cwbb, double& dTotalSR, double& dTotalCB, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if ((cwbb.lrb.dyysr_bq==0.0f&&cwbb.lrb.dqtsy_bq==0.0f&&cwbb.lrb.dtzsy_bq==0&&cwbb.lrb.djcktqsy_bq==0.0f&&cwbb.lrb.dgyjzbdsy_bq==0.0f
            &&cwbb.lrb.dxyjzss_bq==0.0f&&cwbb.lrb.dzcjzss_bq==0.0f&&cwbb.lrb.dzcczsy_bq==0.0f)
            || (cwbb.lrb.dyycb_bq==0.0f&&cwbb.lrb.dsjjfj_bq==0.0f&&cwbb.lrb.dxsfy_bq==0.0f&&cwbb.lrb.dglfy_bq==0.0f&&cwbb.lrb.dyffy_bq==0.0f
            &&cwbb.lrb.dcwfy_bq==0.0f)) // 所有的收入都为0，或者所有的成本都为0的时候，就提前退出了
        return true;

    QStringList lstSR, lstCB;
    lstSR.append("营业收入");
    lstCB.append("营业成本");
    bool bHaveNegative = false;
    QString strSRLabels, strCBLabels, strSRValues, strCBValues;
    strSRLabels = "    srcb_sr_labels = [\"营业收入\"";
    strSRValues = "    srcb_sr_values = [";
    vector<double> vecShowDataSR, vecShowDataCB;
    if (cwbb.lrb.strDW == "元")
        strSRValues += CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq/10000.0f);
    else
        strSRValues += CWTJ_Base::GetStrDouble(cwbb.lrb.dyysr_bq);
    vecShowDataSR.push_back(cwbb.lrb.dyysr_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.dqtsy_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.dtzsy_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.djcktqsy_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.dgyjzbdsy_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.dxyjzss_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.dzcjzss_bq);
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
        vecShowDataSR.push_back(cwbb.lrb.dzcczsy_bq);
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
    vecShowDataCB.push_back(cwbb.lrb.dyycb_bq);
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
        vecShowDataCB.push_back(cwbb.lrb.dsjjfj_bq);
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
        vecShowDataCB.push_back(cwbb.lrb.dxsfy_bq);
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
        vecShowDataCB.push_back(cwbb.lrb.dglfy_bq);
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
        vecShowDataCB.push_back(cwbb.lrb.dcwfy_bq);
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
        vecShowDataCB.push_back(cwbb.lrb.dyffy_bq);
    }
    strCBLabels += "]";
    strCBValues += "]";

    vector<QString> vecAllChart;
    vecAllChart.push_back(strSRLabels);
    vecAllChart.push_back(strSRValues);

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    double dDif = GetMaxMinDif(vecShowDataSR);
    vecAllChart.push_back("    color_qc = \"" + strColor1 + "\"\n"
                          "    fig, ax = plt.subplots(figsize=(6.8, 7.5))\n"
                          "    x = np.arange(len(srcb_sr_labels))\n"
                          "    width = 0.25\n"
                          "    rects1 = ax.bar(x, srcb_sr_values, width, color=color_qc, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "')\n"
                          "    ax.set_ylabel('金额（万元）')\n"
                          "    ax.set_title('', pad=0, loc='left')\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(srcb_sr_labels)\n"
                          "    def autolabel(rects, label_prefix, x_offset=0):\n"
                          "        for rect in rects:\n"
                          "            height = rect.get_height()\n"
                          "            ax.annotate(f'{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(x_offset, 0.0),\n"
                          "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "')\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.legend(loc='upper right', fontsize=10, bbox_to_anchor=(0.97, 0.95), bbox_transform=fig.transFigure)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    if (!CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "lrb_sr.png"))
        return false;

    vecAllChart.clear();
    vecAllChart.push_back(strCBLabels);
    vecAllChart.push_back(strCBValues);
    dDif = GetMaxMinDif(vecShowDataCB);
    vecAllChart.push_back("    color_qc = \"" + strColor2 + "\"\n"
                          "    fig, ax = plt.subplots(figsize=(6.8, 7.5))\n"
                          "    x = np.arange(len(srcb_cb_labels))\n"
                          "    width = 0.25\n"
                          "    rects1 = ax.bar(x, srcb_cb_values, width, color=color_qc, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "')\n"
                          "    ax.set_ylabel('金额（万元）')\n"
                          "    ax.set_title('', pad=0, loc='left')\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(srcb_cb_labels)\n"
                          "    def autolabel(rects, label_prefix, x_offset=0):\n"
                          "        for rect in rects:\n"
                          "            height = rect.get_height()\n"
                          "            ax.annotate(f'{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(x_offset, 0.0),\n"
                          "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=10, color=\"" + strTextColor + "\")\n"
                          "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "')\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.legend(loc='upper right', fontsize=10, bbox_to_anchor=(0.97, 0.95), bbox_transform=fig.transFigure)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "lrb_cb.png");
}

bool CWTJ_DC_CW_ppt::GenLRB_srfx(CWBB &cwbb, double& dTotalSR,
                                 vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if ((cwbb.lrb.dyysr_bq==0.0f&&cwbb.lrb.dqtsy_bq==0.0f&&cwbb.lrb.dtzsy_bq==0&&cwbb.lrb.djcktqsy_bq==0.0f&&cwbb.lrb.dgyjzbdsy_bq==0.0f
            &&cwbb.lrb.dxyjzss_bq==0.0f&&cwbb.lrb.dzcjzss_bq==0.0f&&cwbb.lrb.dzcczsy_bq==0.0f)
            || (cwbb.lrb.dyycb_bq==0.0f&&cwbb.lrb.dsjjfj_bq==0.0f&&cwbb.lrb.dxsfy_bq==0.0f&&cwbb.lrb.dglfy_bq==0.0f&&cwbb.lrb.dyffy_bq==0.0f
            &&cwbb.lrb.dcwfy_bq==0.0f)) // 所有的收入都为0，或者所有的成本都为0的时候，就提前退出了
    {
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecDeletePage.push_back(21);
        vecDeletePage.push_back(22);
        vecDeletePage.push_back(23);
        vecDeletePage.push_back(24);
        return true;
    }

    QStringList lstTable;
    vector<QStringList> vecTContent;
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

    QString strSlideName, strSlide;
    switch (vecTContent.size())
    {
    case 1:
        strSlide = "19";
        strSlideName = "slide19";
        vecAllLine.push_back("    slide19 = prs.slides[19]");
        vecDeletePage.push_back(20);
        vecDeletePage.push_back(21);
        vecDeletePage.push_back(22);
        vecDeletePage.push_back(23);
        vecDeletePage.push_back(24);
        break;
    case 2:
        strSlide = "20";
        strSlideName = "slide20";
        vecAllLine.push_back("    slide20 = prs.slides[20]");
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(21);
        vecDeletePage.push_back(22);
        vecDeletePage.push_back(23);
        vecDeletePage.push_back(24);
        break;
    case 3:
        strSlide = "21";
        strSlideName = "slide21";
        vecAllLine.push_back("    slide21 = prs.slides[21]");
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecDeletePage.push_back(22);
        vecDeletePage.push_back(23);
        vecDeletePage.push_back(24);
        break;
    case 4:
        strSlide = "22";
        strSlideName = "slide22";
        vecAllLine.push_back("    slide22 = prs.slides[22]");
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecDeletePage.push_back(21);
        vecDeletePage.push_back(23);
        vecDeletePage.push_back(24);
        break;
    default:
        if (vecTContent.at(0).count() == 4)
        {
            strSlide = "23";
            strSlideName = "slide23";
            vecAllLine.push_back("    slide23 = prs.slides[23]");
            vecDeletePage.push_back(19);
            vecDeletePage.push_back(20);
            vecDeletePage.push_back(21);
            vecDeletePage.push_back(22);
            vecDeletePage.push_back(24);
        }
        else
        {
            strSlide = "24";
            strSlideName = "slide24";
            vecAllLine.push_back("    slide24 = prs.slides[24]");
            vecDeletePage.push_back(19);
            vecDeletePage.push_back(20);
            vecDeletePage.push_back(21);
            vecDeletePage.push_back(22);
            vecDeletePage.push_back(23);
        }
        break;
    }
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    lrb_sr_png_path = os.path.join(\"" + strDir + "\", \"lrb_sr.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "lrb_sr_png_path", (vecTContent.size()<=3)?68.0f:25.0f, 110.0f, 620.0f));

    QString strIndex;
    if (vecTContent.size() < 5)
    {
        for (int i=0; i<vecTContent.size(); ++i)
        {
            strIndex.sprintf("%d", i+1);
            lstTable = vecTContent.at(i);
            if (lstTable.count() == 4)
                strLine = "    replace_map_lrb_sr_" + strIndex + " = {\"" + strIndex + "-1\": \"" + lstTable.at(0) + "\", \"" + strIndex + "-2\": \"" + cwbb.lrb.strBQName + "\", \""
                        + strIndex + "-3\": \"" + lstTable.at(1) + "万\", \"" + strIndex + "-4\": \"占比\", \"" + strIndex + "-5\": \"" + lstTable.at(2) + "\", \"" + strIndex
                        + "-6\": \"" + lstTable.at(3) + "\"}";
            else if (lstTable.count() == 6)
                strLine = "    replace_map_lrb_sr_" + strIndex + " = {\"" + strIndex + "-1\": \"" + lstTable.at(0) + "\", \"" + strIndex + "-2\": \"" + cwbb.lrb.strBQName + "\", \""
                        + strIndex + "-3\": \"" + lstTable.at(1) + "万\", \"" + strIndex + "-4\": \"占比\", \"" + strIndex + "-5\": \"" + lstTable.at(2) + "\", \"" + strIndex
                        + "-6\": \"" + lstTable.at(5) + "\"}";

            vecAllLine.push_back(strLine);
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_lrb_sr_"+strIndex));
        }
    }
    else
    {
        strLine = "    lrb_sr_table_data = [";
        for (int i=0; i<vecTContent.size(); ++i)
        {
            lstTable = vecTContent.at(i);
            if (lstTable.count() == 4)
                strLine += "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\"], ";
            else if (lstTable.count() == 6)
                strLine += "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(5) + "\"], ";
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", lrb_sr_table_data)");

        vecAllLine.push_back("    defaultcolor_lrb_srfx = RGBColor(255, 255, 255)");
        if (vecTContent.at(0).count() == 4)
        {
            vecAllLine.push_back("    table_cell_lrb_srfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\"");
            vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_lrb_srfx, defaultcolor_lrb_srfx)");
        }
        else
        {
            vecAllLine.push_back("    table_cell_lrb_srfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\"");
            vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_lrb_srfx, defaultcolor_lrb_srfx)");
            vecAllLine.push_back("    table_cell_lrb_srfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\"");
            vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_lrb_srfx, defaultcolor_lrb_srfx)");
        }

        switch (vecTContent.size())
        {
        case 5:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=1.058)");
            break;
        case 6:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.908)");
            break;
        case 7:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.799)");
            break;
        case 8:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.705)");
            break;
        default:
            break;
        }
    }

    return true;
}

void CWTJ_DC_CW_ppt::AddSRCBItem(CWBB& cwbb, QString strName, bool bSQIsBNLJ, bool bYuan, double dbq, double dsq, double dTotal, QStringList& lstTable,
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

bool CWTJ_DC_CW_ppt::GenLRB_cbfx(CWBB &cwbb, double &dTotalCB, vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if ((cwbb.lrb.dyysr_bq==0.0f&&cwbb.lrb.dqtsy_bq==0.0f&&cwbb.lrb.dtzsy_bq==0&&cwbb.lrb.djcktqsy_bq==0.0f&&cwbb.lrb.dgyjzbdsy_bq==0.0f
            &&cwbb.lrb.dxyjzss_bq==0.0f&&cwbb.lrb.dzcjzss_bq==0.0f&&cwbb.lrb.dzcczsy_bq==0.0f)
            || (cwbb.lrb.dyycb_bq==0.0f&&cwbb.lrb.dsjjfj_bq==0.0f&&cwbb.lrb.dxsfy_bq==0.0f&&cwbb.lrb.dglfy_bq==0.0f&&cwbb.lrb.dyffy_bq==0.0f
            &&cwbb.lrb.dcwfy_bq==0.0f)) // 所有的收入都为0，或者所有的成本都为0的时候，就提前退出了
    {
        vecDeletePage.push_back(25);
        vecDeletePage.push_back(26);
        vecDeletePage.push_back(27);
        vecDeletePage.push_back(28);
        vecDeletePage.push_back(29);
        vecDeletePage.push_back(30);
        return true;
    }

    QStringList lstTable;
    vector<QStringList> vecTContent;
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

    QString strSlideName, strSlide;
    switch (vecTContent.size())
    {
    case 1:
        strSlide = "25";
        strSlideName = "slide25";
        vecAllLine.push_back("    slide25 = prs.slides[25]");
        vecDeletePage.push_back(26);
        vecDeletePage.push_back(27);
        vecDeletePage.push_back(28);
        vecDeletePage.push_back(29);
        vecDeletePage.push_back(30);
        break;
    case 2:
        strSlide = "26";
        strSlideName = "slide26";
        vecAllLine.push_back("    slide26 = prs.slides[26]");
        vecDeletePage.push_back(25);
        vecDeletePage.push_back(27);
        vecDeletePage.push_back(28);
        vecDeletePage.push_back(29);
        vecDeletePage.push_back(30);
        break;
    case 3:
        strSlide = "27";
        strSlideName = "slide27";
        vecAllLine.push_back("    slide27 = prs.slides[27]");
        vecDeletePage.push_back(25);
        vecDeletePage.push_back(26);
        vecDeletePage.push_back(28);
        vecDeletePage.push_back(29);
        vecDeletePage.push_back(30);
        break;
    case 4:
        strSlide = "28";
        strSlideName = "slide28";
        vecAllLine.push_back("    slide28 = prs.slides[28]");
        vecDeletePage.push_back(25);
        vecDeletePage.push_back(26);
        vecDeletePage.push_back(27);
        vecDeletePage.push_back(29);
        vecDeletePage.push_back(30);
        break;
    default:
        if (vecTContent.at(0).count() == 4)
        {
            strSlide = "29";
            strSlideName = "slide29";
            vecAllLine.push_back("    slide29 = prs.slides[29]");
            vecDeletePage.push_back(25);
            vecDeletePage.push_back(26);
            vecDeletePage.push_back(27);
            vecDeletePage.push_back(28);
            vecDeletePage.push_back(30);
        }
        else
        {
            strSlide = "30";
            strSlideName = "slide30";
            vecAllLine.push_back("    slide30 = prs.slides[30]");
            vecDeletePage.push_back(25);
            vecDeletePage.push_back(26);
            vecDeletePage.push_back(27);
            vecDeletePage.push_back(28);
            vecDeletePage.push_back(29);
        }
        break;
    }
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    lrb_cb_png_path = os.path.join(\"" + strDir + "\", \"lrb_cb.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "lrb_cb_png_path", (vecTContent.size()<=3)?68.0f:25.0f, 110.0f, 620.0f));

    QString strIndex;
    if (vecTContent.size() < 5)
    {
        for (int i=0; i<vecTContent.size(); ++i)
        {
            strIndex.sprintf("%d", i+1);
            lstTable = vecTContent.at(i);
            if (lstTable.count() == 4)
                strLine = "    replace_map_lrb_cb_" + strIndex + " = {\"" + strIndex + "-1\": \"" + lstTable.at(0) + "\", \"" + strIndex + "-2\": \"" + cwbb.lrb.strBQName + "\", \""
                        + strIndex + "-3\": \"" + lstTable.at(1) + "万\", \"" + strIndex + "-4\": \"占比\", \"" + strIndex + "-5\": \"" + lstTable.at(2) + "\", \"" + strIndex
                        + "-6\": \"" + lstTable.at(3) + "\"}";
            else if (lstTable.count() == 6)
                strLine = "    replace_map_lrb_cb_" + strIndex + " = {\"" + strIndex + "-1\": \"" + lstTable.at(0) + "\", \"" + strIndex + "-2\": \"" + cwbb.lrb.strBQName + "\", \""
                        + strIndex + "-3\": \"" + lstTable.at(1) + "万\", \"" + strIndex + "-4\": \"占比\", \"" + strIndex + "-5\": \"" + lstTable.at(2) + "\", \"" + strIndex
                        + "-6\": \"" + lstTable.at(5) + "\"}";

            vecAllLine.push_back(strLine);
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_lrb_cb_"+strIndex));
        }
    }
    else
    {
        strLine = "    lrb_cb_table_data = [";
        for (int i=0; i<vecTContent.size(); ++i)
        {
            lstTable = vecTContent.at(i);
            if (lstTable.count() == 4)
                strLine += "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\"], ";
            else if (lstTable.count() == 6)
                strLine += "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(5) + "\"], ";
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", lrb_cb_table_data)");

        vecAllLine.push_back("    defaultcolor_lrb_cbfx = RGBColor(255, 255, 255)");
        if (vecTContent.at(0).count() == 4)
        {
            vecAllLine.push_back("    table_cell_lrb_cbfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\"");
            vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_lrb_cbfx, defaultcolor_lrb_cbfx)");
        }
        else
        {
            vecAllLine.push_back("    table_cell_lrb_cbfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\"");
            vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_lrb_cbfx, defaultcolor_lrb_cbfx)");
            vecAllLine.push_back("    table_cell_lrb_cbfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\"");
            vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_lrb_cbfx, defaultcolor_lrb_cbfx)");
        }

        switch (vecTContent.size())
        {
        case 5:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=1.058)");
            break;
        case 6:
            vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.908)");
            break;
        default:
            break;
        }
    }

    return true;
}

bool CWTJ_DC_CW_ppt::GenLRB_zb(CWBB &cwbb, vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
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

    vecAllLine.push_back("    slide31 = prs.slides[31]");
    QString strJLR, strMLL, strLRL, strJLL;
    strJLR = "    replace_map_jlr = {";
    strMLL = "    replace_map_mll = {";
    strLRL = "    replace_map_lrl = {";
    strJLL = "    replace_map_jll = {";
    if (cwbb.lrb.bSQIsBNLJ) // 是本年累计的情况
    {
        if (cwbb.lrb.djlr_bq > 0.0f) // 净利润
        {
            if (cwbb.lrb.strDW == "元")
                strJLR += "\"1-1\": \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f)+ "万元\", ";
            else
                strJLR += "\"1-1\": \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)+ "万元\", ";
        }
        else if (cwbb.lrb.djlr_bq < 0.0f)
        {
            if (cwbb.lrb.strDW == "元")
                strJLR += "\"1-1\": \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq/10000.0f)+ "万元\", ";
            else
                strJLR += "\"1-1\": \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq)+ "万元\", ";
        }
        else
            strJLR += "\"1-1\": \"0.00万元\", ";
        QString strSQName = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
        if (cwbb.lrb.strDW == "元")
            strJLR += "\"1-2\": \"" + strSQName + "净利润：" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq/10000.0f)+ "万元\"}";
        else
            strJLR += "\"1-2\": \"" + strSQName + "净利润：" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq)+ "万元\"}";
        vecAllLine.push_back(strJLR);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_jlr"));

        double dmll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dmll_sq = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq) / cwbb.lrb.dyysr_sq * 100.0f;
        if (dmll_bq != 0.0f)
            strMLL += "\"2-1\": \"" + CWTJ_Base::GetBFB(dmll_bq, 100.0f)+ "\", ";
        else
            strMLL += "\"2-1\": \"0.00%\", ";
        strMLL += "\"2-2\": \"" + strSQName + "毛利率：" + CWTJ_Base::GetBFB(dmll_sq, 100.0f)+ "\"}";
        vecAllLine.push_back(strMLL);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_mll"));

        double dlrl_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dlrl_sq = cwbb.lrb.dyylr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (dlrl_bq != 0.0f)
            strLRL += "\"3-1\": \"" + CWTJ_Base::GetBFB(dlrl_bq, 100.0f)+ "\", ";
        else
            strLRL += "\"3-1\": \"0.00%\", ";
        strLRL += "\"3-2\": \"" + strSQName + "利润率：" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f)+ "\"}";
        vecAllLine.push_back(strLRL);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_lrl"));

        double djll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            djll_sq = cwbb.lrb.djlr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (djll_bq != 0.0f)
            strJLL += "\"4-1\": \"" + CWTJ_Base::GetBFB(djll_bq, 100.0f)+ "\", ";
        else
            strJLL += "\"4-1\": \"0.00%\", ";
        strJLL += "\"4-2\": \"" + strSQName + "净利率：" + CWTJ_Base::GetBFB(djll_sq, 100.0f)+ "\"}";
        vecAllLine.push_back(strJLL);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_jll"));
    }
    else // 是和往年同期对比
    {
        if (cwbb.lrb.djlr_sq != 0.0f)
        {
            if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 净利润上涨
                strJLR += "\"1-1\": \"↑" + CWTJ_Base::GetBFB(cwbb.lrb.djlr_bq-cwbb.lrb.djlr_sq, qAbs(cwbb.lrb.djlr_sq))+ "\", ";
            else
                strJLR += "\"1-1\": \"↓" + CWTJ_Base::GetBFB(cwbb.lrb.djlr_sq-cwbb.lrb.djlr_bq, qAbs(cwbb.lrb.djlr_sq))+ "\", ";
        }
        else
        {
            if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq) // 净利润上涨
                strJLR += "\"1-1\": \"↑100.00%\", ";
            else if (cwbb.lrb.djlr_bq < cwbb.lrb.djlr_sq)
                strJLR += "\"1-1\": \"↓100.00%\", ";
            else
                strJLR += "\"1-1\": \"0.00%\", ";
        }
        if (cwbb.lrb.djlr_bq > cwbb.lrb.djlr_sq)
        {
            if (cwbb.lrb.strDW == "元")
                strJLR += "\"1-2\": \"从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "万元升至" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq/10000.0f) + "万元\"}";
            else
                strJLR += "\"1-2\": \"从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "万元升至" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq) + "万元\"}";
        }
        else if (cwbb.lrb.djlr_bq < cwbb.lrb.djlr_sq)
        {
            if (cwbb.lrb.strDW == "元")
                strJLR += "\"1-2\": \"从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "万元降至" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq/10000.0f) + "万元\"}";
            else
                strJLR += "\"1-2\": \"从" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "万元降至" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_bq) + "万元\"}";
        }
        else
        {
            if (cwbb.lrb.strDW == "元")
                strJLR += "\"1-2\": \"保持" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq/10000.0f) + "万元\"}";
            else
                strJLR += "\"1-2\": \"保持" + CWTJ_Base::GetStrDouble(cwbb.lrb.djlr_sq) + "万元\"}";
        }
        vecAllLine.push_back(strJLR);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_jlr"));

        double dmll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dmll_sq = (cwbb.lrb.dyysr_sq-cwbb.lrb.dyycb_sq) / cwbb.lrb.dyysr_sq * 100.0f;
        if (dmll_bq > dmll_sq)
            strMLL += "\"2-1\": \"↑" + CWTJ_Base::GetBFB(dmll_bq-dmll_sq, 100.0f)+ "\", ";
        else if (dmll_bq < dmll_sq)
            strMLL += "\"2-1\": \"↓" + CWTJ_Base::GetBFB(dmll_sq-dmll_bq, 100.0f)+ "\", ";
        else
            strMLL += "\"2-1\": \"0.00%\", ";
        if (dmll_bq > dmll_sq)
            strMLL += "\"2-2\": \"从" + CWTJ_Base::GetBFB(dmll_sq, 100.0f) + "升至" + CWTJ_Base::GetBFB(dmll_bq, 100.0f) + "\"}";
        else if (dmll_bq < dmll_sq)
            strMLL += "\"2-2\": \"从" + CWTJ_Base::GetBFB(dmll_sq, 100.0f) + "降至" + CWTJ_Base::GetBFB(dmll_bq, 100.0f) + "\"}";
        else
            strMLL += "\"2-2\": \"保持" + CWTJ_Base::GetBFB(dmll_sq, 100.0f) + "不变\"}";
        vecAllLine.push_back(strMLL);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_mll"));

        double dlrl_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            dlrl_sq = cwbb.lrb.dyylr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (dlrl_bq > dlrl_sq)
            strLRL += "\"3-1\": \"↑" + CWTJ_Base::GetBFB(dlrl_bq-dlrl_sq, 100.0f)+ "\", ";
        else if (dlrl_bq < dlrl_sq)
            strLRL += "\"3-1\": \"↓" + CWTJ_Base::GetBFB(dlrl_sq-dlrl_bq, 100.0f)+ "\", ";
        else
            strLRL += "\"3-1\": \"0.00%\", ";
        if (dlrl_bq > dlrl_sq)
            strLRL += "\"3-2\": \"从" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f) + "升至" + CWTJ_Base::GetBFB(dlrl_bq, 100.0f) + "\"}";
        else if (dlrl_bq < dlrl_sq)
            strLRL += "\"3-2\": \"从" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f) + "降至" + CWTJ_Base::GetBFB(dlrl_bq, 100.0f) + "\"}";
        else
            strLRL += "\"3-2\": \"保持" + CWTJ_Base::GetBFB(dlrl_sq, 100.0f) + "不变\"}";
        vecAllLine.push_back(strLRL);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_lrl"));

        double djll_sq = 0.0f;
        if (cwbb.lrb.dyysr_sq != 0.0f)
            djll_sq = cwbb.lrb.djlr_sq / cwbb.lrb.dyysr_sq * 100.0f;
        if (djll_bq > djll_sq)
            strJLL += "\"4-1\": \"↑" + CWTJ_Base::GetBFB(djll_bq-djll_sq, 100.0f)+ "\", ";
        else if (djll_bq < djll_sq)
            strJLL += "\"4-1\": \"↓" + CWTJ_Base::GetBFB(djll_sq-djll_bq, 100.0f)+ "\", ";
        else
            strJLL += "\"4-1\": \"0.00%\", ";
        if (djll_bq > djll_sq)
            strJLL += "\"4-2\": \"从" + CWTJ_Base::GetBFB(djll_sq, 100.0f) + "升至" + CWTJ_Base::GetBFB(djll_bq, 100.0f) + "\"}";
        else if (djll_bq < djll_sq)
            strJLL += "\"4-2\": \"从" + CWTJ_Base::GetBFB(djll_sq, 100.0f) + "降至" + CWTJ_Base::GetBFB(djll_bq, 100.0f) + "\"}";
        else
            strJLL += "\"4-2\": \"保持" + CWTJ_Base::GetBFB(djll_sq, 100.0f) + "不变\"}";
        vecAllLine.push_back(strJLL);
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_jll"));
    }

    CWTJ_MS cwtjms;
    CWTJ_ZB cwtjzb;
    bool bYuan = (cwbb.lrb.strDW=="元");
    QString strTemp;
    QString strLine = "    replace_map_lrb_zbfx = {\"1\": \"";
    if (cwbb.lrb.bSQIsBNLJ) // 上期是本年累计的情况
    {
        strLine += "本期净利润 " + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq) + " 万元";
        strTemp = cwtjzb.GetJLR_MS(cwbb, ehy);
        if (!strTemp.isEmpty())
        {
            strLine += "，";
            strLine += strTemp;
        }
        strLine += "\", ";
    }
    else // 可以同比的情况
    {
        strLine += "净利润 " + CWTJ_Base::GetLocaleDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq) + " 万元，";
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
        strLine += "\", ";
    }

    strLine += "\"2\": \"毛利率：" + cwtjzb.GetMLL_FX(cwbb, ehy) + "\", ";
    strLine += "\"3\": \"利润率：" + cwtjzb.GetLRL_FX(cwbb, ehy) + "\", ";
    strLine += "\"4\": \"净利率：" + cwtjzb.GetJLL_FX(cwbb, ehy) + "\"}";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide31", "replace_map_lrb_zbfx"));
    return true;
}

bool CWTJ_DC_CW_ppt::GenCWZB_fx_png(CWBB &cwbb, vector<QStringList>& vecTContent, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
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
    double dfysrb = 0.0f; // 费用收入比，陶良升于2026-08-17将营业成本剔除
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
    strLine = "    data = {\n";
    int nWD = 0;
    if (bldbl || bsdbl || bzcfzl)
    {
        ++nWD;
        strLine += "        \"偿债能力指标\": [\n";
        if (bldbl)
            strLine += "            {\"name\": \"流动比率\", \"value\": " + CWTJ_Base::GetStrDouble(dldbl) + "},\n";
        if (bsdbl)
            strLine += "            {\"name\": \"速动比率\", \"value\": " + CWTJ_Base::GetStrDouble(dsdbl) + "},\n";
        if (bzcfzl)
            strLine += "            {\"name\": \"资产负债率\", \"value\": " + CWTJ_Base::GetBFB(dzcfzl, 100.0f).remove("%") + "},\n";
        if (strLine.right(1) == "\n")
            strLine = strLine.left(strLine.length()-1);
        strLine += "],\n";
    }

    if (bmll || blrl || bjll || bjzcsyl)
    {
        ++nWD;
        strLine += "        \"盈利能力指标\": [\n";
        if (bmll)
            strLine += "            {\"name\": \"毛利率\", \"value\": " + CWTJ_Base::GetBFB(dmll, 100.0f).remove("%") + "},\n";
        if (blrl)
            strLine += "            {\"name\": \"利润率\", \"value\": " + CWTJ_Base::GetBFB(dlrl, 100.0f).remove("%") + "},\n";
        if (bjll)
            strLine += "            {\"name\": \"净利率\", \"value\": " + CWTJ_Base::GetBFB(djll, 100.0f).remove("%") + "},\n";
        if (bjzcsyl)
            strLine += "            {\"name\": \"净资产收益率\", \"value\": " + CWTJ_Base::GetBFB(djzcsyl, 100.0f).remove("%") + "},\n";
        if (strLine.right(1) == "\n")
            strLine = strLine.left(strLine.length()-1);
        strLine += "],\n";
    }

    if (byszkzzl || bchzzl)
    {
        ++nWD;
        strLine += "        \"运营效率指标\": [\n";
        if (byszkzzl)
            strLine += "            {\"name\": \"应收账款周转率\", \"value\": " + CWTJ_Base::GetStrDouble(dyszkzzl) + "},\n";
        if (bchzzl)
            strLine += "            {\"name\": \"存货周转率\", \"value\": " + CWTJ_Base::GetStrDouble(dchzzl) + "},\n";
        if (strLine.right(1) == "\n")
            strLine = strLine.left(strLine.length()-1);
        strLine += "],\n";
    }

    if (byyfyl || bfysrb)
    {
        ++nWD;
        strLine += "        \"费用控制指标\": [\n";
        if (byyfyl)
            strLine += "            {\"name\": \"营业费用率\", \"value\": " + CWTJ_Base::GetBFB(dyyfyl, 100.0f).remove("%") + "},\n";
        if (bfysrb)
            strLine += "            {\"name\": \"费用收入比\", \"value\": " + CWTJ_Base::GetBFB(dfysrb, 100.0f).remove("%") + "},\n";
        if (strLine.right(1) == "\n")
            strLine = strLine.left(strLine.length()-1);
        strLine += "],\n";
    }

    if (btzsyzb || blxbzbs)
    {
        ++nWD;
        strLine += "        \"收益质量指标\": [\n";
        if (btzsyzb)
            strLine += "            {\"name\": \"投资收益占比\", \"value\": " + CWTJ_Base::GetBFB(dtzsyzb, 100.0f).remove("%") + "},\n";
        if (blxbzbs)
            strLine += "            {\"name\": \"利息保障倍数\", \"value\": " + CWTJ_Base::GetStrDouble(dlxbzbs) + "},\n";
        if (strLine.right(1) == "\n")
            strLine = strLine.left(strLine.length()-1);
        strLine += "],\n";
    }
    if (strLine.right(2) == ",\n")
        strLine = strLine.left(strLine.length()-2);
    strLine += "\n    }\n";

    QString strColor = "    base_colors = [";
    switch (nWD)
    {
    case 1:
        strColor += "\"" + strColor1 + "\"";
        break;
    case 2:
        strColor += "\"" + strColor1 + "\", \"" + strColor2 + "\"";
        break;
    case 3:
        strColor += "\"" + strColor1 + "\", \"" + strColor2 + "\", \"" + strColor3 + "\"";
        break;
    case 4:
        strColor += "\"" + strColor1 + "\", \"" + strColor2 + "\", \"" + strColor3 + "\", \"" + strColor4 + "\"";
        break;
    case 5:
        strColor += "\"" + strColor1 + "\", \"" + strColor2 + "\", \"" + strColor3 + "\", \"" + strColor4 + "\", \"" + strColor5 + "\"";
        break;
    default:
        break;
    }
    strColor += "]\n";

    QString strPicPath = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strPicPath.replace("/", "\\\\");
    vector<QString> vecAllChart;
    vecAllChart.push_back("import matplotlib.pyplot as plt\n"
                          "import squarify\n"
                          "import numpy as np\n"
                          "import os\n"
                          "import matplotlib.colors\n"
                          "\n"
                          "def generate_png():\n"
                          "    plt.rcParams[\"font.family\"] = [\"Microsoft YaHei\", \"SimHei\"]\n"
                          "    plt.rcParams['axes.unicode_minus'] = False\n" + strLine +
                          "\n"
                          "    sizes = []\n"
                          "    labels = []\n"
                          "    colors = []\n" + strColor +
                          "    color_idx = 0\n"
                          "    all_values = [sub[\"value\"] for main in data.values() for sub in main]\n"
                          "    min_val = min(all_values)\n"
                          "    if min_val <= 0:\n"
                          "        shift = abs(min_val) + 0.1\n"
                          "    else:\n"
                          "        shift = 0\n"
                          "    for main_category, subcategories in data.items():\n"
                          "        base_color = base_colors[color_idx]\n"
                          "        color_idx = (color_idx + 1) % len(base_colors)\n"
                          "        rgb = np.array(matplotlib.colors.to_rgb(base_color))\n"
                          "        sub_count = len(subcategories)\n"
                          "        for i, sub in enumerate(subcategories):\n"
                          "            original_value = sub[\"value\"]\n"
                          "            transformed_value = np.log1p(original_value + shift)\n"
                          "            sizes.append(transformed_value)\n"
                          "            if (main_category == \"盈利能力指标\" and sub[\"name\"]==\"净资产收益率\") or \\\n"
                          "               (main_category == \"盈利能力指标\" and sub[\"name\"]==\"净利率\") or \\\n"
                          "               (main_category == \"盈利能力指标\" and sub[\"name\"]==\"利润率\") or \\\n"
                          "               (main_category == \"盈利能力指标\" and sub[\"name\"]==\"毛利率\") or \\\n"
                          "               (main_category == \"偿债能力指标\" and sub[\"name\"]==\"资产负债率\") or \\\n"
                          "               (main_category == \"费用控制指标\" and sub[\"name\"]==\"费用收入比\") or \\\n"
                          "               (main_category == \"费用控制指标\" and sub[\"name\"]==\"营业费用率\") or \\\n"
                          "               (main_category == \"收益质量指标\" and sub[\"name\"]==\"投资收益占比\"):\n"
                          "                labels.append(f\"{main_category}\\n{sub['name']}：{sub['value']}%\")\n"
                          "            else:\n"
                          "                labels.append(f\"{main_category}\\n{sub['name']}：{sub['value']}\")\n"
                          "            lightness = 1.0 + (i - sub_count/2) * 0.15\n"
                          "            sub_color = np.clip(rgb * lightness, 0, 1)\n"
                          "            colors.append(sub_color)\n"
                          "    plt.figure(figsize=(16.1, 9.1), dpi=100)\n"
                          "    squarify.plot(sizes=sizes, label=labels, color=colors, alpha=0.9, text_kwargs={\"fontsize\": 14, \"color\": \"white\",})\n"
                          "    plt.axis(\"off\")\n"
                          "    plt.title(\"财务指标矩形树图\", fontsize=18, fontweight=\"bold\", pad=20" + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    save_path = os.path.join(\"" + strPicPath + "\", \"cwzbfx.png\")\n"
                          "    plt.tight_layout()\n"
                          "    plt.savefig(save_path, bbox_inches=\"tight\", transparent=True)\n"
                          "    plt.close()\n"
                          "\n"
                          "if __name__ == \"__main__\":\n"
                          "    generate_png()");
    if (!CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "cwzbfx.png", true))
        return false;

    QStringList lstTable;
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

    return true;
}

bool CWTJ_DC_CW_ppt::GenCWZB_fx(CWBB &cwbb, vector<QStringList>& vecTContent,
                                vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
{
    if (vecTContent.empty())
    {
        vecDeletePage.push_back(32);
        vecDeletePage.push_back(33);
        vecDeletePage.push_back(34);
        return true;
    }

    vecAllLine.push_back("    slide32 = prs.slides[32]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    cwzbfx_png_path = os.path.join(\"" + strDir + "\", \"cwzbfx.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng("slide32", "cwzbfx_png_path", 18.0f, 5.0f, 745.0f));

    QString strSlideName, strSlide;
    if (vecTContent.at(0).count() == 4)
    {
        strSlideName = "slide33";
        strSlide = "33";
        vecDeletePage.push_back(34);
    }
    else
    {
        strSlideName = "slide34";
        strSlide = "34";
        vecDeletePage.push_back(33);
    }

    QString strLine = "    cwzb_fx_table_data = [";
    for (int i=0; i<vecTContent.size(); ++i)
    {
        QStringList lstTable = vecTContent.at(i);
        if (lstTable.count()!=4 && lstTable.count()!=6)
        {
            strError = "财务指标数据解析异常";
            return false;
        }

        if (i%2 == 0)
            strLine += "[\"" + lstTable.at(0) + "\", \"";
        else
            strLine += "\"" + lstTable.at(0) + "\", \"";

        if (lstTable.count() == 4)
            strLine += lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3);
        else
            strLine += lstTable.at(2) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(4) + "\", \"" + lstTable.at(5);
        if (i%2 == 1)
            strLine += "\"], ";
        else
            strLine += "\", ";
    }
    if (vecTContent.size()%2 == 1)
    {
        if (vecTContent.at(0).count() == 4)
            strLine += "\"\", \"\", \"\", \"\"]]";
        else
            strLine += "\"\", \"\", \"\", \"\", \"\"]]";
    }
    else
    {
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
    }
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", cwzb_fx_table_data)");

    vecAllLine.push_back("    defaultcolor_cwzbfx = RGBColor(255, 255, 255)");
    if (vecTContent.at(0).count() == 4)
    {
        vecAllLine.push_back("    table_cell_cwzbfx = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\"");
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_cwzbfx, defaultcolor_cwzbfx)");
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 5, table_cell_cwzbfx, defaultcolor_cwzbfx)");
    }
    else
    {
        vecAllLine.push_back("    table_cell_cwzbfx_bq = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\"");
        vecAllLine.push_back("    table_cell_cwzbfx_sq = \"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\"");
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_cwzbfx_sq, defaultcolor_cwzbfx)");
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 6, table_cell_cwzbfx_sq, defaultcolor_cwzbfx)");
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_cwzbfx_bq, defaultcolor_cwzbfx)");
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 7, table_cell_cwzbfx_bq, defaultcolor_cwzbfx)");
    }
    if (vecTContent.size()==9 || vecTContent.size()==10)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=1.0)");
    else if (vecTContent.size()==11 || vecTContent.size()==12)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.9)");

    return true;
}

bool CWTJ_DC_CW_ppt::GenSummaryAndEnding(CWBB &cwbb, vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme)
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
    {
        // Original template summary variants are 35/36. Indices 24/25 belong
        // to income/cost analysis and may already be scheduled for deletion.
        vecDeletePage.push_back(35);
        vecDeletePage.push_back(36);
        return true;
    }

    CWTJ_MS cwtjms;
    QString strSlideName, strSlide;
    if (!s_cwztresult.strListAdv.empty())
    {
        strSlide = "35";
        strSlideName = "slide35";
        vecAllLine.push_back("    slide35 = prs.slides[35]");
        vecDeletePage.push_back(36);
    }
    else
    {
        strSlide = "36";
        strSlideName = "slide36";
        vecAllLine.push_back("    slide36 = prs.slides[36]");
        vecDeletePage.push_back(35);
    }

    QString strIndexTitle, strIndexMS;
    for (int i=0; i<s_cwztresult.strListAdv.count(); ++i)
    {
        strIndexTitle.sprintf("%d", i*2+1);
        strIndexMS.sprintf("%d", i*2+2);
        vecAllLine.push_back("    replace_map_adv = {\"1-" + strIndexTitle + "\": \"" + s_cwztresult.strListAdv.at(i) + "\", \"1-" + strIndexMS + "\": \""
                             + s_cwztresult.strListAdvMS.at(i) + "。\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_adv"));
    }
    if (!s_cwztresult.strListAdv.empty() && s_cwztresult.strListAdv.count()<3)
    {
        for (int i=s_cwztresult.strListAdv.count(); i<3; ++i)
        {
            strIndexTitle.sprintf("%d", i*2+1);
            strIndexMS.sprintf("%d", i*2+2);
            vecAllLine.push_back("    replace_map_adv_add = {\"1-" + strIndexTitle + "\": \"\", \"1-" + strIndexMS + "\": \"\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_adv_add"));
        }
    }

    for (int i=0; i<s_cwztresult.strListWeak.count(); ++i)
    {
        strIndexTitle.sprintf("%d", i*2+1);
        strIndexMS.sprintf("%d", i*2+2);
        vecAllLine.push_back("    replace_map_weak = {\"2-" + strIndexTitle + "\": \"" + s_cwztresult.strListWeak.at(i) + "\", \"2-" + strIndexMS + "\": \""
                             + s_cwztresult.strListWeakMS.at(i) + "。\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_weak"));
    }
    // Clear empty groups as well: otherwise visible template keys survive.
    if (s_cwztresult.strListWeak.count()<3)
    {
        for (int i=s_cwztresult.strListWeak.count(); i<3; ++i)
        {
            strIndexTitle.sprintf("%d", i*2+1);
            strIndexMS.sprintf("%d", i*2+2);
            vecAllLine.push_back("    replace_map_weak_add = {\"2-" + strIndexTitle + "\": \"\", \"2-" + strIndexMS + "\": \"\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_weak_add"));
        }
    }

    for (int i=0; i<s_cwztresult.strListYD.count(); ++i)
    {
        strIndexTitle.sprintf("%d", i*2+1);
        strIndexMS.sprintf("%d", i*2+2);
        vecAllLine.push_back("    replace_map_yd = {\"3-" + strIndexTitle + "\": \"" + s_cwztresult.strListYD.at(i) + "\", \"3-" + strIndexMS + "\": \""
                             + s_cwztresult.strListYDMS.at(i) + "。\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_yd"));
    }
    if (s_cwztresult.strListYD.count()<3)
    {
        for (int i=s_cwztresult.strListYD.count(); i<3; ++i)
        {
            strIndexTitle.sprintf("%d", i*2+1);
            strIndexMS.sprintf("%d", i*2+2);
            vecAllLine.push_back("    replace_map_yd_add = {\"3-" + strIndexTitle + "\": \"\", \"3-" + strIndexMS + "\": \"\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_yd_add"));
        }
    }

    QString strEnding = /*cwtjzb.GetEnding(cwbb, ehy)*/s_cwztresult.strEnding;
    if (strEnding.isEmpty())
    {
        vecAllLine.push_back("    replace_map_end = {\"end\": \"\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_end"));
    }
    else
    {
        vecAllLine.push_back("    replace_map_end = {\"end\": \"" + strEnding + "。\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_end"));
    }

    return true;
}
