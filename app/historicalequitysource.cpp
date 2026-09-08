// Adapted from supplied cwtjgq.cpp; report branches and wording preserved.
#include "historicalequitysource.h"
#include <QCoreApplication>
#include <QFileInfo>
#include <QDir>
#include <vector>
#include <QLocale>
#include <QTextStream>
#include <random>
#include "cwtjbase.h"
#include <QtGlobal>
#include <cmath>
#include "historicalsmarttaxsupport.h"
using namespace HistoricalSmartTaxSupport;
#include <QDebug>

bool HistoricalEquitySource::GenerateReport(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bTZGS, QString& strPyPath, QString& strHtmlPath, QString& strError)
{
    QString strLine;
    vector<QString> vecAllChart, vecAllScript, vecAllLine;
    vecAllLine.push_back("<!DOCTYPE html>");
    vecAllLine.push_back("<html lang=\"zh-CN\">");
    vecAllLine.push_back("");
    vecAllLine.push_back("<head>");
    vecAllLine.push_back("    <meta charset=\"UTF-8\">");
    vecAllLine.push_back("    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">");
    strLine = "    <title>股权设计分析报告</title>";
    vecAllLine.push_back(CWTJ_Base::GetGQHtml());
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</head>");
    vecAllLine.push_back("");

    vecAllLine.push_back("<body>");
    vecAllLine.push_back("    <div class=\"report-container\">");
    vecAllLine.push_back("        <div class=\"report-header\">");
    vecAllLine.push_back("            <h1>股权设计分析报告</h1>");
    vecAllLine.push_back("            <p class=\"text-muted\">分析现有股权结构问题 · 提供优化解决方案 · 推荐合理股权比例</p>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

    if (!CurrentState(vecGDInfo, vecGDIndex, vecAllChart, vecAllLine, strError))
        return false;

    if (bTZGS)
    {
        if (!CurrentFX(vecGDInfo, vecGDIndex, vecAllChart, vecAllLine, strError))
            return false;
    }
    else
    {
        if (!GPLPFX(vecGDInfo, vecGDIndex, vecAllChart, vecAllLine, strError))
            return false;
    }

    if (!GDSFFX(vecGDInfo, vecGDIndex, vecAllChart, vecAllLine, strError))
        return false;

    // Return notation and template by value; never write or execute Python.
    vecAllLine.push_back("    </div>");
    for (const QString& str : vecAllScript) vecAllLine.push_back(str);
    vecAllLine.push_back("</body>");
    vecAllLine.push_back("</html>");
    QStringList charts, lines;
    for (const QString& str : vecAllChart) charts << str;
    for (const QString& str : vecAllLine) lines << str;
    strPyPath=charts.join("\n");
    strHtmlPath=lines.join("\n");
    return true;
}

bool HistoricalEquitySource::CurrentState(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString>& vecAllChart, vector<QString>& vecAllLine, QString& strError)
{
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">一、现有股权结构概况</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-header\">\n"
                         "                    股东持股比例明细\n"
                         "                </div>\n"
                         "                <ul class=\"list-group list-group-flush\">");
    QString strTemp, strValue, strLine;
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        strTemp.sprintf("%d", vecGDIndex.at(i)+1);
        strValue.sprintf("%.2f", vecGDInfo.at(i).dbl);
        strLine = "                    <li class=\"list-group-item\">第【" + strTemp + "】号股东：" + strValue + "%</li>";
        vecAllLine.push_back(strLine);
    }
    vecAllLine.push_back("                </ul>\n"
                         "            </div>");
    vecAllLine.push_back("            <h3 class=\"mt-4\">现有股权结构可视化</h3>");
    vecAllLine.push_back("            {pie_src_html}");
    vecAllLine.push_back("        </div>");

    strLine = "    data_src_pie = [";
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        strTemp.sprintf("%d", vecGDIndex.at(i)+1);
        strValue.sprintf("%.2f", vecGDInfo.at(i).dbl);
        strLine += "(\"第【" + strTemp + "】号股东\", " + strValue + "), ";
    }
    strLine += "]";
    vecAllChart.push_back(strLine);

    QString strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10;
    CWTJ_Base::GetRandom10ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10);
    QList<QString> lst;
    lst.append(strColor1);
    lst.append(strColor2);
    lst.append(strColor3);
    lst.append(strColor4);
    lst.append(strColor5);
    lst.append(strColor6);
    lst.append(strColor7);
    lst.append(strColor8);
    lst.append(strColor9);
    lst.append(strColor10);

    strTemp.sprintf("%d", vecGDInfo.size());
    vecAllChart.push_back((QString)"    zfzbh_custom_formatter = \"{b}\\n({d}%)\"");
    vecAllChart.push_back("    pie_src = (");
    vecAllChart.push_back("        Pie()");
    strLine = "        .add(\"现有" + strTemp + "方股东股权结构\", data_src_pie, radius=[\"35%\", \"75%\"], center=[\"50%\", \"50%\"], "
                                              "color=[";
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        strLine += "\"" + lst.at(i) + "\", ";
    }
    strLine += "])";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"现有" + strTemp + "方股东股权结构（总100%）" + "\", pos_left=\"35%\", pos_top=\"1%\",),");
    vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"2%\", is_show=False),");
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
    strLine = "        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
              " {var colorList = [";
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        strLine += "'" + lst.at(i) + "', ";
    }
    strLine += "];return colorList[params.dataIndex];}\"\"\")),";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=zfzbh_custom_formatter, font_size=14),avoid_label_overlap=False)");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    pie_src_html = pie_src.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool HistoricalEquitySource::CurrentFX(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    // 先判断是不是均分型的股份比例
    bool bJF = true;
    for (int i=0; i<vecGDInfo.size(); ++i)
    {
        for (int j=0; j<vecGDInfo.size(); ++j)
        {
            if (j == i)
                continue;

            if (qAbs(vecGDInfo.at(i).dbl-vecGDInfo.at(j).dbl) > 1.0f)
            {
                bJF = false;
                break;
            }
        }

        if (!bJF)
            break;
    }

    // 判断是不是吃独食的股权设计
    bool bDX = false;
    int nDXIndex = 0;
    for (int i=0; i<vecGDInfo.size(); ++i)
    {
        if (vecGDInfo.at(i).dbl >= 95.0)
        {
            bDX      = true;
            nDXIndex = i;
            break;
        }
    }

    // 判断是否独裁
    bool bDC = false;
    int nDCIndex = 0;
    for (int i=0; i<vecGDInfo.size(); ++i)
    {
        if (vecGDInfo.at(i).dbl >= 67.0f)
        {
            bDC      = true;
            nDCIndex = i;
            break;
        }
    }

    // 判断是不是博弈型的股权设计
    bool bBY = false;
    bool bOver33 = false;
    bool bOver50 = false;
    int nBYBigIndex   = 0;
    int nBYSmallIndex = 0;
    for (int i=0; i<vecGDInfo.size(); ++i)
    {
        if (vecGDInfo.at(i).dbl >= 51.0)
        {
            bOver50     = true;
            nBYBigIndex = i;
        }
        else if (vecGDInfo.at(i).dbl >= 34.0)
        {
            bOver33       = true;
            nBYSmallIndex = i;
        }
    }
    if (bOver50 && bOver33)
        bBY = true;

    // 判断是不是绑架型的股权设计
    bool bBJ = false;
    //bool bOver50_1 = false;
    //bool bOver50_2 = false;
    int nBJIndex       = 0;
    //int nBJOther1Index = 0;
    //int nBJOther2Index = 0;
    vector<int> vecBJOther;
    map<int, vector<int> > mapBJ;
    if (vecGDInfo.size() >= 3)
    {
        for (int i=0; i<vecGDInfo.size(); ++i)
        {
            if (vecGDInfo.at(i).dbl < 51.0)
            {
                //bOver50_1 = false;
                //bOver50_2 = false;
                vecBJOther.clear();

                for (int j=0; j<vecGDInfo.size(); ++j)
                {
                    if (j == i)
                        continue;

                    if (vecGDInfo.at(i).dbl + vecGDInfo.at(j).dbl >= 51.0)
                        vecBJOther.push_back(j);
                    /*if (vecGDInfo.at(i).dbl + vecGDInfo.at(j).dbl > 51.0)
                    {
                        if (bOver50_1 == false)
                        {
                            bOver50_1      = true;
                            nBJOther1Index = j;
                        }
                        else
                        {
                            bOver50_2      = true;
                            nBJOther2Index = j;
                            break;
                        }
                    }*/
                }

                if (vecBJOther.size() >= 2)
                {
                    bBJ = true;
                    mapBJ[i] = vecBJOther;
                }
                /*if (bOver50_1 && bOver50_2)
                {
                    bBJ = true;
                    BJ_OTHER other;
                    other.nBJOther1Index = nBJOther1Index;
                    other.nBJOther2Index = nBJOther2Index;
                    mapBJ[i] = other;
                }*/
            }
        }

        if  (!mapBJ.empty())
        {
            //double dminbl = 100.0;
            double dmaxbl = 0.0f;
            for (map<int, vector<int> >::iterator itmap=mapBJ.begin(); itmap!=mapBJ.end(); ++itmap)
            {
                if (vecGDInfo.at(itmap->first).dbl > dmaxbl)
                {
                    nBJIndex   = itmap->first;
                    vecBJOther = itmap->second;
                    dmaxbl     = vecGDInfo.at(itmap->first).dbl;
                }
            }
            /*for (map<int, BJ_OTHER>::iterator itmap=mapBJ.begin(); itmap!=mapBJ.end(); ++itmap)
            {
                if (vecGDInfo.at(itmap->first).dbl > dmaxbl)
                {
                    nBJIndex = itmap->first;
                    nBJOther1Index = itmap->second.nBJOther1Index;
                    nBJOther2Index = itmap->second.nBJOther2Index;
                    //dminbl = vecGDInfo.at(itmap->first).dbl;
                    dmaxbl = vecGDInfo.at(itmap->first).dbl;
                }
            }*/
        }
    }

    // 判断是不是散沙型的股权设计
    bool bSS = true;
    double dSSMaxBL = 0.0f;
    for (int i=0; i<vecGDInfo.size(); ++i)
    {
        if (vecGDInfo.at(i).dbl >= 34.0)
        {
            bSS = false;
            break;
        }

        if (vecGDInfo.at(i).dbl > dSSMaxBL)
            dSSMaxBL = vecGDInfo.at(i).dbl;
    }

    // 判断有没有1个人超过51%
    bool bZY        = true; // 争议型
    double dZYMaxBL = 0.0f;
    int nZYMaxIndex = 0;
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        if (vecGDInfo.at(i).dbl >= 51.0)
        {
            bZY         = false;
            dZYMaxBL    = vecGDInfo.at(i).dbl;
            nZYMaxIndex = i;
            break;
        }
    }
    double dZYOtherMaxBL = 0.0f;
    if (!bZY) // 没有争议的话
    {
        for (size_t i=0; i<vecGDInfo.size(); ++i)
        {
            if (i != nZYMaxIndex)
            {
                if (vecGDInfo.at(i).dbl > dZYOtherMaxBL)
                    dZYOtherMaxBL = vecGDInfo.at(i).dbl;
            }
        }
    }

    QString strLine, strTemp, strValue;
    if (!bJF && !bDX && !bDC && !bBY && !bBJ && !bSS && !bZY) // 没有问题，并且有1个人超过了51%
        return Good(vecGDInfo, vecGDIndex, nZYMaxIndex, dZYMaxBL, dZYOtherMaxBL, vecAllChart, vecAllLine, strError);

    while (true)
    {
        if (bJF)
        {
            JFWT(vecGDInfo, vecGDIndex, vecAllChart, vecAllLine, strError);
            TJFSMax51(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }
        if (bDX)
        {
            DXWT(vecGDInfo, vecGDIndex, nDXIndex, vecAllChart, vecAllLine, strError);
            TJFSMax67(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }
        if (bDC)
        {
            DCWT(vecGDInfo, vecGDIndex, nDCIndex, vecAllChart, vecAllLine, strError);
            TJFSMax55(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }
        if (bBY)
        {
            BYWT(vecGDInfo, vecGDIndex, nBYBigIndex, nBYSmallIndex, vecAllChart, vecAllLine, strError);
            TJFSMax55(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }
        if (bBJ)
        {
            BJWT(vecGDInfo, vecGDIndex, nBJIndex, vecBJOther, vecAllChart, vecAllLine, strError);
            TJFSMax51(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }
        if (bSS)
        {
            SSWT(vecGDInfo, vecGDIndex, dSSMaxBL, vecAllChart, vecAllLine, strError);
            TJFSMax51(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }
        if (bZY)
        {
            ZYWT(vecGDInfo, vecGDIndex, vecAllChart, vecAllLine, strError);
            TJFSMax51(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            GQTZ(vecGDInfo, vecGDIndex, bJF, bDX, bDC, bBY, bBJ, bSS, bZY, vecAllChart, vecAllLine, strError);
            break;
        }

        break;
    }

    return true;
}

bool HistoricalEquitySource::Good(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nMaxIndex, double dMaxBL, double dOtherMaxBL,
                   vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、股权结构合理性分析</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 决策效率与控制权平衡</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>核心创始人持有"
                         + CWTJ_Base::GetBFB(dMaxBL, 100.0f) + "绝对控股权，可独立决定常规重大事项，避免决策僵局</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>控制权集中但不独裁，其他股东合计持股"
                         + CWTJ_Base::GetBFB(100.0f-dMaxBL, 100.0f) + "，具备合理制衡权</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>决策流程清晰，能够快速响应市场变化，把握商业机会</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 股权分配匹配股东价值</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>持股比例差异化设计，体现核心创始人与联合创始人的贡献度差异</li>");
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        if (i != nMaxIndex)
        {
            strTemp = GetCutZeroDouble(vecGDInfo.at(i).dbl);
            strValue += strTemp + "%+";
        }
    }
    if (strValue.right(1) == "+")
        strValue = strValue.left(strValue.length()-1);
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>"
                         + strValue + "的分配方式，兼顾重要参与者与一般参与者的权益</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>无均等持股或股权分散问题，股东角色定位清晰</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 股权稳定性强，无博弈隐患</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>其他股东联合持股（"
                         + CWTJ_Base::GetBFB(100.0f-dMaxBL, 100.0f) + "）无法撼动核心控制权（"
                         + CWTJ_Base::GetBFB(dMaxBL, 100.0f) + "），避免了股东联合对抗的风险；同时单方小股东持股最大仅" + CWTJ_Base::GetBFB(dOtherMaxBL, 100.0f)
                         + "，难以形成个人独大的制衡，股权结构稳定可控</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">4. 适配长期发展需求</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>集中的控制权结构易获得外部投资机构认可，便于后续融资</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>现有股权比例预留了稀释空间，融资后仍可保持核心创始人的相对控股权</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-check text-primary mr-3\"></i>可通过股权转让或增资扩股方式调整股权，灵活性高</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、配套优化建议（非结构性调整）</h2>\n"
                         "            <div class=\"table-responsive advantage-table\">\n"
                         "                <table class=\"w-full border-collapse text-sm\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th class=\"py-3 px-4 text-left border-b w-1/3 text-white\">优化方向</th>\n"
                         "                            <th class=\"py-3 px-4 text-left border-b w-1/3 text-white\">具体措施</th>\n"
                         "                            <th class=\"py-3 px-4 text-left border-b w-1/3 text-white\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr class=\"hover:bg-gray-50\">\n"
                         "                            <td>1. 预留人才激励空间</td>\n"
                         "                            <td>建议核心创始人转让5%-10%股权设立期权池，用于核心人才激励</td>\n"
                         "                            <td>吸引和留存关键人才，提升团队稳定性</td>\n"
                         "                        </tr>\n"
                         "                        <tr class=\"hover:bg-gray-50\">\n"
                         "                            <td>2. 明确股东权利义务</td>\n"
                         "                            <td>签署股东协议，约定分红机制、表决规则、退出条款等</td>\n"
                         "                            <td>避免后续纠纷，保障股权结构长期稳定</td>\n"
                         "                        </tr>\n"
                         "                        <tr class=\"hover:bg-gray-50\">\n"
                         "                            <td>3. 设定股权成熟机制</td>\n"
                         "                            <td>对联合创始人股权设置3-4年成熟周期，绑定长期服务</td>\n"
                         "                            <td>降低股东中途退出对公司的冲击</td>\n"
                         "                        </tr>\n"
                         "                        <tr class=\"hover:bg-gray-50\">\n"
                         "                            <td>4. 规范融资稀释规则</td>\n"
                         "                            <td>提前约定后续融资的股权稀释比例和优先认购权</td>\n"
                         "                            <td>保障所有股东权益，维持股权结构合理性</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::JFWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、现有架构(均分型)核心问题</h2>");
    vecAllLine.push_back("            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 决策僵局风险极高</h5>"
                         "                    <ul class=\"list-group list-group-flush\">\n");
    strTemp.sprintf("%d", vecGDInfo.size());
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>" + strTemp
                         + "方股东持股接近，易出现互相之间的对立局面，导致重大决策无法形成有效多数（通常需达51%及以上）通过，公司运营陷入停滞</li>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 缺乏核心主导股东</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>无股东具备相对控股权，公司战略方向易产生分歧</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>股东意见难以统一，决策效率低下，错失市场机会</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>核心创始人的权益与话语权不匹配，积极性易受打击</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>");

    if (vecGDInfo.size() >= 3)
    {
        vecAllLine.push_back("            <div class=\"card mt-3\">\n"
                             "                <div class=\"card-body\">\n"
                             "                    <h5 class=\"card-title text-primary\">3. 股东联合对抗隐患</h5>\n"
                             "                    <ul class=\"list-group list-group-flush\">\n");
        int nLH = vecGDInfo.size()/2; // 联合
        if (vecGDInfo.size() % 2 == 1)
            ++nLH;
        strTemp.sprintf("%d", nLH);
        int nLY = vecGDInfo.size() - nLH; // 另外
        strValue.sprintf("%d", nLY);
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>任意" + strTemp
                             + "名股东联合（接近50%及以上）可制衡另外" + strValue + "名股东，导致股权博弈加剧</li>\n"
                             "                    </ul>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "\n"
                             "            <div class=\"card mt-3\">\n"
                             "                <div class=\"card-body\">\n"
                             "                    <h5 class=\"card-title text-primary\">4. 长期发展受限</h5>\n"
                             "                    <ul class=\"list-group list-group-flush\">\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>外部投资机构因股权结构分散、决策效率低而谨慎介入</li>\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>后续股权融资时，均等结构易被打破且难以重新平衡</li>\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>核心人才激励缺乏股权空间，难以吸引和留存关键人才</li>\n"
                             "                    </ul>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "        </div>");
    }
    else
    {
        vecAllLine.push_back("            <div class=\"card mt-3\">\n"
                             "                <div class=\"card-body\">\n"
                             "                    <h5 class=\"card-title text-primary\">3. 长期发展受限</h5>\n"
                             "                    <ul class=\"list-group list-group-flush\">\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>外部投资机构因股权结构分散、决策效率低而谨慎介入</li>\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>后续股权融资时，均等结构易被打破且难以重新平衡</li>\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-info-circle text-primary mr-3\"></i>核心人才激励缺乏股权空间，难以吸引和留存关键人才</li>\n"
                             "                    </ul>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "        </div>");
    }

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 确立核心控制股东</td>\n"
                         "                            <td>核心创始人持有相对控股权（51%），确保决策主导权</td>\n"
                         "                            <td>避免决策僵局，保障公司战略连贯性</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 合理分配剩余股权</td>\n"
                         "                            <td>根据股东贡献度、资源投入、角色定位分配剩余股权</td>\n"
                         "                            <td>体现股东价值差异，形成有效制衡</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 预留期权池</td>\n"
                         "                            <td>提取10%股权作为期权池，用于核心人才激励和后续融资</td>\n"
                         "                            <td>支撑公司长期发展，提升团队稳定性</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 明确决策规则</td>\n"
                         "                            <td>约定重大事项表决比例（如三分之二以上通过），配套股东协议</td>\n"
                         "                            <td>减少股权博弈，提高决策效率</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::DXWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nDXIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    if (!vecAllLine.empty())
    {
        vecAllLine.erase(vecAllLine.begin()+vecAllLine.size()-1);
        strTemp = GetCutZeroDouble(vecGDInfo.at(nDXIndex).dbl);
        strValue = GetCutZeroDouble(100.0f-vecGDInfo.at(nDXIndex).dbl);
        vecAllLine.push_back("            <div class=\"tip-card\">\n"
                             "                <h5 class=\"text-warning mb-2\">结构核心特征</h5>");
        if (vecGDInfo.size() == 2)
            vecAllLine.push_back("                <p class=\"mb-0\">控股股东持股比例高达" + strTemp + "%，完全掌控公司所有权和决策权，小股东持股比例极低（仅" + strValue
                                 + "%），属于典型的“吃独食型”股权结构。</p>");
        else
            vecAllLine.push_back("                <p class=\"mb-0\">控股股东持股比例高达" + strTemp + "%，完全掌控公司所有权和决策权，小股东持股比例极低（合计仅" + strValue
                                 + "%），属于典型的“吃独食型”股权结构。</p>");
        vecAllLine.push_back("            </div>\n"
                             "        </div>");
    }

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、吃独食型股权结构核心风险</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 小股东权益无法保障</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>持股比例过低，无法通过表决权影响决策，沦为“象征性股东”</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>知情权、参与权被严重削弱，难以监督控股股东行为</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>分红权实质受限（控股股东可通过关联交易等方式转移利润）</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 决策独裁与经营风险</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>控股股东可单独决定所有事项（包括修改章程、解散公司等），缺乏制衡</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>决策专断易导致战略失误，且无人能有效干预</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>小股东缺乏参与感，难以发挥资源和能力价值</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 团队稳定性极差</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>小股东因股权比例过低、权益无保障，易产生不满情绪，导致核心人才流失；"
                         "新员工也因股权激励空间有限（控股股东难以让渡有意义的股权），难以吸引优秀人才加入</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">4. 长期发展与融资障碍</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>投资机构对“一股独大”结构高度警惕，认为治理结构不完善</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权过度集中导致后续融资时稀释空间不足</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>缺乏股东间的资源互补，公司发展受限</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 降低控股股东比例</td>\n"
                         "                            <td>控股股东减持至67%-70%（仍保持绝对控股权），向核心成员转让股权</td>\n"
                         "                            <td>既保留控制权，又让渡合理权益给核心成员</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 提升关键成员股权</td>");
    if (vecGDInfo.size() <= 4)
        vecAllLine.push_back("                            <td>根据贡献度将核心成员股权提升至10%及以上，形成有效参与</td>");
    else
        vecAllLine.push_back("                            <td>根据贡献度将剩余股权向其他股东分配，形成有效参与</td>");
    vecAllLine.push_back("                            <td>增强团队归属感，激发核心成员积极性</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 设立期权池</td>\n"
                         "                            <td>预留10%股权作为期权池，用于未来人才激励</td>\n"
                         "                            <td>解决人才引进和留存问题，支撑长期发展</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 完善治理结构</td>\n"
                         "                            <td>建立股东会、董事会决策机制，明确小股东权益保障条款</td>\n"
                         "                            <td>形成合理制衡，降低决策风险</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::DCWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nDCIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    if (!vecAllLine.empty())
    {
        vecAllLine.erase(vecAllLine.begin()+vecAllLine.size()-1);
        strTemp  = GetCutZeroDouble(vecGDInfo.at(nDCIndex).dbl);
        strValue = GetCutZeroDouble(100.0f-vecGDInfo.at(nDCIndex).dbl);
        vecAllLine.push_back("            <div class=\"tip-card\">\n"
                             "                <h5 class=\"text-warning mb-2\">结构核心特征</h5>");
        if (vecGDInfo.size() == 2)
            vecAllLine.push_back("                <p class=\"mb-0\">控股股东持股" + strTemp + "%（达到67%绝对控股权线以上），可独立决定所有重大事项；其他股东仅持股"
                             + strValue + "%，无法形成有效制衡，属于典型的“独裁型”股权结构。</p>");
        else
            vecAllLine.push_back("                <p class=\"mb-0\">控股股东持股" + strTemp + "%（达到67%绝对控股权线以上），可独立决定所有重大事项；其他股东合计持股"
                             + strValue + "%，无法形成有效制衡，属于典型的“独裁型”股权结构。</p>");
        vecAllLine.push_back("            </div>\n"
                             "        </div>");
    }

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、独裁型股权结构核心风险</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 决策机制失衡，缺乏有效制衡</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                         "控股股东可单独决定修改章程、增减资、合并分立等重大事项，无需其他股东同意</li>");
    bool bDY10 = false; // 低于10%
    strTemp.clear();
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        if (i != nDCIndex)
        {
            strLine = GetCutZeroDouble(vecGDInfo.at(i).dbl);
            strTemp += strLine + "%+";
        }

        if (vecGDInfo.at(i).dbl < 10.0f)
            bDY10 = true;
    }
    if (strTemp.right(1) == "+")
        strTemp = strTemp.left(strTemp.length()-1);
    strValue = GetCutZeroDouble(100.0f-vecGDInfo.at(nDCIndex).dbl);
    if (vecGDInfo.size() >= 3)
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>其他股东（" + strTemp + "="
                            + strValue + "%）即使联合也无法否决控股股东提案，表决权形同虚设</li>");
    else
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>其他股东（" + strTemp
                             + "）无法否决控股股东提案，表决权形同虚设</li>");
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>易导致决策专断，忽视其他股东意见和公司整体利益</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 中小股东参与感缺失</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>小股东占股虽有一定比例，但无法实质影响决策，易产生消极怠工</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>小股东权益保障薄弱，难以参与公司治理</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权分配与股东贡献可能不匹配，打击核心成员积极性</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 长期发展动力不足</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>由于控股股东过度集权，其他股东缺乏话语权和归属感，难以全身心投入资源和能力；"
                         "同时，外部人才因股权激励空间有限（控股股东放权意愿低），导致公司发展缺乏多元支撑</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">4. 潜在的治理风险</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>控股股东可能通过关联交易、利益输送等方式损害公司及小股东利益</li>");
    if (bDY10)
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>小股东维权成本高（持股未达10%难以提起股东代表诉讼）</li>");
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权结构僵化，难以通过融资或人才引进优化治理</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 适度降低控股比例</td>\n"
                         "                            <td>控股股东减持至51%-55%（保留相对控股权），向核心成员让渡股权</td>\n"
                         "                            <td>平衡控制权与参与权，避免过度独裁</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 提升核心成员话语权</td>");
    if (vecGDInfo.size() <= 5)
        vecAllLine.push_back("                            <td>将主要联合股东股权提升至更高水平，使其具备重大事项协商权</td>");
    else
        vecAllLine.push_back("                            <td>其他股东股权相加值提升至25%-30%，使其具备重大事项协商权</td>");
    vecAllLine.push_back("                            <td>增强核心成员参与感，激发资源投入积极性</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 设立人才激励池</td>\n"
                         "                            <td>预留10%股权作为期权池，由控股股东代持或通过持股平台管理</td>\n"
                         "                            <td>解决人才引进问题，支撑公司长期发展</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 完善治理规则</td>\n"
                         "                            <td>在章程中约定关键岗位任免、重大投资等事项需过半数以上股东同意</td>\n"
                         "                            <td>形成合理决策制衡，降低独裁风险</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::BYWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nBYBigIndex, int nBYSmallIndex,
                   vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    if (!vecAllLine.empty())
    {
        vecAllLine.erase(vecAllLine.begin()+vecAllLine.size()-1);
        strTemp  = GetCutZeroDouble(vecGDInfo.at(nBYBigIndex).dbl);
        strValue = GetCutZeroDouble(vecGDInfo.at(nBYSmallIndex).dbl);
        strLine.sprintf("%d", vecGDIndex.at(nBYSmallIndex)+1);
        vecAllLine.push_back("            <div class=\"tip-card\">\n"
                             "                <h5 class=\"text-warning mb-2\">结构核心特征</h5>\n"
                             "                <p class=\"mb-0\">大股东持股" + strTemp + "%（相对控股权），第【" + strLine + "】号股东持股" + strValue
                             + "%（达到重大事项否决权线及以上）。此结构因34%的否决权设计，易引发持续股权博弈，属于典型“博弈型”股权结构。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }

    QString strDGD; // 大股东
    strDGD.sprintf("%d", vecGDIndex.at(nBYBigIndex)+1);
    strTemp  = GetCutZeroDouble(vecGDInfo.at(nBYBigIndex).dbl);
    strValue = GetCutZeroDouble(vecGDInfo.at(nBYSmallIndex).dbl);
    strLine.sprintf("%d", vecGDIndex.at(nBYSmallIndex)+1);
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、博弈型股权结构核心风险</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 重大事项否决权导致决策僵局</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strLine + "】号股东持股" + strValue
                         + "%，可单独否决需三分之二以上表决权通过的重大事项（如修改章程、增减资等）</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strDGD
                         + "】大股东的" + strTemp + "%无法对抗" + strValue + "%的否决权，双方意见对立时重大决策完全停滞</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>日常经营与重大决策割裂，公司战略难以连贯执行</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 股权博弈常态化，内耗严重</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strLine
                         + "】号股东可利用否决权与大股东长期对抗，争夺公司控制权</li>");
    if (vecGDInfo.size() >= 3)
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>其他股东容易成为“摇摆票”，易引发双方拉拢或利益输送</li>");
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>精力消耗于内部博弈，忽视市场机会与业务发展</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 公司治理稳定性极差</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>双方对抗可能导致管理层分裂、核心团队流失；"
                         "供应商与客户因公司稳定性不足而谨慎合作；投资机构对存在重大决策风险的股权结构普遍回避，导致融资困难。</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n");
    if (vecGDInfo.size() >= 3)
        vecAllLine.push_back("            <div class=\"card mt-3\">\n"
                             "                <div class=\"card-body\">\n"
                             "                    <h5 class=\"card-title text-primary\">4. 关键少数股东绑架风险</h5>\n"
                             "                    <ul class=\"list-group list-group-flush\">\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>其他小股东可能利用“关键票”地位索取超额利益</li>\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strLine
                             + "】号股东与其他小股东联合，可进一步制衡第【" + strDGD + "】号大股东的" + strTemp + "%</li>\n"
                             "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权结构僵化，难以通过协商调整打破博弈僵局</li>\n"
                             "                    </ul>\n"
                             "                </div>\n"
                             "            </div>");
    vecAllLine.push_back("        </div>");

    strLine.sprintf("%d", vecGDIndex.at(nBYSmallIndex)+1);
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 打破否决权平衡</td>\n"
                         "                            <td>调整第【" + strLine + "】号股东持股至33%以下（如30%），使其丧失单独否决权（可优先考虑）；或将大股东增持至67%以上（如70%），掌握绝对控股权（注容易形成独裁）</td>\n"
                         "                            <td>消除单一股东否决权，避免决策僵局</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 重构股权梯度</td>\n"
                         "                            <td>形成清晰的股权层级，明确核心主导方与参与方定位</td>\n"
                         "                            <td>减少博弈空间，明确决策责任主体</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 引入缓冲机制</td>\n"
                         "                            <td>设立10%期权池，由中立持股平台管理，稀释各方比例的同时增加缓冲空间</td>\n"
                         "                            <td>降低直接对抗风险，为后续调整留有余地</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 约定决策规则</td>\n"
                         "                            <td>在股东协议中明确重大事项的协商机制与争议解决途径，限制否决权滥用</td>\n"
                         "                            <td>将博弈纳入规则框架，减少内耗</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::BJWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, int nBJIndex, vector<int>& vecBJOther,
                   vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    vector<int> vec67OtherIndex, vec51OtherIndex;
    for (size_t i=0; i<vecBJOther.size(); ++i)
    {
        if (vecGDInfo.at(nBJIndex).dbl + vecGDInfo.at(vecBJOther.at(i)).dbl >= 67.0f)
            vec67OtherIndex.push_back(vecBJOther.at(i));
        else
            vec51OtherIndex.push_back(vecBJOther.at(i));
    }
    if (!vecAllLine.empty())
    {
        vecAllLine.erase(vecAllLine.begin()+vecAllLine.size()-1);
        vecAllLine.push_back("            <div class=\"tip-card\">\n"
                             "                <h5 class=\"text-warning mb-2\">结构核心特征</h5>");
        strTemp.sprintf("%d", vecGDIndex.at(nBJIndex)+1);
        strValue = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl);
        strLine = "                <p class=\"mb-0\">第【" + strTemp + "】号股东持股" + strValue + "%，虽未达相对控股（51%），但可通过";

        if (!vec67OtherIndex.empty())
        {
            for (size_t i=0; i<vec67OtherIndex.size(); ++i)
            {
                strTemp.sprintf("%d", vecGDIndex.at(vec67OtherIndex.at(i))+1);
                if (i != 0)
                    strLine += "或";
                else
                    strLine += "与";
                strLine += "第【" + strTemp + "】号股东联合（";
                strTemp = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl);
                strLine += strTemp + "%+";
                strTemp = GetCutZeroDouble(vecGDInfo.at(vec67OtherIndex.at(i)).dbl);
                strLine += strTemp + "%=";
                strTemp = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl + vecGDInfo.at(vec67OtherIndex.at(i)).dbl);
                strLine += strTemp + "%）";
                if (i != vec67OtherIndex.size()-1)
                    strLine += "、";
            }
            strLine += "形成超三分之二的绝对表决权，";
        }
        if (!vec67OtherIndex.empty() && !vec51OtherIndex.empty())
            strLine += "还可通过";
        if (!vec51OtherIndex.empty())
        {
            for (size_t i=0; i<vec51OtherIndex.size(); ++i)
            {
                strTemp.sprintf("%d", vecGDIndex.at(vec51OtherIndex.at(i))+1);
                if (i != 0)
                    strLine += "或";
                else
                    strLine += "与";
                strLine += "第【" + strTemp + "】号股东联合（";
                strTemp = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl);
                strLine += strTemp + "%+";
                strTemp = GetCutZeroDouble(vecGDInfo.at(vec51OtherIndex.at(i)).dbl);
                strLine += strTemp + "%=";
                strTemp = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl + vecGDInfo.at(vec51OtherIndex.at(i)).dbl);
                strLine += strTemp + "%）";
                strLine += "";
                if (i != vec51OtherIndex.size()-1)
                    strLine += "、";
            }
            strLine += "形成超50%的相对控股比例，";
        }

        /*for (size_t i=0; i<vecBJOther.size(); ++i)
        {
            strTemp.sprintf("%d", vecGDIndex.at(vecBJOther.at(i))+1);
            if (i != 0)
                strLine += "或";
            strLine += "与第【" + strTemp + "】号股东联合（";
            strTemp = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl);
            strLine += strTemp + "+";
            strTemp = GetCutZeroDouble(vecGDInfo.at(vecBJOther.at(i)).dbl);
            strLine += strTemp + "=";
            strTemp = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl + vecGDInfo.at(vecBJOther.at(i)).dbl);
            strLine += strTemp + "）形成超";
            if (vecGDInfo.at(nBJIndex).dbl + vecGDInfo.at(vecBJOther.at(i)).dbl >= 67.0f)
                strLine += "三分之二的绝对表决权";
            else
                strLine += "50%的相对控股比例";
            if (i != vecBJOther.size()-1)
                strLine += "、";
        }*/
        strLine += "单独绑架剩余股东，属于典型“绑架型”股权结构。</p>";

        /*strTemp.sprintf("%d", vecGDIndex.at(nBJOther1Index)+1);
        strValue = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl) + "%+" + GetCutZeroDouble(vecGDInfo.at(nBJOther1Index).dbl) + "%="
                + GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther1Index).dbl) + "%";
        strLine += "第【" + strTemp + "】号股东（" + strValue + "）或";
        strTemp.sprintf("%d", vecGDIndex.at(nBJOther2Index)+1);
        strValue = GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl) + "%+" + GetCutZeroDouble(vecGDInfo.at(nBJOther2Index).dbl) + "%="
                + GetCutZeroDouble(vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther2Index).dbl) + "%";
        strLine += "第【" + strTemp + "】号股东（" + strValue + "）联合，";
        if (vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther1Index).dbl>=67.0 && vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther2Index).dbl>=67.0)
            strLine += "形成超过三分之二的绝对表决权，单独绑架剩余股东，属于典型“绑架型”股权结构。</p>";
        else
            strLine += "形成超过50%的相对控股比例，单独绑架剩余股东，属于典型“绑架型”股权结构。</p>";*/
        vecAllLine.push_back(strLine);
        vecAllLine.push_back("            </div>\n"
                             "        </div>");
    }

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、绑架型股权结构核心风险</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 联合绑架机制常态化</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">");

    strTemp.sprintf("%d", vecGDIndex.at(nBJIndex)+1);
    strLine = "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strTemp + "】号股东可选择性与";
    if (!vec67OtherIndex.empty())
    {
        for (size_t i=0; i<vec67OtherIndex.size(); ++i)
        {
            strTemp.sprintf("%d", vecGDIndex.at(vec67OtherIndex.at(i))+1);
            if (i == 0)
                strLine += "第【" + strTemp + "】号股东";
            else
                strLine += "或第【" + strTemp + "】号股东";
            if (i != vec67OtherIndex.size()-1)
                strLine += "、";
        }
        strLine += "联合形成超67%的绝对表决权，从而可单独决定修改章程、解散公司等重大事项；";
    }
    if (!vec67OtherIndex.empty() && !vec51OtherIndex.empty())
        strLine += "还可通过选择与";
    if (!vec51OtherIndex.empty())
    {
        for (size_t i=0; i<vec51OtherIndex.size(); ++i)
        {
            strTemp.sprintf("%d", vecGDIndex.at(vec51OtherIndex.at(i))+1);
            if (i == 0)
                strLine += "第【" + strTemp + "】号股东";
            else
                strLine += "或第【" + strTemp + "】号股东";
            if (i != vec51OtherIndex.size()-1)
                strLine += "、";
        }
        strLine += "联合形成超51%的相对控制权，直接决定公司决策方向；";
    }
    /*strTemp.sprintf("%d", vecGDIndex.at(nBJOther1Index)+1);
    strLine += "第【" + strTemp + "】号股东或";
    strTemp.sprintf("%d", vecGDIndex.at(nBJOther2Index)+1);
    strLine += "第【" + strTemp + "】号股东联合，";
    if (vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther1Index).dbl>=67.0 && vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther2Index).dbl>=67.0)
        strLine += "形成超67%的绝对表决权，单独决定修改章程、解散公司等重大事项</li>\n";
    else
        strLine += "形成超51%的相对控制权，直接决定公司决策方向</li>\n";*/
    if (strLine.right(1) == "；")
        strLine = strLine.left(strLine.length()-1);
    strLine += "</li>";
    vecAllLine.push_back(strLine);

    strTemp.sprintf("%d", vecGDIndex.at(nBJIndex)+1);
    //strValue.sprintf("%d", vecGDIndex.at(nBJOther2Index)+1);
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>一旦第【" + strTemp
                         + "】号股东选择与上面的任意股东联合，被排除的其他股东则完全丧失话语权，权益被实质性绑架</li>");
    /*if (vecGDInfo.size() > 3)
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>被排除的股东（第【" + strTemp
                            + "】号或第【" + strValue + "】号及其他股东）则完全丧失话语权，权益被实质性绑架</li>");
    else
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>被排除的股东（第【" + strTemp
                            + "】号或第【" + strValue + "】号）则完全丧失话语权，权益被实质性绑架</li>");*/
    strLine.sprintf("%d", vecGDIndex.at(nBJIndex)+1);
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【"
                         + strLine + "】号股东可通过“分化拉拢”策略，长期掌控实际控制权</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 股东关系脆弱，信任危机频发</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>其他股东因相互制衡又彼此依赖，易产生猜忌与对立</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【"
                         + strLine + "】号股东的“摇摆联合”策略加剧股东间不信任，破坏合作基础</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                         "小股东为避免被绑架，可能采取极端对抗（如知情权诉讼），进一步恶化关系</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 决策效率低下与战略动荡</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>重大决策需依赖第【"
                         + strLine + "】号股东与其中一方的临时联合，导致决策周期长、成本高；且随着联合对象变化，公司战略易出现反复摇摆，损害长期发展。例如：第【"
                         + strLine + "】号股东联合某一个股东通过的项目，可能在后续联合另外一个股东时被否决或调整。</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">4. 资本运作与融资障碍</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>投资机构警惕“联合绑架”风险，认为治理结构不稳定，融资难度大</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权质押、转让等资本运作易因股东间牵制而失败</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>核心人才因股权结构隐患缺乏安全感，难以通过股权激励稳定团队</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 打破联合绑架基础</td>");
    strTemp.sprintf("%d", vecGDIndex.at(nBJIndex)+1);
    if (!vec67OtherIndex.empty() && !vec51OtherIndex.empty())
        vecAllLine.push_back("                            <td>调整第【" + strTemp + "】号股东的比例，使其与任何一方联合均不超过67%或51%，消除控股权</td>\n"
                             "                            <td>避免单一股东通过联合掌控表决权</td>\n");
    else if (!vec67OtherIndex.empty())
        vecAllLine.push_back("                            <td>调整第【" + strTemp + "】号股东的比例，使其与任何一方联合均不超过67%，消除绝对控股权</td>\n"
                             "                            <td>避免单一股东通过联合掌控绝对表决权</td>\n");
    else if (!vec51OtherIndex.empty())
        vecAllLine.push_back("                            <td>调整第【" + strTemp + "】号股东的比例，使其与任何一方联合均不超过51%，消除相对控股权</td>\n"
                             "                            <td>避免单一股东通过联合掌控相对表决权</td>\n");
    /*if (vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther1Index).dbl>=67.0 && vecGDInfo.at(nBJIndex).dbl+vecGDInfo.at(nBJOther2Index).dbl>=67.0)
        vecAllLine.push_back("                            <td>调整第【" + strTemp + "】号股东的比例，使其与任何两方联合均不超过67%，消除绝对控股权</td>\n"
                             "                            <td>避免单一股东通过联合掌控绝对表决权</td>\n");
    else
        vecAllLine.push_back("                            <td>调整第【" + strTemp + "】号股东的比例，使其与任何两方联合均不超过51%，消除相对控股权</td>\n"
                             "                            <td>避免单一股东通过联合掌控相对表决权</td>\n");*/
    vecAllLine.push_back("                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 构建稳定制衡结构</td>\n"
                         "                            <td>形成梯度明确的股权分布，明确核心主导方</td>\n"
                         "                            <td>减少联合博弈空间，建立可预期的决策机制</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 设立缓冲机制</td>\n"
                         "                            <td>引入10%期权池，由大股东代持，稀释其他股东比例的同时增强控制权稳定性</td>\n"
                         "                            <td>兼顾激励需求与控制权巩固</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 固化决策规则</td>\n"
                         "                            <td>在章程中约定重大事项需全体股东三分之二以上同意，限制临时联合的效力</td>\n"
                         "                            <td>从规则层面防止绑架行为，保障小股东权益</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::SSWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, double dSSMaxBL, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    if (!vecAllLine.empty())
    {
        vecAllLine.erase(vecAllLine.begin()+vecAllLine.size()-1);
        strTemp.sprintf("%d", vecGDInfo.size());
        strValue = GetCutZeroDouble(dSSMaxBL);
        vecAllLine.push_back("            <div class=\"tip-card\">\n"
                             "                <h5 class=\"text-warning mb-2\">结构核心特征</h5>\n"
                             "                <p class=\"mb-0\">" + strTemp + "名股东持股比例分散（最高" + strValue + "%，均低于34%否决权线），无绝对或相对控股股东；"
                             "任何重大决策需多名股东联合（合计超67%）才能通过，易形成“议而不决”的散沙状态，属于典型“散沙型”股权结构。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }

    strTemp.sprintf("%d", vecGDInfo.size());
    strValue = GetCutZeroDouble(dSSMaxBL);
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、散沙型股权结构核心风险</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 重大决策陷入僵局</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                         "修改章程、增减资等重大事项需67%以上表决权，需多名股东达成共识，协调成本极高</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第一大股东仅" + strValue
                         + "%，无法主导决策，易因少数股东反对导致议案流产</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>日常经营决策（需50%以上）也可能因股东意见分歧而停滞</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 股东利益碎片化，内耗严重</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>" + strTemp
                         + "名股东诉求差异大（如短期套现、长期发展、控制权争夺等），难以形成战略共识</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                         "易形成小团体博弈（如部分股东联合起来对抗其他股东），消耗管理精力</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>无人对公司最终结果负责，决策失误时相互推诿</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 治理结构失效，管理混乱</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                         "因股权分散，管理层可能失去有效监督或被多方股东干预；核心岗位任免频繁（如CEO、财务负责人），导致经营策略连贯性差；员工因公司治理混乱缺乏归属感，人才流失率高。</li>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">4. 融资与资本化障碍</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>投资机构因“无实际控制人”、决策效率低而回避投资</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                         "IPO或并购时，监管机构对分散股权的治理有效性存疑，审核通过率低</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权质押、转让等操作需多方同意，流动性极差</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 确立核心主导股东</td>\n"
                         "                            <td>通过股权转让使第一大股东持股提升至51%以上，明确控制权主体</td>\n"
                         "                            <td>解决决策效率问题，形成清晰的责任主体</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 精简股东数量</td>\n"
                         "                            <td>合并小股东股权（如通过持股平台整合），减少小股东人数</td>\n"
                         "                            <td>降低协调成本，避免利益过度碎片化</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 引入期权池缓冲</td>\n"
                         "                            <td>预留10%股权作为激励池，由核心股东代持，稀释分散股权比例</td>\n"
                         "                            <td>兼顾人才激励与股权集中需求</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 完善委托投票机制</td>\n"
                         "                            <td>小股东将部分表决权委托给核心股东，在保持收益权的同时提升决策效率</td>\n"
                         "                            <td>在不改变股权比例的前提下，强化主导方控制权</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::ZYWT(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp, strValue;
    int nZYMaxIndex = 0;
    double dZYMaxBL = 0.0f;
    double dMax = 0.0f;
    for (size_t i=0; i<vecGDInfo.size(); ++i)
    {
        if (vecGDInfo.at(i).dbl > dMax)
        {
            nZYMaxIndex = i;
            dMax        = vecGDInfo.at(i).dbl;
        }
    }
    dZYMaxBL = dMax;
    if (!vecAllLine.empty())
    {
        vecAllLine.erase(vecAllLine.begin()+vecAllLine.size()-1);
        strTemp.sprintf("%d", vecGDIndex.at(nZYMaxIndex)+1);
        strValue = GetCutZeroDouble(dZYMaxBL);
        vecAllLine.push_back("            <div class=\"tip-card\">\n"
                             "                <h5 class=\"text-warning mb-2\">结构核心特征</h5>\n"
                             "                <p class=\"mb-0\">第【" + strTemp + "】号股东持股" + strValue + "%（未超51%相对控股权），其余股东持股分散。"
                             "关键风险在于：其他股东可联合起来对抗第【" + strTemp + "】号股东，导致控制权归属模糊，形成持续争议，属于典型“争议型”股权结构。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }

    strTemp.sprintf("%d", vecGDIndex.at(nZYMaxIndex)+1);
    strValue = GetCutZeroDouble(dZYMaxBL);
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">二、争议型股权结构核心风险</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">1. 控制权归属模糊，对抗常态化</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strTemp
                         + "】号股东虽为最大持股方，但" + strValue + "%无法单独通过重大决策（需50%以上），需依赖小股东支持</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>其他股东如有多名联合，股份相加后可接近或超过第【"
                         + strTemp + "】号股东的" + strValue + "%，形成有效对抗</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>控制权争夺可能延伸至董事会、管理层，导致公司分裂</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">2. 决策依赖临时联盟，稳定性极差</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>第【" + strTemp
                         + "】号股东需持续拉拢其他小股东才能通过日常决策，协商成本极高</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>"
                           "小股东可能以“支持”为筹码索取超额利益（如特殊分红、岗位安排）</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>联盟关系脆弱，易因利益分歧破裂，导致决策反复或停滞</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">3. 重大事项易被少数股东绑架</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\">修改章程、增减资等需67%以上表决权的事项，第【" + strTemp
                         + "】号股东需联合多名股东才能通过，任何参与方反对均可否决议案；而其他股东若联合达34%，可直接行使否决权，进一步加剧决策僵局。</li>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"card mt-3\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title text-primary\">4. 资本运作与战略落地障碍</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>投资机构因“控制权争议”风险回避投资，融资难度大</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>长期战略因股东分歧难以执行，错失市场机会</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-exclamation-circle text-primary\"></i>股权流动性差（转让需多方同意），股东退出困难</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">三、股权结构优化解决方案</h2>\n"
                         "            <div class=\"table-responsive solution-table\">\n"
                         "                <table class=\"table table-bordered table-hover\">\n"
                         "                    <thead>\n"
                         "                        <tr>\n"
                         "                            <th scope=\"col\" class=\"text-center\">优化方向</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">具体措施</th>\n"
                         "                            <th scope=\"col\" class=\"text-center\">预期效果</th>\n"
                         "                        </tr>\n"
                         "                    </thead>\n"
                         "                    <tbody>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">1. 明确控制权主体</td>\n"
                         "                            <td>大股东增持至51%以上，通过股权转让或增资扩股实现，奠定相对控股地位</td>\n"
                         "                            <td>消除控制权争议，明确决策主导方</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">2. 整合分散股权</td>\n"
                         "                            <td>合并小股东股权，控制直接股东为4-5方</td>\n"
                         "                            <td>降低协调成本，避免小股东过度制约</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">3. 设立缓冲机制</td>\n"
                         "                            <td>引入10%期权池，由大股东代持，稀释其他股东比例的同时增强控制权稳定性</td>\n"
                         "                            <td>兼顾激励需求与控制权巩固</td>\n"
                         "                        </tr>\n"
                         "                        <tr>\n"
                         "                            <td class=\"text-center\">4. 固化支持联盟</td>\n"
                         "                            <td>与核心小股东签署一致行动协议，锁定长期支持</td>\n"
                         "                            <td>在不改变股权比例的前提下，强化决策效率</td>\n"
                         "                        </tr>\n"
                         "                    </tbody>\n"
                         "                </table>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalEquitySource::TJFSMax55(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                        vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    int nGDCount = vecGDInfo.size();
    QString strGDCount;
    strGDCount.sprintf("%d", nGDCount);

    QString strLine = "    data_des_pie = [";
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">四、推荐的合理股权结构</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-header\">\n"
                         "                    优化后股权比例推荐（" + strGDCount + "方+期权池）\n"
                         "                </div>\n"
                         "                <ul class=\"list-group list-group-flush\">");
    QString strHXGQ;
    if (vecGDInfo.size() == 2)
    {
        vecAllLine.push_back("                    <li class=\"list-group-item\">控股股东（A）：60%（保留相对控股权）</li>");
        strLine += "(\"控股股东A\", 60), ";
        strHXGQ = "60%";
    }
    else
    {
        vecAllLine.push_back("                    <li class=\"list-group-item\">控股股东（A）：55%（保留相对控股权）</li>");
        strLine += "(\"控股股东A\", 55), ";
        strHXGQ = "55%";
    }
    switch (nGDCount)
    {
    case 2:
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心成员B：30%（重要参与方，具备话语权）</li>");
        strLine += "(\"核心成员B\", 30), ";
        break;
    case 3:
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心成员B：25%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        strLine += "(\"核心成员B\", 25), ";
        strLine += "(\"股东C\", 10), ";
        break;
    case 4:
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心成员B：20%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        strLine += "(\"核心成员B\", 20), ";
        strLine += "(\"股东C\", 10), ";
        strLine += "(\"股东D\", 5), ";
        break;
    case 5:
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心成员B：15%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        strLine += "(\"核心成员B\", 15), ";
        strLine += "(\"股东C\", 10), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        break;
    case 6:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 10), ";
        strLine += "(\"股东C\", 10), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        break;
    case 7:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 10), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        break;
    case 8:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        strLine += "(\"股东H\", 5), ";
        break;
    case 9:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东I：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        strLine += "(\"股东H\", 3), ";
        strLine += "(\"股东I\", 2), ";
        break;
    case 10:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东I：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东J：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 3), ";
        strLine += "(\"股东H\", 3), ";
        strLine += "(\"股东I\", 2), ";
        strLine += "(\"股东J\", 2), ";
        break;
    default:
        break;
    }
    strLine += "(\"期权池\", 10), ";
    strLine += "]";

    vecAllLine.push_back("                    <li class=\"list-group-item\">期权池：10%（用于人才激励）</li>\n"
                         "                </ul>\n"
                         "            </div>\n"
                         "\n"
                         "            <h3 class=\"mt-4\">推荐股权结构可视化</h3>\n"
                         "            {pie_des_html}\n"
                         "\n"
                         "            <div class=\"card mt-4\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title\">推荐结构优势分析</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>控股股东" + strHXGQ +
                         "保持相对控股权，可主导日常决策但无法单方决定重大事项</li>");
    if (vecGDInfo.size() <= 5)
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>"
                             "其他核心成员持股有一定分量，具备实质话语权，形成有效协商机制，但未达34%的重大事项否决线，防止股权博弈</li>");
    else
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>"
                             "其他股东合计持股有一定分量，具备一定话语权，形成有效协商机制，但未达34%的重大事项否决线，防止股权博弈</li>");
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>10%期权池解决人才激励问题，增强团队稳定性</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>股权结构兼顾控制权与制衡性，符合现代公司治理原则</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>保留核心创始人的主导地位，同时防止其出现一家过大的独裁现象</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    QString strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10, strColor11;
    CWTJ_Base::GetRandom11ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10, strColor11);
    QList<QString> lst;
    lst.append(strColor1);
    lst.append(strColor2);
    lst.append(strColor3);
    lst.append(strColor4);
    lst.append(strColor5);
    lst.append(strColor6);
    lst.append(strColor7);
    lst.append(strColor8);
    lst.append(strColor9);
    lst.append(strColor10);
    lst.append(strColor11);

    vecAllChart.push_back(strLine);
    vecAllChart.push_back((QString)"    des_custom_formatter = \"{b}\\n({d}%)\"");
    vecAllChart.push_back("    pie_des = (");
    vecAllChart.push_back("        Pie()");
    strLine = "        .add(\"优化后" + strGDCount + "方股东股权结构\", data_des_pie, radius=[\"35%\", \"75%\"], center=[\"50%\", \"50%\"], "
                                              "color=[";
    for (size_t i=0; i<vecGDInfo.size()+1; ++i)
    {
        strLine += "\"" + lst.at(i) + "\", ";
    }
    strLine += "])";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"优化后" + strGDCount + "方股东股权结构（含10%期权池）" + "\", pos_left=\"28%\", pos_top=\"1%\",),");
    vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"2%\", is_show=False),");
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
    strLine = "        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
              " {var colorList = [";
    for (size_t i=0; i<vecGDInfo.size()+1; ++i)
    {
        strLine += "'" + lst.at(i) + "', ";
    }
    strLine += "];return colorList[params.dataIndex];}\"\"\")),";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=des_custom_formatter, font_size=14),avoid_label_overlap=False)");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    pie_des_html = pie_des.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool HistoricalEquitySource::TJFSMax67(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                        vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    int nGDCount = vecGDInfo.size();
    QString strGDCount;
    strGDCount.sprintf("%d", nGDCount);

    QString strLine = "    data_des_pie = [";
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">四、推荐的合理股权结构</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-header\">\n"
                         "                    优化后股权比例推荐（" + strGDCount + "方+期权池）\n"
                         "                </div>\n"
                         "                <ul class=\"list-group list-group-flush\">\n"
                         "                    <li class=\"list-group-item\">控股股东A：67%（保持绝对控股权）</li>");
    strLine += "(\"控股股东A\", 67), ";
    switch (nGDCount)
    {
    case 2:
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心成员B：23%（核心成员，具备一定话语权）</li>");
        strLine += "(\"核心成员B\", 23), ";
        break;
    case 3:
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心成员B：15%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：8%（参与方，享受分红权）</li>");
        strLine += "(\"核心成员B\", 15), ";
        strLine += "(\"股东C\", 8), ";
        break;
    case 4:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：8%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 10), ";
        strLine += "(\"股东C\", 8), ";
        strLine += "(\"股东D\", 5), ";
        break;
    case 5:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：8%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 8), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        break;
    case 6:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：3%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 3), ";
        break;
    case 7:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 3), ";
        strLine += "(\"股东F\", 3), ";
        strLine += "(\"股东G\", 2), ";
        break;
    case 8:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 3), ";
        strLine += "(\"股东E\", 3), ";
        strLine += "(\"股东F\", 3), ";
        strLine += "(\"股东G\", 2), ";
        strLine += "(\"股东H\", 2), ";
        break;
    case 9:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东I：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 3), ";
        strLine += "(\"股东D\", 3), ";
        strLine += "(\"股东E\", 3), ";
        strLine += "(\"股东F\", 3), ";
        strLine += "(\"股东G\", 2), ";
        strLine += "(\"股东H\", 2), ";
        strLine += "(\"股东I\", 2), ";
        break;
    case 10:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东I：2%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东J：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 3), ";
        strLine += "(\"股东C\", 3), ";
        strLine += "(\"股东D\", 3), ";
        strLine += "(\"股东E\", 3), ";
        strLine += "(\"股东F\", 3), ";
        strLine += "(\"股东G\", 2), ";
        strLine += "(\"股东H\", 2), ";
        strLine += "(\"股东I\", 2), ";
        strLine += "(\"股东J\", 2), ";
        break;
    default:
        break;
    }
    strLine += "(\"期权池\", 10), ";
    strLine += "]";

    vecAllLine.push_back("                    <li class=\"list-group-item\">期权池：10%（用于人才激励）</li>\n"
                         "                </ul>\n"
                         "            </div>\n"
                         "\n"
                         "            <h3 class=\"mt-4\">推荐股权结构可视化</h3>\n"
                         "            {pie_des_html}\n"
                         "\n"
                         "            <div class=\"card mt-4\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title\">推荐结构优势分析</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>控股股东67%仍掌握重大事项决策权，保障战略稳定</li>");
    if (vecGDInfo.size() == 2)
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>其他成员持股23%，具备参与感和话语权</li>");
    else
        vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>其他成员合计持股23%，具备参与感和话语权</li>");
    vecAllLine.push_back("                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>预留10%期权池，解决人才激励问题</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>股权分配兼顾控制权与团队激励，平衡短期稳定与长期发展</li>\n"
                         "                        <li class=\"list-group-item\"><i class=\"fa fa-lightbulb-o text-primary\"></i>治理结构更完善，易获得外部资源支持</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    QString strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10, strColor11;
    CWTJ_Base::GetRandom11ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10, strColor11);
    QList<QString> lst;
    lst.append(strColor1);
    lst.append(strColor2);
    lst.append(strColor3);
    lst.append(strColor4);
    lst.append(strColor5);
    lst.append(strColor6);
    lst.append(strColor7);
    lst.append(strColor8);
    lst.append(strColor9);
    lst.append(strColor10);
    lst.append(strColor11);

    vecAllChart.push_back(strLine);
    vecAllChart.push_back((QString)"    des_custom_formatter = \"{b}\\n({d}%)\"");
    vecAllChart.push_back("    pie_des = (");
    vecAllChart.push_back("        Pie()");
    strLine = "        .add(\"优化后" + strGDCount + "方股东股权结构\", data_des_pie, radius=[\"35%\", \"75%\"], center=[\"50%\", \"50%\"], "
                                              "color=[";
    for (size_t i=0; i<vecGDInfo.size()+1; ++i)
    {
        strLine += "\"" + lst.at(i) + "\", ";
    }
    strLine += "])";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"优化后" + strGDCount + "方股东股权结构（含10%期权池）" + "\", pos_left=\"28%\", pos_top=\"1%\",),");
    vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"2%\", is_show=False),");
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
    strLine = "        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
              " {var colorList = [";
    for (size_t i=0; i<vecGDInfo.size()+1; ++i)
    {
        strLine += "'" + lst.at(i) + "', ";
    }
    strLine += "];return colorList[params.dataIndex];}\"\"\")),";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=des_custom_formatter, font_size=14),avoid_label_overlap=False)");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    pie_des_html = pie_des.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool HistoricalEquitySource::TJFSMax51(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                        vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    int nGDCount = vecGDInfo.size();
    QString strGDCount;
    strGDCount.sprintf("%d", nGDCount);

    QString strLine = "    data_des_pie = [";
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">四、推荐的合理股权结构</h2>\n"
                         "            <div class=\"card\">\n"
                         "                <div class=\"card-header\">\n"
                         "                    " + strGDCount + "方合伙最优股权比例推荐（含10%期权池）\n"
                         "                </div>\n"
                         "                <ul class=\"list-group list-group-flush\">");
    QString strHXGQ; // 核心股权
    if (vecGDInfo.size() == 2)
    {
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心创始人A：60%（绝对控股，掌握决策权）</li>");
        strLine += "(\"核心创始人A\", 60), ";
        strHXGQ = "60%";
    }
    else
    {
        vecAllLine.push_back("                    <li class=\"list-group-item\">核心创始人A：51%（绝对控股，掌握决策权）</li>");
        strLine += "(\"核心创始人A\", 51), ";
        strHXGQ = "51%";
    }
    switch (nGDCount)
    {
    case 2:
        vecAllLine.push_back("                    <li class=\"list-group-item\">联合创始人B：30%（重要参与方，具备话语权）</li>");
        strLine += "(\"联合创始人B\", 30), ";
        break;
    case 3:
        vecAllLine.push_back("                    <li class=\"list-group-item\">联合创始人B：29%（重要参与方，具备一定话语权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        strLine += "(\"联合创始人B\", 29), ";
        strLine += "(\"股东C\", 10), ";
        break;
    case 4:
        vecAllLine.push_back("                    <li class=\"list-group-item\">联合创始人B：19%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：10%（参与方，享受分红权）</li>");
        strLine += "(\"联合创始人B\", 19), ";
        strLine += "(\"股东C\", 10), ";
        strLine += "(\"股东D\", 10), ";
        break;
    case 5:
        vecAllLine.push_back("                    <li class=\"list-group-item\">联合创始人B：19%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        strLine += "(\"联合创始人B\", 19), ";
        strLine += "(\"股东C\", 10), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        break;
    case 6:
        vecAllLine.push_back("                    <li class=\"list-group-item\">联合创始人B：19%（提升参与权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        strLine += "(\"联合创始人B\", 19), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        break;
    case 7:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：10%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：9%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 10), ";
        strLine += "(\"股东C\", 9), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        break;
    case 8:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：9%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：5%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 9), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        strLine += "(\"股东H\", 5), ";
        break;
    case 9:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东I：4%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        strLine += "(\"股东H\", 5), ";
        strLine += "(\"股东I\", 4), ";
        break;
    case 10:
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东B：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东C：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东D：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东E：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东F：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东G：5%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东H：4%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东I：3%（参与方，享受分红权）</li>");
        vecAllLine.push_back("                    <li class=\"list-group-item\">股东J：2%（参与方，享受分红权）</li>");
        strLine += "(\"股东B\", 5), ";
        strLine += "(\"股东C\", 5), ";
        strLine += "(\"股东D\", 5), ";
        strLine += "(\"股东E\", 5), ";
        strLine += "(\"股东F\", 5), ";
        strLine += "(\"股东G\", 5), ";
        strLine += "(\"股东H\", 4), ";
        strLine += "(\"股东I\", 3), ";
        strLine += "(\"股东J\", 2), ";
        break;
    default:
        break;
    }
    strLine += "(\"期权池\", 10), ";
    strLine += "]";

    vecAllLine.push_back("                    <li class=\"list-group-item\">期权池：10%（用于人才激励和后续融资）</li>\n"
                         "                </ul>\n"
                         "            </div>\n"
                         "\n"
                         "            <h3 class=\"mt-4\">推荐股权结构可视化</h3>\n"
                         "            {pie_des_html}\n"
                         "\n"
                         "            <div class=\"card mt-4\">\n"
                         "                <div class=\"card-body\">\n"
                         "                    <h5 class=\"card-title\">推荐结构优势分析</h5>\n"
                         "                    <ul class=\"list-group list-group-flush\">\n"
                         "                        <li class=\"list-group-item\">1. 核心创始人" + strHXGQ + "绝对控股，确保决策效率和战略一致性</li>");
    if (vecGDInfo.size() > 2)
        vecAllLine.push_back("                        <li class=\"list-group-item\">2. 任意其他股东联合（小于51%）无法撼动核心控制权</li>");
    else
        vecAllLine.push_back("                        <li class=\"list-group-item\">2. 其他股东（小于34%）无法撼动核心控制权</li>");
    vecAllLine.push_back("                        <li class=\"list-group-item\">3. 预留10%期权池，为公司人才激励和后续融资预留空间</li>\n"
                         "                        <li class=\"list-group-item\">4. 结构清晰稳定，易被外部投资机构认可</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    QString strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10, strColor11;
    CWTJ_Base::GetRandom11ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5, strColor6, strColor7, strColor8, strColor9, strColor10, strColor11);
    QList<QString> lst;
    lst.append(strColor1);
    lst.append(strColor2);
    lst.append(strColor3);
    lst.append(strColor4);
    lst.append(strColor5);
    lst.append(strColor6);
    lst.append(strColor7);
    lst.append(strColor8);
    lst.append(strColor9);
    lst.append(strColor10);
    lst.append(strColor11);

    vecAllChart.push_back(strLine);
    vecAllChart.push_back((QString)"    des_custom_formatter = \"{b}\\n({d}%)\"");
    vecAllChart.push_back("    pie_des = (");
    vecAllChart.push_back("        Pie()");
    strLine = "        .add(\"优化后" + strGDCount + "方股东股权结构\", data_des_pie, radius=[\"35%\", \"75%\"], center=[\"50%\", \"50%\"], "
                                              "color=[";
    for (size_t i=0; i<vecGDInfo.size()+1; ++i)
    {
        strLine += "\"" + lst.at(i) + "\", ";
    }
    strLine += "])";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("        .set_global_opts(title_opts=opts.TitleOpts(title=\"优化后" + strGDCount + "方股东股权结构（含10%期权池）" + "\", pos_left=\"28%\", pos_top=\"1%\",),");
    vecAllChart.push_back("            legend_opts=opts.LegendOpts(orient=\"vertical\", pos_top=\"12%\", pos_left=\"2%\", is_show=False),");
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"item\", formatter=\"{a} <br/>{b}: {c} ({d}%)\"),)");
    strLine = "        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode(\"\"\"function(params)"
              " {var colorList = [";
    for (size_t i=0; i<vecGDInfo.size()+1; ++i)
    {
        strLine += "'" + lst.at(i) + "', ";
    }
    strLine += "];return colorList[params.dataIndex];}\"\"\")),";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("            label_opts=opts.LabelOpts(formatter=des_custom_formatter, font_size=14),avoid_label_overlap=False)");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    pie_des_html = pie_des.render_embed()");
    vecAllChart.push_back("");

    return true;
}

bool HistoricalEquitySource::GQTZ(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, bool bJF, bool bDX, bool bDC, bool bBY, bool bBJ, bool bSS, bool bZY,
                   vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    set<ENUM_GQTZ_MS> setGQTZ;
    vecAllLine.push_back("        <div class=\"section\">\n"
                         "            <h2 class=\"section-title\">五、股权结构调整实施方法建议</h2>");
    QString strBJQYSYQFL;
    strBJQYSYQFL =       "            <div class=\"implementation-card\">\n"
                         "                <h5 class=\"text-success mb-3\"><i class=\"fa fa-handshake-o\"></i> 方法介绍：表决权与收益权分离（无需变更股权比例）</h5>\n"
                         "                <ul class=\"list-group list-group-flush\">\n"
                         "                    <li class=\"list-group-item\"><strong>核心逻辑</strong>：通过协议约定股东将表决权委托给核心方行使，同时保留或提高其收益权（如分红比例、增值权），实现“控制权集中+经济利益保障”的平衡。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>适用场景</strong>：股权比例固化难以调整（如股东分歧大）、需快速稳定控制权。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>操作要点</strong>：\n"
                         "                        - 明确委托范围（全部事项/特定事项如重大决策）、期限（永久/定期续约）；\n"
                         "                        - 约定收益补偿机制（如额外分红比例、业绩对赌奖励）；\n"
                         "                        - 协议需公证并在公司章程中补充约定，避免效力争议。\n"
                         "                    </li>\n"
                         "                </ul>\n"
                         "            </div>";
    QString strGDLMJZ;
    strGDLMJZ =          "            <div class=\"implementation-card\">\n"
                         "                <h5 class=\"text-success mb-3\"><i class=\"fa fa-users\"></i> 方法介绍：股东联盟机制（解决分散化问题）</h5>\n"
                         "                <ul class=\"list-group list-group-flush\">\n"
                         "                    <li class=\"list-group-item\"><strong>核心逻辑</strong>：通过一致行动协议、投票权联盟等形式，将分散的股权表决权集中到核心团队，形成稳定的决策主体。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>适用场景</strong>：股东多且分散、需对抗联合风险。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>操作要点</strong>：\n"
                         "                        - 明确联盟牵头方（通常为第一大股东）及决策规则（如“少数服从多数”或“跟随牵头方”）；\n"
                         "                        - 约定违约责任（如违反联盟需赔偿损失）；\n"
                         "                        - 期限建议与企业战略周期匹配（3-10年），避免短期变动。\n"
                         "                    </li>\n"
                         "                </ul>\n"
                         "            </div>";
    QString strGQJGZH;
    strGQJGZH =          "            <div class=\"implementation-card\">\n"
                         "                <h5 class=\"text-success mb-3\"><i class=\"fa fa-building\"></i> 方法介绍：股权架构整合（长期治理优化）</h5>\n"
                         "                <ul class=\"list-group list-group-flush\">\n"
                         "                    <li class=\"list-group-item\"><strong>核心逻辑</strong>：通过持股平台（有限合伙/有限公司）整合小股东股权，由核心方担任平台管理者（如GP），实现“股权集中管理+收益按比例分配”。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>适用场景</strong>：股东数量多（5方以上）、股权分散、需预留激励空间的结构。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>操作要点</strong>：\n"
                         "                        - 平台类型选择（有限合伙适合控制权集中，有限公司适合合规性要求高的场景）；\n"
                         "                        - 明确平台内部收益分配规则（按原持股比例或约定比例）；\n"
                         "                        - 办理股权工商变更，确保架构合法性。\n"
                         "                    </li>\n"
                         "                </ul>\n"
                         "            </div>";
    QString strDTGQTZ;
    strDTGQTZ =          "            <div class=\"implementation-card\">\n"
                         "                <h5 class=\"text-success mb-3\"><i class=\"fa fa-balance-scale\"></i> 方法介绍：动态股权调整（结合企业发展阶段）</h5>\n"
                         "                <ul class=\"list-group list-group-flush\">\n"
                         "                    <li class=\"list-group-item\"><strong>核心逻辑</strong>：通过增资扩股、股权转让等方式，分阶段调整股权比例，既避免一次性调整的阻力，又能匹配企业不同阶段的治理需求。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>适用场景</strong>：尤其适合成长期企业（需引入资金/人才）。</li>\n"
                         "                    <li class=\"list-group-item\"><strong>操作要点</strong>：\n"
                         "                        - 制定阶梯式调整计划（如几年内分多次增资，关键股东每次增持一定比例）；\n"
                         "                        - 约定优先认购权（保障核心股东控制权不被稀释）；\n"
                         "                        - 结合估值提升设计股权转让价格，平衡各方利益。\n"
                         "                    </li>\n"
                         "                </ul>\n"
                         "            </div>";
    if (bJF || bDX || bDC || bBY || bBJ || bZY)
    {
        if (setGQTZ.find(eBJQYSYQFL) == setGQTZ.end())
        {
            vecAllLine.push_back(strBJQYSYQFL);
            setGQTZ.insert(eBJQYSYQFL);
        }
        if (vecGDInfo.size() > 5)
        {
            if (setGQTZ.find(eGQJGZH) == setGQTZ.end())
            {
                vecAllLine.push_back(strGQJGZH);
                setGQTZ.insert(eGQJGZH);
            }
        }
        if (setGQTZ.find(eDTGQTZ) == setGQTZ.end())
        {
            vecAllLine.push_back(strDTGQTZ);
            setGQTZ.insert(eDTGQTZ);
        }
    }
#if 0
    if (bDX)
    {
        vecAllLine.push_back(strBJQYSYQFL);
        if (vecGDInfo.size() > 5)
            vecAllLine.push_back(strGQJGZH);
        vecAllLine.push_back(strDTGQTZ);
    }
    if (bDC)
    {
        vecAllLine.push_back(strBJQYSYQFL);
        if (vecGDInfo.size() > 5)
            vecAllLine.push_back(strGQJGZH);
        vecAllLine.push_back(strDTGQTZ);
    }
    if (bBY)
    {
        vecAllLine.push_back(strBJQYSYQFL);
        if (vecGDInfo.size() > 5)
            vecAllLine.push_back(strGQJGZH);
        vecAllLine.push_back(strDTGQTZ);
    }
    if (bBJ)
    {
        vecAllLine.push_back(strBJQYSYQFL);
        if (vecGDInfo.size() > 5)
            vecAllLine.push_back(strGQJGZH);
        vecAllLine.push_back(strDTGQTZ);
    }
#endif
    if (bSS)
    {
        if (setGQTZ.find(eGDLMJZ) == setGQTZ.end())
        {
            vecAllLine.push_back(strGDLMJZ);
            setGQTZ.insert(eGDLMJZ);
        }
        if (setGQTZ.find(eGQJGZH) == setGQTZ.end())
        {
            vecAllLine.push_back(strGQJGZH);
            setGQTZ.insert(eGQJGZH);
        }
        if (setGQTZ.find(eDTGQTZ) == setGQTZ.end())
        {
            vecAllLine.push_back(strDTGQTZ);
            setGQTZ.insert(eDTGQTZ);
        }
    }
#if 0
    if (bZY)
    {
        vecAllLine.push_back(strBJQYSYQFL);
        if (vecGDInfo.size() > 5)
            vecAllLine.push_back(strGQJGZH);
        vecAllLine.push_back(strDTGQTZ);
    }
#endif

    vecAllLine.push_back("        </div>");
    return true;
}

bool HistoricalEquitySource::GDSFFX(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    int nGRGDCount   = 0;
    int nYXGSGDCount = 0;
    int nGRDZGDCount = 0;
    int nHHQYGDCount = 0;
    for (int i=0; i<vecGDInfo.size(); ++i)
    {
        switch (vecGDInfo.at(i).eGDType)
        {
        case eGD_GR:
            ++nGRGDCount;
            break;
        case eGD_YXGS:
            ++nYXGSGDCount;
            break;
        case eGD_GRDZ:
            ++nGRDZGDCount;
            break;
        case eGD_HHQY:
            ++nHHQYGDCount;
            break;
        }
    }

    QString strTemp, strValue;
    if (nGRGDCount >= 1)
    {
        strTemp.sprintf("%d", nGRGDCount);
        vecAllLine.push_back("        <div class=\"section mt-4\">\n"
                             "            <h2 class=\"section-title\">自然人（" + strTemp + "人）作为股东的优劣势分析</h2>\n"
                             "\n"
                             "            <div class=\"shareholder-analysis\">\n"
                             "                <div class=\"shareholder-analysis-header\">\n"
                             "                    自然人股东（个人直接持股）的核心特征评价\n"
                             "                </div>\n"
                             "                <div class=\"shareholder-pros-cons\">\n"
                             "                    <div class=\"shareholder-pros\">\n"
                             "                        <h5 class=\"pros-title\"><i class=\"fa fa-plus-circle text-success\"></i> 主要优势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>模式简单，操作成本低</strong>\n"
                             "                            <p>无需设立中间持股实体（如有限公司、合伙企业），股权登记、工商变更等流程直接以个人名义办理，模式较简单，适合初创阶段快速启动。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>深度参与公司治理</strong>\n"
                             "                            <p>自然人股东可直接行使表决权、提名董事等权利，无需通过持股平台层级传递，便于快速响应决策需求，尤其适合核心创始人深度掌控企业的场景。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>利润分配直接，流程简化</strong>\n"
                             "                            <p>公司分红在缴纳完分红个税后，可直接打入个人银行账户，无需经过多层实体划转，减少资金滞留环节，对于需要快速兑现投资收益的股东更具吸引力。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>退出机制相对灵活</strong>\n"
                             "                            <p>股权转让时可直接与受让方签署协议，无需通过股东会、董事会等多层决策程序（除非章程另有约定），尤其适合小股东快速套现退出。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                    <div class=\"shareholder-cons\">\n"
                             "                        <h5 class=\"cons-title\"><i class=\"fa fa-minus-circle text-danger\"></i> 主要劣势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>公司人格否认风险高</strong>\n"
                             "                            <p>若自然人股东与公司存在资金混同（如个人账户代收公司款项）、业务混同（如个人名义签署公司合同），法院可能认定“法人人格否认”，要求股东以个人资产承担公司债务。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>税务负担相对较重</strong>\n"
                             "                            <p>分红需缴纳20%个人所得税，股权转让收益同样适用20%税率；相比之下，通过有限公司持股可享受<span style=\"color:#a61037;font-weight:bold;\">分红免税</span>政策。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>个人信用与公司风险绑定</strong>\n"
                             "                            <p>若公司出现债务违约、行政处罚等问题，自然人股东可能被列入失信名单（尤其担任法定代表人时），影响个人贷款、出行等，风险隔离能力弱。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>财富隔离难度大</strong>\n"
                             "                            <p>股权作为个人资产，可能因婚姻分割、个人债务纠纷等被查封或分割，难以实现家族财富的稳定传承；而通过信托、持股平台持股可有效隔离此类风险。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>难以实现股权杠杆效应</strong>\n"
                             "                            <p>股权杠杆是一种利用股权来放大投资收益或控制更多资产的一种策略。例如个人先持股 A 公司51%的股权，再通过 A 公司去持股 B 公司51%的股权，"
                             "该个人在A公司中已达到相对控制线，基本能在A公司中说了算，然后A公司又占有B公司51%的股份，A公司作为B公司的股东，也能说话算数，所以最终相当于该个人也实现了对B公司的控制；"
                             "但是该个人真正持有B公司的股份是51%×51%=26.01%，相当于用较小的股权，实现了对B公司的控制。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "        </div>");
    }

    if (nYXGSGDCount >= 1)
    {
        strTemp.sprintf("%d", nYXGSGDCount);
        vecAllLine.push_back("        <div class=\"section mt-4\">\n"
                             "            <h2 class=\"section-title\">有限公司（" + strTemp + "方）作为持股股东的优劣势分析</h2>\n"
                             "\n"
                             "            <div class=\"shareholder-analysis\">\n"
                             "                <div class=\"shareholder-analysis-header\">\n"
                             "                    有限公司作为持股股东（法人持股）的核心特征评价\n"
                             "                </div>\n"
                             "                <div class=\"shareholder-pros-cons\">\n"
                             "                    <div class=\"shareholder-pros\">\n"
                             "                        <h5 class=\"pros-title\"><i class=\"fa fa-plus-circle text-success\"></i> 主要优势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>分红免税优惠，降低税负成本</strong>\n"
                             "                            <p>根据《企业所得税法》，居民企业之间的股息、红利等权益性投资收益为免税收入。有限公司作为股东从被投资企业取得分红时，无需缴纳企业所得税，相比自然人股东20%的个人所得税税负显著降低，尤其适合长期持有并持续获得分红的场景。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>便于实现股权杠杆，放大控制权</strong>\n"
                             "                            <p>有限公司可通过注册资本杠杆（如以少量实缴资本控制公司）持有标的公司股权，同时以自身资产进行融资再投资，形成“以小控大”的杠杆效应。例如：A公司以1000万注册资本控股B公司51%股权，再以B公司股权质押融资5000万投资C公司，实现资本放大。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权稳定性强，便于长期规划</strong>\n"
                             "                            <p>有限公司股权变动需通过股东会决议，避免自然人股东因个人原因（如婚姻变动、意外事件）导致股权分割或继承纠纷，保障标的公司股权结构的稳定性，适合需要长期战略布局的企业。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                    <div class=\"shareholder-cons\">\n"
                             "                        <h5 class=\"cons-title\"><i class=\"fa fa-minus-circle text-danger\"></i> 主要劣势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>法人人格否认风险，双层责任牵连</strong>\n"
                             "                            <p>若持股公司与标的公司存在人格混同（如共用财务人员、经营场所，资金无合理区分），或持股公司滥用控制权损害标的公司利益，法院可能刺破两层法人面纱，要求持股公司股东（自然人或其他主体）承担连带责任，风险传导链条更长。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权转让所得的税务风险复杂</strong>\n"
                             "                            <p>有限公司转让标的公司股权时，所得收益需缴纳25%企业所得税；若再向其股东分配，还需缴纳20%个人所得税，存在“双重征税”问题。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>公司治理层级增加，决策效率降低</strong>\n"
                             "                            <p>通过有限公司持股会形成“标的公司→持股公司→最终股东”的多层治理结构，股东会决议需逐级传递，可能因持股公司内部决策分歧导致标的公司重要事项延误。例如：标的公司增资需持股公司股东会先通过，再由持股公司在标的公司行使表决权。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>初始设立与维护成本较高</strong>\n"
                             "                            <p>需完成有限公司的注册登记、银行开户、税务报到等流程，每年还需进行工商年报、税务申报、账务处理等维护工作，相比自然人直接持股增加了代理记账、审计等额外成本，适合规模较大或有专业团队的股东。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "\n"
                             "            <div class=\"tip-card mt-4\">\n"
                             "                <h5 class=\"text-warning\">适用建议</h5>\n"
                             "                <p class=\"mb-0\">有限公司持股适合持股比例较高（如30%以上）、长期持有且注重税负优化的股东，尤其适合企业作为投资主体进行产业布局；若为短期投资或股东数量少（2-3人），自然人直接持股的灵活性优势更明显。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }

    if (nGRDZGDCount>=1 && nHHQYGDCount>=1)
    {
        strTemp.sprintf("%d", nGRDZGDCount);
        strValue.sprintf("%d", nHHQYGDCount);
        vecAllLine.push_back("        <div class=\"section mt-4\">\n"
                             "            <h2 class=\"section-title\">个人独资企业（" + strTemp + "方）与合伙企业（" + strValue + "方）股东的优劣势分析</h2>\n"
                             "\n"
                             "            <div class=\"shareholder-analysis\">\n"
                             "                <div class=\"shareholder-analysis-header\">\n"
                             "                    个人独资企业与合伙企业作为股东的核心特征评价\n"
                             "                </div>\n"
                             "                <div class=\"shareholder-pros-cons\">\n"
                             "                    <div class=\"shareholder-pros\">\n"
                             "                        <h5 class=\"pros-title\"><i class=\"fa fa-plus-circle text-success\"></i> 主要优势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>合伙企业可实现控制权与收益权分离</strong>\n"
                             "                            <p>通过普通合伙人（GP）与有限合伙人（LP）的架构设计，GP可凭借1%甚至0.1%的持股比例掌握合伙企业的全部管理权（包括代表合伙企业行使标的公司表决权），而LP仅享受收益分配权不参与决策。这种机制适合核心创始人以少量资本控制大额股权，同时满足财务投资者的收益诉求。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>税务处理灵活性较高</strong>\n"
                             "                            <p>个人独资企业和合伙企业均适用“先分后税”原则，无需像有限公司那样缴纳企业所得税，而是直接由投资人缴纳个人所得税（经营所得项目）。对于长期不分红、专注资本增值的投资场景，可延迟纳税时点，提升资金使用效率。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权管理集中化</strong>\n"
                             "                            <p>多个自然人可通过1家合伙企业或个人独资企业间接持股，减少标的公司直接股东数量，便于股权代持和统一决策。例如：5名核心员工通过1家合伙企业持股，只需1名GP代表行使表决权，避免分散投票导致的决策低效。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                    <div class=\"shareholder-cons\">\n"
                             "                        <h5 class=\"cons-title\"><i class=\"fa fa-minus-circle text-danger\"></i> 主要劣势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权转让税负较高</strong>\n"
                             "                            <p>个人独资企业及合伙企业转让标的公司股权时，所得收益需并入“经营所得”，适用5%-35%的超额累进税率（年应纳税所得额超过50万元部分即按35%计税），显著高于自然人股东20%的财产转让所得税率，尤其大额股权转让时税负差异明显。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>个人独资企业风险传导性强</strong>\n"
                             "                            <p>个人独资企业的投资人以个人财产对企业债务承担无限责任，若标的公司出现债务违约、违法经营等问题导致股东被追责，个人独资企业的信用污点会直接关联至投资人个人，影响其银行信贷审批、商业合作资质甚至社会征信记录。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>个人独资企业难以实现股权杠杆</strong>\n"
                             "                            <p>由于个人独资企业承担无限责任，金融机构对其股权质押融资的认可度低，难以通过资产抵押、股权质押等方式放大投资能力。相比之下，有限公司可通过有限责任隔离特性获得更多融资支持，形成“以小控大”的杠杆效应。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>合伙企业治理存在隐性风险</strong>\n"
                             "                            <p>若GP与LP权责划分不清，可能引发控制权纠纷：GP可能滥用管理权损害LP利益（如擅自转让股权），而LP虽不参与决策却需承担收益波动风险。此外，合伙企业的股权转让需全体合伙人同意（除非协议另有约定），灵活性低于直接持股。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "\n"
                             "            <div class=\"tip-card mt-4\">\n"
                             "                <h5 class=\"text-warning mb-2\">适用建议</h5>\n"
                             "                <p class=\"mb-0\">合伙企业适合需要集中控制权的场景（如核心团队持股平台），但需明确GP/LP权责；个人独资企业仅建议在小规模、低风险的投资中使用。若涉及大额股权转让或需融资杠杆，优先选择有限公司作为持股主体以平衡税负与风险。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }
    else if (nGRDZGDCount >= 1)
    {
        strTemp.sprintf("%d", nGRDZGDCount);
        vecAllLine.push_back("        <div class=\"section mt-4\">\n"
                             "            <h2 class=\"section-title\">个人独资企业（" + strTemp + "方）作为股东的优劣势分析</h2>\n"
                             "\n"
                             "            <div class=\"shareholder-analysis\">\n"
                             "                <div class=\"shareholder-analysis-header\">\n"
                             "                    个人独资企业作为股东的核心特征评价\n"
                             "                </div>\n"
                             "                <div class=\"shareholder-pros-cons\">\n"
                             "                    <div class=\"shareholder-pros\">\n"
                             "                        <h5 class=\"pros-title\"><i class=\"fa fa-plus-circle text-success\"></i> 主要优势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权架构简单，决策链条短</strong>\n"
                             "                            <p>个人独资企业作为股东时，无需通过股东会、董事会等多层决策机制，由投资人直接掌控对标的公司的表决权，股权管理和决策流程简化，适合中小规模投资场景。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>税务处理环节少，便于收益归集</strong>\n"
                             "                            <p>无需像有限公司那样先缴纳企业所得税再进行利润分配，而是直接将标的公司分红并入经营所得计税，资金流转环节少，便于投资人统一归集投资收益。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>设立与维护成本较低</strong>\n"
                             "                            <p>相比有限公司，个人独资企业注册流程更简单，无需注册资本实缴，年度维护仅需完成简易账务处理和纳税申报，适合资金规模有限的个人投资者。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                    <div class=\"shareholder-cons\">\n"
                             "                        <h5 class=\"cons-title\"><i class=\"fa fa-minus-circle text-danger\"></i> 主要劣势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权转让税负较高</strong>\n"
                             "                            <p>个人独资企业转让标的公司股权时，所得收益需并入企业“经营所得”，适用5%-35%的超额累进税率。当转让收益较高（年应纳税所得额超过50万元）时，需按35%的最高税率计税，显著高于自然人股东20%的财产转让所得税率，税负成本较重。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>信用风险与投资人深度绑定</strong>\n"
                             "                            <p>若标的公司出现债务违约、违法经营等不良情况，作为股东的个人独资企业可能被列入失信关联名单。由于个人独资企业的投资人需以个人财产对企业债务承担无限责任，信用污点会直接传导至投资人个人，导致其在银行信贷审批、商业合作资质审核、招投标等场景中受到限制。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>难以实现股权杠杆效应</strong>\n"
                             "                            <p>金融机构对个人独资企业的股权质押融资支持力度较低（因无限责任导致风险评估复杂），且无法通过发行债券、结构化融资等方式放大投资能力。相比之下，有限公司可凭借有限责任特性获得更多融资工具支持，实现“以小控大”的股权杠杆。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>风险隔离能力弱</strong>\n"
                             "                            <p>个人独资企业的资产与投资人个人资产缺乏清晰法律边界，若标的公司发生诉讼纠纷导致股东被追责，投资人的个人财产（如房产、存款）可能被用于偿还企业债务，无法像有限公司那样通过注册资本实现风险隔离。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "\n"
                             "            <div class=\"tip-card mt-4\">\n"
                             "                <h5 class=\"text-warning mb-2\">适用建议</h5>\n"
                             "                <p class=\"mb-0\">个人独资企业适合短期、小规模、低风险的投资场景，或作为过渡性持股主体；若涉及大额股权转让、长期投资或需要融资杠杆，建议优先选择有限公司或合伙企业持股，以平衡税负与风险。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }
    else if (nHHQYGDCount >= 1)
    {
        strTemp.sprintf("%d", nHHQYGDCount);
        vecAllLine.push_back("        <div class=\"section mt-4\">\n"
                             "            <h2 class=\"section-title\">合伙企业作为股东的优劣势分析</h2>\n"
                             "\n"
                             "            <div class=\"shareholder-analysis\">\n"
                             "                <div class=\"shareholder-analysis-header\">\n"
                             "                    合伙企业作为股东的核心特征评价\n"
                             "                </div>\n"
                             "                <div class=\"shareholder-pros-cons\">\n"
                             "                    <div class=\"shareholder-pros\">\n"
                             "                        <h5 class=\"pros-title\"><i class=\"fa fa-plus-circle text-success\"></i> 主要优势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>控制权与收益权灵活分离</strong>\n"
                             "                            <p>通过普通合伙人（GP）与有限合伙人（LP）的架构设计，GP可凭借1%甚至更低持股比例掌握合伙企业的全部管理权（包括代表合伙企业行使标的公司表决权），而LP仅按出资比例享受收益分配权不参与决策。这种机制能让核心创始人以少量资本实现对标的公司的控制权，同时满足财务投资者的收益诉求。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>税务穿透性，避免双重征税</strong>\n"
                             "                            <p>合伙企业适用“先分后税”原则，自身不缴纳企业所得税，转让股权或取得分红后，直接由合伙人分别缴纳个税（自然人合伙人按“经营所得”5%-35%计税，法人合伙人并入企业所得税），相比有限公司持股可避免“企业所得税+分红个税”的双重征税。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权集中管理，简化股东结构</strong>\n"
                             "                            <p>可将多个分散的投资者（如员工、外部投资人）通过1家合伙企业间接持股，减少标的公司直接股东数量，便于统一行使表决权和股权管理。例如：10名员工通过1家合伙企业持股5%，只需GP代表参与标的公司股东会，避免分散投票导致的决策低效。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>收益分配机制灵活</strong>\n"
                             "                            <p>可通过合伙协议约定与出资比例不一致的收益分配方案（如GP虽持股1%却可分得20%收益），满足不同合伙人的风险偏好和利益诉求，尤其适合引入天使投资人、战略投资者的场景。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                    <div class=\"shareholder-cons\">\n"
                             "                        <h5 class=\"cons-title\"><i class=\"fa fa-minus-circle text-danger\"></i> 主要劣势</h5>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权转让税负较高且复杂</strong>\n"
                             "                            <p>自然人合伙人转让合伙企业份额或合伙企业转让标的公司股权时，所得收益需按“经营所得”适用5%-35%超额累进税率（大额交易易触达35%上限），高于自然人直接持股20%的财产转让税率；同时需按合伙人类型分别申报纳税，税务处理流程较复杂。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>GP承担无限连带责任风险</strong>\n"
                             "                            <p>普通合伙人（GP）需对合伙企业债务承担无限连带责任，若标的公司出现重大违法违规导致股东追责，或合伙企业自身存在债务纠纷，GP的个人资产可能被用于清偿，风险隔离能力弱于有限公司股东。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>股权流动性受限，退出成本高</strong>\n"
                             "                            <p>合伙企业份额转让需经其他合伙人一致同意（除非协议另有约定），且外部受让方通常对合伙份额的认可度较低，导致退出渠道狭窄；若涉及标的公司IPO，合伙企业作为股东可能面临锁定期延长、减持限制更严格等问题。</p>\n"
                             "                        </div>\n"
                             "                        <div class=\"analysis-item\">\n"
                             "                            <strong>治理结构依赖协议约定，易生纠纷</strong>\n"
                             "                            <p>若合伙协议未明确GP与LP的权责划分（如投资决策权限、收益分配时点、退伙条件），易引发控制权争夺或利益冲突。例如：LP可能因收益未达预期质疑GP的管理能力，或GP擅自决策导致LP利益受损。</p>\n"
                             "                        </div>\n"
                             "                    </div>\n"
                             "                </div>\n"
                             "            </div>\n"
                             "\n"
                             "            <div class=\"tip-card mt-4\">\n"
                             "                <h5 class=\"text-warning mb-2\">适用建议</h5>\n"
                             "                <p class=\"mb-0\">合伙企业适合作为核心团队持股平台（通过GP控制表决权）或引入多轮外部投资的持股主体；若以财务投资为主、追求退出灵活性，或股东以法人主体为主，有限公司持股可能更优。关键需通过严密的合伙协议明确权责，降低治理风险。</p>\n"
                             "            </div>\n"
                             "        </div>");
    }


    return true;
}

bool HistoricalEquitySource::GPLPFX(vector<COLLIDES_IMAGE_INFO> vecGDInfo, vector<int> vecGDIndex, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section mt-6\">\n"
                         "            <h2 class=\"section-title\">合伙企业中GP与LP的角色定位及核心特征</h2>\n"
                         "\n"
                         "            <div class=\"gp-lp-container\">\n"
                         "                <div class=\"gp-lp-header\">\n"
                         "                    普通合伙人（GP）与有限合伙人（LP）的权责划分与风险特征\n"
                         "                </div>\n"
                         "                <div class=\"gp-lp-content\">\n"
                         "                    <div class=\"gp-card\">\n"
                         "                        <span class=\"role-badge gp-badge\">普通合伙人（General Partner, GP）</span>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">法律定位与责任边界</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                作为合伙企业的核心管理者，既可以是自然人也可以是法人实体。在法律层面需承担<span class=\"risk-highlight\">无限连带责任</span>，即当合伙企业资产不足以清偿债务时，GP需以个人或法人全部资产承担剩余债务。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">核心权力与管理职能</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                拥有完全的经营决策权：包括制定投资策略、主导项目筛选、签署交易协议、管理日常运营等；同时负责召集和主持合伙人会议，对重大事项拥有实质控制权（除非协议另有特殊限制）。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">典型优势</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                可通过少量出资（通常1%-5%）实现对合伙企业的绝对控制，形成“以小控大”的杠杆效应；收益分配中除基础份额外，通常可获得20%左右的超额收益分成，激励机制显著。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">潜在风险与挑战</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                无限连带责任导致风险敞口大，若投资失败或企业出现违法违规，可能面临个人资产清算；决策责任高度集中，易因经营失误引发LP的诉讼纠纷；需持续投入时间精力，退出机制复杂。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "\n"
                         "                    <div class=\"lp-card\">\n"
                         "                        <span class=\"role-badge lp-badge\">有限合伙人（Limited Partner, LP）</span>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">法律定位与责任边界</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                主要以资金投入为主的投资者，包括自然人、企业或机构。仅以其认缴的出资额为限承担有限责任，不参与企业日常管理，资产风险隔离性较强。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">核心权利与参与边界</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                享有收益分配权、财务知情权（查阅账簿、审计报告）和重大事项建议权，但无权干预具体经营决策。若越权参与管理（如签署合同、主导投资），可能被认定为“事实GP”，丧失有限责任保护。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">典型优势</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                风险可控（以出资额为限），适合财务投资者分散配置资产；无需深度参与管理，仅通过出资分享收益；退出方式相对灵活（通常可在约定锁定期后转让份额）。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "\n"
                         "                        <div class=\"feature-item\">\n"
                         "                            <div class=\"feature-title\">潜在风险与挑战</div>\n"
                         "                            <div class=\"feature-desc\">\n"
                         "                                对GP依赖度高，存在信息不对称风险（如GP隐瞒项目风险）；收益分配受制于GP的经营能力，可能因决策失误导致投资亏损；份额转让需经GP同意，流动性弱于公开市场股权。\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>\n"
                         "\n"
                         "            <div class=\"synergy-box\">\n"
                         "                <div class=\"synergy-title\">\n"
                         "                    <i class=\"fa fa-handshake-o\"></i> GP与LP的协同关键\n"
                         "                </div>\n"
                         "                <div class=\"feature-desc\">\n"
                         "                    双方需通过<span class=\"risk-highlight\">合伙协议</span>明确三大核心条款：① 权责划分（如GP的投资权限、LP的否决事项清单）；② 收益分配规则（基础回报比例、超额分成触发条件）；③ 退出与制衡机制（GP更换条件、LP份额转让限制）。清晰的规则设计可降低治理冲突，实现“管理效率”与“风险控制”的平衡。\n"
                         "                </div>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}
