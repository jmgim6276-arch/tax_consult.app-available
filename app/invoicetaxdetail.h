#pragma once
#include "smarttaxengine.h"
#include <QMap>

// The presentation statements of original QKPJSDlg::Calc (source SHA256
// d147faed93d15ab521b28acbe127ebf6d508f926d1c1e1fde123bfaeddd6290a).
// All monetary values come from the existing engine result, never a second tax model.
namespace InvoiceTaxDetail {
inline double Value(const SmartTaxResult& result, const QString& id)
{
    for (const auto& row : result.rows) if (row.id == id) return row.value;
    return 0;
}
inline QString OriginalHtml(const SmartTaxResult& result, bool small)
{
    const auto v = result.inputsInYuan;
    const double dkphsje=v.value("gross"), dcbhsje=v.value("cost"), dfy=v.value("expenses");
    const double dzzs=Value(result,"vat"), dxxzzs=Value(result,"outputVat"), djxzzs=Value(result,"credit");
    const double dfjs=Value(result,"surcharge"), dyhs=Value(result,"stamp"), dsds=Value(result,"incomeTax");
    const double dfh=Value(result,"dividendTax"), dds=Value(result,"net"), total=Value(result,"tax");
    const int inputType=int(v.value("inputType"));
    const int nzzssl=small ? (v.value("invoiceType")==2 ? 3 : 1) : int(v.value("outputRate"));
    const int inputRates[]={13,9,6,3,1}, regionRates[]={12,10,6};
    const int njxzzssl=inputType>=0 && inputType<5 ? inputRates[inputType] : 0;
    const int nfjssl=regionRates[qBound(0,int(v.value("region")),2)], nsdssl=int(v.value("incomeRate"));
    const bool bfjsjb=small || nsdssl==5, byhsjb=bfjsjb;
    QStringList paragraphs;
    QString strTemp;
    if (dfy>0.0 && (!small))
        paragraphs.append("<p>暂不考虑入账费用"
                         "<strong style=\"color:#e8e810;\">抵扣</strong>的情况下，开这张发票的税费缴纳情况如下：</p>");

    if (dzzs > 0.0)
    {
        if (small)
            strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f÷(1+%d%%)×%d%%”)</span></p>", dzzs, dkphsje, nzzssl, nzzssl);
        else
        {
            if (djxzzs > 0.0) // 一般纳税人，并且进项是取得了专票
            {
                if (inputType < 5)
                    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=销项税额%.2f÷(1+%d%%)×%d%%-进项税额%.2f÷(1+%d%%)×%d%%”)</span></p>",
                                    dzzs, dkphsje, nzzssl, nzzssl, dcbhsje, njxzzssl, njxzzssl);
                else if (inputType == 6) // 农产品免税发票
                    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=销项税额%.2f÷(1+%d%%)×%d%%-进项税额%.2f×9%%”)</span></p>",
                                    dzzs, dkphsje, nzzssl, nzzssl, dcbhsje);
                else if (inputType == 7) // 农产品3%专票
                    strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=销项税额%.2f÷(1+%d%%)×%d%%-进项税额%.2f÷(1+3%%)×9%%”)</span></p>",
                                    dzzs, dkphsje, nzzssl, nzzssl, dcbhsje);
            }
            else
                strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f÷(1+%d%%)×%d%%”)</span></p>", dzzs, dkphsje, nzzssl, nzzssl);
        }
    }
    else
        strTemp.sprintf("<p>缴增值税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    paragraphs.append(strTemp);

    if (dfjs > 0.0)
    {
        if (bfjsjb)
            strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f×%d%%÷2”，暂不考虑教育费附加/地方教育附加减免优惠)</span></p>",
                            dfjs, dzzs, nfjssl);
        else
            strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=%.2f×%d%%”，暂不考虑教育费附加/地方教育附加减免优惠)</span></p>",
                            dfjs, dzzs, nfjssl);
    }
    else
        strTemp.sprintf("<p>缴附加税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    paragraphs.append(strTemp);

    if (dcbhsje > 0.0)
    {
        if (byhsjb)
            strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=(销售含税金额%.2f+成本含税金额%.2f)×0.3‰÷2”)</span></p>",
                            dyhs, dkphsje, dcbhsje);
        else
            strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=(销售含税金额%.2f+成本含税金额%.2f)×0.3‰”)</span></p>",
                            dyhs, dkphsje, dcbhsje);
    }
    else
    {
        if (byhsjb)
            strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=销售含税金额%.2f×0.3‰÷2”)</span></p>", dyhs, dkphsje);
        else
            strTemp.sprintf("<p>缴印花税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(“=销售含税金额%.2f×0.3‰”)</span></p>", dyhs, dkphsje);
    }
    paragraphs.append(strTemp);

    if (dsds > 0.0f)
    {
        if (small) // 小规模
        {
            strTemp.sprintf("<p>缴所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                            "(“=(销售含税金额%.2f-增值税%.2f-附加税%.2f-印花税%.2f-成本含税金额%.2f-费用金额%.2f)×%d%%”)</span></p>",
                            dsds, dkphsje, dzzs, dfjs, dyhs, dcbhsje, dfy, nsdssl);
        }
        else
        {
            strTemp.sprintf("<p>缴所得税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                            "(“=[(销售含税金额%.2f-销项税额%.2f)-附加税%.2f-印花税%.2f-(成本含税金额%.2f-进项税额%.2f)-费用金额%.2f]×%d%%”)</span></p>",
                            dsds, dkphsje, dxxzzs, dfjs, dyhs, dcbhsje, djxzzs, dfy, nsdssl);
        }
    }
    else
        strTemp.sprintf("<p>缴所得税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    paragraphs.append(strTemp);

    if (dfh > 0.0f)
    {
        if (small) // 小规模
        {
            strTemp.sprintf("<p>缴分红个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                            "(“=(销售含税金额%.2f-增值税%.2f-附加税%.2f-印花税%.2f-成本含税金额%.2f-费用金额%.2f)×(1-%d%%)×20%%”)</span></p>",
                            dfh, dkphsje, dzzs, dfjs, dyhs, dcbhsje, dfy, nsdssl);
        }
        else
        {
            strTemp.sprintf("<p>缴分红个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">"
                            "(“=[(销售含税金额%.2f-销项税额%.2f)-附加税%.2f-印花税%.2f-(成本含税金额%.2f-进项税额%.2f)-费用金额%.2f]×(1-%d%%)×20%%”)</span></p>",
                            dfh, dkphsje, dxxzzs, dfjs, dyhs, dcbhsje, djxzzs, dfy, nsdssl);
        }
    }
    else
        strTemp.sprintf("<p>缴分红个税：<strong style=\"color:#e8e810;\">0</strong> 元</p>");
    paragraphs.append(strTemp);

    strTemp.sprintf("<p>合计缴税：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", total);
    paragraphs.append(strTemp);

    strTemp.sprintf("<p>综和税负：<strong style=\"color:#f4550c;\">%.2f%%</strong></p>", (total)/dkphsje*100.0);
    paragraphs.append(strTemp);

    strTemp.sprintf("<p>最终到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dds);
    paragraphs.append(strTemp);

    return paragraphs.join("\n");
}
inline QString Help(const QString& key)
{
    static const QMap<QString,QString> tips = {
        {"label_titletip", QString::fromUtf8(R"HELP(输入开票金额，
以及输入对应采购的成本发票金额，
以及相关联的其他费用，
测算开票需要缴纳的税费)HELP")},
        {"pushButton_goto", QString::fromUtf8(R"HELP(点击前往【个体户算税】功能模块)HELP")},
        {"radioButton_ybqy", QString::fromUtf8(R"HELP(指的是非高新企业和非小微企业，
企业所得税按25%缴纳)HELP")},
        {"radioButton_gxqy", QString::fromUtf8(R"HELP(指拿到了高新技术企业资质，
企业所得税按15%缴纳)HELP")},
        {"radioButton_xwqy", QString::fromUtf8(R"HELP(小型微利企业，即满足335三个条件：
1)企业员工平均人数不超300人，注意包含正式工和临时工
2)企业年利润不超300万
3)账面上资产总额不超5000万

同时满足这3个条件即为小微企业
小微企业如果同时又是高新企业，所得税按最低5%缴纳)HELP")},
        {"radioButton_xgmnsr", QString::fromUtf8(R"HELP(小规模纳税人，
季度销售额未超30万，
开普票可以享受增值税免征的优惠

另外小规模纳税人还能享受“简易计税”的优惠，
即增值税可按3%征收，
现行阶段还能享受减按1%的优惠)HELP")},
        {"radioButton_ybnsr", QString::fromUtf8(R"HELP(一般纳税人的增值税采取的是一般计税，
增值税税率比小规模企业要更高)HELP")},
        {"label_qysx_tip", QString::fromUtf8(R"HELP(不同的企业属性，
在缴纳企业所得税时，
对应的税率不同)HELP")},
        {"label_qylx_tip", QString::fromUtf8(R"HELP(小规模纳税人和一般纳税人，
增值税的缴纳方式存在差异

1）小规模纳税人
小规模可以享受“简易计税”，
开票税率为3%，
现行阶段还能享受减按1%的优惠，
即按1%来征收；

小规模企业还能享受季度销售额未超30万，
开普票增值税免征的优惠

2）一般纳税人
一般纳税人采取的是“一般计税”，
开票税率为13%、9%、6%，
但可享受“进项抵扣”的政策，
即采购取得的进项专票，
其税额可在缴纳增值税时，
能够进行抵扣

如何区分企业是小规模还是一般纳税人？可通过开票税率进行区分：
1）小规模纳税人是开3%的发票，可以减按1%开具
2）一般纳税人是开具13%、9%、6%的发票)HELP")},
        {"label_kphsje_tip", QString::fromUtf8(R"HELP(对外销售开具了发票，
将相应发票的含税金额填写在这里)HELP")},
        {"label_xskplx_tip", QString::fromUtf8(R"HELP(请选择销售发票的类型)HELP")},
        {"label_cbhsje_tip", QString::fromUtf8(R"HELP(如果销售产品，
对应的有采购物料成本，
将成本发票的含税金额，
填写在这里)HELP")},
        {"label_cbfplx_tip", QString::fromUtf8(R"HELP(请选择成本发票的类型

如果拿到的是专票，
请选择对应税率的专票

如果拿到的是普通发票，
税额部分不为0，
请选择“普通发票”

免税农产品发票中，
“浅加工”指的是类似如采购土豆，
然后直接将土豆运输到集贸市场销售这种方式；
“深加工”指的是类似如采购土豆，
加工成薯片再进行销售的这种模式)HELP")},
        {"label_fy_tip", QString::fromUtf8(R"HELP(指的是围绕此次销售而产生的其他费用，
如差旅费、业务招待费、业务宣传费等

注意能入账的费用，
也必须取得相应的发票，
这里填写的是“含税金额”)HELP")},
        {"label_dqtip", QString::fromUtf8(R"HELP(不同地区缴纳的附加税税率有区别)HELP")},
    };
    return tips.value(key);
}
}
