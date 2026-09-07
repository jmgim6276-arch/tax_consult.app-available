#include <Python.h>
#include "cjxxtj.h"
#include <QFileInfo>
#include <QCoreApplication>
#include <QDir>
#include "func.h"
#include "cwtjbase.h"
#include <QTextStream>
#include <QDebug>

bool CJxxtj::GenerateReport(vector<JXX_FP_INFO> &vecFPInfo_xx, vector<JXX_FP_INFO> &vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                            QString &strPyPath, QString &strHtmlPath, QString &strError)
{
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
    vecAllLine.push_back("    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">");
    if (!vecFPInfo_xx.empty() && !vecFPInfo_jx.empty())
        strLine = "    <title>进销项发票分析报告</title>";
    else if (vecFPInfo_xx.empty())
        strLine = "    <title>进项发票分析报告</title>";
    else if (vecFPInfo_jx.empty())
        strLine = "    <title>销项发票分析报告</title>";
    vecAllLine.push_back(CWTJ_Base::GetHoleSWHtml(etheme_lively));
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</head>");
    vecAllLine.push_back("");

    vecAllLine.push_back("<body>");
    vecAllLine.push_back("    <div class=\"container\">");
    vecAllLine.push_back("        <div class=\"header\">");
    if (!vecFPInfo_xx.empty() && !vecFPInfo_jx.empty())
        vecAllLine.push_back("        <div class=\"logo\">进销项发票分析报告</div>");
    else if (vecFPInfo_xx.empty())
        vecAllLine.push_back("        <div class=\"logo\">进项发票分析报告</div>");
    else if (vecFPInfo_jx.empty())
        vecAllLine.push_back("        <div class=\"logo\">销项发票分析报告</div>");
    vecAllLine.push_back("            <p class=\"sub-title\">聚焦进销项匹配，筑牢企业财税根基</p>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    if (!JXX_Whole_FX(vecFPInfo_xx, vecFPInfo_jx, ehy, vecAllChart, vecAllLine, strError))
        return false;
    if (!SFL_FX(vecFPInfo_xx, vecFPInfo_jx, ehy, vecAllChart, vecAllLine, strError))
        return false;
    vecAllLine.push_back("        </div>");

    if (!XX_FX(vecFPInfo_xx, ehy, vecAllChart, vecAllLine, strError))
        return false;

    if (!JX_FX(vecFPInfo_jx, ehy, vecAllChart, vecAllLine, strError))
        return false;

    for (QString str : vecAllChart)
    {
        vecLastContent.push_back(str);
    }
    for (QString str : vecAllLine)
    {
        vecLastContent.push_back(str);
    }
    vecLastContent.push_back("    </div>");
    for (QString str : vecAllScript)
    {
        vecLastContent.push_back(str);
    }
    vecLastContent.push_back("</body>");
    vecLastContent.push_back("</html>");
    vecLastContent.push_back("    \"\"\"");
    vecLastContent.push_back("");
    strLine = "    with open(\"";
    if (!vecFPInfo_xx.empty() && !vecFPInfo_jx.empty())
        strHtmlPath = QCoreApplication::applicationDirPath() + "/report/进销项分析报告_";
    else if (vecFPInfo_xx.empty())
        strHtmlPath = QCoreApplication::applicationDirPath() + "/report/进项分析报告_";
    else if (vecFPInfo_jx.empty())
        strHtmlPath = QCoreApplication::applicationDirPath() + "/report/销项分析报告_";
    QDateTime curDateTime = QDateTime::currentDateTime();
    QString strTemp;
    strTemp.sprintf("%02d%02d%02d%02d%02d%d.html", curDateTime.date().month(), curDateTime.date().day(),
                    curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second(), curDateTime.time().msec());
    strHtmlPath += strTemp;
    strTemp = strHtmlPath;
    strTemp.replace("/", "\\\\");
    strLine += strTemp;
    strLine += "\", \"w\", encoding=\"utf-8\") as f:";
    vecLastContent.push_back(strLine);
    vecLastContent.push_back("        f.write(html_template)");
    vecLastContent.push_back("");
    vecLastContent.push_back("if __name__ == \"__main__\":");
    vecLastContent.push_back("    generate_webpage()");

    CWTJ_Base::GetFilePath("jxx", strPyPath); // strFilePath是最终要生成的python脚本的名称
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

bool CJxxtj::JXX_Whole_FX(vector<JXX_FP_INFO> &vecFPInfo_xx, vector<JXX_FP_INFO> &vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                          vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-line-chart text-primary mr-3\"></i>整体分析");
    vecAllLine.push_back("            </h1>");

    set<QString> setFPHM_xx;
    QString strFPHM, strTemp, strLine, strLine2;
    double dxxje = 0.0f;
    double dxxse = 0.0f;
    double dxxjshj = 0.0f;
    set<QString> setMonth_xx;
    map<QString, set<QString> > mapFPCount_xx; // 每个月开了多少张销项发票
    map<QString, double> mapJSHJ_xx;
    for (JXX_FP_INFO info : vecFPInfo_xx)
    {
        if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
            strFPHM = info.strFPDM + "-" + info.strFPHM;
        else
            strFPHM = info.strSDHM;
        setFPHM_xx.insert(strFPHM);

        dxxje += info.strJE.toDouble();
        dxxse += info.strSE.toDouble();
        dxxjshj += info.strJSHJ.toDouble();

        strTemp = info.strKPRQ.left(7);
        setMonth_xx.insert(strTemp); // 哪些月份有销项发票
        if (mapFPCount_xx.find(strTemp) == mapFPCount_xx.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapFPCount_xx[strTemp] = settemp;
        }
        else
        {
            set<QString> settemp = mapFPCount_xx[strTemp];
            settemp.insert(strFPHM);
            mapFPCount_xx[strTemp] = settemp;
        }
        if (mapJSHJ_xx.find(strTemp) == mapJSHJ_xx.end())
            mapJSHJ_xx[strTemp] = info.strJSHJ.toDouble();
        else
            mapJSHJ_xx[strTemp] += info.strJSHJ.toDouble();
    }
    set<QString> setFPHM_jx;
    double djxje = 0.0f;
    double djxse = 0.0f;
    double djxjshj = 0.0f;
    set<QString> setMonth_jx;
    map<QString, set<QString> > mapFPCount_jx;
    map<QString, double> mapJSHJ_jx;
    for (JXX_FP_INFO info : vecFPInfo_jx)
    {
        if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
            strFPHM = info.strFPDM + "-" + info.strFPHM;
        else
            strFPHM = info.strSDHM;
        setFPHM_jx.insert(strFPHM);

        djxje += info.strJE.toDouble();
        djxse += info.strSE.toDouble();
        djxjshj += info.strJSHJ.toDouble();

        strTemp = info.strKPRQ.left(7);
        setMonth_jx.insert(strTemp);
        if (mapFPCount_jx.find(strTemp) == mapFPCount_jx.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapFPCount_jx[strTemp] = settemp;
        }
        else
        {
            set<QString> settemp = mapFPCount_jx[strTemp];
            settemp.insert(strFPHM);
            mapFPCount_jx[strTemp] = settemp;
        }
        if (mapJSHJ_jx.find(strTemp) == mapJSHJ_jx.end())
            mapJSHJ_jx[strTemp] = info.strJSHJ.toDouble();
        else
            mapJSHJ_jx[strTemp] += info.strJSHJ.toDouble();
    }

    vector<int> vecColorIndex;
    for (int i=1; i<=10; ++i)
    {
        vecColorIndex.push_back(i);
    }
    QStringList lstColor;
    lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2"});
    vecAllLine.push_back("            <h2 class=\"sub-title\">核心数据概览</h2>");
    if (!vecFPInfo_xx.empty() && !vecFPInfo_jx.empty())
        vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-6 mb-10\">");
    else
        vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-2 lg:grid-cols-2 gap-6 mb-10\">");
    int nColorIndex = 0;
    int nRandom     = 0;
    QString strValue, strValue2;
    if (!vecFPInfo_xx.empty())
    {
        nRandom     = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nColorIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nColorIndex);
        strValue.sprintf("%d 张", setFPHM_xx.size());
        strValue2.sprintf("其中包含 %d 条明细", vecFPInfo_xx.size());
        vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\" style=\"border: 1px solid rgba(218, 218, 218, 0.7);\">\n"
                             "                    <div class=\"flex items-center mb-3\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full flex items-center justify-center mr-3\" style=\"background-color: "
                             + CWTJ_Base::hexToRgba(lstColor.at(nColorIndex-1), 0.1) + ";\">\n"
                             "                            <i class=\"fa fa-clone text-tt" + strTemp + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-gray-700\">销项发票数量</h3>\n"
                             "                    </div>\n"
                             "                    <p class=\"text-4xl font-bold text-tt" + strTemp + " mb-2\">" + strValue + "</p>\n"
                             "                    <p class=\"text-sm text-gray-600\">" + strValue2 + "</p>\n"
                             "                </div>");

        nRandom     = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nColorIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nColorIndex);
        strValue = CWTJ_Base::GetLocaleDouble(dxxjshj);
        strValue2 = CWTJ_Base::GetLocaleDouble(dxxje);
        vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\" style=\"border: 1px solid rgba(218, 218, 218, 0.7);\">\n"
                             "                    <div class=\"flex items-center mb-3\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full flex items-center justify-center mr-3\" style=\"background-color:"
                             + CWTJ_Base::hexToRgba(lstColor.at(nColorIndex-1), 0.1) + ";\">\n"
                             "                            <i class=\"fa fa-cc-discover text-tt" + strTemp + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-gray-700\">销项含税总金额</h3>\n"
                             "                    </div>\n"
                             "                    <p class=\"text-4xl font-bold text-tt" + strTemp + " mb-2\">￥" + strValue + "元</p>\n"
                             "                    <p class=\"text-sm text-gray-600\">不含税金额：￥" + strValue2 + "元</p>\n"
                             "                </div>");
    }
    if (!vecFPInfo_jx.empty())
    {
        nRandom     = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nColorIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nColorIndex);
        strValue.sprintf("%d 张", setFPHM_jx.size());
        strValue2.sprintf("其中包含 %d 条明细", vecFPInfo_jx.size());
        vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\" style=\"border: 1px solid rgba(218, 218, 218, 0.7);\">\n"
                             "                    <div class=\"flex items-center mb-3\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full flex items-center justify-center mr-3\" style=\"background-color: "
                             + CWTJ_Base::hexToRgba(lstColor.at(nColorIndex-1), 0.1) + ";\">\n"
                             "                            <i class=\"fa fa-clone text-tt" + strTemp + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-gray-700\">进项发票数量</h3>\n"
                             "                    </div>\n"
                             "                    <p class=\"text-4xl font-bold text-tt" + strTemp + " mb-2\">" + strValue + "</p>\n"
                             "                    <p class=\"text-sm text-gray-600\">" + strValue2 + "</p>\n"
                             "                </div>");

        nRandom     = CWTJ_Base::GetRandomInt(vecColorIndex.size()-1);
        nColorIndex = vecColorIndex.at(nRandom);
        vecColorIndex.erase(vecColorIndex.begin()+nRandom);
        strTemp.sprintf("%d", nColorIndex);
        strValue = CWTJ_Base::GetLocaleDouble(djxjshj);
        strValue2 = CWTJ_Base::GetLocaleDouble(djxje);
        vecAllLine.push_back("                <div class=\"stat-item stat-" + strTemp + " bg-white p-5 rounded-xl shadow-sm hover:shadow-md\" style=\"border: 1px solid rgba(218, 218, 218, 0.7);\">\n"
                             "                    <div class=\"flex items-center mb-3\">\n"
                             "                        <div class=\"w-10 h-10 rounded-full flex items-center justify-center mr-3\" style=\"background-color:"
                             + CWTJ_Base::hexToRgba(lstColor.at(nColorIndex-1), 0.1) + ";\">\n"
                             "                            <i class=\"fa fa-cc-discover text-tt" + strTemp + "\"></i>\n"
                             "                        </div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-gray-700\">进项含税总金额</h3>\n"
                             "                    </div>\n"
                             "                    <p class=\"text-4xl font-bold text-tt" + strTemp + " mb-2\">￥" + strValue + "元</p>\n"
                             "                    <p class=\"text-sm text-gray-600\">不含税金额：￥" + strValue2 + "元</p>\n"
                             "                </div>");
    }
    vecAllLine.push_back("            </div>");

    bool bHaveMultiMonth = false;
    if (setMonth_xx.size()>1 || setMonth_jx.size()>1)
        bHaveMultiMonth = true;
    else
    {
        QString strXXMonth, strJXMonth;
        if (!setMonth_xx.empty())
            strXXMonth = *(setMonth_xx.begin());
        if (!setMonth_jx.empty())
            strJXMonth = *(setMonth_jx.begin());
        if (strXXMonth != strJXMonth)
            bHaveMultiMonth = true;
    }
    if (!bHaveMultiMonth) // 不存在多个月份的情况
    {
        mapFPCount_xx.clear();
        mapJSHJ_xx.clear();
        for (JXX_FP_INFO info : vecFPInfo_xx)
        {
            if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
                strFPHM = info.strFPDM + "-" + info.strFPHM;
            else
                strFPHM = info.strSDHM;

            strTemp = info.strKPRQ.left(10);
            if (mapFPCount_xx.find(strTemp) == mapFPCount_xx.end())
            {
                set<QString> settemp;
                settemp.insert(strFPHM);
                mapFPCount_xx[strTemp] = settemp;
            }
            else
            {
                set<QString> settemp = mapFPCount_xx[strTemp];
                settemp.insert(strFPHM);
                mapFPCount_xx[strTemp] = settemp;
            }
            if (mapJSHJ_xx.find(strTemp) == mapJSHJ_xx.end())
                mapJSHJ_xx[strTemp] = info.strJSHJ.toDouble();
            else
                mapJSHJ_xx[strTemp] += info.strJSHJ.toDouble();
        }
        mapFPCount_jx.clear();
        mapJSHJ_jx.clear();
        for (JXX_FP_INFO info : vecFPInfo_jx)
        {
            if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
                strFPHM = info.strFPDM + "-" + info.strFPHM;
            else
                strFPHM = info.strSDHM;

            strTemp = info.strKPRQ.left(10);
            if (mapFPCount_jx.find(strTemp) == mapFPCount_jx.end())
            {
                set<QString> settemp;
                settemp.insert(strFPHM);
                mapFPCount_jx[strTemp] = settemp;
            }
            else
            {
                set<QString> settemp = mapFPCount_jx[strTemp];
                settemp.insert(strFPHM);
                mapFPCount_jx[strTemp] = settemp;
            }
            if (mapJSHJ_jx.find(strTemp) == mapJSHJ_jx.end())
                mapJSHJ_jx[strTemp] = info.strJSHJ.toDouble();
            else
                mapJSHJ_jx[strTemp] += info.strJSHJ.toDouble();
        }
    }
    set<QString> setTotalTime;
    for (map<QString, double>::iterator it=mapJSHJ_xx.begin(); it!=mapJSHJ_xx.end(); ++it)
    {
        setTotalTime.insert(it->first);
    }
    for (map<QString, double>::iterator it=mapJSHJ_jx.begin(); it!=mapJSHJ_jx.end(); ++it)
    {
        setTotalTime.insert(it->first);
    }
    strLine = "    fpzs_categories = ["; // 发票走势
    for (set<QString>::iterator it=setTotalTime.begin(); it!=setTotalTime.end(); ++it)
    {
        strLine += "\"" + *it + "\", ";
    }
    strLine += "]";
    vecAllChart.push_back(strLine);
    if (!vecFPInfo_xx.empty())
    {
        strLine = "    fpzs_data_xx = [";
        strLine2 = "    fpjshj_data_xx = [";
        for (set<QString>::iterator it=setTotalTime.begin(); it!=setTotalTime.end(); ++it)
        {
            if (mapFPCount_xx.find(*it) == mapFPCount_xx.end())
                strLine += "0, ";
            else
            {
                strTemp.sprintf("%d", mapFPCount_xx.find(*it)->second.size());
                strLine += strTemp + ", ";
            }

            if (mapJSHJ_xx.find(*it) == mapJSHJ_xx.end())
                strLine2 += "0.0, ";
            else
            {
                strTemp = GetCutZeroDouble(mapJSHJ_xx.find(*it)->second);
                strLine2 += strTemp + ", ";
            }
        }
        strLine += "]";
        strLine2 += "]";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back(strLine2);
    }
    if (!vecFPInfo_jx.empty())
    {
        strLine = "    fpzs_data_jx = [";
        strLine2 = "    fpjshj_data_jx = [";
        for (set<QString>::iterator it=setTotalTime.begin(); it!=setTotalTime.end(); ++it)
        {
            if (mapFPCount_jx.find(*it) == mapFPCount_jx.end())
                strLine += "0, ";
            else
            {
                strTemp.sprintf("%d", mapFPCount_jx.find(*it)->second.size());
                strLine += strTemp + ", ";
            }

            if (mapJSHJ_jx.find(*it) == mapJSHJ_jx.end())
                strLine2 += "0.0, ";
            else
            {
                strTemp = GetCutZeroDouble(mapJSHJ_jx.find(*it)->second);
                strLine2 += strTemp + ", ";
            }
        }
        strLine += "]";
        strLine2 += "]";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back(strLine2);
    }
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    vecAllChart.push_back("    bar_fpzs = (\n"
                          "        Bar(init_opts=opts.InitOpts(theme=\"light\", width=\"1000px\"))\n"
                          "        .add_xaxis(fpzs_categories)");
    if (!vecFPInfo_xx.empty())
        vecAllChart.push_back("        .add_yaxis(\"销项\", fpzs_data_xx,\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor3 + "\", border_width=0),\n"
                              "            label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_width=35)");
    if (!vecFPInfo_jx.empty())
        vecAllChart.push_back("        .add_yaxis(\"进项\", fpzs_data_jx,\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor4 + "\", border_width=0),\n"
                              "            label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_width=35)");
    vecAllChart.push_back("        .set_global_opts(legend_opts=opts.LegendOpts(pos_left=\"85%\", pos_top=\"3%\"), "
                          "title_opts=opts.TitleOpts(title=\"发票张数走势\", subtitle=\"单位：张\", pos_left=\"44%\", pos_top=\"1%\"), "
                          "xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=0)))\n"
                          "    )");
    vecAllChart.push_back("    bar_fpzs_html = bar_fpzs.render_embed()");
    vecAllLine.push_back("            <h2 class=\"sub-title\">发票张数走势</h2>");
    vecAllLine.push_back("            {bar_fpzs_html}");
    vecAllChart.push_back("    fpjshj_line = (\n"
                          "        Line(init_opts=opts.InitOpts(theme=\"light\", width=\"1000px\", height=\"500px\"))\n"
                          "        .add_xaxis(fpzs_categories)");
    if (!vecFPInfo_xx.empty())
        vecAllChart.push_back("        .add_yaxis(\"销项\", fpjshj_data_xx, color=\"" + strColor1 + "\", label_opts=opts.LabelOpts(position='top', distance=3, font_size=14, "
                          "font_weight=\"bold\", formatter=\"{@[1]}元\"),\n"
                          "            linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True, areastyle_opts=opts.AreaStyleOpts(color=\"" + strColor1 + "\", opacity=0.1))");
    if (!vecFPInfo_jx.empty())
        vecAllChart.push_back("        .add_yaxis(\"进项\", fpjshj_data_jx, color=\"" + strColor2 + "\", label_opts=opts.LabelOpts(position='bottom', distance=3, font_size=14, "
                          "font_weight=\"bold\", formatter=\"{@[1]}元\"),\n"
                          "            linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True, areastyle_opts=opts.AreaStyleOpts(color=\"" + strColor2 + "\", opacity=0.1))");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"发票价税合计金额走势\", pos_left=\"40%\", pos_top=\"1%\",),"
                          " tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),\n"
                          "            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"金额（元）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),),\n"
                          "            xaxis_opts=opts.AxisOpts(name=\"时间\"), legend_opts=opts.LegendOpts(pos_top=\"5%\"),toolbox_opts=opts.ToolboxOpts(is_show=False))\n"
                          "        )\n"
                          "    fpjshj_line_html = fpjshj_line.render_embed()");
    vecAllLine.push_back("            <h2 class=\"sub-title\">发票价税合计金额走势</h2>");
    vecAllLine.push_back("            {fpjshj_line_html}");

    if (vecFPInfo_jx.empty())
        vecAllLine.push_back("            <h2 class=\"sub-title\">销项发票数量金额统计</h2>");
    else if (vecFPInfo_xx.empty())
        vecAllLine.push_back("            <h2 class=\"sub-title\">进项发票数量金额统计</h2>");
    else
        vecAllLine.push_back("            <h2 class=\"sub-title\">进销项发票数量金额统计</h2>");
    vecAllLine.push_back("            {grid_zsmxjetj_html}");

    QStringList lstTable;
    lstTable.append("项目");
    lstTable.append("发票张数(张)");
    lstTable.append("明细数量(条)");
    lstTable.append("金额统计(元)");
    lstTable.append("税额统计(元)");
    lstTable.append("价税合计(元)");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();
    if (!vecFPInfo_xx.empty())
    {
        lstTable.append("销项发票");
        strTemp.sprintf("%d", setFPHM_xx.size());
        lstTable.append(strTemp);
        strTemp.sprintf("%d", vecFPInfo_xx.size());
        lstTable.append(strTemp);
        lstTable.append(CWTJ_Base::GetLocaleDouble(dxxje));
        lstTable.append(CWTJ_Base::GetLocaleDouble(dxxse));
        lstTable.append(CWTJ_Base::GetLocaleDouble(dxxjshj));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }
    if (!vecFPInfo_jx.empty())
    {
        lstTable.append("进项发票");
        strTemp.sprintf("%d", setFPHM_jx.size());
        lstTable.append(strTemp);
        strTemp.sprintf("%d", vecFPInfo_jx.size());
        lstTable.append(strTemp);
        lstTable.append(CWTJ_Base::GetLocaleDouble(djxje));
        lstTable.append(CWTJ_Base::GetLocaleDouble(djxse));
        lstTable.append(CWTJ_Base::GetLocaleDouble(djxjshj));
        vecTContent.push_back(lstTable);
        lstTable.clear();
    }
    set<int> setHighLight;
    vector<QString> vecTable;
    if (!vecFPInfo_xx.empty() && !vecFPInfo_jx.empty())
        vecTable = CWTJ_Base::GetTableHtml("进销项发票统计", vecTContent, setHighLight, etheme_lively);
    else if (!vecFPInfo_xx.empty())
        vecTable = CWTJ_Base::GetTableHtml("销项发票统计", vecTContent, setHighLight, etheme_lively);
    else
        vecTable = CWTJ_Base::GetTableHtml("进项发票统计", vecTContent, setHighLight, etheme_lively);
    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    if (!vecFPInfo_xx.empty())
    {
        strLine = "    xx_zsmx_values = [";
        strTemp.sprintf("%d", setFPHM_xx.size());
        strLine += strTemp;
        strLine += ", ";
        strTemp.sprintf("%d", vecFPInfo_xx.size());
        strLine += strTemp;
        strLine += "]";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("    xx_zsmx_color = \"" + strColor1 + "\"");
        vecAllChart.push_back("    xx_jetj_values = [" + GetCutZeroDouble(dxxje) + ", " + GetCutZeroDouble(dxxse) + ", " + GetCutZeroDouble(dxxjshj) + "]");
        vecAllChart.push_back("    xx_jetj_color = \"" + strColor2 + "\"");
    }
    if (!vecFPInfo_jx.empty())
    {
        strLine = "    jx_zsmx_values = [";
        strTemp.sprintf("%d", setFPHM_jx.size());
        strLine += strTemp;
        strLine += ", ";
        strTemp.sprintf("%d", vecFPInfo_jx.size());
        strLine += strTemp;
        strLine += "]";
        vecAllChart.push_back(strLine);
        vecAllChart.push_back("    jx_zsmx_color = \"" + strColor3 + "\"");
        vecAllChart.push_back("    jx_jetj_values = [" + GetCutZeroDouble(djxje) + ", " + GetCutZeroDouble(djxse) + ", " + GetCutZeroDouble(djxjshj) + "]");
        vecAllChart.push_back("    jx_jetj_color = \"" + strColor4 + "\"");
    }

    vecAllChart.push_back("    zsmx_labels = [\"发票张数\", \"明细数量\"]");
    vecAllChart.push_back("    jetj_labels = [\"金额合计\", \"税额合计\", \"价税合计\"]");
    vecAllChart.push_back("    zsmx_bar = (\n"
                          "        Bar()\n"
                          "        .add_xaxis(zsmx_labels)");
    if (!vecFPInfo_xx.empty())
        vecAllChart.push_back("        .add_yaxis(\"销项\", xx_zsmx_values,\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=xx_zsmx_color), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");
    if (!vecFPInfo_jx.empty())
        vecAllChart.push_back("        .add_yaxis(\"进项\", jx_zsmx_values,\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=jx_zsmx_color), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"发票统计\", pos_left=\"1%\", pos_top=\"1%\"),\n"
                          "            yaxis_opts=opts.AxisOpts(name=\"数量(张/条)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),\n"
                          "            legend_opts=opts.LegendOpts(pos_left=\"35%\", pos_top=\"3%\"),\n"
                          "            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=0))))");
    vecAllChart.push_back("    jetj_bar = (\n"
                          "        Bar()\n"
                          "        .add_xaxis(jetj_labels)");
    if (!vecFPInfo_xx.empty())
        vecAllChart.push_back("        .add_yaxis(\"销项统计\", xx_jetj_values,\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=xx_jetj_color), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");
    if (!vecFPInfo_jx.empty())
        vecAllChart.push_back("        .add_yaxis(\"进项统计\", jx_jetj_values,\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=jx_jetj_color), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"金额统计\", pos_left=\"51%\", pos_top=\"1%\"),\n"
                          "            yaxis_opts=opts.AxisOpts(name=\"金额(元)\"),\n"
                          "            toolbox_opts=opts.ToolboxOpts(is_show=False),\n"
                          "            legend_opts=opts.LegendOpts(pos_left=\"78%\", pos_top=\"3%\"),\n"
                          "            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=0))))");
    vecAllChart.push_back("    grid_zsmxjetj = (Grid(init_opts=opts.InitOpts(theme=\"light\", width=\"1000px\", height=\"400px\"))\n"
                          "        .add(zsmx_bar, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\"))\n"
                          "        .add(jetj_bar, grid_opts=opts.GridOpts(pos_left=\"55%\", pos_right=\"5%\")))\n"
                          "    grid_zsmxjetj_html = grid_zsmxjetj.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool CJxxtj::SFL_FX(vector<JXX_FP_INFO> &vecFPInfo_xx, vector<JXX_FP_INFO> &vecFPInfo_jx, ENUM_CWTJ_HY ehy,
                    vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    if (vecFPInfo_xx.empty() || vecFPInfo_jx.empty()) // 进销项有缺失，退出
        return true;

    bool bYBNSR = false;
    for (JXX_FP_INFO info : vecFPInfo_xx)
    {
        if (info.strSL.indexOf("13")==0 || info.strSL.indexOf("9")==0 || info.strSL.indexOf("6")==0)
        {
            bYBNSR = true;
            break;
        }
    }
    if (!bYBNSR) // 不是一般纳税人退出
        return true;

    map<QString, double> mapJXSE;
    GetJXSE(vecFPInfo_jx, mapJXSE); // 得到每个月份的进项税额是多少
    double djxse = 0.0f;
    for (map<QString, double>::iterator it=mapJXSE.begin(); it!=mapJXSE.end(); ++it)
    {
        djxse += it->second;
    }
    double dxxse = 0.0f;
    double dje   = 0.0f;
    map<QString, double> mapXXSE;
    map<QString, double> mapJE;
    QString strKPRQ;
    for (JXX_FP_INFO info : vecFPInfo_xx)
    {
        dxxse += info.strSE.toDouble();
        dje   += info.strJE.toDouble();

        strKPRQ = info.strKPRQ.left(7);
        if (mapXXSE.find(strKPRQ) == mapXXSE.end())
            mapXXSE[strKPRQ] = info.strSE.toDouble();
        else
            mapXXSE[strKPRQ] += info.strSE.toDouble();

        if (mapJE.find(strKPRQ) == mapJE.end())
            mapJE[strKPRQ] = info.strJE.toDouble();
        else
            mapJE[strKPRQ] += info.strJE.toDouble();
    }
    if (dje == 0.0f)
        return true;

    vector<QString> vecKPMonth;
    for (map<QString, double>::iterator it=mapJXSE.begin(); it!=mapJXSE.end(); ++it)
    {
        for (map<QString, double>::iterator itxx=mapXXSE.begin(); itxx!=mapXXSE.end(); ++itxx)
        {
            if (it->first == itxx->first)
            {
                vecKPMonth.push_back(it->first);
                break;
            }
        }
    }
    if (vecKPMonth.empty())
        return true;

    map<QString, double> mapsfl;
    for (QString strMonth : vecKPMonth)
    {
        double dmonthxxse = 0.0f;
        double dmonthjxse = 0.0f;
        double dmonthje   = 0.0f;

        for (map<QString, double>::iterator it=mapJXSE.begin(); it!=mapJXSE.end(); ++it)
        {
            if (it->first == strMonth)
            {
                dmonthjxse = it->second;
                break;
            }
        }

        for (map<QString, double>::iterator it=mapXXSE.begin(); it!=mapXXSE.end(); ++it)
        {
            if (it->first == strMonth)
            {
                dmonthxxse = it->second;
                break;
            }
        }

        for (map<QString, double>::iterator it=mapJE.begin(); it!=mapJE.end(); ++it)
        {
            if (it->first == strMonth)
            {
                dmonthje = it->second;
                break;
            }
        }

        if (dmonthje != 0.0f)
        {
            double dmonthsfl = (dmonthxxse-dmonthjxse)/dmonthje;
            mapsfl[strMonth] = dmonthsfl;
        }
    }
    if (mapsfl.empty())
        return true;

    double dsfl = (dxxse - djxse) / dje; // 计算出整体的税负率

    QString strHLFW; // 合理范围
    double dsflmin = 0.0f;
    double dsflmax = 0.0f;
    double dsflave = 0.0f;
    switch (ehy)
    {
    case ehy_KXP_LSY:
        strHLFW = "0.7%~2.5%";
        dsflmin = 0.7/100.0f;
        dsflmax = 2.5/100.0f;
        dsflave = (0.7+2.5)/200.0f;
        break;
    case ehy_ZZY:
        strHLFW = "2%~4.5%";
        dsflmin = 2.0/100.0f;
        dsflmax = 4.5/100.0f;
        dsflave = (2.0+4.5)/200.0f;
        break;
    case ehy_FDC:
        strHLFW = "3.5%~4.5%";
        dsflmin = 3.5/100.0f;
        dsflmax = 4.5/100.0f;
        dsflave = (3.5+4.5)/200.0f;
        break;
    case ehy_JZGC:
        strHLFW = "2.5%~3.5%";
        dsflmin = 2.5/100.0f;
        dsflmax = 3.5/100.0f;
        dsflave = (2.5+3.5)/200.0f;
        break;
    case ehy_RJ_HLW:
        strHLFW = "3%~5%";
        dsflmin = 3.0/100.0f;
        dsflmax = 5.0/100.0f;
        dsflave = (3.0+5.0)/200.0f;
        break;
    case ehy_SHFW:
        strHLFW = "2%~3.5%";
        dsflmin = 2.0/100.0f;
        dsflmax = 3.5/100.0f;
        dsflave = (2.0+3.5)/200.0f;
        break;
    case ehy_XDFW:
        strHLFW = "2.5%~4.5%";
        dsflmin = 2.5/100.0f;
        dsflmax = 4.5/100.0f;
        dsflave = (2.5+4.5)/200.0f;
        break;
    case ehy_YL:
        strHLFW = "2.5%~6%";
        dsflmin = 2.5/100.0f;
        dsflmax = 6.0/100.0f;
        dsflave = (2.5+6.0)/200.0f;
        break;
    case ehy_JR:
        strHLFW = "3%~5%";
        dsflmin = 3.0/100.0f;
        dsflmax = 5.0/100.0f;
        dsflave = (3.0+5.0)/200.0f;
        break;
    case ehy_QT:
        strHLFW = "2%~4%";
        dsflmin = 2.0/100.0f;
        dsflmax = 4.0/100.0f;
        dsflave = (2.0+4.0)/200.0f;
        break;
    default:
        break;
    }

    vecAllLine.push_back("            <h2 class=\"sub-title\">增值税税负率分析</h2>");
    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    QString strTemp, strLine, strValue, strTitle;
    strTitle = "整体增值税税负率(行业合理范围：" + strHLFW + ")";
    strTemp.sprintf("%.4f", dsfl);
    CutDoubleStringTailZero(strTemp);
    vecAllChart.push_back("    total_sfl_ratio = " + strTemp);
    vecAllChart.push_back("    liquid_total_sfl = (");
    vecAllChart.push_back("        Liquid()");
    vecAllChart.push_back("        .add(\"整体增值税税负率\", [total_sfl_ratio], center=[\"27%\", \"50%\"], is_outline_show=True,");
    vecAllChart.push_back("            label_opts=opts.LabelOpts(font_size=36, formatter=JsCode(\"function (param) { return (param.value * 100).toFixed(2) + '%'; }\"), "
                          "position=\"inside\",), color=[\"" + strColor1 + "\"])");
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + strTitle + "\", pos_left=\"7%\", pos_top=\"1%\"),  ");
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(formatter=JsCode(\"\"\"function(params) {");
    vecAllChart.push_back("                        if (typeof params.value === 'number') {return '增值税税负率: ' + (params.value * 100).toFixed(2) + '%';}");
    vecAllChart.push_back("                        else if (typeof params.rawData === 'number') {return '增值税税负率: ' + (params.rawData * 100).toFixed(2) + '%';}");
    vecAllChart.push_back("                        return '增值税税负率: 未知';}\"\"\")),");
    vecAllChart.push_back("            toolbox_opts=opts.ToolboxOpts(is_show=False))");
    vecAllChart.push_back("    )");

    double dmin = 10000000.0f;
    double dmax = -10000000.0f;
    strLine  = "    sfl_categories = [";
    strValue = "    sfl_data = [";
    for (map<QString, double>::iterator it=mapsfl.begin(); it!=mapsfl.end(); ++it)
    {
        strLine += "\"" + it->first + "\", ";
        strTemp.sprintf("%.2f", it->second*100.0f);
        CutDoubleStringTailZero(strTemp);
        strValue += strTemp + ", ";

        if (it->second > dmax)
            dmax = it->second;
        if (it->second < dmin)
            dmin = it->second;
    }
    if (dsflmax > dmax)
        dmax = dsflmax;
    if (dsflmin < dmin)
        dmin = dsflmin;
    QString strMin, strMax;
    strMin.sprintf("%d", getNextSmallerInteger(dmin*100.0f));
    strMax.sprintf("%d", getNextGreaterInteger(dmax*100.0f));
    strLine += "]";
    strValue += "]";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back(strValue);
    vecAllChart.push_back("    UPPER_LIMIT = " + GetCutZeroDouble(dsflmax*100.0f));
    vecAllChart.push_back("    LOWER_LIMIT = " + GetCutZeroDouble(dsflmin*100.0f));
    vecAllChart.push_back("    sfl_line = (\n"
                          "        Line()\n"
                          "        .add_xaxis(sfl_categories)\n"
                          "        .add_yaxis(\"每月税负率\", sfl_data, color=\"" + strColor2 + "\", label_opts=opts.LabelOpts(position='bottom', distance=3, font_size=13, "
                          "font_weight=\"bold\", formatter=\"{@[1]}%\"),\n"
                          "            linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)\n"
                          "        .add_yaxis(\"上限\", [UPPER_LIMIT] * len(sfl_categories), color=\"#FF4D4F\", is_smooth=False, linestyle_opts=opts.LineStyleOpts(width=2, type_=\"dashed\"),\n"
                          "            label_opts=opts.LabelOpts(position=\"top\", font_size=11, formatter=\"" + GetCutZeroDouble(dsflmax*100.0f) + "%\"))\n"
                          "        .add_yaxis(\"下限\", [LOWER_LIMIT] * len(sfl_categories), color=\"#F7BA1E\", is_smooth=False, linestyle_opts=opts.LineStyleOpts(width=2, type_=\"dashed\"),\n"
                          "            label_opts=opts.LabelOpts(position=\"bottom\", font_size=11, formatter=\"" + GetCutZeroDouble(dsflmin*100.0f) + "%\"))\n"
                          "        .set_global_opts(title_opts=opts.TitleOpts(title=\"每月税负率数据\", pos_left=\"67%\", pos_top=\"1%\",), "
                          "tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),\n"
                          "            yaxis_opts=opts.AxisOpts(type_=\"value\", name=\"百分比\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"), "
                          "min_=" + strMin + ", max_=" + strMax + "),\n"
                          "            xaxis_opts=opts.AxisOpts(name=\"月份\"), legend_opts=opts.LegendOpts(pos_top=\"7%\", pos_left=\"67%\"), "
                          "toolbox_opts=opts.ToolboxOpts(is_show=False))\n"
                          "        )");
    vecAllChart.push_back("    grid_sfl = Grid(init_opts=opts.InitOpts(theme=\"light\", width=\"1000px\", height=\"500px\"))");
    vecAllChart.push_back("    grid_sfl.add(\n"
                          "        sfl_line,\n"
                          "        grid_opts=opts.GridOpts(pos_left=\"54%\", pos_right=\"5%\", pos_top=\"12%\", pos_bottom=\"8%\")\n"
                          "    )");
    vecAllChart.push_back("    grid_sfl.add(liquid_total_sfl, grid_opts=opts.GridOpts(pos_left=\"5%\", pos_right=\"55%\", pos_bottom=\"8%\", is_contain_label=True))");
    vecAllChart.push_back("    grid_sfl_html = grid_sfl.render_embed()");

    map<QString, double> mapsfldx, mapsflgg; // 税负率低下和税负率过高
    for (map<QString, double>::iterator it=mapsfl.begin(); it!=mapsfl.end(); ++it)
    {
        if (it->second < dsflmin)
            mapsfldx[it->first] = it->second;
        else if (it->second > dsflmax)
            mapsflgg[it->first] = it->second;
    }
    vecAllLine.push_back("            {grid_sfl_html}");
    vecAllLine.push_back("            <div class=\"mb-3\">\n"
                         "                <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">\n"
                         "                    <div style=\"background-color: #fafaf7; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #bdaca4; box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">\n"
                         "                        <h3 style=\"color: #1e40af; font-weight: 600; font-size: 1.0rem; margin-bottom: 1rem; display: flex; align-items: center;\">\n"
                         "                            <i class=\"fa fa-search text-primary mr-2\" style=\"font-size: 1.2rem;\"></i>增值税税负率计算方法说明\n"
                         "                        </h3>\n"
                         "                        <div style=\"padding-left: 0.25rem;\">\n"
                         "                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                         "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">1</span>\n"
                         "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">税负率=(销项税额-进项税额)÷不含税销售额</p>\n"
                         "                            </div>\n"
                         "                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                         "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">2</span>\n"
                         "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">以上计算公式中的进项税额，一般情况下指取得的进项专票部分的税额</p>\n"
                         "                            </div>\n"
                         "                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                         "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">3</span>\n"
                         "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">取得的进项专票中，简易计税的建筑服务、免税教育服务、贷款服务、餐饮服务、居民日常服务、娱乐服务不能抵扣；"
                         "从农户、收购企业取得的农产品用于销售的，其中免税发票和3%专票，按9%计算抵扣；如果取得农产品用于职工福利，即使是专票也无法抵扣；旅客运输服务发票和铁路电子客票按税额直接抵扣</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>");
    if (mapsfldx.empty() && mapsflgg.empty())
        vecAllLine.push_back("                    <div style=\"background-color: #edffed; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #6bcc69; box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">");
    else if (mapsfldx.empty())
        vecAllLine.push_back("                    <div style=\"background-color: #fffbe6; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #ffbc52; box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">");
    else
        vecAllLine.push_back("                    <div style=\"background-color: #fdebea; border-radius: 0.75rem; padding: 1.25rem; margin-bottom: 0.5rem; border: 1px solid #e53c2f; box-shadow: 0 2px 4px rgba(59, 130, 246, 0.05);\">");
    vecAllLine.push_back("                        <h3 style=\"color: #1e40af; font-weight: 600; font-size: 1.0rem; margin-bottom: 1rem; display: flex; align-items: center;\">\n"
                         "                            <i class=\"fa fa-search text-primary mr-2\" style=\"font-size: 1.2rem;\"></i>税负率指标评价\n"
                         "                        </h3>\n"
                         "                        <div style=\"padding-left: 0.25rem;\">");
    if (mapsfldx.empty() && mapsflgg.empty())
        vecAllLine.push_back("                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                             "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">1</span>\n"
                             "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">增值税税负率均处于行业合理范围之内，请继续保持</p>\n"
                             "                            </div>");
    else if (mapsfldx.empty())
    {
        strLine = "其中";
        for (map<QString, double>::iterator it=mapsflgg.begin(); it!=mapsflgg.end(); ++it)
        {
            strLine += it->first + "、";
        }
        strLine = strLine.left(strLine.length()-1);
        strLine += "的税负率高于行业水平上限，增值税如果税负率长期过高，可能是企业存在进项少、专票占比低、抵扣不足导致，高税负本身并不违规，但需有合理商业理由和完整证据链";
        vecAllLine.push_back("                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                             "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">1</span>\n"
                             "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">" + strLine + "</p>\n"
                             "                            </div>");
    }
    else
    {
        if (!mapsfldx.empty())
        {
            strLine = "其中";
            for (map<QString, double>::iterator it=mapsfldx.begin(); it!=mapsfldx.end(); ++it)
            {
                strLine += it->first + "、";
            }
            strLine = strLine.left(strLine.length()-1);
            strLine += "的税负率低于行业水平下限，增值税税负率过低会触发金税四期预警，会怀疑存在进项虚抵、隐匿收入等违规行为，面临税务约谈、稽查、补税罚款、信用降级等风险，还可能因此承担刑事责任；"
                       "企业应建立税负率预警机制，设定阈值（如偏离行业均值 ±20%），每月复盘，同时制定发票管理流程，确保开票、抵扣、申报全流程合规；规范成本核算，避免虚增";
            vecAllLine.push_back("                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                                 "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">1</span>\n"
                                 "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">" + strLine + "</p>\n"
                                 "                            </div>");
        }
        if (!mapsflgg.empty())
        {
            strLine = "其中";
            for (map<QString, double>::iterator it=mapsflgg.begin(); it!=mapsflgg.end(); ++it)
            {
                strLine += it->first + "、";
            }
            strLine = strLine.left(strLine.length()-1);
            strLine += "的税负率高于行业水平上限，增值税如果税负率长期过高，可能是企业存在进项少、专票占比低、抵扣不足导致，高税负本身并不违规，但需有合理商业理由和完整证据链";
            vecAllLine.push_back("                            <div style=\"display: flex; margin-bottom: 0.75rem; line-height: 1.5; font-size: 0.9rem;\">\n"
                                 "                                <span class=\"flex-shrink-0 w-5 h-5 bg-primary text-white rounded-full flex items-center justify-center mr-2 mt-0.5 text-xs\">1</span>\n"
                                 "                                <p style=\"margin: 0; color: #374151; font-size: 0.95rem;\">" + strLine + "</p>\n"
                                 "                            </div>");
        }
    }
    vecAllLine.push_back("                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");

    return true;
}

// 哪些普票能抵扣：30101、30102、30103、30104这些运输服务类；101开头的农产品，按9%计算抵扣，注意取的是金额部分来按9%计算抵扣
// 即使是专票也不能抵扣的情形：用于简易计税的建筑服务305、免税的教育服务30702；职工食堂采购101、餐饮3070401；管理不善导致的货物丢失109、违法被没收的不动产501
// 服务类不可抵扣：贷款服务30601、餐饮服务3070401、居民日常服务30705、娱乐服务30703
//
// 农产品发票能否计算抵扣，2步判断法：
// 1）看销售方名称，如果是“商贸”、“供应链”、“贸易”、“食品”、“销售”之类的公司，如果开的9%的专票，按票面税额抵扣，9%普票不能抵扣，如果是免税发票，也不能计算抵扣；其他销售方名称开的免税发票，可以计算抵扣
// 2）9%、13%的，都是凭票抵扣；3%的专票，按发票金额的9%计算抵扣；1%的专票只按1%抵扣；
// 3）非商贸供应链开的3%或1%的普票，一般不能抵扣，因为对方大概率卖的不是自产农产品，只有在开免税的时候，才能计算抵扣
//
// 农产品的发票，到底是用于生产销售，还是员工福利，可以看企业名称关键字：
// 企业名称如果含有加工、制造、生产、酿造、提炼、萃取、烘焙、腌制、罐头、食品、粮油、肉制品、禽蛋、乳业、饲料、宠物食品、生物科技、生化、药业、制药、农工贸、产加销、农业开发等
// 像上面这些企业的农产品进项发票，可以认为可以抵扣
void CJxxtj::GetJXSE(vector<JXX_FP_INFO> &vecFPInfo_jx, map<QString, double> &mapJXSE)
{
    QStringList lstQYTZ = {"加工", "制造", "生产", "酿造", "提炼", "萃取", "烘焙", "腌制", "罐头", "食品", "粮油", "肉制品", "禽蛋",
                           "乳业", "饲料", "宠物食品", "生物科技", "生化", "药业", "制药", "农工贸", "产加销", "农业开发"};
    QString strGMFMC;
    if (!vecFPInfo_jx.empty())
        strGMFMC = vecFPInfo_jx.at(0).strGFMC;
    bool bSCJGQY = false; // 是否是生产加工企业
    for (int i=0; i<lstQYTZ.count(); ++i)
    {
        if (strGMFMC.contains(lstQYTZ.at(i)))
        {
            bSCJGQY = true;
            break;
        }
    }

    QString strKPRQ;
    for (JXX_FP_INFO info : vecFPInfo_jx)
    {
        if (info.strFPPZ.indexOf("专用") >= 0) // 专票
        {
            if (info.strSSFLBM.indexOf("305")==0 || info.strSSFLBM.indexOf("30702")==0 /*|| info.strSSFLBM.indexOf("109")==0 || info.strSSFLBM.indexOf("501")==0*/
                    || info.strSSFLBM.indexOf("30601")==0 || info.strSSFLBM.indexOf("3070401")==0 || info.strSSFLBM.indexOf("30705")==0 || info.strSSFLBM.indexOf("30703")==0)
            {
                //qDebug() << "不允许抵扣的发票：" << info.strSDHM;
                continue;
            }
            else if (info.strSSFLBM.indexOf("101")==0 && bSCJGQY) // 是生产加工型的企业，购进农产品才认为可以抵扣
            {
                if (info.strSL.indexOf("3%") == 0) // 取得3%的农产品专票，按9%计算抵扣
                {
                    strKPRQ = info.strKPRQ.left(7);
                    if (mapJXSE.find(strKPRQ) == mapJXSE.end())
                        mapJXSE[strKPRQ] = info.strJE.toDouble()*0.09;
                    else
                        mapJXSE[strKPRQ] += info.strJE.toDouble()*0.09;
                }
                else // 其他税率的专票，按票面税率抵扣，主要包括9%和1%
                {
                    strKPRQ = info.strKPRQ.left(7);
                    if (mapJXSE.find(strKPRQ) == mapJXSE.end())
                        mapJXSE[strKPRQ] = info.strSE.toDouble();
                    else
                        mapJXSE[strKPRQ] += info.strSE.toDouble();
                }
            }
            else if (info.strSSFLBM.indexOf("101")==0 && !bSCJGQY) // 非生产加工型的企业，购进农产品专票不能抵扣，一般会认为是用于职工福利了
                continue;
            else
            {
                strKPRQ = info.strKPRQ.left(7);
                if (mapJXSE.find(strKPRQ) == mapJXSE.end())
                    mapJXSE[strKPRQ] = info.strSE.toDouble();
                else
                    mapJXSE[strKPRQ] += info.strSE.toDouble();
            }
        }
        else // 普票
        {
            if (info.strSL.indexOf("免税")==0 && info.strSSFLBM.indexOf("101")==0 && bSCJGQY) // 免税的农产品发票，是生产加工型的企业，从非商贸企业取得的免税发票，可以计算抵扣
            {
                QStringList lstXFTZ = {"商贸", "供应链", "贸易", "食品", "销售"}; // 销方特征
                bool bSMQY = false; // 是否是商贸企业
                for (int i=0; i<lstXFTZ.count(); ++i)
                {
                    if (info.strXFMC.contains(lstXFTZ.at(i)))
                    {
                        bSMQY = true;
                        break;
                    }
                }

                if (info.strTDYWLX.contains("自产自销") || info.strTDYWLX.contains("收购") || !bSMQY)
                {
                    strKPRQ = info.strKPRQ.left(7);
                    if (mapJXSE.find(strKPRQ) == mapJXSE.end())
                        mapJXSE[strKPRQ] = info.strJE.toDouble()*0.09;
                    else
                        mapJXSE[strKPRQ] += info.strJE.toDouble()*0.09;
                }
                else
                    continue;
            }
            else if (info.strTDYWLX.indexOf("铁路电子客票")>=0 || info.strTDYWLX.indexOf("旅客运输服务")>=0)
            {
                strKPRQ = info.strKPRQ.left(7);
                if (mapJXSE.find(strKPRQ) == mapJXSE.end())
                    mapJXSE[strKPRQ] = info.strSE.toDouble();
                else
                    mapJXSE[strKPRQ] += info.strSE.toDouble();
            }
            else
                continue;
        }
    }

    /*for (map<QString, double>::iterator it=mapJXSE.begin(); it!=mapJXSE.end(); ++it)
    {
        qDebug() << it->first << ": " << it->second;
    }*/
}

bool CJxxtj::XX_FX(vector<JXX_FP_INFO> &vecFPInfo_xx, ENUM_CWTJ_HY ehy, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    if (vecFPInfo_xx.empty())
        return true;

    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-chevron-circle-up text-primary mr-3\"></i>销项分析");
    vecAllLine.push_back("            </h1>");

    XX_SPFX(vecFPInfo_xx, ehy, vecAllChart, vecAllLine, strError);
    XX_ZBFX(vecFPInfo_xx, ehy, vecAllChart, vecAllLine, strError);
    vecAllLine.push_back("        </div>");

    return true;
}

bool CJxxtj::JX_FX(vector<JXX_FP_INFO> &vecFPInfo_jx, ENUM_CWTJ_HY ehy, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    if (vecFPInfo_jx.empty())
        return true;

    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-chevron-circle-down text-primary mr-3\"></i>进项分析");
    vecAllLine.push_back("            </h1>");

    JX_SPFX(vecFPInfo_jx, ehy, vecAllChart, vecAllLine, strError);
    JX_ZBFX(vecFPInfo_jx, ehy, vecAllChart, vecAllLine, strError);
    vecAllLine.push_back("        </div>");

    return true;
}

bool CJxxtj::JX_SPFX(vector<JXX_FP_INFO> &vecFPInfo_jx, ENUM_CWTJ_HY ehy, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    map<QString, double> mapSPDL, mapSPXL; // 商品大类和商品小类
    map<QString, set<QString> > mapSPDLFPCount, mapSPXLFPCount;
    map<QString, double> mapXSFMC;
    map<QString, set<QString> > mapXSFMCFPCount;
    double djshj = 0.0f;
    for (JXX_FP_INFO info : vecFPInfo_jx)
    {
        QString strSPMC = info.strSPMC;
        int nIndex = strSPMC.indexOf("*");
        if (nIndex < 0)
            continue;
        QString strTemp = strSPMC.right(strSPMC.length()-nIndex-1);
        nIndex = strTemp.indexOf("*");
        if (nIndex < 0)
            continue;

        djshj += info.strJSHJ.toDouble();

        QString strSPDL = strTemp.left(nIndex);
        QString strSPXL = strTemp.right(strTemp.length()-nIndex-1);

        if (mapSPDL.find(strSPDL) == mapSPDL.end())
            mapSPDL[strSPDL] = info.strJSHJ.toDouble();
        else
            mapSPDL[strSPDL] += info.strJSHJ.toDouble();
        if (mapSPXL.find(strSPXL) == mapSPXL.end())
            mapSPXL[strSPXL] = info.strJSHJ.toDouble();
        else
            mapSPXL[strSPXL] += info.strJSHJ.toDouble();

        QString strFPHM;
        if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
            strFPHM = info.strFPDM + "-" + info.strFPHM;
        else
            strFPHM = info.strSDHM;
        if (mapSPDLFPCount.find(strSPDL) == mapSPDLFPCount.end())
        {
            set<QString> setfphm;
            setfphm.insert(strFPHM);
            mapSPDLFPCount[strSPDL] = setfphm;
        }
        else
        {
            set<QString> setfphm = mapSPDLFPCount[strSPDL];
            setfphm.insert(strFPHM);
            mapSPDLFPCount[strSPDL] = setfphm;
        }
        if (mapSPXLFPCount.find(strSPXL) == mapSPXLFPCount.end())
        {
            set<QString> setfphm;
            setfphm.insert(strFPHM);
            mapSPXLFPCount[strSPXL] = setfphm;
        }
        else
        {
            set<QString> setfphm = mapSPXLFPCount[strSPXL];
            setfphm.insert(strFPHM);
            mapSPXLFPCount[strSPXL] = setfphm;
        }

        if (mapXSFMC.find(info.strXFMC) == mapXSFMC.end())
        {
            mapXSFMC[info.strXFMC] = info.strJSHJ.toDouble();
            set<QString> setfphm;
            setfphm.insert(strFPHM);
            mapXSFMCFPCount[info.strXFMC] = setfphm;
        }
        else
        {
            mapXSFMC[info.strXFMC] += info.strJSHJ.toDouble();
            set<QString> setfphm = mapXSFMCFPCount[info.strXFMC];
            setfphm.insert(strFPHM);
            mapXSFMCFPCount[info.strXFMC] = setfphm;
        }
    }

    if (djshj == 0.0f)
        return true;
    if (mapSPDL.empty() && mapSPXL.empty() && mapXSFMC.empty())
        return true;

    QString strTemp;
    if (!mapSPDL.empty())
    {
        strTemp.sprintf("%d", mapSPDL.size());
        vecAllLine.push_back("            <h2 class=\"sub-title\">采购商品大类排名（共 " + strTemp + " 种采购商品大类）</h2>");
        if (mapSPDL.size() >= 10)
            SPPM(mapSPDL, mapSPDLFPCount, djshj, "jxspdl_categories", "jxspdl_data", "jxspdl", "主要采购商品大类排名(Top10)", "商品大类名称",
                vecAllChart, vecAllLine, strError);
        else
            SPPM(mapSPDL, mapSPDLFPCount, djshj, "jxspdl_categories", "jxspdl_data", "jxspdl", "主要采购商品大类排名", "商品大类名称",
                vecAllChart, vecAllLine, strError);
    }
    if (!mapSPXL.empty())
    {
        strTemp.sprintf("%d", mapSPXL.size());
        vecAllLine.push_back("            <h2 class=\"sub-title\">采购商品小类排名（共 " + strTemp + " 种采购商品小类）</h2>");
        if (mapSPXL.size() >= 10)
            SPPM(mapSPXL, mapSPXLFPCount, djshj, "jxspxl_categories", "jxspxl_data", "jxspxl", "主要采购商品小类排名(Top10)", "商品小类名称",
                vecAllChart, vecAllLine, strError);
        else
            SPPM(mapSPXL, mapSPXLFPCount, djshj, "jxspxl_categories", "jxspxl_data", "jxspxl", "主要采购商品小类排名", "商品小类名称",
                vecAllChart, vecAllLine, strError);
    }
    if (!mapXSFMC.empty())
    {
        strTemp.sprintf("%d", mapXSFMC.size());
        vecAllLine.push_back("            <h2 class=\"sub-title\">主要供应商排名（共 " + strTemp + " 家供应商）</h2>");
        if (mapXSFMC.size() >= 10)
            SPPM(mapXSFMC, mapXSFMCFPCount, djshj, "jxgys_categories", "jxgys_data", "jxgys", "主要供应商排名(Top10)", "供应商名称",
                vecAllChart, vecAllLine, strError);
        else
            SPPM(mapXSFMC, mapXSFMCFPCount, djshj, "jxgys_categories", "jxgys_data", "jxgys", "主要供应商排名", "供应商名称",
                vecAllChart, vecAllLine, strError);
    }

    return true;
}

bool CJxxtj::XX_SPFX(vector<JXX_FP_INFO> &vecFPInfo_xx, ENUM_CWTJ_HY ehy, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    map<QString, double> mapSPDL, mapSPXL; // 商品大类和商品小类
    map<QString, set<QString> > mapSPDLFPCount, mapSPXLFPCount;
    map<QString, double> mapGMFMC;
    map<QString, set<QString> > mapGMFMCFPCount;
    double djshj = 0.0f;
    for (JXX_FP_INFO info : vecFPInfo_xx)
    {
        QString strSPMC = info.strSPMC;
        int nIndex = strSPMC.indexOf("*");
        if (nIndex < 0)
            continue;
        QString strTemp = strSPMC.right(strSPMC.length()-nIndex-1);
        nIndex = strTemp.indexOf("*");
        if (nIndex < 0)
            continue;

        djshj += info.strJSHJ.toDouble();

        QString strSPDL = strTemp.left(nIndex);
        QString strSPXL = strTemp.right(strTemp.length()-nIndex-1);

        if (mapSPDL.find(strSPDL) == mapSPDL.end())
            mapSPDL[strSPDL] = info.strJSHJ.toDouble();
        else
            mapSPDL[strSPDL] += info.strJSHJ.toDouble();
        if (mapSPXL.find(strSPXL) == mapSPXL.end())
            mapSPXL[strSPXL] = info.strJSHJ.toDouble();
        else
            mapSPXL[strSPXL] += info.strJSHJ.toDouble();

        QString strFPHM;
        if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
            strFPHM = info.strFPDM + "-" + info.strFPHM;
        else
            strFPHM = info.strSDHM;
        if (mapSPDLFPCount.find(strSPDL) == mapSPDLFPCount.end())
        {
            set<QString> setfphm;
            setfphm.insert(strFPHM);
            mapSPDLFPCount[strSPDL] = setfphm;
        }
        else
        {
            set<QString> setfphm = mapSPDLFPCount[strSPDL];
            setfphm.insert(strFPHM);
            mapSPDLFPCount[strSPDL] = setfphm;
        }
        if (mapSPXLFPCount.find(strSPXL) == mapSPXLFPCount.end())
        {
            set<QString> setfphm;
            setfphm.insert(strFPHM);
            mapSPXLFPCount[strSPXL] = setfphm;
        }
        else
        {
            set<QString> setfphm = mapSPXLFPCount[strSPXL];
            setfphm.insert(strFPHM);
            mapSPXLFPCount[strSPXL] = setfphm;
        }

        if (mapGMFMC.find(info.strGFMC) == mapGMFMC.end())
        {
            mapGMFMC[info.strGFMC] = info.strJSHJ.toDouble();
            set<QString> setfphm;
            setfphm.insert(strFPHM);
            mapGMFMCFPCount[info.strGFMC] = setfphm;
        }
        else
        {
            mapGMFMC[info.strGFMC] += info.strJSHJ.toDouble();
            set<QString> setfphm = mapGMFMCFPCount[info.strGFMC];
            setfphm.insert(strFPHM);
            mapGMFMCFPCount[info.strGFMC] = setfphm;
        }
    }

    if (djshj == 0.0f)
        return true;
    if (mapSPDL.empty() && mapSPXL.empty() && mapGMFMC.empty())
        return true;

    QString strTemp;
    if (!mapSPDL.empty())
    {
        strTemp.sprintf("%d", mapSPDL.size());
        vecAllLine.push_back("            <h2 class=\"sub-title\">销售商品大类排名（共 " + strTemp + " 种销售商品大类）</h2>");
        if (mapSPDL.size() >= 10)
            SPPM(mapSPDL, mapSPDLFPCount, djshj, "xxspdl_categories", "xxspdl_data", "xxspdl", "主要销售商品大类排名(Top10)", "商品大类名称",
                vecAllChart, vecAllLine, strError);
        else
            SPPM(mapSPDL, mapSPDLFPCount, djshj, "xxspdl_categories", "xxspdl_data", "xxspdl", "主要销售商品大类排名", "商品大类名称",
                vecAllChart, vecAllLine, strError);
    }
    if (!mapSPXL.empty())
    {
        strTemp.sprintf("%d", mapSPXL.size());
        vecAllLine.push_back("            <h2 class=\"sub-title\">销售商品小类排名（共 " + strTemp + " 种销售商品小类）</h2>");
        if (mapSPXL.size() >= 10)
            SPPM(mapSPXL, mapSPXLFPCount, djshj, "xxspxl_categories", "xxspxl_data", "xxspxl", "主要销售商品小类排名(Top10)", "商品小类名称",
                vecAllChart, vecAllLine, strError);
        else
            SPPM(mapSPXL, mapSPXLFPCount, djshj, "xxspxl_categories", "xxspxl_data", "xxspxl", "主要销售商品小类排名", "商品小类名称",
                vecAllChart, vecAllLine, strError);
    }
    if (!mapGMFMC.empty())
    {
        strTemp.sprintf("%d", mapGMFMC.size());
        vecAllLine.push_back("            <h2 class=\"sub-title\">主要客户排名（共 " + strTemp + " 家客户）</h2>");
        if (mapGMFMC.size() >= 10)
            SPPM(mapGMFMC, mapGMFMCFPCount, djshj, "xxkh_categories", "xxkh_data", "xxkh", "主要客户排名(Top10)", "客户名称",
                vecAllChart, vecAllLine, strError);
        else
            SPPM(mapGMFMC, mapGMFMCFPCount, djshj, "xxkh_categories", "xxkh_data", "xxkh", "主要客户排名", "客户名称",
                vecAllChart, vecAllLine, strError);
    }

    return true;
}

bool CJxxtj::JX_ZBFX(vector<JXX_FP_INFO> &vecFPInfo_jx, ENUM_CWTJ_HY ehy, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    set<QString> setMonth, setFPPZ, setSL;
    QString strTemp, strTime, strFPHM;
    map<QString, double> mapFPPZZB, mapSLZB;
    map<QString, set<QString>> mapFPPZFPCount, mapSLFPCount;
    double djshj = 0.0f;
    for (JXX_FP_INFO info : vecFPInfo_jx)
    {
        strTemp = info.strKPRQ.left(7);
        setMonth.insert(strTemp);

        if (info.strFPPZ.indexOf("专用") >= 0)
            strTemp = "专票";
        else
            strTemp = "普票";
        if (mapFPPZZB.find(strTemp) == mapFPPZZB.end())
            mapFPPZZB[strTemp] = info.strJSHJ.toDouble();
        else
            mapFPPZZB[strTemp] += info.strJSHJ.toDouble();

        if (mapSLZB.find(info.strSL) == mapSLZB.end())
            mapSLZB[info.strSL] = info.strJSHJ.toDouble();
        else
            mapSLZB[info.strSL] += info.strJSHJ.toDouble();

        if (info.strFPPZ.indexOf("专用") >= 0)
            setFPPZ.insert("专票");
        else
            setFPPZ.insert("普票");
        setSL.insert(info.strSL);

        if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
            strFPHM = info.strFPDM + "-" + info.strFPHM;
        else
            strFPHM = info.strSDHM;
        if (mapFPPZFPCount.find(strTemp) == mapFPPZFPCount.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapFPPZFPCount[strTemp] = settemp;
        }
        else
        {
            set<QString> settemp = mapFPPZFPCount[strTemp];
            settemp.insert(strFPHM);
            mapFPPZFPCount[strTemp] = settemp;
        }
        if (mapSLFPCount.find(info.strSL) == mapSLFPCount.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapSLFPCount[info.strSL] = settemp;
        }
        else
        {
            set<QString> settemp = mapSLFPCount[info.strSL];
            settemp.insert(strFPHM);
            mapSLFPCount[info.strSL] = settemp;
        }

        djshj += info.strJSHJ.toDouble();
    }

    bool bHaveMultiMonth = false;
    if (setMonth.size() > 1)
        bHaveMultiMonth = true;

    map<QString, map<QString, double>> mapFPPZZBZS, mapSLZBZS;
    for (JXX_FP_INFO info : vecFPInfo_jx)
    {
        if (bHaveMultiMonth)
            strTime = info.strKPRQ.left(7);
        else
            strTime = info.strKPRQ.left(10);

        if (info.strFPPZ.indexOf("专用") >= 0)
            strTemp = "专票";
        else
            strTemp = "普票";
        if (mapFPPZZBZS.find(strTime) == mapFPPZZBZS.end())
        {
            map<QString, double> maptemp;
            maptemp[strTemp] = info.strJSHJ.toDouble();
            mapFPPZZBZS[strTime] = maptemp;
        }
        else
        {
            map<QString, double> maptemp = mapFPPZZBZS[strTime];
            if (maptemp.find(strTemp) == maptemp.end())
                maptemp[strTemp] = info.strJSHJ.toDouble();
            else
                maptemp[strTemp] += info.strJSHJ.toDouble();
            mapFPPZZBZS[strTime] = maptemp;
        }

        if (mapSLZBZS.find(strTime) == mapSLZBZS.end())
        {
            map<QString, double> maptemp;
            maptemp[info.strSL] = info.strJSHJ.toDouble();
            mapSLZBZS[strTime] = maptemp;
        }
        else
        {
            map<QString, double> maptemp = mapSLZBZS[strTime];
            if (maptemp.find(info.strSL) == maptemp.end())
                maptemp[info.strSL] = info.strJSHJ.toDouble();
            else
                maptemp[info.strSL] += info.strJSHJ.toDouble();
            mapSLZBZS[strTime] = maptemp;
        }
    }

    if (!mapFPPZZBZS.empty())
    {
        vecAllLine.push_back("            <h2 class=\"sub-title\">发票类型占比走势分布</h2>");
        ZBQK(mapFPPZZB, mapFPPZZBZS, mapFPPZFPCount, djshj, "fppzzb_jx", "fappzbjx", "发票票种走势", "发票票种占比", "发票票种", vecAllChart, vecAllLine, strError);
    }
    if (!mapSLZBZS.empty())
    {
        vecAllLine.push_back("            <h2 class=\"sub-title\">不同税率/征收率占比走势分布</h2>");
        ZBQK(mapSLZB, mapSLZBZS, mapSLFPCount, djshj, "slzb_jx", "slzbjx", "税率/征收率走势", "税率/征收率占比", "税率/征收率", vecAllChart, vecAllLine, strError);
    }

    return true;
}

bool CJxxtj::XX_ZBFX(vector<JXX_FP_INFO> &vecFPInfo_xx, ENUM_CWTJ_HY ehy, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    set<QString> setMonth, setFPPZ, setSL, setKPR;
    QString strTemp, strTime, strFPHM;
    map<QString, double> mapFPPZZB, mapSLZB, mapKPRZB;
    map<QString, set<QString>> mapFPPZFPCount, mapSLFPCount, mapKPRFPCount;
    double djshj = 0.0f;
    for (JXX_FP_INFO info : vecFPInfo_xx)
    {
        strTemp = info.strKPRQ.left(7);
        setMonth.insert(strTemp);

        if (info.strFPPZ.indexOf("专用") >= 0)
            strTemp = "专票";
        else
            strTemp = "普票";
        if (mapFPPZZB.find(strTemp) == mapFPPZZB.end())
            mapFPPZZB[strTemp] = info.strJSHJ.toDouble();
        else
            mapFPPZZB[strTemp] += info.strJSHJ.toDouble();

        if (mapSLZB.find(info.strSL) == mapSLZB.end())
            mapSLZB[info.strSL] = info.strJSHJ.toDouble();
        else
            mapSLZB[info.strSL] += info.strJSHJ.toDouble();

        if (mapKPRZB.find(info.strKPR) == mapKPRZB.end())
            mapKPRZB[info.strKPR] = info.strJSHJ.toDouble();
        else
            mapKPRZB[info.strKPR] += info.strJSHJ.toDouble();

        if (info.strFPPZ.indexOf("专用") >= 0)
            setFPPZ.insert("专票");
        else
            setFPPZ.insert("普票");
        setSL.insert(info.strSL);
        setKPR.insert(info.strKPR);

        if (info.strSDHM.isEmpty() || info.strSDHM.indexOf("-")>=0)
            strFPHM = info.strFPDM + "-" + info.strFPHM;
        else
            strFPHM = info.strSDHM;
        if (mapFPPZFPCount.find(strTemp) == mapFPPZFPCount.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapFPPZFPCount[strTemp] = settemp;
        }
        else
        {
            set<QString> settemp = mapFPPZFPCount[strTemp];
            settemp.insert(strFPHM);
            mapFPPZFPCount[strTemp] = settemp;
        }
        if (mapSLFPCount.find(info.strSL) == mapSLFPCount.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapSLFPCount[info.strSL] = settemp;
        }
        else
        {
            set<QString> settemp = mapSLFPCount[info.strSL];
            settemp.insert(strFPHM);
            mapSLFPCount[info.strSL] = settemp;
        }
        if (mapKPRFPCount.find(info.strKPR) == mapKPRFPCount.end())
        {
            set<QString> settemp;
            settemp.insert(strFPHM);
            mapKPRFPCount[info.strKPR] = settemp;
        }
        else
        {
            set<QString> settemp = mapKPRFPCount[info.strKPR];
            settemp.insert(strFPHM);
            mapKPRFPCount[info.strKPR] = settemp;
        }

        djshj += info.strJSHJ.toDouble();
    }

    bool bHaveMultiMonth = false;
    if (setMonth.size() > 1)
        bHaveMultiMonth = true;

    map<QString, map<QString, double>> mapFPPZZBZS, mapSLZBZS, mapKPRZBZS;
    for (JXX_FP_INFO info : vecFPInfo_xx)
    {
        if (bHaveMultiMonth)
            strTime = info.strKPRQ.left(7);
        else
            strTime = info.strKPRQ.left(10);

        if (info.strFPPZ.indexOf("专用") >= 0)
            strTemp = "专票";
        else
            strTemp = "普票";
        if (mapFPPZZBZS.find(strTime) == mapFPPZZBZS.end())
        {
            map<QString, double> maptemp;
            maptemp[strTemp] = info.strJSHJ.toDouble();
            mapFPPZZBZS[strTime] = maptemp;
        }
        else
        {
            map<QString, double> maptemp = mapFPPZZBZS[strTime];
            if (maptemp.find(strTemp) == maptemp.end())
                maptemp[strTemp] = info.strJSHJ.toDouble();
            else
                maptemp[strTemp] += info.strJSHJ.toDouble();
            mapFPPZZBZS[strTime] = maptemp;
        }

        if (mapSLZBZS.find(strTime) == mapSLZBZS.end())
        {
            map<QString, double> maptemp;
            maptemp[info.strSL] = info.strJSHJ.toDouble();
            mapSLZBZS[strTime] = maptemp;
        }
        else
        {
            map<QString, double> maptemp = mapSLZBZS[strTime];
            if (maptemp.find(info.strSL) == maptemp.end())
                maptemp[info.strSL] = info.strJSHJ.toDouble();
            else
                maptemp[info.strSL] += info.strJSHJ.toDouble();
            mapSLZBZS[strTime] = maptemp;
        }

        if (mapKPRZBZS.find(strTime) == mapKPRZBZS.end())
        {
            map<QString, double> maptemp;
            maptemp[info.strKPR] = info.strJSHJ.toDouble();
            mapKPRZBZS[strTime] = maptemp;
        }
        else
        {
            map<QString, double> maptemp = mapKPRZBZS[strTime];
            if (maptemp.find(info.strKPR) == maptemp.end())
                maptemp[info.strKPR] = info.strJSHJ.toDouble();
            else
                maptemp[info.strKPR] += info.strJSHJ.toDouble();
            mapKPRZBZS[strTime] = maptemp;
        }
    }

    if (!mapFPPZZBZS.empty())
    {
        vecAllLine.push_back("            <h2 class=\"sub-title\">发票类型占比走势分布</h2>");
        ZBQK(mapFPPZZB, mapFPPZZBZS, mapFPPZFPCount, djshj, "fppzzb_xx", "fappzbxx", "发票票种走势", "发票票种占比", "发票票种", vecAllChart, vecAllLine, strError);
    }
    if (!mapSLZBZS.empty())
    {
        vecAllLine.push_back("            <h2 class=\"sub-title\">不同税率/征收率占比走势分布</h2>");
        ZBQK(mapSLZB, mapSLZBZS, mapSLFPCount, djshj, "slzb_xx", "slzbxx", "税率/征收率走势", "税率/征收率占比", "税率/征收率", vecAllChart, vecAllLine, strError);
    }
    if (!mapKPRZBZS.empty())
    {
        vecAllLine.push_back("            <h2 class=\"sub-title\">不同开票人占比走势分布</h2>");
        ZBQK(mapKPRZB, mapKPRZBZS, mapKPRFPCount, djshj, "kprzb_xx", "kprzbxx", "开票人走势", "开票人占比", "开票人", vecAllChart, vecAllLine, strError);
    }

    return true;
}

// 第1个参数里面存储的是有几种类型，每种类型的总金额分别是多少
// 第2个参数是按时间来区分的，每种类型的总金额分别是多少
// 第3个参数存储的是，每种类型的发票张数是多少张
bool CJxxtj::ZBQK(map<QString, double>& mapZB, map<QString, map<QString, double>>& mapZBZS, map<QString, set<QString>>& mapFPCount, double djshj,
                  QString strCategoriesName, QString strBarName, QString strTitleNameZS, QString strTitleName, QString strXMName,
                  vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    if (mapZBZS.empty())
        return true;

    int nBarColCount = mapZB.size(); // 要绘制柱状图的话，有几根柱子

    QString strLine1, strLine2, strTemp, strValue;
    strLine1 = "    " + strCategoriesName + " = [";
    for (map<QString, map<QString, double>>::iterator it=mapZBZS.begin(); it!=mapZBZS.end(); ++it)
    {
        strLine1 += "\"" + it->first + "\", ";
    }
    strLine1 += "]";
    vecAllChart.push_back(strLine1); // 这是柱状图的横轴名称

    int ibar = 0;
    for (map<QString, double>::iterator itzb=mapZB.begin(); itzb!=mapZB.end(); ++itzb,++ibar)
    {
        strTemp.sprintf("%d", ibar+1);
        strLine1 = "    " + strBarName + strTemp + " = [";
        for (map<QString, map<QString, double>>::iterator it=mapZBZS.begin(); it!=mapZBZS.end(); ++it)
        {
            map<QString, double> maptemp = it->second;
            if (maptemp.find(itzb->first) != maptemp.end())
                strLine1 += GetCutZeroDouble(maptemp[itzb->first]) + ", ";
            else
                strLine1 += "0, ";
        }
        strLine1 += "]";
        vecAllChart.push_back(strLine1);
    } // 这是有几根柱子的定义

    QString strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10;
    CWTJ_Base::GetRandom10ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10);
    vecAllChart.push_back("    " + strBarName + " = (\n"
                          "        Bar()\n"
                          "        .add_xaxis(" + strCategoriesName + ")");
    int m = 0;
    QString strThisColor;
    for (map<QString, double>::iterator itmap=mapZB.begin(); itmap!=mapZB.end(); ++itmap,++m)
    {
        strTemp.sprintf("%d", m+1);
        switch (m)
        {
        case 0:
            strThisColor = strColor1;
            break;
        case 1:
            strThisColor = strColor2;
            break;
        case 2:
            strThisColor = strColor3;
            break;
        case 3:
            strThisColor = strColor4;
            break;
        case 4:
            strThisColor = strColor5;
            break;
        case 5:
            strThisColor = strColor6;
            break;
        case 6:
            strThisColor = strColor7;
            break;
        case 7:
            strThisColor = strColor8;
            break;
        case 8:
            strThisColor = strColor9;
            break;
        case 9:
            strThisColor = strColor10;
            break;
        default:
            break;
        }
        vecAllChart.push_back("        .add_yaxis(\"" + itmap->first + "\", " + strBarName + strTemp + ",\n"
                              "            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strThisColor + "\"), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_max_width=45)");

        if (m >= 9)
            break;
    }
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + strTitleNameZS + "\", pos_left=\"1%\", pos_top=\"1%\"),\n"
                          "            yaxis_opts=opts.AxisOpts(name=\"金额(元)\"), toolbox_opts=opts.ToolboxOpts(is_show=False),\n"
                          "            legend_opts=opts.LegendOpts(pos_left=\"16%\", pos_top=\"3%\"),\n"
                          "            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=0))))");

    bool bAllPositive = true;
    for (map<QString, double>::iterator itmap=mapZB.begin(); itmap!=mapZB.end(); ++itmap)
    {
        if (itmap->second < 0.0f)
        {
            bAllPositive = false;
            break;
        }
    }
    QString strColor, strColorSin;
    for (int i=0; i<nBarColCount; ++i)
    {
        switch (i)
        {
        case 0:
            strColor += "\"" + strColor1 + "\", ";
            strColorSin += "\'" + strColor1 + "\', ";
            break;
        case 1:
            strColor += "\"" + strColor2 + "\", ";
            strColorSin += "\'" + strColor2 + "\', ";
            break;
        case 2:
            strColor += "\"" + strColor3 + "\", ";
            strColorSin += "\'" + strColor3 + "\', ";
            break;
        case 3:
            strColor += "\"" + strColor4 + "\", ";
            strColorSin += "\'" + strColor4 + "\', ";
            break;
        case 4:
            strColor += "\"" + strColor5 + "\", ";
            strColorSin += "\'" + strColor5 + "\', ";
            break;
        case 5:
            strColor += "\"" + strColor6 + "\", ";
            strColorSin += "\'" + strColor6 + "\', ";
            break;
        case 6:
            strColor += "\"" + strColor7 + "\", ";
            strColorSin += "\'" + strColor7 + "\', ";
            break;
        case 7:
            strColor += "\"" + strColor8 + "\", ";
            strColorSin += "\'" + strColor8 + "\', ";
            break;
        case 8:
            strColor += "\"" + strColor9 + "\", ";
            strColorSin += "\'" + strColor9 + "\', ";
            break;
        case 9:
            strColor += "\"" + strColor10 + "\", ";
            strColorSin += "\'" + strColor10 + "\', ";
            break;
        default:
            break;
        }

        if (i >= 9)
            break;
    }
    strLine1 = "    " + strCategoriesName + "_pie = [";
    if (bAllPositive)
    {
        for (map<QString, double>::iterator it=mapZB.begin(); it!=mapZB.end(); ++it)
        {
            strLine1 += "(\"" + it->first + "累计\", " + GetCutZeroDouble(it->second) + "), ";
        }
    }
    else
    {
        for (map<QString, set<QString>>::iterator it=mapFPCount.begin(); it!=mapFPCount.end(); ++it)
        {
            strTemp.sprintf("%d", it->second.size());
            strLine1 += "(\"" + it->first + "累计\", " + strTemp + "), ";
        }
    }
    strLine1 += "]";
    vecAllChart.push_back(strLine1);
    strColor = strColor.left(strColor.length()-1);
    vecAllChart.push_back("    pie_" + strBarName + " = (\n"
                          "        Pie()\n"
                          "        .add(\"\", " + strCategoriesName + "_pie, radius=[\"28%\", \"50%\"], center=[\"75%\", \"52%\"], color=[" + strColor + "])\n"
                          "        .set_global_opts(title_opts=opts.TitleOpts(title=\"" + strTitleName + "\", pos_left=\"52%\", pos_top=\"1%\",),\n"
                          "            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"8%\", pos_left=\"52%\"),\n"
                          "            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)\n"
                          "        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params) {var colorList = [" + strColorSin + "];return colorList[params.dataIndex];}\"\"\")),\n"
                          "            label_opts=opts.LabelOpts(formatter=\"{b}\\n{c}" + (bAllPositive?"元":"张发票") + "\", font_size=14),avoid_label_overlap=False)\n"
                          "    )");
    vecAllChart.push_back("    grid_" + strBarName + " = (\n"
                          "        Grid(init_opts=opts.InitOpts(theme=\"light\", width=\"1000px\", height=\"500px\"))\n"
                          "        .add(" + strBarName + ", grid_opts=opts.GridOpts(pos_left=\"8%\", pos_right=\"50%\"))\n"
                          "        .add(pie_" + strBarName + ", grid_opts=opts.GridOpts(pos_left=\"50%\", pos_right=\"0%\", pos_top=\"15%\", pos_bottom=\"0%\"))\n"
                          "    )\n"
                          "    grid_" + strBarName + "_html = grid_" + strBarName + ".render_embed()");
    vecAllLine.push_back("            {grid_" + strBarName + "_html}");

    QStringList lstTable;
    lstTable.append("序号");
    lstTable.append(strXMName);
    lstTable.append("发票张数(张)");
    lstTable.append("价税合计(元)");
    lstTable.append("金额占比");
    lstTable.append("平均金额(元)");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    int i = 0;
    for (map<QString, set<QString>>::iterator it=mapFPCount.begin(); it!=mapFPCount.end(); ++it)
    {
        map<QString, double>::iterator itmap = mapZB.find(it->first);
        if (itmap == mapZB.end())
            continue;

        strTemp.sprintf("%d", i+1);
        lstTable.append(strTemp);
        lstTable.append(it->first);
        strTemp.sprintf("%d", it->second.size());
        lstTable.append(strTemp);
        lstTable.append(CWTJ_Base::GetLocaleDouble(itmap->second));
        lstTable.append(CWTJ_Base::GetBFB(itmap->second, djshj));
        lstTable.append(GetCutZeroDouble(itmap->second/it->second.size()));
        vecTContent.push_back(lstTable);
        lstTable.clear();

        ++i;
    }
    set<int> setHighLight;
    setHighLight.insert(4);
    vector<QString> vecTable;
    vecTable = CWTJ_Base::GetTableHtml(strTitleName, vecTContent, setHighLight, etheme_lively);
    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    return true;
}

bool CJxxtj::SPPM(map<QString, double>& mapSP, map<QString, set<QString> >& mapSPFPCount, double djshj,
                  QString strCategoriesName, QString strDataName, QString strBarName, QString strTitleName, QString strXMName,
                  vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    std::vector<std::pair<QString, double>> vecSP(mapSP.begin(), mapSP.end());
    std::sort(vecSP.begin(), vecSP.end(),
                  [](const std::pair<QString, double>& a, const std::pair<QString, double>& b) {return a.second > b.second;});

    QString strLine1, strLine2, strTemp;
    strLine1 = "    " + strCategoriesName + " = [";
    strLine2 = "    " + strDataName + " = [";
    int i = 0;
    for (std::pair<QString, double> p : vecSP)
    {
        if (i >= 10)
            break;

        map<QString, set<QString> >::iterator itmap = mapSPFPCount.find(p.first);
        if (itmap == mapSPFPCount.end())
            continue;

        strLine1 += "\"" + p.first + "\", ";
        strLine2 += GetCutZeroDouble(p.second) + ", ";

        ++i;
    }
    strLine1 += "]";
    strLine2 += "]";
    vecAllChart.push_back(strLine1);
    vecAllChart.push_back(strLine2);

    QString strColor1, strColor2, strColor3, strColor4;
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    vecAllChart.push_back("    " + strBarName + " = (\n"
                          "        Bar(init_opts=opts.InitOpts(theme=\"light\", width=\"1000px\"))\n"
                          "        .add_xaxis(" + strCategoriesName + ")");
    vecAllChart.push_back("        .add_yaxis(\"" + strTitleName + "\", " + strDataName + ",\n"
                          "            itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor1 + "\", border_width=0),\n"
                          "            label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight=\"bold\"), bar_width=35)");
    vecAllChart.push_back("        .set_global_opts(legend_opts=opts.LegendOpts(pos_left=\"75%\", pos_top=\"3%\"), "
                          "title_opts=opts.TitleOpts(title=\"" + strTitleName + "\", subtitle=\"单位：元\", pos_left=\"3%\", pos_top=\"1%\"), "
                          "xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts(rotate=15)))\n"
                          "    )");
    vecAllChart.push_back("    " + strBarName + "_html = " + strBarName + ".render_embed()");
    vecAllLine.push_back("            {" + strBarName + "_html}");

    QStringList lstTable;
    lstTable.append("排名");
    lstTable.append(strXMName);
    lstTable.append("发票张数(张)");
    lstTable.append("价税合计(元)");
    lstTable.append("金额占比");
    lstTable.append("平均金额(元)");
    vector<QStringList> vecTContent;
    vecTContent.push_back(lstTable);
    lstTable.clear();

    i = 0;
    for (std::pair<QString, double> p : vecSP)
    {
        if (i >= 10)
            break;

        map<QString, set<QString> >::iterator itmap = mapSPFPCount.find(p.first);
        if (itmap == mapSPFPCount.end())
            continue;

        strTemp.sprintf("%d", i+1);
        lstTable.append(strTemp);
        lstTable.append(p.first);
        strTemp.sprintf("%d", itmap->second.size());
        lstTable.append(strTemp);
        lstTable.append(CWTJ_Base::GetLocaleDouble(p.second));
        lstTable.append(CWTJ_Base::GetBFB(p.second, djshj));
        lstTable.append(GetCutZeroDouble(p.second/itmap->second.size()));
        vecTContent.push_back(lstTable);
        lstTable.clear();
        ++i;
    }
    set<int> setHighLight;
    setHighLight.insert(4);
    vector<QString> vecTable;
    vecTable = CWTJ_Base::GetTableHtml(strTitleName, vecTContent, setHighLight, etheme_lively);
    for (QString str1 : vecTable)
    {
        vecAllLine.push_back(str1);
    }

    return true;
}

void CJxxtj::DeletePython(QString &strPyPath)
{
#ifndef QT_DEBUG
    QFileInfo scriptInfo(strPyPath);
    if (scriptInfo.exists())
    {
        scriptInfo.dir().remove(scriptInfo.fileName());
    }
#endif
}

bool CJxxtj::ImportExcelWithAllSheet(QString &strFileName, QString strTempFileName, QString& strError)
{
    QString strTempExcelPath = QCoreApplication::applicationDirPath() + "/report/" + strTempFileName + ".xlsx"; //"cwbb.xlsx";
    QFileInfo fileinfo(strTempExcelPath);
    if (fileinfo.isFile())
        fileinfo.dir().remove(fileinfo.fileName());

    QString strSrcPath = strFileName;
    strSrcPath.replace("/", "\\");
    QString strDesPath = strTempExcelPath;
    strDesPath.replace("/", "\\");

    vector<QString> vecLastContent;
    vecLastContent.push_back("from openpyxl import load_workbook, Workbook\n"
                             "def deal_excel():\n"
                             "    SOURCE_EXCEL_PATH = r\"" + strSrcPath + "\"\n"
                             "    NEW_EXCEL_PATH = r\"" + strDesPath + "\"\n"
                             "    source_wb = load_workbook(filename=SOURCE_EXCEL_PATH, read_only=True, data_only=True)\n" // 陶良升于2026-08-05将里面的read_only=True, 去掉了
                             "\n"
                             "    new_wb = Workbook()\n"
                             "    new_wb.remove(new_wb.active)\n"
                             "\n"
                             "    for source_ws in source_wb.worksheets:\n"
                             "        source_sheet_name = source_ws.title\n"
                             "        new_ws = new_wb.create_sheet(title=source_sheet_name)\n"
                             "        all_excel_data = []\n"
                             "        for row in source_ws.iter_rows(values_only=True):\n"
                             "            all_excel_data.append(row)\n"
                             "\n"
                             "        for row_num, row_data in enumerate(all_excel_data, start=1):\n"
                             "            for col_num, cell_value in enumerate(row_data, start=1):\n"
                             "                new_ws.cell(row=row_num, column=col_num, value=cell_value)\n"
                             "\n"
                             "    new_wb.save(NEW_EXCEL_PATH)\n"
                             "    source_wb.close()\n"
                             "    new_wb.close()\n"
                             "\n"
                             "if __name__ == \"__main__\":\n"
                             "    deal_excel()");

    QString strPyPath;
    QString strPrefix = strTempFileName; //"cwbb";
    CWTJ_Base::GetFilePath(strPrefix, strPyPath);
    QFile file(strPyPath);
    if (!file.open(QIODevice::WriteOnly|QIODevice::Append))
    {
        strError = "解析excel失败，创建转换文件失败";
        return false;
    }
    QTextStream out(&file);
    out.setCodec("UTF-8");  // 显式设置UTF-8编码
    for (QString str : vecLastContent)
    {
        out << str << "\n";
    }
    file.close();

#ifdef USE_PYTHON_3810
    if (!Py_IsInitialized())
    {
        strError = "解析excel失败，初始化失败";
        DeletePython(strPyPath);
        return false;
    }

    // 获取脚本绝对路径和目录
    QString strPath = strPyPath;
    QFileInfo scriptInfo(strPath);
    if (!scriptInfo.exists())
    {
        strError = "解析excel失败，执行文件不存在";
        DeletePython(strPyPath);
        return false;
    }

    QString absPath    = scriptInfo.absoluteFilePath();
    QString scriptDir  = scriptInfo.absolutePath();
    QString moduleName = scriptInfo.baseName();

    // 将目录添加到sys.path
    PyObject* sysPath = PySys_GetObject("path");
    PyObject* dirPath = PyUnicode_DecodeFSDefault(scriptDir.toUtf8().constData());
    if (dirPath)
    {
        PyList_Append(sysPath, dirPath);
        Py_DECREF(dirPath); // 关键修复点1
    }

    // 导入模块
    PyObject* pModule = PyImport_ImportModule(moduleName.toUtf8().constData());
    if (!pModule)
    {
        PyErr_Print();
        PyErr_Clear();
        strError = "解析excel失败，加载执行文件失败";
        DeletePython(strPyPath);
        return false;
    }

    // 获取函数对象
    PyObject* pFunc = PyObject_GetAttrString(pModule, "deal_excel");
    if (!pFunc || !PyCallable_Check(pFunc))
    {
        if (PyErr_Occurred())
        {
            PyErr_Print();
            PyErr_Clear();
        }
        strError = "解析excel失败，执行失败";
        Py_XDECREF(pFunc);
        Py_XDECREF(pModule);
        DeletePython(strPyPath);
        return false;
    }

    // 调用函数（无参数）
    bool bReturn = true;
    PyObject* pResult = PyObject_CallObject(pFunc, nullptr);
    if (!pResult)
    {
        PyErr_Print();
        PyErr_Clear();
        strError = "解析excel失败，执行过程失败";
        bReturn  = false;
    }
    // 清理资源
    Py_XDECREF(pFunc);
    Py_XDECREF(pModule);
    Py_XDECREF(pResult);
    PyGC_Collect();
    DeletePython(strPyPath);

    if (!bReturn)
        return false;

    QFileInfo dstinfo(strTempExcelPath);
    if (!dstinfo.exists())
    {
        strError = "解析excel失败，转换文件生成失败";
        return false;
    }

    return true;
#endif

    strError = "未加载报告运行模块";
    DeletePython(strPyPath);
    return false;
}

bool CJxxtj::ImportExcel(QString &strFileName, QString& strError)
{
    QString strTempExcelPath = QCoreApplication::applicationDirPath() + "/report/jxx.xlsx";
    QFileInfo fileinfo(strTempExcelPath);
    if (fileinfo.isFile())
        fileinfo.dir().remove(fileinfo.fileName());

    QString strSrcPath = strFileName;
    strSrcPath.replace("/", "\\");
    QString strDesPath = strTempExcelPath;
    strDesPath.replace("/", "\\");

    vector<QString> vecLastContent;
    vecLastContent.push_back("from openpyxl import load_workbook, Workbook\n"
                             "def deal_excel():\n"
                             "    SOURCE_EXCEL_PATH = r\"" + strSrcPath + "\"\n"
                             "    NEW_EXCEL_PATH = r\"" + strDesPath + "\"\n"
                             "    source_wb = load_workbook(filename=SOURCE_EXCEL_PATH, data_only=True)\n" // 陶良升于2026-08-05将这里的read_only=True, 去掉了
                             "    source_ws = source_wb.worksheets[0]\n"
                             "    source_sheet_name = source_ws.title\n"
                             "\n"
                             "    all_excel_data = []\n"
                             "    for row in source_ws.iter_rows(values_only=True):\n"
                             "        all_excel_data.append(row)\n"
                             "\n"
                             "    total_rows = source_ws.max_row\n"
                             "    total_cols = source_ws.max_column\n"
                             "\n"
                             "    new_wb = Workbook()\n"
                             "    new_ws = new_wb.active\n"
                             "    new_ws.title = source_sheet_name\n"
                             "\n"
                             "    for row_num, row_data in enumerate(all_excel_data, start=1):\n"
                             "        for col_num, cell_value in enumerate(row_data, start=1):\n"
                             "            new_ws.cell(row=row_num, column=col_num, value=cell_value)\n"
                             "\n"
                             "    new_wb.save(NEW_EXCEL_PATH)\n"
                             "    source_wb.close()\n"
                             "    new_wb.close()\n"
                             "\n"
                             "if __name__ == \"__main__\":\n"
                             "    deal_excel()");

    QString strPyPath;
    QString strPrefix = "excel";
    CWTJ_Base::GetFilePath(strPrefix, strPyPath);
    QFile file(strPyPath);
    if (!file.open(QIODevice::WriteOnly|QIODevice::Append))
    {
        strError = "解析excel失败，创建转换文件失败";
        return false;
    }
    QTextStream out(&file);
    out.setCodec("UTF-8");  // 显式设置UTF-8编码
    for (QString str : vecLastContent)
    {
        out << str << "\n";
    }
    file.close();

#ifdef USE_PYTHON_3810
    if (!Py_IsInitialized())
    {
        strError = "解析excel失败，初始化失败";
        DeletePython(strPyPath);
        return false;
    }

    // 获取脚本绝对路径和目录
    QString strPath = strPyPath;
    QFileInfo scriptInfo(strPath);
    if (!scriptInfo.exists())
    {
        strError = "解析excel失败，执行文件不存在";
        DeletePython(strPyPath);
        return false;
    }

    QString absPath    = scriptInfo.absoluteFilePath();
    QString scriptDir  = scriptInfo.absolutePath();
    QString moduleName = scriptInfo.baseName();

    // 将目录添加到sys.path
    PyObject* sysPath = PySys_GetObject("path");
    PyObject* dirPath = PyUnicode_DecodeFSDefault(scriptDir.toUtf8().constData());
    if (dirPath)
    {
        PyList_Append(sysPath, dirPath);
        Py_DECREF(dirPath); // 关键修复点1
    }

    // 导入模块
    PyObject* pModule = PyImport_ImportModule(moduleName.toUtf8().constData());
    if (!pModule)
    {
        PyErr_Print();
        PyErr_Clear();
        strError = "解析excel失败，加载执行文件失败";
        DeletePython(strPyPath);
        return false;
    }

    // 获取函数对象
    PyObject* pFunc = PyObject_GetAttrString(pModule, "deal_excel");
    if (!pFunc || !PyCallable_Check(pFunc))
    {
        if (PyErr_Occurred())
        {
            PyErr_Print();
            PyErr_Clear();
        }
        strError = "解析excel失败，执行失败";
        Py_XDECREF(pFunc);
        Py_XDECREF(pModule);
        DeletePython(strPyPath);
        return false;
    }

    // 调用函数（无参数）
    bool bReturn = true;
    PyObject* pResult = PyObject_CallObject(pFunc, nullptr);
    if (!pResult)
    {
        PyErr_Print();
        PyErr_Clear();
        strError = "解析excel失败，执行过程失败";
        bReturn  = false;
    }
    // 清理资源
    Py_XDECREF(pFunc);
    Py_XDECREF(pModule);
    Py_XDECREF(pResult);
    PyGC_Collect();
    DeletePython(strPyPath);

    if (!bReturn)
        return false;

    QFileInfo dstinfo(strTempExcelPath);
    if (!dstinfo.exists())
    {
        strError = "解析excel失败，转换文件生成失败";
        return false;
    }

    return true;
#endif

    strError = "未加载报告运行模块";
    DeletePython(strPyPath);
    return false;
}
