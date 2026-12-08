// Generated from complete active original methods by tests/smart-tax-restoration/generate-dialogs.py.
#include "taxsearchgrid.h"
#include "historicalsmarttaxdialogs.h"
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
#include <QtGlobal>
#include <cmath>
#include <QDateTime>
#include <map>
#include <vector>
#if defined(__GNUC__)
#pragma GCC optimize ("float-store")
#endif
namespace HistoricalSmartTaxDialogs {
using namespace HistoricalTaxCalculations;
using namespace HistoricalSmartTaxSupport;
using namespace std;
static const double g_dFJS_YHBL=0.5,g_dGTH_YHBL=0.5;
static QDate DateValue(double value){int n=int(value);return QDate(n/10000,n/100%100,n%100);}

static int GetMonthBetween(QString& strStart, QString& strEnd) // 输入和输出都是2024-12-03的格式
{
    int nStartYear   = strStart.left(4).toInt();
    int nStartMongth = strStart.mid(5, 2).toInt();
    int nEndYear     = strEnd.left(4).toInt();
    int nEndMonth    = strEnd.mid(5, 2).toInt();

    int nBetweenMonth = (nEndYear-nStartYear) * 12;
    if (nEndMonth > nStartMongth)
        nBetweenMonth += (nEndMonth-nStartMongth+1);
    else if (nEndMonth < nStartMongth)
        nBetweenMonth -= (nStartMongth-nEndMonth-1);
    else
        nBetweenMonth += 1;

    return nBetweenMonth;
}

static void GetNBetween(QString &strStart, QString &strEnd, int& nYear, int& nLeftStatus) // nLeftStatus：0本月整年，1半年以内，2半年到1年以内
{
    int nBetweenMonth = GetMonthBetween(strStart, strEnd);

    int nStartYear   = strStart.left(4).toInt();
    int nStartMongth = strStart.mid(5, 2).toInt();
    int nStartDay    = strStart.right(2).toInt();
    int nEndYear     = strEnd.left(4).toInt();
    int nEndMonth    = strEnd.mid(5, 2).toInt();
    int nEndDay      = strEnd.right(2).toInt();

    if (nBetweenMonth%12>=2 && nBetweenMonth%12<=6)
    {
        nYear = nBetweenMonth/12;
        nLeftStatus = 1;
    }
    else if (nBetweenMonth%12>=8 && nBetweenMonth%12<=11)
    {
        nYear = nBetweenMonth/12;
        nLeftStatus = 2;
    }
    else if (nBetweenMonth%12 == 1)
    {
        if (nEndDay >= nStartDay)
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 1;
        }
        else
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 0;
        }
    }
    else if (nBetweenMonth%12 == 7)
    {
        if (nEndDay >= nStartDay)
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 2;
        }
        else
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 1;
        }
    }
    else if (nBetweenMonth%12 == 0)
    {
        nYear = nBetweenMonth/12 - 1;
        nLeftStatus = 2;
    }
}

static QString GetXYearBefore(QString& strCurrentDate, int nYearBefore)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nBeforeYear  = nYear - nYearBefore;
    int nBeforeMonth = nMonth;
    int nBeforeDate  = nDate;
    if (nBeforeMonth==2 && nBeforeDate==29) // 闰年的29号
    {
        if (nBeforeYear%4==0 && (nBeforeYear%100!=0 || nBeforeYear%400==0)) // 是闰年
            nBeforeDate = 29;
        else
            nBeforeDate = 28;
    }

    QString strBefore;
    strBefore.sprintf("%04d%02d%02d", nBeforeYear, nBeforeMonth, nBeforeDate);
    return strBefore;
}

static void GetZZSAndFJS(double dzfje, double& dzzs, double& dfjs, int ndq)
{
    dzzs = 0.0f;
    dfjs = 0.0f;
    if (dzfje >= 1010.0f/*500.0f*/)
    {
        dzzs = dzfje / 1.01*0.01;
        switch (ndq)
        {
        case 0:
            if (dzfje-dzzs > 100000.0f)
                dfjs = dzzs * 0.12 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            if (dzfje-dzzs > 100000.0f)
                dfjs = dzzs * 0.1 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            if (dzfje-dzzs > 100000.0f)
                dfjs = dzzs * 0.06 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.01 * g_dFJS_YHBL;
            break;
        default:
            break;
        }
    }
}

static void CalcYJ(const QMap<QString,double>& v,double dValue,double& dLastBhsje,double& dLastGS,int& nlxCount,double& dzzs,double& dcswhjss,double& djyffj,double& ddfjyffj,double& dgs,double& dds,double& dYnssde){
    double dbhsje = dValue/1.01;
    if (dbhsje <= 100000.0f)
    {
        dzzs     = 0.0f;
        dcswhjss = 0.0f;
        djyffj   = 0.0f;
        ddfjyffj = 0.0f;
        dbhsje   = dValue;
    }
    else
    {
        dzzs = dValue/1.01 * 0.01;
        switch (int(v["region"]))
        {
        case 0:
            dcswhjss = dzzs*0.07*0.5;
            break;
        case 1:
            dcswhjss = dzzs*0.05*0.5;
            break;
        case 2:
            dcswhjss = dzzs*0.01*0.5;
            break;
        default:
            break;
        }
        djyffj   = dzzs*0.03*0.5;
        ddfjyffj = dzzs*0.02*0.5;
    }

    ++nlxCount;
    double dynssde = (dbhsje + dLastBhsje) * 0.8 - nlxCount*5000.0f;
    dYnssde = (dbhsje + dLastBhsje) * 0.8;
    dLastBhsje += dbhsje;
    double dgzgs = GetGZGS(dynssde);
    dgs = dgzgs - dLastGS;
    if (dgs < 0.0f) // 只有大于0，缴了税才加进来，负数的都没缴过税，就不用放进来了
        dgs = 0.0f;
    dLastGS += dgs;

    dds = dValue - dzzs - dcswhjss - djyffj - ddfjyffj - dgs;}

// qgqdlg.cpp::on_pushButton_calc_clicked
void Equity(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dsr = v["gross"];
    if (dsr == 0.0)
    {
        if ((v["mode"]==0))
        {
            error = QString::fromUtf8("请输入股份分红收入");
            return;
        }
        else if ((v["mode"]==1))
        {
            error = QString::fromUtf8("请输入股权转让溢价所得");
            return;
        }
    }

    QString strTemp, strValue;

    m_strList.clear();

    if ((v["mode"]==0)) // 分红
    {
        if ((v["investor"]==0)) // 股东是个人
        {
            if ((v["target"]==1))
            {
                strTemp.sprintf("<p>注意，当前模式下，该“"
                                "<strong style=\"color:#e3dfdc;\">个人</strong>"
                                "”不能称为合伙企业的“"
                                "<strong style=\"color:#e8e810;\">股东</strong>"
                                "”，而其实是合伙企业的“"
                                "<strong style=\"color:#e8e810;\">合伙人</strong>"
                                "”</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p>合伙企业的分红来源有"
                                "<strong style=\"color:#e8e810;\">2</strong>"
                                "种：</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）分红来自合伙企业的生产经营所得"
                                " (即合伙企业将自己赚取的税前利润对合伙人进行分红)</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时“个人”<strong style=\"color:#e3dfdc;\">合伙人</strong>获得的分红，应按照经营所得适用"
                                "<strong style=\"color:#e3dfdc;\">5%~35%</strong>的税率缴纳个税</p>");
                m_strList.append(strTemp);

                strTemp.sprintf("<p>假设合伙企业<strong style=\"color:#f4550c;\">不存在</strong>其他经营所得，那么此次需缴税：");
                int nsl  = 0;
                int nkcs = 0;
                GetGTHSL_KCS(dsr, nsl, nkcs);
                strValue.sprintf("%.2f", dsr);
                CutDoubleStringTailZero(strValue);
                strTemp += "<strong style=\"color:#01c5e0;\">";
                strTemp += strValue;
                strTemp += " × ";
                strValue.sprintf("%d\%", nsl);
                strTemp += strValue;
                if (nkcs > 0)
                {
                    strValue.sprintf(" - %d", nkcs);
                    strTemp += strValue;
                }
                strTemp += "</strong> = <strong style=\"color:#e8e810;\">";
                strValue.sprintf("%.2f", dsr*nsl/100.0-nkcs);
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);

                strTemp = "<p>税后到手：<strong style=\"color:#e3dfdc;\">";
                strValue.sprintf("%.2f", dsr-(dsr*nsl/100.0-nkcs));
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += " </strong>元 "
                           "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(无需缴纳印花税)</span></p>";
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）分红来自合伙企业对外投资分回的股息、红利"
                                " (即合伙企业将对外投资获得的收益向合伙人进行分红)</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时的分红，应该按照“"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>"
                                "”计算缴纳个人所得税，税率是 "
                                "<strong style=\"color:#f4550c;\">20%</strong>"
                                "，需缴税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.2);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr*0.8);
                strTemp += "</strong> 元 "
                           "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(无需缴纳印花税)</span></p>";
                m_strList.append(strTemp);
            }
            else if ((v["target"]==2))
            {
                strTemp.sprintf("<p>注意，当前模式下，该“"
                                "<strong style=\"color:#e3dfdc;\">个人</strong>"
                                "”不能称为个人独资企业的“"
                                "<strong style=\"color:#e8e810;\">股东</strong>"
                                "”，而其实是个人独资企业的“"
                                "<strong style=\"color:#e8e810;\">投资人</strong>"
                                "”</p>");
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p>个人独资企业的分红来源有"
                                "<strong style=\"color:#e8e810;\">2</strong>"
                                "种：</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）分红来自个人独资企业的生产经营所得"
                                " (即个人独资企业将自己赚取的税前利润对投资人进行分红)</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时“<strong style=\"color:#e3dfdc;\">投资人</strong>”获得的分红，应按照经营所得适用"
                                "<strong style=\"color:#e3dfdc;\">5%~35%</strong>的税率缴纳个税</p>");
                m_strList.append(strTemp);

                strTemp.sprintf("<p>假设个人独资企业<strong style=\"color:#f4550c;\">不存在</strong>其他经营所得，那么此次需缴税：");
                int nsl  = 0;
                int nkcs = 0;
                GetGTHSL_KCS(dsr, nsl, nkcs);
                strValue.sprintf("%.2f", dsr);
                CutDoubleStringTailZero(strValue);
                strTemp += "<strong style=\"color:#01c5e0;\">";
                strTemp += strValue;
                strTemp += " × ";
                strValue.sprintf("%d\%", nsl);
                strTemp += strValue;
                if (nkcs > 0)
                {
                    strValue.sprintf(" - %d", nkcs);
                    strTemp += strValue;
                }
                strTemp += "</strong> = <strong style=\"color:#e8e810;\">";
                strValue.sprintf("%.2f", dsr*nsl/100.0-nkcs);
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);

                strTemp = "<p>税后到手：<strong style=\"color:#e3dfdc;\">";
                strValue.sprintf("%.2f", dsr-(dsr*nsl/100.0-nkcs));
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += " </strong>元 "
                           "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(无需缴纳印花税)</span></p>";
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）分红来自个人独资企业对外投资分回的股息、红利"
                                " (即个人独资企业将对外投资获得的收益向投资人进行分红)</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时的分红，应该按照“"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>"
                                "”计算缴纳个人所得税，税率是 "
                                "<strong style=\"color:#f4550c;\">20%</strong>"
                                "，需缴税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.2);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr*0.8);
                strTemp += "</strong> 元 "
                           "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(无需缴纳印花税)</span></p>";
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>个人股东从有限公司获得的分红，应该按照“"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>"
                                "”计算缴纳个人所得税，税率是 "
                                "<strong style=\"color:#f4550c;\">20%</strong>"
                                "</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴个税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.2);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>个人从有限公司获得分红，<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr*0.8);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
        }
    }
    else // 股权转让
    {
        if ((v["investor"]==0)) // 股东是个人
        {
            if ((v["target"]==1))
            {
                strTemp.sprintf("<p>注意，当前模式下，该“"
                                "<strong style=\"color:#e3dfdc;\">个人</strong>"
                                "”不能称为合伙企业的“"
                                "<strong style=\"color:#e8e810;\">股东</strong>"
                                "”，而其实是合伙企业的“"
                                "<strong style=\"color:#e8e810;\">合伙人</strong>"
                                "”</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时“个人”<strong style=\"color:#e3dfdc;\">合伙人</strong>获得的股权转让所得，应按照经营所得适用"
                                "<strong style=\"color:#e3dfdc;\">5%~35%</strong>的税率缴纳个税</p>");
                m_strList.append(strTemp);

                strTemp.sprintf("<p>需缴经营所得个税：");
                int nsl  = 0;
                int nkcs = 0;
                GetGTHSL_KCS(dsr, nsl, nkcs);
                strValue.sprintf("%.2f", dsr);
                CutDoubleStringTailZero(strValue);
                strTemp += "<strong style=\"color:#01c5e0;\">";
                strTemp += strValue;
                strTemp += " × ";
                strValue.sprintf("%d\%", nsl);
                strTemp += strValue;
                if (nkcs > 0)
                {
                    strValue.sprintf(" - %d", nkcs);
                    strTemp += strValue;
                }
                strTemp += "</strong> = <strong style=\"color:#e8e810;\">";
                strValue.sprintf("%.2f", dsr*nsl/100.0-nkcs);
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);

                strTemp = "<p>税后到手：<strong style=\"color:#e3dfdc;\">";
                strValue.sprintf("%.2f", dsr-(dsr*nsl/100.0-nkcs));
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += " </strong>元</p>";
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p>合伙企业的合伙人，转让本合伙企业的合伙份额，不属于印花税应税项目，"
                                "<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "政策依据为《国家税务局关于印花税若干具体问题的解释和规定的通知》（国税发〔1991〕155 号）明确 “‘财产所有权’转移书据的征税范围是："
                                "经政府管理机关登记注册的动产、不动产的所有权转移所立的书据，以及企业股权转让所立的书据”，而合伙人份额</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不属于</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">企业股权，所以不需要缴纳印花税。"
                                "</span></p>");
                m_strList.append(strTemp);
            }
            else if ((v["target"]==2))
            {
                strTemp.sprintf("<p>注意，当前模式下，该“"
                                "<strong style=\"color:#e3dfdc;\">个人</strong>"
                                "”不能称为个人独资企业的“"
                                "<strong style=\"color:#e8e810;\">股东</strong>"
                                "”，而其实是个人独资企业的“"
                                "<strong style=\"color:#e8e810;\">投资人</strong>"
                                "”</p>");
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p>个人独资企业的投资人"
                                "<strong style=\"color:#f4550c;\">不可以</strong>转让股权，因为个人独资企业没有股权的概念</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "根据《中华人民共和国个人独资企业法》，个人独资企业是指由一个自然人投资，财产为投资人个人所有，投资人以其个人财产对企业债务承担无限责任的经营实体。"
                                "它不具有法人资格，企业本身和投资人的财产没有严格区分，</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不存在</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">独立的股权结构。"
                                "</span></p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "相关法律法规未明确提及个人独资企业的 “股权转让” 事宜，而是侧重于对投资人变更等相关规定。"
                                "如果投资人想要转让个人独资企业，实际上是将企业</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">整体转让</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，包括企业的资产、负债、业务等全部内容，受让人需要接受企业的现有状况，并承担相应的责任和义务。"
                                "</span></p>");
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>个人股东股权转让，溢价部分的收益，应该按照“"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>"
                                "”计算缴纳个人所得税，税率是 "
                                "<strong style=\"color:#f4550c;\">20%</strong>"
                                "</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴个税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.2);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>个人转让股权还涉及到印花税，按所载金额的<strong style=\"color:#f4550c;\">0.5‰</strong>缴纳印花税，个人可以减半征收</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴印花税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.0005/2.0);
                strTemp += "</strong> 元 "
                           "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(这里是按溢价×0.5‰再减半来计算，而其实应按全部收益进行计算)</span></p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr*0.8-dsr*0.0005/2.0);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
        }
    }

    if ((v["mode"]==0)) // 是分红
    {
        if ((v["investor"]==1))
        {
            if ((v["target"]==0))
            {
                strTemp.sprintf("<p>有限公司股东，从其投资的有限公司获取分红收益，"
                                "<strong style=\"color:#f4550c;\">不需要</strong>缴纳任何税费</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "《中华人民共和国企业所得税法》：第二十六条规定，企业的下列收入为</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免税收入</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，其中包括符合条件的</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">居民企业之间的股息、红利等权益性投资收益</span>。</p>");
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>有限公司股东，从其投资的合伙企业获取的分红收益，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>当前该有限公司为“<strong style=\"color:#e3dfdc;\">");
                if ((v["incomeRate"]==25))
                    strTemp += "一般企业";
                else if ((v["incomeRate"]==15))
                    strTemp += "高新技术企业";
                else
                    strTemp += "小微企业";
                strTemp += "</strong>”，企业所得税按照<strong style=\"color:#f4550c;\">";
                int nsl = 0;
                if ((v["incomeRate"]==25))
                {
                    strTemp += "25%";
                    nsl = 25;
                }
                else if ((v["incomeRate"]==15))
                {
                    strTemp += "15%";
                    nsl = 15;
                }
                else
                {
                    strTemp += "5%";
                    nsl = 5;
                }
                strTemp += "</strong>进行缴纳</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴企业所得税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*nsl/100.0);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>有限公司从合伙企业取得分红，<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr-dsr*nsl/100.0);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "依据《财政部 国家税务总局关于合伙企业合伙人所得税问题的通知》（财税〔2008〕159 号），"
                                "合伙企业以每一个合伙人为纳税义务人，合伙企业生产经营所得和其他所得，采取 “</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">先分后税</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">” 的原则。"
                                "所以，当有限公司作为合伙企业的合伙人时，从合伙企业获得的分红</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">应并入</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">该有限公司的应纳税所得额，计算缴纳企业所得税。"
                                "因为这种情况</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不属于</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">《企业所得税法》中规定的居民企业之间直接投资取得的股息、红利等权益性投资收益免税的范畴。</span></p>");
                m_strList.append(strTemp);
            }
        }
    }
    else // 是股权转让
    {
        if ((v["investor"]==1))
        {
            if ((v["target"]==0))
            {
                strTemp.sprintf("<p>有限公司股东，将其投资在下属有限公司的股份进行转让，溢价部分的收益，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>当前该有限公司股东为“<strong style=\"color:#e3dfdc;\">");
                if ((v["incomeRate"]==25))
                    strTemp += "一般企业";
                else if ((v["incomeRate"]==15))
                    strTemp += "高新技术企业";
                else
                    strTemp += "小微企业";
                strTemp += "</strong>”，企业所得税按照<strong style=\"color:#f4550c;\">";
                int nsl = 0;
                if ((v["incomeRate"]==25))
                {
                    strTemp += "25%";
                    nsl = 25;
                }
                else if ((v["incomeRate"]==15))
                {
                    strTemp += "15%";
                    nsl = 15;
                }
                else
                {
                    strTemp += "5%";
                    nsl = 5;
                }
                strTemp += "</strong>进行缴纳</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴企业所得税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*nsl/100.0);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴印花税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.0005);
                strTemp += "</strong> 元 "
                           "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(这里是按溢价×0.5‰计算，而其实应按全部收益进行计算)</span></p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr-dsr*nsl/100.0-dsr*0.0005);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>有限公司股东，将其投资在合伙企业的股份进行转让，溢价部分的收益，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>当前该有限公司为“<strong style=\"color:#e3dfdc;\">");
                if ((v["incomeRate"]==25))
                    strTemp += "一般企业";
                else if ((v["incomeRate"]==15))
                    strTemp += "高新技术企业";
                else
                    strTemp += "小微企业";
                strTemp += "</strong>”，企业所得税按照<strong style=\"color:#f4550c;\">";
                int nsl = 0;
                if ((v["incomeRate"]==25))
                {
                    strTemp += "25%";
                    nsl = 25;
                }
                else if ((v["incomeRate"]==15))
                {
                    strTemp += "15%";
                    nsl = 15;
                }
                else
                {
                    strTemp += "5%";
                    nsl = 5;
                }
                strTemp += "</strong>进行缴纳</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>需缴企业所得税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*nsl/100.0);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>有限公司转让其在合伙企业的份额，<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr-dsr*nsl/100.0);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
        }
    }

    if ((v["mode"]==0))
    {
        if ((v["investor"]==2))
        {
            if ((v["target"]==0))
            {
                strTemp.sprintf("<p>个人独资企业从有限公司取得的分红，应作为投资者个人取得的“"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>”，按"
                                "<strong style=\"color:#f4550c;\">20%</strong>计算缴纳个人所得税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.2);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>个人独资企业从有限公司取得的分红，<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr*0.8);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>个人独资企业从合伙企业取得的分红，应作为投资者个人取得的“"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>”，按"
                                "<strong style=\"color:#f4550c;\">20%</strong>计算缴纳个人所得税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.2);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>个人独资企业从合伙企业取得的分红，<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr*0.8);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
        }
    }
    else
    {
        if ((v["investor"]==2))
        {
            if ((v["target"]==0))
            {
                strTemp.sprintf("<p>个人独资企业转让其投资在有限公司的股权，获得溢价的部分，应作为个人独资企业投资者个人的生产经营所得，"
                                "按<strong style=\"color:#e3dfdc;\">5%-35%</strong>的五级超额累进税率，缴纳经营所得个税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>假设该个人独资企业<strong style=\"color:#f4550c;\">不存在</strong>其他经营所得，那么此次需缴个税：");
                int nsl  = 0;
                int nkcs = 0;
                GetGTHSL_KCS(dsr, nsl, nkcs);
                strValue.sprintf("%.2f", dsr);
                CutDoubleStringTailZero(strValue);
                strTemp += "<strong style=\"color:#01c5e0;\">";
                strTemp += strValue;
                strTemp += " × ";
                strValue.sprintf("%d\%", nsl);
                strTemp += strValue;
                if (nkcs > 0)
                {
                    strValue.sprintf(" - %d", nkcs);
                    strTemp += strValue;
                }
                strTemp += "</strong> = <strong style=\"color:#e8e810;\">";
                strValue.sprintf("%.2f", dsr*nsl/100.0-nkcs);
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>还需要按<strong style=\"color:#f4550c;\">0.5‰</strong>缴纳印花税，这里认为该个人独资企业属于小规模或小微企业，印花税可以减半征收</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.0005*0.5);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr-(dsr*nsl/100.0-nkcs)-dsr*0.0005*0.5);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>个人独资企业转让其投资在合伙企业的股权，获得溢价的部分，应作为个人独资企业投资者个人的生产经营所得，"
                                "按<strong style=\"color:#e3dfdc;\">5%-35%</strong>的五级超额累进税率，缴纳经营所得个税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>假设该个人独资企业<strong style=\"color:#f4550c;\">不存在</strong>其他经营所得，那么此次需缴个税：");
                int nsl  = 0;
                int nkcs = 0;
                GetGTHSL_KCS(dsr, nsl, nkcs);
                strValue.sprintf("%.2f", dsr);
                CutDoubleStringTailZero(strValue);
                strTemp += "<strong style=\"color:#01c5e0;\">";
                strTemp += strValue;
                strTemp += " × ";
                strValue.sprintf("%d\%", nsl);
                strTemp += strValue;
                if (nkcs > 0)
                {
                    strValue.sprintf(" - %d", nkcs);
                    strTemp += strValue;
                }
                strTemp += "</strong> = <strong style=\"color:#e8e810;\">";
                strValue.sprintf("%.2f", dsr*nsl/100.0-nkcs);
                CutDoubleStringTailZero(strValue);
                strTemp += strValue;
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>还需要按<strong style=\"color:#f4550c;\">0.5‰</strong>缴纳印花税，这里认为该个人独资企业属于小规模或小微企业，印花税可以减半征收</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">");
                strTemp += GetCutZeroDouble(dsr*0.0005*0.5);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
                strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">");
                strTemp += GetCutZeroDouble(dsr-(dsr*nsl/100.0-nkcs)-dsr*0.0005*0.5);
                strTemp += "</strong> 元</p>";
                m_strList.append(strTemp);
            }
        }
    }

    if ((v["mode"]==0))
    {
        if ((v["investor"]==3))
        {
            if ((v["target"]==0))
            {
                strTemp.sprintf("<p>合伙企业从有限公司获得的分红本身不需要交税，但需要按照 “"
                                "<strong style=\"color:#e8e810;\">先分后税</strong>” 的原则，由"
                                "<strong style=\"color:#e3dfdc;\">合伙人</strong>缴纳相应的税款</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）合伙人是个人的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时所获得的分红"
                                "<strong style=\"color:#f4550c;\">不并入</strong>"
                                "合伙企业的收入，而应单独作为合伙人取得的"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>，按"
                                "<strong style=\"color:#f4550c;\">20%</strong>缴纳个人所得税</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）合伙人是有限公司的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>对于有限公司的合伙人，其从合伙企业取得的分红，"
                                "<strong style=\"color:#f4550c;\">不属于</strong>居民企业之间的股息、红利所得，"
                                "<strong style=\"color:#f4550c;\">不能免征</strong>企业所得税，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p>以上两种情况，都<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>合伙企业从合伙企业获得的分红本身不需要交税，但需要按照 “"
                                "<strong style=\"color:#e8e810;\">先分后税</strong>” 的原则，由"
                                "<strong style=\"color:#e3dfdc;\">合伙人</strong>缴纳相应的税款</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）合伙人是个人的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时所获得的分红"
                                "<strong style=\"color:#f4550c;\">不并入</strong>"
                                "合伙企业的收入，而应单独作为合伙人个人取得的"
                                "<strong style=\"color:#e8e810;\">利息、股息、红利所得</strong>，按"
                                "<strong style=\"color:#f4550c;\">20%</strong>缴纳个人所得税</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）合伙人是有限公司的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>对于有限公司的合伙人，其从合伙企业取得的分红，"
                                "<strong style=\"color:#f4550c;\">不属于</strong>居民企业之间的股息、红利所得，"
                                "<strong style=\"color:#f4550c;\">不能免征</strong>企业所得税，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);

                m_strList.append("");
                strTemp.sprintf("<p>以上两种情况，都<strong style=\"color:#f4550c;\">不需要</strong>缴纳印花税</p>");
                m_strList.append(strTemp);
            }
        }
    }
    else
    {
        if ((v["investor"]==3))
        {
            if ((v["target"]==0))
            {
                strTemp.sprintf("<p>合伙企业将投资在有限公司的股权进行转让，缴税要视合伙人的具体"
                                "<strong style=\"color:#e8e810;\">身份</strong>而定</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）合伙人是个人的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时所获得的股权转让溢价部分的收益，应计入该个人的生产经营所得，按"
                                "<strong style=\"color:#e3dfdc;\">5%~35%</strong>的超额累进税率计算缴纳个人所得税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>还需按<strong style=\"color:#f4550c;\">0.5‰</strong>的税率缴纳印花税，合伙人是个人的，可以享受减半征收</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）合伙人是有限公司的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>对于有限公司的合伙人，此时所获得的股权转让溢价部分的收益，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>还需按<strong style=\"color:#f4550c;\">0.5‰</strong>的税率缴纳印花税</p>");
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>合伙企业将投资在另外一个合伙企业的股权进行转让，缴税要视合伙人的具体"
                                "<strong style=\"color:#e8e810;\">身份</strong>而定</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）合伙人是个人的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>此时所获得的股权转让溢价部分的收益，应计入该个人的生产经营所得，按"
                                "<strong style=\"color:#e3dfdc;\">5%~35%</strong>的超额累进税率计算缴纳个人所得税</p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>还需按<strong style=\"color:#f4550c;\">0.5‰</strong>的税率缴纳印花税，合伙人是个人的，可以享受减半征收</p>");
                m_strList.append(strTemp);
                m_strList.append("");
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）合伙人是有限公司的情况</span></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>对于有限公司的合伙人，此时所获得的股权转让溢价部分的收益，应并入该有限公司的应纳税所得额，计算缴纳"
                                "<strong style=\"color:#e8e810;\">企业所得税</strong></p>");
                m_strList.append(strTemp);
                strTemp.sprintf("<p>还需按<strong style=\"color:#f4550c;\">0.5‰</strong>的税率缴纳印花税</p>");
                m_strList.append(strTemp);
            }
        }
    }

























































































































































































































}

// qkpjddlg.cpp::Calc
void InvoiceUplift(const QMap<QString,double>& v, QStringList& m_strList, QString& error, double* contractRate)
{
QString m_strAddSD;

    double dkphsje = v["gross"];
    double dsfl    = v["burden"]/100.0;
    double dgyssd  = v["supplierUplift"]/100.0;
    if (dkphsje == 0.0)
    {
        error = QString::fromUtf8("请输入产品销售价格");
        return;
    }
    if (dsfl == 0.0)
    {
        if ((v["general"]==1)) // 是一般纳税人
        {
            error = QString::fromUtf8("请输入本企业或本行业的增值税税负率");
            return;
        }
        else
        {
            error = QString::fromUtf8("请输入本企业或本行业的毛利率");
            return;
        }
    }

    double dzzs      = 0.0; // 增值税
    int nzzssl       = 0;
    double dfjs      = 0.0; // 附加税
    bool bfjsjb      = true;
    double dyhs      = 0.0; // 印花税
    bool byhsjb      = true;
    double dsds      = 0.0; // 所得税
    int nsdssl       = 0;
    double dsehj     = 0.0; // 税额合计
    double dzhsf     = 0.0; // 总和税负
    double djcbzhsf  = 0.0; // 加成本后的综和税负
    double djxfphsje = 0.0; // 进项发票含税金额
    if ((v["general"]==0)) // 是小规模纳税人
    {
        bfjsjb = true;
        byhsjb = true;
        switch (int(v["invoiceType"]))
        {
        case 0: // 免征增值税
            if (dkphsje/1.01 >= 300000.0) // 开票价超过了30万，那还是要缴纳增值税，于2025-04-27改为不含税价的判断，于2026-02-19改为≥30万的判断
            {
                dzzs   = dkphsje/1.01 * 0.01;
                nzzssl = 1;
            }
            break;
        case 1: // 普票按1%缴纳增值税
            dzzs   = dkphsje/1.01 * 0.01;
            nzzssl = 1;
            break;
        case 2: // 3%专票
            dzzs   = dkphsje/1.03 * 0.03;
            nzzssl = 3;
            break;
        case 3: // 1%专票
            dzzs   = dkphsje/1.01 * 0.01;
            nzzssl = 1;
            break;
        default: // 免税发票
            break;
        }

        switch (int(v["region"]))
        {
        case 0:
            dfjs = dzzs * 0.12 * g_dFJS_YHBL;
            break;
        case 1:
            dfjs = dzzs * 0.1 * g_dFJS_YHBL;
            break;
        case 2:
            dfjs = dzzs * 0.06 * g_dFJS_YHBL;
            break;
        }

        djxfphsje = (dkphsje-dzzs) * (1-dsfl);
        dyhs      = (dkphsje+djxfphsje)*0.0003*0.5;
        double dsdsynssde = dkphsje - dzzs - dfjs - dyhs - djxfphsje;
        if (dsdsynssde < 0.0)
            dsdsynssde = 0.0;
        if ((v["incomeRate"]==25))
        {
            dsds   = dsdsynssde * 0.25;
            nsdssl = 25;
        }
        else if ((v["incomeRate"]==15))
        {
            dsds   = dsdsynssde * 0.15;
            nsdssl = 15;
        }
        else
        {
            dsds   = dsdsynssde * 0.05;
            nsdssl = 5;
        }

        dsehj = dzzs + dfjs + dyhs + dsds;
        dzhsf = dsehj / dkphsje;
        if (dgyssd > 0.0)
            djcbzhsf = (dsehj + djxfphsje*dgyssd)/dkphsje;
    }
    else // 是一般纳税人
    {
        double dxxse    = 0.0;     // 销项税额
        double dxxbhsje = dkphsje; // 销项不含税金额
        double dxxzzssl = 0.0;     // 销项增值税税率
        switch (int(v["invoiceType"]))
        {
        case 0: // 13%发票
            dxxzzssl = 0.13;
            nzzssl   = 13;
            break;
        case 1: // 9%发票
            dxxzzssl = 0.09;
            nzzssl   = 9;
            break;
        case 2: // 6%发票
            dxxzzssl = 0.06;
            nzzssl   = 6;
            break;
        default: // 免税发票
            break;
        }
        if (dxxzzssl > 0.0)
        {
            dzzs     = dkphsje/(1+dxxzzssl) * dsfl;
            dxxse    = dkphsje/(1+dxxzzssl) * dxxzzssl;
            dxxbhsje = dkphsje/(1+dxxzzssl);
        }

        if ((v["incomeRate"]==5))
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjs = dzzs * 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjs = dzzs * 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjs = dzzs * 0.06 * g_dFJS_YHBL;
                break;
            }
            bfjsjb = true;
        }
        else
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjs = dzzs * 0.12;
                break;
            case 1:
                dfjs = dzzs * 0.1;
                break;
            case 2:
                dfjs = dzzs * 0.06;
                break;
            }
            bfjsjb = false;
        }

        double djxse    = 0.0;
        double djxbhsje = 0.0;
        if (dxxzzssl > 0.0)
        {
            djxse     = dxxse - dsfl*dxxbhsje;
            djxbhsje  = djxse / dxxzzssl;
            djxfphsje = djxse + djxbhsje;
        }

        dyhs = (dkphsje + djxfphsje) * 0.0003;
        if ((v["incomeRate"]==5))
        {
            dyhs *= 0.5;
            byhsjb = true;
        }
        else
            byhsjb = false;

        double dsdsynssde = dxxbhsje - dfjs - dyhs - djxbhsje;
        if ((v["incomeRate"]==25))
        {
            dsds   = dsdsynssde * 0.25;
            nsdssl = 25;
        }
        else if ((v["incomeRate"]==15))
        {
            dsds   = dsdsynssde * 0.15;
            nsdssl = 15;
        }
        else
        {
            dsds   = dsdsynssde * 0.05;
            nsdssl = 5;
        }

        dsehj = dzzs + dfjs + dyhs + dsds;
        dzhsf = dsehj / dkphsje;
        if (dgyssd > 0.0)
            djcbzhsf = (dsehj + djxfphsje*dgyssd)/dkphsje;
    }


    m_strList.clear();

    QString strTemp;
    if ((v["general"]==0))
    {
        if (dzzs > 0.0)
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税税率</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%d\%</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，“=%.2f÷(1+%d\%)×%d\%”)</span></p>",
                            dzzs, nzzssl, dkphsje, nzzssl, nzzssl);
        else
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs);
    }
    else
    {
        if (dzzs > 0.0)
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税税率</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%d\%</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，“=%.2f÷(1+%d\%)×%.2f\%”)</span></p>",
                            dzzs, nzzssl, dkphsje, nzzssl, dsfl*100.0);
        else
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs);
    }
    m_strList.append(strTemp);

    if (dfjs > 0.0)
    {
        if (int(v["region"]) == 0)
        {
            if (bfjsjb)
            {
                /*if (dkphsje/1.01<=300000.0f && (v["general"]==0))*/
                    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收，“=%.2f×12%÷2”，暂不考虑教育费附加和地方教育附加减免政策)</span></p>", dfjs, dzzs);
                /*else
                    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收，“=%.2f×12%÷2”)</span></p>", dfjs, dzzs);*/
            }
            else
                strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f×12%”，暂不考虑教育费附加和地方教育附加减免政策)</span></p>", dfjs, dzzs);
        }
        else if (int(v["region"]) == 1)
        {
            if (bfjsjb)
            {
                //if (dkphsje/1.01<=300000.0f && (v["general"]==0))
                    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收，“=%.2f×10%÷2”，暂不考虑教育费附加和地方教育附加减免政策)</span></p>", dfjs, dzzs);
                /*else
                    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收，“=%.2f×10%÷2”)</span></p>", dfjs, dzzs);*/
            }
            else
                strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f×10%”，暂不考虑教育费附加和地方教育附加减免政策)</span></p>", dfjs, dzzs);
        }
        else
        {
            if (bfjsjb)
            {
                //if (dkphsje/1.01<=300000.0f/* && (v["general"]==0)*/)
                    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收，“=%.2f×6%÷2”，暂不考虑教育费附加和地方教育附加减免政策)</span></p>", dfjs, dzzs);
                /*else
                    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收，“=%.2f×6%÷2”)</span></p>", dfjs, dzzs);*/
            }
            else
                strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f×6%”，暂不考虑教育费附加和地方教育附加减免政策)</span></p>", dfjs, dzzs);
        }
    }
    else
    {
        /*if (bfjsjb)
            strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可减半征收)</span></p>", dfjs);
        else*/
        strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dfjs);
    }

    m_strList.append(strTemp);
    if ((v["general"]==1))
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">根据增值税税负率计算出进项发票含税金额为：</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\"> 元，"
                        "“=(%.2f÷(1+%d\%)×%d\%-%.2f\%×(%.2f÷(1+%d\%)))×(1+%d\%)÷%d\%”</span></p>", djxfphsje,
                        dkphsje, nzzssl, nzzssl, dsfl*100.0, dkphsje, nzzssl, nzzssl, nzzssl);
    else
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">根据企业毛利率计算出进项发票含税金额为：</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\"> 元，"
                        "“=(%.2f-%.2f)×(1-%.2f\%)”</span></p>", djxfphsje, dkphsje, dzzs, dsfl*100.0);
    m_strList.append(strTemp);

    if (byhsjb)
        strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(按进销项含税价的</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">0.3‰</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算，可减半征收，"
                        "“=(%.2f+%.2f)×0.3‰÷2”)</span></p>", dyhs, dkphsje, djxfphsje);
    else
        strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(按进销项含税价的</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">0.3‰</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算，"
                        "“=(%.2f+%.2f)×0.3‰”)</span></p>", dyhs, dkphsje, djxfphsje);
    m_strList.append(strTemp);

    if (dzzs > 0.0)
        strTemp.sprintf("<p>缴所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(所得税税率</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">%d\%</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，"
                    "“=(%.2f-%.2f-%.2f-%.2f-%.2f)×%d\%”)</span></p>", dsds, nsdssl,
                        dkphsje, djxfphsje, dzzs, dfjs, dyhs, nsdssl);
    else
        strTemp.sprintf("<p>缴所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(所得税税率</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">%d\%</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，"
                    "“=(%.2f-%.2f-%.2f)×%d\%”)</span></p>", dsds, nsdssl,
                        dkphsje, djxfphsje, dyhs, nsdssl);
    m_strList.append(strTemp);

    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dsehj);
    m_strList.append(strTemp);

    strTemp.sprintf("<p>综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dzhsf*100.0);
    m_strList.append(strTemp);

    if (dgyssd == 0.0) // 没有写供应商加收的税点
    {
        strTemp.sprintf("<p>即客户要求开票后，应加点【<strong style=\"color:#e8e810;\">%.2f\%</strong>】，才能确保企业最终利润一致</p>", dzhsf*100.0);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>除收取开票对应的<strong style=\"color:#e3dfdc;\">%.2f</strong>元后，"
                        "还应额外收取<strong style=\"color:#e3dfdc;\">%.2f</strong>元；"
                        "或者直接<strong style=\"color:#f4550c;\">换开</strong>"
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong>元的发票</p>",
                        dkphsje, dkphsje*dzhsf, dkphsje*(1+dzhsf));
        m_strList.append(strTemp);


        m_strAddSD.sprintf("%.2f", dzhsf*100.0);
        CutDoubleStringTailZero(m_strAddSD);
    }
    else
    {
        //m_strList.append("");
        m_strList.append("");
        strTemp.sprintf("<p>供应商加收的税点：<strong style=\"color:#01c5e0;\">%.2f%</strong></p>", dgyssd*100.0);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>供应商加税点单独增加的成本：<strong style=\"color:#01c5e0;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (“=%.2f×%.2f\%”)</span></p>",
                        djxfphsje*dgyssd, djxfphsje, dgyssd*100.0);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>进销项环节的综和成本：<strong style=\"color:#01c5e0;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f+%.2f”)</span></p>",
                        djxfphsje*dgyssd+dsehj, djxfphsje*dgyssd, dsehj);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>最终综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong> "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f÷%.2f×100%”)</span></p>",
                        djcbzhsf*100.0, djxfphsje*dgyssd+dsehj, dkphsje);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>即客户要求开票后，应加点【<strong style=\"color:#e8e810;\">%.2f\%</strong>】，才能确保企业最终利润一致</p>", djcbzhsf*100.0);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>除收取开票对应的<strong style=\"color:#e3dfdc;\">%.2f</strong>元后，"
                        "还应额外收取<strong style=\"color:#e3dfdc;\">%.2f</strong>元；"
                        "或者直接<strong style=\"color:#f4550c;\">换开</strong>"
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong>元的发票</p>",
                        dkphsje, dkphsje*djcbzhsf, dkphsje*(1+djcbzhsf));
        m_strList.append(strTemp);


        m_strAddSD.sprintf("%.2f", djcbzhsf*100.0);
        CutDoubleStringTailZero(m_strAddSD);
    }





    if(contractRate)*contractRate=m_strAddSD.toDouble();
}

// qjklxdlg.cpp::on_pushButton_calc_gr_clicked
void PersonalLoan(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double drjje = 0.0;
    if ((v["capitalPaid"]==0))
    {
        drjje = v["unpaidCapital"];
        if (drjje == 0.0)
        {
            error = QString::fromUtf8("未全部实缴的模式下，请输入具体的未实缴金额");
            return;
        }
    }

    double djkje = v["principal"];
    if (djkje == 0.0)
    {
        error = QString::fromUtf8("请输入借款总金额");
        return;
    }

    int nlxzq    = 0;
    double dnll  = 0.0;
    double dzflx = 0.0;
    double dzzs  = 0.0;
    double dfjs  = 0.0;
    int nfjssl   = 0;
    double dgs   = 0.0;
    if ((v["chargeInterest"]==1))
    {
        nlxzq = int(v["months"]);
        if (nlxzq == 0)
        {
            error = QString::fromUtf8("请输入具体的利息支付周期");
            return;
        }

        dnll = v["annualRate"];
        if (dnll == 0.0)
        {
            error = QString::fromUtf8("请输入利息约定的年利率");
            return;
        }

        dzflx = djkje * dnll/100.0 / 12.0 * nlxzq; // 总的含税支付利息

        if (dzflx >= 1010.0)
        {
            dzzs = dzflx / 1.01 * 0.01;
            if (dzflx-dzzs > 100000.0f)
            {
                switch (int(v["region"]))
                {
                case 0:
                    dfjs   = dzzs * 0.12 * g_dFJS_YHBL;
                    nfjssl = 12;
                    break;
                case 1:
                    dfjs   = dzzs * 0.1 * g_dFJS_YHBL;
                    nfjssl = 10;
                    break;
                case 2:
                    dfjs   = dzzs * 0.06 * g_dFJS_YHBL;
                    nfjssl = 6;
                    break;
                }
            }
            else
            {
                switch (int(v["region"]))
                {
                case 0:
                    dfjs   = dzzs * 0.07 * g_dFJS_YHBL;
                    nfjssl = 7;
                    break;
                case 1:
                    dfjs   = dzzs * 0.05 * g_dFJS_YHBL;
                    nfjssl = 5;
                    break;
                case 2:
                    dfjs   = dzzs * 0.01 * g_dFJS_YHBL;
                    nfjssl = 1;
                    break;
                }
            }
        }

        dgs = (dzflx - dzzs - dfjs) * 0.2;
    }

    QString strLPR = (v["lpr"]>0 ? QString::number(v["lpr"]) : QString());




    QString strTemp;

    m_strList.clear();

    if ((v["chargeInterest"]==1)) // 收利息
    {
        strTemp.sprintf("<p>每<strong style=\"color:#e3dfdc;\">%d</strong>个月支付一次利息，为"
                        "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%.2f\%÷12×%d”</span>",
                        nlxzq, dzflx, djkje, dnll, nlxzq);
        if (dzflx < 1010.0) // 1000元以下，可以用收据在税前扣除
        {
            strTemp += "</p>";
            m_strList.append(strTemp);
            strTemp.sprintf("<p>由于支付的不含税利息费用，<strong style=\"color:#f4550c;\">＜1000</strong>元，"
                            "可由借款人写<strong style=\"color:#ef63fc;\">收据</strong>入账，"
                            "需缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×20%”</span>"
                            "，由支付方代扣代缴</p>", dgs, dzflx);
            m_strList.append(strTemp);
        }
        else // 要开具发票
        {
            strTemp += "，不含税利息<strong style=\"color:#f4550c;\">≥1000</strong>元，个人应"
                       "<strong style=\"color:#ef63fc;\">代开</strong>借款发票，缴税如下：</p>";
            m_strList.append(strTemp);
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+1%)×1%”</span>，"
                            "缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d\%÷2”</span>，"
                            "缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(%.2f-%.2f-%.2f)×20%”</span></p>",
                            dzzs, dzflx, dfjs, dzzs, nfjssl, dgs, dzflx, dzzs, dfjs);
            m_strList.append(strTemp);
            strTemp.sprintf("<p>合计缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，综合税负："
                            "<strong style=\"color:#f4550c;\">%.2f\%</strong>，利息收入税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dzzs+dfjs+dgs, (dzzs+dfjs+dgs)/dzflx*100.0, dzflx-(dzzs+dfjs+dgs));
            m_strList.append(strTemp);
        }

        //m_strList.append->appendPlainText("");
        m_strList.append("");
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">企业的利息支出，</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无法抵扣</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">增值税</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (根据财税〔2016〕36 号文件规定，企业购进的贷款服务，其进项税额</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不得</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">从销项税额中抵扣)</span></p>");
        m_strList.append(strTemp);

        if (strLPR.isEmpty())
        {

            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">抱歉，由于未获取到当前银行贷款利率</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">LPR</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">的值，暂无法计算企业方面的所得税抵扣额度</span></p>");
            m_strList.append(strTemp);
        }
        else
        {
            double dkcje = 0.0;
            if ((v["capitalPaid"]==0))
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">利息只有在银行同期</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">LPR</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f\%</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">)以内的部分允许所得税税前扣除；未实缴的</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">元部分对应的利息，原则上</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不允许</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">所得税税前扣除</span></p>",
                                strLPR.toDouble(), drjje);
                m_strList.append(strTemp);

                if (djkje <= drjje)
                {
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">由于借款总金额，未超过认缴金额，所以企业支付的利息，</span>"
                                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不能</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">在所得税税前扣除</span></p>");
                    m_strList.append(strTemp);
                }
                else
                {
                    dkcje = (djkje - drjje) * ((dnll<=strLPR.toDouble())?dnll:strLPR.toDouble()) / 100.0 / 12.0 * nlxzq;
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">企业支付利息，能在所得税税前扣除的额度 </span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(即能入账的成本金额)</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">：</span>"
                                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e3dfdc;font-weight:bold;\">%.2f</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\"> 元，“=(%.2f-%.2f)×%.2f\%÷12×%d”</span></p>",
                                    dkcje, djkje, drjje, (dnll<=strLPR.toDouble())?dnll:strLPR.toDouble(), nlxzq);
                    m_strList.append(strTemp);
                }
            }
            else
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">利息只有在银行同期</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">LPR</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f\%</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">)以内的部分允许所得税税前扣除</span></p>",
                                strLPR.toDouble());
                m_strList.append(strTemp);

                dkcje = djkje * ((dnll<=strLPR.toDouble())?dnll:strLPR.toDouble()) / 100.0 / 12.0 * nlxzq;
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">企业支付利息，能在所得税税前扣除的额度 </span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(即能入账的成本金额)</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">：</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e3dfdc;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\"> 元，“=%.2f×%.2f\%÷12×%d”</span></p>",
                                dkcje, djkje, (dnll<=strLPR.toDouble())?dnll:strLPR.toDouble(), nlxzq);
                m_strList.append(strTemp);
            }
        }
    }
    else // 不收利息
    {
        strTemp.sprintf("<p>个人借款给公司，没有收取利息，个人没有利息收入，就"
                        "<strong style=\"color:#ef63fc;\">不需要缴纳</strong>相应的税款</p>");
        m_strList.append(strTemp);
        strTemp.sprintf("<p>公司没有实际支付利息，也就"
                        "<strong style=\"color:#ef63fc;\">不存在</strong>利息支出税前扣除的问题</p>");
        m_strList.append(strTemp);
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">注意：即使没有收取利息，还是应该签订</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">《借款合同》</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，在合同中应明确约定借款利率为</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0</span></p>");
        m_strList.append(strTemp);
    }






}

// qjklxdlg.cpp::on_pushButton_calc_qy_clicked
void CorporateLoan(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double drjje = 0.0;
    if ((v["capitalPaid"]==0))
    {
        drjje = v["unpaidCapital"];
        if (drjje == 0.0)
        {
            error = QString::fromUtf8("未全部实缴的模式下，请输入具体的未实缴金额");
            return;
        }
    }

    double djkje = v["principal"];
    if (djkje == 0.0)
    {
        error = QString::fromUtf8("请输入借款总金额");
        return;
    }

    int nlxzq    = 0;
    double dnll  = 0.0;
    double dzflx = 0.0;
    double dzzs  = 0.0;
    //double dfjs  = 0.0;
    //int nfjssl   = 0;
    if ((v["chargeInterest"]==1))
    {
        nlxzq = int(v["months"]);
        if (nlxzq == 0)
        {
            error = QString::fromUtf8("请输入具体的利息支付周期");
            return;
        }

        dnll = v["annualRate"];
        if (dnll == 0.0)
        {
            error = QString::fromUtf8("请输入利息约定的年利率");
            return;
        }

        dzflx = djkje * dnll/100.0 / 12.0 * nlxzq;

        if ((v["general"]==0))
        {
            dzzs = dzflx / 1.01 * 0.01;
        }
        else
        {
            dzzs = dzflx / 1.06 * 0.06;
        }
    }

    QString strLPR = (v["lpr"]>0 ? QString::number(v["lpr"]) : QString());




    QString strTemp;

    m_strList.clear();

    if ((v["chargeInterest"]==1)) // 收利息
    {
        strTemp.sprintf("<p>每<strong style=\"color:#e3dfdc;\">%d</strong>个月支付一次利息，为"
                        "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%.2f\%÷12×%d”</span>",
                        nlxzq, dzflx, djkje, dnll, nlxzq);
        strTemp += "，出借方企业应<strong style=\"color:#ef63fc;\">开具</strong>借款发票，缴税如下：</p>";
        m_strList.append(strTemp);
        if ((v["general"]==0))
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(税率1%,季度普票30万内免征)</span>，"
                            "缴附加税"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(=增值税×附加税税率÷2)</span>，"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#00ff00;\">利息收入扣除增值税和附加税，计入应纳税所得额缴所得税</span></p>", dzzs);
        else
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(税率6%)</span>，"
                            "缴附加税"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(=增值税×附加税税率，小微企业可减半)</span>，"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#00ff00;\">利息收入扣除增值税和附加税，计入应纳税所得额缴所得税</span></p>", dzzs);
        m_strList.append(strTemp);

        //m_strList.append("");
        m_strList.append("");
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">借款方企业的利息支出，</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无法抵扣</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">增值税</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (根据财税〔2016〕36 号文件规定，企业购进的贷款服务，其进项税额</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不得</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">从销项税额中抵扣)</span></p>");
        m_strList.append(strTemp);

        if (strLPR.isEmpty())
        {

            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">抱歉，由于未获取到当前银行贷款利率</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">LPR</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">的值，暂无法计算借款方企业方面的所得税抵扣额度</span></p>");
            m_strList.append(strTemp);
        }
        else
        {
            double dkcje = 0.0;
            if ((v["capitalPaid"]==0))
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">利息只有在银行同期</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">LPR</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f\%</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">)以内的部分允许所得税税前扣除；未实缴的</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">元部分对应的利息，原则上</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不允许</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">所得税税前扣除</span></p>",
                                strLPR.toDouble(), drjje);
                m_strList.append(strTemp);

                if (djkje <= drjje)
                {
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">由于借款总金额，未超过认缴金额，所以借款方企业支付的利息，</span>"
                                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不能</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">在所得税税前扣除</span></p>");
                    m_strList.append(strTemp);
                }
                else
                {
                    dkcje = (djkje - drjje) * ((dnll<=strLPR.toDouble())?dnll:strLPR.toDouble()) / 100.0 / 12.0 * nlxzq;
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">企业支付利息，能在所得税税前扣除的额度 </span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(即能入账的成本金额)</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">：</span>"
                                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e3dfdc;font-weight:bold;\">%.2f</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\"> 元，“=(%.2f-%.2f)×%.2f\%÷12×%d”</span></p>",
                                    dkcje, djkje, drjje, (dnll<=strLPR.toDouble())?dnll:strLPR.toDouble(), nlxzq);
                    m_strList.append(strTemp);
                }
            }
            else
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">利息只有在银行同期</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">LPR</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">(</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f\%</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">)以内的部分允许所得税税前扣除</span></p>",
                                strLPR.toDouble());
                m_strList.append(strTemp);

                dkcje = djkje * ((dnll<=strLPR.toDouble())?dnll:strLPR.toDouble()) / 100.0 / 12.0 * nlxzq;
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">借款方企业支付利息，能在所得税税前扣除的额度 </span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(即能入账的成本金额)</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">：</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e3dfdc;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\"> 元，“=%.2f×%.2f\%÷12×%d”</span></p>",
                                dkcje, djkje, (dnll<=strLPR.toDouble())?dnll:strLPR.toDouble(), nlxzq);
                m_strList.append(strTemp);
            }
        }
    }
    else // 不收利息
    {
        if (strLPR.isEmpty())
        {
            strTemp.sprintf("<p>出借方未收取利息，在"
                            "<strong style=\"color:#e3dfdc;\">2026.1.1日</strong>前，易被税局"
                            "<strong style=\"color:#f4550c;\">纳税调整</strong>，按银行同期"
                            "<strong style=\"color:#ef63fc;\">LPR</strong>"
                            "计算利息收入</p>");
            m_strList.append(strTemp);
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">由于未获取到</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#ef63fc;font-weight:bold;\">LPR</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的值，暂无法准确计算出借方的</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">利息收入</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，也就无法测算其需缴纳的税费</span></p>");
            m_strList.append(strTemp);
        }
        else
        {
            dzflx = djkje * strLPR.toDouble() / 100.0;
            strTemp.sprintf("<p>出借方未收取利息，在"
                            "<strong style=\"color:#e3dfdc;\">2026.1.1日</strong>前，易被税局"
                            "<strong style=\"color:#f4550c;\">纳税调整</strong>，按银行同期"
                            "<strong style=\"color:#ef63fc;\">LPR(%.2f\%)</strong>计算利息收入</p>", strLPR.toDouble());
            m_strList.append(strTemp);
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">此时请在上方选择</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">“收取利息”</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的模式，年利率设置为</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#ef63fc;font-weight:bold;\">%.2f\%</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，再来计算被</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">纳税调整</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">后需要缴纳的税费</span></p>",
                            strLPR.toDouble());
            m_strList.append(strTemp);
        }
        strTemp.sprintf("<p>借款方企业没有实际支付利息，也就"
                        "<strong style=\"color:#ef63fc;\">不存在</strong>利息支出税前扣除的问题</p>");
        m_strList.append(strTemp);
    }






}

// qzcdlg.cpp::on_pushButton_calc_clicked
void VehicleRental(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{
double m_drealyzj=0; int m_nMonthPay=0;

    double dyzj = v["rent"];
    if (dyzj == 0.0)
    {
        error = QString::fromUtf8("请输入月租金");
        return;
    }
    int nzq = int(v["months"]);
    if (nzq == 0)
    {
        error = QString::fromUtf8("请输入月租金支付周期");
        return;
    }


    m_strList.clear();

    m_drealyzj  = dyzj;
    m_nMonthPay = nzq;

    double dzj = dyzj * nzq;
    QString strTemp;
    if ((v["agreement"]==1)) // 签了租车协议，按照个人的财产租赁所得缴税
    {
        if ((v["employee"]==1)) // 是内部员工
        {
            strTemp.sprintf("<p>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">内部员工，签订了租车协议，取得的租车租金收入，属于个人的“</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">财产租赁所得</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">”</span></p>");
            m_strList.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">公司以外的个人，与公司签订租车协议，取得的租车租金收入，属于个人的“</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">财产租赁所得</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">”</span></p>");
            m_strList.append(strTemp);
        }

        double dzzs = 0.0f;
        double dfjs = 0.0f;
        int nfjssl  = 0;
        if (dzj >= 1010.0f)
            dzzs = dzj/1.01*0.01;
        if (dzj-dzzs > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjs = dzzs*0.12*g_dFJS_YHBL;
                nfjssl = 12;
                break;
            case 1:
                dfjs = dzzs*0.1*g_dFJS_YHBL;
                nfjssl = 10;
                break;
            case 2:
                dfjs = dzzs*0.06*g_dFJS_YHBL;
                nfjssl = 6;
                break;
            default:
                break;
            }
        }
        else
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjs = dzzs*0.07*g_dFJS_YHBL;
                nfjssl = 7;
                break;
            case 1:
                dfjs = dzzs*0.05*g_dFJS_YHBL;
                nfjssl = 5;
                break;
            case 2:
                dfjs = dzzs*0.01*g_dFJS_YHBL;
                nfjssl = 1;
                break;
            default:
                break;
            }
        }

        double dyhs = (dzj-dzzs)*0.001/2;

        bool bjc800 = true;
        double dgs = 0.0f;
        if (dzj-dzzs<4000.0f || qFuzzyCompare(dzj-dzzs, 4000.0f))
            dgs = (dzj-dzzs-dfjs-dyhs-800.0f) * 0.2;
        else
        {
            dgs = (dzj-dzzs-dfjs-dyhs) * 0.8 * 0.2;
            bjc800 = false;
        }
        if (dgs < 0.0f)
            dgs = 0.0f;

        if (dzj < 1010.0f)
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">0.00</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“不含税租金在1000元以内免增值税，此时可按月写收据入账”</span></p>");
        else
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=月租金%.2f×%d个月÷(1+1%)×1%，此时个人应代开发票”</span></p>", dzzs, dyzj, nzq);
        m_strList.append(strTemp);

        strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=增值税%.2f×%d\%÷2”</span></p>", dfjs, dzzs, nfjssl);
        m_strList.append(strTemp);

        if (dzj < 1010.0f)
            strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(月租金%.2f×%d个月-增值税%.2f)×1‰÷2，收据入账通常免征”</span></p>", dyhs, dyzj, nzq, dzzs);
        else
            strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(月租金%.2f×%d个月-增值税%.2f)×1‰÷2”</span></p>", dyhs, dyzj, nzq, dzzs);
        m_strList.append(strTemp);

        if (bjc800)
            strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(月租金%.2f×%d个月-增值税%.2f-附加税%.2f-印花税%.2f-800)×20%”</span></p>",
                            dgs, dyzj, nzq, dzzs, dfjs, dyhs);
        else
            strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(月租金%.2f×%d个月-增值税%.2f-附加税%.2f-印花税%.2f)×80%×20%”</span></p>",
                            dgs, dyzj, nzq, dzzs, dfjs, dyhs);
        m_strList.append(strTemp);

        m_strList.append("");
        strTemp.sprintf("合计交税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，最终到手："
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元，综合税率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>",
                        dzzs+dfjs+dyhs+dgs, dzj-(dzzs+dfjs+dyhs+dgs), (dzzs+dfjs+dyhs+dgs)/dzj*100.0f);
        m_strList.append(strTemp);























































































































        m_strList.append("");
        strTemp.sprintf("<p>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">签订租车协议后，"
                        "车辆使用过程中的加油/停车/过路费/维修费等费用可凭发票在公司报销，保险/保养/交通罚款则不允许报销</span></p>"






















                        );
        m_strList.append(strTemp);
        strTemp.sprintf("<p><span style=\"font-size:15px;font-family:'微软雅黑';color:#01c5e0;font-weight:bold;\">注意</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：凭票报销的发票，应该以</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">公司</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">名称作为</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">抬头</span></p>");
        m_strList.append(strTemp);
    }
    else // 没有签订租车协议
    {
        if ((v["employee"]==1)) // 是内部员工，属于员工个人的工资收入
        {
            double dygz = v["salary"];
            if (dygz == 0.0)
            {
                error = QString::fromUtf8("请输入车主在公司上班，领取的月工资值");
                return;
            }

            strTemp.sprintf("<p>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">内部员工，未签订租车协议，取得的租车租金收入，应并入工资计算“</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">综合所得个税</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">”</span></p>");
            m_strList.append(strTemp);

            double dsb     = v["social"];
            double dgjj    = v["fund"];
            double dzxfjkc = v["special"];
            double dAllKCX = (5000.0+dsb+dgjj+dzxfjkc) * 12.0;
            double dgzynssde = dygz*12.0 - dAllKCX;
            double dOldgs    = GetGZGS(dgzynssde);
            strTemp.sprintf("<p>员工原工资部分年缴纳个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(这里假设该员工仅在当前公司上班)</span></p>", dOldgs);
            m_strList.append(strTemp);

            dgzynssde = dygz*12.0 + dyzj*12.0 - dAllKCX;
            double dgs = GetGZGS(dgzynssde);
            strTemp.sprintf("<p>将月租金并入工资后年缴纳个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(此时的月租金应随工资一起发放)</span></p>", dgs);
            m_strList.append(strTemp);

            if (dgs > dOldgs)
            {
                strTemp.sprintf("<p>年个税上涨：<strong style=\"color:#f4550c;\">%.2f</strong>元，相当于付出了"
                                "<strong style=\"color:#f4550c;\">%.2f</strong>元个税后可取得整年的租金"
                                "<strong style=\"color:#d87819;\">%.2f</strong>元，综合税负："
                                "<strong style=\"color:#f4550c;\">%.2f\%</strong>，全年租金到手："
                                "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                                dgs-dOldgs, dgs-dOldgs, dyzj*12.0, (dgs-dOldgs)/(dyzj*12.0)*100.0, dyzj*12.0-(dgs-dOldgs));
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p>个税<strong style=\"color:#e8e810;\">未上涨</strong>，说明全年取得的租金，"
                                "<strong style=\"color:#e3dfdc;\">无需缴税</strong></p>");
                m_strList.append(strTemp);
            }

            m_strList.append("");
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">未签订租车协议，车辆所产生的加油/停车/过路费/维修费等费用，有可能不被税务认定为企业的支出，</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无法</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">在所得税税前扣除</span></p>");
            m_strList.append(strTemp);
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">注意：此时给员工每月支付的租金，可以理解为员工</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">福利</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，并入工资缴个税即可</span></p>");
            m_strList.append(strTemp);
        }
        else // 是外面的人
        {
            strTemp.sprintf("<p>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">公司以外的个人，将车辆租给公司使用收取月租金，建议</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">要签订</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">租车协议，未签订的可以</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">补签</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，请切换到签订协议的模式进行测算</span></p>");
            m_strList.append(strTemp);
        }
    }


















































}

// qlwbcdlg.cpp::on_pushButton_dcsqje_clicked
void LaborNet(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double ddcds = v["net"]; // 单次到手
    if (ddcds == 0.0)
    {
        error = QString::fromUtf8("请输入要求单次到手金额");
        return;
    }

    double dfjssl = 0.0; // 附加税税率
    switch (int(v["region"]))
    {
    case 0:
        dfjssl = 0.07 * g_dFJS_YHBL;
        break;
    case 1:
        dfjssl = 0.05 * g_dFJS_YHBL;
        break;
    case 2:
        dfjssl = 0.01 * g_dFJS_YHBL;
        break;
    }

    // 单笔税前支付金额的几个临界值：
    // 25260，个税20%，到手是21001.31
    // 25270，个税30%，到手21008.92
    // 63100，个税30%，到手49465.88
    // 63200，个税40%，到手49537.35

    // 63887.37，个税40%，到手50000
    // 63887.38，个税40%，到手50000
    // 63887.36，个税40%，到手49999.99
    // 63887.39，个税40%，到手50000.01
    // 24055.62，个税20%，到手19999.99
    // 24055.63，个税20%，到手19999.99
    // 24055.64，个税20%，到手20000
    // 24055.65，个税20%，到手20000.01
    // 4811.12，个税20%，到手3999.99
    // 4811.13，个税20%，到手4000
    // 4811.14，个税20%，到手4000.01
    // 808.27，个税0，到手799.99
    // 808.28，个税0，到手800
    // 808.29，个税0，到手800.01
    // 505.19，个税0，到手500.01

    // 74978.98，个税40%，到手57465.31
    // 74978.99，个税40%，到手57465.31
    // 74979，个税40%，到手57465.32
    // 74979.01，个税40%，到手57465.33
    // 101000，个税40%，到手74979.00
    // 101000.01，个税40%，到手74964.01
    // 100977.73，个税40%，到手74964.01
    double dzfje     = 0.0;
    double dzzs      = 0.0;
    double dfjs      = 0.0;
    double dgs       = 0.0;
    double dzfjeUp   = 0.0; // 往上一个挡位看一下支付金额是多少
    double dzfjeDown = 0.0; // 往下一个档位
    int nsl          = 0.0;
    if (ddcds <= 800.0) // 800以下各种税都可以免，现在是800以下都可以免，陶良升于2026-02-18修改
        dzfje = ddcds; // 此时支付的金额就是到手的金额
    else if (ddcds /*<= 1000.0*/ < 968) // 此时只会涉及到个税
    {
        /*dzfje = ddcds*1.01 / (1.01 - 0.01 - 0.01*dfjssl); // 此时个税为0
        nsl   = 0;
        dzfjeUp = (ddcds-800*0.2)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.2 + 0.01*dfjssl*0.2);
        if (dzfjeUp/1.01-800.0-dzfjeUp/1.01*0.01*dfjssl>800.0 && dzfjeUp/1.01-800.0-dzfjeUp/1.01*0.01*dfjssl<=4000.0) // 去掉增值税的部分
        {
            dzfje = dzfjeUp;
            dgs   = (dzfje/1.01-800.0-dzfje/1.01*0.01*dfjssl)*0.2;
            nsl   = 20;
        }*/
        dzfje = (ddcds - 160.0f) / 0.8f;
        dgs   = (dzfje - 800.0f) * 0.2f;
        nsl   = 20;
    }
    else if (ddcds <= 4000.0) // 会涉及到增值税和个税
    {
        dzfje = (ddcds-800*0.2)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.2 + 0.01*dfjssl*0.2);
        dgs   = (dzfje/1.01-800.0-dzfje/1.01*0.01*dfjssl)*0.2;
        nsl   = 20;
        /*dzfjeDown = ddcds*1.01 / (1.01 - 0.01 - 0.01*dfjssl); // 此时个税为0，即应纳税所得额小于等于800
        if (dzfjeDown/1.01-800-dzfjeDown/1.01*0.01*dfjssl <= 800.0)
        {
            dzfje = dzfjeDown;
            dgs   = 0;
            nsl   = 0;
        }*/
        dzfjeUp = ddcds*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.2*0.8 + 0.01*dfjssl*0.2);
        if (dzfjeUp/1.01>4000.0 && (dzfjeUp/1.01)*0.8-dzfjeUp/1.01*0.01*dfjssl <= 20000.0)
        {
            dzfje = dzfjeUp;
            dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.2;
            nsl   = 20;
        }
    }
    else if (ddcds <= 20000.0) // 测试验证过
    {
        dzfje   = ddcds*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.2*0.8 + 0.01*dfjssl*0.2);
        dgs     = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.2;
        nsl     = 20;
        dzfjeDown = (ddcds-800*0.2)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.2 + 0.01*dfjssl*0.2);
        if (dzfjeDown/1.01-800-dzfjeDown/1.01*0.01*dfjssl <= 4000.0)
        {
            dzfje = dzfjeDown;
            dgs   = (dzfje/1.01-800.0-dzfje/1.01*0.01*dfjssl)*0.2;
            nsl   = 20;
        }
        dzfjeUp = (ddcds-2000)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.3*0.8 + 0.01*dfjssl*0.3);
        if ((dzfjeUp/1.01)*0.8-dzfjeUp/1.01*0.01*dfjssl>20000.0 && (dzfjeUp/1.01)*0.8-dzfjeUp/1.01*0.01*dfjssl<=50000.0)
        {
            dzfje = dzfjeUp;
            dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.3-2000;
            nsl   = 30;
        }
    }
    else if (ddcds <= 50000.0) // 也可能是下一档20%产生的，测试验证没问题
    {
        dzfje = (ddcds-2000)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.3*0.8 + 0.01*dfjssl*0.3);
        dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.3-2000;
        nsl   = 30;
        dzfjeDown = ddcds*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.2*0.8 + 0.01*dfjssl*0.2);
        if ((dzfjeDown/1.01)*0.8-dzfjeDown/1.01*0.01*dfjssl <= 20000.0)
        {
            dzfje = dzfjeDown;
            dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.2;
            nsl   = 20;
        }
        dzfjeUp = (ddcds-7000)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.4*0.8 + 0.01*dfjssl*0.4);
        if ((dzfjeUp/1.01)*0.8-dzfjeUp/1.01*0.01*dfjssl > 50000.0)
        {
            dzfje = dzfjeUp;
            dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.4-7000;
            nsl   = 40;
        }
    }
    else if (ddcds <= 74979) // 这个74979怎么来的？就是劳务报酬101000元，扣除掉增值税1000元，不含税部分是10万，可以免教育费附加和地方教育附加，附加税税率就是比较低的
    {
        dzfje = (ddcds-7000)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.4*0.8 + 0.01*dfjssl*0.4);
        dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.4-7000;
        nsl   = 40;
        dzfjeDown = (ddcds-2000)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.3*0.8 + 0.01*dfjssl*0.3);
        if ((dzfjeDown/1.01)*0.8-dzfjeDown/1.01*0.01*dfjssl <= 50000.0)
        {
            dzfje = dzfjeDown;
            dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.3-2000;
            nsl   = 30;
        }
    }
    else
    {
        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.12 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.1 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.06 * g_dFJS_YHBL;
            break;
        }
        dzfje = (ddcds-7000)*1.01 / (1.01 - 0.01 - 0.01*dfjssl - 0.4*0.8 + 0.01*dfjssl*0.4);
        dgs   = (dzfje/1.01*0.8-dzfje/1.01*0.01*dfjssl)*0.4-7000;
        nsl   = 40;
    }

    if (dzfje >= 1010.0f/*> 500.0*/)
    {
        dzzs = dzfje / 1.01 * 0.01;
        if (dzfje-dzzs > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
        }
        else
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.07 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.05 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.01 * g_dFJS_YHBL;
                break;
            }
        }
        dfjs = dzzs * dfjssl;
    }


    m_strList.clear();

    QString strTemp, strValue;
    if (dzzs==0.0 && dgs==0.0f)
    {
        strTemp.sprintf("<p>税前支付：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzfje);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p><strong style=\"color:#f4550c;\">无需缴纳</strong>任何税费</p>");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }
    else if (dzzs==0.0 && dgs!=0.0f)
    {
        strTemp.sprintf("<p>税前支付：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzfje);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>缴增值税：<strong style=\"color:#01c5e0;\"> 0 </strong> 元");
        m_strList.append(strTemp);
        strTemp.sprintf("<p>预缴劳务报酬个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", dgs);
        if (nsl > 0)
        {
            strTemp += "，税率档位：<strong style=\"color:#f4550c;\">";
            strValue.sprintf("%d", nsl);
            strTemp += strValue;
            strTemp += "%</strong></p>";
        }
        else
            strTemp += "</p>";
        m_strList.append(strTemp);
        strTemp.sprintf("<p>合计缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，综合税率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>",
                        dzzs+dfjs+dgs, (dzzs+dfjs+dgs)/dzfje*100.0);
        m_strList.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>税前支付：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzfje);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>缴增值税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元，缴附加税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dzzs, dfjs);
        //m_strList.append(strTemp);
        //m_strList.append(strTemp);
        //strTemp.sprintf("<p>缴附加税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dfjs);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>预缴劳务报酬个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", dgs);
        if (nsl > 0)
        {
            strTemp += "，税率档位：<strong style=\"color:#f4550c;\">";
            strValue.sprintf("%d", nsl);
            strTemp += strValue;
            strTemp += "%</strong></p>";
        }
        else
            strTemp += "</p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>合计缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，综合税率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>",
                        dzzs+dfjs+dgs, (dzzs+dfjs+dgs)/dzfje*100.0);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }





}

// qlwbcdlg.cpp::JYSDSS
void PersonalBusinessGross(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dbqsr = v["gross"];
    double dzzs = 0.0f;
    double dfjs = 0.0f;
    if (dbqsr >= 1010.0f) // 陶良升于2026-02-18从＞500，调整为≥1010
    {
        dzzs = dbqsr / 1.01*0.01;
        switch (int(v["region"]))
        {
        case 0:
            if (dbqsr-dzzs > 100000.0f)
                dfjs = dzzs * 0.12 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            if (dbqsr-dzzs > 100000.0f)
                dfjs = dzzs * 0.1 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            if (dbqsr-dzzs > 100000.0f)
                dfjs = dzzs * 0.06 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.01 * g_dFJS_YHBL;
            break;
        default:
            break;
        }
    }

    double dqqynssde = 0.0f;
    double dqqgs = v["prepaid"];
    if (dqqgs != 0.0f)
    {
        if (dqqgs <= 1500.0f)
            dqqynssde = dqqgs/0.05f;
        else if (dqqgs <= 1500.0f+6000.0f)
            dqqynssde = 30000.0f + (dqqgs-1500.0f)/0.1f;
        else if (dqqgs <= 1500.0f+6000.0f+42000.0f)
            dqqynssde = 90000.0f + (dqqgs-1500.0f-6000.0f)/0.2f;
        else if (dqqgs <= 1500.0f+6000.0f+42000.0f+60000.0f)
            dqqynssde = 300000.0f + (dqqgs-1500.0f-6000.0f-42000.0f)/0.3f;
        else
            dqqynssde = 500000.0f + (dqqgs-1500.0f-6000.0f-42000.0f-60000.0f)/0.35f;
    }

    double dbqynssde = 0.0f;
    double dbqgs = 0.0f;
    if ((v["assessed"]==1)) // 核定利润
        dbqynssde = dqqynssde + dbqsr*v["costOrProfitRate"]/100.0f;
    else // 计算利润
        dbqynssde = dqqynssde + dbqsr - v["costOrProfitRate"] - dzzs - dfjs;

    if (dbqynssde > 0.0)
    {
        if (dbqynssde <= 30000.0)
            dbqgs = dbqynssde*0.05; // 减半征收
        else if (dbqynssde <= 90000.0)
            dbqgs = (dbqynssde*0.1-1500.0);
        else if (dbqynssde <= 300000.0)
            dbqgs = (dbqynssde*0.2-10500.0);
        else if (dbqynssde <= 500000.0)
            dbqgs = (dbqynssde*0.3-40500.0);
        else
            dbqgs = (dbqynssde*0.35-65500.0);
    }


    m_strList.clear();
    QString strTemp, strValue;
    if (dzzs == 0.0f)
        strTemp.sprintf("<p>由于本次不含税收入未超<strong style=\"color:#f4550c;\"> 1000 </strong>元，所以其增值税和附加税都为：<strong style=\"color:#e8e810;\">0</strong></p>");
    else
        strTemp.sprintf("<p>本次需缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元，缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs, dfjs);
    m_strList.append(strTemp);

    if (dbqgs > 0.0f)
    {
        if (dqqgs > 0.0f)
            strTemp.sprintf("<p>本次领取收入后，全年需缴个税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，前期已缴纳：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "所以本次需缴纳：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dbqgs, dqqgs, dbqgs-dqqgs);
        else
            strTemp.sprintf("<p>本次领取收入需缴纳个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dbqgs);
    }
    else
    {
        if (dqqgs > 0.0f)
            strTemp.sprintf("<p>本次领取收入后，全年缴纳个税维持不变，所以本次需缴纳的个税为：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
        else
            strTemp.sprintf("<p>本次领取收入需缴纳个税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    }
    m_strList.append(strTemp);

    if ((v["assessed"]==1))
        strTemp.sprintf("<p>本次整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元，本次到手金额：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(本次收入-增值税-附加税-本次需缴纳的个税)</span></p>",
                        dzzs+dfjs+(dbqgs-dqqgs), dbqsr-dzzs-dfjs-(dbqgs-dqqgs));
    else
    {
        strTemp.sprintf("<p>扣税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(本次收入-增值税/附加税-本次个税)</span>",
                        dbqsr-dzzs-dfjs-(dbqgs-dqqgs));
        if (v["costOrProfitRate"] == 0.0f)
            strTemp += "</p>";
        else
        {
            strValue.sprintf("，再扣除成本费用实际到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dbqsr-dzzs-dfjs-(dbqgs-dqqgs)-v["costOrProfitRate"]);
            strTemp += strValue;
        }
    }
    m_strList.append(strTemp);





}

// qlwbcdlg.cpp::JYSDJSDS
void PersonalBusinessActualNet(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dqqynssde = 0.0f;
    double dqqgs = v["prepaid"];
    if (dqqgs != 0.0f)
    {
        if (dqqgs <= 1500.0f)
            dqqynssde = dqqgs/0.05f;
        else if (dqqgs <= 1500.0f+6000.0f)
            dqqynssde = 30000.0f + (dqqgs-1500.0f)/0.1f;
        else if (dqqgs <= 1500.0f+6000.0f+42000.0f)
            dqqynssde = 90000.0f + (dqqgs-1500.0f-6000.0f)/0.2f;
        else if (dqqgs <= 1500.0f+6000.0f+42000.0f+60000.0f)
            dqqynssde = 300000.0f + (dqqgs-1500.0f-6000.0f-42000.0f)/0.3f;
        else
            dqqynssde = 500000.0f + (dqqgs-1500.0f-6000.0f-42000.0f-60000.0f)/0.35f;
    }

    double dfjssl = 0.0; // 附加税税率
    switch (int(v["region"]))
    {
    case 0:
        dfjssl = 0.12 * g_dFJS_YHBL;
        break;
    case 1:
        dfjssl = 0.1 * g_dFJS_YHBL;
        break;
    case 2:
        dfjssl = 0.06 * g_dFJS_YHBL;
        break;
    }

    double ddsje = v["gross"];
    double dcb   = v["costOrProfitRate"];
    double dzfje = 0.0f;
    double dzzs  = 0.0f;
    double dfjs  = 0.0f;
    while (true)
    {
        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        double dsl  = 0.05f;
        double dkcs = 0.0f;
        double dzzsjs = 1.0f/1.01f*0.01f;
        double dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.10 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        }
        GetZZSAndFJS(dzfje, dzzs, dfjs, int(v["region"]));
        if (dzfje-dzzs-dfjs-dcb+dqqynssde <= 30000.0f) // 就是这种情况了
        {
            dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dsl);
            if (dzfje >= 1010.0f/*> 500.0f*/)
                dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
            break;
        }

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.1f;
        dkcs = 1500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.10 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        }
        GetZZSAndFJS(dzfje, dzzs, dfjs, int(v["region"]));
        if (dzfje-dzzs-dfjs-dcb+dqqynssde <= 90000.0f)
            break;

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.2f;
        dkcs = 10500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        }
        GetZZSAndFJS(dzfje, dzzs, dfjs, int(v["region"]));
        if (dzfje-dzzs-dfjs-dcb+dqqynssde <= 300000.0f)
            break;

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.3f;
        dkcs = 40500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        }
        GetZZSAndFJS(dzfje, dzzs, dfjs, int(v["region"]));
        if (dzfje-dzzs-dfjs-dcb+dqqynssde <= 500000.0f)
            break;

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.35f;
        dkcs = 65500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje-dcb*dsl+dqqynssde*dsl-dkcs-dqqgs) / (1.0f-dzzsjs-dfjsjs-dsl+dzzsjs*dsl+dfjsjs*dsl);
        }
        break;
    }

    GetZZSAndFJS(dzfje, dzzs, dfjs, int(v["region"]));

    double dbqynssde = 0.0f;
    double dbqgs = 0.0f;
    dbqynssde = dqqynssde + dzfje-dzzs-dfjs-dcb;
    if (dbqynssde > 0.0)
    {
        if (dbqynssde <= 30000.0)
            dbqgs = dbqynssde*0.05; // 减半征收
        else if (dbqynssde <= 90000.0)
            dbqgs = (dbqynssde*0.1-1500.0);
        else if (dbqynssde <= 300000.0)
            dbqgs = (dbqynssde*0.2-10500.0);
        else if (dbqynssde <= 500000.0)
            dbqgs = (dbqynssde*0.3-40500.0);
        else
            dbqgs = (dbqynssde*0.35-65500.0);
    }


    m_strList.clear();
    QString strTemp, strValue;
    strTemp.sprintf("<p>税前应支付：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 <span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(即发票含税金额)</span></p>", dzfje);
    m_strList.append(strTemp);
    if (dzzs == 0.0f)
        strTemp.sprintf("<p>由于税前支付不含税金额未超<strong style=\"color:#f4550c;\"> 1000 </strong>元，所以增值税和附加税都为：<strong style=\"color:#e8e810;\">0</strong></p>");
    else
        strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元，缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs, dfjs);
    m_strList.append(strTemp);

    if (dbqgs > 0.0f)
    {
        if (dqqgs > 0.0f)
            strTemp.sprintf("<p>本次领取收入后，全年需缴个税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，前期已缴纳：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "所以本次需缴纳：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dbqgs, dqqgs, dbqgs-dqqgs);
        else
            strTemp.sprintf("<p>本次领取收入需缴纳个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dbqgs);
    }
    else
    {
        if (dqqgs > 0.0f)
            strTemp.sprintf("<p>本次领取收入后，全年缴纳个税维持不变，所以本次需缴纳的个税为：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
        else
            strTemp.sprintf("<p>本次领取收入需缴纳个税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    }
    m_strList.append(strTemp);





}

// qlwbcdlg.cpp::JYSDHDDS
void PersonalBusinessAssessedNet(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dqqynssde = 0.0f;
    double dqqgs = v["prepaid"];
    if (dqqgs != 0.0f)
    {
        if (dqqgs <= 1500.0f)
            dqqynssde = dqqgs/0.05f;
        else if (dqqgs <= 1500.0f+6000.0f)
            dqqynssde = 30000.0f + (dqqgs-1500.0f)/0.1f;
        else if (dqqgs <= 1500.0f+6000.0f+42000.0f)
            dqqynssde = 90000.0f + (dqqgs-1500.0f-6000.0f)/0.2f;
        else if (dqqgs <= 1500.0f+6000.0f+42000.0f+60000.0f)
            dqqynssde = 300000.0f + (dqqgs-1500.0f-6000.0f-42000.0f)/0.3f;
        else
            dqqynssde = 500000.0f + (dqqgs-1500.0f-6000.0f-42000.0f-60000.0f)/0.35f;
    }

    double dfjssl = 0.0; // 附加税税率
    switch (int(v["region"]))
    {
    case 0:
        dfjssl = 0.12 * g_dFJS_YHBL;
        break;
    case 1:
        dfjssl = 0.1 * g_dFJS_YHBL;
        break;
    case 2:
        dfjssl = 0.06 * g_dFJS_YHBL;
        break;
    }

    double ddsje = v["gross"];
    double dlrl  = v["costOrProfitRate"];
    double dzfje = 0.0f;
    while (true)
    {
        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        double dsl  = 0.05f;
        double dkcs = 0.0f;
        double dzzsjs = 1.0f/1.01f*0.01f;
        double dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        }
        if (dzfje*dlrl/100.0f+dqqynssde <= 30000.0f) // 就是这种情况了
        {
            dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dlrl/100.0f*dsl);
            if (dzfje >= 1010.0f/*> 500.0f*/)
                dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
            break;
        }

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.1f;
        dkcs = 1500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        }
        if (dzfje*dlrl/100.0f+dqqynssde <= 90000.0f)
            break;

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.2f;
        dkcs = 10500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        }
        if (dzfje*dlrl/100.0f+dqqynssde <= 300000.0f)
            break;

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.3f;
        dkcs = 40500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        }
        if (dzfje*dlrl/100.0f+dqqynssde <= 500000.0f)
            break;

        switch (int(v["region"]))
        {
        case 0:
            dfjssl = 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            dfjssl = 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            dfjssl = 0.01 * g_dFJS_YHBL;
            break;
        }
        dsl  = 0.35f;
        dkcs = 65500.0f;
        dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
        dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        if (dzfje/1.01f > 100000.0f)
        {
            switch (int(v["region"]))
            {
            case 0:
                dfjssl = 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjssl = 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjssl = 0.06 * g_dFJS_YHBL;
                break;
            }
            dfjsjs = 1.0f/1.01f*0.01f*dfjssl;
            dzfje = (ddsje + dqqynssde*dsl - dkcs - dqqgs) / (1.0f-dzzsjs-dfjsjs-dlrl/100.0f*dsl);
        }
        break;
    }

    double dzzs = 0.0f;
    double dfjs = 0.0f;
    if (dzfje >= 1010.0f/*> 500.0f*/)
    {
        dzzs = dzfje / 1.01*0.01;
        switch (int(v["region"]))
        {
        case 0:
            if (dzfje/1.01 > 100000.0f)
                dfjs = dzzs * 0.12 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.07 * g_dFJS_YHBL;
            break;
        case 1:
            if (dzfje/1.01 > 100000.0f)
                dfjs = dzzs * 0.1 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.05 * g_dFJS_YHBL;
            break;
        case 2:
            if (dzfje/1.01 > 100000.0f)
                dfjs = dzzs * 0.06 * g_dFJS_YHBL;
            else
                dfjs = dzzs * 0.01 * g_dFJS_YHBL;
            break;
        default:
            break;
        }
    }

    double dbqynssde = 0.0f;
    double dbqgs = 0.0f;
    dbqynssde = dqqynssde + dzfje*v["costOrProfitRate"]/100.0f;
    if (dbqynssde > 0.0)
    {
        if (dbqynssde <= 30000.0)
            dbqgs = dbqynssde*0.05; // 减半征收
        else if (dbqynssde <= 90000.0)
            dbqgs = (dbqynssde*0.1-1500.0);
        else if (dbqynssde <= 300000.0)
            dbqgs = (dbqynssde*0.2-10500.0);
        else if (dbqynssde <= 500000.0)
            dbqgs = (dbqynssde*0.3-40500.0);
        else
            dbqgs = (dbqynssde*0.35-65500.0);
    }


    m_strList.clear();
    QString strTemp, strValue;
    strTemp.sprintf("<p>税前支付：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(即发票含税金额)</span></p>", dzfje);
    m_strList.append(strTemp);
    if (dzzs == 0.0f)
        strTemp.sprintf("<p>由于税前支付不含税金额未超<strong style=\"color:#f4550c;\"> 1000 </strong>元，所以增值税和附加税都为：<strong style=\"color:#e8e810;\">0</strong></p>");
    else
        strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元，缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs, dfjs);
    m_strList.append(strTemp);

    if (dbqgs > 0.0f)
    {
        if (dqqgs > 0.0f)
            strTemp.sprintf("<p>本次领取收入后，全年需缴个税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，前期已缴纳：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "所以本次需缴纳：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dbqgs, dqqgs, dbqgs-dqqgs);
        else
            strTemp.sprintf("<p>本次领取收入需缴纳个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dbqgs);
    }
    else
    {
        if (dqqgs > 0.0f)
            strTemp.sprintf("<p>本次领取收入后，全年缴纳个税维持不变，所以本次需缴纳的个税为：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
        else
            strTemp.sprintf("<p>本次领取收入需缴纳个税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    }
    m_strList.append(strTemp);





}

// qyljdlg.cpp::on_pushButton_calc_txnl_clicked
void Retirement(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    int nbiryear  = int(v["birthYear"]);
    int nbirmonth = int(v["birthMonth"]);
    int year  = DateValue(v["asOfDate"]).year();
    int month = DateValue(v["asOfDate"]).month();
    int day   = DateValue(v["asOfDate"]).day();
    if (year==0 || month==0 || day==0)
    {
        QDate qdate = DateValue(v["asOfDate"]);
        year  = qdate.year();
        month = qdate.month();
        day   = qdate.day();
    }
    if (nbiryear > year)
    {
        error = QString::fromUtf8("出生年月应该小于当前日期");
        return;
    }
    if (nbiryear==year && nbirmonth>=month)
    {
        error = QString::fromUtf8("出生年月应该小于当前日期");
        return;
    }


    m_strList.clear();

    QString strTemp, strValue;
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">根据《国务院关于渐进式延迟法定退休年龄的办法》的规定：</span></p>");
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    int nytxyear  = 0;
    double dtxnl  = 0;
    if ((v["retirementType"]==0))
    {
        nytxyear = nbiryear+60;
        strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月出生的"
                        "<strong style=\"color:#e8e810;\">男性</strong>，其"
                        "<strong style=\"color:#d87819;\">原</strong>法定退休年龄为"
                        "<strong style=\"color:#d87819;\">60</strong>周岁，即"
                        "<strong style=\"color:#d87819;\">原</strong>退休时间为："
                        "<strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                        nbiryear, nbirmonth, nytxyear, nbirmonth);
    }
    else if ((v["retirementType"]==1))
    {
        nytxyear = nbiryear+55;
        strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月出生的"
                        "<strong style=\"color:#e8e810;\">女干部</strong>，其"
                        "<strong style=\"color:#d87819;\">原</strong>法定退休年龄为"
                        "<strong style=\"color:#d87819;\">55</strong>周岁，即"
                        "<strong style=\"color:#d87819;\">原</strong>退休时间为："
                        "<strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                        nbiryear, nbirmonth, nytxyear, nbirmonth);
    }
    else if ((v["retirementType"]==2))
    {
        nytxyear = nbiryear+50;
        strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月出生的"
                        "<strong style=\"color:#e8e810;\">女工人</strong>，其"
                        "<strong style=\"color:#d87819;\">原</strong>法定退休年龄为"
                        "<strong style=\"color:#d87819;\">50</strong>周岁，即"
                        "<strong style=\"color:#d87819;\">原</strong>退休时间为："
                        "<strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                        nbiryear, nbirmonth, nytxyear, nbirmonth);
    }
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    //m_strList.append("");
    m_strList.append("");
    if (nytxyear <= 2024)
    {
        if (nytxyear==2024 && nbirmonth==12)
            strTemp.sprintf("<p>由于"
                            "<strong style=\"color:#d87819;\">原</strong>退休时间"
                            "<strong style=\"color:#e8e810;\">早于等于</strong>"
                            "<strong style=\"color:#01c5e0;\">2024</strong>年"
                            "<strong style=\"color:#01c5e0;\">12</strong>月，所以其退休时间"
                            "<strong style=\"color:#e8e810;\">不变</strong></p>");
        else
            strTemp.sprintf("<p>由于"
                            "<strong style=\"color:#d87819;\">原</strong>退休时间"
                            "<strong style=\"color:#e8e810;\">早于</strong>"
                            "<strong style=\"color:#01c5e0;\">2024</strong>年"
                            "<strong style=\"color:#01c5e0;\">12</strong>月，所以其退休时间"
                            "<strong style=\"color:#e8e810;\">不变</strong></p>");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        if ((v["retirementType"]==0))
        {
            strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>的退休年龄为："
                            "<strong style=\"color:#e8e810;\">60</strong>周岁，退休时间是："
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                            nytxyear, nbirmonth);
        }
        else if ((v["retirementType"]==1))
        {
            strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>的退休年龄为："
                            "<strong style=\"color:#e8e810;\">55</strong>周岁，退休时间是："
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                            nytxyear, nbirmonth);
        }
        else if ((v["retirementType"]==2))
        {
            strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>的退休年龄为："
                            "<strong style=\"color:#e8e810;\">50</strong>周岁，退休时间是："
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                            nytxyear, nbirmonth);
        }
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }
    else
    {
        int ntotalmonth = (nytxyear-2025)*12 + nbirmonth;
        int naddyear    = ntotalmonth / 12;
        int naddmonth   = ntotalmonth % 12;
        int nycmonth    = 0;
        if (naddyear == 0)
            strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月相比于"
                            "<strong style=\"color:#01c5e0;\">2024</strong>年"
                            "<strong style=\"color:#01c5e0;\">12</strong>月，超出了"
                            "<strong style=\"color:#e8e810;\">%d</strong>个月</p>",
                            nytxyear, nbirmonth, ntotalmonth);
        else
        {
            if (naddmonth != 0)
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>年"
                                "<strong style=\"color:#e8e810;\">%d</strong>月相比于"
                                "<strong style=\"color:#01c5e0;\">2024</strong>年"
                                "<strong style=\"color:#01c5e0;\">12</strong>月，超出了"
                                "<strong style=\"color:#e8e810;\">%d</strong>年零"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月，即"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月</p>",
                                nytxyear, nbirmonth, naddyear, naddmonth, ntotalmonth);
            else
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>年"
                                "<strong style=\"color:#e8e810;\">%d</strong>月相比于"
                                "<strong style=\"color:#01c5e0;\">2024</strong>年"
                                "<strong style=\"color:#01c5e0;\">12</strong>月，超出了"
                                "<strong style=\"color:#e8e810;\">%d</strong>年，即"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月</p>",
                                nytxyear, nbirmonth, naddyear, ntotalmonth);
        }
        //m_strList.append(strTemp);
        m_strList.append(strTemp);

        if ((v["retirementType"]==0))
        {
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">原</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">60岁</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">退休人员的延迟方式，是每超出</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">4</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月延迟</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月，逐步延迟至</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">63</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">周岁</span></p>");
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            //m_strList.append("");
            m_strList.append("");

            if (ntotalmonth%4 != 0)
            {
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>÷"
                                "<strong style=\"color:#e8e810;\">4</strong>="
                                "<strong style=\"color:#e8e810;\">%d</strong>余"
                                "<strong style=\"color:#e8e810;\">%d</strong>，有余数需凑整，因此会延迟"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月退休</p>",
                                ntotalmonth, ntotalmonth/4, ntotalmonth%4, ntotalmonth/4+1);
                nycmonth = ntotalmonth/4+1;
            }
            else
            {
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>÷"
                                "<strong style=\"color:#e8e810;\">4</strong>="
                                "<strong style=\"color:#e8e810;\">%d</strong>，因此会延迟"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月退休</p>",
                                ntotalmonth, ntotalmonth/4, ntotalmonth/4);
                nycmonth = ntotalmonth/4;
            }
            //m_strList.append(strTemp);
            m_strList.append(strTemp);

            if (nycmonth > 36)
            {
                strTemp.sprintf("<p>由于延迟的月份数，<strong style=\"color:#f4550c;\">超过</strong>了"
                                "<strong style=\"color:#e8e810;\">36</strong>个月"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(3年)</span>，所以最终是延迟"
                                "<strong style=\"color:#e8e810;\">36</strong>个月退休</p>");
                //m_strList.append(strTemp);
                m_strList.append(strTemp);

                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                "<strong style=\"color:#e8e810;\">63</strong>周岁，退休时间是："
                                "<strong style=\"color:#e8e810;\">%d</strong>年"
                                "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                nbiryear+63, nbirmonth);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
            else
            {
                if (nycmonth%12 == 0)
                    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>周岁，退休时间是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>年"
                                    "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                    60+nycmonth/12, nbiryear+60+nycmonth/12, nbirmonth);
                else
                    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>周岁零"
                                    "<strong style=\"color:#e8e810;\">%d</strong>个月，退休时间是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>年"
                                    "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                    60+nycmonth/12, nycmonth%12,
                                    ((nycmonth%12+nbirmonth)>12)?(nbiryear+60+nycmonth/12+1):(nbiryear+60+nycmonth/12),
                                    (((nycmonth%12+nbirmonth))>12)?(nycmonth%12+nbirmonth-12):(nycmonth%12+nbirmonth));
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
        }
        else if ((v["retirementType"]==1))
        {
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">原</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">55岁</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">退休人员的延迟方式，是每超出</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">4</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月延迟</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月，逐步延迟至</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">58</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">周岁</span></p>");
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            //m_strList.append("");
            m_strList.append("");

            if (ntotalmonth%4 != 0)
            {
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>÷"
                                "<strong style=\"color:#e8e810;\">4</strong>="
                                "<strong style=\"color:#e8e810;\">%d</strong>余"
                                "<strong style=\"color:#e8e810;\">%d</strong>，有余数需凑整，因此会延迟"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月退休</p>",
                                ntotalmonth, ntotalmonth/4, ntotalmonth%4, ntotalmonth/4+1);
                nycmonth = ntotalmonth/4+1;
            }
            else
            {
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>÷"
                                "<strong style=\"color:#e8e810;\">4</strong>="
                                "<strong style=\"color:#e8e810;\">%d</strong>，因此会延迟"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月退休</p>",
                                ntotalmonth, ntotalmonth/4, ntotalmonth/4);
                nycmonth = ntotalmonth/4;
            }
            //m_strList.append(strTemp);
            m_strList.append(strTemp);

            if (nycmonth > 36)
            {
                strTemp.sprintf("<p>由于延迟的月份数，<strong style=\"color:#f4550c;\">超过</strong>了"
                                "<strong style=\"color:#e8e810;\">36</strong>个月"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(3年)</span>，所以最终是延迟"
                                "<strong style=\"color:#e8e810;\">36</strong>个月退休</p>");
                //m_strList.append(strTemp);
                m_strList.append(strTemp);

                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                "<strong style=\"color:#e8e810;\">58</strong>周岁，退休时间是："
                                "<strong style=\"color:#e8e810;\">%d</strong>年"
                                "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                nbiryear+58, nbirmonth);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
            else
            {
                if (nycmonth%12 == 0)
                    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>周岁，退休时间是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>年"
                                    "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                    55+nycmonth/12, nbiryear+55+nycmonth/12, nbirmonth);
                else
                    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>周岁零"
                                    "<strong style=\"color:#e8e810;\">%d</strong>个月，退休时间是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>年"
                                    "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                    55+nycmonth/12, nycmonth%12,
                                    ((nycmonth%12+nbirmonth)>12)?(nbiryear+55+nycmonth/12+1):(nbiryear+55+nycmonth/12),
                                    (((nycmonth%12+nbirmonth))>12)?(nycmonth%12+nbirmonth-12):(nycmonth%12+nbirmonth));
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
        }
        else if ((v["retirementType"]==2))
        {
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">原</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">50岁</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">退休人员的延迟方式，是每超出</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">2</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月延迟</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月，逐步延迟至</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">55</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">周岁</span></p>");
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            //m_strList.append("");
            m_strList.append("");

            if (ntotalmonth%2 != 0)
            {
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>÷"
                                "<strong style=\"color:#e8e810;\">2</strong>="
                                "<strong style=\"color:#e8e810;\">%d</strong>余"
                                "<strong style=\"color:#e8e810;\">%d</strong>，有余数需凑整，因此会延迟"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月退休</p>",
                                ntotalmonth, ntotalmonth/2, ntotalmonth%2, ntotalmonth/2+1);
                nycmonth = ntotalmonth/2+1;
            }
            else
            {
                strTemp.sprintf("<p><strong style=\"color:#e8e810;\">%d</strong>÷"
                                "<strong style=\"color:#e8e810;\">2</strong>="
                                "<strong style=\"color:#e8e810;\">%d</strong>，因此会延迟"
                                "<strong style=\"color:#e8e810;\">%d</strong>个月退休</p>",
                                ntotalmonth, ntotalmonth/2, ntotalmonth/2);
                nycmonth = ntotalmonth/2;
            }
            //m_strList.append(strTemp);
            m_strList.append(strTemp);

            if (nycmonth > 60)
            {
                strTemp.sprintf("<p>由于延迟的月份数，<strong style=\"color:#f4550c;\">超过</strong>了"
                                "<strong style=\"color:#e8e810;\">60</strong>个月"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(5年)</span>，所以最终是延迟"
                                "<strong style=\"color:#e8e810;\">60</strong>个月退休</p>");
                //m_strList.append(strTemp);
                m_strList.append(strTemp);

                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                "<strong style=\"color:#e8e810;\">55</strong>周岁，退休时间是："
                                "<strong style=\"color:#e8e810;\">%d</strong>年"
                                "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                nbiryear+55, nbirmonth);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
            else
            {
                if (nycmonth%12 == 0)
                    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>周岁，退休时间是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>年"
                                    "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                    50+nycmonth/12, nbiryear+50+nycmonth/12, nbirmonth);
                else
                    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">最终</strong>法定退休年龄将是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>周岁零"
                                    "<strong style=\"color:#e8e810;\">%d</strong>个月，退休时间是："
                                    "<strong style=\"color:#e8e810;\">%d</strong>年"
                                    "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                                    50+nycmonth/12, nycmonth%12,
                                    ((nycmonth%12+nbirmonth)>12)?(nbiryear+50+nycmonth/12+1):(nbiryear+50+nycmonth/12),
                                    (((nycmonth%12+nbirmonth))>12)?(nycmonth%12+nbirmonth-12):(nycmonth%12+nbirmonth));
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
        }
    }






}

// qyljdlg.cpp::on_pushButton_calc_ylj_clicked
void Pension(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{
map<int,int> m_mapJFYS;

    m_mapJFYS[40] = 233;
    m_mapJFYS[41] = 230;
    m_mapJFYS[42] = 226;
    m_mapJFYS[43] = 223;
    m_mapJFYS[44] = 220;
    m_mapJFYS[45] = 216;
    m_mapJFYS[46] = 212;
    m_mapJFYS[47] = 208;
    m_mapJFYS[48] = 204;
    m_mapJFYS[49] = 199;
    m_mapJFYS[50] = 195;
    m_mapJFYS[51] = 190;
    m_mapJFYS[52] = 185;
    m_mapJFYS[53] = 180;
    m_mapJFYS[54] = 175;
    m_mapJFYS[55] = 170;
    m_mapJFYS[56] = 164;
    m_mapJFYS[57] = 158;
    m_mapJFYS[58] = 152;
    m_mapJFYS[59] = 145;
    m_mapJFYS[60] = 139;
    m_mapJFYS[61] = 132;
    m_mapJFYS[62] = 125;
    m_mapJFYS[63] = 117;
    m_mapJFYS[64] = 109;
    m_mapJFYS[65] = 101;
    m_mapJFYS[66] = 93;
    m_mapJFYS[67] = 84;
    m_mapJFYS[68] = 75;
    m_mapJFYS[69] = 65;
    m_mapJFYS[70] = 56;

    QString strArea = QString::fromUtf8("所填地区");
    if (strArea.isEmpty())
    {
        error = QString::fromUtf8("请选择退休地区");
        return;
    }

    int ncbnx    = int(v["insuredYears"]);     // 参保年限
    double dgrjs = v["contributionBase"]; // 个人缴纳的基数

    int nbiryear  = int(v["birthYear"]);  // 出生年份
    int nbirmonth = int(v["birthMonth"]); // 出生月份
    int year  = DateValue(v["asOfDate"]).year();    // 当前年份
    int month = DateValue(v["asOfDate"]).month();   // 当前月份
    int day   = DateValue(v["asOfDate"]).day();     // 当前天
    if (year==0 || month==0 || day==0)
    {
        QDate qdate = DateValue(v["asOfDate"]);
        year  = qdate.year();
        month = qdate.month();
        day   = qdate.day();
    }
    if (nbiryear > year)
    {
        error = QString::fromUtf8("出生年月应该小于当前日期");
        return;
    }
    if (nbiryear==year && nbirmonth>=month)
    {
        error = QString::fromUtf8("出生年月应该小于当前日期");
        return;
    }

    int nage = year - nbiryear; // 当前年龄
    if (ncbnx >= nage)
    {
        error = QString::fromUtf8("已参保年限，超过了当前年龄，请重新填写");
        return;
    }



    double dlast_year_jfjs = v["localBase"];
    if (dlast_year_jfjs == 0.0)
    {
        error = QString::fromUtf8("未获取到所选地区去年的平均养老金计发基数");
        return;
    }

    // 先计算用户的退休年龄
    int nytxyear = 0;
    if ((v["retirementType"]==0))
        nytxyear = nbiryear + 60;
    else if ((v["retirementType"]==1))
        nytxyear = nbiryear + 55;
    else if ((v["retirementType"]==2))
        nytxyear = nbiryear + 50;

    int nycmonth = 0; // 需要延迟退休多少个月？
    if (nytxyear > 2024)
    {
        int ntotalmonth = (nytxyear-2025)*12 + nbirmonth;
        if ((v["retirementType"]==0) || (v["retirementType"]==1))
        {
            if (ntotalmonth%4 != 0)
                nycmonth = ntotalmonth/4 + 1;
            else
                nycmonth = ntotalmonth/4;

            if (nycmonth > 36)
                nycmonth = 36;
        }
        else
        {
            if (ntotalmonth%2 != 0)
                nycmonth = ntotalmonth/2 + 1;
            else
                nycmonth = ntotalmonth/2;

            if (nycmonth > 60)
                nycmonth = 60;
        }
    }


    m_strList.clear();
    QString strTemp, strValue;

    int ntxyear  = 0;
    int ntxmonth = 0;
    int ntxage   = 0;
    if ((v["retirementType"]==0))
        ntxage = 60;
    else if ((v["retirementType"]==1))
        ntxage = 55;
    else if ((v["retirementType"]==2))
        ntxage = 50;
    if (nycmonth == 0)
    {
        ntxyear  = nbiryear + ntxage;
        ntxmonth = nbirmonth;
        strTemp.sprintf("<p>您今年<strong style=\"color:#e8e810;\">%d</strong>岁，根据最新政策，您不需要延迟退休，将在"
                        "<strong style=\"color:#e8e810;\">%d</strong>岁时退休，退休时间是："
                        "<strong style=\"color:#e8e810;\">%d</strong>年"
                        "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                        nage, ntxage, ntxyear, ntxmonth);
    }
    else
    {
        if (nycmonth%12 != 0)
        {
            ntxyear  = ((nycmonth%12+nbirmonth)>12)?(nbiryear+ntxage+nycmonth/12+1):(nbiryear+ntxage+nycmonth/12);
            ntxmonth = (((nycmonth%12+nbirmonth))>12)?(nycmonth%12+nbirmonth-12):(nycmonth%12+nbirmonth);
            ntxage  += nycmonth/12;
            strTemp.sprintf("<p>您今年<strong style=\"color:#e8e810;\">%d</strong>岁，根据最新政策，您将延迟退休"
                            "<strong style=\"color:#e8e810;\">%d</strong>个月，您将在"
                            "<strong style=\"color:#e8e810;\">%d</strong>岁零"
                            "<strong style=\"color:#e8e810;\">%d</strong>个月时退休，退休时间是："
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                            nage, nycmonth, ntxage, nycmonth%12, ntxyear, ntxmonth);
        }
        else
        {
            ntxyear  = nbiryear+ntxage+nycmonth/12;
            ntxmonth = nbirmonth;
            ntxage  += nycmonth/12;
            strTemp.sprintf("<p>您今年<strong style=\"color:#e8e810;\">%d</strong>岁，根据最新政策，您将延迟退休"
                            "<strong style=\"color:#e8e810;\">%d</strong>个月，您将在"
                            "<strong style=\"color:#e8e810;\">%d</strong>岁时退休，退休时间是："
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月</p>",
                            nage, nycmonth, ntxage, ntxyear, ntxmonth);
        }
    }

    if ((ntxyear<year) || (ntxyear==year&&ntxmonth<=month))
    {
        if (strTemp.isEmpty())
            strTemp.sprintf("<p>您今年<strong style=\"color:#e8e810;\">%d</strong>岁，您在"
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月已经退休，具体的养老金请以实际发放为准，无需进行测算</p>",
                            nage, ntxyear, ntxmonth);
        else
        {
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            strTemp.sprintf("<p>由于您在"
                            "<strong style=\"color:#e8e810;\">%d</strong>年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月已经退休，具体的养老金请以实际发放为准，无需进行测算</p>",
                            ntxyear, ntxmonth);
        }
        //m_strList.append(strTemp);
        m_strList.append(strTemp);



        return;
    }
    else if (ntxyear==year && ntxmonth>month)
    {
        if (strTemp.isEmpty())
            strTemp.sprintf("<p>您今年<strong style=\"color:#e8e810;\">%d</strong>岁，您即将在今年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月退休，具体的养老金请以实际发放为准，无需进行测算</p>",
                            nage, ntxmonth);
        else
        {
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            strTemp.sprintf("<p>由于您即将在今年"
                            "<strong style=\"color:#e8e810;\">%d</strong>月退休，具体的养老金请以实际发放为准，无需进行测算</p>",
                            ntxmonth);
        }
        //m_strList.append(strTemp);
        m_strList.append(strTemp);



        return;
    }
    else
        m_strList.append(strTemp);
        //m_strList.append(strTemp);

    strTemp.sprintf("<p>您所在的“<strong style=\"color:#e8e810;\">");
    strTemp += strArea;
    strTemp += "</strong>”地区，<strong style=\"color:#e8e810;\">";
    strValue.sprintf("%04d</strong>", year-1);
    strTemp += strValue;
    strTemp += "年的平均养老金计发基数"
               "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(可理解为平均工资)</span>为："
               "<strong style=\"color:#e8e810;\">";
    strTemp += GetCutZeroDouble(dlast_year_jfjs);
    strTemp += "</strong> 元</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    //m_strList.append("");
    m_strList.append("");
    strTemp.sprintf("<p>按上述基数每年<strong style=\"color:#e8e810;\">3%</strong>的增长速度估算，预估您退休前一年，“"
                    "<strong style=\"color:#e8e810;\">");
    strTemp += strArea;
    strTemp += "</strong>”地区平均养老金计发基数为：<strong style=\"color:#e8e810;\">";
    double dlast_tx_jfjs = dlast_year_jfjs;
    for (int i=0; i<ntxyear-year; ++i)
    {
        dlast_tx_jfjs *= 1.03;
    }
    strTemp += GetCutZeroDouble(dlast_tx_jfjs);
    strTemp += "</strong> 元</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    strTemp.sprintf("<p>您今年社保缴费基数为：<strong style=\"color:#e8e810;\">");
    strTemp += GetCutZeroDouble(dgrjs);
    strTemp += "</strong>元，除以<strong style=\"color:#e8e810;\">";
    strValue.sprintf("%04d", year-1);
    strTemp += strValue;
    strTemp += "</strong>年该地区平均养老金计发基数，估算出平均缴费指数为：<strong style=\"color:#e8e810;\">";
    strTemp += GetCutZeroDouble(dgrjs/dlast_year_jfjs);
    strTemp += "</strong></p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    int ntotal_ylj_nx = ncbnx;
    ntotal_ylj_nx += (ntxyear-year);
    strTemp.sprintf("<p>您总共缴纳养老金的年数为：<strong style=\"color:#e8e810;\">%d</strong> 年</p>", ntotal_ylj_nx);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    double djcylj = (dlast_tx_jfjs+dlast_tx_jfjs*dgrjs/dlast_year_jfjs)*0.5*ntotal_ylj_nx*0.01;
    strTemp.sprintf("<p>由以上数据推算出，<strong style=\"color:#01c5e0;\">基础养老金</strong>为：<strong style=\"color:#e3dfdc;\">");
    strTemp += GetCutZeroDouble(djcylj);
    strTemp += "</strong> 元</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">"
                    "基础养老金=(本人退休年度的上年度当地在岗职工月平均工资+本人指数化月平均缴费工资)÷2×缴费年限×1%</span></p>");
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">"
                    "本人指数化月平均缴费工资=本人退休年度的上年度当地在岗职工月平均工资×本人平均缴费指数</span></p>");
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    //m_strList.append("");
    m_strList.append("");
    strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">个人账户养老金</strong>的计算涉及到个人账户储存额，"
                    "该值是个人"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(不含单位缴纳)</span>"
                    "累计缴纳的养老保险总额"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(还包含每年产生的利息)</span></p>");
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    int njfys = 0;
    map<int, int>::iterator itmap = m_mapJFYS.find(ntxage);
    if (itmap != m_mapJFYS.end())
        njfys = itmap->second;
    else
        njfys = 139;
    double dgrzhylj = dlast_tx_jfjs*0.08*ntotal_ylj_nx*12/njfys*0.87; // 最后打了一个87折
    strTemp.sprintf("<p>经过大数据测算，<strong style=\"color:#01c5e0;\">个人账户养老金</strong>为："
                    "<strong style=\"color:#e3dfdc;\">");
    strTemp += GetCutZeroDouble(dgrzhylj);
    strTemp += "</strong> 元</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">"
                    "个人账户养老金=个人账户储存额÷计发月数，</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%d</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">岁退休的计发月数是</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%d</span></p>",
                    ntxage, njfys);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    //m_strList.append("");
    m_strList.append("");
    strTemp.sprintf("<p>退休时个人每月能领取的养老金"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(养老金=基础养老金+个人账户养老金)</span>"
                    "总额为：<strong style=\"color:#e3dfdc;\"> ");
    strTemp += GetCutZeroDouble(djcylj);
    strTemp += " </strong>+<strong style=\"color:#e3dfdc;\"> ";
    strTemp += GetCutZeroDouble(dgrzhylj);
    strTemp += " </strong> = <strong style=\"color:#ef63fc;\"> ";
    strTemp += GetCutZeroDouble(djcylj + dgrzhylj);
    strTemp += " </strong> 元/月</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);














    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">以上数据经过大数据测算得出，与实际发放情况可能存在一定误差，"
                    "误差范围在“±1000元”左右</span></p>");
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">另注意，如果社保中途存在断缴，或缴费基数有突然大幅波动，"
                    "都会影响最终的养老金，与上述计算结果的误差将有可能扩大</span></p>");
    //m_strList.append(strTemp);
    m_strList.append(strTemp);






}

// qmfdlg.cpp::on_pushButton_calc_clicked
void PropertySale(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    QDateTime curDateTime = QDateTime(DateValue(v["asOfDate"]));
    QDateTime curGFTime   = QDateTime(DateValue(v["purchaseDate"]));
    if (curGFTime > curDateTime)
    {
        error = QString::fromUtf8("个人购房时间，应该早于当前时间");
        return;
    }
    QString strCurrentDate;
    strCurrentDate.sprintf("%04d%02d%02d", curDateTime.date().year(), curDateTime.date().month(), curDateTime.date().day());
    QString str2YearBefore = GetXYearBefore(strCurrentDate, 2);
    QString strGFSJ;
    strGFSJ.sprintf("%04d%02d%02d", curGFTime.date().year(), curGFTime.date().month(), curGFTime.date().day());
    bool bGfSJOver2year = true;
    if (strGFSJ < str2YearBefore)
        bGfSJOver2year = true;
    else
        bGfSJOver2year = false;

    QString str5YearBefore = GetXYearBefore(strCurrentDate, 5);
    bool bGfsjOver5year = true;
    if (strGFSJ < str5YearBefore)
        bGfsjOver5year = true;
    else
        bGfsjOver5year = false;

    double dmcjg = v["salePrice"];
    if (dmcjg == 0.0)
    {
        error = QString::fromUtf8("请输入卖给公司的价格");
        return;
    }

    double dyj = v["originalPrice"];
    if ((v["propertyType"]==1)/* && bGfSJOver2year*/) // 非住宅满2年的，一定要输入原价；26年新政策，不管几年，都要提供原价证明
    {
        if (int(v["priceProof"]) == 2)
        {
            error = QString::fromUtf8("非住宅需能提供有效的“房屋原价证明方式”");
            return;
        }

        if (dyj == 0.0)
        {
            if (int(v["priceProof"]) == 0)
            {
                error = QString::fromUtf8("非住宅请输入购房发票上的房屋总价");
                return;
            }

            if (int(v["priceProof"]) == 1)
            {
                error = QString::fromUtf8("非住宅请输入机构评定的房屋总价");
                return;
            }
        }
    }

    double dhdsl = v["assessedRate"];
    if ((v["propertyType"]==1) && int(v["priceProof"])==2)
    {
        if (dhdsl == 0.0)
        {
            error = QString::fromUtf8("非住宅无法提供房屋原价证明方式的，需要输入核定税率");
            return;
        }
    }

    double dzzs   = 0.0; // 增值税
    double dfjs   = 0.0; // 附加税
    int nfjssl    = 0;
    double dyhs   = 0.0; // 印花税
    double dtdzzs = 0.0; // 土地增值税
    double dgs    = 0.0; // 个税

    QString strZZS, strGS;
    /*if (ui->checkBox_dq->isChecked()) // 北上广深等地区
    {
        if (!bGfSJOver2year) // 不满2年的
        {
            dzzs = dmcjg/1.05 * 0.05;
            if (dmcjg-dzzs <= 100000.0f)
            {
                switch (int(v["region"]))
                {
                case 0:
                    dfjs   = dzzs * 0.07 * g_dFJS_YHBL;
                    nfjssl = 7;
                    break;
                case 1:
                    dfjs   = dzzs * 0.05 * g_dFJS_YHBL;
                    nfjssl = 5;
                    break;
                case 2:
                    dfjs   = dzzs * 0.01 * g_dFJS_YHBL;
                    nfjssl = 1;
                    break;
                }
            }
            else
            {
                switch (int(v["region"]))
                {
                case 0:
                    dfjs   = dzzs * 0.12 * g_dFJS_YHBL;
                    nfjssl = 12;
                    break;
                case 1:
                    dfjs   = dzzs * 0.1 * g_dFJS_YHBL;
                    nfjssl = 10;
                    break;
                case 2:
                    dfjs   = dzzs * 0.06 * g_dFJS_YHBL;
                    nfjssl = 6;
                    break;
                }
            }

            strZZS = "北上广深购房</span>"
                     "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不满2年</span>"
                     "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的，按</span>"
                     "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5%全额</span>"
                     "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算";
        }
        else // 满2年了
        {
            if ((v["propertyType"]==1)) // 非普通住宅，按差额的5%计算
            {
                dzzs = (dmcjg-dyj)/1.05 * 0.05;
                if (dzzs < 0.0)
                    dzzs = 0.0;
                if (dmcjg-dyj-dzzs <= 100000.0f)
                {
                    switch (int(v["region"]))
                    {
                    case 0:
                        dfjs   = dzzs * 0.07 * g_dFJS_YHBL;
                        nfjssl = 7;
                        break;
                    case 1:
                        dfjs   = dzzs * 0.05 * g_dFJS_YHBL;
                        nfjssl = 5;
                        break;
                    case 2:
                        dfjs   = dzzs * 0.01 * g_dFJS_YHBL;
                        nfjssl = 1;
                        break;
                    }
                }
                else
                {
                    switch (int(v["region"]))
                    {
                    case 0:
                        dfjs   = dzzs * 0.12 * g_dFJS_YHBL;
                        nfjssl = 12;
                        break;
                    case 1:
                        dfjs   = dzzs * 0.1 * g_dFJS_YHBL;
                        nfjssl = 10;
                        break;
                    case 2:
                        dfjs   = dzzs * 0.06 * g_dFJS_YHBL;
                        nfjssl = 6;
                        break;
                    }
                }
                strZZS = "北上广深购房时间</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">满2年</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的非普通住宅，按</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5%差额</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算，即按卖价减买价的5%征收";
            }
            else
                strZZS = "北上广深购房时间</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">满2年</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的普通住宅，增值税</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">";
        }
    }
    else
    {*/
        if (!bGfSJOver2year) // 不满2年的
        {
            if ((v["propertyType"]==0))
                dzzs = dmcjg/1.03 * 0.03;
            else
                dzzs = (dmcjg-dyj)/1.03 * 0.03;

            //dzzs = dmcjg/1.05 * 0.05;
            if (dmcjg-dzzs <= 100000.0f)
            {
                switch (int(v["region"]))
                {
                case 0:
                    dfjs   = dzzs * 0.07 * g_dFJS_YHBL;
                    nfjssl = 7;
                    break;
                case 1:
                    dfjs   = dzzs * 0.05 * g_dFJS_YHBL;
                    nfjssl = 5;
                    break;
                case 2:
                    dfjs   = dzzs * 0.01 * g_dFJS_YHBL;
                    nfjssl = 1;
                    break;
                }
            }
            else
            {
                switch (int(v["region"]))
                {
                case 0:
                    dfjs   = dzzs * 0.12 * g_dFJS_YHBL;
                    nfjssl = 12;
                    break;
                case 1:
                    dfjs   = dzzs * 0.1 * g_dFJS_YHBL;
                    nfjssl = 10;
                    break;
                case 2:
                    dfjs   = dzzs * 0.06 * g_dFJS_YHBL;
                    nfjssl = 6;
                    break;
                }
            }

            if ((v["propertyType"]==0))
                strZZS = "购房时间</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">不满2年</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的，增值税按</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">3%全额</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算";
            else
                strZZS = "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">增值税按</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">3%差额</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算";
        }
        else
        {
            if ((v["propertyType"]==0))
                strZZS = "购房时间</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">满2年</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的，增值税</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">";
            else
            {
                dzzs = (dmcjg-dyj)/1.03 * 0.03;
                if (dmcjg-dzzs <= 100000.0f)
                {
                    switch (int(v["region"]))
                    {
                    case 0:
                        dfjs   = dzzs * 0.07 * g_dFJS_YHBL;
                        nfjssl = 7;
                        break;
                    case 1:
                        dfjs   = dzzs * 0.05 * g_dFJS_YHBL;
                        nfjssl = 5;
                        break;
                    case 2:
                        dfjs   = dzzs * 0.01 * g_dFJS_YHBL;
                        nfjssl = 1;
                        break;
                    }
                }
                else
                {
                    switch (int(v["region"]))
                    {
                    case 0:
                        dfjs   = dzzs * 0.12 * g_dFJS_YHBL;
                        nfjssl = 12;
                        break;
                    case 1:
                        dfjs   = dzzs * 0.1 * g_dFJS_YHBL;
                        nfjssl = 10;
                        break;
                    case 2:
                        dfjs   = dzzs * 0.06 * g_dFJS_YHBL;
                        nfjssl = 6;
                        break;
                    }
                }

                strZZS = "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">增值税按</span>"
                         "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">3%差额</span>"
                         "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计算";
            }
        }
    //}

    double dqs     = v["deedTax"];
    int nzzlsl     = 0;
    int nkcsl      = 0;
    double dkcxmje = 0.0;
    double dzze    = 0.0;

    if ((v["propertyType"]==1)) // 非普通住宅还需要计算土地增值税和印花税
    {
        dyhs = dmcjg * 0.0005 * 0.5; // 现在都要计算印花税

        if (int(v["priceProof"]) == 2) // 按核定的方式，计算土地增值税
            dtdzzs = dmcjg * dhdsl / 100.0;
        else // 查账征收的方式
        {
            if (int(v["priceProof"]) == 0) // 取得了发票的情况
            {
                for (int i=0; i<curDateTime.date().year()-curGFTime.date().year(); ++i)
                {
                    if (dkcxmje == 0.0)
                        dkcxmje = dyj * 1.05;
                    else
                        dkcxmje *= 1.05;
                }

                dkcxmje += dqs;
            }
            else
                dkcxmje = dyj;

            dkcxmje += (dzzs + dfjs + dyhs);

            double dzzl = 0.0;
            dzze = dmcjg - dkcxmje;
            if (dzze > 0.0)
            {
                dzzl = dzze / dkcxmje;
                if (dzzl <= 0.5)
                {
                    dtdzzs = dzze * 0.3;
                    nzzlsl = 30;
                }
                else if (dzzl <= 1.0)
                {
                    dtdzzs = dzze * 0.4 - dkcxmje*0.05;
                    nzzlsl = 40;
                    nkcsl  = 5;
                }
                else if (dzzl <= 2.0)
                {
                    dtdzzs = dzze * 0.5 - dkcxmje*0.15;
                    nzzlsl = 50;
                    nkcsl  = 15;
                }
                else
                {
                    dtdzzs = dzze * 0.6 - dkcxmje*0.35;
                    nzzlsl = 60;
                    nkcsl  = 35;
                }
            }
        }
    }

    if (bGfsjOver5year && (v["onlyHome"]==1)) // 个人名下唯一住房满5年，免个人所得税
        dgs = 0.0;
    else
    {
        if (int(v["priceProof"]) == 2) // 没有房屋原价
            dgs = dmcjg * 0.01;
        else
        {
            if (dmcjg-dyj-dzzs-dfjs-dyhs-dtdzzs > 0.0)
                dgs = (dmcjg-dyj-dzzs-dfjs-dyhs-dtdzzs) * 0.2;
        }
    }


    m_strList.clear();

    QString strTemp;
    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%s)</span></p>",
                    dzzs, strZZS.toUtf8().constData());
    m_strList.append(strTemp);

    if (dfjs > 0.0)
        strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=增值税%.2f×%d\%÷2”</span></p>",
                        dfjs, dzzs, nfjssl);

    else
        strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">0.00</strong> 元</p>");
    m_strList.append(strTemp);

    if (dyhs > 0.0)
    {
        strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=卖出价格%.2f×0.5‰÷2”</span></p>",
                        dyhs, dmcjg);
    }
    else
        strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">0.00</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(个人出售住宅，</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">印花税)</span></p>");
    m_strList.append(strTemp);

    if ((v["propertyType"]==1))
    {
        if (dtdzzs > 0.0)
        {
            if (int(v["priceProof"]) == 2)
            {
                strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=卖出价格%.2f×%.2f\%”</span></p>",
                                dtdzzs, dmcjg, dhdsl);
                m_strList.append(strTemp);
            }
            else if (int(v["priceProof"]) == 0) // 有购房发票
            {
                if (nkcsl == 0)
                {
                    strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%.2f×30%”</span></p>",
                                    dtdzzs, dzze);
                    m_strList.append(strTemp);
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                    "以上：</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> = 卖出价格 - (购房发票原价按年份每年加计5%+契税+增值税+附加税+印花税)</span></p>");
                    m_strList.append(strTemp);
                }
                else
                {
                    strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%.2f×%d\%-</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">扣除项目金额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%.2f×%d\%”</span></p>",
                                    dtdzzs, dzze, nzzlsl, dkcxmje, nkcsl);
                    m_strList.append(strTemp);
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                    "以上：</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">扣除项目金额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">=购房发票原价按年份每年加计5%+契税+增值税+附加税+印花税，</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">=卖出价格-扣除项目金额</span></p>");
                    m_strList.append(strTemp);
                }
            }
            else // 只有评估价格
            {
                if (nkcsl == 0)
                {
                    strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%.2f×30%”</span></p>",
                                    dtdzzs, dzze);
                    m_strList.append(strTemp);
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                    "以上：</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> = 卖出价格 - (评估价格+增值税+附加税+印花税)</span></p>");
                    m_strList.append(strTemp);
                }
                else
                {
                    strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%.2f×%d\%-</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">扣除项目金额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%.2f×%d\%”</span></p>",
                                    dtdzzs, dzze, nzzlsl, dkcxmje, nkcsl);
                    m_strList.append(strTemp);
                    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                    "以上：</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">扣除项目金额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">=评估价格+增值税+附加税+印花税，</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">=卖出价格-扣除项目金额</span></p>");
                    m_strList.append(strTemp);
                }
            }
        }
        else
        {
            strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">0.00</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">≤0，无土地增值税”</span></p>");
            m_strList.append(strTemp);
            if (int(v["priceProof"]) == 0) // 有购房发票
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "以上：</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> = 卖出价格 - (购房发票原价按年份每年加计5%+契税+增值税+附加税+印花税)</span></p>");
                m_strList.append(strTemp);
            }
            else if (int(v["priceProof"]) == 1) // 只有评估价格
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                                "以上：</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">增值额</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> = 卖出价格 - (评估价格+增值税+附加税+印花税)</span></p>");
                m_strList.append(strTemp);
            }
        }
    }
    else
    {
        strTemp.sprintf("<p>缴土地增值税：<strong style=\"color:#e8e810;\">0.00</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(个人出售住宅，</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">土地增值税)</span></p>");
        m_strList.append(strTemp);
    }

    if (dgs == 0.0)
    {
        if (bGfsjOver5year && (v["onlyHome"]==1))
            strTemp.sprintf("<p>缴个人所得税：<strong style=\"color:#e8e810;\">0.00</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(个人名下</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">满5年</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">唯一</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">住房，免征个税)</span></p>");
        else
            strTemp.sprintf("<p>缴个人所得税：<strong style=\"color:#e8e810;\">0.00</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(卖出价格-房屋原价-各项税费</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">≤0</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，所以个税为0)</span></p>");
    }
    else
    {
        if (int(v["priceProof"]) == 2) // 没有房屋原价
            strTemp.sprintf("<p>缴个人所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(按卖出价格的</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1%</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">征收)</span></p>", dgs);
        else
            strTemp.sprintf("<p>缴个人所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(卖出价格-原价-增值税-附加税-印花税-土地增值税)×20%”</span></p>", dgs);
    }
    m_strList.append(strTemp);

    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                    "综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，"
                    "税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(不考虑买房时的投入)</span></p>",
                    dzzs+dfjs+dyhs+dtdzzs+dgs, (dzzs+dfjs+dyhs+dtdzzs+dgs)/dmcjg*100.0, dmcjg-(dzzs+dfjs+dyhs+dtdzzs+dgs));
    m_strList.append(strTemp);

    //m_strList.append("");
    m_strList.append("");

    strTemp.sprintf("<p>公司方面购买房产后，需<strong style=\"color:#01c5e0;\">每年</strong>"
                    "缴纳<strong style=\"color:#e8e810;\">房产税</strong>和<strong style=\"color:#e8e810;\">城镇土地使用税</strong></p>");
    m_strList.append(strTemp);
    strTemp.sprintf("<p>如果房产是<strong style=\"color:#01c5e0;\">自用</strong>，房产税采取"
                    "<strong style=\"color:#e8e810;\">从价计征</strong>的模式；如果是对外"
                    "<strong style=\"color:#01c5e0;\">出租</strong>，则采取"
                    "<strong style=\"color:#e8e810;\">从租计征</strong>的模式</p>");
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">1）</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">从价计征</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：年房产税=购进价格×(1-扣除率)×1.2%，扣除率在10%~30%之间，不同地区存在差异</span></p>");
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">2）</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">从租计征</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：年房产税=年租金×12%</span></p>");
    m_strList.append(strTemp);
    strTemp.sprintf("<p>年城镇土地使用税=实际占地面积×每平米城镇土地使用税税额标准 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(该标准在0.6元~30元/㎡，不同地区存在差异)</span></p>");
    m_strList.append(strTemp);












































































































}

// qzxchdlg.cpp::on_pushButton_calc_clicked
void SalaryRaise(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    int nMonth  = int(v["raiseMonth"]);       // 从几月份开始涨工资
    double dzx  = v["raise"];  // 涨薪月工资
    double dygz = v["salary"];    // 月工资，原来的
    double dnzj = v["bonus"];    // 年终奖
    double dsb  = v["social"];     // 社保
    double dgjj = v["fund"];    // 公积金
    double dckx = v["special"]; // 扣除项
    if (dzx == 0.0)
    {
        error = QString::fromUtf8("请输入计划每月涨薪额度");
        return;
    }
    if (dygz == 0.0)
    {
        error = QString::fromUtf8("请输入涨薪前的月工资");
        return;
    }
    if (dnzj == 0.0)
    {
        error = QString::fromUtf8("请输入年终奖发放金额");
        return;
    }

    if (dygz < dsb+dgjj)
    {
        error = QString::fromUtf8("涨薪前工资收入不足以负担社保和公积金");
        return;
    }

    bool bdljs      = true;
    double dOptzx   = 0.0; // 最优涨薪多少
    double dOptnzj  = 0.0; // 最优年终奖
    double dOptgs   = 0.0; // 最优个税
    double dOptsfl  = 0.0; // 最优税负率
    double dOptshsr = 0.0; // 最优税后收入
    double dAllCKX  = 60000.0 + dsb*12.0 + dgjj*12.0 + dckx*12.0;
    double dOldgs   = 0.0;
    if (dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj <= dAllCKX+36000.0) // 总收入比总扣除项还要少，应该采取合并计税，注意在36000.0以内都可以合并计税
    {
        bdljs    = false;
        dOptzx   = dzx;
        dOptnzj  = dnzj;
        if (dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj <= dAllCKX)
        {
            dOptgs  = 0.0;
            dOptsfl = 0.0;
        }
        else
        {
            dOptgs  = (dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj - dAllCKX) * 0.03;
            dOptsfl = dOptgs / (dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj) * 100.0;
        }
        dOptshsr = dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj - dsb*12.0 - dgjj*12.0 - dOptgs;
    }
    else // 应该采取独立计税
    {
        bdljs = true;

        if (dOldgs == 0.0) // 涨薪值有变化，计算原来的个税是多少
        {
            double dgzynssde  = dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) - dAllCKX; // 工资部分应纳税所得额，这里不可能为负数
            double dnzjynssde = dnzj;         // 年终奖应纳税所得额，不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            dOldgs = dyjOptgs;
        }

        double dzxtemp = 0.0;    // 涨薪从0开始
        double dMings  = dOldgs; // 最少的个税，从原来的值开始

        for (double candidate : TaxSearch::salaries(0, dzx+dnzj/(13-nMonth), dygz*12-dAllCKX, dzx*(13-nMonth)+dnzj, 13-nMonth))
        {
            dzxtemp = candidate;

            double dgzynssde  = dygz*(nMonth-1) + (dygz+dzxtemp)*(13-nMonth) - dAllCKX; // 工资部分应纳税所得额，注意有可能出现负数
            double dnzjynssde = dzx*(13-nMonth)+dnzj - dzxtemp*(13-nMonth);             // 年终奖应纳税所得额，不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            if (dyjOptgs < dMings)
            {
                dMings = dyjOptgs;
                dOptzx = dzxtemp;
                bdljs  = !bhbjsTemp;
            }

        }

        if (dMings == dOldgs) // 还是按原来的模式
        {
            dOptzx  = dzx;
            dOptnzj = dnzj;
        }
        else
            dOptnzj  = dzx*(13-nMonth)+dnzj - dOptzx*(13-nMonth);

        dOptgs   = dMings;
        dOptsfl  = dOptgs/(dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj) * 100.0;
        dOptshsr = dygz*(nMonth-1) + (dygz+dzx)*(12-nMonth+1) + dnzj - (dsb+dgjj)*12.0 - dOptgs;
    }


    m_strList.clear();
    QString strTemp;
    if (dOptzx == dzx)
    {
        strTemp.sprintf("<p>按原有模式发放，<strong style=\"color:#e8e810;\">无需做出调整</strong></p>");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>年终奖计税方式：<strong style=\"color:#01c5e0;\">%s</strong></p>", bdljs?"单独计税":"合并计税");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptgs);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dOptsfl);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dOptshsr);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        m_strList.append("结果(注意税后年收入是扣掉社保/公积金/个税后到手的部分)：");
    }
    else
    {
        if (dOptzx == 0.0)
            strTemp = "<p>建议不涨薪，而是采取<strong style=\"color:#f4550c;\">提高</strong>年终奖发放额度的方式</p>";
        else
            strTemp.sprintf("<p>建议每月涨薪：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptzx);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>年终奖计税方式：<strong style=\"color:#01c5e0;\">%s</strong></p>", bdljs?"单独计税":"合并计税");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>建议年终奖发放金额：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptnzj);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptgs);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dOptsfl);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dOptshsr);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        m_strList.append("结果(注意税后年收入是扣掉社保/公积金/个税后到手的部分)：");
        double djs = dOldgs-dOptgs;
        if (djs > 0.0)
        {
            strTemp.sprintf("<p>相比于上述条件中的原方案节省【<strong style=\"color:#f4550c;\">%.2f元</strong>】个税</p>", djs);
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
        }
    }






}

// qlzbcjdlg.cpp::on_pushButton_calc_clicked
void Severance(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    QString strTemp, strValue;
    if ((v["departure"]==0) || (v["departure"]==3) || (v["departure"]==4))
    {

        m_strList.clear();

        strTemp = "<p>当前模式下，<strong style=\"color:#e8e810;\">无需支付</strong>补偿金</p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);





        return;
    }
    else if ((v["departure"]==1) || (v["departure"]==2) || (v["departure"]==6)) // 补偿N的情况
    {
        QString strArea = QString::fromUtf8("所填地区");
        if (strArea.isEmpty())
        {
            error = QString::fromUtf8("请选择所在的地区");
            return;
        }

        double dspgz = v["localAverage"];
        if (dspgz == 0.0)
        {
            error = QString::fromUtf8("未获取到所在地区的社平工资数据，暂无法测算");
            return;
        }

        double davegz = v["averageSalary"];
        if (davegz == 0.0)
        {
            error = QString::fromUtf8("请输入该员工过去12个月的平均月工资");
            return;
        }

        QDate daterzrq = DateValue(v["employmentDate"]);
        QDate date = DateValue(v["asOfDate"]);
        QString strStart, strEnd;
        strStart.sprintf("%04d-%02d-%02d", daterzrq.year(), daterzrq.month(), daterzrq.day());
        strEnd.sprintf("%04d-%02d-%02d", date.year(), date.month(), date.day());
        if (strStart >= strEnd)
        {
            error = QString::fromUtf8("入职日期应该早于当前日期");
            return;
        }

        int nYear       = 0;
        int nLeftStatus = 0;
        GetNBetween(strStart, strEnd, nYear, nLeftStatus);

        double dN = 0.0;

        m_strList.clear();

        if (nYear >= 12)
        {
            strTemp.sprintf("<p>入职日期距今已超<strong style=\"color:#e8e810;font-size:20px;\"> 12 </strong>"
                            "年，按规定补偿年限最高不超过12年，即此时最高补偿 <strong style=\"color:#e8e810;font-size:20px;\"> 12个月 </strong>的工资</p>");
            dN = 12;
        }
        else
        {
            switch (nLeftStatus)
            {
            case 0: // 刚好整年
                if (nYear > 0)
                {
                    strTemp.sprintf("<p>入职日期距今<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>年，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>个月的补偿金</p>", nYear, nYear);
                    dN = nYear;
                }
                else
                {
                    strTemp.sprintf("<p>入职日期过短</p>");
                    //m_strList.append(strTemp);
                    m_strList.append(strTemp);





                    return;
                }
                break;
            case 1: // 多了小半年
                if (nYear > 0)
                {
                    strTemp.sprintf("<p>入职日期距今达<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>年，另余下的月份不足半年，按半个月计算，总计需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> %d.5 </strong>个月的补偿金</p>", nYear, nYear);
                    dN = nYear + 0.5;
                }
                else
                {
                    strTemp.sprintf("<p>入职日期距今不足半年，按半个月计算，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> 半个月 </strong>的补偿金</p>");
                    dN = 0.5;
                }
                break;
            case 2: // 多了大半年
                if (nYear > 0)
                {
                    strTemp.sprintf("<p>入职日期距今达<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>年，另余下的月份超过半年，还得再按1个月计算，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>个月的补偿金</p>", nYear, nYear+1);
                    dN = nYear + 1;
                }
                else
                {
                    strTemp.sprintf("<p>入职日期距今超过半年不足1年，按1个月计算，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> 1个月 </strong>的补偿金</p>");
                    dN = 1.0;
                }
                break;
            }
        }
        //m_strList.append(strTemp);
        m_strList.append(strTemp);

        if (davegz > dspgz/4) // 平均月工资超过了当地社会平均的3倍
        {
            strTemp.sprintf("<p>平均月工资 <strong style=\"color:#e8e810;font-size:20px;\">%.2f</strong>"
                            "， 超过了当地社平月工资的3倍：<strong style=\"color:#e8e810;font-size:20px;\">%.2f</strong>"
                            "，计算补偿金将以 <strong style=\"color:#f4550c;font-size:20px;\">%.2f</strong> 为准</p>", davegz, dspgz/4, dspgz/4);
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            davegz = dspgz / 4;
        }

        double dbcj = dN * davegz;
        strValue.sprintf("%.2f", dbcj);
        CutDoubleStringTailZero(strValue);
        strTemp = "<p>即支付补偿金：<strong style=\"color:#e8e810;font-size:20px;\">" + strValue + " </strong>元</p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);

        //m_strList.append("");
        m_strList.append("");
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                  "注意：如果员工同意接受更低的补偿金，可以按协商结果的更低金额发放；如果员工要求高于此标准，可以不考虑员工要求，直接按法律规定发放 </span>"
                        "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元即可；"
                        "如果公司同意给员工支付更高标准的补偿金也是可以的，</span><strong style=\"color:#e8e810;font-size:16px;\">", dbcj);
        strTemp += strArea;
        strTemp += " </strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">地区补偿金发放在 </span>"
                   "<strong style=\"color:#e8e810;font-size:16px;\">";
        strValue.sprintf("%.2f", dspgz*3);
        CutDoubleStringTailZero(strValue);
        strTemp += strValue;
        strTemp += "</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元以内可以</span>"
                   "<strong style=\"color:#f4550c;font-size:16px;\">免个税</strong></p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }
    else // 补偿N+1的情况
    {
        QString strArea = QString::fromUtf8("所填地区");
        if (strArea.isEmpty())
        {
            error = QString::fromUtf8("请选择所在的地区");
            return;
        }

        double dspgz = v["localAverage"];
        if (dspgz == 0.0)
        {
            error = QString::fromUtf8("未获取到所在地区的社平工资数据，暂无法测算");
            return;
        }

        double davegz = v["averageSalary"];
        if (davegz == 0.0)
        {
            error = QString::fromUtf8("请输入该员工过去12个月的平均月工资");
            return;
        }

        double dlastgz = v["lastSalary"];
        if (dlastgz == 0.0)
        {
            error = QString::fromUtf8("请输入该员工上个月的工资");
            return;
        }

        QDate daterzrq = DateValue(v["employmentDate"]);
        QDate date = DateValue(v["asOfDate"]);
        QString strStart, strEnd;
        strStart.sprintf("%04d-%02d-%02d", daterzrq.year(), daterzrq.month(), daterzrq.day());
        strEnd.sprintf("%04d-%02d-%02d", date.year(), date.month(), date.day());
        if (strStart >= strEnd)
        {
            error = QString::fromUtf8("入职日期应该早于当前日期");
            return;
        }

        int nYear       = 0;
        int nLeftStatus = 0;
        GetNBetween(strStart, strEnd, nYear, nLeftStatus);

        double dN = 0.0;

        m_strList.clear();

        if (nYear >= 12)
        {
            strTemp.sprintf("<p>入职日期距今已超<strong style=\"color:#e8e810;font-size:20px;\"> 12 </strong>"
                            "年，按规定补偿年限最高不超过12年，即此时最高补偿 <strong style=\"color:#e8e810;font-size:20px;\"> 12+1个月 </strong>的工资</p>");
            dN = 12;
        }
        else
        {
            switch (nLeftStatus)
            {
            case 0: // 刚好整年
                if (nYear > 0)
                {
                    strTemp.sprintf("<p>入职日期距今<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>年，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> %d+1 </strong>的补偿金</p>", nYear, nYear);
                    dN = nYear;
                }
                else
                {
                    strTemp.sprintf("<p>入职日期过短</p>");
                    //m_strList.append(strTemp);
                    m_strList.append(strTemp);





                    return;
                }
                break;
            case 1: // 多了小半年
                if (nYear > 0)
                {
                    strTemp.sprintf("<p>入职日期距今达<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>年，另余下的月份不足半年，按半个月计算，总计需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> %d.5+1 </strong>的补偿金</p>", nYear, nYear);
                    dN = nYear + 0.5;
                }
                else
                {
                    strTemp.sprintf("<p>入职日期距今不足半年，按半个月计算，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> 半个月+1 </strong>的补偿金</p>");
                    dN = 0.5;
                }
                break;
            case 2: // 多了大半年
                if (nYear > 0)
                {
                    strTemp.sprintf("<p>入职日期距今达<strong style=\"color:#e8e810;font-size:20px;\"> %d </strong>年，另余下的月份超过半年，还得再按1个月计算，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> %d+1 </strong>的补偿金</p>", nYear, nYear+1);
                    dN = nYear + 1;
                }
                else
                {
                    strTemp.sprintf("<p>入职日期距今超过半年不足1年，按1个月计算，需要支付"
                                    "<strong style=\"color:#e8e810;font-size:20px;\"> 1+1 </strong>的补偿金</p>");
                    dN = 1.0;
                }
                break;
            }
        }
        //m_strList.append(strTemp);
        m_strList.append(strTemp);

        if (davegz > dspgz/4) // 平均月工资超过了当地社会平均的3倍
        {
            strTemp.sprintf("<p>平均月工资 <strong style=\"color:#e8e810;font-size:20px;\">%.2f</strong>"
                            "， 超过了当地社平月工资的3倍：<strong style=\"color:#e8e810;font-size:20px;\">%.2f</strong>"
                            "，计算补偿金将以 <strong style=\"color:#f4550c;font-size:20px;\">%.2f</strong> 为准</p>", davegz, dspgz/4, dspgz/4);
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
            davegz = dspgz / 4;
        }

        double dbcj = dN * davegz + dlastgz;
        strValue.sprintf("%.2f", dbcj);
        CutDoubleStringTailZero(strValue);
        strTemp = "<p>即支付补偿金：<strong style=\"color:#e8e810;font-size:20px;\">" + strValue + " </strong>元";
        strTemp += " <span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(如果提前30天通知员工，支付补偿金是：</span><strong style=\"color:#e8e810;font-size:18px;\">";
        dbcj = dN * davegz;
        strValue.sprintf("%.2f", dbcj);
        CutDoubleStringTailZero(strValue);
        strTemp += strValue;
        strTemp += "</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元)</span></p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);

        //m_strList.append("");
        m_strList.append("");
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                  "注意：如果员工同意接受更低的补偿金，可以按协商结果的更低金额发放；如果员工要求高于此标准，可以不考虑员工要求，直接按法律规定发放 </span>"
                        "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元即可；"
                        "如果公司同意给员工支付更高标准的补偿金也是可以的，</span><strong style=\"color:#e8e810;font-size:16px;\">", dN * davegz + dlastgz);
        strTemp += strArea;
        strTemp += " </strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">地区补偿金发放在 </span>"
                   "<strong style=\"color:#e8e810;font-size:16px;\">";
        strValue.sprintf("%.2f", dspgz*3);
        CutDoubleStringTailZero(strValue);
        strTemp += strValue;
        strTemp += "</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元以内可以</span>"
                   "<strong style=\"color:#f4550c;font-size:16px;\">免个税</strong></p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }






}

// qnzjchdlg.cpp::on_pushButton_calc_clicked
void BonusPlanning(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{
double m_dZDGZ=v["minimumSalary"],m_dlwbc=0;

    double dygz = v["salary"];    // 月工资
    double dnzj = v["bonus"];    // 年终奖
    double dsb  = v["social"];     // 社保
    double dgjj = v["fund"];    // 公积金
    double dckx = v["special"]; // 扣除项
    int nffyf   = int(v["months"]);
    if (dygz == 0.0)
    {
        error = QString::fromUtf8("请输入税前月工资");
        return;
    }
    if (dnzj == 0.0)
    {
        error = QString::fromUtf8("请输入年终奖发放金额");
        return;
    }

    if (dygz < dsb+dgjj) // 可以相等，但是不能小于
    {
        error = QString::fromUtf8("税前月工资不足以负担每月的社保和公积金");
        return;
    }

    if ((v["salaryFloor"]==1))
    {
        if (dygz < m_dZDGZ)
        {
            error = QString::fromUtf8("税前月工资低于当地的最低工资水平");
            return;
        }
    }

    bool bhbjs      = false;
    double dOptygz  = 0.0; // 最优月工资
    double dOptnzj  = 0.0; // 最优年终奖
    double dOptgs   = 0.0; // 最优个税
    double dOptsfl  = 0.0; // 最优税负率
    double dOptshsr = 0.0; // 最优税后收入
    double dAllCKX  = 5000.0*nffyf + dsb*nffyf + dgjj*nffyf + dckx*nffyf;
    double dOldgs   = 0.0;
    if (dygz*nffyf + dnzj <= dAllCKX+36000.0) // 总收入比总扣除项还要少，应该采取合并计税，陶良升于2024-09-09添加了这个36000.0
    {
        bhbjs    = true;
        dOptygz  = dygz;
        dOptnzj  = dnzj;
        if (dygz*nffyf+dnzj <= dAllCKX)
        {
            dOptgs  = 0.0;
            dOptsfl = 0.0;
        }
        else
        {
            dOptgs  = (dygz*nffyf+dnzj-dAllCKX)*0.03;
            dOptsfl = dOptgs/(dygz*nffyf+dnzj) * 100.0;
        }
        dOptshsr = dygz*nffyf+dnzj-dsb*nffyf-dgjj*nffyf-dOptgs;
    }
    else
    {
        if (dOldgs == 0.0)
        {
            double dgzynssde  = dygz*nffyf - dAllCKX; // 工资部分应纳税所得额，还是有可能为负数
            double dnzjynssde = dnzj;                // 年终奖应纳税所得额，不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            dOldgs = dyjOptgs;
        }

        double dygzTemp = 0.0;
        if ((v["salaryFloor"]==1) || (v["salaryFloor"]==2))
            dygzTemp = m_dZDGZ;
        else
            dygzTemp = dsb+dgjj; // 从社保和公积金开始，一直到工资和年终奖加起来的总和
        double dMings = dOldgs;  // 最少的个税，从原来的值开始
        qint64 nygz = dygzTemp;
        if (nygz % 50 != 0) // 往50取整
        {
            nygz += (50-(nygz%50));
            dygzTemp = nygz;
        }

        for (double candidate : TaxSearch::salaries(dygzTemp, dygz+dnzj, dygz*(nffyf-1)-dAllCKX, dygz+dnzj, 1))
        {
            dygzTemp = candidate;

            double dgzynssde  = dygz*(nffyf-1)+dygzTemp - dAllCKX; // 工资部分应纳税所得额，注意有可能出现负数
            double dnzjynssde = dygz+dnzj-dygzTemp;           // 年终奖应纳税所得额，不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            if (dyjOptgs < dMings)
            {
                dMings  = dyjOptgs;
                dOptygz = dygzTemp;
                bhbjs   = bhbjsTemp;
            }

        }

        if (dMings == dOldgs) // 还是原来直接发放的模式
            dOptnzj = dnzj;
        else
            dOptnzj = dygz+dnzj-dOptygz; // 这个时候最优的月工资就有值了

        dOptgs   = dMings;
        dOptsfl  = dOptgs/(dygz*nffyf+dnzj) * 100.0;
        dOptshsr = dygz*nffyf+dnzj - (dsb+dgjj)*nffyf - dOptgs;
    }


    m_strList.clear();
    QString strTemp, strValue;
    if (dOptnzj == dnzj)
    {
        strTemp.sprintf("<p>按原有模式发放，<strong style=\"color:#e8e810;\">无需做出调整</strong></p>");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>年终奖计税方式：<strong style=\"color:#01c5e0;\">%s</strong></p>", bhbjs?"合并计税":"单独计税");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptgs);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dOptsfl);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dOptshsr);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        m_strList.append("结果(注意税后年收入是扣掉社保/公积金/个税后到手的部分)：");
    }
    else
    {
        strTemp.sprintf("<p>年终奖计税方式：<strong style=\"color:#01c5e0;\">%s</strong></p>", bhbjs?"合并计税":"单独计税");
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp = "<p>年终奖发放当月工资：<strong style=\"color:#e8e810;\">";
        strValue.sprintf("%.2f", dOptygz);
        strTemp += strValue;
        strTemp += "</strong> 元";
        if ((v["salaryFloor"]==1))
        {
            if (abs(dOptygz-m_dZDGZ) < 50)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(为当地最低工资取整)</span>";
        }
        else
        {
            if (abs(dOptygz- (dsb+dgjj)) < 50)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(为个人承担的社保+公积金取整)</span>";
        }
        strTemp += "</p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>年终奖发放金额：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptnzj);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptgs);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dOptsfl);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dOptshsr);
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
        m_strList.append("结果(注意税后年收入是扣掉社保/公积金/个税后到手的部分)：");
        if (dOldgs-dOptgs > 0.0)
        {
            strTemp.sprintf("<p>相比于上述条件中填写的按原来月工资<strong style=\"color:#01c5e0;\">%.2f元</strong>和年终奖<strong style=\"color:#01c5e0;\">%.2f元</strong>"
                            "方案，能节省 \"<strong style=\"color:#e8e810;\">%.2f元</strong>\" 个税</p>", dygz, dnzj, dOldgs-dOptgs);
            //m_strList.append(strTemp);
            m_strList.append(strTemp);
        }

        //m_strList.append("");
        m_strList.append("");
        if (abs(dOptygz-dygz)/(double)dygz > 0.4)
        {
            QString strValue;
            if (dOptygz > dygz)
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">注意年终奖发放当月的月工资</span>"
                                "<strong style=\"color:#f4550c;\">上涨</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">幅度为：</span>"
                                "<strong style=\"color:#e8e810;\">%.2f - %.2f = %.2f</strong> "
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", dOptygz, dygz, dOptygz-dygz);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">为避免月工资波动过大，可提前将该涨幅分配到多个月中；如提前</span>"
                          "<strong style=\"color:#f4550c;\">6</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月，每个月涨幅为：</span>"
                          "<strong style=\"color:#f4550c;\">%.2f</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", abs(dOptygz-dygz)/6);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
            else
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">注意年终奖发放当月的月工资</span>"
                                "<strong style=\"color:#f4550c;\">下降</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">幅度为：</span>"
                                "<strong style=\"color:#fbf045;\">%.2f - %.2f = %.2f</strong> "
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", dygz, dOptygz, dygz-dOptygz);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">为避免月工资波动过大，可提前将该降幅分配到多个月中；如提前</span>"
                                "<strong style=\"color:#f4550c;\">6</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个月，每个月降幅为：</span>"
                                "<strong style=\"color:#f4550c;\">%.2f</strong><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", abs(dOptygz-dygz)/6);
                //m_strList.append(strTemp);
                m_strList.append(strTemp);
            }
        }
    }






}

// qgzchmultidlg.cpp::on_pushButton_calc_clicked
void MultiSourceIncome(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{
double m_dZDGZ=v["minimumSalary"],m_dlwbc=0;

    double dzsr = v["gross"];    // 总收入
    double dsb  = v["social"];     // 社保
    double dgjj = v["fund"];    // 公积金
    double dckx = v["special"]; // 扣除项
    int nffyf   = 12;                                     // 工资总的发放月份

    if (dzsr == 0.0)
    {
        error = QString::fromUtf8("请输入年收入总额");
        return;
    }

    if (dzsr < dsb*nffyf+dgjj*nffyf)
    {
        error = QString::fromUtf8("总收入不足以负担社保和公积金");
        return;
    }

    if ((v["salaryFloor"]==2))
    {
        if (false)
        {
            error = QString::fromUtf8("请输入自定义的最低月工资");
            return;
        }
    }

    double dAllCKX = 5000.0*nffyf + dsb*nffyf + dgjj*nffyf + dckx*nffyf;
    double dlwbc = 0.0; // 最优劳务报酬
    double dygz  = 0.0; // 最优月工资
    double dnzj  = 0.0; // 最优年终奖
    double dgs   = 0.0; // 最低个税
    double dsfl  = 0.0; // 最低税负率
    double dshsr = 0.0; // 税后收入
    double dzzs  = 0.0;
    double dfjs  = 0.0;
    bool bhbjs   = false;

    if (dzsr <= dAllCKX) // 总收入比总的扣除项还要少
    {
        dygz = dzsr / nffyf;
        qint64 nygz = dygz;
        if (nygz % 50 != 0) // 往50取整
        {
            nygz += (50-(nygz%50));
            dygz = nygz;
        }

        dshsr = dzsr - (dsb+dgjj)*nffyf;
    }
    else // 工资超过了总的扣除项
    {
        double dMinjs    = std::numeric_limits<double>::infinity();
        double dOptygz   = 0.0;
        double dOptlwbc  = 0.0;
        const int payments = int(v["laborPayment"])==0 ? 1 : nffyf;
        const int region = int(v["region"]);
        auto taxableLabor = [&](double labor) {
            double taxable, cost, vat, surcharge, withholding;
            GetLWBC_yjse(labor/payments, region, taxable, cost, vat, surcharge, withholding);
            return taxable*payments;
        };
        const double floorSalary = v["salaryFloor"]==0 ? dsb+dgjj : m_dZDGZ;
        const qint64 floorWhole = static_cast<qint64>(floorSalary);
        const double firstSalary = floorWhole%50 ? floorWhole+50-floorWhole%50 : floorSalary;
        // Every marginal wage-tax line underestimates the wage tax. The
        // tightest intercept for the corresponding bonus line occurs at a
        // table boundary. Their sum therefore bounds every salary allocation.
        static const double rates[] = {.03,.10,.20,.25,.30,.35,.45};
        static const std::vector<double> intercepts = []() {
            std::vector<double> result;
            for (double rate : rates) {
                double wage=0, bonus=0;
                for (double x : TaxSearch::brackets) {
                    wage=std::max(wage,rate*x-GetGZGS(x));
                    bonus=std::max(bonus,rate*x-GetNZJGS(x));
                }
                result.push_back(wage+bonus);
            }
            return result;
        }();
        double upper = std::numeric_limits<double>::infinity();
        for (double b : TaxSearch::brackets) {
            const double below=std::floor((dzsr-firstSalary*nffyf-b)/50)*50;
            for (double labor : {below,below+50}) {
                if (labor<0 || (dzsr-labor)/nffyf<dsb+dgjj) continue;
                double taxable,cost,vat,surcharge,withholding;
                GetLWBC_yjse(labor/payments,region,taxable,cost,vat,surcharge,withholding);
                const double exactBonus=dzsr-firstSalary*nffyf-labor;
                if (exactBonus>=0)
                    upper=std::min(upper,GetGZGS(firstSalary*nffyf+taxable*payments-dAllCKX)
                                  +GetNZJGS(exactBonus)+(vat+surcharge)*payments);
            }
        }
        auto potentiallyOptimal = [&](double& lo, double& hi) {
            const double left=lo, right=hi;
            auto components=[&](double labor, double &combined, double &levies) {
                double taxable,cost,vat,surcharge,withholding;
                GetLWBC_yjse(labor/payments,region,taxable,cost,vat,surcharge,withholding);
                combined=dzsr-labor+taxable*payments-dAllCKX;
                levies=(vat+surcharge)*payments;
            };
            double x0,x1,v0,v1;
            components(left,x0,v0);
            components(right,x1,v1);
            const double ceiling=upper+0.00001;
            for (size_t i=0; i<intercepts.size(); ++i) {
                const double l=rates[i]*x0-intercepts[i]+v0, h=rates[i]*x1-intercepts[i]+v1;
                if (std::min(l,h)>ceiling) return false;
                if (std::max(l,h)<=ceiling) continue;
                const double cross=left+(ceiling-l)*(right-left)/(h-l);
                if (l>h) lo=std::max(lo,cross-0.00001);
                else hi=std::min(hi,cross+0.00001);
            }
            return lo<=hi;
        };
        for (double dlwbcTemp : TaxSearch::laborPayments(dzsr, floorSalary, dsb+dgjj, dAllCKX,
                                                        nffyf, payments, taxableLabor, potentiallyOptimal))
        {
            if ((dzsr-dlwbcTemp)/nffyf < (dsb+dgjj)) // 无法负担社保和公积金了
                break;

            double dlwbcynssde = 0.0; // 应该并入到工资算税的部分
            double dzzsTemp    = 0.0;
            double dfjsTemp    = 0.0;
            double dcb         = 0.0;
            double dlwyjgs     = 0.0;
            GetLWBC_yjse(dlwbcTemp/payments,region,dlwbcynssde,dcb,dzzsTemp,dfjsTemp,dlwyjgs);
            dlwbcynssde*=payments;
            dzzsTemp*=payments;
            dfjsTemp*=payments;
            const double combined=dzsr-dlwbcTemp+dlwbcynssde-dAllCKX;
            double lower=0;
            for (size_t i=0; i<intercepts.size(); ++i)
                lower=std::max(lower,rates[i]*combined-intercepts[i]);
            if (lower+dzzsTemp+dfjsTemp>std::min(upper,dMinjs)+0.00001) continue;
            double dygzTemp = firstSalary;

            if (dygzTemp*nffyf+dlwbcTemp > dzsr)
            {
                dygzTemp = floorSalary;

                double dgzynssde  = dygzTemp*nffyf+dlwbcynssde - dAllCKX; // 工资部分应纳税所得额，这里不会出现负数
                double dnzjynssde = 0/*dzsr - dygzTemp*nffyf - dlwbcTemp*/;    // 这里就是一个负数了
                double dgzgs      = 0.0; // 工资个税
                double dnzjgs     = 0.0; // 年终奖个税
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                dgzgs = GetGZGS(dgzynssde);

                if (dgzgs+dnzjgs+dzzsTemp+dfjsTemp < dMinjs)
                {
                    dMinjs   = dgzgs+dnzjgs+dzzsTemp+dfjsTemp;
                    dOptygz  = dygzTemp;
                    dOptlwbc = dlwbcTemp;
                    dgs      = dgzgs + dnzjgs;
                    dzzs     = dzzsTemp;
                    dfjs     = dfjsTemp;
                    bhbjs    = true;
                }

                continue;
            }

            for (double candidate : TaxSearch::separateSalaries(dygzTemp, (dzsr-dlwbcTemp)/nffyf, dlwbcynssde-dAllCKX, dzsr-dlwbcTemp, nffyf))
            {
                dygzTemp = candidate;

                double dgzynssde  = dygzTemp*nffyf+dlwbcynssde - dAllCKX; // 工资部分应纳税所得额，这里不会出现负数
                double dnzjynssde = dzsr - dygzTemp*nffyf - dlwbcTemp;    // 年终奖应纳税所得额，这里也不可能为负数
                double dgzgs      = 0.0; // 工资个税
                double dnzjgs     = 0.0; // 年终奖个税
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                dgzgs  = GetGZGS(dgzynssde);
                dnzjgs = GetNZJGS(dnzjynssde);

                if (dgzgs+dnzjgs+dzzsTemp+dfjsTemp < dMinjs) // 分开计税
                {
                    dMinjs   = dgzgs+dnzjgs+dzzsTemp+dfjsTemp;
                    dOptygz  = dygzTemp;
                    dOptlwbc = dlwbcTemp;
                    dgs      = dgzgs + dnzjgs;
                    dzzs     = dzzsTemp;
                    dfjs     = dfjsTemp;
                    bhbjs    = false;
                }

            }

        }

        dlwbc = dOptlwbc;
        dygz  = dOptygz;
        dnzj  = dzsr - dygz*nffyf - dlwbc;
        dsfl  = (dgs+dzzs+dfjs) / dzsr * 100.0;
        dshsr = dzsr - (dsb+dgjj)*nffyf - dgs - dzzs - dfjs;
    }

    m_dlwbc = dlwbc;


    m_strList.clear();
    QString strTemp, strValue;
    strTemp.sprintf("<p>在其他单位领取的劳务报酬总额：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", dlwbc);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>劳务报酬缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>劳务报酬缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dfjs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    //m_strList.append("");
    m_strList.append("");

    strTemp.sprintf("<p>在某一家单位领取月工资：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", dygz);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    if (dnzj > 0.0)
        strTemp.sprintf("<p>年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> 元 <span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%s</span></p>", dnzj, bhbjs?"(合并计税)":"(单独计税)");
    else
        strTemp.sprintf("<p>年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", dnzj);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    //m_strList.append("");
    m_strList.append("");

    strTemp.sprintf("<p>合计缴纳个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(劳务报酬+工资+年终奖3部分的个税相加)</span></p>", dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+个税)</span></p>", dgs+dzzs+dfjs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>综合税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dsfl);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、社保、公积金、个税后到手的部分)</span></p>", dshsr);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);





}

// qgsdbcsdlg.cpp::CalcGZ
void FormsSalary(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dygz  = 0.0; // 最优月工资
    double dnzj  = 0.0; // 最优年终奖
    double dgs   = 0.0; // 最低个税
    double dsfl  = 0.0; // 最低税负率
    double dshsr = 0.0; // 税后收入

    double dzsr = v["gross"];    // 总收入
    double dsb  = v["social"];     // 社保
    double dgjj = v["fund"];    // 公积金
    double dckx = v["special"]; // 扣除项
    if (!(v["extraSocial"]==1)) // 单位不额外承担社保公积金
        dzsr -= (dsb*2.5+dgjj)*12.0f;
    int nffyf   = 12;

    if (dzsr < dsb*nffyf+dgjj*nffyf)
    {
        error = QString::fromUtf8("总收入不足以负担个人承担的社保和公积金");
        return;
    }

    double dAllCKX = 5000.0*nffyf + dsb*nffyf + dgjj*nffyf + dckx*nffyf;
    double dygzgs  = 0.0;
    bool bhbjs = GetMingsGZNZJ(dzsr, dAllCKX, nffyf, dygz, dnzj, dgs, dygzgs);
    dsfl       = dgs / v["gross"] * 100.0;
    dshsr      = dzsr - (dsb+dgjj)*nffyf - dgs;


    m_strList.clear();

    QString strTemp;
    if (!(v["extraSocial"]==1) && (dsb>0.0f||dgjj>0.0f))
    {
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">总收入中要剔除掉一部分去支付单位承担的社保公积金，"
                        "单位支付的社保按个人承担的2.5倍计算，公积金与个人承担的相同，则一年需支付</span>"
                        "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元，实际上个人税前年收入总额为</span>"
                        "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", (dsb*2.5+dgjj)*12.0f, dzsr);
        m_strList.append(strTemp);
    }
    strTemp.sprintf("<p>月工资：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", dygz);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    if (dnzj > 0.0)
        strTemp.sprintf("<p>年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> 元 <span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(单独计税)</span></p>", dnzj);
    else
        strTemp.sprintf("<p>年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", dnzj);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dsfl);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dshsr);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);





}

// qgsdbcsdlg.cpp::CalcLWBC
void FormsLabor(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dlwbc = v["gross"];
    double dsb   = v["social"];
    double dgjj  = v["fund"];
    double dkcx  = v["special"];

    double dzzs    = 0.0;
    double dfjs    = 0.0;
    double dynssde = 0.0; // 劳务报酬应纳税所得额
    double dcb     = 0.0;
    double dyjgs   = 0.0;
    if (int(v["laborPayment"]) == 0) // 一次性发放
        GetLWBC_yjse(dlwbc, int(v["region"]), dynssde, dcb, dzzs, dfjs, dyjgs);
    else
    {
        GetLWBC_yjse(dlwbc/12, int(v["region"]), dynssde, dcb, dzzs, dfjs, dyjgs);
        dynssde *= 12;
        dcb     *= 12;
        dzzs    *= 12;
        dfjs    *= 12;
        dyjgs   *= 12;
    }

    switch (int(v["socialMode"]))
    {
    case 0:
        dsb  = 0.0;
        dgjj = 0.0;
        break;
    case 1:
        dsb  *= 3.5;
        dgjj *= 2;
        break;
    case 2: // 不变
        break;
    }

    double dgzynssde = dynssde - 60000.0 - dsb*12.0 - dgjj*12.0 - dkcx*12.0; // 劳务报酬只能走工资交个税
    double dgs       = GetGZGS(dgzynssde); // 合计要缴的个税


    m_strList.clear();

    QString strTemp;
    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dzzs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dfjs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴个税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", (dzzs+dfjs+dgs)/dlwbc*100);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dlwbc-dzzs-dfjs-dgs-dsb*12.0-dgjj*12.0);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">每个月个人承担社保</span>"
                    "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元，公积金</span>"
                    "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", dsb, dgjj);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);





}

// qgsdbcsdlg.cpp::CalcHDGTH
void FormsFixed(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    if (false || v["assessedRate"]==0.0)
        ;
    /*if (ui->lineEdit_msed->text().isEmpty() || v["exemptAmount"]==0.0)
        ui->lineEdit_msed->setText("20000");*/

    double dsb  = v["social"];
    double dgjj = v["fund"];
    switch (int(v["socialMode"]))
    {
    case 0:
        dsb  = 0.0;
        dgjj = 0.0;
        break;
    case 1:
        dsb  *= 3.5;
        dgjj *= 2;
        break;
    case 2: // 不变
        break;
    }

    double dzsr = v["gross"]; // 总收入
    double dzzs = 0.0;
    double dfjs = 0.0;
    double dgs  = 0.0;
    if (dzsr/1.01 >= 1200000.0) // 120万以上需要缴纳增值税，陶良升于2024-04-27，改为不含税部分超120万，陶良升于2026-02-18调整为等于120万也要缴增值税
    {
        // dzzs = (dzsr/1.01-900000.0) /*/ 1.01*/ * 0.01;
        dzzs = (dzsr/1.01) /*/ 1.01*/ * 0.01;
        switch (int(v["region"]))
        {
        case 0:
            dfjs = dzzs * 0.12 * g_dFJS_YHBL;
            break;
        case 1:
            dfjs = dzzs * 0.1 * g_dFJS_YHBL;
            break;
        case 2:
            dfjs = dzzs * 0.06 * g_dFJS_YHBL;
            break;
        }
    }

    if (dzsr-dzzs > v["exemptAmount"]*12) // 超过个税免税额度，需要缴纳个税
        dgs = (dzsr-dzzs-v["exemptAmount"]*12) * (v["assessedRate"]/100.0) * g_dGTH_YHBL; // 可以享受减半征收
    if (dzsr-dzzs-v["exemptAmount"]*12 > 2000000.0) // 超过200万的部分不能减半征收
        dgs += (dzsr-dzzs-v["exemptAmount"]*12-2000000.0) * (v["assessedRate"]/100.0) * g_dGTH_YHBL;


    m_strList.clear();

    QString strTemp;
    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元", dzzs);
    if (dzzs > 0.0)
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(不含税收入-90万的部分缴纳)</span>";
    strTemp += "</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dfjs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴经营所得个税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", (dzzs+dfjs+dgs)/dzsr*100);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    if (dzzs+dfjs+dgs==0.0 && (dsb!=0.0 || dgjj!=0.0))
        strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保/公积金)</span></p>",
                    dzsr-dzzs-dfjs-dgs-dsb*12-dgjj*12);
    else
        strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                    dzsr-dzzs-dfjs-dgs-dsb*12-dgjj*12);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">每个月个人承担社保</span>"
                    "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元，公积金</span>"
                    "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", dsb, dgjj);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    if (dzsr >= 5000000.0)
        m_strList.append(QStringLiteral("<p style='color:#e8e810'>年收入达到 500 万元，请核实纳税人身份后使用本测算结果。</p>"));
    if (dzsr > 500000.0)
    {
        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">一年收入超50万，需注意业务真实性以防止被查</span></p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }





}

// qgsdbcsdlg.cpp::CalcCZGTH
void FormsBooks(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dzsr = v["gross"];    // 总收入
    double dsb  = v["social"];     // 社保
    double dgjj = v["fund"];    // 公积金
    double dckx = v["special"]; // 扣除项

    switch (int(v["socialMode"]))
    {
    case 0:
        dsb  = 0.0;
        dgjj = 0.0;
        break;
    case 1:
        dsb  *= 3.5;
        dgjj *= 2;
        break;
    case 2: // 不变
        break;
    }

    double dzzs = 0.0;
    double dfjs = 0.0;
    double dgs  = 0.0;
    if (dzsr/1.01 >= 1200000.0) // 120万以上需要缴纳增值税
    {
        // dzzs = (dzsr/1.01-900000.0) /*/ 1.01*/ * 0.01;
        dzzs = (dzsr/1.01) /*/ 1.01*/ * 0.01;
        switch (int(v["region"]))
        {
        case 0:
            dfjs = dzzs * 0.12 * g_dFJS_YHBL;
            break;
        case 1:
            dfjs = dzzs * 0.1 * g_dFJS_YHBL;
            break;
        case 2:
            dfjs = dzzs * 0.06 * g_dFJS_YHBL;
            break;
        }
    }

    double dynssde = dzsr-dzzs-v["cost"]-60000.0-dsb*12.0-dgjj*12.0-dckx*12.0;
    dgs = GetCZGTH_GS(dynssde);


    m_strList.clear();

    QString strTemp;
    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元", dzzs);
    if (dzzs > 0.0)
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(不含税收入-90万的部分缴纳)</span>";
    strTemp += "</p>";
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴附加税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dfjs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>缴经营所得个税：<strong style=\"color:#01c5e0;\">%.2f</strong> 元</p>", dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", (dzzs+dfjs+dgs)/dzsr*100);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>税后到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzsr-dzzs-dfjs-dgs-dsb*12.0-dgjj*12.0);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">每个月个人承担社保</span>"
                    "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元，公积金</span>"
                    "<strong style=\"color:#e8e810;font-size:16px;\">%.2f</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", dsb, dgjj);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    if (dzsr >= 5000000.0)
        m_strList.append(QStringLiteral("<p style='color:#e8e810'>年收入达到 500 万元，请核实纳税人身份后使用本测算结果。</p>"));
    if (dzsr > 1200000.0)
    {
        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">一年收入超120万，需注意业务真实性以防止被查</span></p>";
        //m_strList.append(strTemp);
        m_strList.append(strTemp);
    }





}

// qlwbchlwdlg.cpp::on_pushButton_hsqj_clicked
void InternetSettlement(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double dTotal = v["gross"];
    if (dTotal == 0.0f)
    {
        error = QString::fromUtf8("请在上方至少输入1个月的收入");
        return;
    }

    double d1  = v["month1"];
    double d2  = v["month2"];
    double d3  = v["month3"];
    double d4  = v["month4"];
    double d5  = v["month5"];
    double d6  = v["month6"];
    double d7  = v["month7"];
    double d8  = v["month8"];
    double d9  = v["month9"];
    double d10 = v["month10"];
    double d11 = v["month11"];
    double d12 = v["month12"];
    vector<double> vecValue;
    vecValue.push_back(d1);
    vecValue.push_back(d2);
    vecValue.push_back(d3);
    vecValue.push_back(d4);
    vecValue.push_back(d5);
    vecValue.push_back(d6);
    vecValue.push_back(d7);
    vecValue.push_back(d8);
    vecValue.push_back(d9);
    vecValue.push_back(d10);
    vecValue.push_back(d11);
    vecValue.push_back(d12);

    double dTotalSR      = 0.0f;
    double dTotalZZS     = 0.0f;
    double dTotalCSWHJSS = 0.0f;
    double dTotalJYFFJ   = 0.0f;
    double dTotalDFJYFFJ = 0.0f;
    double dTotalGS      = 0.0f;
    double dTotalDS      = 0.0f;
    double dTotalYNSSDE  = 0.0f;
    double dYnssde       = 0.0f;
    double dLastBhsje    = 0.0f;
    double dLastGS       = 0.0f;
    int nlxCount         = 0;
    int i = 0;
    for (; i<vecValue.size(); ++i)
    {
        double d = vecValue.at(i);
        if (d == 0.0f)
        {
            dLastBhsje    = 0.0f;
            dLastGS       = 0.0f;
            nlxCount      = 0.0f;
            dTotalYNSSDE += dYnssde;
            dYnssde       = 0.0f;
            continue;
        }

        double dzzs     = 0.0f;
        double dcswhjss = 0.0f;
        double djyffj   = 0.0f;
        double ddfjyffj = 0.0f;
        double dgs      = 0.0f;
        double dds      = 0.0f;
        dYnssde         = 0.0f;
        CalcYJ(v,d, dLastBhsje, dLastGS, nlxCount, dzzs, dcswhjss, djyffj, ddfjyffj, dgs, dds, dYnssde);

        dTotalSR      += d;
        dTotalZZS     += dzzs;
        dTotalCSWHJSS += dcswhjss;
        dTotalJYFFJ   += djyffj;
        dTotalDFJYFFJ += ddfjyffj;
        dTotalDS      += dds;
        if (dgs > 0.0f)
            dTotalGS += dgs;
    }
    if (dYnssde != 0.0f)
        dTotalYNSSDE += dYnssde;

    //qDebug() << "劳务报酬总的应纳税额：" << dTotalYNSSDE;

    double dhsqjynssde = 0.0f;
    double dgz         = v["salaryAnnual"];
    double dsb         = v["social"];
    double dgjj        = v["fund"];
    double dzxfjkc     = v["special"];
    double dhsqjgs     = 0.0f;
    if ((v["employed"]==0))
        dhsqjynssde = dTotalYNSSDE - (dsb+dgjj+dzxfjkc+5000.0f)*12.0f;
    else
        dhsqjynssde = dTotalYNSSDE + dgz - (dsb+dgjj+dzxfjkc+5000.0f)*12.0f;

    //qDebug() << "汇算清缴合并的应纳税额：" << dhsqjynssde;

    dhsqjgs = GetGZGS(dhsqjynssde);


    m_strList.clear();
    QString strTemp, strValue;
    if ((v["employed"]==0))
    {
        strTemp.sprintf("<p>汇算清缴缴个税<strong style=\"color:#e8e810;\">%.2f</strong>元，平时月度预缴总个税<strong style=\"color:#e8e810;\">%.2f</strong>元，", dhsqjgs, dTotalGS);
        if (qFuzzyCompare(dhsqjgs, dTotalGS))
            strTemp += "汇算清缴时无需补税或退税</p>";
        else if (dhsqjgs > dTotalGS)
        {
            strValue.sprintf("汇算清缴时需<strong style=\"color:#ef63fc;\">补</strong>个税<strong style=\"color:#ef63fc;\">%.2f</strong>元</p>", dhsqjgs-dTotalGS);
            strTemp += strValue;
        }
        else
        {
            strValue.sprintf("汇算清缴时会<strong style=\"color:#ef63fc;\">退</strong>个税<strong style=\"color:#ef63fc;\">%.2f</strong>元</p>", dTotalGS-dhsqjgs);
            strTemp += strValue;
        }
        m_strList.append(strTemp);

        strTemp.sprintf("<p>最终整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税3项+个税)</span>，"
                        "税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong>，最终到手：<strong style=\"color:#e3dfdc;\">%.2f</strong>元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除税款+社保+公积金)</span></p>",
                        dTotalZZS+dTotalCSWHJSS+dTotalJYFFJ+dTotalDFJYFFJ+dhsqjgs, (dTotalZZS+dTotalCSWHJSS+dTotalJYFFJ+dTotalDFJYFFJ+dhsqjgs)/dTotal*100.0f,
                        dTotal-(dTotalZZS+dTotalCSWHJSS+dTotalJYFFJ+dTotalDFJYFFJ+dhsqjgs)-(dsb+dgjj)*12.0f);
        m_strList.append(strTemp);
    }
    else
    {
        // 计算工资预缴个税
        double dgzyjynssde = dgz - 60000.0 - dsb*12.0 - dgjj*12.0 - dzxfjkc*12.0;
        double dgzyjgs = GetGZGS(dgzyjynssde);

        strTemp.sprintf("<p>汇算清缴缴个税<strong style=\"color:#e8e810;\">%.2f</strong>元，平时工资预缴个税<strong style=\"color:#e8e810;\">%.2f</strong>元，"
                        "劳务报酬预缴<strong style=\"color:#e8e810;\">%.2f</strong>元，", dhsqjgs, dgzyjgs, dTotalGS);
        if (qFuzzyCompare(dhsqjgs, dTotalGS+dgzyjgs))
            strTemp += "汇算清缴时无需补税或退税</p>";
        else if (dhsqjgs > dTotalGS+dgzyjgs)
        {
            strValue.sprintf("汇算清缴需<strong style=\"color:#ef63fc;\">补</strong>个税<strong style=\"color:#ef63fc;\">%.2f</strong>元</p>", dhsqjgs-dTotalGS-dgzyjgs);
            strTemp += strValue;
        }
        else
        {
            strValue.sprintf("汇算清缴会<strong style=\"color:#ef63fc;\">退</strong>个税<strong style=\"color:#ef63fc;\">%.2f</strong>元</p>", dTotalGS+dgzyjgs-dhsqjgs);
            strTemp += strValue;
        }
        m_strList.append(strTemp);

        strTemp.sprintf("<p>最终整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税3项+个税)</span>，"
                        "税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong>，最终到手：<strong style=\"color:#e3dfdc;\">%.2f</strong>元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除税款+社保+公积金)</span></p>",
                        dTotalZZS+dTotalCSWHJSS+dTotalJYFFJ+dTotalDFJYFFJ+dhsqjgs, (dTotalZZS+dTotalCSWHJSS+dTotalJYFFJ+dTotalDFJYFFJ+dhsqjgs)/(dTotal+dgz)*100.0f,
                        dTotal+dgz-(dTotalZZS+dTotalCSWHJSS+dTotalJYFFJ+dTotalDFJYFFJ+dhsqjgs)-(dsb+dgjj)*12.0f);
        m_strList.append(strTemp);
    }




}

static void HBCZ(const QMap<QString,double>& v, QStringList& m_strList)
{

    QString strTemp, strValue;
    strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">根据印花税相关规定，营业账簿中记载资金的账簿，按实收资本和资本公积的合计金额的</span>"
              "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0.25‰</span>"
              "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">贴花：</span></p>";
    m_strList.append(strTemp);
    double djz = v["capitalValue"];
    strTemp.sprintf("<p>公司缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (一般是在次月15日之前缴纳)</span></p>", djz*0.00025);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>除印花税外，<strong style=\"color:#f4550c;\">不会涉及</strong>到其他税费</p>");
    m_strList.append(strTemp);

    m_strList.append("");
    m_strList.append("<p>个人以<strong style=\"color:#e8e810;\">“货币”</strong>形式出资，流程如下：</p>");
    m_strList.append("<p>第1步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">股东用个人卡打款到公司公户，备注</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">“投资款”</span></p>");
    m_strList.append("<p>第2步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">会计记账，将投资款计入</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">“实收资本”</span></p>");
    m_strList.append("<p>第3步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">印花税</span></p>");
    m_strList.append("<p>第4步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">到</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">《国家企业信息信用公示系统》</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，完成出资方式的</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">公示</span></p>");

    m_strList.append("");
    m_strList.append("<p>实缴出资<strong style=\"color:#e8e810;\">时间</strong>要求：</p>");
    m_strList.append("<p>1）<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">2024年7月1日</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">以后</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">注册成立的公司，自成立之日起，</span>"
                                       "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5年内</span>"
                                       "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">需完成注册资本的实缴</span></p>");
    m_strList.append("<p>2）<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">2024年7月1日</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">之前</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">成立的公司，自2024年7月1日起，</span>"
                                       "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">3年内</span>"
                                       "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">可做出公司章程的修改，将实缴出资时间修改为章程调整之日起的</span>"
                                       "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5年</span>"
                                       "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">以内，所以最多有</span>"
                                       "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">8年</span>"
                                       "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">时间完成实缴</span></p>");
    m_strList.append("<p>3）<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">注意有些地区，对于2024年7月1日之前成立的公司，如果有涉及到增资、减资等</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">注册资本变动</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">事项，会要求自变动之日起，</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5年内</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">完成实缴</span></p>");
}

static void ZQCZ(const QMap<QString,double>& v, QStringList& m_strList)
{

    QString strTemp, strValue;
    strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">债转股涉及到签订产权转移书据，需要按</span>"
              "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0.25‰</span>"
              "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">缴纳印花税：</span></p>";
    m_strList.append(strTemp);
    double djz = v["capitalValue"];
    strTemp.sprintf("<p>公司缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (一般是在次月15日之前缴纳)</span></p>", djz*0.00025);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>除印花税外，<strong style=\"color:#f4550c;\">不会涉及</strong>到其他税费</p>");
    m_strList.append(strTemp);

    m_strList.append("");
    m_strList.append("<p>个人通过<strong style=\"color:#e8e810;\">“债转股”</strong>形式出资，流程如下：</p>");
    m_strList.append("<p>第1步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">确定转股的</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">比例和价格</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，如企业发展潜力大，债权人可接受的前提下，"
                                  "转股价格可高于净资产价值</span></p>");
    m_strList.append("<p>第2步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">签订债转股</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">协议</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，明确新股东的权力和义务，如参与公司治理程度、信息披露要求等</span></p>");
    m_strList.append("<p>第3步：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">如涉及到注册资本或股权结构的变化，则需修改</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">公司章程</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，将相关信息记录在股东名册上</span></p>");

    m_strList.append("");
    m_strList.append("<p>“债转股”注意事项：</p>");
    m_strList.append("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">1）债转股如涉及到公司</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">注册资本</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">的增加或</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">股权结构</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">的变化，属于公司重大事项，需经</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">2/3</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">以上股东表决通过</span></p>");
    m_strList.append("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">2）以上情况除2/3股东表决通过以外，还需</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">通知</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">其他债权人</span></p>");
    m_strList.append("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">3）在企业破产重整程序中，如涉及债转股方案，法院会要求</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">通知</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">所有债权人，以便债权人能够充分了解情况并行使权力：</span></p>");
    m_strList.append("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">例如企业濒临破产，将欠股东的借款转为实收资本，"
                                  "企图帮助股东完成实缴，再通过申请破产保护，从而逃避对债务的清偿；"
                                  "此种情况下，外部债权人极大可能不同意股东的债转股方案，从而导致债转股无法执行</span></p>");
}

static void FZ(const QMap<QString,double>& v, QStringList& m_strList)
{

    double djz = v["capitalValue"];
    QString strTemp;

    m_strList.append("<p>个人以<strong style=\"color:#e8e810;\">房屋出资</strong>的，相当于先将房子"
                                  "<strong style=\"color:#e8e810;\">卖</strong>给公司，再将收益进行出资。更详细的计算，请移步"
                                  "<strong style=\"color:#d87819;\">“个人卖房算税”</strong>功能</p>");

    m_strList.append("");
    m_strList.append("<p><strong style=\"color:#e8e810;\">个人</strong>涉及到的税种如下：</p>");
    m_strList.append("<p>1）个人所得税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个人唯一住房满5年可</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个税，否则按财产转让所得</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">20%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">征收</span></p>");
    m_strList.append("<p>2）增值税："
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">北上杭深</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">不满2年的按</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">全额5%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳，满2年的住宅</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">、非住宅按</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5%差额</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳；</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">非北上杭深</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">不满2年的按</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">全额5%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳，满2年</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span></p>");
    strTemp.sprintf("<p>3）印花税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">印花税按全额的</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0.5‰</strong>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳为 </span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f </span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", djz*0.0005);
    m_strList.append(strTemp);

    m_strList.append("");
    m_strList.append("<p><strong style=\"color:#e8e810;\">公司</strong>涉及到的税种如下：</p>");
    strTemp.sprintf("<p>1）印花税：<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0.25‰</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳为</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>", djz*0.00025);
    m_strList.append(strTemp);
    m_strList.append("<p>2）房产税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按照房产原值的</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">70%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，每年按</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1.2%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳</span></p>");
    m_strList.append("<p>3）城镇土地使用税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">住宅</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">；非住宅=</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">对应土地级别税额×建筑面积/年</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，对应土地级别税额是0.6元到30元的范围，按年进行缴纳</span></p>");
    m_strList.append("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">注意：个人以房屋出资的，涉及到公司的股权结构变化，需要经过公司股东会决议，经代表2/3以上表决权的股东通过</span></p>");
}

static void CF(const QMap<QString,double>& v, QStringList& m_strList)
{

    double djz = v["capitalValue"];
    QString strTemp;

    m_strList.append("<p>个人以<strong style=\"color:#e8e810;\">厂房出资</strong>的，更详细的计算，请移步"
                                  "<strong style=\"color:#d87819;\">“个人卖房算税”</strong>功能</p>");

    m_strList.append("");
    m_strList.append("<p><strong style=\"color:#e8e810;\">个人</strong>涉及到的税种如下：</p>");
    m_strList.append("<p>1）个人所得税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按财产转让所得缴纳</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">20%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个税，其中转让所得=转让收入-财产原值-合理费用</span></p>");
    strTemp.sprintf("<p>2）增值税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按全额</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5%</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳为 </span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span></p>", djz/1.05*0.05);
    m_strList.append(strTemp);
    m_strList.append("<p>3）土地增值税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">先计算增值额，再计算增值率，确定适用税率和扣除数，计算应纳税额</span></p>");
    strTemp.sprintf("<p>4）印花税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按全额的</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0.5‰</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳为 </span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span></p>", djz*0.0005);
    m_strList.append(strTemp);

    m_strList.append("");
    m_strList.append("<p><strong style=\"color:#e8e810;\">公司</strong>涉及到的税种如下：</p>");
    strTemp.sprintf("<p>1）印花税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按<strong style=\"color:#e8e810;\">0.25‰</strong>缴纳为 <strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", djz*0.00025);
    m_strList.append(strTemp);
    m_strList.append("<p>2）契税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">契税税率一般在</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">3%~5%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">之间，具体税率根据当地规定执行</span></p>");
    m_strList.append("<p>3）房产税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按照房产原值的</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">70%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，每年按</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1.2%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳</span></p>");
    m_strList.append("<p>4）城镇土地使用税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">为</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">对应土地级别税额×建筑面积/年</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，对应土地级别税额是0.6元到30元的范围，按年进行缴纳</span></p>");
    m_strList.append("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">注意：个人以厂房出资的，涉及到公司的股权结构变化，需要经过公司股东会决议，经代表2/3以上表决权的股东通过</span></p>");
}

static void CZ(const QMap<QString,double>& v, QStringList& m_strList)
{

    m_strList.append("<p>个人用自己的<strong style=\"color:#e8e810;\">车辆出资</strong>的，个人这一方不会涉及到任何税费：</p>");
    m_strList.append("<p>1）增值税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个人销售自己使用过的二手物品，</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征增值税</span></p>");
    m_strList.append("<p>2）个人所得税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按财产转让所得缴纳</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">20%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个税，即车辆转让时的评估价值-购车原值，一般为负数，所以个税一般都为</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0</span></p>");
    m_strList.append("<p>3）印花税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按照《印花税税目税率表》的规定，动产买卖合同不包括</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">个人书立</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的，所以个人印花税</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span></p>");
    double djz = v["capitalValue"];
    QString strTemp;
    strTemp.sprintf("<p>注意公司方面还是按<strong style=\"color:#e8e810;\">0.25‰</strong>缴纳印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", djz*0.00025);
    m_strList.append(strTemp);

    m_strList.append("");
    m_strList.append("<p>车辆出资的流程如下：</p>");
    m_strList.append("<p>1）股东会决议："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个人车辆出资涉及公司股权结构变化的，需要经过公司</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">股东会</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">决议，经代表</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">2/3</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">以上表决权的股东通过</span></p>");
    m_strList.append("<p>2）车辆评估："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">找有资质的评估机构对车辆进行</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">评估</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，出具评估报告，确定车辆出资价值</span></p>");
    m_strList.append("<p>3）签订出资协议："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">协议应包含双方当事人信息、车辆信息、出资金额、股权比例等</span></p>");
    m_strList.append("<p>4）办理车辆过户："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">准备相关证件：行驶证、车辆登记证书、双方身份证(公司由法人提供)，前往当地车管所办理</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">过户</span></p>");
    m_strList.append("<p>5）工商登记变更："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">修改</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">公司章程</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，将出资方式、出资额及股权比例进行更新</span></p>");
    m_strList.append("<p>6）财务入账："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">将车辆作为</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">固定资产</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">入账，借“固定资产”，贷“实收资本”，另外还会涉及到后续的</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">折旧</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计提处理</span></p>");
}

static void SBCZ(const QMap<QString,double>& v, QStringList& m_strList, QString strSBLX)
{

    QString strTemp;
    double djz = v["capitalValue"];
    strTemp.sprintf("<p>个人用自己的<strong style=\"color:#e8e810;\">%s</strong>出资的，涉及的税费：</p>", strSBLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>1）增值税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">如果是自己使用过的%s，增值税</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">；如果是全新的%s，按</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1%</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳为：</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span></p>",
                    strSBLX.toStdString().c_str(), strSBLX.toStdString().c_str(), djz/1.01*0.01);
    m_strList.append(strTemp);
    m_strList.append("<p>2）个人所得税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按财产转让所得缴纳</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">20%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个税，即收入额-原值-合理费用后，按20%征收，收入额一般小于原值，此时个税为</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">；如果评估的价值高于原值，</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">差价</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">部分需按20%缴纳个税</span></p>");
    m_strList.append("<p>3）印花税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按照《印花税税目税率表》的规定，动产买卖合同不包括</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">个人书立</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的，所以个人印花税</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span></p>");
    strTemp.sprintf("<p>注意公司方面还是按<strong style=\"color:#e8e810;\">0.25‰</strong>缴纳印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", djz*0.00025);
    m_strList.append(strTemp);

    m_strList.append("");
    strTemp.sprintf("<p>%s出资的流程如下：</p>", strSBLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>1）股东会决议："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个人%s出资涉及公司股权结构变化的，需要经过公司</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">股东会</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">决议，经代表</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">2/3</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">以上表决权的股东通过</span></p>", strSBLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>2）%s评估："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">找有资质的评估机构对%s进行</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">评估</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，出具评估报告，确定出资价值</span></p>",
                    strSBLX.toStdString().c_str(), strSBLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>3）产权变更："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">将%s实际</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">交付</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">给接受出资的企业，做好交接手续；如涉及到过户的，需到相关部门办理产权</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">过户手续</span></p>",
                    strSBLX.toStdString().c_str());
    m_strList.append(strTemp);
    m_strList.append("<p>4）工商登记变更："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">修改</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">公司章程</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，将出资方式、出资额及股权比例进行更新</span></p>");
    strTemp.sprintf("<p>5）财务入账："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">将%s计入</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">企业资产</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">入账，借“固定资产”，贷“实收资本”，另外还会涉及到后续的</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">折旧</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计提处理</span></p>",
                    strSBLX.toStdString().c_str());
    m_strList.append(strTemp);
}

static void WXZCCZ(const QMap<QString,double>& v, QStringList& m_strList, QString strLX)
{

    QString strTemp;
    double djz = v["capitalValue"];
    strTemp.sprintf("<p>个人用自己的<strong style=\"color:#e8e810;\">%s</strong>出资的，涉及的税费：</p>", strLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>1）增值税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">1%</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">缴纳增值税为：</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，注意很多地区会有</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">政策</span></p>",
                    djz/1.01*0.01);
    m_strList.append(strTemp);
    m_strList.append("<p>2）个人所得税："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">按财产转让所得缴纳</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">20%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个税，即收入额-原值-合理费用后，按</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">20%</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">征收；一次性缴税有困难的，可确定</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">分期</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">计划报主管税务机关备案，</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">5年</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">内缴完</span></p>");
    if (strLX=="软件著作权" || strLX=="专利" || strLX=="集成电路布图设计权" || strLX=="植物新品种权" || strLX=="生物医药新品种")
    {
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">根据《财政部 国家税务总局关于完善股权激励和技术入股有关所得税政策的通知》（财税〔2016〕101 号），%s对应的个人所得税可以</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">递延</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">至</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">股权转让</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">时缴纳</span></p>",
                        strLX.toStdString().c_str());
        m_strList.append(strTemp);
    }
    strTemp.sprintf("<p>3）印花税："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">无形资产出资涉及产权转移书据，按所载金额的</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">0.5‰</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">贴花为</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span></p>", djz*0.0005);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>注意公司方面还是按<strong style=\"color:#e8e810;\">0.25‰</strong>缴纳印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", djz*0.00025);
    m_strList.append(strTemp);

    m_strList.append("");
    strTemp.sprintf("<p>%s出资的流程如下：</p>", strLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>1）股东会决议："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">个人%s出资涉及公司股权结构变化的，需要经过公司</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">股东会</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">决议，经代表</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">2/3</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">以上表决权的股东通过</span></p>", strLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>2）%s评估："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">找有资质的评估机构对%s进行</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">评估</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，出具评估报告，确定出资价值</span></p>",
                    strLX.toStdString().c_str(), strLX.toStdString().c_str());
    m_strList.append(strTemp);
    strTemp.sprintf("<p>3）产权变更："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">将%s实际</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">交付</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">给接受出资的企业，做好交接手续；如涉及到过户的，需到相关部门办理产权</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">过户手续</span></p>",
                    strLX.toStdString().c_str());
    m_strList.append(strTemp);
    m_strList.append("<p>4）工商登记变更："
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">修改</span>"
                                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">公司章程</span>"
                                  "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，将出资方式、出资额及股权比例进行更新</span></p>");
    strTemp.sprintf("<p>5）财务入账："
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">将%s计入</span>"
                    "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无形资产</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">入账，借“无形资产”，贷“实收资本”</span></p>",
                    strLX.toStdString().c_str());
    m_strList.append(strTemp);
}

void Capital(const QMap<QString,double>& v, QStringList& m_strList, QString& error)
{

    double djz = v["capitalValue"];
    if (djz==0.0 && ((v["capitalKind"]==0) || (v["capitalKind"]==1) || (v["capitalKind"]==2) || (v["capitalKind"]==3)))
    {
        error = QString::fromUtf8("请输入出资价值");
        return;
    }


    m_strList.clear();

    if ((v["capitalKind"]==0))
        HBCZ(v, m_strList);
    else if ((v["capitalKind"]==1))
        ZQCZ(v, m_strList);
    else if ((v["capitalKind"]==2))
        FZ(v, m_strList);
    else if ((v["capitalKind"]==3))
        CZ(v, m_strList);
    else if ((v["capitalKind"]==4))
        CF(v, m_strList);
    else if ((v["capitalKind"]==5))
        SBCZ(v, m_strList, "生产设备");
    else if ((v["capitalKind"]==6))
        SBCZ(v, m_strList, ("原材料"));
    else if ((v["capitalKind"]==7))
        SBCZ(v, m_strList, "产成品");
    else if ((v["capitalKind"]==8))
        WXZCCZ(v, m_strList, "商标");
    else if ((v["capitalKind"]==9))
        WXZCCZ(v, m_strList, "专利");
    else if ((v["capitalKind"]==10))
        WXZCCZ(v, m_strList, "软件著作权");
    else if ((v["capitalKind"]==11))
        WXZCCZ(v, m_strList, "特许经营权");
    else if ((v["capitalKind"]==12))
        WXZCCZ(v, m_strList, "非专利技术");
    else if ((v["capitalKind"]==13))
        WXZCCZ(v, m_strList, "集成电路布图设计权");
    else if ((v["capitalKind"]==14))
        WXZCCZ(v, m_strList, "植物新品种权");
    else if ((v["capitalKind"]==15))
        WXZCCZ(v, m_strList, "生物医药新品种");





}

}
