#ifndef CWTJDCSWPPT_H
#define CWTJDCSWPPT_H

#include "parsecwtj.h"
#include <vector>
#include <QColor>
#include "cwtjbase.h"
using namespace std;

class CWTJ_DC_SW_ppt
{
public:
    static double GetMaxMinDif(vector<double>& vec);

    static bool GenerateReport(CWBB& cwbb, SWFX_RESULT& swfxresult, bool bHideGSGjz, QString& strPyPath, QString& strPPTPath, QString& strError,
                               ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenTitle(CWBB& cwbb, bool bHideGSGjz, vector<QString>& vecAllLine, QString& strError);

    static bool GenSFLPng(CWBB& cwbb, bool& bHaveZZSSFL, double& dmll, double& dzzssfl, double& dsdssfl, double& dfyl,
                          QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                          ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenSFL(CWBB& cwbb, bool bHaveZZSSFL, double dmll, double dzzssfl, double dsdssfl, double dfyl,
                       vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                       ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenWLPng(CWBB& cwbb, int& nNotZeroCount, QString& strMaxWL, vector<QString>& vecAllName, vector<double>& vecAllData,
                         QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                         ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenWL(CWBB& cwbb, int& nNotZeroCount, QString& strMaxName, vector<QString>& vecAllName, vector<double>& vecAlLData,
                      vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                      ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenSRCBFYPng(CWBB& cwbb, vector<ENUM_CWBB_SRCB_SWFX>& vecSRCBFYZB, vector<QStringList>& vecTTabel1, vector<QStringList>& vecTTable2,
                             QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                             ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenSRCBFY(CWBB& cwbb, vector<ENUM_CWBB_SRCB_SWFX>& vecSRCBFYZB, vector<QStringList>& vecTTabel1, vector<QStringList>& vecTTable2,
                          vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                          ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetWL_Data(QString strName, bool bYuan, bool bSQIsBNLJ, double dyysr, double dValue, double dValue_sq, double dValue_bq,
                           bool& bMinIsSQ, double& dMin, vector<double>& vecShowData, int& nMaxInBQ, int& nMaxInSQ,
                           QStringList& lstLabels, QString& strData, QString& strSQData, QStringList& lstTable, vector<QStringList>& vecTContent, QString& strBFB);

    static bool GenSYZPng(CWBB& cwbb, vector<QStringList>& vecTContent,
                          QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                          ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetSYZ_Data(QString strName, bool bYuan, double dqc, double dqm,
                            bool& bMinIsQC, double& dMin, vector<double>& vecShowData, int& nMaxInQC, int& nMaxInQM,
                            QString& strLabels, QString &strSQData, QString &strBQData, QStringList &lstTable, vector<QStringList> &vecTContent);

    static bool GenSYZ(CWBB& cwbb, vector<QStringList>& vecTContent,
                       vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                       ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenZCPng(CWBB& cwbb, vector<QStringList>& vecTContent,
                         QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                         ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetZC_Data(QString strName, bool bYuan, double dqc, double dqm, vector<double>& vecShowData,
                           QString& strLabel, QString& strQCData, QString& strQMData,
                           vector<double>& vecNumbers, vector<QStringList>& vecTContent);

    static bool GenZC(CWBB& cwbb, vector<QStringList>& vecTContent,
                      vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                      ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GenZC_FX(CWBB& cwbb, QString strName, bool bYuan, double dqc, double dqm, QStringList& strList,
                         ENUM_Report_Theme etheme, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    static bool GenYJSFPng(CWBB& cwbb,
                           QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                           ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenYJSF(CWBB& cwbb,
                        vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                        ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetYJSF_Card(CWBB& cwbb, int nIndex, bool bYuan, double dValue, double dbq, double dsq, QString strName, QString strZBName, QString strSlideName,
                             vector<QString>& vecAllLine);

    static bool GenLRCSPng(CWBB& cwbb, vector<QStringList>& vecTContent,
                           double& dqtsy, double& dtzsy, double& djcktqsy, double& dgyjzbdsy, double& dxyjzss, double& dzcjzss, double& dzcczsy,
                           QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                           ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetLRCS_Data(CWBB &cwbb, QString strName, bool bYuan, double dsq, double dbq, vector<double>& vecShowData,
                             QStringList &lstLabels, QString &strSQ, QString &strBQ, int &nHaveValueCount,
                             vector<QStringList> &vecTContent, double &dTotalSQ, double &dTotalBQ, double &dValue);

    static bool GenLRCS(CWBB& cwbb, vector<QStringList>& vecTContent,
                        double& dqtsy, double& dtzsy, double& djcktqsy, double& dgyjzbdsy, double& dxyjzss, double& dzcjzss, double& dzcczsy,
                        vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                        ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetLRCS_XM(CWBB &cwbb, QString strName, bool bYuan, double dbq, double dsq, vector<QStringList>& vecTContent,
                           ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    static bool GenEnding_FSPng(CWBB& cwbb, SWFX_RESULT& swfxresult,
                                QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                                ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenEnding_RadarPng(CWBB& cwbb, SWFX_RESULT& swfxresult,
                                   QString& strError, ENUM_CWTJ_HY ehy, ENUM_Report_Theme etheme,
                                   ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenEnding1(CWBB& cwbb, SWFX_RESULT& swfxresult,
                           vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                           ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static bool GenEnding2(CWBB& cwbb, SWFX_RESULT& swfxresult,
                           vector<QString>& vecAllLine, vector<int>& vecDeletePage, QString& strError, ENUM_CWTJ_HY ehy,
                           ENUM_Report_Theme etheme, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    static void GetEnding_ZB(int& nIndex, QString strSlideName, QString strSlide, double dfs, double dqz, vector<QString>& vecAllLine, ENUM_Report_Theme etheme);

    static bool GenLRB(CWBB& cwbb, QString strSlide, vector<QString>& vecAllLine, QString& strError, ENUM_Report_Theme etheme);

    static bool GenZCFZB(CWBB& cwbb, QString strSlide, vector<QString>& vecAllLine, QString& strError, ENUM_Report_Theme etheme);

    static SWFX_RESULT s_swfxresult;
};

#endif // CWTJDCSWPPT_H

#if 0
    switch (efxdj)
    {
    case efx_nofx:
        strTemp.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
        vecAllLine.push_back("    slide5 = prs.slides[5]");
        vecAllLine.push_back("    replace_map_sfl_zhfx = {\"suggest\": \"" + strTemp + "。\"}");
        vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide5", "replace_map_sfl_zhfx"));
        vecDeletePage.push_back(6);
        vecDeletePage.push_back(7);
        vecDeletePage.push_back(8);
        vecDeletePage.push_back(9);
        vecDeletePage.push_back(10);
        vecDeletePage.push_back(11);
        vecDeletePage.push_back(12);
        vecDeletePage.push_back(13);
        break;
    case efx_dfx:
        lstFX = CWTJ_Base_ppt::SplitFX(strTemp);
        switch (lstFX.count())
        {
        case 2:
            vecAllLine.push_back("    slide6 = prs.slides[6]");
            if (lstFX.at(1).length() <= 150)
            {
                vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"suggest\": \"" + lstFX.at(1) + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide6", "replace_map_sfl_zhfx"));
            }
            else
            {
                vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": {\"text\": \"" + lstFX.at(0) + "\", \"font_size\": 12},\n"
                                     "        \"suggest\": {\"text\": \"" + lstFX.at(1) + "。\", \"font_size\": 11}}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceTextAndSetSize("slide6", "replace_map_sfl_zhfx"/*, "text_boxes6"*/));
            }
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(12);
            vecDeletePage.push_back(13);
            break;
        case 3:
            vecAllLine.push_back("    slide7 = prs.slides[7]");
            vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\", \"suggest\": \"" + lstFX.at(2) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide7", "replace_map_sfl_zhfx"));
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(12);
            vecDeletePage.push_back(13);
            break;
        case 4:
            vecAllLine.push_back("    slide8 = prs.slides[8]");
            vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"suggest\": \"" + lstFX.at(3) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide8", "replace_map_sfl_zhfx"));
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(12);
            vecDeletePage.push_back(13);
            break;
        case 5:
            vecAllLine.push_back("    slide9 = prs.slides[9]");
            vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"4\": \"" + lstFX.at(3) + "\", \"suggest\": \"" + lstFX.at(4) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide9", "replace_map_sfl_zhfx"));
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(12);
            vecDeletePage.push_back(13);
            break;
        default:
            break;
        }
        break;
    case efx_gfx:
        lstFX = CWTJ_Base_ppt::SplitFX(strTemp);
        switch (lstFX.count())
        {
        case 2:
            vecAllLine.push_back("    slide10 = prs.slides[10]");
            if (lstFX.at(1).length() <= 150)
            {
                vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"suggest\": \"" + lstFX.at(1) + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide10", "replace_map_sfl_zhfx"));
            }
            else
            {
                vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": {\"text\": \"" + lstFX.at(0) + "\", \"font_size\": 12},\n"
                                     "        \"suggest\": {\"text\": \"" + lstFX.at(1) + "。\", \"font_size\": 11}}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceTextAndSetSize("slide10", "replace_map_sfl_zhfx"/*, "text_boxes10"*/));
            }
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(12);
            vecDeletePage.push_back(13);
            break;
        case 3:
            vecAllLine.push_back("    slide11 = prs.slides[11]");
            vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\", \"suggest\": \"" + lstFX.at(2) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide11", "replace_map_sfl_zhfx"));
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(12);
            vecDeletePage.push_back(13);
            break;
        case 4:
            vecAllLine.push_back("    slide12 = prs.slides[12]");
            vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"suggest\": \"" + lstFX.at(3) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide12", "replace_map_sfl_zhfx"));
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(13);
            break;
        case 5:
            vecAllLine.push_back("    slide13 = prs.slides[13]");
            vecAllLine.push_back("    replace_map_sfl_zhfx = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"4\": \"" + lstFX.at(3) + "\", \"suggest\": \"" + lstFX.at(4) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide13", "replace_map_sfl_zhfx"));
            vecDeletePage.push_back(5);
            vecDeletePage.push_back(6);
            vecDeletePage.push_back(7);
            vecDeletePage.push_back(8);
            vecDeletePage.push_back(9);
            vecDeletePage.push_back(10);
            vecDeletePage.push_back(11);
            vecDeletePage.push_back(12);
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
#endif
#if 0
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

    vector<QString> vecAllChart;
    SWTJ_ZB swtjzb;
    double dmin = 0.0f;
    double dave = 0.0f;
    double dmax = 0.0f;
    static int s_intTX_sfl = CWTJ_Base::GetRandomInt(1);
    ++s_intTX_sfl;
    if (s_intTX_sfl >= 2)
        s_intTX_sfl = 0;
    if (bHaveNegative || s_intTX_sfl==0)
    {
        vecAllChart.push_back("    bar_sflzbfx = (");
        vecAllChart.push_back("        Bar(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1150px\", height=\"450px\"))");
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
        strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"财务指标对比\", pos_left=\"5%\", pos_top=\"1%\",), legend_opts=opts.LegendOpts(is_show=False), "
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
        vecAllChart.push_back("    sflzbfx_colors = ['rgba(243, 57, 71, 0.7)' if val < min_val or val > max_val else 'rgba(75, 177, 106, 0.7)'\n"
                              "        for i, (val, min_val, max_val) in enumerate(zip(sflzbfx_values, sflzbfx_min_ranges, sflzbfx_max_ranges))]\n"
                              "    bar_sflzbfx = Bar(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1150px\", height=\"450px\"))\n"
                              "    bar_sflzbfx.add_xaxis(sflzbfx_categories)\n"
                              "    for i, (category, value, color) in enumerate(zip(sflzbfx_categories, sflzbfx_values, sflzbfx_colors)):\n"
                              "        bar_sflzbfx.add_yaxis(series_name=category, y_axis=[value if j == i else None for j in range(len(sflzbfx_categories))],\n"
                              "            bar_width=25, itemstyle_opts=opts.ItemStyleOpts(color=color), label_opts=opts.LabelOpts(position=\"top\", formatter=\"{c}%\"), "
                              "stack=\"stack\")\n"
                              "    bar_sflzbfx.set_series_opts(markarea_opts=opts.MarkAreaOpts(data=[[\n"
                              "                    {\"name\": f\"{min_val}%  ~  {max_val}%\", \"xAxis\": i, \"yAxis\": min_val}, {\"xAxis\": i, \"yAxis\": max_val},]\n"
                              "                for i, (min_val, max_val) in enumerate(zip(sflzbfx_min_ranges, sflzbfx_max_ranges))],\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=\"#F5AF1C\", opacity=0.1),))\n"
                              "    bar_sflzbfx.set_global_opts(\n"
                              "        title_opts=opts.TitleOpts(title=\"财务指标分析(黄色为合理区间范围，指标正常显示绿色、异常为红色)\", pos_left=\"5%\", pos_top=\"1%\",),\n"
                              "        xaxis_opts=opts.AxisOpts(type_=\"category\", name=\"指标\", axislabel_opts=opts.LabelOpts(font_weight=\"bold\")),\n"
                              "        yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"数值(%)\", min_=0, max_=" + strMax + "),\n"
                              "        legend_opts=opts.LegendOpts(is_show=False),\n"
                              "        graphic_opts=[opts.GraphicText(graphic_item=opts.GraphicItem(left=\"10%\", top=\"90%\", z=100),\n"
                              "                graphic_textstyle_opts=opts.GraphicTextStyleOpts(\n"
                              "                    font=\"12px Microsoft YaHei\", graphic_basicstyle_opts=opts.GraphicBasicStyleOpts(fill=\"#666\")))]\n"
                              "    )");

    }

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "bar_sflzbfx", "sfl.png");
#endif
#if 0
    switch (s_intTX_wl)
    {
    case 0: // 柱状图
        vecAllChart.push_back("    wlfx_COLOR = \"" + strColor1 + "\"");
        vecAllChart.push_back("    wlfx_tx = (");
        vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"" + strWidth + "px\", height=\"" + strHeight + "px\"))");
        vecAllChart.push_back("        .add_xaxis(wlfx_categories)");
        vecAllChart.push_back("        .add_yaxis(\"\", wlfx_data, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=color_mapping_wlfx), label_opts=opts.LabelOpts(position='"
                              + (QString)(bReversal_axis?"right":"top") + "', "
                              "distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)"
                              + (QString)(bReversal_axis?".reversal_axis()":""));
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关往来科目汇总\", pos_left=\"41%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
        vecAllChart.push_back("");
        break;
    case 1: // 折线图
        vecAllChart.push_back("    wlfx_tx = (");
        vecAllChart.push_back("        Line(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"" + strWidth + "px\", height=\"" + strHeight + "px\"))");
        vecAllChart.push_back("        .add_xaxis(wlfx_categories)");
        vecAllChart.push_back("        .add_yaxis(\"\", wlfx_data, color=\""
                              + strColor1 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                              + "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关往来科目汇总\", pos_left=\"41%\", pos_top=\"1%\",), "
                              "tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"5%\"),toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("");
        break;
    default:
        break;
    }

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "wlfx_tx", "wl.png");
#endif
#if 0
    QString strLine = "    ending_zb_indicators = [";
    strLine += "{\"name\": \"税负率\\n" + CWTJ_Base::GetStrDouble(swfxresult.sflzb.dfs*10.0f) + "\", \"max\": 10}, ";
    strLine += "{\"name\": \"往来款\\n" + CWTJ_Base::GetStrDouble(swfxresult.wl.dfs*10.0f) + "\", \"max\": 10}, ";
    strLine += "{\"name\": \"成本费用\\n" + CWTJ_Base::GetStrDouble(swfxresult.srcbfy.dfs*10.0f) + "\", \"max\": 10}, ";
    strLine += "{\"name\": \"所有者权益\\n" + CWTJ_Base::GetStrDouble(swfxresult.syzqy.dfs*10.0f) + "\", \"max\": 10}, ";
    strLine += "{\"name\": \"资产\\n" + CWTJ_Base::GetStrDouble(swfxresult.zc.dfs*10.0f) + "\", \"max\": 10}, ";
    strLine += "{\"name\": \"应交税费\\n" + CWTJ_Base::GetStrDouble(swfxresult.yjsf.dfs*10.0f) + "\", \"max\": 10}";
    if (swfxresult.lrsyzb.bHaveValue)
        strLine += ", {\"name\": \"利润收益指标\\n" + CWTJ_Base::GetStrDouble(swfxresult.lrsyzb.dfs*10.0f) + "\", \"max\": 10}";
    strLine += "]";
    vecAllChart.push_back(strLine);

    strLine = "    ending_zb_values = [" + CWTJ_Base::GetStrDouble(swfxresult.sflzb.dfs*10.0f) + ", " + CWTJ_Base::GetStrDouble(swfxresult.wl.dfs*10.0f) + ", "
            + CWTJ_Base::GetStrDouble(swfxresult.srcbfy.dfs*10.0f) + ", " + CWTJ_Base::GetStrDouble(swfxresult.syzqy.dfs*10.0f) + ", "
            + CWTJ_Base::GetStrDouble(swfxresult.zc.dfs*10.0f) + ", " + CWTJ_Base::GetStrDouble(swfxresult.yjsf.dfs*10.0f);
    if (swfxresult.lrsyzb.bHaveValue)
        strLine += ", " + CWTJ_Base::GetStrDouble(swfxresult.lrsyzb.dfs*10.0f);
    strLine += "]";
    vecAllChart.push_back(strLine);

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    vecAllChart.push_back("    ending_zb_radar = (");
    vecAllChart.push_back("        Radar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"500px\", height=\"425px\"))");
    vecAllChart.push_back("        .add_schema(schema=ending_zb_indicators, center=[\"50%\", \"52%\"], "
                          "splitarea_opt=opts.SplitAreaOpts(is_show=True, areastyle_opts=opts.AreaStyleOpts(opacity=1)), "
                          "textstyle_opts=opts.TextStyleOpts(color=\"#333\"),)");
    vecAllChart.push_back("        .add(series_name=\"税务风险指标\", data=[ending_zb_values], linestyle_opts=opts.LineStyleOpts(color=\"" + strColor1 + "\", width=3), "
                          "areastyle_opts=opts.AreaStyleOpts(opacity=0.5, color=\"" + strColor1 + "\"),");
    vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, font_size=14, font_weight=\"bold\", formatter=\"{c}\"),)");
    vecAllChart.push_back("        .set_series_opts(label_opts=opts.LabelOpts(is_show=False))");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"\", pos_left=\"center\", pos_top=\"2%\"), legend_opts=opts.LegendOpts(is_show=False),)");
    vecAllChart.push_back("    )");

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "ending_zb_radar", "radar.png");
#endif
#if 0
    vecAllChart.push_back("    ending_fs = (");
    vecAllChart.push_back("        Gauge(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), theme=\""
                          + CWTJ_Base::GetTheme(etheme) + "\", width=\"400px\", height=\"260px\"))");
    vecAllChart.push_back("        .add(series_name=\"得分\", data_pair=[(\"\", " + strFS + ")], min_=0, max_=100, center=[\"50%\", \"51%\"], radius=\"80%\", split_number=10,");
    vecAllChart.push_back("            axisline_opts=opts.AxisLineOpts(linestyle_opts=opts.LineStyleOpts(color=[(0.6, \"#d64f1a\"), (0.8, \"#dac90c\"), (1, \"#60a713\")], width=20)),");
    vecAllChart.push_back("            axislabel_opts=opts.LabelOpts(color=\"#cdcdcd\", font_size=12),");
    vecAllChart.push_back("            detail_label_opts=opts.LabelOpts(formatter=\"{value}分\", font_size=23, color=\"#f1f1f1\"),");
    vecAllChart.push_back("            title_label_opts=opts.LabelOpts(font_size=30, color=\"#e0e0e0\"))");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"得分\", pos_left=\"45%\", pos_top=\"54%\", title_textstyle_opts=opts.TextStyleOpts(color=\"#cdcdcd\")), legend_opts=opts.LegendOpts(is_show=False))");
    vecAllChart.push_back("    )");

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "ending_fs", "fs.png");
#endif
#if 0
        vecAllChart.push_back("    lrcsfx_tx = (");
        vecAllChart.push_back("        Line(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"680px\", height=\"580px\"))");
        vecAllChart.push_back("        .add_xaxis(lrcs_categories)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\", lrcs_data_sq, color=\""
                              + strColor1 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                              + "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\", lrcs_data_bq, color=\""
                                  + strColor2 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                                  + "万元\"),");
            vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        }

        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"\", pos_left=\"43%\", pos_top=\"1%\",), "
                              "tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"5%\"),toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("");
#endif
#if 0
        vecAllChart.push_back("    lrcsfx_tx = (");
        vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"690px\", height=\"580px\"))");
        vecAllChart.push_back("        .add_xaxis(lrcs_categories)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\", lrcs_data_sq, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor1 + "\"), label_opts=opts.LabelOpts(position='top', "
                              "distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)");
        if (!cwbb.lrb.bSQIsBNLJ)
        {
            vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\", lrcs_data_bq, ");
            vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor2 + "\"), label_opts=opts.LabelOpts(position='top', "
                                  "distance=2, font_size=14, font_weight=\"bold\",");
            vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)");
        }
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"\", pos_left=\"43%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
        vecAllChart.push_back("");
#endif
#if 0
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
    vecAllChart.push_back("        Grid(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"1300px\", height=\"450px\"))");
    vecAllChart.push_back("        .add(yjsf_bar, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\"))");
    vecAllChart.push_back("        .add(yjsf_cs_bar, grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"3%\", pos_top=\"12%\", pos_bottom=\"14%\"))");
    vecAllChart.push_back("    )");

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "grid_yjsf", "yjsf.png");
#endif
#if 0
    vecAllChart.push_back("    yjsf_bar = (");
    vecAllChart.push_back("	   Bar()");
    vecAllChart.push_back("        .add_xaxis(yjsf_categories)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", yjsf_qcdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=yjsfqc_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\",");
    if ((bYuan&&qAbs(dyjsf_qc)>=100.0f&&qAbs(dyjsf_qm)>=100.0f) || !bYuan)
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    else
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '元';}\"\"\")), bar_max_width=45)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\", yjsf_qmdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=yjsfqm_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight=\"bold\",");
    if ((bYuan&&qAbs(dyjsf_qc)>=100.0f&&qAbs(dyjsf_qm)>=100.0f) || !bYuan)
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    else
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '元';}\"\"\")), bar_max_width=45)");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"应交税费期初期末对比\", pos_left=\"17%\", pos_top=\"1%\"),");
    if ((bYuan&&qAbs(dyjsf_qc)>=100.0f&&qAbs(dyjsf_qm)>=100.0f) || !bYuan)
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    else
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
#endif
#if 0
    vecAllChart.push_back("    zcfx_bar = (");
    vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"720px\", height=\"580px\"))");
    vecAllChart.push_back("        .add_xaxis(zcfx_categories)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", zcfx_qcdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=zcfxqc_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\",");
    vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\", zcfx_qmdata, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=zcfxqm_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\",");
    vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关资产科目汇总\", pos_left=\"40%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"63%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "zcfx_bar", "zc.png");
#endif
#if 0
        vecAllChart.push_back("    syzfx_tx = (");
        vecAllChart.push_back("        Line(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"650px\", height=\"570px\"))");
        vecAllChart.push_back("        .add_xaxis(syz_categories)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", syz_data_sq, color=\""
                              + strColor1 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                              + "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\", syz_data_bq, color=\""
                              + strColor2 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, font_weight=\"bold\", formatter=\"{c}"
                              + "万元\"),");
        vecAllChart.push_back("			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"\", pos_left=\"43%\", pos_top=\"1%\",), "
                              "tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"5%\"),toolbox_opts=opts.ToolboxOpts(is_show=False))");
        vecAllChart.push_back("    )");
        vecAllChart.push_back("");
        break;
#endif
#if 0
        vecAllChart.push_back("    syz_COLOR = \"" + strColor1 + "\"");
        vecAllChart.push_back("    syzfx_tx = (");
        vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                              "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"685px\", height=\"570px\"))");
        vecAllChart.push_back("        .add_xaxis(syz_categories)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQCName) + "\", syz_data_sq, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=syz_COLOR), label_opts=opts.LabelOpts(position='top', "
                              "distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)");
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.zcfzb.strQMName) + "\", syz_data_bq, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor2 + "\"), label_opts=opts.LabelOpts(position='top', "
                              "distance=2, font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return params.value.toLocaleString() + '万元';}\"\"\")), bar_max_width=45)");
        vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"\", pos_left=\"43%\", pos_top=\"1%\"),");
        vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
        vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
        vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
        vecAllChart.push_back("");
#endif
#if 0
    vecAllChart.push_back("    srcbfx_line = (");
    vecAllChart.push_back("        Line(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                          "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"670px\", height=\"420px\"))");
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
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"相关费用支出汇总\", pos_left=\"3%\", pos_top=\"1%\",), tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
    vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（万元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(name=\"项目\"), legend_opts=opts.LegendOpts(pos_top=\"7%\", pos_left=\"67%\"), toolbox_opts=opts.ToolboxOpts(is_show=False))");
    vecAllChart.push_back("    )");

    return CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "srcbfx_line", "srcbfy2.png");
#endif
#if 0
    vecAllChart.push_back("    srcbfx_COLOR_sq = \"" + strColor1 + "\"");
    vecAllChart.push_back("    srcbfx_COLOR_bq = \"" + strColor2 + "\"");
    vecAllChart.push_back("    srcbfx_bar = (");
    vecAllChart.push_back("	   Bar(init_opts=opts.InitOpts(animation_opts=opts.AnimationOpts(animation=False), "
                          "theme=\"" + CWTJ_Base::GetTheme(etheme) + "\", width=\"670px\", height=\"420px\"))");
    vecAllChart.push_back("        .add_xaxis(srcbfx_categories)");
    vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName) + "\", srcbfx_data_sq, ");
    vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=srcbfx_COLOR_sq), label_opts=opts.LabelOpts(position='top', distance=2, "
                          "font_size=14, font_weight=\"bold\",");
    vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strSQName)
                          + "\\\\n' + params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        vecAllChart.push_back("        .add_yaxis(\"" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName) + "\", srcbfx_data_bq, ");
        vecAllChart.push_back("            itemstyle_opts=opts.ItemStyleOpts(color=srcbfx_COLOR_bq), label_opts=opts.LabelOpts(position='top', distance=2, "
                              "font_size=14, font_weight=\"bold\",");
        vecAllChart.push_back("            formatter=JsCode(\"\"\"function(params) {return '" + CWTJ_Base::GetZCFZB_SQName(cwbb.lrb.strBQName)
                              + "\\\\n' + params.value.toLocaleString() + '万';}\"\"\")), bar_max_width=45)");
    }
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"收入成本相关数据\", pos_left=\"3%\", pos_top=\"1%\"),");
    vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额(万元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),");
    vecAllChart.push_back("			legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))");
    if (!CWTJ_Base_ppt::GenPngPython(vecAllChart, strError, "srcbfx_bar", "srcbfy1.png"))
        return false;
#endif
