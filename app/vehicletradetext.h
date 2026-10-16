#ifndef VEHICLETRADETEXT_H
#define VEHICLETRADETEXT_H
#include "smarttaxengine.h"
#include <QStringList>
// Generated presentation from qmmcdlg.cpp SHA256 13f11e6210e455e7f5e98c2cf8d5beafd1b0215e14b052c6dca0eff8079cbee3.
// Calculation remains exclusively SmartTaxEngine; do not copy account/invoice identities.
namespace VehicleTradeText {
inline double Value(const SmartTaxResult& r,const QString& id) {
    for(const auto& row:r.rows)if(row.id==id)return row.value;
    return 0;
}
inline QString GetZK(double dzk)
{
    QString strZK;
    if (dzk < 0.1)
    {
        int n = dzk*100.0;
        strZK = "零点";
        switch (n)
        {
        case 0:
            strZK = "零";
            break;
        case 1:
            strZK += "一";
            break;
        case 2:
            strZK += "二";
            break;
        case 3:
            strZK += "三";
            break;
        case 4:
            strZK += "四";
            break;
        case 5:
            strZK += "五";
            break;
        case 6:
            strZK += "六";
            break;
        case 7:
            strZK += "七";
            break;
        case 8:
            strZK += "八";
            break;
        case 9:
            strZK += "九";
            break;
        }
    }
    else
    {
        int n = dzk*10.0;
        switch (n)
        {
        case 0:
            break;
        case 1:
            strZK = "一";
            break;
        case 2:
            strZK = "二";
            break;
        case 3:
            strZK = "三";
            break;
        case 4:
            strZK = "四";
            break;
        case 5:
            strZK = "五";
            break;
        case 6:
            strZK = "六";
            break;
        case 7:
            strZK = "七";
            break;
        case 8:
            strZK = "八";
            break;
        case 9:
            strZK = "九";
            break;
        }

        n = dzk*100.0;
        n %= 10;
        switch (n)
        {
        case 0:
            break;
        case 1:
            strZK += "一";
            break;
        case 2:
            strZK += "二";
            break;
        case 3:
            strZK += "三";
            break;
        case 4:
            strZK += "四";
            break;
        case 5:
            strZK += "五";
            break;
        case 6:
            strZK += "六";
            break;
        case 7:
            strZK += "七";
            break;
        case 8:
            strZK += "八";
            break;
        case 9:
            strZK += "九";
            break;
        }
    }

    return strZK;
}
inline QStringList Purchase(const QMap<QString,double>& v,const SmartTaxResult& r) {
    QStringList paragraphs;QString strTemp;
    const double dmrjg=v["gross"], dzzs=Value(r,"credit"), dfjs=Value(r,"surchargeReduction"), dsds=Value(r,"incomeReduction");
    const int nfjssl=int(v["region"])==0?12:int(v["region"])==1?10:6;
    const bool bfjsjb=v["incomeRate"]==5, bycxkc=Value(r,"basis")<=5000000;
    const int nsdssl=int(v["incomeRate"]);
    const double dcz=v["residual"];
    const int nzjnx=int(v["years"]);


    if (dzzs > 0.0)
    {
        if (bfjsjb)
            strTemp.sprintf("<p>可抵增值税：<strong style=\"color:#e8e810;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (一般纳税人企业购入车辆取得专票按</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">13%%</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">抵扣)</span>，抵附加税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=增值税×%d%%÷2”</span></p>",
                            dzzs, dfjs, nfjssl);
        else
            strTemp.sprintf("<p>可抵增值税：<strong style=\"color:#e8e810;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> (一般纳税人企业购入车辆取得专票按</span>"
                            "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">13%%</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">抵扣)</span>，抵附加税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=增值税×%d%%”</span></p>",
                            dzzs, dfjs, nfjssl);
        paragraphs.append(strTemp);
    }
    else
    {
        if ((v["general"]==0))
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">小规模纳税人购入车辆，</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无法抵扣</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">增值税</span></p>");
        else if ((v["general"]==1) && (v["newCar"]==0))
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">二手车不能开具专票，</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无法抵扣</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">增值税</span></p>");
        else if ((v["general"]==1) && (v["specialInvoice"]==0) && (v["newCar"]==1))
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">购入车辆取得的是普票，</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无法抵扣</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">增值税</span></p>");
        paragraphs.append(strTemp);
    }

    if (bycxkc)
    {
        if (dzzs > 0.0)
            strTemp.sprintf("<p>可抵所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(%.2f-%.2f)×%d%%”</span></p>",
                            dsds, dmrjg, dzzs, nsdssl);
        else
            strTemp.sprintf("<p>可抵所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%”</span></p>",
                            dsds, dmrjg, nsdssl);
        paragraphs.append(strTemp);
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;font-weight:bold;\">注意</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：购车金额在</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">500万</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">以内的，可在当年所得税税前</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">一次性</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">扣除</span></p>");
        paragraphs.append(strTemp);
    }
    else
    {
        if (dzzs > 0.0)
            strTemp.sprintf("<p>可抵所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(%.2f-%.2f-%.2f)÷%d×%d%%”</span></p>",
                            dsds, dmrjg, dzzs, dcz, nzjnx, nsdssl);
        else
            strTemp.sprintf("<p>可抵所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(%.2f-%.2f)÷%d×%d%%”</span></p>",
                            dsds, dmrjg, dcz, nzjnx, nsdssl);
        paragraphs.append(strTemp);
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;font-weight:bold;\">注意</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：购车金额超</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">500万</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的，需根据</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">每年</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">折旧额</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(按平均年限法折旧)，来计算以上具体的所得税抵扣金额</span></p>");
        paragraphs.append(strTemp);
    }

    double dbx = v["annualVehicleCosts"]; // 报销的费用
    if (dbx > 0.0)
    {
        strTemp.sprintf("<p>公司养车费用一年为"
                        "<strong style=\"color:#e8e810;\">%.2f 元</strong>左右，该费用可直接报销入成本"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含保险/保养/维修/加油费/充电费/过路费/停车费等)</span></p>", dbx);
        paragraphs.append(strTemp);
    }

    if (dzzs+dfjs+dsds+dbx >= dmrjg)
    {
        if (dzzs > 0.0)
        {
            if (dbx > 0.0)
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                                "<strong style=\"color:#f4550c;\">%.2f</strong>元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f+%.2f+%.2f+%.2f)</span></p>",
                                dzzs+dfjs+dsds+dbx, dzzs, dfjs, dsds, dbx);
            else
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                                "<strong style=\"color:#f4550c;\">%.2f</strong>元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f+%.2f+%.2f)</span></p>",
                                dzzs+dfjs+dsds+dbx, dzzs, dfjs, dsds);
        }
        else
        {
            if (dbx > 0.0)
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                            "<strong style=\"color:#f4550c;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f+%.2f)</span></p>",
                            dzzs+dfjs+dsds+dbx, dsds, dbx);
            else
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                            "<strong style=\"color:#f4550c;\">%.2f</strong>元</p>",
                            dzzs+dfjs+dsds+dbx);
        }
    }
    else
    {
        QString strZK;
        double dzk = (dmrjg-(dzzs+dfjs+dsds+dbx))/dmrjg;
        strZK = GetZK(dzk);

        if (dzzs > 0.0)
        {
            if (dbx > 0.0)
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                            "<strong style=\"color:#f4550c;\">%.2f</strong>元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f+%.2f+%.2f+%.2f，相当于买车打</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">",
                            dzzs+dfjs+dsds+dbx, dzzs, dfjs, dsds, dbx);
            else
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                            "<strong style=\"color:#f4550c;\">%.2f</strong>元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f+%.2f+%.2f，相当于买车打</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">",
                            dzzs+dfjs+dsds+dbx, dzzs, dfjs, dsds);
        }
        else
        {
            if (dbx > 0.0)
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                            "<strong style=\"color:#f4550c;\">%.2f</strong>元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f+%.2f，相当于买车打</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">",
                            dzzs+dfjs+dsds+dbx, dsds, dbx);
            else
                strTemp.sprintf("<p><strong style=\"color:#01c5e0;\">总结</strong>：购车当年可整体抵"
                            "<strong style=\"color:#f4550c;\">%.2f</strong>元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(%.2f，相当于买车打</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">",
                            dzzs+dfjs+dsds+dbx, dsds);
        }
        strTemp += strZK;
        strTemp += "</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">折)</span></p>";
    }
    paragraphs.append(strTemp);


    return paragraphs;
}
inline QStringList Sale(const QMap<QString,double>& v,const SmartTaxResult& r) {
    QStringList paragraphs;
    const double dmcjg=v["gross"], dcz=v["residual"];


    double dzzs = Value(r,"vat");
    double dfjs = Value(r,"surcharge");
    int nfjssl  = 0;
    double dsds = Value(r,"incomeTax");
    QString strTemp;
    if ((v["general"]==0)) // 是小规模纳税人
    {
        if ((v["invoiceType"]==0))
            dzzs = Value(r,"vat"); // 3%%减按2%%征收
        else if ((v["invoiceType"]==1))
            dzzs = Value(r,"vat");
        else if ((v["invoiceType"]==2))
            dzzs = Value(r,"vat"); // 开3个点专票，就不能减按2%%征收，陶良升于2026-02-22修改
        else if ((v["invoiceType"]==3))
            dzzs = Value(r,"vat");

        switch (int(v["region"]))
        {
        case 0:
            dfjs = Value(r,"surcharge");
            nfjssl = 12;
            break;
        case 1:
            dfjs = Value(r,"surcharge");
            nfjssl = 10;
            break;
        case 2:
            dfjs = Value(r,"surcharge");
            nfjssl = 6;
            break;
        }

        if (((v["invoiceType"]==0) || (v["invoiceType"]==1)) && dmcjg-dzzs<=300000.0)
        {
            if ((v["invoiceType"]==0))
                strTemp.sprintf("<p>计算出的增值税为："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+3%%)×2%%”</span>"
                                "，附加税为："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            else
                strTemp.sprintf("<p>计算出的增值税为："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+1%%)×1%%”</span>"
                                "，附加税为："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            paragraphs.append(strTemp);
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">注意</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：如果季度销售额未超</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">30万</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">，以上增值税和附加税可享受</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">免征</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">优惠</span></p>");
            paragraphs.append(strTemp);
        }
        else
        {
            if ((v["invoiceType"]==0))
            {
                strTemp.sprintf("<p>缴增值税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+3%%)×2%%”</span>"
                                "，缴附加税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            }
            else if ((v["invoiceType"]==2))
            {
                strTemp.sprintf("<p>缴增值税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+3%%)×3%%”</span>"
                                "，缴附加税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            }
            else
            {
                strTemp.sprintf("<p>缴增值税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+1%%)×1%%”</span>"
                                "，缴附加税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            }
            paragraphs.append(strTemp);
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">注意</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">：以上增值税</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#ef63fc;font-weight:bold;\">不能</span>"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">享受免征优惠</span></p>");
            paragraphs.append(strTemp);
        }
    }
    else // 是一般纳税人
    {
        if (!(v["credited"]==1)) // 购进的时候没有抵扣过
            dzzs = Value(r,"vat"); // 3%%减按2%%征收
        else
            dzzs = Value(r,"vat");

        switch (int(v["region"]))
        {
        case 0:
            dfjs = Value(r,"surcharge");
            nfjssl = 12;
            break;
        case 1:
            dfjs = Value(r,"surcharge");
            nfjssl = 10;
            break;
        case 2:
            dfjs = Value(r,"surcharge");
            nfjssl = 6;
            break;
        }

        if ((v["incomeRate"]==5))
            dfjs = Value(r,"surcharge");

        if ((v["credited"]==1))
        {
            if ((v["incomeRate"]==5))
                strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+13%%)×13%%”</span>，"
                                "缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            else
                strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+13%%)×13%%”</span>，"
                                "缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
        }
        else
        {
            if ((v["incomeRate"]==5))
                strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+3%%)×2%%”</span>，"
                                "缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%÷2”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
            else
                strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f÷(1+3%%)×2%%”</span>，"
                                "缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=%.2f×%d%%”</span></p>",
                                dzzs, dmcjg, dfjs, dzzs, nfjssl);
        }
        paragraphs.append(strTemp);
    }

    int nsdssl = 0;
    if (dmcjg - dzzs - dcz > 0.0)
    {
        if ((v["incomeRate"]==25)) // 交企业所得税，不扣除增值税和附加税
        {
            dsds = Value(r,"incomeTax");
            nsdssl = 25;
        }
        else if ((v["incomeRate"]==15))
        {
            dsds = Value(r,"incomeTax");
            nsdssl = 15;
        }
        else if ((v["incomeRate"]==5))
        {
            dsds = Value(r,"incomeTax");
            nsdssl = 5;
        }

        strTemp.sprintf("<p>卖价高于残值，<strong style=\"color:#e8e810;\">差额</strong>的部分，计入应纳税所得额，缴企业所得税：</p>");
        paragraphs.append(strTemp);
        strTemp.sprintf("<p>公司<strong style=\"color:#ef63fc;\">盈利</strong>的情况下，"
                        "缴所得税约为：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">“=(卖出价格%.2f-增值税%.2f-残值%.2f)×%d%%”</span></p>",
                        dsds, dmcjg, dzzs, dcz, nsdssl);
        paragraphs.append(strTemp);

    }
    else
    {
        strTemp.sprintf("<p>卖价低于残值，<strong style=\"color:#f4550c;\">无需</strong>缴纳企业所得税</p>");
        paragraphs.append(strTemp);
    }


    return paragraphs;
}
inline QString Html(const SmartTaxRequest& request,const SmartTaxResult& result) {
    if(!result.ok)return QString();
    return (request.scenarioId=="vehicle-purchase"?Purchase(request.values,result):Sale(request.values,result)).join(QString());
}
}
#endif
