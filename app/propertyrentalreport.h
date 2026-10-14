#pragma once
#include "smarttaxengine.h"
#include "historicalsmarttaxsupport.h"

// Issue #76: original qzfdlg.cpp text, SHA256
// b64e1e20b909a0b27eb5b5a74368025c007d9b67248816ba816ca08080eaadec.
// Only widget reads are adapted; numerical results come from the existing engine.
namespace PropertyRentalReport {
inline QString Original(const SmartTaxResult& result)
{
    if (!result.ok) return QString();
    using HistoricalSmartTaxSupport::GetCutZeroDouble;
    const auto v = result.inputsInYuan;
    QMap<QString,double> amounts;
    for (const auto& row : result.rows) amounts.insert(row.id,row.value);
    const double dyzj=v.value("rent"), dzj=dyzj*v.value("months");
    const int nMonthPay=int(v.value("months")), region=int(v.value("region"));
    const bool home=v.value("residential")==1, landlord=v.value("landlordPays")==1;
    const bool assessed=v.value("assessed")==1, m_bSJ=v.value("receipt")==1 && dyzj<1010;
    const double levyRate=v.value("levyRate"), drealzj=amounts.value("gross");
    const double m_dzzs=amounts.value("vat"), m_dfjs=amounts.value("surcharge");
    const double m_dfcs=amounts.value("property"), m_dyhs=amounts.value("stamp");
    const double m_dgs=amounts.value("incomeTax"), m_dhjjs=amounts.value("tax");
    const bool bjc800=drealzj-m_dzzs<4000 || qFuzzyCompare(drealzj-m_dzzs,4000.0);
    QString strTemp;
    QStringList m_strList;
    if (m_bSJ) // 不含税月租金1000元以内写收据入账的情形
    {
        if (dyzj <= 800.0f)
            strTemp.sprintf("<p>直接由个人<strong style=\"color:#f4550c;\">每月</strong>提供"
                            "<strong style=\"color:#e8e810;\">收据</strong>给公司，公司拿到收据直接作为"
                            "<strong style=\"color:#e3dfdc;\">白条入账</strong>，不开发票仅涉及到"
                            "<strong style=\"color:#e8e810;\">房产税</strong>：</p>");
        else
            strTemp.sprintf("<p>直接由个人<strong style=\"color:#f4550c;\">每月</strong>提供"
                            "<strong style=\"color:#e8e810;\">收据</strong>给公司，公司拿到收据直接作为"
                            "<strong style=\"color:#e3dfdc;\">白条入账</strong>，不开发票但涉及到"
                            "<strong style=\"color:#e8e810;\">房产税</strong>和"
                            "<strong style=\"color:#e8e810;\">个税</strong>：</p>");
        m_strList.append(strTemp);

        strTemp.sprintf("<p>缴房产税：<strong style=\"color:#e8e810;\">%.2f</strong> 元<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=", m_dfcs);
        strTemp += GetCutZeroDouble(dyzj);
        if (home)
            strTemp += "×4%÷2”</span></p>";
        else
            strTemp += "×12%÷2”</span></p>";
        m_strList.append(strTemp);

        if (dyzj > 800.0f)
        {
            strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=(", m_dgs);
            strTemp += GetCutZeroDouble(dyzj);
            strTemp += "-800-";
            strTemp += GetCutZeroDouble(m_dfcs);
            strTemp += ")×";
            if (home)
                strTemp += "10%”</span></p>";
            else
                strTemp += "20%”</span></p>";
            m_strList.append(strTemp);

            m_strList.append("");
            strTemp.sprintf("合计交税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，最终到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", m_dfcs+m_dgs, dyzj-m_dfcs-m_dgs);
            m_strList.append(strTemp);
            strTemp.sprintf("综合税率：<strong style=\"color:#f4550c;\">%.2f%%</strong></p>", (m_dfcs+m_dgs)/dyzj*100);
            m_strList.append(strTemp);
        }
    }
    else
    {
        if (landlord)
            strTemp.sprintf("<p>月租金<strong style=\"color:#d87819;\">%.2f</strong>元，每"
                            "<strong style=\"color:#d87819;\">%d</strong>个月收取一次租金为"
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong>元，按"
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong>元交税情况如下：</p>",
                            dyzj, nMonthPay, dyzj*nMonthPay, dyzj*nMonthPay);
        else
            strTemp.sprintf("<p>含税实际"
                            "<strong style=\"color:#01c5e0;\">月租金</strong>为：<strong style=\"color:#d87819;\">%.2f</strong>元，每"
                            "<strong style=\"color:#d87819;\">%d</strong>个月收取一次租金为"
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong>元，按"
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong>元交税情况如下：</p>",
                            drealzj/nMonthPay, nMonthPay, drealzj, drealzj);
        m_strList.append(strTemp);

        m_strList.append("");
        strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", m_dzzs);
        if (m_dzzs == 0.0)
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (月租金10万以下开普票免征增值税)</span>";
        else
        {
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=";
            if (landlord)
                strTemp += GetCutZeroDouble(dzj);
            else
                strTemp += GetCutZeroDouble(drealzj);
            if (home)
                strTemp += "÷(1+1.5%)×1.5%”</span>";
            else
                strTemp += "÷(1+3%)×3%”</span>"; // 26年改为了3%
        }
        strTemp += "</p>";
        m_strList.append(strTemp);

        if (m_dfjs == 0.0)
            strTemp.sprintf("<p>缴城市维护建设税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", m_dfjs);
        else
        {
            if (((landlord)?(dzj-m_dzzs):(drealzj-m_dzzs)) <= 100000.0f)
            {
                strTemp.sprintf("<p>缴城市维护建设税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=", m_dfjs);
                strTemp += GetCutZeroDouble(m_dzzs);
                switch (region)
                {
                case 0:
                    strTemp += "×7%÷2”</span></p>";
                    break;
                case 1:
                    strTemp += "×5%÷2”</span></p>";
                    break;
                case 2:
                    strTemp += "×1%÷2”</span></p>";
                    break;
                }
            }
            else
            {
                strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=", m_dfjs);
                strTemp += GetCutZeroDouble(m_dzzs);
                switch (region)
                {
                case 0:
                    strTemp += "×12%÷2”</span></p>";
                    break;
                case 1:
                    strTemp += "×10%÷2”</span></p>";
                    break;
                case 2:
                    strTemp += "×6%÷2”</span></p>";
                    break;
                }
            }
        }
        m_strList.append(strTemp);

        strTemp.sprintf("<p>缴房产税：<strong style=\"color:#e8e810;\">%.2f</strong> 元<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=", m_dfcs);
        if (m_dzzs > 0.0)
        {
            strTemp += "(";
            if (landlord)
                strTemp += GetCutZeroDouble(dzj);
            else
                strTemp += GetCutZeroDouble(drealzj);
            strTemp += "-";
            strTemp += GetCutZeroDouble(m_dzzs);
            strTemp += ")";
        }
        else
        {
            if (landlord)
                strTemp += GetCutZeroDouble(dzj);
            else
                strTemp += GetCutZeroDouble(drealzj);
        }
        if (home)
            strTemp += "×4%÷2”</span></p>";
        else
            strTemp += "×12%÷2”</span></p>";
        m_strList.append(strTemp);

        strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", m_dyhs);
        if (m_dyhs == 0.0)
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (个人出租住宅免征印花税)</span></p>";
        else
        {
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “=";
            if (m_dzzs > 0.0)
            {
                strTemp += "(";
                if (landlord)
                    strTemp += GetCutZeroDouble(dzj);
                else
                    strTemp += GetCutZeroDouble(drealzj);
                strTemp += "-";
                strTemp += GetCutZeroDouble(m_dzzs);
                strTemp += ")";
            }
            else
            {
                if (landlord)
                    strTemp += GetCutZeroDouble(dzj);
                else
                    strTemp += GetCutZeroDouble(drealzj);
            }
            strTemp += "×1‰÷2”</span></p>";
        }
        m_strList.append(strTemp);

        strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", m_dgs);
        if (m_dgs == 0.0f)
        {
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “(租金-增值税-城市维护建设税-房产税-印花税-800元)×";
            if (assessed)
                strTemp += "核定税率”</span></p>";
            else
            {
                if (home)
                    strTemp += "10%”</span></p>";
                else
                    strTemp += "20%”</span></p>";
            }
        }
        else
        {
            if (assessed)
            {
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> “个税核定征收=(";
                if (landlord)
                    strTemp += GetCutZeroDouble(dzj);
                else
                    strTemp += GetCutZeroDouble(drealzj);
                strTemp += "-";
                strTemp += GetCutZeroDouble(m_dzzs);
                strTemp += ")×";
                strTemp += GetCutZeroDouble(levyRate);
                strTemp += "%”</span></p>";
            }
            else
            {
                QString strTemp11;
                if (bjc800)
                {
                    if (landlord)
                    {
                        if (home)
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f-800元)×10%%”</span></p>",
                                              dzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                        else
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f-800元)×20%%”</span></p>",
                                              dzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                    }
                    else
                    {
                        if (home)
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f-800元)×10%%”</span></p>",
                                              drealzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                        else
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f-800元)×20%%”</span></p>",
                                              drealzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                    }
                }
                else
                {
                    if (landlord)
                    {
                        if (home)
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f)×80%%×10%%”</span></p>",
                                              dzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                        else
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f)×80%%×20%%”</span></p>",
                                              dzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                    }
                    else
                    {
                        if (home)
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f)×80%%×10%%”</span></p>",
                                              drealzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                        else
                            strTemp11.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> "
                                              "“(租金%.2f-增值税%.2f-城市维护建设税/附加税%.2f-房产税%.2f-印花税%.2f)×80%%×20%%”</span></p>",
                                              drealzj, m_dzzs, m_dfjs, m_dfcs, m_dyhs);
                    }
                }
                strTemp += strTemp11;
            }
        }
        m_strList.append(strTemp);

        m_strList.append("");
        strTemp.sprintf("合计交税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，最终到手："
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", m_dhjjs,
                        landlord?(dzj-m_dhjjs):(drealzj-m_dhjjs));
        m_strList.append(strTemp);
        if (landlord)
            strTemp.sprintf("综合税率：<strong style=\"color:#f4550c;\">%.2f%%</strong></p>", m_dhjjs/dzj*100);
        else
            strTemp.sprintf("综合税率：<strong style=\"color:#f4550c;\">%.2f%%</strong></p>", m_dhjjs/drealzj*100);
        m_strList.append(strTemp);
    }


    return m_strList.join(QString());
}
}
