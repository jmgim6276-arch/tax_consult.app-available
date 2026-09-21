#include "cwtjdcswppt.h"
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

SWFX_RESULT CWTJ_DC_SW_ppt::s_swfxresult;

double CWTJ_DC_SW_ppt::GetMaxMinDif(vector<double> &vec)
{
    double dReturn = 0.0f;
    if (vec.empty())
        return dReturn;

    auto min_it = std::min_element(vec.begin(), vec.end());
    auto max_it = std::max_element(vec.begin(), vec.end());
    return qAbs(*max_it - *min_it);
}

bool CWTJ_DC_SW_ppt::GenerateReport(CWBB &cwbb, SWFX_RESULT& swfxresult, bool bHideGSGjz, QString &strPyPath, QString &strPPTPath, QString &strError,
                                    ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    s_swfxresult = swfxresult;

    strPPTPath = LegacyPptRuntime::ApplicationDirectory() + "/report/税务报告_";
    QDateTime curDateTime = QDateTime::currentDateTime();
    QString strDesPPTName, strTemp;
    strDesPPTName.sprintf("%02d%02d%02d%02d%02d%d.pptx", curDateTime.date().month(), curDateTime.date().day(),
                          curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second(), curDateTime.time().msec());
    strPPTPath += strDesPPTName;

    QString strSrcPPTName;
    switch (etheme)
    {
    case etheme_ppt_commercial:
        strSrcPPTName += "sw_commercial.pptx";
        break;
    case etheme_ppt_dark:
        strSrcPPTName += "sw_dark.pptx";
        break;
    case etheme_ppt_red:
        strSrcPPTName += "sw_red.pptx";
        break;
    case etheme_ppt_green:
        strSrcPPTName += "sw_green.pptx";
        break;
    case etheme_ppt_white:
        strSrcPPTName += "sw_white.pptx";
        break;
    case etheme_ppt_color:
        strSrcPPTName += "sw_color.pptx";
        break;
    default:
        strSrcPPTName += "sw_commercial.pptx";
        break;
    }

    QString strLine;
    vector<QString> vecLastContent;
    const QString riskFunctions=CWTJ_Base_ppt::RiskContinuationFunctions();
    if(riskFunctions.isEmpty()){strError=QStringLiteral("税务风险续页资源缺失");return false;}
    vecLastContent.push_back(riskFunctions);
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
    vecLastContent.push_back("    output_ppt = os.path.join(\"" + strTemp + "\", \"税务报告_" + strDesPPTName + "\")");
    vecLastContent.push_back("    prs = Presentation(input_ppt)");
    vecLastContent.push_back("");

    vector<QString> vecAllLine;
    vector<int> vecDeletePage;

    if (!GenTitle(cwbb, bHideGSGjz, vecAllLine, strError))
        return false;

#if 1
    bool bHaveZZSSFL = false;
    double dmll      = 0.0f;
    double dzzssfl   = 0.0f;
    double dsdssfl   = 0.0f;
    double dfyl      = 0.0f;
    if (!GenSFLPng(cwbb, bHaveZZSSFL, dmll, dzzssfl, dsdssfl, dfyl, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenSFL(cwbb, bHaveZZSSFL, dmll, dzzssfl, dsdssfl, dfyl, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    int nNotZeroCount = 0;
    QString strMaxWL;
    vector<QString> vecAllWLName;
    vector<double> vecAllWLData;
    if (!GenWLPng(cwbb, nNotZeroCount, strMaxWL, vecAllWLName, vecAllWLData, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenWL(cwbb, nNotZeroCount, strMaxWL, vecAllWLName, vecAllWLData, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    vector<ENUM_CWBB_SRCB_SWFX> vecSRCBFYZB;
    vector<QStringList> vecSRCBFYTable1, vecSRCBFYTable2;
    if (!GenSRCBFYPng(cwbb, vecSRCBFYZB, vecSRCBFYTable1, vecSRCBFYTable2, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenSRCBFY(cwbb, vecSRCBFYZB, vecSRCBFYTable1, vecSRCBFYTable2, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;
#endif

    vector<QStringList> vecSYZTable;
    if (!GenSYZPng(cwbb, vecSYZTable, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenSYZ(cwbb, vecSYZTable, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

#if 1
    vector<QStringList> vecZCTable;
    if (!GenZCPng(cwbb, vecZCTable, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenZC(cwbb, vecZCTable, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenYJSFPng(cwbb, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenYJSF(cwbb, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    vector<QStringList> vecLRCSTable;
    double dqtsy=0.0f, dtzsy=0.0f, djcktqsy=0.0f, dgyjzbdsy=0.0f, dxyjzss=0.0f, dzcjzss=0.0f, dzcczsy=0.0f;
    if (!GenLRCSPng(cwbb, vecLRCSTable, dqtsy, dtzsy, djcktqsy, dgyjzbdsy, dxyjzss, dzcjzss, dzcczsy, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenLRCS(cwbb, vecLRCSTable, dqtsy, dtzsy, djcktqsy, dgyjzbdsy, dxyjzss, dzcjzss, dzcczsy, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    //SWFX_RESULT swfxresult;
    if (!GenEnding_FSPng(cwbb, s_swfxresult, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenEnding_RadarPng(cwbb, s_swfxresult, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenEnding1(cwbb, s_swfxresult, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenEnding2(cwbb, s_swfxresult, vecAllLine, vecDeletePage, strError, ehy, etheme, eqylx, eqysx, edq))
        return false;

    if (!GenLRB(cwbb, "104", vecAllLine, strError, etheme))
        return false;

    if (!GenZCFZB(cwbb, "105", vecAllLine, strError, etheme))
        return false;
#endif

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

    vecLastContent.push_back("    save_tax_presentation(prs, output_ppt)");
    vecLastContent.push_back("if __name__ == \"__main__\":");
    vecLastContent.push_back("    generate_webpage()");

    LegacyPptRuntime::GetFilePath("dc_sw_ppt", strPyPath);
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

bool CWTJ_DC_SW_ppt::GenTitle(CWBB &cwbb, bool bHideGSGjz, vector<QString> &vecAllLine, QString &strError)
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
    strBGQ += "税务风险分析报告";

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

bool CWTJ_DC_SW_ppt::GenSFLPng(CWBB &cwbb, bool& bHaveZZSSFL, double& dmll, double& dzzssfl, double& dsdssfl, double& dfyl,
                               QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if ((cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq==0.0f) || (!cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_bq==0.0f))
        return true;

    if (cwbb.lrb.bHaveCSWHJSS && eqylx==eqylx_ybnsr)
        bHaveZZSSFL = true;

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

    vector<double> vecShowData;
    vecShowData.push_back(dmll);
    if (bHaveZZSSFL)
        vecShowData.push_back(dzzssfl);
    vecShowData.push_back(dsdssfl);
    vecShowData.push_back(dfyl);

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLine;
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    SWTJ_ZB swtjzb;
    double dmin = 0.0f;
    double dave = 0.0f;
    double dmax = 0.0f;

    QString strLabels = "\"毛利率\", ";
    if (bHaveZZSSFL)
        strLabels += "\"增值税税负率\", ";
    strLabels += "\"所得税税负率\", ";
    strLabels += "\"费用率\"";
    QString strData1 = CWTJ_Base::GetStrDouble(dmll*100.0f) + ", ";
    QString strData2 = CWTJ_Base::GetStrDouble(swtjzb.GetMLL_HLZ(dmin, dmax, dave, 1, ehy)) + ", ";
    if (bHaveZZSSFL)
    {
        strData1 += CWTJ_Base::GetStrDouble(dzzssfl*100.0f) + ", ";
        strData2 += CWTJ_Base::GetStrDouble(swtjzb.GetZZSSFL_HLZ(dmin, dmax, dave, 1, ehy)) + ", ";
    }
    strData1 += CWTJ_Base::GetStrDouble(dsdssfl*100.0f) + ", ";
    strData2 += CWTJ_Base::GetStrDouble(swtjzb.GetSDSSFL_HLZ(dmin, dmax, dave, 1, ehy)) + ", ";
    strData1 += CWTJ_Base::GetStrDouble(dfyl*100.0f);
    strData2 += CWTJ_Base::GetStrDouble(swtjzb.GetFYL_HLZ(dmin, dmax, dave, 1, ehy));

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    vector<QString> vecAllChart;
    vecAllChart.push_back("    labels = [" + strLabels + "]");
    vecAllChart.push_back("    data1 = [" + strData1 + "]");
    vecAllChart.push_back("    data2 = [" + strData2 + "]");
    vecAllChart.push_back("    x = np.arange(len(labels))\n"
                          "    width = 0.35\n"
                          "    fig, ax = plt.subplots(figsize=(12, 4.2))"); // 图片的尺寸大小
    if (bHaveZZSSFL)
        vecAllChart.push_back("    colors1 = [" + CWTJ_Base::hexToMatlibRgba(strColor1) + ", " + CWTJ_Base::hexToMatlibRgba(strColor2) + ", "
                              + CWTJ_Base::hexToMatlibRgba(strColor3) + ", " + CWTJ_Base::hexToMatlibRgba(strColor4) + "]\n"
                              "    colors2 = [" + CWTJ_Base::hexToMatlibRgba(strColor1, 0.4) + ", " + CWTJ_Base::hexToMatlibRgba(strColor2, 0.4) + ", "
                              + CWTJ_Base::hexToMatlibRgba(strColor3, 0.4) + ", " + CWTJ_Base::hexToMatlibRgba(strColor4, 0.4) + "]");
    else
        vecAllChart.push_back("    colors1 = [" + CWTJ_Base::hexToMatlibRgba(strColor1) + ", " + CWTJ_Base::hexToMatlibRgba(strColor2) + ", "
                              + CWTJ_Base::hexToMatlibRgba(strColor3) + "]\n"
                              "    colors2 = [" + CWTJ_Base::hexToMatlibRgba(strColor1, 0.4) + ", " + CWTJ_Base::hexToMatlibRgba(strColor2, 0.4)
                              + ", " + CWTJ_Base::hexToMatlibRgba(strColor3, 0.4) + "]");
    vecAllChart.push_back("    bars1 = ax.bar(x - width/2, data1, width, color=colors1, edgecolor='none')\n"
                          "    bars2 = ax.bar(x + width/2, data2, width, color=colors2, edgecolor='none')\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n" // 网格线
                          "    for bar in bars1:\n"
                          "        height = bar.get_height()");
    vecAllChart.push_back("        ax.text(bar.get_x() + bar.get_width()/2., height + 0.0, f'{height}%', ha='center', va='bottom', fontsize=11, color=\"" + strTextColor + "\")");
    vecAllChart.push_back("    for bar in bars2:\n"
                          "        height = bar.get_height()");
    vecAllChart.push_back("        ax.text(bar.get_x() + bar.get_width()/2., height + 0.0, f'平均值\\n{height}%', ha='center', va='bottom', fontsize=11, color=\"" + strTextColor + "\")");
    vecAllChart.push_back("    ax.set_title(\"财务指标对比\", fontsize=14, pad=20" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax.set_ylabel(\"百分比（%）\", fontsize=12)\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(labels, fontsize=11)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('百分比（%）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "sfl.png");
}

bool CWTJ_DC_SW_ppt::GenSFL(CWBB &cwbb, bool bHaveZZSSFL, double dmll, double dzzssfl, double dsdssfl, double dfyl,
                            vector<QString> &vecAllLine, vector<int>& vecDeletePage, QString &strError, ENUM_CWTJ_HY ehy,
                            ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if ((cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq==0.0f) || (!cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_bq==0.0f))
    {
        vecDeletePage.push_back(1);
        vecDeletePage.push_back(2);
        vecDeletePage.push_back(3);
        vecDeletePage.push_back(4);
        vecDeletePage.push_back(5);
        vecDeletePage.push_back(6);
        vecDeletePage.push_back(7);
        vecDeletePage.push_back(8);
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(12);
        vecDeletePage.push_back(13);
        return true;
    }

    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    sfl_png_path = os.path.join(\"" + strDir + "\", \"sfl.png\")");

    QString strSlideName;
    static int s_intType = CWTJ_Base::GetRandomInt(1);
    ++s_intType;
    if (s_intType >= 2)
        s_intType = 0;

    if (bHaveZZSSFL)
    {
        vecAllLine.push_back("    slide2 = prs.slides[2]");
        vecDeletePage.push_back(1);
        strSlideName = "slide2";
    }
    else
    {
        vecAllLine.push_back("    slide1 = prs.slides[1]");
        vecDeletePage.push_back(2);
        strSlideName = "slide1";
    }
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "sfl_png_path", 80.0f, 315.0f, 409.0f));

    SWTJ_ZB swtjzb;
    QString strFY, strMS1, strMS2, strZB;
    strFY  = "行业参考范围: " + swtjzb.GetMLL_HLFW(ehy);
    strMS1 = "计算方法：(营业收入-营业成本)÷营业收入";
    QString strBQ;
    if (cwbb.lrb.bSQIsBNLJ)
        strBQ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
    else
        strBQ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName);
    strMS2 = "注意是“" + strBQ + "值”";
    strZB  = GetCutZeroDouble(dmll*100.0f) + "%";
    if (bHaveZZSSFL)
        vecAllLine.push_back("    replace_map_sflzb_mll = {\"1-1\": \"" + strFY + "\", \"1-2\": \"" + strMS1 + "，" + strMS2 + "\", \"1-4\": \"" + strZB + "\"}");
    else
        vecAllLine.push_back("    replace_map_sflzb_mll = {\"1-1\": \"" + strFY + "\", \"1-2\": \"" + strMS1 + "\", \"1-3\": \"" + strMS2 + "\", \"1-4\": \"" + strZB + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflzb_mll"));

    if (bHaveZZSSFL)
    {
        strFY  = "行业参考范围: " + swtjzb.GetZZSSFL_HLFW(ehy);
        strMS1 = "计算方法：应交增值税÷营业收入";
        switch (edq)
        {
        case edq_sq:
            if (eqysx == eqysx_xwqy)
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷7%÷0.5";
            else
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷7%";
            break;
        case edq_xcz:
            if (eqysx == eqysx_xwqy)
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷5%÷0.5";
            else
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷5%";
            break;
        case edq_qt:
            if (eqysx == eqysx_xwqy)
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷1%÷0.5";
            else
                strMS2 = "应交增值税=" + strBQ + "城市维护建设税÷1%";
            break;
        }
        strZB = GetCutZeroDouble(dzzssfl*100.0f) + "%";
        vecAllLine.push_back("    replace_map_sflzb_zzssfl = {\"2-1\": \"" + strFY + "\", \"2-2\": \"" + strMS1 + "，" + strMS2 + "\", \"2-4\": \"" + strZB + "\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflzb_zzssfl"));
    }

    strFY  = "行业参考范围: " + swtjzb.GetSDSSFL_HLFW(ehy);
    strMS1 = "计算方法：所得税费用÷营业收入";
    strMS2 = "注意是“" + strBQ + "值”";
    strZB  = GetCutZeroDouble(dsdssfl*100.0f) + "%";
    if (bHaveZZSSFL)
        vecAllLine.push_back("    replace_map_sflzb_sdssfl = {\"3-1\": \"" + strFY + "\", \"3-2\": \"" + strMS1 + "，" + strMS2 + "\", \"3-4\": \"" + strZB + "\"}");
    else
        vecAllLine.push_back("    replace_map_sflzb_sdssfl = {\"3-1\": \"" + strFY + "\", \"3-2\": \"" + strMS1 + "\", \"3-3\": \"" + strMS2 + "\", \"3-4\": \"" + strZB + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflzb_sdssfl"));

    strFY  = "行业参考范围: " + swtjzb.GetFYL_HLFW(ehy);
    strMS1 = "计算方法：期间费用÷营业收入";
    strMS2 = "期间费用为“销管财”3类费用之和";
    strZB  = GetCutZeroDouble(dfyl*100.0f) + "%";
    if (bHaveZZSSFL)
        vecAllLine.push_back("    replace_map_sflzb_fyl = {\"4-1\": \"" + strFY + "\", \"4-2\": \"" + strMS1 + "，" + strMS2 + "\", \"4-4\": \"" + strZB + "\"}");
    else
        vecAllLine.push_back("    replace_map_sflzb_fyl = {\"4-1\": \"" + strFY + "\", \"4-2\": \"" + strMS1 + "\", \"4-3\": \"" + strMS2 + "\", \"4-4\": \"" + strZB + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflzb_fyl"));
    vecAllLine.push_back("");

    if (bHaveZZSSFL)
    {
        vecAllLine.push_back("    slide4 = prs.slides[4]");
        vecDeletePage.push_back(3);
        strSlideName = "slide4";
    }
    else
    {
        vecAllLine.push_back("    slide3 = prs.slides[3]");
        vecDeletePage.push_back(4);
        strSlideName = "slide3";
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strZB  = CWTJ_Base::GetBFB(dmll, 1.0f);
    strMS1 = swtjzb.GetMLL_FX(cwbb, dmll, efxdj, ehy) + "。";
    vecAllLine.push_back("    replace_map_sflms_mll = {\"1-1\": \"" + strZB + "\", \"1-2\": \"" + strMS1 + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflms_mll"));

    if (bHaveZZSSFL)
    {
        strZB  = CWTJ_Base::GetBFB(dzzssfl, 1.0f);
        strMS1 = swtjzb.GetZZSSFL_FX(cwbb, dzzssfl, efxdj, ehy) + "。";
        vecAllLine.push_back("    replace_map_sflms_zzssfl = {\"2-1\": \"" + strZB + "\", \"2-2\": \"" + strMS1 + "\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflms_zzssfl"));
    }

    strZB  = CWTJ_Base::GetBFB(dsdssfl, 1.0f);
    strMS1 = swtjzb.GetSDSSFL_FX(cwbb, dsdssfl, efxdj, ehy) + "。";
    vecAllLine.push_back("    replace_map_sflms_sdssfl = {\"3-1\": \"" + strZB + "\", \"3-2\": \"" + strMS1 + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflms_sdssfl"));

    strZB  = CWTJ_Base::GetBFB(dfyl, 1.0f);
    strMS1 = swtjzb.GetFYL_FX(cwbb, dfyl, efxdj, ehy) + "。";
    vecAllLine.push_back("    replace_map_sflms_fyl = {\"4-1\": \"" + strZB + "\", \"4-2\": \"" + strMS1 + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_sflms_fyl"));

    QString strTemp = swtjzb.GetSFL_ZHFX(cwbb, dmll, dzzssfl, dsdssfl, dfyl, bHaveZZSSFL, efxdj, ehy, eqylx, eqysx);
    QStringList lstFX;
    CWTJ_Base_ppt::FXCL("replace_map_sfl_zhfx", strTemp, efxdj, 5, vecAllLine, vecDeletePage);

    return true;
}

bool CWTJ_DC_SW_ppt::GenWLPng(CWBB &cwbb, int& nNotZeroCount, QString& strMaxName, vector<QString>& vecAllName, vector<double>& vecAllData,
                              QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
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
    //dhtfz_qm = -120000.0f; // 测试数据
    //dyspj_qm = 150000.0f;
    //dyfpj_qm = 180000.0f;

    nNotZeroCount = 0;
    vector<int> vecUseIndex;
    vector<double> vecShowData;
    double dMax = 0.0f;
    bool bYuan  = (cwbb.zcfzb.strDW=="元");
    if (dyszk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应收账款");
        vecAllData.push_back(dyszk_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dyszk_qm) > dMax)
        {
            dMax = qAbs(dyszk_qm);
            strMaxName = "应收账款";
        }
        vecShowData.push_back(dyszk_qm);
    }
    if (dyspj_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应收票据");
        vecAllData.push_back(dyspj_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dyspj_qm) > dMax)
        {
            dMax = qAbs(dyspj_qm);
            strMaxName = "应收票据";
        }
        vecShowData.push_back(dyspj_qm);
    }
    if (dyufzk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("预付账款");
        vecAllData.push_back(dyufzk_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dyufzk_qm) > dMax)
        {
            dMax = qAbs(dyufzk_qm);
            strMaxName = "预付账款";
        }
        vecShowData.push_back(dyufzk_qm);
    }
    if (dqtysk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("其他应收款");
        vecAllData.push_back(dqtysk_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dqtysk_qm) > dMax)
        {
            dMax = qAbs(dqtysk_qm);
            strMaxName = "其他应收款";
        }
        vecShowData.push_back(dqtysk_qm);
    }
    if (dyfzk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应付账款");
        vecAllData.push_back(dyfzk_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dyfzk_qm) > dMax)
        {
            dMax = qAbs(dyfzk_qm);
            strMaxName = "应付账款";
        }
        vecShowData.push_back(dyfzk_qm);
    }
    if (dyfpj_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("应付票据");
        vecAllData.push_back(dyfpj_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dyfpj_qm) > dMax)
        {
            dMax = qAbs(dyfpj_qm);
            strMaxName = "应付票据";
        }
        vecShowData.push_back(dyfpj_qm);
    }
    if (dyuszk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("预收账款");
        vecAllData.push_back(dyuszk_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dyuszk_qm) > dMax)
        {
            dMax = qAbs(dyuszk_qm);
            strMaxName = "预收账款";
        }
        vecShowData.push_back(dyuszk_qm);
    }
    if (dqtyfk_qm != 0.0f)
    {
        ++nNotZeroCount;
        vecAllName.push_back("其他应付款");
        vecAllData.push_back(dqtyfk_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dqtyfk_qm) > dMax)
        {
            dMax = qAbs(dqtyfk_qm);
            strMaxName = "其他应付款";
        }
        vecShowData.push_back(dqtyfk_qm);
    }
    if (dhtfz_qm != 0.0f)
    {
        ++nNotZeroCount; // 最多是9个
        vecAllName.push_back("合同负债");
        vecAllData.push_back(dhtfz_qm);
        vecUseIndex.push_back(nNotZeroCount);

        if (qAbs(dhtfz_qm) > dMax)
        {
            dMax = qAbs(dhtfz_qm);
            strMaxName = "合同负债";
        }
        vecShowData.push_back(dhtfz_qm);
    }

    if (nNotZeroCount == 0)
        return true;

    if (!(nNotZeroCount>=5 && nNotZeroCount%2==1))
        strMaxName.clear();

    static int s_intTX_wl = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_wl;
    if (s_intTX_wl >= 2)
        s_intTX_wl = 0;

    QString strWidth, strHeight;
    bool bReversal_axis = true;
    if (nNotZeroCount==1 || nNotZeroCount==2)
    {
        strWidth  = "10"; //"900";
        strHeight = "5"; //"410";
        bReversal_axis = false;
    }
    else if (nNotZeroCount==3 || nNotZeroCount==5 || nNotZeroCount==6) // 已经验证过了
    {
        strWidth  = "12"; //"1200";
        strHeight = "5"; //"410";
        bReversal_axis = false;
    }
    else if (nNotZeroCount==4 || nNotZeroCount==7 || nNotZeroCount==8)
    {
        strWidth  = "12"; //"1500";
        strHeight = "4.1"; //"410";
        bReversal_axis = false;
    }
    else if (nNotZeroCount > 8)
    {
        strWidth  = "5"; //"615";
        strHeight = "5.2"; //"640";
        s_intTX_wl = 0; // 只用柱状图表示
        bReversal_axis = true;
    }

    vector<QString> vecAllChart;
    QStringList lstColor;
    QString strTemp;
    if (etheme == etheme_ppt_dark)
        lstColor = QStringList({"#4BBBFB", "#00B050", "#95B20B", "#EF4444", "#C05697", "#E22DED", "#078F5A", "#F59E0B", "#0BC325", "#8962EA"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2"});
    SWTJ_ZB swtjzb;
    QString strLine;
    vector<QString> vecShowAllName = vecAllName;
    vector<double> vecShowAllData  = vecAllData;
    if (bReversal_axis)
    {
        std::reverse(vecShowAllName.begin(), vecShowAllName.end());
        std::reverse(vecShowAllData.begin(), vecShowAllData.end());
        std::reverse(vecUseIndex.begin(), vecUseIndex.end());
    }
    strLine = "    wlfx_categories = [";
    for (QString str : vecShowAllName)
    {
        strLine += "\"" + str + "\", ";
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllChart.push_back(strLine);

    strLine = "    wlfx_data = [";
    for (int i=0; i<vecShowAllData.size(); ++i)
    {
        strLine += CWTJ_Base::GetStrDouble(bYuan?vecShowAllData.at(i)/10000.0f:vecShowAllData.at(i)) + ", ";
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllChart.push_back(strLine);

    strLine = "    colors = [";
    for (int i=0; i<vecUseIndex.size(); ++i)
    {
        strLine += "'" + lstColor.at(vecUseIndex.at(i)-1) + "', ";
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllChart.push_back(strLine);

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    double dDif = GetMaxMinDif(vecShowData);
    QString strDif;
    strDif.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/50.0f);
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    switch (s_intTX_wl)
    {
    case 0: // 柱状图
        vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(" + strWidth + ", " + strHeight + "))");
        if (bReversal_axis)
            vecAllChart.push_back("    y = np.arange(len(wlfx_categories))\n"
                                  "    bars = ax.barh(y, wlfx_data, color=colors, height=0.3)\n"
                                  "    for bar in bars:\n"
                                  "        width = bar.get_width()\n"
                                  "        if width >= 0:");
        else
            vecAllChart.push_back("    x = np.arange(len(wlfx_categories))\n"
                                  "    bars = ax.bar(x, wlfx_data, color=colors, width=0.3)\n"
                                  "    for bar in bars:\n"
                                  "        height = bar.get_height()\n"
                                  "        if height >= 0:");
        if (bReversal_axis)
        {
            vecAllChart.push_back("            y_position = 0.0");
            vecAllChart.push_back("        else:");
        }
        else
        {
            vecAllChart.push_back("            y_position = height+0.0");
            vecAllChart.push_back("        else:");
        }
        vecAllChart.push_back("            y_position = 0.0");
        if (bReversal_axis)
        {
            vecAllChart.push_back("        ax.text(width+y_position, bar.get_y() + bar.get_height()/2., f'{width:,.2f}万元', ha='left', va='center', fontsize=10, color=\""
                                  + strTextColor + "\")\n"
                                  "    ax.grid(axis='x', linestyle='--', alpha=0.7, zorder=0)\n"
                                  "    ax.set_title(\"相关往来科目汇总\", fontsize=11, pad=20" + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                                  "    ax.set_xlabel(\"金额（万元）\", fontsize=10)\n"
                                  "    ax.set_yticks(y)\n"
                                  "    ax.set_yticklabels(wlfx_categories)\n"
                                  "    ax.spines['top'].set_visible(False)\n"
                                  "    ax.spines['right'].set_visible(False)\n"
                                  "    plt.tight_layout()");
            if (etheme == etheme_ppt_dark)
                vecAllChart.push_back("    ax.set_xlabel('金额（万元）', color='white')\n"
                                      "    ax.tick_params(axis='x', colors='white')\n"
                                      "    ax.tick_params(axis='y', colors='white')\n"
                                      "    ax.spines['left'].set_color('white')\n"
                                      "    ax.spines['bottom'].set_color('white')");
            vecAllChart.push_back("    plt.tight_layout()");
        }
        else
        {
            vecAllChart.push_back("        ax.text(bar.get_x() + bar.get_width()/2., y_position, f'{height:,.2f}万元', ha='center', va='bottom', fontsize=12, color=\""
                                  + strTextColor + "\")\n"
                                  "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                                  "    ax.set_title(\"相关往来科目汇总\", fontsize=16, pad=20" + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                                  "    ax.set_ylabel(\"金额（万元）\", fontsize=12)\n"
                                  "    ax.set_xticks(x)\n"
                                  "    ax.set_xticklabels(wlfx_categories)\n"
                                  "    ax.spines['top'].set_visible(False)\n"
                                  "    ax.spines['right'].set_visible(False)");
            if (etheme == etheme_ppt_dark)
                vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                    "    ax.tick_params(axis='x', colors='white')\n"
                                    "    ax.tick_params(axis='y', colors='white')\n"
                                    "    ax.spines['left'].set_color('white')\n"
                                    "    ax.spines['bottom'].set_color('white')");
            vecAllChart.push_back("    plt.tight_layout()");
        }
        break;
    case 1: // 折线图，只有一条折线，所以无需太考虑重叠的问题
        vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(" + strWidth + ", " + strHeight + "))\n"
                              "    fig.patch.set_alpha(0)\n"
                              "    ax.patch.set_alpha(0)\n"
                              "    ax.plot(wlfx_categories, wlfx_data, color=\"" + strColor1 + "\", linewidth=3.5, linestyle='-', marker='o')\n"
                              "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                              "    for x, y in zip(wlfx_categories, wlfx_data):");
        vecAllChart.push_back("        ax.text(x, y + " + strDif + ", f'{y}万元', ha='center', fontsize=12, color=\"" + strTextColor + "\")");
        vecAllChart.push_back("    ax.set_title(\"相关往来科目汇总\", fontsize=15, pad=20" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                              "    ax.set_ylabel(\"金额（万元）\", fontsize=12, labelpad=10)\n"
                              "    ax.spines['top'].set_visible(False)\n"
                              "    ax.spines['right'].set_visible(False)");
        if (etheme == etheme_ppt_dark)
            vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                  "    ax.tick_params(axis='x', colors='white')\n"
                                  "    ax.tick_params(axis='y', colors='white')\n"
                                  "    ax.spines['left'].set_color('white')\n"
                                  "    ax.spines['bottom'].set_color('white')");
        vecAllChart.push_back("    plt.tight_layout()");
        break;
    }

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "wl.png");
}

bool CWTJ_DC_SW_ppt::GenWL(CWBB &cwbb, int &nNotZeroCount, QString &strMaxName, vector<QString>& vecAllName, vector<double>& vecAllData,
                           vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if (nNotZeroCount == 0)
    {
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecDeletePage.push_back(21);
        vecDeletePage.push_back(22);
        vecDeletePage.push_back(23);
        vecDeletePage.push_back(24);
        vecDeletePage.push_back(25);
        vecDeletePage.push_back(26);
        vecDeletePage.push_back(27);
        vecDeletePage.push_back(28);
        vecDeletePage.push_back(29);
        vecDeletePage.push_back(30);
        vecDeletePage.push_back(31);
        return true;
    }

    QString strSlideName;
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    wl_png_path = os.path.join(\"" + strDir + "\", \"wl.png\")");
    if (nNotZeroCount == 1)
    {
        strSlideName = "slide14";
        vecAllLine.push_back("    slide14 = prs.slides[14]");
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 265.0f, (etheme==etheme_ppt_red)?305.0f:320.f, 410.0f));
    }
    else if (nNotZeroCount == 2)
    {
        strSlideName = "slide15";
        vecAllLine.push_back("    slide15 = prs.slides[15]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 265.0f, (etheme==etheme_ppt_red)?305.0f:320.f, 410.0f));
    }
    else if (nNotZeroCount == 3)
    {
        strSlideName = "slide16";
        vecAllLine.push_back("    slide16 = prs.slides[16]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 167.0f, (etheme==etheme_ppt_red)?305.0f:320.f, 410.0f));
    }
    else if (nNotZeroCount == 4)
    {
        strSlideName = "slide17";
        vecAllLine.push_back("    slide17 = prs.slides[17]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 65.0f, (etheme==etheme_ppt_red)?300.0f:315.f, 410.0f));
    }
    else if (nNotZeroCount <= 6)
    {
        strSlideName = "slide18";
        vecAllLine.push_back("    slide18 = prs.slides[18]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(19);
        vecDeletePage.push_back(20);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 172.0f, (etheme==etheme_ppt_red)?320.0f:330.f, 410.0f));
    }
    else if (nNotZeroCount <= 8)
    {
        strSlideName = "slide19";
        vecAllLine.push_back("    slide19 = prs.slides[19]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(20);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 65.0f, 315.0f, 410.0f));
    }
    else
    {
        strSlideName = "slide20";
        vecAllLine.push_back("    slide20 = prs.slides[20]");
        vecDeletePage.push_back(14);
        vecDeletePage.push_back(15);
        vecDeletePage.push_back(16);
        vecDeletePage.push_back(17);
        vecDeletePage.push_back(18);
        vecDeletePage.push_back(19);
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "wl_png_path", 698.0f, (etheme==etheme_ppt_red)?88.0f:95.f, 630.0f));
    }

    int nIndex = 0;
    QString strTemp, strLine;
    SWTJ_ZB swtjzb;
    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strIndex;
    strLine = "    replace_map_wl_zb = {";
    for (int i=0; i<vecAllName.size(); ++i)
    {
        ++nIndex;
        strIndex.sprintf("%d", nIndex);
        strTemp = "\"" + strIndex + "-1\": \"" + vecAllName.at(i) + "\", \"" + strIndex + "-2\": \"" + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) +
                        "万元\", \"" + strIndex + "-3\": \"" + swtjzb.GetWLZK_SubTitle(vecAllName.at(i)) + "\"";
        if (nIndex > 1)
            strLine += ", " + strTemp;
        else
            strLine += strTemp;
    }
    if (!strMaxName.isEmpty())
    {
        ++nIndex;
        strIndex.sprintf("%d", nIndex);
        double dLargest = 0.0;
        int nLargestCount = 0;
        for (double dValue : vecAllData)
        {
            const double dMagnitude = qAbs(dValue);
            if (dMagnitude > dLargest) { dLargest = dMagnitude; nLargestCount = 1; }
            else if (dMagnitude == dLargest) ++nLargestCount;
        }
        const QString strRank = nLargestCount > 1 ? "并列最大" : "占比突出";
        const QString strDetail = nLargestCount > 1 ? "绝对金额与其他最大科目相同" : "绝对金额超过其他往来款项";
        strTemp = "\"" + strIndex + "-1\": \"关键指标\", \"" + strIndex + "-2\": \"" + strMaxName + strRank + "\", \"" + strIndex + "-3\": \"" + strDetail + "\"";
        if (nIndex > 1)
            strLine += ", " + strTemp;
        else
            strLine += strTemp;
    }
    strLine += "}";
    vecAllLine.push_back(strLine);
    if (nNotZeroCount >= 7 && strMaxName.size() > 4)
    {
        // The 7/9-account templates have 211.4 pt available for this title.
        // Nine Chinese glyphs at the original 24 pt wrap into the description.
        vecAllLine.push_back("    for shape in " + strSlideName + ".shapes:\n"
                             "        if shape.has_text_frame:\n"
                             "            for para in shape.text_frame.paragraphs:\n"
                             "                for run in para.runs:\n"
                             "                    if run.text.strip() == \"" + QString::number(nIndex) + "-2\":\n"
                             "                        run.font.size = Pt(22)");
    }
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_wl_zb"));

    int nTable1Count = 5;
    if (vecAllName.size() <= 5)
        nTable1Count = vecAllName.size();
    else if (vecAllName.size() <= 8)
        nTable1Count = 4;
    else
        nTable1Count = 5;

    strLine = "    wl_table1_data = [";
    for (int i=0; i<nTable1Count; ++i)
    {
        strTemp = "[\"" + vecAllName.at(i) + "\", \"" + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "\", \"";
        QStringList lstFX, lstYD;
        swtjzb.GetWL_FX(cwbb, vecAllName.at(i), vecAllData.at(i), lstFX, lstYD, ehy, eqylx);
        for (int j=0; j<lstFX.count(); ++j)
        {
            strIndex.sprintf("%d）", j+1);
            strTemp += strIndex + lstFX.at(j) + "\\n";
        }
        if (strTemp.right(2) == "\\n")
            strTemp = strTemp.left(strTemp.length()-2);

        strTemp += "\", \"";
        for (int j=0; j<lstYD.count(); ++j)
        {
            strIndex.sprintf("%d）", j+1);
            strTemp += strIndex + lstYD.at(j) + "\\n";
        }
        if (strTemp.right(2) == "\\n")
            strTemp = strTemp.left(strTemp.length()-2);

        strTemp += "\"], ";
        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, 21, wl_table1_data)");

    if (vecAllName.size() > nTable1Count)
    {
        strLine = "    wl_table2_data = [";
        for (int i=nTable1Count; i<vecAllName.size(); ++i)
        {
            strTemp = "[\"" + vecAllName.at(i) + "\", \"" + CWTJ_Base::GetLocaleDouble(bYuan?vecAllData.at(i)/10000.0f:vecAllData.at(i)) + "\", \"";
            QStringList lstFX, lstYD;
            swtjzb.GetWL_FX(cwbb, vecAllName.at(i), vecAllData.at(i), lstFX, lstYD, ehy, eqylx);
            for (int j=0; j<lstFX.count(); ++j)
            {
                strIndex.sprintf("%d）", j+1);
                strTemp += strIndex + lstFX.at(j) + "\\n";
            }
            if (strTemp.right(2) == "\\n")
                strTemp = strTemp.left(strTemp.length()-2);

            strTemp += "\", \"";
            for (int j=0; j<lstYD.count(); ++j)
            {
                strIndex.sprintf("%d）", j+1);
                strTemp += strIndex + lstYD.at(j) + "\\n";
            }
            if (strTemp.right(2) == "\\n")
                strTemp = strTemp.left(strTemp.length()-2);

            strTemp += "\"], ";
            strLine += strTemp;
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, 22, wl_table2_data)");
    }
    else
        vecDeletePage.push_back(22);

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetWL_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    CWTJ_Base_ppt::FXCL("replace_map_wl_zhfx", strTemp, efxdj, 23, vecAllLine, vecDeletePage);

    return true;
}

bool CWTJ_DC_SW_ppt::GenSRCBFYPng(CWBB &cwbb, vector<ENUM_CWBB_SRCB_SWFX>& vecZB, vector<QStringList>& vecTTable1, vector<QStringList>& vecTTable2,
                                  QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    SWTJ_ZB swtjzb;
    if (!swtjzb.GetSRCB_FXZB(cwbb, vecZB, ehy) || vecZB.size()!=2)
        return true;

    bool bYuan = (cwbb.lrb.strDW=="元");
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

    QString strValue;
    QStringList lstTable;
    lstTable.append("项目");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "金额（万元）");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "金额（万元）");
        lstTable.append("变动率");
    }
    vecTTable1.push_back(lstTable);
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
    vecTTable1.push_back(lstTable);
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
    vecTTable1.push_back(lstTable);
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
    vecTTable1.push_back(lstTable);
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
        vecTTable1.push_back(lstTable);
    lstTable.clear();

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
    // Both expense templates contain this column even when revenue is zero.
    lstTable.append("占收入比");
    vecTTable2.push_back(lstTable);
    int nTemp = lstTable.count();
    lstTable.clear();

    double dMin   = 100000000.0f;
    bool bMinIsSQ = false;
    int nMaxInBQ  = 0;
    int nMaxInSQ  = 0;
    vector<double> vecShowData;
    if (dxsfy != 0.0f)
    {
        GetWL_Data("销售费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dxsfy, cwbb.lrb.dxsfy_sq, cwbb.lrb.dxsfy_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (dglfy != 0.0f)
    {
        GetWL_Data("管理费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dglfy, cwbb.lrb.dglfy_sq, cwbb.lrb.dglfy_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (dcwfy != 0.0f)
    {
        GetWL_Data("财务费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dcwfy, cwbb.lrb.dcwfy_sq, cwbb.lrb.dcwfy_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (dyffy != 0.0f)
    {
        GetWL_Data("研发费用", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dyffy, cwbb.lrb.dyffy_sq, cwbb.lrb.dyffy_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if ((vecZB.at(1)==esrcb_swfx_glfycyysr_ywzdfnot0 || vecZB.at(1)==esrcb_swfx_xsandglfycyysr_ywzdfnot0  || vecZB.at(1)==esrcb_swfx_ywzdfgg) && dywzdf!=0.0f)
    {
        GetWL_Data("业务招待费", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dywzdf, cwbb.lrb.dywzdf_sq, cwbb.lrb.dywzdf_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (vecZB.at(1)==esrcb_swfx_sjjfjnot0 && dsjjfj!=0.0f)
    {
        GetWL_Data("税金及附加", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dsjjfj, cwbb.lrb.dsjjfj_sq, cwbb.lrb.dsjjfj_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (vecZB.at(1)==esrcb_swfx_yywzcnot0 && dyywzc!=0.0f)
    {
        GetWL_Data("营业外支出", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dyywzc, cwbb.lrb.dyywzc_sq, cwbb.lrb.dyywzc_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (vecZB.at(1)==esrcb_swfx_lxsrnot0 && dlxsr!=0.0f)
    {
        GetWL_Data("利息收入", bYuan, cwbb.lrb.bSQIsBNLJ, dyysr, dlxsr, cwbb.lrb.dlxsr_sq, cwbb.lrb.dlxsr_bq,
                   bMinIsSQ, dMin, vecShowData, nMaxInBQ, nMaxInSQ, lstLabels, strData, strSQData,
                   lstTable, vecTTable2, strBFB);
    }

    if (vecTTable2.size() == 1)
    {
        QStringList emptyRow;
        emptyRow << "无可展示明细";
        while (emptyRow.size() < vecTTable2.at(0).size())
            emptyRow << "--";
        vecTTable2.push_back(emptyRow);
    }

    QString strParaName, strParaValue;
    vector<QString> vecAllChart;
    strParaName  = "    srcbfx_categories = [\"营业收入\", \"营业成本\"";
    strParaValue = "    srcbfx_data_sq = [";
    strParaValue += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq) + ", ";
    strParaValue += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_sq/10000.0f:cwbb.lrb.dyycb_sq) + ", ";
    if (vecZB.at(0) == esrcb_swfx_jlrxj)
    {
        strParaName  += ", \"净利润\", ";
        strParaValue += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.djlr_sq/10000.0f:cwbb.lrb.djlr_sq) + ", ";
    }
    else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
    {
        strParaName  += ", \"营业利润\", ";
        strParaValue += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyylr_sq/10000.0f:cwbb.lrb.dyylr_sq) + ", ";
    }
    else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
    {
        strParaName  += ", \"所得税费用\", ";
        strParaValue += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq) + ", ";
    }
    strParaName  += "]";
    strParaValue += "]";
    vecAllChart.push_back(strParaName);
    vecAllChart.push_back(strParaValue);

    QString strParaValue2;
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        strParaValue2 = "    srcbfx_data_bq = [";
        strParaValue2 += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_bq/10000.0f:cwbb.lrb.dyysr_bq) + ", ";
        strParaValue2 += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyycb_bq/10000.0f:cwbb.lrb.dyycb_bq) + ", ";
        if (vecZB.at(0) == esrcb_swfx_jlrxj)
            strParaValue2 += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.djlr_bq/10000.0f:cwbb.lrb.djlr_bq) + ", ";
        else if (vecZB.at(0)==esrcb_swfx_ysxjbutyylrzj || vecZB.at(0)==esrcb_swfx_yszjbutyylrxj)
            strParaValue2 += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyylr_bq/10000.0f:cwbb.lrb.dyylr_bq) + ", ";
        else if (vecZB.at(0) == esrcb_swfx_sdsfyfs)
            strParaValue2 += CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_bq/10000.0f:cwbb.lrb.dsdsfy_bq) + ", ";
        strParaValue2 += "]";
        vecAllChart.push_back(strParaValue2);
    }

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    QString strColor1, strColor2, strColor3, strColor4, strTemp, strLine;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vecAllChart.push_back("    color_sq = \"" + strColor1 + "\"");
    vecAllChart.push_back("    color_bq = \"" + strColor2 + "\"");
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(6, 3.7))\n"
                          "    x = np.arange(len(srcbfx_categories))\n"
                          "    width = 0.25");
    if (!cwbb.lrb.bSQIsBNLJ)
        vecAllChart.push_back("    rects1 = ax.bar(x - width/2, srcbfx_data_sq, width, color=color_sq)\n"
                              "    rects2 = ax.bar(x + width/2, srcbfx_data_bq, width, color=color_bq)");
    else
        vecAllChart.push_back("    rects1 = ax.bar(x, srcbfx_data_sq, width, color=color_sq)");
    vecAllChart.push_back("    ax.set_ylabel('金额（万元）')\n"
                          "    ax.set_title('收入成本相关数据', pad=20, loc='left'" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(srcbfx_categories)\n"
                          "    def autolabel(rects, label_prefix):\n"
                          "        for rect in rects:\n"
                          "            height = rect.get_height()\n"
                          "            ax.annotate(f'{label_prefix}\\n{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(0, 0.0),\n"
                          "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=8, color=\"" + strTextColor + "\")\n"
                          "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "')");
    if (!cwbb.lrb.bSQIsBNLJ)
        vecAllChart.push_back("    autolabel(rects2, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "')");
    vecAllChart.push_back("    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    if (!CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "srcbfy1.png"))
        return false;

    double dDif = GetMaxMinDif(vecShowData);
    QString strLineVSepQC, strLineVSepQM;
    strLineVSepQC.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/30.0f);
    strLineVSepQM.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/15.0f);
    vecAllChart.clear();
    vecAllChart.push_back(strParaName);
    vecAllChart.push_back(strParaValue);
    if (!cwbb.lrb.bSQIsBNLJ)
        vecAllChart.push_back(strParaValue2);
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
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(6, 3.7))\n"
                          "    x = np.arange(len(srcbfx_fy_categories))\n"
                          "    ax.plot(x, srcbfx_fy_data, color=\"" + strColor3 + "\", linewidth=1.5, marker='o', markersize=8)");
    if (!cwbb.lrb.bSQIsBNLJ)
        vecAllChart.push_back("    ax.plot(x, srcbfx_fy_data_sq, color=\"" + strColor4 + "\", linewidth=1.5, marker='o', markersize=8)");
    //if (cwbb.lrb.bSQIsBNLJ || (!cwbb.lrb.bSQIsBNLJ&&(nMaxInBQ>nMaxInSQ||((nMaxInBQ==nMaxInSQ)&&bMinIsSQ))))
        vecAllChart.push_back("    for i, v in enumerate(srcbfx_fy_data):\n"
                              "        ax.text(i-" + (QString)((lstLabels.count()>3)?"0.2":"0.05") + ", v + " + strLineVSepQC + ", f'"
                              + (cwbb.lrb.bSQIsBNLJ?CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName):CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName))
                              + "\\n{v}万', ha='center', fontsize=8, color=\"" + strColor3 + "\")");
    /*else
        vecAllChart.push_back("    for i, v in enumerate(srcbfx_fy_data):\n"
                              "        ax.text(i-0.15, v - " + strLineVSepQM + ", f'"
                              + (cwbb.lrb.bSQIsBNLJ?CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName):CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName))
                              + "\\n{v}万', ha='center', fontsize=8, color=\"" + strColor3 + "\")");*/

    if (!cwbb.lrb.bSQIsBNLJ)
    {
        //if (cwbb.lrb.bSQIsBNLJ || (!cwbb.lrb.bSQIsBNLJ&&(nMaxInBQ>nMaxInSQ||((nMaxInBQ==nMaxInSQ)&&bMinIsSQ))))
            vecAllChart.push_back("    for i, v in enumerate(srcbfx_fy_data_sq):\n"
                                  "        ax.text(i+" + (QString)((lstLabels.count()>3)?"0.2":"0.05") + ", v - " + strLineVSepQM + ", f'"
                                  + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                                  + "\\n{v}万', ha='center', fontsize=8, color=\"" + strColor4 + "\")");
        /*else
            vecAllChart.push_back("    for i, v in enumerate(srcbfx_fy_data_sq):\n"
                                  "        ax.text(i+0.15, v + " + strLineVSepQC + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                                  + "\\n{v}万', ha='center', fontsize=8, color=\"" + strColor4 + "\")");*/
    }

    vecAllChart.push_back("    ax.set_title('相关费用支出汇总', pad=20, fontsize=14" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax.set_ylabel('金额（万元）', fontsize=12)\n"
                          "    ax.set_xticks(x)\n"
                          "    ax.set_xticklabels(srcbfx_fy_categories)\n"
                          "    ax.grid(axis='y', linestyle='--', alpha=1.0, zorder=0)\n"
                          "    ax.spines['top'].set_visible(False)\n"
                          "    ax.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                              "    ax.tick_params(axis='x', colors='white')\n"
                              "    ax.tick_params(axis='y', colors='white')\n"
                              "    ax.spines['left'].set_color('white')\n"
                              "    ax.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    if (lstLabels.isEmpty())
        vecAllChart.push_back("    ax.set_axis_off()\n"
                              "    ax.text(0.5, 0.5, '当前展示条件下无费用明细', transform=ax.transAxes, ha='center', va='center', color='"
                              + strTextColor + "')");
    else
        vecAllChart.push_back("    from matplotlib.transforms import ScaledTranslation\n"
                              "    fig.canvas.draw()\n"
                              "    renderer = fig.canvas.get_renderer()\n"
                              "    plot_bounds = ax.get_window_extent(renderer)\n"
                              "    for index in range(len(srcbfx_fy_categories)):\n"
                              "        labels = ax.texts[index::len(srcbfx_fy_categories)]\n"
                              "        bounds = [label.get_window_extent(renderer) for label in labels]\n"
                              "        left = min(box.x0 for box in bounds)\n"
                              "        right = max(box.x1 for box in bounds)\n"
                              "        together = right - left <= plot_bounds.width - 6\n"
                              "        for label, box in zip(labels, bounds):\n"
                              "            a, b = (left, right) if together else (box.x0, box.x1)\n"
                              "            if b - a > plot_bounds.width - 6:\n"
                              "                raise ValueError('expense label exceeds plot width')\n"
                              "            shift = max(plot_bounds.x0 + 3 - a, min(0, plot_bounds.x1 - 3 - b))\n"
                              "            label.set_transform(label.get_transform() + ScaledTranslation(shift / fig.dpi, 0, fig.dpi_scale_trans))");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "srcbfy2.png");
}

void CWTJ_DC_SW_ppt::GetWL_Data(QString strName, bool bYuan, bool bSQIsBNLJ, double dyysr, double dValue, double dValue_sq, double dValue_bq,
                            bool& bMinIsSQ, double &dMin, vector<double>& vecShowData, int &nMaxInBQ, int &nMaxInSQ, QStringList &lstLabels, QString &strData, QString &strSQData,
                            QStringList &lstTable, vector<QStringList> &vecTContent, QString &strBFB)
{
    lstLabels.append(strName);
    strData += CWTJ_Base::GetStrDouble(bYuan?dValue/10000.0f:dValue) + ", ";
    if (dValue < dMin)
    {
        dMin = dValue;
        bMinIsSQ = false;
    }
    vecShowData.push_back(dValue_sq);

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

        vecShowData.push_back(dValue_bq);
    }
    if (dyysr != 0.0f)
    {
        lstTable.push_back(CWTJ_Base::GetBFB(dValue, dyysr));
        strBFB += CWTJ_Base::GetBFB(dValue, dyysr).remove("%") + ", ";
    }
    else
        lstTable.push_back("收入为0");
    vecTContent.push_back(lstTable);
    lstTable.clear();
}

bool CWTJ_DC_SW_ppt::GenSRCBFY(CWBB &cwbb, vector<ENUM_CWBB_SRCB_SWFX> &vecSRCBFYZB, vector<QStringList> &vecTTable1, vector<QStringList> &vecTTable2,
                               vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                               ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if (vecSRCBFYZB.size() != 2)
    {
        vecDeletePage.push_back(32);
        vecDeletePage.push_back(33);
        vecDeletePage.push_back(34);
        vecDeletePage.push_back(35);
        vecDeletePage.push_back(36);
        vecDeletePage.push_back(37);
        vecDeletePage.push_back(38);
        vecDeletePage.push_back(39);
        vecDeletePage.push_back(40);
        vecDeletePage.push_back(41);
        vecDeletePage.push_back(42);
        vecDeletePage.push_back(43);
        vecDeletePage.push_back(44);
        return true;
    }

    if (vecTTable1.size() < 2)
    {
        strError = "成本费用列支分析数据错误1";
        return false;
    }
    if (vecTTable2.size() < 2)
    {
        strError = "成本费用列支分析数据错误2";
        return false;
    }

    QString strLine, strSlideName, strSlide, strTemp;
    if (vecTTable1.at(0).count() == 4)
    {
        strSlideName = "slide32";
        strSlide     = "32";
        vecAllLine.push_back("    slide32 = prs.slides[32]");
        vecDeletePage.push_back(33);
    }
    else
    {
        strSlideName = "slide33";
        strSlide     = "33";
        vecAllLine.push_back("    slide33 = prs.slides[33]");
        vecDeletePage.push_back(32);
    }
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    srcbfy1_png_path = os.path.join(\"" + strDir + "\", \"srcbfy1.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "srcbfy1_png_path", 60.0f, 128.0f, 400.0f));

    strLine = "    srcbfy_table1_data = [";
    for (int i=1; i<vecTTable1.size(); ++i)
    {
        QStringList lst = vecTTable1.at(i);
        strTemp = "[";
        for (int j=0; j<lst.count(); ++j)
        {
            strTemp += "\"" + lst.at(j) + "\", ";
        }
        if (strTemp.right(2) == ", ")
            strTemp = strTemp.left(strTemp.length()-2);
        strTemp += "], ";

        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", srcbfy_table1_data)");

    vecAllLine.push_back("    defaultcolor_srcbfy = RGBColor(255, 255, 255)");
    strLine = "    table_cell_srcbfy1 = ";
    strTemp = vecTTable1.at(0).at(1);
    strTemp.replace("（", "(");
    strTemp.replace("）", ")");
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_srcbfy1, defaultcolor_srcbfy)");
    if (vecTTable1.at(0).count() == 4)
    {
        strLine = "    table_cell_srcbfy2 = ";
        strTemp = vecTTable1.at(0).at(2);
        strTemp.replace("（", "(");
        strTemp.replace("）", ")");
        strTemp = "\"" + strTemp + "\"";
        strLine += strTemp;
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_srcbfy2, defaultcolor_srcbfy)");
    }

    if (vecTTable1.size() > 8)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.35)");
    else if (vecTTable1.size() > 7)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.4)");
    else if (vecTTable1.size() > 6)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.5)");
    else if (vecTTable1.size() > 5)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.6)");

    SWTJ_ZB swtjzb;
    QStringList lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, vecSRCBFYZB.at(0), eqylx);
    QString strIndex;
    strTemp.clear();
    for (int i=0; i<lstHCSX.count(); ++i)
    {
        strIndex.sprintf("%d）", i+1);
        strTemp += strIndex + lstHCSX.at(i) + "\\n";
    }
    if (strTemp.right(2) == "\\n")
        strTemp = strTemp.left(strTemp.length()-2);
    strLine = "    replace_map_srcbfy1 = {\"1\": \"" + swtjzb.GetSRCB_Title(vecSRCBFYZB.at(0)) + "\", \"2\": \""
            + swtjzb.GetSRCB_SubTitle(cwbb, vecSRCBFYZB.at(0), ehy) + "\", \"3\": \"" + strTemp + "\"}";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_srcbfy1"));

    // 处理下一页了
    if (vecTTable2.at(1).count() == 5)
    {
        strSlideName = "slide34";
        strSlide     = "34";
        vecAllLine.push_back("    slide34 = prs.slides[34]");
        vecDeletePage.push_back(35);
    }
    else
    {
        strSlideName = "slide35";
        strSlide     = "35";
        vecAllLine.push_back("    slide35 = prs.slides[35]");
        vecDeletePage.push_back(34);
    }
    vecAllLine.push_back("    srcbfy2_png_path = os.path.join(\"" + strDir + "\", \"srcbfy2.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "srcbfy2_png_path", 60.0f, 128.0f, 400.0f));

    strLine = "    srcbfy_table2_data = [";
    for (int i=1; i<vecTTable2.size(); ++i)
    {
        QStringList lst = vecTTable2.at(i);
        strTemp = "[";
        for (int j=0; j<lst.count(); ++j)
        {
            strTemp += "\"" + lst.at(j) + "\", ";
        }
        if (strTemp.right(2) == ", ")
            strTemp = strTemp.left(strTemp.length()-2);
        strTemp += "], ";

        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, " + strSlide + ", srcbfy_table2_data)");

    strLine = "    table_cell_srcbfy3 = ";
    strTemp = vecTTable2.at(0).at(1);
    if (strTemp.right(4) == "（万元）")
        strTemp = strTemp.left(strTemp.length()-4);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_srcbfy3, defaultcolor_srcbfy)");
    if (vecTTable2.at(0).count() == 5)
    {
        strLine = "    table_cell_srcbfy4 = ";
        strTemp = vecTTable2.at(0).at(2);
        if (strTemp.right(4) == "（万元）")
            strTemp = strTemp.left(strTemp.length()-4);
        strTemp = "\"" + strTemp + "\"";
        strLine += strTemp;
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_srcbfy4, defaultcolor_srcbfy)");
    }

    if (vecTTable2.size() > 8)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.35)");
    else if (vecTTable2.size() > 7)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.4)");
    else if (vecTTable2.size() > 6)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.5)");
    else if (vecTTable2.size() > 5)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=" + strSlide + ", new_height_inches=0.6)");

    lstHCSX = swtjzb.GetSRCB_FXMS(cwbb, vecSRCBFYZB.at(1), eqylx);
    strTemp.clear();
    for (int i=0; i<lstHCSX.count(); ++i)
    {
        strIndex.sprintf("%d）", i+1);
        strTemp += strIndex + lstHCSX.at(i) + "\\n";
    }
    if (strTemp.right(2) == "\\n")
        strTemp = strTemp.left(strTemp.length()-2);
    strLine = "    replace_map_srcbfy2 = {\"1\": \"" + swtjzb.GetSRCB_Title(vecSRCBFYZB.at(1)) + "\", \"2\": \""
            + swtjzb.GetSRCB_SubTitle(cwbb, vecSRCBFYZB.at(1), ehy) + "\", \"3\": \"" + strTemp + "\"}";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_srcbfy2"));

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetSRCB_ZJ(cwbb, efxdj, ehy, eqylx);
    CWTJ_Base_ppt::FXCL("replace_map_srcbfy_zhfx", strTemp, efxdj, 36, vecAllLine, vecDeletePage);

    return true;
}

bool CWTJ_DC_SW_ppt::GenSYZPng(CWBB &cwbb, vector<QStringList>& vecTContent,
                               QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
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

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    if (qFuzzyCompare(dsszb_qc, dsszb_qm) && qFuzzyCompare(dzbgj_qc, dzbgj_qm) && qFuzzyCompare(dwfplr_qc, dwfplr_qm) && qFuzzyCompare(dyygj_qc, dyygj_qm)
            && qFuzzyCompare(dqtzhsy_qc, dqtzhsy_qm) && qFuzzyCompare(dzxcb_qc, dzxcb_qm) && dwfplr_qm<(bYuan?100000.0f:10.0f)) // 这种就不需要分析了
        return true; // 提前返回了，所以vecTContent就是空的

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
    vector<double> vecShowData;
    bool bMinIsQC = false;
    int nHaveValueCount = 0;

    if (dsszb_qc!=0.0f || dsszb_qm!=0.0f)
    {
        ++nHaveValueCount;
        GetSYZ_Data("实收资本", bYuan, dsszb_qc, dsszb_qm, bMinIsQC, dMin, vecShowData, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    }
    if (dzbgj_qc!=0.0f || dzbgj_qm!=0.0f)
    {
        ++nHaveValueCount;
        GetSYZ_Data("资本公积", bYuan, dzbgj_qc, dzbgj_qm, bMinIsQC, dMin, vecShowData, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    }
    if (dwfplr_qc!=0.0f || dwfplr_qm!=0.0f)
    {
        ++nHaveValueCount;
        GetSYZ_Data("未分配利润", bYuan, dwfplr_qc, dwfplr_qm, bMinIsQC, dMin, vecShowData, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    }
    if (dyygj_qc!=0.0f || dyygj_qm!=0.0f)
    {
        ++nHaveValueCount;
        GetSYZ_Data("盈余公积", bYuan, dyygj_qc, dyygj_qm, bMinIsQC, dMin, vecShowData, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    }
    if (dqtzhsy_qc!=0.0f || dqtzhsy_qm!=0.0f)
    {
        ++nHaveValueCount;
        GetSYZ_Data("其他综合收益", bYuan, dqtzhsy_qc, dqtzhsy_qm, bMinIsQC, dMin, vecShowData, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    }
    if (dzxcb_qc!=0.0f || dzxcb_qm!=0.0f)
    {
        ++nHaveValueCount;
        GetSYZ_Data("专项储备", bYuan, dzxcb_qc, dzxcb_qm, bMinIsQC, dMin, vecShowData, nMaxInQC, nMaxInQM, strLabels, strSQData, strBQData, lstTable, vecTContent);
    }
    lstTable.append("所有者权益合计");
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qc/10000.0f:dsyzqyhj_qc));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dsyzqyhj_qm/10000.0f:dsyzqyhj_qm));
    vecTContent.push_back(lstTable);

    static int s_intTX_syz = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_syz;
    if (s_intTX_syz >= 2)
        s_intTX_syz = 0;
    if (nHaveValueCount <= 1)
        s_intTX_syz = 0;

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    double dDif = GetMaxMinDif(vecShowData);
    QString strLineVSepQC, strLineVSepQM;
    strLineVSepQC.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/30.0f);
    strLineVSepQM.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/15.0f);
    vector<QString> vecAllChart;
    vecAllChart.push_back("    syz_categories = [" + strLabels + "]");
    vecAllChart.push_back("    syz_data_sq = [" + strSQData + "]");
    vecAllChart.push_back("    syz_data_bq = [" + strBQData + "]");
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    switch (s_intTX_syz)
    {
    case 0: // 柱状图
        vecAllChart.push_back("    color_sq = \"" + strColor1 + "\"\n"
                              "    color_bq = \"" + strColor2 + "\"\n"
                              "    fig, ax = plt.subplots(figsize=(7, 6))\n"
                              "    x = np.arange(len(syz_categories))\n"
                              "    width = 0.25\n"
                              "    rects1 = ax.bar(x - width/2, syz_data_sq, width, color=color_sq)\n"
                              "    rects2 = ax.bar(x + width/2, syz_data_bq, width, color=color_bq)\n"
                              "    ax.set_ylabel('金额（万元）')\n"
                              "    ax.set_title('', pad=0, loc='left')\n"
                              "    ax.set_xticks(x)\n"
                              "    ax.set_xticklabels(syz_categories)\n"
                              "    def autolabel(rects, label_prefix, x_offset=0):\n"
                              "        for rect in rects:\n"
                              "            height = rect.get_height()\n"
                              "            ax.annotate(f'{label_prefix}\\n{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(x_offset, 0.0),\n"
                              "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=10, color=\"" + strTextColor + "\")\n"
                              "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "', "
                              + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"-15":"-1.5") + ")\n"
                              "    autolabel(rects2, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "', "
                              + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"15":"1.5") + ")\n"
                              "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                              "    ax.spines['top'].set_visible(False)\n"
                              "    ax.spines['right'].set_visible(False)");
        if (etheme == etheme_ppt_dark)
            vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                  "    ax.tick_params(axis='x', colors='white')\n"
                                  "    ax.tick_params(axis='y', colors='white')\n"
                                  "    ax.spines['left'].set_color('white')\n"
                                  "    ax.spines['bottom'].set_color('white')");
        break;
    case 1:
        vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(7, 6))\n"
                              "    x = np.arange(len(syz_categories))\n"
                              "    ax.plot(x, syz_data_sq, color=\"" + strColor1 + "\", linewidth=3.5, marker='o', markersize=8)\n"
                              "    ax.plot(x, syz_data_bq, color=\"" + strColor2 + "\", linewidth=3.5, marker='o', markersize=8)\n"
                              "    for i, v in enumerate(syz_data_sq):\n"
                              "        ax.text(i-" + (QString)((nHaveValueCount>3)?"0.2":"0.05") + ", v+"
                              + strLineVSepQC + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\\n{v}万', "
                              "ha='center', fontsize=10, color=\"" + strColor1 + "\")\n"
                              "    for i, v in enumerate(syz_data_bq):\n"
                              "        ax.text(i+" + (QString)((nHaveValueCount>3)?"0.2":"0.05") + ", v-"
                              + strLineVSepQM + ", f'" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\\n{v}万', "
                              "ha='center', fontsize=10, color=\"" + strColor2 + "\")\n"
                              "    ax.set_title('', pad=0, fontsize=14)\n"
                              "    ax.set_ylabel('金额（万元）', fontsize=12)\n"
                              "    ax.set_xticks(x)\n"
                              "    ax.set_xticklabels(syz_categories)\n"
                              "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                              "    ax.spines['top'].set_visible(False)\n"
                              "    ax.spines['right'].set_visible(False)");
        if (etheme == etheme_ppt_dark)
            vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                  "    ax.tick_params(axis='x', colors='white')\n"
                                  "    ax.tick_params(axis='y', colors='white')\n"
                                  "    ax.spines['left'].set_color('white')\n"
                                  "    ax.spines['bottom'].set_color('white')");
    default:
        break;
    }

    // Keep amounts intact when two tiny values both round to zero. Separate
    // their two-line annotations with point offsets before tight_layout.
    vecAllChart.push_back("    from matplotlib.transforms import ScaledTranslation\n"
                          "    for period in range(2):\n"
                          "        for i in range(len(syz_categories)):\n"
                          "            if syz_data_sq[i] == 0 and syz_data_bq[i] == 0:\n"
                          "                text = ax.texts[period * len(syz_categories) + i]\n"
                          "                offset = 36 if period else 8\n");
    if (s_intTX_syz == 0)
        vecAllChart.push_back("                text.set_position((text.get_position()[0], offset))");
    else
        vecAllChart.push_back("                text.set_position((text.get_position()[0], 0))\n"
                              "                text.set_transform(ax.transData + ScaledTranslation(0, offset / 72, fig.dpi_scale_trans))\n"
                              "                text.set_verticalalignment('bottom')");
    vecAllChart.push_back("    plt.tight_layout()");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "syz.png");
}

void CWTJ_DC_SW_ppt::GetSYZ_Data(QString strName, bool bYuan, double dqc, double dqm,
                                 bool &bMinIsQC, double &dMin, vector<double>& vecShowData, int &nMaxInQC, int &nMaxInQM,
                                 QString& strLabels, QString &strSQData, QString &strBQData, QStringList &lstTable, vector<QStringList> &vecTContent)
{
    lstTable.append(strName);
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm));
    vecTContent.push_back(lstTable);
    lstTable.clear();

    strLabels += "\"" + strName + "\", "; // 和生成html的不一样，这里是双引号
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

    vecShowData.push_back(dqc);
    vecShowData.push_back(dqm);
}

bool CWTJ_DC_SW_ppt::GenSYZ(CWBB &cwbb, vector<QStringList> &vecTContent,
                            vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                            ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if (vecTContent.size() < 2)
    {
        vecDeletePage.push_back(45);
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(50);
        vecDeletePage.push_back(51);
        vecDeletePage.push_back(52);
        vecDeletePage.push_back(53);
        vecDeletePage.push_back(54);
        vecDeletePage.push_back(55);
        vecDeletePage.push_back(56);
        vecDeletePage.push_back(57);
        vecDeletePage.push_back(58);
        vecDeletePage.push_back(59);
        vecDeletePage.push_back(60);
        return true;
    }

    if (vecTContent.at(0).count() != 3)
    {
        strError = "所有者权益分析数据错误1";
        return false;
    }

    QString strSlideName = "slide45";
    vecAllLine.push_back("    slide45 = prs.slides[45]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    syz_png_path = os.path.join(\"" + strDir + "\", \"syz.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "syz_png_path", 47.0f, 178.0f, 520.0f));

    QString strTemp;
    QString strLine = "    syz_table_zb_data = [";
    for (int i=1; i<vecTContent.size(); ++i)
    {
        QStringList lst = vecTContent.at(i);
        strTemp = "[";
        for (int j=0; j<lst.count(); ++j)
        {
            strTemp += "\"" + lst.at(j) + "\", ";
        }
        if (strTemp.right(2) == ", ")
            strTemp = strTemp.left(strTemp.length()-2);
        strTemp += "], ";

        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, 45, syz_table_zb_data)");

    vecAllLine.push_back("    defaultcolor_syzzb = RGBColor(255, 255, 255)");
    strLine = "    table_cell_syzzb1 = ";
    strTemp = vecTContent.at(0).at(1);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 45, 0, 0, 1, table_cell_syzzb1, defaultcolor_syzzb)");
    strLine = "    table_cell_syzzb2 = ";
    strTemp = vecTContent.at(0).at(2);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 45, 0, 0, 2, table_cell_syzzb2, defaultcolor_syzzb)");

    if (vecTContent.size() > 8)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=45, new_height_inches=0.5)");
    else if (vecTContent.size() > 7)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=45, new_height_inches=0.6)");
    else if (vecTContent.size() > 6)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=45, new_height_inches=0.7)");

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

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    int nMSCount = 0;
    if (!qFuzzyCompare(dsszb_qc, dsszb_qm))
        ++nMSCount;
    if (!qFuzzyCompare(dzbgj_qc, dzbgj_qm))
        ++nMSCount;
    if (!qFuzzyCompare(dwfplr_qc, dwfplr_qm) || (qFuzzyCompare(dwfplr_qc, dwfplr_qm)&&dwfplr_qm>=(bYuan?100000.0f:10.0f)))
        ++nMSCount;
    if (!qFuzzyCompare(dyygj_qc, dyygj_qm))
        ++nMSCount;
    if (!qFuzzyCompare(dqtzhsy_qc, dqtzhsy_qm))
        ++nMSCount;
    if (!qFuzzyCompare(dzxcb_qc, dzxcb_qm))
        ++nMSCount;

    switch (nMSCount)
    {
    case 1:
        strSlideName = "slide46";
        vecAllLine.push_back("    slide46 = prs.slides[46]");
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(50);
        vecDeletePage.push_back(51);
        break;
    case 2:
        strSlideName = "slide47";
        vecAllLine.push_back("    slide47 = prs.slides[47]");
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(50);
        vecDeletePage.push_back(51);
        break;
    case 3:
        strSlideName = "slide48";
        vecAllLine.push_back("    slide48 = prs.slides[48]");
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(50);
        vecDeletePage.push_back(51);
        break;
    case 4:
        strSlideName = "slide49";
        vecAllLine.push_back("    slide49 = prs.slides[49]");
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(50);
        vecDeletePage.push_back(51);
        break;
    case 5:
        strSlideName = "slide50";
        vecAllLine.push_back("    slide50 = prs.slides[50]");
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(51);
        break;
    case 6:
        strSlideName = "slide51";
        vecAllLine.push_back("    slide51 = prs.slides[51]");
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(50);
        break;
    default:
        vecDeletePage.push_back(46);
        vecDeletePage.push_back(47);
        vecDeletePage.push_back(48);
        vecDeletePage.push_back(49);
        vecDeletePage.push_back(50);
        vecDeletePage.push_back(51);
        break;
    }

    QString strTitle, strSubTitle, strMSIndex, strFX;
    QStringList lstFX;
    int nMSIndex = 0;
    strLine = "    replace_map_syzfx = {";
    SWTJ_ZB swtjzb;
    if (!qFuzzyCompare(dsszb_qc, dsszb_qm))
    {
        lstFX = swtjzb.GetSSZB_FXMS(cwbb, dsszb_qc, dsszb_qm, strTitle, strSubTitle, ehy, eqylx);
        strFX.clear();
        for (int i=0; i<lstFX.count(); ++i)
        {
            strMSIndex.sprintf("%d）", i+1);
            strFX += strMSIndex + lstFX.at(i) + "\\n";
        }
        if (strFX.right(2) == "\\n")
            strFX = strFX.left(strFX.length()-2);
        strMSIndex.sprintf("%d", ++nMSIndex);
        strTemp = "\"" + strMSIndex + "-1\": \"" + strTitle + "\", \"" + strMSIndex + "-2\": \"" + strSubTitle + "：\", \"" + strMSIndex + "-3\": \"" + strFX + "\", ";
        strLine += strTemp;
    }
    if (!qFuzzyCompare(dzbgj_qc, dzbgj_qm))
    {
        lstFX = swtjzb.GetZBGJ_FXMS(cwbb, dzbgj_qc, dzbgj_qm, strTitle, strSubTitle, ehy, eqylx);
        strFX.clear();
        for (int i=0; i<lstFX.count(); ++i)
        {
            strMSIndex.sprintf("%d）", i+1);
            strFX += strMSIndex + lstFX.at(i) + "\\n";
        }
        if (strFX.right(2) == "\\n")
            strFX = strFX.left(strFX.length()-2);
        strMSIndex.sprintf("%d", ++nMSIndex);
        strTemp = "\"" + strMSIndex + "-1\": \"" + strTitle + "\", \"" + strMSIndex + "-2\": \"" + strSubTitle + "：\", \"" + strMSIndex + "-3\": \"" + strFX + "\", ";
        strLine += strTemp;
    }
    if (!qFuzzyCompare(dwfplr_qc, dwfplr_qm) || (qFuzzyCompare(dwfplr_qc, dwfplr_qm)&&dwfplr_qm>=(bYuan?100000.0f:10.0f)))
    {
        lstFX = swtjzb.GetWFPLR_FXMS(cwbb, dwfplr_qc, dwfplr_qm, strTitle, strSubTitle, ehy, eqylx);
        strFX.clear();
        for (int i=0; i<lstFX.count(); ++i)
        {
            strMSIndex.sprintf("%d）", i+1);
            strFX += strMSIndex + lstFX.at(i) + "\\n";
        }
        if (strFX.right(2) == "\\n")
            strFX = strFX.left(strFX.length()-2);
        strMSIndex.sprintf("%d", ++nMSIndex);
        strTemp = "\"" + strMSIndex + "-1\": \"" + strTitle + "\", \"" + strMSIndex + "-2\": \"" + strSubTitle + "：\", \"" + strMSIndex + "-3\": \"" + strFX + "\", ";
        strLine += strTemp;
    }
    if (!qFuzzyCompare(dyygj_qc, dyygj_qm))
    {
        lstFX = swtjzb.GetYYGJ_FXMS(cwbb, dyygj_qc, dyygj_qm, strTitle, strSubTitle, ehy, eqylx);
        strFX.clear();
        for (int i=0; i<lstFX.count(); ++i)
        {
            strMSIndex.sprintf("%d）", i+1);
            strFX += strMSIndex + lstFX.at(i) + "\\n";
        }
        if (strFX.right(2) == "\\n")
            strFX = strFX.left(strFX.length()-2);
        strMSIndex.sprintf("%d", ++nMSIndex);
        strTemp = "\"" + strMSIndex + "-1\": \"" + strTitle + "\", \"" + strMSIndex + "-2\": \"" + strSubTitle + "：\", \"" + strMSIndex + "-3\": \"" + strFX + "\", ";
        strLine += strTemp;
    }
    if (!qFuzzyCompare(dqtzhsy_qc, dqtzhsy_qm))
    {
        lstFX = swtjzb.GetQTZHSY_FXMS(cwbb, dqtzhsy_qc, dqtzhsy_qm, strTitle, strSubTitle, ehy, eqylx);
        strFX.clear();
        for (int i=0; i<lstFX.count(); ++i)
        {
            strMSIndex.sprintf("%d）", i+1);
            strFX += strMSIndex + lstFX.at(i) + "\\n";
        }
        if (strFX.right(2) == "\\n")
            strFX = strFX.left(strFX.length()-2);
        strMSIndex.sprintf("%d", ++nMSIndex);
        strTemp = "\"" + strMSIndex + "-1\": \"" + strTitle + "\", \"" + strMSIndex + "-2\": \"" + strSubTitle + "：\", \"" + strMSIndex + "-3\": \"" + strFX + "\", ";
        strLine += strTemp;
    }
    if (!qFuzzyCompare(dzxcb_qc, dzxcb_qm))
    {
        lstFX = swtjzb.GetZXCB_FXMS(cwbb, dzxcb_qc, dzxcb_qm, strTitle, strSubTitle, ehy, eqylx);
        strFX.clear();
        for (int i=0; i<lstFX.count(); ++i)
        {
            strMSIndex.sprintf("%d）", i+1);
            strFX += strMSIndex + lstFX.at(i) + "\\n";
        }
        if (strFX.right(2) == "\\n")
            strFX = strFX.left(strFX.length()-2);
        strMSIndex.sprintf("%d", ++nMSIndex);
        strTemp = "\"" + strMSIndex + "-1\": \"" + strTitle + "\", \"" + strMSIndex + "-2\": \"" + strSubTitle + "：\", \"" + strMSIndex + "-3\": \"" + strFX + "\", ";
        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "}";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_syzfx"));

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetSYZ_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    CWTJ_Base_ppt::FXCL("replace_map_syz_zhfx", strTemp, efxdj, 52, vecAllLine, vecDeletePage);

    return true;
}

bool CWTJ_DC_SW_ppt::GenZCPng(CWBB &cwbb, vector<QStringList>& vecTContent,
                              QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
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
        return true;

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    QString strLabel, strQCData, strQMData, strTemp;
    strLabel  = "    zcfx_categories = [";
    strQCData = "    zcfx_qcdata = [";
    strQMData = "    zcfx_qmdata = [";
    vector<double> vecNumbers;
    QStringList lstTable;
    lstTable.append("资产项目");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "余额(万元)");
    lstTable.append(CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "余额(万元)");
    lstTable.append("变动金额(万元)");
    lstTable.append("变动幅度");
    vecTContent.push_back(lstTable);
    lstTable.clear();
    vector<double> vecShowData;
    if (dch_qc!=0.0f || dch_qm!=0.0f)
        GetZC_Data("存货", bYuan, dch_qc, dch_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dgdzc_qc!=0.0f || dgdzc_qm!=0.0f)
        GetZC_Data("固定资产", bYuan, dgdzc_qc, dgdzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dwxzc_qc!=0.0f || dwxzc_qm!=0.0f)
        GetZC_Data("无形资产", bYuan, dwxzc_qc, dwxzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (ddysdszc_qc!=0.0f || ddysdszc_qm!=0.0f)
        GetZC_Data("递延所得税资产", bYuan, ddysdszc_qc, ddysdszc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dcqgqtz_qc!=0.0f || dcqgqtz_qm!=0.0f)
        GetZC_Data("长期股权投资", bYuan, dcqgqtz_qc, dcqgqtz_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (djyxjrzc_qc!=0.0f || djyxjrzc_qm!=0.0f)
        GetZC_Data("交易性金融资产", bYuan, djyxjrzc_qc, djyxjrzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (djrzc_qc!=0.0f || djrzc_qm!=0.0f)
        GetZC_Data("以公允价值计量且其变动计入当期损益的金融资产", bYuan, djrzc_qc, djrzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dzqtz_qc!=0.0f || dzqtz_qm!=0.0f)
        GetZC_Data("债权投资", bYuan, dzqtz_qc, dzqtz_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dqtzqtz_qc!=0.0f || dqtzqtz_qm!=0.0f)
        GetZC_Data("其他债权投资", bYuan, dqtzqtz_qc, dqtzqtz_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dqtqygjtz_qc!=0.0f || dqtqygjtz_qm!=0.0f)
        GetZC_Data("其他权益工具投资", bYuan, dqtqygjtz_qc, dqtqygjtz_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dysjrzc_qc!=0.0f || dysjrzc_qm!=0.0f)
        GetZC_Data("衍生金融资产", bYuan, dysjrzc_qc, dysjrzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dysgl_qc!=0.0f || dysgl_qm!=0.0f)
        GetZC_Data("应收股利", bYuan, dysgl_qc, dysgl_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dyslx_qc!=0.0f || dyslx_qm!=0.0f)
        GetZC_Data("应收利息", bYuan, dyslx_qc, dyslx_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dqtfldjrzc_qc!=0.0f || dqtfldjrzc_qm!=0.0f)
        GetZC_Data("其他非流动金融资产", bYuan, dqtfldjrzc_qc, dqtfldjrzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    if (dkgcsjrzc_qc!=0.0f || dkgcsjrzc_qm!=0.0f)
        GetZC_Data("可供出售金融资产", bYuan, dkgcsjrzc_qc, dkgcsjrzc_qm, vecShowData, strLabel, strQCData, strQMData, vecNumbers, vecTContent);
    strLabel  += "]";
    strQCData += "]";
    strQMData += "]";

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);

    static int s_intTX_zc = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_zc;
    if (s_intTX_zc >= 2)
        s_intTX_zc = 0;

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    bool bWide = false;
    for (size_t row=1; row<vecTContent.size(); ++row)
        for (int column=1; column<5; ++column) if (vecTContent[row][column].size()>8) bWide=true;
    for (int offset=0; offset<int(vecTContent.size())-1; offset+=5)
    {
    const int count=qMin(5,int(vecTContent.size())-1-offset);
    vector<QString> vecAllChart;
    strLabel="    zcfx_categories = [";strQCData="    zcfx_qcdata = [";strQMData="    zcfx_qmdata = [";
    vector<double> groupValues;
    for (int i=offset; i<offset+count; ++i)
    {
        strLabel += "\""+vecTContent[i+1][0]+"\", ";
        strQCData += CWTJ_Base::GetStrDouble(vecShowData[i*2]/(bYuan?10000.0:1.0))+", ";
        strQMData += CWTJ_Base::GetStrDouble(vecShowData[i*2+1]/(bYuan?10000.0:1.0))+", ";
        groupValues.push_back(vecShowData[i*2]);groupValues.push_back(vecShowData[i*2+1]);
    }
    vecAllChart.push_back(strLabel+"]");vecAllChart.push_back(strQCData+"]");vecAllChart.push_back(strQMData+"]");
    double dDif = GetMaxMinDif(groupValues);
    QString strLineVSepQC, strLineVSepQM;
    strLineVSepQC.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/30.0f);
    strLineVSepQM.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/15.0f);
    vecAllChart.push_back("    zcfxqc_COLOR = \"" + strColor1 + "\"");
    vecAllChart.push_back("    zcfxqm_COLOR = \"" + strColor3 + "\"");
    switch (s_intTX_zc)
    {
    case 0:
        vecAllChart.push_back("    color_sq = \"" + strColor1 + "\"\n"
                              "    color_bq = \"" + strColor2 + "\"\n"
                              "    fig, ax = plt.subplots(figsize=(7, 6))\n"
                              "    x = np.arange(len(zcfx_categories))\n"
                              "    width = 0.25\n"
                              "    rects1 = ax.bar(x - width/2, zcfx_qcdata, width, color=color_sq)\n"
                              "    rects2 = ax.bar(x + width/2, zcfx_qmdata, width, color=color_bq)\n"
                              "    ax.set_ylabel('金额（万元）')\n"
                              "    ax.set_title('', pad=0, loc='left')\n"
                              "    ax.set_xticks(x)\n"
                              "    ax.set_xticklabels(zcfx_categories)\n"
                              "    def autolabel(rects, label_prefix, x_offset=0):\n"
                              "        for rect in rects:\n"
                              "            height = rect.get_height()\n"
                              "            ax.annotate(f'{label_prefix}\\n{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(x_offset, 0.0),\n"
                              "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=10, color=\"" + strTextColor + "\")\n"
                              "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "', "
                              + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"-15":"-1.5") + ")\n"
                              "    autolabel(rects2, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "', "
                              + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"15":"1.5") + ")\n"
                              "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                              "    ax.spines['top'].set_visible(False)\n"
                              "    ax.spines['right'].set_visible(False)");
        if (etheme == etheme_ppt_dark)
            vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                  "    ax.tick_params(axis='x', colors='white')\n"
                                  "    ax.tick_params(axis='y', colors='white')\n"
                                  "    ax.spines['left'].set_color('white')\n"
                                  "    ax.spines['bottom'].set_color('white')");
        break;
    case 1:
        vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(7, 6))\n"
                              "    x = np.arange(len(zcfx_categories))\n"
                              "    ax.plot(x, zcfx_qcdata, color=\"" + strColor1 + "\", linewidth=3.5, marker='o', markersize=8)\n"
                              "    ax.plot(x, zcfx_qmdata, color=\"" + strColor2 + "\", linewidth=3.5, marker='o', markersize=8)\n"
                              "    for i, v in enumerate(zcfx_qcdata):\n"
                              "        ax.text(i-" + (QString)((count>3)?"0.2":"0.05") + ", v + " + strLineVSepQC + ", f'"
                              + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\\n{v}万', "
                              "ha='center', fontsize=10, color=\"" + strColor1 + "\")\n"
                              "    for i, v in enumerate(zcfx_qmdata):\n"
                              "        ax.text(i+" + (QString)((count>3)?"0.2":"0.05") + ", v - " + strLineVSepQM + ", f'"
                              + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\\n{v}万', "
                              "ha='center', fontsize=10, color=\"" + strColor2 + "\")\n"
                              "    ax.set_title('', pad=0, fontsize=14)\n"
                              "    ax.set_ylabel('金额（万元）', fontsize=12)\n"
                              "    ax.set_xticks(x)\n"
                              "    ax.set_xticklabels(zcfx_categories)\n"
                              "    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                              "    ax.spines['top'].set_visible(False)\n"
                              "    ax.spines['right'].set_visible(False)");
        if (etheme == etheme_ppt_dark)
            vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                  "    ax.tick_params(axis='x', colors='white')\n"
                                  "    ax.tick_params(axis='y', colors='white')\n"
                                  "    ax.spines['left'].set_color('white')\n"
                                  "    ax.spines['bottom'].set_color('white')");
        break;
    default:
        break;
    }

    // Keep amounts intact when two tiny values both round to zero. Separate
    // their two-line annotations with point offsets before tight_layout.
    vecAllChart.push_back("    from matplotlib.transforms import ScaledTranslation\n"
                          "    for period in range(2):\n"
                          "        for i in range(len(zcfx_categories)):\n"
                          "            if zcfx_qcdata[i] == 0 and zcfx_qmdata[i] == 0:\n"
                          "                text = ax.texts[period * len(zcfx_categories) + i]\n"
                          "                offset = 36 if period else 8\n");
    if (s_intTX_zc == 0)
        vecAllChart.push_back("                text.set_position((text.get_position()[0], offset))");
    else
        vecAllChart.push_back("                text.set_position((text.get_position()[0], 0))\n"
                              "                text.set_transform(ax.transData + ScaledTranslation(0, offset / 72, fig.dpi_scale_trans))\n"
                              "                text.set_verticalalignment('bottom')");
    vecAllChart.push_back("    plt.tight_layout()");

    vecAllChart.push_back("    fig.canvas.draw()\n"
                          "    renderer = fig.canvas.get_renderer()\n"
                          "    n = len(zcfx_categories)\n"
                          "    placed = {}\n"
                          "    for i in range(n):\n"
                          "        for period in range(2):\n"
                          "            label = ax.texts[period*n+i]\n"
                          "            box = label.get_window_extent(renderer)\n"
                          "            left = ax.transData.transform((i-.5, 0))[0] if i else ax.bbox.x0\n"
                          "            right = ax.transData.transform((i+.5, 0))[0] if i+1<n else ax.bbox.x1\n"
                          "            if box.width > right-left-6:\n"
                          "                raise ValueError('asset amount label exceeds group column')\n"
                          "            x0 = ax.transData.transform((0, 0))[0]-box.width/2 if n==1 else box.x0\n"
                          "            x0 = max(left+3, min(x0, right-3-box.width))\n"
                          "            wanted = max(ax.bbox.y0+3, min(box.y0, fig.bbox.y1-10-box.height))\n"
                          "            obstacles = [placed[i]] if period else []\n"
                          "            if ax.lines:\n"
                          "                from matplotlib.transforms import Bbox\n"
                          "                for line in ax.lines[:2]:\n"
                          "                    px, py = ax.transData.transform((i, line.get_ydata()[i]))\n"
                          "                    obstacles.append(Bbox.from_bounds(px-7, py-7, 14, 14))\n"
                          "                    for segment in range(n-1):\n"
                          "                        ax0, ay0 = ax.transData.transform((segment, line.get_ydata()[segment]))\n"
                          "                        bx0, by0 = ax.transData.transform((segment+1, line.get_ydata()[segment+1]))\n"
                          "                        left_x, right_x = max(ax0, x0-2), min(bx0, x0+box.width+2)\n"
                          "                        if right_x <= left_x:\n"
                          "                            continue\n"
                          "                        y1 = ay0+(by0-ay0)*(left_x-ax0)/(bx0-ax0)\n"
                          "                        y2 = ay0+(by0-ay0)*(right_x-ax0)/(bx0-ax0)\n"
                          "                        obstacles.append(Bbox.from_bounds(left_x, min(y1,y2)-3, right_x-left_x, abs(y2-y1)+6))\n"
                          "            candidates = [wanted]\n"
                          "            for obstacle in obstacles:\n"
                          "                candidates.extend((obstacle.y1+4, obstacle.y0-4-box.height))\n"
                          "            valid = []\n"
                          "            for bottom in candidates:\n"
                          "                if bottom < ax.bbox.y0+3-1e-7 or bottom+box.height > fig.bbox.y1-10+1e-7:\n"
                          "                    continue\n"
                          "                if any(x0 < obstacle.x1+2 and x0+box.width > obstacle.x0-2 and bottom < obstacle.y1+2 and bottom+box.height > obstacle.y0-2 for obstacle in obstacles):\n"
                          "                    continue\n"
                          "                valid.append(bottom)\n"
                          "            if not valid:\n"
                          "                raise ValueError('asset amount labels have insufficient spacing')\n"
                          "            y0 = min(valid, key=lambda value: (abs(value-wanted), -value))\n"
                          "            dx, dy = x0-box.x0, y0-box.y0\n"
                          "            if ax.lines:\n"
                          "                label.set_transform(label.get_transform()+ScaledTranslation(dx/fig.dpi, dy/fig.dpi, fig.dpi_scale_trans))\n"
                          "            else:\n"
                          "                x, y = label.get_position()\n"
                          "                label.set_position((x+dx*72/fig.dpi, y+dy*72/fig.dpi))\n"
                          "            placed[period*n+i] = box.translated(dx, dy)\n");
    for (QString& line:vecAllChart)
    {
        if (bWide) line.replace("figsize=(7, 6)","figsize=(12, 6)");
        line.replace("ax.set_xticklabels(zcfx_categories)","ax.set_xticklabels(['\\n'.join(name[i:i+8] for i in range(0,len(name),8)) for name in zcfx_categories])");
    }
    if (!CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, offset?QString("zc-%1.png").arg(offset/5+1):QString("zc.png"))) return false;
    }
    return true;
}

void CWTJ_DC_SW_ppt::GetZC_Data(QString strName, bool bYuan, double dqc, double dqm, vector<double>& vecShowData,
                                QString &strLabel, QString &strQCData, QString &strQMData,
                                vector<double> &vecNumbers, vector<QStringList> &vecTContent)
{
    strLabel  += "\"" + strName + "\", ";
    strQCData += CWTJ_Base::GetStrDouble(bYuan?dqc/10000.0f:dqc) + ", ";
    strQMData += CWTJ_Base::GetStrDouble(bYuan?dqm/10000.0f:dqm) + ", ";
    vecNumbers.push_back(bYuan?dqm/10000.0f:dqm);
    vecNumbers.push_back(bYuan?dqc/10000.0f:dqc);

    QStringList lstTable;
    lstTable.append(strName);
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm));
    QString strTemp;
    strTemp = CWTJ_Base::GetLocaleDouble(bYuan?(dqm-dqc)/10000.0f:(dqm-dqc));
    if (dqm > dqc)
        strTemp = "+" + strTemp;
    lstTable.append(strTemp);
    if (dqc != 0.0f)
        lstTable.append(CWTJ_Base::GetChangeBFB(dqm, dqc));
    else
        lstTable.append("--");
    vecTContent.push_back(lstTable);

    vecShowData.push_back(dqc);
    vecShowData.push_back(dqm);
}

bool CWTJ_DC_SW_ppt::GenZC(CWBB &cwbb, vector<QStringList> &vecTContent,
                           vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if (vecTContent.size() < 2)
    {
        vecDeletePage.push_back(61);
        vecDeletePage.push_back(62);
        vecDeletePage.push_back(63);
        vecDeletePage.push_back(64);
        vecDeletePage.push_back(65);
        vecDeletePage.push_back(66);
        vecDeletePage.push_back(67);
        vecDeletePage.push_back(68);
        vecDeletePage.push_back(69);
        vecDeletePage.push_back(70);
        vecDeletePage.push_back(71);
        vecDeletePage.push_back(72);
        vecDeletePage.push_back(73);
        vecDeletePage.push_back(74);
        return true;
    }

    if (vecTContent.at(0).count() != 5)
    {
        strError = "资产分析数据错误1";
        return false;
    }

    QString strSlideName = "slide61";
    vecAllLine.push_back("    slide61 = prs.slides[61]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    zc_png_path = os.path.join(\"" + strDir + "\", \"zc.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "zc_png_path", 47.0f, 178.0f, 520.0f));

    QString strTemp;
    QString strLine = "    zc_table_zb_data = [";
    for (int i=1; i<vecTContent.size(); ++i)
    {
        QStringList lst = vecTContent.at(i);
        strTemp = "[";
        for (int j=0; j<lst.count(); ++j)
        {
            strTemp += "\"" + lst.at(j) + "\", ";
        }
        if (strTemp.right(2) == ", ")
            strTemp = strTemp.left(strTemp.length()-2);
        strTemp += "], ";

        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);

    vecAllLine.push_back("    defaultcolor_zczb = RGBColor(255, 255, 255)");
    strLine = "    table_cell_zczb1 = ";
    strTemp = vecTContent.at(0).at(1);
    if (strTemp.right(4)=="（万元）" || strTemp.right(4)=="(万元)")
        strTemp = strTemp.left(strTemp.length()-4);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 61, 0, 0, 1, table_cell_zczb1, defaultcolor_zczb)");
    strLine = "    table_cell_zczb2 = ";
    strTemp = vecTContent.at(0).at(2);
    if (strTemp.right(4)=="（万元）" || strTemp.right(4)=="(万元)")
        strTemp = strTemp.left(strTemp.length()-4);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 61, 0, 0, 2, table_cell_zczb2, defaultcolor_zczb)");

    vecAllLine.push_back("    zc_chart_paths = [zc_png_path] + [os.path.join(os.path.dirname(zc_png_path), 'zc-%d.png' % (i+1)) for i in range(1, (len(zc_table_zb_data)+4)//5)]");
    vecAllLine.push_back("    queue_tax_asset_pages(prs, zc_table_zb_data, insert_table_data, zc_chart_paths if os.path.exists(zc_png_path) else None)");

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

    bool bYuan = (cwbb.zcfzb.strDW=="元");
    vecTContent.clear();
    QStringList lstTable;
    int nTotalXMCount = 0;
    if (dch_qc!=0.0f || dch_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "存货", bYuan, dch_qc, dch_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dgdzc_qc!=0.0f || dgdzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "固定资产", bYuan, dgdzc_qc, dgdzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dwxzc_qc!=0.0f || dwxzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "无形资产", bYuan, dwxzc_qc, dwxzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (ddysdszc_qc!=0.0f || ddysdszc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "递延所得税资产", bYuan, ddysdszc_qc, ddysdszc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dcqgqtz_qc!=0.0f || dcqgqtz_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "长期股权投资", bYuan, dcqgqtz_qc, dcqgqtz_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (djyxjrzc_qc!=0.0f || djyxjrzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "交易性金融资产", bYuan, djyxjrzc_qc, djyxjrzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (djrzc_qc!=0.0f || djrzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "以公允价值计量且其变动计入当期损益的金融资产", bYuan, djrzc_qc, djrzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dzqtz_qc!=0.0f || dzqtz_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "债权投资", bYuan, dzqtz_qc, dzqtz_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dqtzqtz_qc!=0.0f || dqtzqtz_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "其他债权投资", bYuan, dqtzqtz_qc, dqtzqtz_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dqtqygjtz_qc!=0.0f || dqtqygjtz_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "其他权益工具投资", bYuan, dqtqygjtz_qc, dqtqygjtz_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dysjrzc_qc!=0.0f || dysjrzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "衍生金融资产", bYuan, dysjrzc_qc, dysjrzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dysgl_qc!=0.0f || dysgl_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "应收股利", bYuan, dysgl_qc, dysgl_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dyslx_qc!=0.0f || dyslx_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "应收利息", bYuan, dyslx_qc, dyslx_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dqtfldjrzc_qc!=0.0f || dqtfldjrzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "其他非流动金融资产", bYuan, dqtfldjrzc_qc, dqtfldjrzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }
    if (dkgcsjrzc_qc!=0.0f || dkgcsjrzc_qm!=0.0f)
    {
        ++nTotalXMCount;
        lstTable.clear();
        GenZC_FX(cwbb, "可供出售金融资产", bYuan, dkgcsjrzc_qc, dkgcsjrzc_qm, lstTable, etheme, ehy, eqylx, eqysx);
        vecTContent.push_back(lstTable);
    }

    int nTable1Count = 5;
    if (nTotalXMCount <= 5)
        nTable1Count = nTotalXMCount;
    else if (nTotalXMCount <= 8)
        nTable1Count = 4;
    else
        nTable1Count = 5;

    strLine = "    zc_table1_data = [";
    for (int i=0; i<nTable1Count; ++i)
    {
        lstTable = vecTContent.at(i);
        strTemp = "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(4) + "\"], ";
        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, 62, zc_table1_data)");

    if (nTotalXMCount > nTable1Count)
    {
        int nTable2Count = nTotalXMCount - nTable1Count;
        if (nTable2Count > 5)
            nTable2Count = 5;

        strLine = "    zc_table2_data = [";
        for (int i=nTable1Count; i<nTable1Count+nTable2Count; ++i)
        {
            lstTable = vecTContent.at(i);
            strTemp = "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(4) + "\"], ";
            strLine += strTemp;
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, 63, zc_table2_data)");

        if (nTotalXMCount > nTable1Count+nTable2Count)
        {
            int nTable3Count = nTotalXMCount-nTable1Count-nTable2Count;

            strLine = "    zc_table3_data = [";
            for (int i=nTable1Count+nTable2Count; i<nTotalXMCount; ++i)
            {
                lstTable = vecTContent.at(i);
                strTemp = "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(4) + "\"], ";
                strLine += strTemp;
            }
            if (strLine.right(2) == ", ")
                strLine = strLine.left(strLine.length()-2);
            strLine += "]";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("    insert_table_data(prs, 64, zc_table3_data)");
        }
        else
            vecDeletePage.push_back(64);
    }
    else
    {
        vecDeletePage.push_back(63);
        vecDeletePage.push_back(64);
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    SWTJ_ZB swtjzb;
    strTemp = swtjzb.GetZC_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    CWTJ_Base_ppt::FXCL("replace_map_zc_zhfx", strTemp, efxdj, 65, vecAllLine, vecDeletePage, true);

    return true;
}

void CWTJ_DC_SW_ppt::GenZC_FX(CWBB &cwbb, QString strName, bool bYuan, double dqc, double dqm, QStringList& strList,
                              ENUM_Report_Theme etheme, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx)
{
    QStringList lstFX;
    SWTJ_ZB swtjzb;
    lstFX = swtjzb.GetZC_FXMS(cwbb, strName, dqc, dqm, ehy, eqylx, eqysx);
    strList.append(strName);
    strList.append(CWTJ_Base::GetLocaleDouble(bYuan?dqc/10000.0f:dqc));
    strList.append(CWTJ_Base::GetLocaleDouble(bYuan?dqm/10000.0f:dqm));

    QString strBD;
    if (dqc != 0.0f)
    {
        if (dqm > dqc)
            strBD = CWTJ_Base::GetChangeBFB(dqm, dqc);
        else
            strBD = CWTJ_Base::GetChangeBFB(dqm, dqc);
    }
    else
    {
        if (dqm > 0.0f)
            strBD = "+100%";
        else
            strBD = "-100%";
    }
    strList.append(strBD);

    QString strFX, strIndex;
    for (int i=0; i<lstFX.count(); ++i)
    {
        strIndex.sprintf("%d）", i+1);
        strFX += strIndex + lstFX.at(i) + "\\n";
    }
    if (strFX.right(2) == "\\n")
        strFX = strFX.left(strFX.length()-2);

    strList.append(strFX);
}

bool CWTJ_DC_SW_ppt::GenYJSFPng(CWBB &cwbb,
                                QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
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
        return true;

    vector<double> vecShowData;
    vecShowData.push_back(dyjsf_qc);
    vecShowData.push_back(dyjsf_qm);
    double dDif = GetMaxMinDif(vecShowData);
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);
    vector<QString> vecAllChart;
    vecAllChart.push_back("    yjsf_categories = [\"应交税费\"]");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
    {
        vecAllChart.push_back("    yjsf_qcdata = [" + CWTJ_Base::GetStrDouble(bYuan?dyjsf_qc/10000.0f:dyjsf_qc)+ "]");
        vecAllChart.push_back("    yjsf_qmdata = [" + CWTJ_Base::GetStrDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm)+ "]");
        dDif = bYuan?dDif/10000.0f:dDif;
    }
    else
    {
        vecAllChart.push_back("    yjsf_qcdata = [" + CWTJ_Base::GetStrDouble(dyjsf_qc)+ "]");
        vecAllChart.push_back("    yjsf_qmdata = [" + CWTJ_Base::GetStrDouble(dyjsf_qm)+ "]");
    }
    vecAllChart.push_back("    yjsfqc_COLOR = \"" + strColor1 + "\"");
    vecAllChart.push_back("    yjsfqm_COLOR = \"" + strColor2 + "\"");

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    vecAllChart.push_back("    fig = plt.figure(figsize=(13, 4.5))\n"
                          "    gs = fig.add_gridspec(1, 2, width_ratios=[1, 1.5])");
    vecAllChart.push_back("    ax1 = fig.add_subplot(gs[0, 0])\n"
                          "    x = np.arange(len(yjsf_categories))\n"
                          "    width = 0.15\n"
                          "    rects1 = ax1.bar(x - width/2, yjsf_qcdata, width, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "', color=yjsfqc_COLOR)\n"
                          "    rects2 = ax1.bar(x + width/2, yjsf_qmdata, width, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "', color=yjsfqm_COLOR)\n"
                          "    ax1.set_title(\"应交税费期初期末对比\", pad=10" + ((etheme==etheme_ppt_dark)?", color='white'":"") + ")");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        vecAllChart.push_back("    ax1.set_ylabel('金额（万元）'" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")");
    else
        vecAllChart.push_back("    ax1.set_ylabel('金额（元）'" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")");
    vecAllChart.push_back("    ax1.set_xticks(x)\n"
                          "    ax1.set_xticklabels(yjsf_categories)\n"
                          "    ax1.legend(loc='upper right', bbox_to_anchor=(1, 1.15), ncol=1)\n"
                          "    def label_formatter(value):");
    if ((bYuan&&(qAbs(dyjsf_qc)>=100.0f||dyjsf_qc==0.0f)&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        vecAllChart.push_back("        return f'{value:.2f}万'");
    else
        vecAllChart.push_back("        return f'{value:.2f}元'");
    vecAllChart.push_back("    for rect in rects1 + rects2:\n"
                          "        height = rect.get_height()\n"
                          "        ax1.text(rect.get_x() + rect.get_width()/2., height + 0.0, label_formatter(height), ha='center', va='bottom', fontweight='bold', "
                          "color=\"" + strTextColor + "\")\n"
                          "    ax1.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax1.spines['top'].set_visible(False)\n"
                          "    ax1.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax1.tick_params(axis='x', colors='white')\n"
                              "    ax1.tick_params(axis='y', colors='white')\n"
                              "    ax1.spines['left'].set_color('white')\n"
                              "    ax1.spines['bottom'].set_color('white')");

    vecAllChart.push_back("    yjsf_cs_categories = [\"营业收入\", \"税金及附加\", \"所得税费用\"]");
    QString strDW;
    vecShowData.clear();
    vecShowData.push_back(cwbb.lrb.dyysr_sq);
    vecShowData.push_back(cwbb.lrb.dsjjfj_sq);
    vecShowData.push_back(cwbb.lrb.dsdsfy_sq);
    dDif = GetMaxMinDif(vecShowData);
    if (cwbb.lrb.bSQIsBNLJ)
    {
        if ((bYuan&&(qAbs(cwbb.lrb.dyysr_sq)>=100.0f||cwbb.lrb.dyysr_sq==0.0f)&&(qAbs(cwbb.lrb.dsjjfj_sq)>=100.0f||cwbb.lrb.dsjjfj_sq==0.0f)
             &&(qAbs(cwbb.lrb.dsdsfy_sq)>=100.0f||cwbb.lrb.dsdsfy_sq==0.0f)) || !bYuan)
        {
            strDW = "万";
            vecAllChart.push_back("    yjsf_cs_sqdata = [" + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dyysr_sq/10000.0f:cwbb.lrb.dyysr_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsjjfj_sq/10000.0f:cwbb.lrb.dsjjfj_sq) + ", "
                                  + CWTJ_Base::GetStrDouble(bYuan?cwbb.lrb.dsdsfy_sq/10000.0f:cwbb.lrb.dsdsfy_sq) + "]");
            dDif = bYuan?dDif/10000.0f:dDif;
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
        vecShowData.push_back(cwbb.lrb.dyysr_bq);
        vecShowData.push_back(cwbb.lrb.dsjjfj_bq);
        vecShowData.push_back(cwbb.lrb.dsdsfy_bq);
        dDif = GetMaxMinDif(vecShowData);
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
            dDif = bYuan?dDif/10000.0f:dDif;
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
    vecAllChart.push_back("    ax2 = fig.add_subplot(gs[0, 1])\n"
                          "    x2 = np.arange(len(yjsf_cs_categories))\n"
                          "    width2 = 0.35\n"
                          "    rects3 = ax2.bar(x2 - width2/2, yjsf_cs_sqdata, width2, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "', color=yjsf_cs_sq_COLOR)");
    if (!cwbb.lrb.bSQIsBNLJ)
        vecAllChart.push_back("    rects4 = ax2.bar(x2 + width2/2, yjsf_cs_bqdata, width2, label='" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "', color=yjsf_cs_bq_COLOR)");
    vecAllChart.push_back("    ax2.set_title(\"其他相关数据\", pad=10" + (QString)((etheme==etheme_ppt_dark)?", color='white'":"") + ")\n"
                          "    ax2.set_ylabel(\"金额(" + strDW + ")\")\n"
                          "    ax2.set_xticks(x2)\n"
                          "    ax2.set_xticklabels(yjsf_cs_categories)\n"
                          "    ax2.legend(loc='upper right', bbox_to_anchor=(1, 1.15), ncol=1)\n"
                          "    def format_y(value, _):\n"
                          "        return f'{value:,.2f}" + strDW + "'\n"
                          "    ax2.yaxis.set_major_formatter(FuncFormatter(format_y))\n"
                          "    for rect in rects3" + ((cwbb.lrb.bSQIsBNLJ)?"":" + rects4") + ":\n"
                          "        height = rect.get_height()\n"
                          "        ax2.text(rect.get_x() + rect.get_width()/2., height + 0.0, f'{height:,.2f}"
                          + strDW + "', ha='center', va='bottom', fontweight='bold', fontsize=9, color=\"" + strTextColor + "\")\n"
                          "    ax2.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                          "    ax2.spines['top'].set_visible(False)\n"
                          "    ax2.spines['right'].set_visible(False)");
    if (etheme == etheme_ppt_dark)
        vecAllChart.push_back("    ax2.set_ylabel('金额（" + strDW + "）', color='white')\n"
                              "    ax2.tick_params(axis='x', colors='white')\n"
                              "    ax2.tick_params(axis='y', colors='white')\n"
                              "    ax2.spines['left'].set_color('white')\n"
                              "    ax2.spines['bottom'].set_color('white')");
    vecAllChart.push_back("    plt.tight_layout()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "yjsf.png");
}

bool CWTJ_DC_SW_ppt::GenYJSF(CWBB &cwbb,
                             vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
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
        vecDeletePage.push_back(75);
        vecDeletePage.push_back(76);
        vecDeletePage.push_back(77);
        vecDeletePage.push_back(78);
        vecDeletePage.push_back(79);
        vecDeletePage.push_back(80);
        vecDeletePage.push_back(81);
        vecDeletePage.push_back(82);
        vecDeletePage.push_back(83);
        vecDeletePage.push_back(84);
        vecDeletePage.push_back(85);
        vecDeletePage.push_back(86);
        vecDeletePage.push_back(87);
        return true;
    }

    QString strSlideName = "slide75";
    vecAllLine.push_back("    slide75 = prs.slides[75]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    yjsf_png_path = os.path.join(\"" + strDir + "\", \"yjsf.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "yjsf_png_path", 78.0f, 310.0f, 410.0f));

    QString strTemp, strValue;
    if ((bYuan&&(qAbs(dyjsf_qm)>=100.0f||dyjsf_qm==0.0f)) || !bYuan)
        strValue = CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) + "万";
    else
        strValue = CWTJ_Base::GetLocaleDouble(dyjsf_qm) + "元";
    QString strBD, strBJ;
    if (dyjsf_qc != 0.0f)
    {
        if (dyjsf_qm > dyjsf_qc)
        {
            strBD = "↑" + CWTJ_Base::GetBFB(dyjsf_qm-dyjsf_qc, qAbs(dyjsf_qc));
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "上升";
        }
        else if (dyjsf_qm < dyjsf_qc)
        {
            strBD = "↓" + CWTJ_Base::GetBFB(dyjsf_qc-dyjsf_qm, qAbs(dyjsf_qc));
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "下降";
        }
        else
        {
            strBD = "···0%";
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "持平";
        }
    }
    else // 期初为0，那么期末是不可能为0的
    {
        if (dyjsf_qm > dyjsf_qc)
        {
            strBD = "↑" + strValue;
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "增长";
        }
        else if (dyjsf_qm < dyjsf_qc)
        {
            strBD = "↓" + QString(strValue).remove("-");
            strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "减少";
        }
    }
    vecAllLine.push_back("    replace_map_yjsfzb_yjsf = {\"1-1\": \"期末应交税费\", \"1-2\": \"￥" + strValue + "\", \"1-3\": \"" + strBD + "\", \"1-4\": \"" + strBJ + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_yjsfzb_yjsf"));

    if (cwbb.lrb.bSQIsBNLJ)
        strTemp = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName);
    else
        strTemp = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName);
    GetYJSF_Card(cwbb, 2, bYuan, dyysr, cwbb.lrb.dyysr_bq, cwbb.lrb.dyysr_sq, strTemp+"营业收入", "yysr", strSlideName, vecAllLine);
    GetYJSF_Card(cwbb, 3, bYuan, dsjjfj, cwbb.lrb.dsjjfj_bq, cwbb.lrb.dsjjfj_sq, "税金及附加", "sjjfj", strSlideName, vecAllLine);
    GetYJSF_Card(cwbb, 4, bYuan, dsdsfy, cwbb.lrb.dsdsfy_bq, cwbb.lrb.dsdsfy_sq, "所得税费用", "sdsfy", strSlideName, vecAllLine);

    SWTJ_ZB swtjzb;
    QStringList lstTitle, lstSubTitle;
    vector<QStringList> vecMS;
    if (swtjzb.GetYJSF_FXMS(cwbb, lstTitle, lstSubTitle, vecMS, ehy, eqylx, eqysx))
    {
        switch (lstTitle.count())
        {
        case 1:
            strSlideName = "slide76";
            vecDeletePage.push_back(77);
            vecDeletePage.push_back(78);
            vecAllLine.push_back("    slide76 = prs.slides[76]");
            break;
        case 2:
            strSlideName = "slide77";
            vecDeletePage.push_back(76);
            vecDeletePage.push_back(78);
            vecAllLine.push_back("    slide77 = prs.slides[77]");
            break;
        case 3:
            strSlideName = "slide78";
            vecDeletePage.push_back(76);
            vecDeletePage.push_back(77);
            vecAllLine.push_back("    slide78 = prs.slides[78]");
            break;
        default:
            vecDeletePage.push_back(76);
            vecDeletePage.push_back(77);
            vecDeletePage.push_back(78);
            break;
        }

        for (int i=0; i<lstTitle.count(); ++i)
        {
            QString strIndex;
            strIndex.sprintf("%d", i+1);
            QString strMS;
            for (int j=0; j<vecMS.at(i).size(); ++j)
            {
                QString strMSIndex;
                strMSIndex.sprintf("%d", j+1);
                strMS += strMSIndex + "）" + vecMS.at(i).at(j) + "\\n\\n";
            }
            if (strMS.right(4) == "\\n\\n")
                strMS = strMS.left(strMS.length()-4);
            vecAllLine.push_back("    replace_map_yjsf_" + strIndex + " = {\"" + strIndex + "-1\": \"" + lstTitle.at(i) + "\", \""
                                 + strIndex + "-2\": \"" + lstSubTitle.at(i) + "\", \"" + strIndex + "-3\": \"" + strMS + "\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_yjsf_" + strIndex));
        }
    }
    else
    {
        vecDeletePage.push_back(76);
        vecDeletePage.push_back(77);
        vecDeletePage.push_back(78);
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    strTemp = swtjzb.GetYJSF_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    CWTJ_Base_ppt::FXCL("replace_map_yjsf_zhfx", strTemp, efxdj, 79, vecAllLine, vecDeletePage);

    return true;
}

void CWTJ_DC_SW_ppt::GetYJSF_Card(CWBB &cwbb, int nIndex, bool bYuan, double dValue, double dbq, double dsq, QString strName, QString strZBName, QString strSlideName,
                                  vector<QString> &vecAllLine)
{
    QString strValue;
    if ((bYuan&&(qAbs(dValue)>=100.0f||dValue==0.0f)) || !bYuan)
        strValue = CWTJ_Base::GetLocaleDouble(bYuan?dValue/10000.0f:dValue) + "万";
    else
        strValue = CWTJ_Base::GetLocaleDouble(dValue) + "元";

    QString strBD, strBJ;
    if (!cwbb.lrb.bSQIsBNLJ) // 有上期本期对比情况
    {
        if (dsq != 0.0f)
        {
            if (dbq > dsq)
            {
                strBD = "↑" + CWTJ_Base::GetBFB(dbq-dsq, qAbs(dsq));
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "上升";
            }
            else if (dbq < dsq)
            {
                strBD = "↓" + CWTJ_Base::GetBFB(dsq-dbq, qAbs(dsq));
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "下降";
            }
            else
            {
                strBD = "···0%";
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "持平";
            }
        }
        else
        {
            if (dbq > dsq)
            {
                strBD = "↑" + strValue;
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "增长";
            }
            else if (dbq < dsq)
            {
                strBD = "↓" + QString(strValue).remove("-");
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "减少";
            }
            else
            {
                strBD = "···0";
                strBJ = "较" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "持平";
            }
        }
    }
    else // 没有上期本期对比，是本月、本年累计的情况
    {
        if ((bYuan&&(qAbs(dbq)>=100.0f||dbq==0.0f)) || !bYuan)
            strBD = CWTJ_Base::GetLocaleDouble(bYuan?dbq/10000.0f:dbq) + "万";
        else
            strBD = CWTJ_Base::GetLocaleDouble(dbq) + "元";
        strBJ = CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "金额";
    }

    QString strIndex;
    strIndex.sprintf("%d", nIndex);
    vecAllLine.push_back("    replace_map_yjsfzb_" + strZBName + " = {\"" + strIndex + "-1\": \"" + strName + "\", \"" + strIndex + "-2\": \"￥"
                         + strValue + "\", \"" + strIndex + "-3\": \"" + strBD + "\", \"" + strIndex + "-4\": \"" + strBJ + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_yjsfzb_" + strZBName));
}

bool CWTJ_DC_SW_ppt::GenLRCSPng(CWBB &cwbb, vector<QStringList>& vecTContent,
                                double& dqtsy, double& dtzsy, double& djcktqsy, double& dgyjzbdsy, double& dxyjzss, double& dzcjzss, double& dzcczsy,
                                QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    int nHaveValueCount = 0;
    QStringList lstLabels, lstSQBQName; // 自绘图形用的
    QString strTemp, strValue, strLine;
    bool bYuan = (cwbb.lrb.strDW=="元");
    QStringList lstTable;
    lstTable.append("科目名称");
    lstTable.append(cwbb.lrb.strSQName);
    lstTable.append(cwbb.lrb.strBQName);
    vecTContent.push_back(lstTable);
    double dTotalSQ  = 0.0f;
    double dTotalBQ  = 0.0f;

    QString strSQ, strBQ;
    vector<double> vecShowData;
    GetLRCS_Data(cwbb, "其他收益", bYuan, cwbb.lrb.dqtsy_sq, cwbb.lrb.dqtsy_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dqtsy);
    GetLRCS_Data(cwbb, "投资收益", bYuan, cwbb.lrb.dtzsy_sq, cwbb.lrb.dtzsy_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dtzsy);
    GetLRCS_Data(cwbb, "净敞口套期收益", bYuan, cwbb.lrb.djcktqsy_sq, cwbb.lrb.djcktqsy_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, djcktqsy);
    GetLRCS_Data(cwbb, "公允价值变动收益", bYuan, cwbb.lrb.dgyjzbdsy_sq, cwbb.lrb.dgyjzbdsy_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dgyjzbdsy);
    GetLRCS_Data(cwbb, "信用减值损失", bYuan, cwbb.lrb.dxyjzss_sq, cwbb.lrb.dxyjzss_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dxyjzss);
    GetLRCS_Data(cwbb, "资产减值损失", bYuan, cwbb.lrb.dzcjzss_sq, cwbb.lrb.dzcjzss_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dzcjzss);
    GetLRCS_Data(cwbb, "资产处置收益", bYuan, cwbb.lrb.dzcczsy_sq, cwbb.lrb.dzcczsy_bq, vecShowData, lstLabels, strSQ, strBQ, nHaveValueCount, vecTContent, dTotalSQ, dTotalBQ, dzcczsy);

    if (nHaveValueCount == 0)
        return true;

    if (strSQ.right(2) == ", ")
        strSQ = strSQ.left(strSQ.length()-2);
    if (strBQ.right(2) == ", ")
        strBQ = strBQ.left(strBQ.length()-2);
    lstTable.clear();
    lstTable.append("合计");
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dTotalSQ/10000.0f:dTotalSQ));
    lstTable.append(CWTJ_Base::GetLocaleDouble(bYuan?dTotalBQ/10000.0f:dTotalBQ));
    vecTContent.push_back(lstTable);

    vector<QString> vecAllChart;
    strLine = "    lrcs_categories = [";
    for (int i=0; i<lstLabels.count(); ++i)
    {
        strLine += "\"" + lstLabels.at(i) + "\", ";
    }
    strLine += "]";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("    lrcs_data_sq = [" + strSQ + "]");
    vecAllChart.push_back("    lrcs_data_bq = [" + strBQ + "]");
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4, etheme==etheme_ppt_dark);

    QString strTextColor;
    if (etheme == etheme_ppt_dark)
        strTextColor = "#d9d9d9";
    else
        strTextColor = "#1B2940";
    double dDif = GetMaxMinDif(vecShowData);
    QString strLineVSepQC, strLineVSepQM;
    strLineVSepQC.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/30.0f);
    strLineVSepQM.sprintf("%.2f", (bYuan?dDif/10000.0f:dDif)/15.0f);
    static int s_intTX_lrcs = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_lrcs;
    if (s_intTX_lrcs >= 2)
        s_intTX_lrcs = 0;
    if (nHaveValueCount < 3)
        s_intTX_lrcs = 0;
    switch (s_intTX_lrcs)
    {
    case 0: // 柱状图
        vecAllChart.push_back("    color_sq = \"" + strColor1 + "\"");
        vecAllChart.push_back("    color_bq = \"" + strColor2 + "\"");
        vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(7, 6))\n"
                              "    x = np.arange(len(lrcs_categories))\n"
                              "    width = 0.25");
        if (!cwbb.lrb.bSQIsBNLJ)
            vecAllChart.push_back("    rects1 = ax.bar(x - width/2, lrcs_data_sq, width, color=color_sq)\n"
                                  "    rects2 = ax.bar(x + width/2, lrcs_data_bq, width, color=color_bq)");
        else
            vecAllChart.push_back("    rects1 = ax.bar(x, lrcs_data_sq, width, color=color_sq)");
        vecAllChart.push_back("    ax.set_ylabel('金额（万元）')\n"
                              "    ax.set_title('', pad=20, loc='left')\n"
                              "    ax.set_xticks(x)\n"
                              "    ax.set_xticklabels(lrcs_categories)\n"
                              "    def autolabel(rects, label_prefix, x_offset=0):\n"
                              "        for rect in rects:\n"
                              "            height = rect.get_height()\n"
                              "            ax.annotate(f'{label_prefix}\\n{height:,.2f}万', xy=(rect.get_x() + rect.get_width() / 2, height), xytext=(x_offset, 0.0),\n"
                              "                        textcoords=\"offset points\", ha='center', va='bottom', fontsize=10, color=\"" + strTextColor + "\")\n"
                              "    autolabel(rects1, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "', "
                              + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"-15":"-1.5") + ")");
        if (!cwbb.lrb.bSQIsBNLJ)
            vecAllChart.push_back("    autolabel(rects2, '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "', "
                                  + (QString)(((bYuan?dDif/10000.0f:dDif)>=100.0f)?"15":"1.5") + ")");
        vecAllChart.push_back("    ax.grid(axis='y', linestyle='--', alpha=0.7, zorder=0)\n"
                              "    ax.spines['top'].set_visible(False)\n"
                              "    ax.spines['right'].set_visible(False)");
        if (etheme == etheme_ppt_dark)
            vecAllChart.push_back("    ax.set_ylabel('金额（万元）', color='white')\n"
                                  "    ax.tick_params(axis='x', colors='white')\n"
                                  "    ax.tick_params(axis='y', colors='white')\n"
                                  "    ax.spines['left'].set_color('white')\n"
                                  "    ax.spines['bottom'].set_color('white')");
        vecAllChart.push_back("    plt.tight_layout()");
        break;
    case 1: // 折线图
        vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(7, 6))\n"
                              "    x = np.arange(len(lrcs_categories))\n"
                              "    ax.plot(x, lrcs_data_sq, color=\"" + strColor3 + "\", linewidth=1.5, marker='o', markersize=8)");
        if (!cwbb.lrb.bSQIsBNLJ)
            vecAllChart.push_back("    ax.plot(x, lrcs_data_bq, color=\"" + strColor4 + "\", linewidth=1.5, marker='o', markersize=8)");
        vecAllChart.push_back("    for i, v in enumerate(lrcs_data_sq):\n"
                              "        ax.text(i-" + (QString)((vecTContent.size()>4)?"0.2":"0.05") + ", v+" + strLineVSepQC + ", f'"
                              + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                              + "\\n{v}万', ha='center', fontsize=10, color=\"" + strColor3 + "\")");

        if (!cwbb.lrb.bSQIsBNLJ)
            vecAllChart.push_back("    for i, v in enumerate(lrcs_data_bq):\n"
                                  "        ax.text(i+" + (QString)((vecTContent.size()>4)?"0.2":"0.05") + ", v-" + strLineVSepQM + ", f'"
                                  + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName)
                                  + "\\n{v}万', ha='center', fontsize=10, color=\"" + strColor4 + "\")");
        vecAllChart.push_back("    ax.set_title('', pad=20, fontsize=14)\n"
                              "    ax.set_ylabel('金额（万元）', fontsize=12)\n"
                              "    ax.set_xticks(x)\n"
                              "    ax.set_xticklabels(lrcs_categories)\n"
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
        break;
    default:
        break;
    }

    vecAllChart.push_back("    fig.canvas.draw()\n"
                          "    renderer = fig.canvas.get_renderer()\n"
                          "    n = len(lrcs_categories)\n"
                          "    from matplotlib.transforms import Bbox, ScaledTranslation\n"
                          "    series_count = len(ax.lines) if ax.lines else len(ax.containers)\n"
                          "    placed = {}\n"
                          "    for i in range(n):\n"
                          "        for period in range(series_count):\n"
                          "            label = ax.texts[period*n+i]\n"
                          "            box = label.get_window_extent(renderer)\n"
                          "            left = ax.bbox.x0\n"
                          "            right = ax.bbox.x1\n"
                          "            if box.width > right-left-6:\n"
                          "                raise ValueError('profit amount label exceeds group column')\n"
                          "            x0 = box.x0\n"
                          "            x0 = max(left+3, min(x0, right-3-box.width))\n"
                          "            wanted = max(ax.bbox.y0+3, min(box.y0, fig.bbox.y1-10-box.height))\n"
                          "            obstacles = list(placed.values())\n"
                          "            if ax.lines:\n"
                          "                from matplotlib.transforms import Bbox\n"
                          "                for line in ax.lines[:2]:\n"
                          "                    for subject in range(n):\n"
                          "                        px, py = ax.transData.transform((subject, line.get_ydata()[subject]))\n"
                          "                        obstacles.append(Bbox.from_bounds(px-7, py-7, 14, 14))\n"
                          "                    for segment in range(n-1):\n"
                          "                        ax0, ay0 = ax.transData.transform((segment, line.get_ydata()[segment]))\n"
                          "                        bx0, by0 = ax.transData.transform((segment+1, line.get_ydata()[segment+1]))\n"
                          "                        left_x, right_x = max(ax0, x0-2), min(bx0, x0+box.width+2)\n"
                          "                        if right_x <= left_x:\n"
                          "                            continue\n"
                          "                        y1 = ay0+(by0-ay0)*(left_x-ax0)/(bx0-ax0)\n"
                          "                        y2 = ay0+(by0-ay0)*(right_x-ax0)/(bx0-ax0)\n"
                          "                        obstacles.append(Bbox.from_bounds(left_x, min(y1,y2)-3, right_x-left_x, abs(y2-y1)+6))\n"
                          "            candidates = [wanted]\n"
                          "            for obstacle in obstacles:\n"
                          "                candidates.extend((obstacle.y1+4, obstacle.y0-4-box.height))\n"
                          "            valid = []\n"
                          "            for bottom in candidates:\n"
                          "                if bottom < ax.bbox.y0+3-1e-7 or bottom+box.height > fig.bbox.y1-10+1e-7:\n"
                          "                    continue\n"
                          "                if any(x0 < obstacle.x1+2 and x0+box.width > obstacle.x0-2 and bottom < obstacle.y1+2 and bottom+box.height > obstacle.y0-2 for obstacle in obstacles):\n"
                          "                    continue\n"
                          "                valid.append(bottom)\n"
                          "            if not valid:\n"
                          "                raise ValueError('profit amount labels have insufficient spacing')\n"
                          "            y0 = min(valid, key=lambda value: (abs(value-wanted), -value))\n"
                          "            dx, dy = x0-box.x0, y0-box.y0\n"
                          "            if ax.lines:\n"
                          "                label.set_transform(label.get_transform()+ScaledTranslation(dx/fig.dpi, dy/fig.dpi, fig.dpi_scale_trans))\n"
                          "            else:\n"
                          "                x, y = label.get_position()\n"
                          "                label.set_position((x+dx*72/fig.dpi, y+dy*72/fig.dpi))\n"
                          "            placed[period*n+i] = box.translated(dx, dy)\n");
    for (QString& line:vecAllChart)
        line.replace("ax.set_xticklabels(lrcs_categories)","ax.set_xticklabels(['\\n'.join(name[i:i+5] for i in range(0,len(name),5)) for name in lrcs_categories])");

    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "lrcs.png");
}

void CWTJ_DC_SW_ppt::GetLRCS_Data(CWBB &cwbb, QString strName, bool bYuan, double dsq, double dbq, vector<double>& vecShowData,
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

            vecShowData.push_back(dsq);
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

            vecShowData.push_back(dsq);
            vecShowData.push_back(dbq);
        }
    }
}

bool CWTJ_DC_SW_ppt::GenLRCS(CWBB &cwbb, vector<QStringList> &vecTContent,
                             double& dqtsy, double& dtzsy, double& djcktqsy, double& dgyjzbdsy, double& dxyjzss, double& dzcjzss, double& dzcczsy,
                             vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                             ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    if (vecTContent.size() < 2)
    {
        vecDeletePage.push_back(88);
        vecDeletePage.push_back(89);
        vecDeletePage.push_back(90);
        vecDeletePage.push_back(91);
        vecDeletePage.push_back(92);
        vecDeletePage.push_back(93);
        vecDeletePage.push_back(94);
        vecDeletePage.push_back(95);
        vecDeletePage.push_back(96);
        vecDeletePage.push_back(97);
        vecDeletePage.push_back(98);
        vecDeletePage.push_back(99);
        vecDeletePage.push_back(100);
        return true;
    }

    if (vecTContent.at(0).count() != 3)
    {
        strError = "利润收益指标分析数据错误1";
        return false;
    }

    QString strSlideName = "slide88";
    vecAllLine.push_back("    slide88 = prs.slides[88]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    lrcs_png_path = os.path.join(\"" + strDir + "\", \"lrcs.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "lrcs_png_path", 47.0f, 178.0f, 520.0f));

    QString strTemp;
    QString strLine = "    lrcs_table_zb_data = [";
    for (int i=1; i<vecTContent.size(); ++i)
    {
        QStringList lst = vecTContent.at(i);
        strTemp = "[";
        for (int j=0; j<lst.count(); ++j)
        {
            strTemp += "\"" + lst.at(j) + "\", ";
        }
        if (strTemp.right(2) == ", ")
            strTemp = strTemp.left(strTemp.length()-2);
        strTemp += "], ";

        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, 88, lrcs_table_zb_data, contain_punctuation=True)");

    vecAllLine.push_back("    defaultcolor_lrcszb = RGBColor(255, 255, 255)");
    strLine = "    table_cell_lrcszb1 = ";
    strTemp = vecTContent.at(0).at(1);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 88, 0, 0, 1, table_cell_lrcszb1, defaultcolor_lrcszb)");
    strLine = "    table_cell_lrcszb2 = ";
    strTemp = vecTContent.at(0).at(2);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 88, 0, 0, 2, table_cell_lrcszb2, defaultcolor_lrcszb)");

    if (vecTContent.size() > 8)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=88, new_height_inches=0.5)");
    else if (vecTContent.size() > 7)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=88, new_height_inches=0.6)");
    else if (vecTContent.size() > 6)
        vecAllLine.push_back("    adjust_table_row_heights(prs=prs, page_index=88, new_height_inches=0.7)");

    vecTContent.clear();
    QStringList lstTable;
    bool bYuan = (cwbb.lrb.strDW=="元");
    if (dqtsy != 0.0f)
        GetLRCS_XM(cwbb, "其他收益", bYuan, cwbb.lrb.dqtsy_bq, cwbb.lrb.dqtsy_sq, vecTContent, ehy, etheme, eqylx, eqysx);
    if (dtzsy != 0.0f)
        GetLRCS_XM(cwbb, "投资收益", bYuan, cwbb.lrb.dtzsy_bq, cwbb.lrb.dtzsy_sq, vecTContent, ehy, etheme, eqylx, eqysx);
    if (djcktqsy != 0.0f)
        GetLRCS_XM(cwbb, "净敞口套期收益", bYuan, cwbb.lrb.djcktqsy_bq, cwbb.lrb.djcktqsy_sq, vecTContent, ehy, etheme, eqylx, eqysx);
    if (dgyjzbdsy != 0.0f)
        GetLRCS_XM(cwbb, "公允价值变动收益", bYuan, cwbb.lrb.dgyjzbdsy_bq, cwbb.lrb.dgyjzbdsy_sq, vecTContent, ehy, etheme, eqylx, eqysx);
    if (dxyjzss != 0.0f)
        GetLRCS_XM(cwbb, "信用减值损失", bYuan, cwbb.lrb.dxyjzss_bq, cwbb.lrb.dxyjzss_sq, vecTContent, ehy, etheme, eqylx, eqysx);
    if (dzcjzss != 0.0f)
        GetLRCS_XM(cwbb, "资产减值损失", bYuan, cwbb.lrb.dzcjzss_bq, cwbb.lrb.dzcjzss_sq, vecTContent, ehy, etheme, eqylx, eqysx);
    if (dzcczsy != 0.0f)
        GetLRCS_XM(cwbb, "资产处置收益", bYuan, cwbb.lrb.dzcczsy_bq, cwbb.lrb.dzcczsy_sq, vecTContent, ehy, etheme, eqylx, eqysx);

    int nTable1Count = 3;
    if (vecTContent.size() <= 3)
        nTable1Count = vecTContent.size();

    strLine = "    lrcs_table1_data = [";
    for (int i=0; i<nTable1Count; ++i)
    {
        lstTable = vecTContent.at(i);
        strTemp = "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(4) + "\"], ";
        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "]";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    insert_table_data(prs, 89, lrcs_table1_data, contain_punctuation=True)");

    strLine = "    table1_cell_lrcsfx1 = ";
    strTemp = (cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strSQName:cwbb.lrb.strBQName);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 89, 0, 0, 1, table1_cell_lrcsfx1, defaultcolor_lrcszb)");
    strLine = "    table1_cell_lrcsfx2 = ";
    strTemp = (cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strBQName:cwbb.lrb.strSQName);
    strTemp = "\"" + strTemp + "\"";
    strLine += strTemp;
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("    replace_table_cell_text(prs, 89, 0, 0, 2, table1_cell_lrcsfx2, defaultcolor_lrcszb)");

    if (vecTContent.size() > nTable1Count)
    {
        int nTable2Count = 3;
        if (vecTContent.size()-nTable1Count <= 3)
            nTable2Count = vecTContent.size()-nTable1Count;
        strLine = "    lrcs_table2_data = [";
        for (int i=nTable1Count; i<nTable1Count+nTable2Count; ++i)
        {
            lstTable = vecTContent.at(i);
            strTemp = "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(4) + "\"], ";
            strLine += strTemp;
        }
        if (strLine.right(2) == ", ")
            strLine = strLine.left(strLine.length()-2);
        strLine += "]";
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    insert_table_data(prs, 90, lrcs_table2_data, contain_punctuation=True)");

        strLine = "    table2_cell_lrcsfx1 = ";
        strTemp = (cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strSQName:cwbb.lrb.strBQName);
        strTemp = "\"" + strTemp + "\"";
        strLine += strTemp;
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    replace_table_cell_text(prs, 90, 0, 0, 1, table2_cell_lrcsfx1, defaultcolor_lrcszb)");
        strLine = "    table2_cell_lrcsfx2 = ";
        strTemp = (cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strBQName:cwbb.lrb.strSQName);
        strTemp = "\"" + strTemp + "\"";
        strLine += strTemp;
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("    replace_table_cell_text(prs, 90, 0, 0, 2, table2_cell_lrcsfx2, defaultcolor_lrcszb)");

        if (vecTContent.size() > nTable1Count+nTable2Count)
        {
            int nTable3Count = 3;
            if (vecTContent.size()-nTable1Count-nTable2Count <= 3)
                nTable3Count = vecTContent.size()-nTable1Count-nTable2Count;
            strLine = "    lrcs_table3_data = [";
            for (int i=nTable1Count+nTable2Count; i<nTable1Count+nTable2Count+nTable3Count; ++i)
            {
                lstTable = vecTContent.at(i);
                strTemp = "[\"" + lstTable.at(0) + "\", \"" + lstTable.at(1) + "\", \"" + lstTable.at(2) + "\", \"" + lstTable.at(3) + "\", \"" + lstTable.at(4) + "\"], ";
                strLine += strTemp;
            }
            if (strLine.right(2) == ", ")
                strLine = strLine.left(strLine.length()-2);
            strLine += "]";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("    insert_table_data(prs, 91, lrcs_table3_data, contain_punctuation=True)");

            strLine = "    table3_cell_lrcsfx1 = ";
            strTemp = (cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strSQName:cwbb.lrb.strBQName);
            strTemp = "\"" + strTemp + "\"";
            strLine += strTemp;
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("    replace_table_cell_text(prs, 91, 0, 0, 1, table3_cell_lrcsfx1, defaultcolor_lrcszb)");
            strLine = "    table3_cell_lrcsfx2 = ";
            strTemp = (cwbb.lrb.bSQIsBNLJ?cwbb.lrb.strBQName:cwbb.lrb.strSQName);
            strTemp = "\"" + strTemp + "\"";
            strLine += strTemp;
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("    replace_table_cell_text(prs, 91, 0, 0, 2, table3_cell_lrcsfx2, defaultcolor_lrcszb)");
        }
        else
            vecDeletePage.push_back(91);
    }
    else
    {
        vecDeletePage.push_back(90);
        vecDeletePage.push_back(91);
    }

    ENUM_SW_FXDJ efxdj = efx_nofx;
    SWTJ_ZB swtjzb;
    strTemp = swtjzb.GetLRCS_ZHFX(cwbb, efxdj, ehy, eqylx, eqysx);
    CWTJ_Base_ppt::FXCL("replace_map_lrcs_zhfx", strTemp, efxdj, 92, vecAllLine, vecDeletePage);

    return true;
}

void CWTJ_DC_SW_ppt::GetLRCS_XM(CWBB &cwbb, QString strName, bool bYuan, double dbq, double dsq, vector<QStringList>& vecTContent,
                                ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx)
{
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

    QStringList lstTable;
    lstTable.append(strName);
    lstTable.append(strValue1);
    lstTable.append(strValue2);

    QString strFX, strYD;
    for (int i=0; i<lstFX.count(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", i+1);
        strFX += strIndex + "）" + lstFX.at(i) + "\\n";
    }
    if (strFX.right(2) == "\\n")
        strFX = strFX.left(strFX.length()-2);
    lstTable.append(strFX);

    for (int i=0; i<lstYD.count(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", i+1);
        strYD += strIndex + "）" + lstYD.at(i) + "\\n";
    }
    if (strYD.right(2) == "\\n")
        strYD = strYD.left(strYD.length()-2);
    lstTable.append(strYD);

    vecTContent.push_back(lstTable);
}

bool CWTJ_DC_SW_ppt::GenEnding_FSPng(CWBB &cwbb, SWFX_RESULT &swfxresult,
                                     QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    SWTJ_ZB swtjzb;
    //swtjzb.GetZHFXZB(cwbb, swfxresult, ehy, eqylx, eqysx, edq);
    QString strFS;
    strFS.sprintf("%d", swfxresult.nfs);
    QString strPngPath = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/" + "fs.png";
    strPngPath.replace("/", "\\\\");
    QString strAngle;
    strAngle.sprintf("%.2f", ((double)swfxresult.nfs)/100.0f*180.0f);
    QString strColor;
    if (swfxresult.nfs < 60)
        strColor = "#d64f1a";
    else if (swfxresult.nfs < 80)
        strColor = "#dac90c";
    else
        strColor = "#60a713";

    vector<QString> vecAllChart;
    vecAllChart.push_back("import os\n"
                          "import sys\n"
                          "import matplotlib\n"
                          "from matplotlib import cm\n"
                          "from matplotlib import pyplot as plt\n"
                          "import numpy as np\n"
                          "from matplotlib.patches import Circle, Wedge, Rectangle\n"
                          "matplotlib.rcParams[\"font.family\"] = [\"Microsoft YaHei\", \"SimHei\"]\n"
                          "\n"
                          "def degree_range(n):\n"
                          "    start = np.linspace(0, 180, n+1, endpoint=True)[0:-1]\n"
                          "    end = np.linspace(0, 180, n+1, endpoint=True)[1::]\n"
                          "    mid_points = start + ((end - start) / 2.)\n"
                          "    return np.c_[start, end], mid_points\n"
                          "\n"
                          "def rot_text(ang):\n"
                          "    rotation = np.degrees(np.radians(ang) * np.pi / np.pi - np.radians(90))\n"
                          "    return rotation\n"
                          "\n"
                          "def gauge(labels=['LOW','MEDIUM','HIGH','VERY HIGH','EXTREME'],\n"
                          "          colors='jet_r', arrow=1, arrow_angle=None, title='', fname=False):\n"
                          "    N = len(labels)\n"
                          "    if arrow_angle is None and arrow > N:\n"
                          "        return False\n"
                          "\n"
                          "    if isinstance(colors, str):\n"
                          "        cmap = cm.get_cmap(colors, N)\n"
                          "        cmap = cmap(np.arange(N))\n"
                          "        colors = cmap[::-1,:].tolist()\n"
                          "    if isinstance(colors, list):\n"
                          "        if len(colors) == N:\n"
                          "            colors = colors[::-1]\n"
                          "        else:\n"
                          "            return False\n"
                          "\n"
                          "    fig, ax = plt.subplots(facecolor='none')\n"
                          "    ang_range, mid_points = degree_range(N)\n"
                          "    labels = labels[::-1]\n"
                          "\n"
                          "    patches = []\n"
                          "    for ang, c in zip(ang_range, colors):\n"
                          "        patches.append(Wedge((0.,0.), .4, *ang, width=0.10, facecolor=c, lw=2, alpha=1.0))\n"
                          "    [ax.add_patch(p) for p in patches]\n"
                          "\n"
                          "    for mid, lab in zip(mid_points, labels):\n"
                          "        ax.text(0.35 * np.cos(np.radians(mid)), 0.35 * np.sin(np.radians(mid)), lab,\n"
                          "            horizontalalignment='center', verticalalignment='center', fontsize=14, fontweight='bold', rotation=rot_text(mid))\n"
                          "\n"
                          "    ax.text(0, -0.05, title, horizontalalignment='center', verticalalignment='center', fontsize=22, fontweight='bold')\n"
                          "\n"
                          "    if arrow_angle is not None:\n"
                          "        if not (0 <= arrow_angle <= 180):\n"
                          "            return False\n"
                          "        pos = arrow_angle\n"
                          "    else:\n"
                          "        pos = mid_points[abs(arrow - N)]\n"
                          "\n"
                          "    ax.arrow(0, 0, 0.225 * np.cos(np.radians(pos)), 0.225 * np.sin(np.radians(pos)), width=0.02, head_width=0.07, head_length=0.07, "
                          "fc='" + strColor + "', ec='" + strColor + "')\n"
                          "    ax.add_patch(Circle((0, 0), radius=0.02, facecolor='" + strColor + "'))\n"
                          "    ax.add_patch(Circle((0, 0), radius=0.01, facecolor='w', zorder=11))\n"
                          "\n"
                          "    ax.set_frame_on(False)\n"
                          "    ax.axes.set_xticks([])\n"
                          "    ax.axes.set_yticks([])\n"
                          "    ax.axis('equal')\n"
                          "    plt.tight_layout()\n"
                          "\n"
                          "    if fname:\n"
                          "        fig.savefig(fname, dpi=100, transparent=True)\n"
                          "    else:\n"
                          "        plt.show()\n"
                          "\n"
                          "def generate_png():\n"
                          "    labels = ['0-20', '20-40', '40-60', '60-80', '80-100']\n"
                          "    colors = ['#d64f1a', '#d64f1a', '#d64f1a', '#dac90c', '#60a713']\n"
                          "    title = '" + strFS + "分'\n"
                          "    gauge(labels, colors, arrow_angle=180-" + strAngle + ", title=title, fname=\"" + strPngPath + "\")\n"
                          "\n"
                          "if __name__ == \"__main__\":\n"
                          "    generate_png()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "fs.png", true);
}

bool CWTJ_DC_SW_ppt::GenEnding_RadarPng(CWBB &cwbb, SWFX_RESULT &swfxresult,
                                        QString &strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    vector<QString> vecAllChart;

    QString strCount  = "6";
    QString strLabels = "    labels = [";
    QString strValue  = "    values = [";
    strLabels += "\"税负率\", ";
    strValue += CWTJ_Base::GetStrDouble(swfxresult.sflzb.dfs*10.0f) + ", ";
    strLabels += "\"往来款\", ";
    strValue += CWTJ_Base::GetStrDouble(swfxresult.wl.dfs*10.0f) + ", ";
    strLabels += "\"成本费用\", ";
    strValue += CWTJ_Base::GetStrDouble(swfxresult.srcbfy.dfs*10.0f) + ", ";
    strLabels += "\"所有者权益\", ";
    strValue += CWTJ_Base::GetStrDouble(swfxresult.syzqy.dfs*10.0f) + ", ";
    strLabels += "\"资产\", ";
    strValue += CWTJ_Base::GetStrDouble(swfxresult.zc.dfs*10.0f) + ", ";
    strLabels += "\"应交税费\"";
    strValue += CWTJ_Base::GetStrDouble(swfxresult.yjsf.dfs*10.0f);
    if (swfxresult.lrsyzb.bHaveValue)
    {
        strCount = "7";
        strLabels += ", \"利润收益指标\"";
        strValue += ", " + CWTJ_Base::GetStrDouble(swfxresult.lrsyzb.dfs*10.0f);
    }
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
    vecAllChart.push_back("    max_values = [10] * " + strCount + "\n"
                          "    num_vars = len(labels)\n"
                          "    angles = np.linspace(0, 2 * np.pi, num_vars, endpoint=False).tolist()\n"
                          "    values_closed = np.concatenate((values, [values[0]]))\n"
                          "    angles_closed = angles + [angles[0]]");
    vecAllChart.push_back("    fig, ax = plt.subplots(figsize=(6, 5), subplot_kw=dict(polar=True))");
    vecAllChart.push_back("    ax.fill(angles_closed, values_closed, color='" + strColor1 + "', alpha=0.5)\n"
                          "    ax.plot(angles_closed, values_closed, color='" + strColor1 + "', linewidth=1.5)\n"
                          "    ax.set_ylim(0, max(max_values) + 0.5)\n"
                          "    ax.set_yticklabels([])\n"
                          "    ax.set_xticks(angles)\n"
                          "    ax.set_xticklabels(labels, color='" + strTextColor + "', fontsize=10)\n"
                          "    ax.grid(True, color='#f0f0f0', linestyle='-', alpha=0.5)\n"
                          "    ax.spines['polar'].set_color('#c7c7c7')\n"
                          "    ax.spines['polar'].set_alpha(0.5)\n"
                          "    ax.spines['polar'].set_linewidth(1)\n"
                          "    for angle, value in zip(angles, values):\n"
                          "        ax.text(angle, max(2.0, value + 0.3), f'{value}', ha='center', va='center', fontsize=12, color=\"" + strTextColor + "\")\n"
                          "    plt.tight_layout()");
    return CWTJ_Base_ppt::GenMatlibPngPython(vecAllChart, strError, "radar.png");
}

bool CWTJ_DC_SW_ppt::GenEnding1(CWBB &cwbb, SWFX_RESULT &swfxresult,
                                vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                                ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    QString strSlideName = "slide101";
    vecAllLine.push_back("    slide101 = prs.slides[101]");
    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    fs_png_path = os.path.join(\"" + strDir + "\", \"fs.png\")");
    vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "fs_png_path", 95.0f, -16.0f, 260.0f));

    QString strFS;
    strFS.sprintf("%d分", swfxresult.nfs);
    vecAllLine.push_back("    replace_map_ending_fs = {\"score\": \"" + strFS + "\", \"status\": \"" + swfxresult.strFSTitle + "\", \"comment\": \"" + swfxresult.strFSMS + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_ending_fs"));

    QString strTemp;
    QString strLine = "    replace_map_ending_weak = {";
    for (int i=0; i<swfxresult.vecWeak.size(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", i+1);
        strTemp = "\"A" + strIndex + "-1\": \"" + swfxresult.vecWeak.at(i).strTitle + "\", \"A" + strIndex + "-2\": \"" + swfxresult.vecWeak.at(i).strMS + "。\", ";
        strLine += strTemp;
    }
    for (int i=0; i<4-swfxresult.vecWeak.size(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", swfxresult.vecWeak.size()+1+i);
        strTemp = "\"A" + strIndex + "-1\": \" \", \"A" + strIndex + "-2\": \" \", ";
        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "}";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_ending_weak"));

    strLine = "    replace_map_ending_adv = {";
    for (int i=0; i<swfxresult.vecAdv.size(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", i+1);
        strTemp = "\"B" + strIndex + "-1\": \"" + swfxresult.vecAdv.at(i).strTitle + "\", \"B" + strIndex + "-2\": \"" + swfxresult.vecAdv.at(i).strMS + "。\", ";
        strLine += strTemp;
    }
    for (int i=0; i<4-swfxresult.vecAdv.size(); ++i)
    {
        QString strIndex;
        strIndex.sprintf("%d", swfxresult.vecAdv.size()+1+i);
        strTemp = "\"B" + strIndex + "-1\": \" \", \"B" + strIndex + "-2\": \" \", ";
        strLine += strTemp;
    }
    if (strLine.right(2) == ", ")
        strLine = strLine.left(strLine.length()-2);
    strLine += "}";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_ending_adv"));

    return true;
}

bool CWTJ_DC_SW_ppt::GenEnding2(CWBB &cwbb, SWFX_RESULT &swfxresult,
                                vector<QString> &vecAllLine, vector<int> &vecDeletePage, QString &strError,
                                ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq)
{
    QString strSlideName, strSlide;
    if (swfxresult.lrsyzb.bHaveValue)
    {
        strSlideName = "slide103";
        strSlide     = "103";
        vecAllLine.push_back("    slide103 = prs.slides[103]");
        vecDeletePage.push_back(102);
    }
    else
    {
        strSlideName = "slide102";
        strSlide     = "102";
        vecAllLine.push_back("    slide102 = prs.slides[102]");
        vecDeletePage.push_back(103);
    }

    QString strDir = LegacyPptRuntime::ApplicationDirectory() + "/report/pic/";
    strDir.replace("/", "\\\\");
    vecAllLine.push_back("    radar_png_path = os.path.join(\"" + strDir + "\", \"radar.png\")");
    if (swfxresult.lrsyzb.bHaveValue)
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "radar_png_path", 45.0f, 210.0f, 480.0f));
    else
        vecAllLine.push_back(CWTJ_Base_ppt::InsertPng(strSlideName, "radar_png_path", 45.0f, 220.0f, 430.0f));

    int nIndex = 0;
    GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.sflzb.dfs, swfxresult.sflzb.dqz, vecAllLine, etheme);
    GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.wl.dfs, swfxresult.wl.dqz, vecAllLine, etheme);
    GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.srcbfy.dfs, swfxresult.srcbfy.dqz, vecAllLine, etheme);
    GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.syzqy.dfs, swfxresult.syzqy.dqz, vecAllLine, etheme);
    GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.zc.dfs, swfxresult.zc.dqz, vecAllLine, etheme);
    GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.yjsf.dfs, swfxresult.yjsf.dqz, vecAllLine, etheme);
    if (swfxresult.lrsyzb.bHaveValue)
        GetEnding_ZB(nIndex, strSlideName, strSlide, swfxresult.lrsyzb.dfs, swfxresult.lrsyzb.dqz, vecAllLine, etheme);

    return true;
}

void CWTJ_DC_SW_ppt::GetEnding_ZB(int &nIndex, QString strSlideName, QString strSlide, double dfs, double dqz, vector<QString> &vecAllLine, ENUM_Report_Theme etheme)
{
    QString strIndex;
    strIndex.sprintf("%d", nIndex+1);
    QString strFS;
    strFS.sprintf("%.2f", dfs*10.0f);
    CutDoubleStringTailZero(strFS);
    strFS += "/10";
    QString strQZ;
    strQZ.sprintf("%.2f", dqz/10.0f*100.0f);
    CutDoubleStringTailZero(strQZ);
    strQZ += "%";
    QString strWidth = GetCutZeroDouble(dfs/1.0f*6.66f);

    vecAllLine.push_back("    replace_map_ending_zb" + strIndex + " = {\"" + strIndex + "-1\": \"得分：" + strFS + "\", \"" + strIndex + "-2\": \"权重：" + strQZ + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText(strSlideName, "replace_map_ending_zb" + strIndex));
    strIndex.sprintf("%d", 3*(nIndex+1));
    vecAllLine.push_back("    modify_rounded_rectangle_length(prs, " + strSlide + ", " + strIndex + ", " + strWidth + ")");

    ++nIndex;
}

bool CWTJ_DC_SW_ppt::GenLRB(CWBB &cwbb, QString strSlide, vector<QString> &vecAllLine, QString &strError, ENUM_Report_Theme etheme)
{
    vecAllLine.push_back("    slide" + strSlide + " = prs.slides[" + strSlide + "]");
    vecAllLine.push_back("    replace_map" + strSlide + " = {\"元\": \"" + cwbb.lrb.strDW + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strSlide + "", "replace_map" + strSlide + ""));

    if (etheme == etheme_ppt_dark)
        vecAllLine.push_back("    defaultcolor_lrb = RGBColor(189, 215, 238)");
    else
        vecAllLine.push_back("    defaultcolor_lrb = RGBColor(0, 112, 192)");
    vecAllLine.push_back("    table_cell_sq = \"" + cwbb.lrb.strSQName + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_bq = \"" + cwbb.lrb.strBQName + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_yysr_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 1, 1, table_cell_yysr_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_yysr_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyysr_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 1, 2, table_cell_yysr_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_yycb_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 2, 1, table_cell_yycb_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_yycb_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyycb_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 2, 2, table_cell_yycb_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_xsfy_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dxsfy_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 3, 1, table_cell_xsfy_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_xsfy_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dxsfy_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 3, 2, table_cell_xsfy_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_glfy_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dglfy_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 4, 1, table_cell_glfy_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_glfy_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dglfy_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 4, 2, table_cell_glfy_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_cwfy_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dcwfy_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 5, 1, table_cell_cwfy_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_cwfy_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dcwfy_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 5, 2, table_cell_cwfy_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_yffy_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyffy_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 6, 1, table_cell_yffy_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_yffy_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyffy_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 6, 2, table_cell_yffy_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_sjjfj_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsjjfj_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 7, 1, table_cell_sjjfj_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_sjjfj_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsjjfj_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 7, 2, table_cell_sjjfj_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_yylr_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 8, 1, table_cell_yylr_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_yylr_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyylr_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 8, 2, table_cell_yylr_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_yywsr_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywsr_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 9, 1, table_cell_yywsr_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_yywsr_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywsr_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 9, 2, table_cell_yywsr_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_yywzc_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywzc_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 10, 1, table_cell_yywzc_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_yywzc_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dyywzc_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 10, 2, table_cell_yywzc_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_lrze_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 11, 1, table_cell_lrze_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_lrze_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dlrze_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 11, 2, table_cell_lrze_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_sdsfy_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsdsfy_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 12, 1, table_cell_sdsfy_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_sdsfy_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.dsdsfy_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 12, 2, table_cell_sdsfy_bq, defaultcolor_lrb)");

    vecAllLine.push_back("    table_cell_jlr_sq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_sq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 13, 1, table_cell_jlr_sq, defaultcolor_lrb)");
    vecAllLine.push_back("    table_cell_jlr_bq = \"" + CWTJ_Base::GetLocaleDouble(cwbb.lrb.djlr_bq) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 13, 2, table_cell_jlr_bq, defaultcolor_lrb)");

    return true;
}

bool CWTJ_DC_SW_ppt::GenZCFZB(CWBB &cwbb, QString strSlide, vector<QString> &vecAllLine, QString &strError, ENUM_Report_Theme etheme)
{
    vecAllLine.push_back("    slide" + strSlide + " = prs.slides[" + strSlide + "]");
    vecAllLine.push_back("    replace_map" + strSlide + " = {\"元\": \"" + cwbb.zcfzb.strDW + "\"}");
    vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strSlide + "", "replace_map" + strSlide + ""));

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
    double ddqjk_qm   = cwbb.zcfzb.GetValue("短期借款", false);
    double ddqjk_qc   = cwbb.zcfzb.GetValue("短期借款", true);
    double dqtysk_qc  = cwbb.zcfzb.GetValue("其他应收款", true);
    double dqtysk_qm  = cwbb.zcfzb.GetValue("其他应收款", false);
    double dqtyfk_qc  = cwbb.zcfzb.GetValue("其他应付款", true);
    double dqtyfk_qm  = cwbb.zcfzb.GetValue("其他应付款", false);
    double djyxjrzc_qc = cwbb.zcfzb.GetValue("交易性金融资产", true);
    double djyxjrzc_qm = cwbb.zcfzb.GetValue("交易性金融资产", false);
    if (djyxjrzc_qc == 0.0f)
        djyxjrzc_qc = cwbb.zcfzb.GetValue("以公允价值计量且其变动计入当期损益的金融资产", true);
    if (djyxjrzc_qm == 0.0f)
        djyxjrzc_qm = cwbb.zcfzb.GetValue("以公允价值计量且其变动计入当期损益的金融资产", false);
    double dyingfzk_qc = cwbb.zcfzb.GetValue("应付账款", true);
    double dyingfzk_qm = cwbb.zcfzb.GetValue("应付账款", false);
    double dyuszk_qm   = cwbb.zcfzb.GetValue("预收账款", false);
    if (dyuszk_qm == 0.0f)
        dyuszk_qm = cwbb.zcfzb.GetValue("预收款项", false);
    double dyuszk_qc   = cwbb.zcfzb.GetValue("预收账款", true);
    if (dyuszk_qc == 0.0f)
        dyuszk_qc = cwbb.zcfzb.GetValue("预收款项", true);
    double dhbzj_qc = cwbb.zcfzb.GetValue("货币资金", true);
    double dhbzj_qm = cwbb.zcfzb.GetValue("货币资金", false);
    double dyfzgxc_qc = cwbb.zcfzb.GetValue("应付职工薪酬", true);
    if (dyfzgxc_qc == 0.0f)
        dyfzgxc_qc = cwbb.zcfzb.GetValue("应付工资", true);
    double dyfzgxc_qm = cwbb.zcfzb.GetValue("应付职工薪酬", false);
    if (dyfzgxc_qm == 0.0f)
        dyfzgxc_qm = cwbb.zcfzb.GetValue("应付工资", false);
    double dyjsf_qc = cwbb.zcfzb.GetValue("应交税费", true);
    if (dyjsf_qc == 0.0f)
        dyjsf_qc = cwbb.zcfzb.GetValue("应交税金", true);
    double dyjsf_qm = cwbb.zcfzb.GetValue("应交税费", false);
    if (dyjsf_qm == 0.0f)
        dyjsf_qm = cwbb.zcfzb.GetValue("应交税金", false);
    double dwxzc_qc   = cwbb.zcfzb.GetValue("无形资产", true);
    double dwxzc_qm   = cwbb.zcfzb.GetValue("无形资产", false);
    double dcqdtfy_qc = cwbb.zcfzb.GetValue("长期待摊费用", true);
    double dcqdtfy_qm = cwbb.zcfzb.GetValue("长期待摊费用", false);
    double dcqgqtz_qc = cwbb.zcfzb.GetValue("长期股权投资", true);
    double dcqgqtz_qm = cwbb.zcfzb.GetValue("长期股权投资", false);
    double dzqtz_qc   = cwbb.zcfzb.GetValue("债权投资", true);
    double dzqtz_qm   = cwbb.zcfzb.GetValue("债权投资", false);
    double dqtzqtz_qc = cwbb.zcfzb.GetValue("其他债权投资", true);
    double dqtzqtz_qm = cwbb.zcfzb.GetValue("其他债权投资", false);
    double dqtqygjtz_qc = cwbb.zcfzb.GetValue("其他权益工具投资", true);
    double dqtqygjtz_qm = cwbb.zcfzb.GetValue("其他权益工具投资", false);
    double dqtfldjrzc_qc = cwbb.zcfzb.GetValue("其他非流动金融资产", true);
    double dqtfldjrzc_qm = cwbb.zcfzb.GetValue("其他非流动金融资产", false);
    double dfldzchj_qc = cwbb.zcfzb.GetValue("非流动资产合计", true);
    double dfldzchj_qm = cwbb.zcfzb.GetValue("非流动资产合计", false);
    if (dzchj_qm-dldzchj_qm!=dfldzchj_qm && dfldzchj_qm==0.0f)
        dfldzchj_qm = dzchj_qm - dldzchj_qm;
    if (dzchj_qc-dldzchj_qc!=dfldzchj_qc && dfldzchj_qc==0.0f)
        dfldzchj_qc = dzchj_qc - dldzchj_qc;
    double dzjgc_qc = cwbb.zcfzb.GetValue("在建工程", true);
    double dzjgc_qm = cwbb.zcfzb.GetValue("在建工程", false);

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

    double dqtldzc_qc  = cwbb.zcfzb.GetValue("其他流动资产", true);
    double dqtldzc_qm  = cwbb.zcfzb.GetValue("其他流动资产", false);
    double dqtfldzc_qc = cwbb.zcfzb.GetValue("其他非流动资产", true);
    double dqtfldzc_qm = cwbb.zcfzb.GetValue("其他非流动资产", false);
    double dqtldfz_qc  = cwbb.zcfzb.GetValue("其他流动负债", true);
    double dqtldfz_qm  = cwbb.zcfzb.GetValue("其他流动负债", false);
    double dcqjk_qc    = cwbb.zcfzb.GetValue("长期借款", true);
    double dcqjk_qm    = cwbb.zcfzb.GetValue("长期借款", false);
    double dcqyfk_qc   = cwbb.zcfzb.GetValue("长期应付款", true);
    double dcqyfk_qm   = cwbb.zcfzb.GetValue("长期应付款", false);
    double dqtfldfz_qc = cwbb.zcfzb.GetValue("其他非流动负债", true);
    double dqtfldfz_qm = cwbb.zcfzb.GetValue("其他非流动负债", false);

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

    if (etheme == etheme_ppt_dark)
        vecAllLine.push_back("    defaultcolor_zcfzb = RGBColor(189, 215, 238)");
    else
        vecAllLine.push_back("    defaultcolor_zcfzb = RGBColor(0, 112, 192)");
    vecAllLine.push_back("    table_cell_qc = \"" + cwbb.zcfzb.strQCName + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 1, table_cell_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 4, table_cell_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qm = \"" + cwbb.zcfzb.strQMName + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 2, table_cell_qm, defaultcolor_zcfzb)");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 0, 5, table_cell_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_ldzchj_qc = \"" + CWTJ_Base::GetLocaleDouble(dldzchj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 1, 1, table_cell_ldzchj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_ldzchj_qm = \"" + CWTJ_Base::GetLocaleDouble(dldzchj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 1, 2, table_cell_ldzchj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_hbzj_qc = \"" + CWTJ_Base::GetLocaleDouble(dhbzj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 2, 1, table_cell_hbzj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_hbzj_qm = \"" + CWTJ_Base::GetLocaleDouble(dhbzj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 2, 2, table_cell_hbzj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_yszk_qc = \"" + CWTJ_Base::GetLocaleDouble(dyszk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 3, 1, table_cell_yszk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_yszk_qm = \"" + CWTJ_Base::GetLocaleDouble(dyszk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 3, 2, table_cell_yszk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_yfzk_qc = \"" + CWTJ_Base::GetLocaleDouble(dyfzk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 4, 1, table_cell_yfzk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_yfzk_qm = \"" + CWTJ_Base::GetLocaleDouble(dyfzk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 4, 2, table_cell_yfzk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_qtysk_qc = \"" + CWTJ_Base::GetLocaleDouble(dqtysk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 5, 1, table_cell_qtysk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qtysk_qm = \"" + CWTJ_Base::GetLocaleDouble(dqtysk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 5, 2, table_cell_qtysk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_ch_qc = \"" + CWTJ_Base::GetLocaleDouble(dch_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 6, 1, table_cell_ch_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_ch_qm = \"" + CWTJ_Base::GetLocaleDouble(dch_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 6, 2, table_cell_ch_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_qtldzc_qc = \"" + CWTJ_Base::GetLocaleDouble(dqtldzc_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 7, 1, table_cell_qtldzc_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qtldzc_qm = \"" + CWTJ_Base::GetLocaleDouble(dqtldzc_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 7, 2, table_cell_qtldzc_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_fldzchj_qc = \"" + CWTJ_Base::GetLocaleDouble(dfldzchj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 8, 1, table_cell_fldzchj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_fldzchj_qm = \"" + CWTJ_Base::GetLocaleDouble(dfldzchj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 8, 2, table_cell_fldzchj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_gdzc_qc = \"" + CWTJ_Base::GetLocaleDouble(dgdzc_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 9, 1, table_cell_gdzc_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_gdzc_qm = \"" + CWTJ_Base::GetLocaleDouble(dgdzc_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 9, 2, table_cell_gdzc_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_wxzc_qc = \"" + CWTJ_Base::GetLocaleDouble(dwxzc_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 10, 1, table_cell_wxzc_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_wxzc_qm = \"" + CWTJ_Base::GetLocaleDouble(dwxzc_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 10, 2, table_cell_wxzc_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_cqdtfy_qc = \"" + CWTJ_Base::GetLocaleDouble(dcqdtfy_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 11, 1, table_cell_cqdtfy_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_cqdtfy_qm = \"" + CWTJ_Base::GetLocaleDouble(dcqdtfy_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 11, 2, table_cell_cqdtfy_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_qtfldzc_qc = \"" + CWTJ_Base::GetLocaleDouble(dqtfldzc_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 12, 1, table_cell_qtfldzc_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qtfldzc_qm = \"" + CWTJ_Base::GetLocaleDouble(dqtfldzc_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 12, 2, table_cell_qtfldzc_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_zchj_qc = \"" + CWTJ_Base::GetLocaleDouble(dzchj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 13, 1, table_cell_zchj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_zchj_qm = \"" + CWTJ_Base::GetLocaleDouble(dzchj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 13, 2, table_cell_zchj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_ldfzhj_qc = \"" + CWTJ_Base::GetLocaleDouble(dldfzhj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 1, 4, table_cell_ldfzhj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_ldfzhj_qm = \"" + CWTJ_Base::GetLocaleDouble(dldfzhj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 1, 5, table_cell_ldfzhj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_dqjk_qc = \"" + CWTJ_Base::GetLocaleDouble(ddqjk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 2, 4, table_cell_dqjk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_dqjk_qm = \"" + CWTJ_Base::GetLocaleDouble(ddqjk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 2, 5, table_cell_dqjk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_yingfzk_qc = \"" + CWTJ_Base::GetLocaleDouble(dyingfzk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 3, 4, table_cell_yingfzk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_yingfzk_qm = \"" + CWTJ_Base::GetLocaleDouble(dyingfzk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 3, 5, table_cell_yingfzk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_yfzgxc_qc = \"" + CWTJ_Base::GetLocaleDouble(dyfzgxc_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 4, 4, table_cell_yfzgxc_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_yfzgxc_qm = \"" + CWTJ_Base::GetLocaleDouble(dyfzgxc_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 4, 5, table_cell_yfzgxc_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_yjsf_qc = \"" + CWTJ_Base::GetLocaleDouble(dyjsf_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 5, 4, table_cell_yjsf_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_yjsf_qm = \"" + CWTJ_Base::GetLocaleDouble(dyjsf_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 5, 5, table_cell_yjsf_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_qtyfk_qc = \"" + CWTJ_Base::GetLocaleDouble(dqtyfk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 6, 4, table_cell_qtyfk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qtyfk_qm = \"" + CWTJ_Base::GetLocaleDouble(dqtyfk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 6, 5, table_cell_qtyfk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_qtldfz_qc = \"" + CWTJ_Base::GetLocaleDouble(dqtldfz_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 7, 4, table_cell_qtldfz_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qtldfz_qm = \"" + CWTJ_Base::GetLocaleDouble(dqtldfz_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 7, 5, table_cell_qtldfz_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_fldfzhj_qc = \"" + CWTJ_Base::GetLocaleDouble(dfldfzhj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 8, 4, table_cell_fldfzhj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_fldfzhj_qm = \"" + CWTJ_Base::GetLocaleDouble(dfldfzhj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 8, 5, table_cell_fldfzhj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_cqjk_qc = \"" + CWTJ_Base::GetLocaleDouble(dcqjk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 9, 4, table_cell_cqjk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_cqjk_qm = \"" + CWTJ_Base::GetLocaleDouble(dcqjk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 9, 5, table_cell_cqjk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_cqyfk_qc = \"" + CWTJ_Base::GetLocaleDouble(dcqyfk_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 10, 4, table_cell_cqyfk_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_cqyfk_qm = \"" + CWTJ_Base::GetLocaleDouble(dcqyfk_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 10, 5, table_cell_cqyfk_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_qtfldfz_qc = \"" + CWTJ_Base::GetLocaleDouble(dqtfldfz_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 11, 4, table_cell_qtfldfz_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_qtfldfz_qm = \"" + CWTJ_Base::GetLocaleDouble(dqtfldfz_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 11, 5, table_cell_qtfldfz_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_fzhj_qc = \"" + CWTJ_Base::GetLocaleDouble(dfzhj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 12, 4, table_cell_fzhj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_fzhj_qm = \"" + CWTJ_Base::GetLocaleDouble(dfzhj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 12, 5, table_cell_fzhj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_syzqyhj_qc = \"" + CWTJ_Base::GetLocaleDouble(dsyzqyhj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 13, 4, table_cell_syzqyhj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_syzqyhj_qm = \"" + CWTJ_Base::GetLocaleDouble(dsyzqyhj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 13, 5, table_cell_syzqyhj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_sszb_qc = \"" + CWTJ_Base::GetLocaleDouble(dsszb_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 14, 4, table_cell_sszb_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_sszb_qm = \"" + CWTJ_Base::GetLocaleDouble(dsszb_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 14, 5, table_cell_sszb_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_zbgj_qc = \"" + CWTJ_Base::GetLocaleDouble(dzbgj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 15, 4, table_cell_zbgj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_zbgj_qm = \"" + CWTJ_Base::GetLocaleDouble(dzbgj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 15, 5, table_cell_zbgj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_yygj_qc = \"" + CWTJ_Base::GetLocaleDouble(dyygj_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 16, 4, table_cell_yygj_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_yygj_qm = \"" + CWTJ_Base::GetLocaleDouble(dyygj_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 16, 5, table_cell_yygj_qm, defaultcolor_zcfzb)");

    vecAllLine.push_back("    table_cell_wfplr_qc = \"" + CWTJ_Base::GetLocaleDouble(dwfplr_qc) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 17, 4, table_cell_wfplr_qc, defaultcolor_zcfzb)");
    vecAllLine.push_back("    table_cell_wfplr_qm = \"" + CWTJ_Base::GetLocaleDouble(dwfplr_qm) + "\"");
    vecAllLine.push_back("    replace_table_cell_text(prs, " + strSlide + ", 0, 17, 5, table_cell_wfplr_qm, defaultcolor_zcfzb)");

    return true;
}
