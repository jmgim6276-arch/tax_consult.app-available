// Adapted from supplied cwtjzx.cpp; report branches and wording preserved.
#include "historicalclosuresource.h"
#include <QCoreApplication>
#include <QFileInfo>
#include <QDir>
#include <vector>
#include <QTextStream>
#include "historicalsmarttaxsupport.h"
using namespace HistoricalSmartTaxSupport;
#include <QDebug>

bool HistoricalClosureSource::GenerateReport(double &dhbzj, double &dyszk, double &dch, double &dgdzc, double &dwxzc, double &dqtysk,
                             double &ddqjk, double &dcqjk, double &dyfzk, double &dyfzgxc, double &dyjsf, double &dqtyfk,
                             double &dsszb, double &dzbgj, double &dyygj, double &dwfplr,
                             double& dzchj, double& dfzhj,
                             ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString &strPyPath, QString &strHtmlPath, QString &strError)
{
    m_dhbzj  = dhbzj;
    m_dyszk  = dyszk;
    m_dch    = dch;
    m_dgdzc  = dgdzc;
    m_dwxzc  = dwxzc;
    m_dqtysk = dqtysk;

    m_ddqjk   = ddqjk;
    m_dcqjk   = dcqjk;
    m_dyfzk   = dyfzk;
    m_dyfzgxc = dyfzgxc;
    m_dyjsf   = dyjsf;
    m_dqtyfk  = dqtyfk;

    m_dsszb  = dsszb;
    m_dzbgj  = dzbgj;
    m_dyygj  = dyygj;
    m_dwfplr = dwfplr;

    m_dzchj = dzchj;
    m_dfzhj = dfzhj;

    m_eqylx = eqylx;
    m_eqysx = eqysx;

    QString strLine;
    vector<QString> vecAllChart, vecAllScript, vecAllLine;
    vecAllLine.push_back("<!DOCTYPE html>");
    vecAllLine.push_back("<html lang=\"zh-CN\">");
    vecAllLine.push_back("");
    vecAllLine.push_back("<head>");
    vecAllLine.push_back("    <meta charset=\"UTF-8\">");
    strLine = "    <title>企业注销清账分析报告</title>";
    vecAllLine.push_back(CWTJ_Base::GetZXHtml());
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</head>");
    vecAllLine.push_back("");

    vecAllLine.push_back("<body>");
    vecAllLine.push_back("    <div class=\"container\">");
    vecAllLine.push_back("        <div class=\"header\">");
    vecAllLine.push_back("            <div class=\"logo\">企业注销清账分析报告</div>");
    vecAllLine.push_back("            <p class=\"sub-title\">—— 原则上在注销时，资产负债表上只保留<strong>货币资金</strong>、<strong>实收资本</strong>、<strong>未分配利润</strong>3个科目，其他科目需要清理掉 ——</p>");
    vecAllLine.push_back("        </div>");
    vecAllLine.push_back("");

#if 1
    if (!ShowAllData(vecAllChart, vecAllLine, vecAllScript, strError))
        return false;

    if (!DealHBZJ(vecAllChart, vecAllLine, vecAllScript, strError))
        return false;

    if (m_dyszk != 0.0f)
        if (!DealYSZK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dch > 0.0f)
        if (!DealCH(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dgdzc > 10.0f)
        if (!DealGDZC(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dwxzc > 0.0f)
        if (!DealWXZC(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dqtysk != 0.0f)
        if (!DealQTYSK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_ddqjk != 0.0f)
        if (!DealDQJK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dcqjk != 0.0f)
        if (!DealCQJK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dyfzk != 0.0f)
        if (!DealYFZK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dyfzgxc != 0.0f)
        if (!DealYFZGXC(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dyjsf != 0.0f)
        if (!DealYJSF(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, edq, strError))
            return false;

    if (m_dqtyfk != 0.0f)
        if (!DealQTYFK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dsszb != 0.0f)
        if (!DealSSZB(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;

    if (m_dzbgj != 0.0f)
        if (!DealZBGJ(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
            return false;
#endif

    if (m_dyygj+m_dwfplr != 0.0f)
        if (!DealYYGJAndWFPLR(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError))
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

bool HistoricalClosureSource::ShowAllData(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString>& vecAllScript, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-bars text-primary mr-3\"></i>关键科目一览");
    vecAllLine.push_back("                <span class=\"text-sm text-gray-600 ml-2\">（单位：元）</span>");
    vecAllLine.push_back("            </h1>");

    int nColCount = 0;
    if (m_dhbzj!=0.0f || m_dyszk!=0.0f || m_dch!=0.0f || m_dgdzc!=0.0f || m_dwxzc!=0.0f || m_dqtysk!=0.0f)
        ++nColCount;
    if (m_ddqjk!=0.0f || m_dcqjk!=0.0f || m_dyfzk!=0.0f || m_dyfzgxc!=0.0f || m_dyjsf!=0.0f || m_dqtyfk!=0.0f)
        ++nColCount;
    if (m_dsszb!=0.0f || m_dzbgj!=0.0f || m_dyygj!=0.0f || m_dwfplr!=0.0f)
        ++nColCount;
    QString strColCount;
    strColCount.sprintf("%d", nColCount);
    vecAllLine.push_back("            <div class=\"grid grid-cols-1 md:grid-cols-" + strColCount + " gap-6\">");

    QStringList lstName;
    vector<double> vecValue;
    vector<QString> vecReturn;
    if (m_dhbzj!=0.0f || m_dyszk!=0.0f || m_dch!=0.0f || m_dgdzc!=0.0f || m_dwxzc!=0.0f || m_dqtysk!=0.0f)
    {
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow\">\n"
                             "                    <div class=\"flex items-center mb-2 section-header pb-3\">\n"
                             "                        <i class=\"fa fa-money text-primary text-2xl mr-3\"></i>\n"
                             "                        <h2 class=\"text-xl font-bold text-primary\">资产</h2>\n"
                             "                    </div>");
        lstName.clear();
        vecValue.clear();
        lstName = QStringList{"货币资金", "应收账款", "存货", "固定资产", "无形资产", "其他应收款"};
        vecValue.push_back(m_dhbzj);
        vecValue.push_back(m_dyszk);
        vecValue.push_back(m_dch);
        vecValue.push_back(m_dgdzc);
        vecValue.push_back(m_dwxzc);
        vecValue.push_back(m_dqtysk);
        vecReturn = CWTJ_Base::GetZXTableHtml(lstName, vecValue);
        for (QString str : vecReturn)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>");
    }
    if (m_ddqjk!=0.0f || m_dcqjk!=0.0f || m_dyfzk!=0.0f || m_dyfzgxc!=0.0f || m_dyjsf!=0.0f || m_dqtyfk!=0.0f)
    {
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow\">\n"
                             "                    <div class=\"flex items-center mb-2 section-header pb-3\">\n"
                             "                        <i class=\"fa fa-university text-primary text-2xl mr-3\"></i>\n"
                             "                        <h2 class=\"text-xl font-bold text-primary\">负债</h2>\n"
                             "                    </div>");
        lstName.clear();
        vecValue.clear();
        lstName = QStringList{"短期借款", "长期借款", "应付账款", "应付职工薪酬", "应交税费", "其他应付款"};
        vecValue.push_back(m_ddqjk);
        vecValue.push_back(m_dcqjk);
        vecValue.push_back(m_dyfzk);
        vecValue.push_back(m_dyfzgxc);
        vecValue.push_back(m_dyjsf);
        vecValue.push_back(m_dqtyfk);
        vecReturn = CWTJ_Base::GetZXTableHtml(lstName, vecValue);
        for (QString str : vecReturn)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>");
    }
    if (m_dsszb!=0.0f || m_dzbgj!=0.0f || m_dyygj!=0.0f || m_dwfplr!=0.0f)
    {
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow\">\n"
                             "                    <div class=\"flex items-center mb-2 section-header pb-3\">\n"
                             "                        <i class=\"fa fa-users text-primary text-2xl mr-3\"></i>\n"
                             "                        <h2 class=\"text-xl font-bold text-primary\">所有者权益</h2>\n"
                             "                    </div>");
        lstName.clear();
        vecValue.clear();
        lstName = QStringList{"实收资本", "资本公积", "盈余公积", "未分配利润"};
        vecValue.push_back(m_dsszb);
        vecValue.push_back(m_dzbgj);
        vecValue.push_back(m_dyygj);
        vecValue.push_back(m_dwfplr);
        vecReturn = CWTJ_Base::GetZXTableHtml(lstName, vecValue);
        for (QString str : vecReturn)
        {
            vecAllLine.push_back(str);
        }
        vecAllLine.push_back("                </div>");
    }
    vecAllLine.push_back("            </div>\n"
                         "        </div>");

    return true;
}

bool HistoricalClosureSource::DealHBZJ(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError)
{
    if (m_dhbzj == 0.0f)
        return Deal0HBZJ(vecAllChart, vecAllLine, vecAllScript, strError);
    else
        return DealNHBZJ(vecAllChart, vecAllLine, vecAllScript, strError);

    return true;
}

bool HistoricalClosureSource::Deal0HBZJ(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-rmb text-primary mr-3\"></i>货币资金处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（0 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                企业注销时货币资金为 0，代表现金及银行存款已全部用于前期支出，但仍需按法定流程完成其他资产处置、负债清偿、税务清算及工商注销等工作，确保注销程序合法合规，以下是处置流程："
                         "            </p>");

    int nColCount = 2;
    if (m_dyszk==0.0f && m_dch==0.0f && m_dgdzc==0.0f && m_dwxzc==0.0f && m_dqtysk==0.0f)
        nColCount = 3;
    QString strColCount;
    strColCount.sprintf("%d", nColCount);
    vecAllLine.push_back("            <div class=\"grid md:grid-cols-" + strColCount + " gap-6 mt-5 mb-10\">");

    vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-4\">\n"
                         "                        <div class=\"w-8 h-8 bg-main text-white rounded-full flex items-center justify-center mr-3 font-bold\">1</div>\n"
                         "                        <h3 class=\"text-lg font-semibold text-dark\">核实资金为 0 的真实性</h3>\n"
                         "                    </div>\n"
                         "                    <ul class=\"text-gray-600 space-y-2 pl-11\">");
    Get0HBZJItem("核对银行对账单与财务账簿，确认无未达账项", vecAllLine);
    Get0HBZJItem("检查是否存在账务处理错误，如错记、漏记资金流水", vecAllLine);
    Get0HBZJItem("确认所有资金支出均有合法凭证，如付款单据、合同等", vecAllLine);
    vecAllLine.push_back("                    </ul>\n"
                         "                </div>");

    if (m_dyszk!=0.0f || m_dch!=0.0f || m_dgdzc!=0.0f || m_dwxzc!=0.0f || m_dqtysk!=0.0f)
    {
        vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                             "                    <div class=\"flex items-center mb-4\">\n"
                             "                        <div class=\"w-8 h-8 bg-main text-white rounded-full flex items-center justify-center mr-3 font-bold\">2</div>\n"
                             "                        <h3 class=\"text-lg font-semibold text-dark\">处置剩余资产</h3>\n"
                             "                    </div>\n"
                             "                    <ul class=\"text-gray-600 space-y-2 pl-11\">");
        if (m_dyszk != 0.0f)
            Get0HBZJItem("应收账款：催收可收回款项，无法收回部分按规定核销", vecAllLine);
        if (m_dqtysk != 0.0f)
            Get0HBZJItem("其他应收款：核实款项性质（如股东借款、押金等），限期收回；确实无法收回的，履行审批程序后核销", vecAllLine);
        if (m_dch != 0.0f)
            Get0HBZJItem("存货：通过变卖、转让等方式处置，确认处置损益；变质或无价值存货按报废流程处理", vecAllLine);
        if (m_dgdzc != 0.0f)
            Get0HBZJItem("固定资产：拍卖、出售或报废，完成资产清理流程；处置时需核对账面原值、累计折旧及净值", vecAllLine);
        if (m_dwxzc != 0.0f)
            Get0HBZJItem("无形资产：如专利、商标等，可通过转让、许可使用等方式处置；无实际价值的，按规定进行减值或核销处理", vecAllLine);
        vecAllLine.push_back("                    </ul>\n"
                             "                </div>");
    }

    vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-4\">\n"
                         "                        <div class=\"w-8 h-8 bg-main text-white rounded-full flex items-center justify-center mr-3 font-bold\">"
                         + (QString)((nColCount==3)?"2":"3") + "</div>\n"
                         "                        <h3 class=\"text-lg font-semibold text-dark\">清偿全部负债</h3>\n"
                         "                    </div>\n"
                         "                    <ul class=\"text-gray-600 space-y-2 pl-11\">");
    Get0HBZJItem("优先支付职工薪酬、社保及法定补偿金", vecAllLine);
    if (m_dyjsf > 0.0f)
        Get0HBZJItem("结清应交税费及滞纳金，获取税务清税证明", vecAllLine);
    if (m_dyfzk>0.0f && (m_ddqjk>0.0f||m_dcqjk>0.0f||m_dqtyfk>0.0f))
        Get0HBZJItem("偿还应付账款、借款等其他债务，留存清偿凭证", vecAllLine);
    else if (m_ddqjk>0.0f || m_dcqjk>0.0f || m_dqtyfk>0.0f)
        Get0HBZJItem("偿还借款等相关债务，留存清偿凭证", vecAllLine);
    else if (m_dyfzk > 0.0f)
        Get0HBZJItem("偿还应付账款等相关债务，留存清偿凭证", vecAllLine);
    else
        Get0HBZJItem("偿还其他债务，留存清偿凭证", vecAllLine);
    vecAllLine.push_back("                    </ul>\n"
                         "                </div>");

    vecAllLine.push_back("                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-4\">\n"
                         "                        <div class=\"w-8 h-8 bg-main text-white rounded-full flex items-center justify-center mr-3 font-bold\">"
                         + (QString)((nColCount==3)?"3":"4") + "</div>\n"
                         "                        <h3 class=\"text-lg font-semibold text-dark\">完成注销手续</h3>\n"
                         "                    </div>\n"
                         "                    <ul class=\"text-gray-600 space-y-2 pl-11\">");
    Get0HBZJItem("编制清算报告，经股东或股东会审议通过", vecAllLine);
    Get0HBZJItem("携带清税证明、清算报告等材料办理工商注销", vecAllLine);
    Get0HBZJItem("注销银行账户、社保账户等，归档全部清算资料", vecAllLine);
    vecAllLine.push_back("                    </ul>\n"
                         "                </div>\n"
                         "            </div>");

    vecAllLine.push_back("            <div class=\"bg-white rounded-xl card-shadow p-6 hover-lift border-t-4 border-accent\">\n"
                         "                <h2 class=\"text-xl font-bold text-dark mb-4 flex items-center\">\n"
                         "                    <i class=\"fa fa-warning text-amber-500 mr-2\"></i>\n"
                         "                    重要注意事项\n"
                         "                </h2>\n"
                         "                <div class=\"grid md:grid-cols-3 gap-4 text-gray-600\">");
    Get0HBZJAttention("所有处置步骤需留存书面文件，包括会议决议、合同、凭证等，保存期不少于 10 年", vecAllLine);
    Get0HBZJAttention("若存在未清偿债务，需按法定程序处理，不得擅自注销，避免法律风险", vecAllLine);
    Get0HBZJAttention("非货币资产处置需按税法规定申报纳税，确保税务合规", vecAllLine);
    vecAllLine.push_back("                </div>\n"
                         "            </div>\n"
                         "        </div>");

    return true;
}

void HistoricalClosureSource::Get0HBZJAttention(QString str, vector<QString> &vecAllLine)
{
    vecAllLine.push_back("                    <div class=\"flex items-start p-3 bg-gray-50 rounded-lg\">\n"
                         "                        <i class=\"fa fa-file-text text-accent mt-1 mr-3\"></i>\n"
                         "                        <p>" + str + "</p>\n"
                         "                    </div>");
}

void HistoricalClosureSource::Get0HBZJItem(QString str, vector<QString>& vecAllLine)
{
    vecAllLine.push_back("                        <li class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-accent mt-1 mr-2\"></i>\n"
                         "                            <span>" + str + "</span>\n"
                         "                        </li>");
}

bool HistoricalClosureSource::DealNHBZJ(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-rmb text-primary mr-3\"></i>货币资金处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dhbzj) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置流程及顺序\n"
                         "            </h2>");

    vecAllLine.push_back("            <div class=\"grid md:grid-cols-2 gap-6 mt-5 mb-6\">");
    QStringList lstSubContent;
    GetNHBZJItem(1, "支付清算费用", "优先使用货币资金支付注销过程中产生的清算费用，包括但不限于：清算人员报酬、公告费、审计费、法律咨询费等必要支出。", lstSubContent, vecAllLine);
    GetNHBZJItem(2, "清偿职工相关款项", "支付职工工资、医疗补助、伤残补助、抚恤费用，以及应当划入职工个人账户的基本养老保险、基本医疗保险费用和法定补偿金。", lstSubContent, vecAllLine);
    GetNHBZJItem(3, "缴纳所欠税款", "结清企业所欠各项税款（包括企业所得税、增值税、印花税等）及滞纳金、罚款。", lstSubContent, vecAllLine);
    GetNHBZJItem(4, "偿还其他债务", "清偿剩余其他债务，包括应付账款、银行借款、其他应付款等。", lstSubContent, vecAllLine);
    lstSubContent.append("有限责任公司按照股东的出资比例分配");
    lstSubContent.append("股份有限公司按照股东持有的股份比例分配");
    lstSubContent.append("涉及的个人所得税或企业所得税按相关税法规定处理");
    GetNHBZJItem(5, "分配剩余财产", "完成上述所有支付和清偿后，若仍有货币资金剩余，按以下原则分配：", lstSubContent, vecAllLine);
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("            <div class=\"flex items-center mb-2\">\n"
                         "                <i class=\"fa fa-info-circle text-secondary mr-2\"></i>\n"
                         "                <p class=\"font-medium text-gray-600\">备注说明</p>\n"
                         "            </div>\n"
                         "            <div class=\"grid grid-cols-1 md:grid-cols-2 gap-x-8 gap-y-2 text-sm text-gray-500\">");
    GetNHBZJAttention(1, "上述处置流程严格遵循《中华人民共和国公司法》及相关法律法规规定", vecAllLine);
    GetNHBZJAttention(2, "所有资金支付需保留完整凭证，包括付款记录、收款确认、税务凭证等", vecAllLine);
    GetNHBZJAttention(3, "分配剩余财产时，应先完成税务清算并取得税务机关的注销证明", vecAllLine);
    GetNHBZJAttention(4, "处置过程需经股东会或股东大会决议通过，并留存相关文件备查", vecAllLine);
    vecAllLine.push_back("            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

void HistoricalClosureSource::GetNHBZJAttention(int nIndex, QString str, vector<QString> &vecAllLine)
{
    QString strIndex;
    strIndex.sprintf("%d） ", nIndex);
    vecAllLine.push_back("                <div class=\"flex items-start\">\n"
                         "                    <span class=\"inline-block w-5 text-center mr-2 mt-0.5\">" + strIndex + "</span>\n"
                         "                    <span>" + str + "</span>\n"
                         "                </div>");
}

void HistoricalClosureSource::GetNHBZJItem(int nIndex, QString strTitle, QString strContent, QStringList& lstSubContent, vector<QString> &vecAllLine)
{
    QString strColor;
    switch (nIndex)
    {
    case 1:
        strColor = "blue";
        break;
    case 2:
        strColor = "green";
        break;
    case 3:
        strColor = "amber";
        break;
    case 4:
        strColor = "purple";
        break;
    case 5:
        strColor = "red";
        break;
    default:
        break;
    }
    QString strIndex;
    strIndex.sprintf("%d", nIndex);
    if (nIndex < 5)
        vecAllLine.push_back("                <div class=\"p-5 bg-" + strColor + "-50 rounded-lg border border-" + strColor + "-100 transition-all hover:shadow-md\">");
    else
        vecAllLine.push_back("                <div class=\"p-5 bg-" + strColor + "-50 rounded-lg border border-" + strColor + "-100 transition-all hover:shadow-md md:col-span-2\">");
    vecAllLine.push_back("                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-8 h-8 bg-primary text-white rounded-full flex items-center justify-center mr-4 mt-1\">" + strIndex + "</div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-lg font-semibold text-primary mb-2\">" + strTitle + "</h3>\n"
                         "                            <p class=\"text-gray-600\">\n"
                         "                                " + strContent + "\n"
                         "                            </p>");
    if (!lstSubContent.empty())
    {
        vecAllLine.push_back("                            <ul class=\"list-disc pl-5 text-gray-600 space-y-1\">");
        for (int i=0; i<lstSubContent.count(); ++i)
        {
            vecAllLine.push_back("                                <li>" + lstSubContent.at(i) + "</li>");
        }
        vecAllLine.push_back("                            </ul>");
    }
    vecAllLine.push_back("                        </div>\n"
                         "                    </div>\n"
                         "                </div>");
}

bool HistoricalClosureSource::DealYSZK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    if (m_dyszk > 0.0f)
        return DealPositiveYSZK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
    else
        return DealNegativeYSZK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
}

bool HistoricalClosureSource::DealPositiveYSZK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-credit-card text-primary mr-3\"></i>应收账款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyszk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                应收账款处置需遵循「先核实催收、再核销清算」的原则，优先通过合法方式收回款项用于清偿债务；确认为无法收回的部分，需按税法规定提供完整证据链，完成税前扣除后核销，确保注销流程合规。"
                         "            </p>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-5 mt-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置流程及顺序（共5步）\n"
                         "            </h2>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">1</div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-lg font-semibold text-primary mb-3\">债权信息全面核实</h3>\n"
                         "                            <ul class=\"text-gray-600 space-y-2 pl-5 list-disc text-sm\">\n"
                         "                                <li>整理应收账款明细，按债务人分类（关联方/非关联方），明确每笔欠款的形成时间、合同编号、账期约定</li>\n"
                         "                                <li>与债务人逐一核对欠款金额，获取书面确认函（如债务人拒绝确认，需留存对账沟通记录，包括邮件、函件回执）</li>\n"
                         "                                <li>核查是否存在资金回流（如通过关联方“回款”后又转出），调取银行流水、转账凭证排除虚开或虚假债权风险</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">2</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h3 class=\"text-lg font-semibold text-primary mb-3\">多渠道合法催收</h3>\n"
                         "                            <div class=\"uniform-gray-area grid md:grid-cols-2 gap-4 text-gray-600 mb-1\">\n"
                         "                                <div class=\"p-4 bg-light rounded-lg my-2\">\n"
                         "                                    <p class=\"font-medium mb-2 flex items-center\"><i class=\"fa fa-envelope-o text-primary mr-2\"></i>书面催收</p>\n"
                         "                                    <p class=\"text-sm\">发送《催款函》并通过EMS邮寄，留存快递底单及妥投证明；逾期1个月未回复的，发送《律师函》</p>\n"
                         "                                </div>\n"
                         "                                <div class=\"p-4 bg-light rounded-lg my-2\">\n"
                         "                                    <p class=\"font-medium mb-2 flex items-center\"><i class=\"fa fa-phone text-primary mr-2\"></i>口头催收</p>\n"
                         "                                    <p class=\"text-sm\">每次电话/面谈催收需记录时间、参与人、沟通内容，重要事项需形成《催收笔录》并由双方签字</p>\n"
                         "                                </div>\n"
                         "                                <div class=\"p-4 bg-light rounded-lg md:col-span-2 my-2\">\n"
                         "                                    <p class=\"font-medium mb-2 flex items-center\"><i class=\"fa fa-gavel text-primary mr-2\"></i>司法催收</p>\n"
                         "                                    <p class=\"text-sm\">对恶意拖欠或失联的债务人，向法院提起诉讼或申请支付令，留存起诉状、法院传票、判决书等法律文书</p>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">3</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h3 class=\"text-lg font-semibold text-primary mb-3\">收回款项优先清偿债务</h3>\n"
                         "                            <p class=\"text-gray-600 mb-3\">收回的应收账款需按以下顺序使用，确保符合清算法规要求：</p>\n"
                         "                            <div class=\"uniform-gray-area bg-light rounded-lg p-5 grid md:grid-cols-2 gap-1\">\n"
                         "                                <div class=\"flex items-start my-1\">\n"
                         "                                    <span class=\"flex-shrink-0 w-5 h-5 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 text-xs "
                         "font-medium\">1</span>\n"
                         "                                    <span class=\"text-gray-600 text-sm\">支付清算费用（清算人员报酬、审计费、律师费等）</span>\n"
                         "                                </div>\n"
                         "                                <div class=\"flex items-start my-1\">\n"
                         "                                    <span class=\"flex-shrink-0 w-5 h-5 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 text-xs "
                         "font-medium\">2</span>\n"
                         "                                    <span class=\"text-gray-600 text-sm\">清偿职工薪酬、社保费用及法定补偿金</span>\n"
                         "                                </div>\n"
                         "                                <div class=\"flex items-start my-1\">\n"
                         "                                    <span class=\"flex-shrink-0 w-5 h-5 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 text-xs "
                         "font-medium\">3</span>\n"
                         "                                    <span class=\"text-gray-600 text-sm\">缴纳所欠税款及滞纳金</span>\n"
                         "                                </div>\n"
                         "                                <div class=\"flex items-start my-1\">\n"
                         "                                    <span class=\"flex-shrink-0 w-5 h-5 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 text-xs "
                         "font-medium\">4</span>\n"
                         "                                    <span class=\"text-gray-600 text-sm\">偿还应付账款、银行借款等其他债务</span>\n"
                         "                                </div>\n"
                         "                                <div class=\"flex items-start md:col-span-2 my-1\">\n"
                         "                                    <span class=\"flex-shrink-0 w-5 h-5 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 text-xs "
                         "font-medium\">5</span>\n"
                         "                                    <span class=\"text-gray-600 text-sm\">剩余部分按股东出资比例分配（需代扣代缴个人所得税）</span>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"mt-5 p-5 bg-light rounded-lg\">\n"
                         "                                <p class=\"text-gray-600 text-sm mb-3\">注意在收回这笔应收账款时，这仅仅是资产形式的转换，从“应收账款”（债权）变成了“银行存款”或“现金”（货币资金），"
                         "它并不是一笔新的收入，而是对原有债权的兑现，因此，它不会触发新的纳税义务。</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mb-3\">因为最初销售商品/提供服务时，您确认了“主营业务收入”，并产生了“应收账款”，在那个时候，"
                         "您已经就这笔“收入”计算并缴纳了增值税（如果适用）和企业所得税，这是您纳税义务产生的时间点。</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mb-2\">当您收到这笔钱时，会计分录非常简单：</p>\n"
                         "                                <div class=\"bg-lyellow p-3 rounded border-l-4 border-primary text-sm text-gray-800 mt-2\">\n"
                         "                                    借：银行存款<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;贷：应收账款\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">4</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h3 class=\"text-lg font-semibold text-primary mb-3\">无法收回款项合规核销</h3>\n"
                         "                            <div class=\"mb-5\">\n"
                         "                                <p class=\"text-gray-600 mb-3\">确认为无法收回的应收账款，按税法要求必须提供<strong>外部第三方证据</strong>"
                         "(法院、公安、工商等机关的文书)或<strong>客观催收记录</strong>，具体如下：</p>\n"
                         "                                <div class=\"uniform-gray-area overflow-x-auto my-2\">\n"
                         "                                    <table class=\"w-full border-collapse text-sm\">\n"
                         "                                        <thead>\n"
                         "                                            <tr class=\"bg-light\">\n"
                         "                                                <th class=\"py-3 px-4 text-left border-b w-1/3\">损失类型</th>\n"
                         "                                                <th class=\"py-3 px-4 text-left border-b w-2/3\">核心证明材料</th>\n"
                         "                                            </tr>\n"
                         "                                        </thead>\n"
                         "                                        <tbody>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">债务人破产/清算</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">法院《破产裁定书》、债务人清算报告（明确无财产可供分配）</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">债务人失联/死亡</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">公安机关失踪/死亡证明、遗产分配文件（无遗产或不足清偿）</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">逾期超3年</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">3年催收记录、企业内部坏账审批决议</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">诉讼失败</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">法院判决书、终止执行裁定书（无财产可供执行）</td>\n"
                         "                                            </tr>\n"
                         "                                        </tbody>\n"
                         "                                    </table>\n"
                         "                                </div>\n"
                         "                            </div>\n"

                         "                            <div class=\"mb-5\">\n"
                         "                                <p class=\"text-gray-600 mb-4\">应收账款无法收回时，不涉及增值税补缴或缴纳（因为增值税纳税义务在企业确认销售收入时已产生，"
                         "后续能否收回不影响前期增值税申报），仅需处理 “企业所得税”，核心是 “能否税前扣除”，直接影响企业应纳税所得额。</p>\n"
                         "                                <div class=\"bg-light rounded-lg p-4 mb-4\">\n"
                         "                                    <h4 class=\"font-semibold text-primary mb-2 flex items-center\">\n"
                         "                                        <i class=\"fa fa-check-circle mr-2\"></i>（一）符合条件的坏账损失：可在企业所得税税前扣除，减少应纳税额\n"
                         "                                    </h4>\n"
                         "                                    <p class=\"text-gray-600 text-sm mb-3\">\n"
                         "                                        若应收账款确认为无法收回，且满足税法规定的 “资产损失” 条件（证据链完整），企业可在实际发生坏账的年度，"
                         "将坏账金额作为 “资产损失” 从当年应纳税所得额中扣除，计算公式为：\n"
                         "                                    </p>\n"
                         "                                    <p class=\"text-gray-700 font-medium text-sm mb-2\">\n"
                         "                                        当年应纳税所得额 = 年度利润总额 - 符合条件的坏账损失金额\n"
                         "                                    </p>\n"
                         "                                    <p class=\"text-gray-600 text-sm mb-2\">");
    QString strSdssl;
    int nSdssl = 0;
    switch (eqysx)
    {
    case eqysx_xwqy:
        nSdssl = 5;
        break;
    case eqysx_gxqy:
        nSdssl = 15;
        break;
    case eqysx_ybqy:
        nSdssl = 25;
        break;
    default:
        break;
    }
    strSdssl.sprintf("%d", nSdssl);
    vecAllLine.push_back("                                        → 扣除后可直接减少企业所得税缴纳（税率 " + strSdssl + "%）。\n"
                         "                                    </p>\n"
                         "                                    <div class=\"bg-lyellow rounded p-3 mt-2 border-l-4 border-success\">\n"
                         "                                        <p class=\"font-medium text-sm mb-1\">示例：</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm\">\n"
                         "                                            假设企业年利润总额为 100 万元，当年有一笔 50 万元应收账款因债务人破产无法收回，且已取得法院破产裁定书等完整证据：<br>\n"
                         "                                            扣除前应缴企业所得税：100 万 × " + strSdssl + "% = " + GetCutZeroDouble(100.0f*nSdssl/100.0f) + " 万元<br>\n"
                         "                                            扣除坏账损失后应缴企业所得税：（100 万 - 50 万）× " + strSdssl + "% = " + GetCutZeroDouble(50.0f*nSdssl/100.0f) + " 万元<br>\n"
                         "                                            → 直接节税 " + GetCutZeroDouble(50.0f*nSdssl/100.0f) + " 万元。\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                                <div class=\"bg-light rounded-lg p-4\">\n"
                         "                                    <h4 class=\"font-semibold text-primary mb-2 flex items-center\">\n"
                         "                                        <i class=\"fa fa-exclamation-circle mr-2\"></i>（二）不符合条件的坏账损失：需做纳税调增，不得税前扣除\n"
                         "                                    </h4>\n"
                         "                                    <p class=\"text-gray-600 text-sm mb-3\">\n"
                         "                                        若仅会计确认为坏账，但未满足税法证据要求（如无第三方证明、逾期未超 3 年且无催收记录），则该笔坏账损失不能在企业所得税税前扣除，"
                         "需在年度汇算清缴时做 “纳税调增”，即：\n"
                         "                                    </p>\n"
                         "                                    <p class=\"text-gray-700 font-medium text-sm mb-2\">\n"
                         "                                        当年应纳税所得额 = 年度利润总额 + 未获扣除的坏账损失金额\n"
                         "                                    </p>\n"
                         "                                    <p class=\"text-gray-600 text-sm mb-2\">\n"
                         "                                        → 需按调增后的金额缴纳企业所得税，相当于 “坏账损失由企业税后利润承担”。\n"
                         "                                    </p>\n"
                         "                                    <div class=\"bg-lyellow rounded p-3 mt-2 border-l-4 border-danger\">\n"
                         "                                        <p class=\"font-medium text-sm mb-1\">示例：</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm\">\n"
                         "                                            假设企业年利润总额 100 万元，将 30 万元逾期 1 年的应收账款确认为坏账（无外部证据，仅内部审批）：<br>\n"
                         "                                            会计利润：100 万 - 30 万 = 70 万元<br>\n"
                         "                                            税法应纳税所得额：70 万 + 30 万（纳税调增） = 100 万元<br>\n"
                         "                                            应缴企业所得税：100 万 × " + strSdssl + "% = " + GetCutZeroDouble(100.0f*nSdssl/100.0f) + " 万元（与未提坏账时税负一致）。\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"

                         "                            <div class=\"uniform-gray-area p-4 bg-light rounded-lg\">\n"
                         "                                <p class=\"font-medium mb-1 flex items-center\"><i class=\"fa fa-bookkeeping text-primary mr-2\"></i>账务处理</p>\n"
                         "                                <p class=\"text-sm text-gray-600\">核销时分录：<br>\n"
                         "                                    借：坏账准备 / 营业外支出（无坏账准备时）<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;贷：应收账款 - 某债务人（¥" + CWTJ_Base::GetLocaleDouble(m_dyszk) + "中无法收回部分）</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">5</div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-lg font-semibold text-primary mb-3\">税务处理与资料归档</h3>\n"
                         "                            <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                                <div>\n"
                         "                                    <h4 class=\"font-medium mb-2 text-neutral\">税务处理</h4>\n"
                         "                                    <ul class=\"space-y-2 list-disc pl-5 text-gray-600 text-sm\">\n"
                         "                                        <li>符合条件的坏账损失，在企业所得税汇算清缴时申报税前扣除，减少应纳税所得额</li>\n"
                         "                                        <li>留存证明材料（如法院文书、催收记录）以备税务机关检查，保存期不少于 10 年</li>\n"
                         "                                        <li>关联方坏账需额外提供交易真实性证明，避免被认定为“隐性分红”而补缴税款</li>\n"
                         "                                    </ul>\n"
                         "                                </div>\n"
                         "                                <div>\n"
                         "                                    <h4 class=\"font-medium mb-2 text-neutral\">资料归档</h4>\n"
                         "                                    <ul class=\"space-y-2 list-disc pl-5 text-gray-600 text-sm\">\n"
                         "                                        <li>建立《应收账款处置档案》，包含债权核实表、催收记录、法律文书、核销审批单等</li>\n"
                         "                                        <li>档案需经清算组负责人签字确认，作为清算报告附件提交股东会审议</li>\n"
                         "                                        <li>注销后将档案移交企业留存方（如股东），确保后续可追溯</li>\n"
                         "                                    </ul>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("            <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift mt-5\">\n"
                         "                <h2 class=\"text-xl font-bold mb-4 flex items-center\">\n"
                         "                    <i class=\"fa fa-exclamation-triangle text-warning mr-2\"></i>\n"
                         "                    重要风险提示\n"
                         "                </h2>\n"
                         "                <div class=\"grid md:grid-cols-2 gap-4\">\n"
                         "                    <div class=\"flex items-start p-4 bg-warning/5 rounded-lg my-2\">\n"
                         "                        <i class=\"fa fa-ban text-warning mt-1 mr-3\"></i>\n"
                         "                        <div>\n"
                         "                            <p class=\"font-medium text-neutral mb-1\">避免虚假核销</p>\n"
                         "                            <p class=\"text-sm text-gray-600\">不得虚构“无法收回”理由核销应收账款，否则可能被认定为偷税，面临补缴税款、罚款及滞纳金</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"flex items-start p-4 bg-warning/5 rounded-lg my-2\">\n"
                         "                        <i class=\"fa fa-clock-o text-warning mt-1 mr-3\"></i>\n"
                         "                        <div>\n"
                         "                            <p class=\"font-medium text-neutral mb-1\">时效风险</p>\n"
                         "                            <p class=\"text-sm text-gray-600\">普通诉讼时效为 3 年，需在时效届满前通过催收、诉讼等方式中断时效，避免债权丧失法律保护</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"flex items-start p-4 bg-warning/5 rounded-lg md:col-span-2 my-2\">\n"
                         "                        <i class=\"fa fa-users text-warning mt-1 mr-3\"></i>\n"
                         "                        <div>\n"
                         "                            <p class=\"font-medium text-neutral mb-1\">关联方特殊风险</p>\n"
                         "                            <p class=\"text-sm text-gray-600\">若应收账款为股东或关联企业欠款，无合理理由无法收回的，税务机关可能视为“股息分配”，需按 20% 税率代扣代缴个人所得税</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealNegativeYSZK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-credit-card text-primary mr-3\"></i>应收账款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyszk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                应收账款出现负数（" + CWTJ_Base::GetLocaleDouble(m_dyszk) + "元）并非真实债权，本质是“预收款项”或“账务调整异常”的体现。注销时需先明确成因，再按合规流程清理，避免因处理不当导致税务处罚或注销受阻。\n"
                         "            </p>");
    vecAllLine.push_back("            <div class=\"space-y-3 mt-5\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">1</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h2 class=\"text-xl font-bold text-primary mb-2\">溯源核实：明确应收负数的核心成因</h2>\n"
                         "                            <div class=\"section-divider\"></div>\n"
                         "                            <p class=\"text-gray-600 mb-5\">\n"
                         "                                应收负数并非真实债权，需通过账务核查与业务追溯确定具体来源（不同成因对应不同处理方式），需重点确认以下3类情况：\n"
                         "                            </p>\n"
                         "                            <div class=\"overflow-x-auto\">\n"
                         "                                <table class=\"w-full border-collapse text-sm\">\n"
                         "                                    <thead>\n"
                         "                                        <tr class=\"bg-light\">\n"
                         "                                            <th class=\"py-3 px-4 text-left border-b w-1/4 font-semibold\">成因类型</th>\n"
                         "                                            <th class=\"py-3 px-4 text-left border-b w-2/4 font-semibold\">具体场景</th>\n"
                         "                                            <th class=\"py-3 px-4 text-left border-b w-1/4 font-semibold\">核查依据</th>\n"
                         "                                        </tr>\n"
                         "                                    </thead>\n"
                         "                                    <tbody>\n"
                         "                                        <tr class=\"hover:bg-gray-50\">\n"
                         "                                            <td class=\"py-3 px-4 border-b font-medium\">预收款未转收入</td>\n"
                         "                                            <td class=\"py-3 px-4 border-b text-gray-600\">提前收取客户款项（如预付货款、定金），但未开具发票或未确认销售收入，长期挂“应收账款”贷方形成负数</td>\n"
                         "                                            <td class=\"py-3 px-4 border-b text-gray-600\">销售合同、银行流水、客户确认函</td>\n"
                         "                                        </tr>\n"
                         "                                        <tr class=\"hover:bg-gray-50\">\n"
                         "                                            <td class=\"py-3 px-4 border-b font-medium\">多收款项未冲销</td>\n"
                         "                                            <td class=\"py-3 px-4 border-b text-gray-600\">客户实际付款金额超过应收金额（如多付尾款、重复付款），未及时退还或冲抵后续账款</td>\n"
                         "                                            <td class=\"py-3 px-4 border-b text-gray-600\">应收明细账、银行凭证、客户沟通记录</td>\n"
                         "                                        </tr>\n"
                         "                                        <tr class=\"hover:bg-gray-50\">\n"
                         "                                            <td class=\"py-3 px-4 border-b font-medium\">账务调整错误</td>\n"
                         "                                            <td class=\"py-3 px-4 border-b text-gray-600\">会计核算失误（如误将应付账款冲减应收账款、红字冲销操作不当）</td>\n"
                         "                                            <td class=\"py-3 px-4 border-b text-gray-600\">历史记账凭证、调整分录、业务单据</td>\n"
                         "                                        </tr>\n"
                         "                                    </tbody>\n"
                         "                                </table>\n"
                         "                            </div>\n"
                         "                            <div class=\"mt-4 p-4 bg-light rounded-lg\">\n"
                         "                                <p class=\"font-medium flex items-center text-primary\">\n"
                         "                                    <i class=\"fa fa-check-circle mr-2\"></i>操作要求\n"
                         "                                </p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-2\">\n"
                         "                                    需形成《应收负数溯源报告》，附合同、银行流水、记账凭证等佐证材料，明确负数对应的具体业务与责任，作为后续处理的基础依据。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">2</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h2 class=\"text-xl font-bold text-primary mb-2\">分类处置：按成因清理负数余额</h2>\n"
                         "                            <div class=\"section-divider\"></div>\n"
                         "                            <p class=\"text-gray-600 mb-6\">\n"
                         "                                根据核实结果，分场景针对性处理，核心目标是“消除负数余额，确保账务合规”：\n"
                         "                            </p>\n"
                         "                            <div class=\"mb-8\">\n"
                         "                                <div class=\"flex items-center mb-4\">\n"
                         "                                    <div class=\"w-8 h-8 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span class=\"font-bold\">1</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">预收款未转收入：补记收入并完成税务申报</h3>\n"
                         "                                </div>\n"
                         "                                <p class=\"text-gray-600 mb-3 ml-11\">\n"
                         "                                    此类情况本质是企业已收款但未确认收入，需按“权责发生制”补记收入，避免因“隐瞒收入”被税务机关追责：\n"
                         "                                </p>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">账务调整</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm mb-2\">\n"
                         "                                            按预收款对应的业务性质，补记销售收入，冲减应收负数，分录如下（以" + CWTJ_Base::GetLocaleDouble(m_dyszk) + "元为例）：\n"
                         "                                        </p>\n"
                         "                                        <div class=\"bg-light p-3 rounded-lg code-block text-sm text-gray-800\">\n"
                         "                                            借：应收账款 - 某客户 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "<br>");
    double dbhsj = 0.0f;
    double dse   = 0.0f;
    QString strSL;
    if (eqylx == eqylx_ybnsr)
    {
        strSL = "13";
        dbhsj = qAbs(m_dyszk)/1.13;
        dse   = qAbs(m_dyszk)/1.13*0.13;
        vecAllLine.push_back("                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dbhsj) +
                             "（按" + strSL + "%增值税税率计算）<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费 - 应交增值税（销项税额） " + CWTJ_Base::GetLocaleDouble(dse));
    }
    else
    {
        strSL = "1";
        dbhsj = qAbs(m_dyszk)/1.01;
        dse   = qAbs(m_dyszk)/1.01*0.01;
        if (dbhsj > 300000.0f)
            vecAllLine.push_back("                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dbhsj) +
                                 "（按" + strSL + "%增值税税率计算）<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费 - 应交增值税（销项税额） " + CWTJ_Base::GetLocaleDouble(dse));
        else
            vecAllLine.push_back("                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)));
    }
    vecAllLine.push_back("                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">税务处理</p>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1.5\">\n"
                         "                                            <li>补申报增值税：按上述销项税额申报缴纳增值税及附加税费；</li>\n"
                         "                                            <li>补申报企业所得税：将补记的主营业务收入计入当期应纳税所得额；</li>\n"
                         "                                            <li>留存证据：销售合同、客户预收款凭证、补记收入的记账凭证。</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">特殊情况（业务未实际发生）</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm mb-2\">\n"
                         "                                            若预收款对应的业务未实际发生（如客户取消订单），需向客户退还预收款：\n"
                         "                                        </p>\n"
                         "                                        <div class=\"bg-light p-3 rounded-lg code-block text-sm text-gray-800\">\n"
                         "                                            借：应收账款 - 某客户 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：银行存款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "\n"
                         "                                        </div>\n"
                         "                                        <p class=\"text-gray-600 text-sm mt-2\">\n"
                         "                                            （注：若无法联系客户，需按“无法支付的应付款项”计入“营业外收入”并申报企业所得税）\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"mb-8\">\n"
                         "                                <div class=\"flex items-center mb-4\">\n"
                         "                                    <div class=\"w-8 h-8 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span class=\"font-bold\">2</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">多收款项未冲销：优先退还，无法退还则转收入</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">优先联系客户退还</p>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1.5\">\n"
                         "                                            <li>通过书面函件、邮件、电话等方式通知客户多收款项情况；</li>\n"
                         "                                            <li>留存退款凭证：客户收款确认函、银行转账回单。</li>\n"
                         "                                        </ul>\n"
                         "                                        <div class=\"bg-light p-3 rounded-lg code-block text-sm text-gray-800 mt-2\">\n"
                         "                                            借：应收账款 - 某客户 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：银行存款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "\n"
                         "                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">无法退还的处理（如客户失联、注销）</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm mb-2\">需取得无法退还的证据：</p>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm mb-2\">\n"
                         "                                            <li>客户失联证明（公安机关出具的失踪证明）；</li>\n"
                         "                                            <li>客户注销公告（工商部门公示信息）；</li>\n"
                         "                                            <li>企业内部催收记录（至少3次以上催收痕迹）。</li>\n"
                         "                                        </ul>\n"
                         "                                        <div class=\"bg-light p-3 rounded-lg code-block text-sm text-gray-800\">\n"
                         "                                            借：应收账款 - 某客户 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：营业外收入 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "\n"
                         "                                        </div>\n"
                         "                                        <p class=\"text-gray-600 text-sm mt-2\">\n"
                         "                                            （注：需在企业所得税汇算清缴时，将该笔营业外收入纳入应纳税所得额）\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <div class=\"flex items-center mb-4\">\n"
                         "                                    <div class=\"w-8 h-8 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span class=\"font-bold\">3</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">账务调整错误：更正账务并留存说明</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">追溯调整错误分录</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm mb-2\">\n"
                         "                                            若因“误将应付账款冲减应收账款”导致负数，需红字冲销原错误分录：\n"
                         "                                        </p>\n"
                         "                                        <div class=\"bg-light p-3 rounded-lg code-block text-sm text-gray-800\">\n"
                         "                                            借：应付账款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "（红字）<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应收账款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "（红字）<br><br>\n"
                         "                                            再按正确业务补记：<br>\n"
                         "                                            借：应付账款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：银行存款/其他应付款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyszk)) + "\n"
                         "                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <p class=\"font-medium text-neutral mb-2\">出具《账务更正说明》</p>\n"
                         "                                        <p class=\"text-gray-600 text-sm\">\n"
                         "                                            说明错误原因、更正依据（如原错误凭证号、正确业务单据）、更正前后的科目余额变化，由财务负责人与清算组签字确认，作为注销审计的备查资料。\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"flex-shrink-0 w-10 h-10 bg-primary text-white rounded-full flex items-center justify-center mr-4 font-bold text-lg\">3</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h2 class=\"text-xl font-bold text-primary mb-2\">收尾核查与资料留存</h2>\n"
                         "                            <div class=\"section-divider\"></div>\n"
                         "                            <div class=\"grid md:grid-cols-3 gap-5\">\n"
                         "                                <div class=\"p-4 bg-light rounded-lg\">\n"
                         "                                    <div class=\"flex items-center mb-3\">\n"
                         "                                        <div class=\"w-8 h-8 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3\">\n"
                         "                                            <i class=\"fa fa-balance-scale\"></i>\n"
                         "                                        </div>\n"
                         "                                        <h3 class=\"font-semibold text-neutral\">余额清零确认</h3>\n"
                         "                                    </div>\n"
                         "                                    <p class=\"text-gray-600 text-sm\">\n"
                         "                                        处理完成后，需确保“应收账款”科目余额为 0，避免带着负数余额进入注销流程（工商与税务部门会要求所有往来科目清理完毕）。\n"
                         "                                    </p>\n"
                         "                                </div>\n"
                         "                                <div class=\"p-4 bg-light rounded-lg\">\n"
                         "                                    <div class=\"flex items-center mb-3\">\n"
                         "                                        <div class=\"w-8 h-8 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3\">\n"
                         "                                            <i class=\"fa fa-folder-open-o\"></i>\n"
                         "                                        </div>\n"
                         "                                        <h3 class=\"font-semibold text-neutral\">证据链归档</h3>\n"
                         "                                    </div>\n"
                         "                                    <p class=\"text-gray-600 text-sm\">\n"
                         "                                        需将溯源报告、调整凭证、补税证明等资料整理归档，保存期不少于 10 年（即使注销后，税务机关仍可追溯检查）。\n"
                         "                                    </p>\n"
                         "                                </div>\n"
                         "                                <div class=\"p-4 bg-light rounded-lg\">\n"
                         "                                    <div class=\"flex items-center mb-3\">\n"
                         "                                        <div class=\"w-8 h-8 bg-primary/10 text-primary rounded-full flex items-center justify-center mr-3\">\n"
                         "                                            <i class=\"fa fa-file-text\"></i>\n"
                         "                                        </div>\n"
                         "                                        <h3 class=\"font-semibold text-neutral\">审计与公示</h3>\n"
                         "                                    </div>\n"
                         "                                    <p class=\"text-gray-600 text-sm\">\n"
                         "                                        将应收负数的处理情况纳入清算审计报告，由会计师事务所确认合规性；涉及大额收入需按规定在清算公告中披露。\n"
                         "                                    </p>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-t-4 border-danger\">\n"
                         "                    <h2 class=\"text-xl font-bold mb-5 flex items-center\">\n"
                         "                        <i class=\"fa fa-exclamation-triangle text-danger mr-2\"></i>\n"
                         "                        关键风险提示\n"
                         "                    </h2>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div class=\"flex\">\n"
                         "                            <div class=\"flex-shrink-0 w-6 h-6 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-3 mt-0.5\">\n"
                         "                                <i class=\"fa fa-ban text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">隐瞒收入风险</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    若应收负数实为预收款未转收入，未补记申报的，税务机关可认定为“偷税”，追缴税款并按日加收 0.05% 滞纳金，罚款金额最高为补缴税款的 5 倍。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex\">\n"
                         "                            <div class=\"flex-shrink-0 w-6 h-6 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-3 mt-0.5\">\n"
                         "                                <i class=\"fa fa-users text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">关联方特殊核查</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    若应收负数对应的客户为关联方（如股东、子公司），需额外提供“业务真实性证明”，避免被认定为“虚增往来、转移利润”。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex\">\n"
                         "                            <div class=\"flex-shrink-0 w-6 h-6 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-3 mt-0.5\">\n"
                         "                                <i class=\"fa fa-history text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">注销后追溯风险</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    即使企业完成注销，若应收负数处理不合规（如未补税、证据不全），税务机关可在 5 年内追溯追责，向股东或清算组成员追缴税款。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealCH(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-th-large text-primary mr-3\"></i>存货处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dch) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                存货处置需遵循「先盘点分类、再合规处置、最后税务清算」逻辑，通过销售、分配、抵债或报废等方式消化存货，同步完成增值税、企业所得税申报，确保注销流程合法无风险。"
                         "            </p>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-5 mt-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置方式\n"
                         "            </h2>");
    vecAllLine.push_back("            <div class=\"space-y-3 mt-5\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"step-number\">1</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h2 class=\"text-xl font-bold text-primary mb-2\">存货盘点与分类：明确处置基础</h2>\n"
                         "                            <div class=\"section-divider\"></div>\n"
                         "                            <p class=\"text-gray-600 mb-5\">\n"
                         "                                注销前需对存货全面盘点，形成《存货盘点表》，明确基础信息与状态，为处置方式选择提供依据。\n"
                         "                            </p>\n"
                         "                            <div class=\"mb-6\">\n"
                         "                                <h3 class=\"font-semibold text-neutral mb-3 flex items-center\">\n"
                         "                                    <i class=\"fa fa-list-ul text-primary mr-2\"></i>盘点核心信息\n"
                         "                                </h3>\n"
                         "                                <ul class=\"list-disc pl-6 text-gray-600 space-y-1.5\">\n"
                         "                                    <li>基础信息：名称、规格、数量、购入时间、账面成本（合计 ¥" + CWTJ_Base::GetLocaleDouble(m_dch) + " 元）</li>\n"
                         "                                    <li>状态标识：正常可售、残次变质、过期失效</li>\n"
                         "                                    <li>权属确认：排除代保管、受托代销等非自有存货</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h3 class=\"font-semibold text-neutral mb-3 flex items-center\">\n"
                         "                                    <i class=\"fa fa-sort text-primary mr-2\"></i>分类处置方向\n"
                         "                                </h3>\n"
                         "                                <div class=\"overflow-x-auto\">\n"
                         "                                    <table class=\"w-full border-collapse text-sm\">\n"
                         "                                        <thead>\n"
                         "                                            <tr class=\"bg-light\">\n"
                         "                                                <th class=\"py-3 px-4 text-left border-b w-1/4 font-semibold\">存货状态</th>\n"
                         "                                                <th class=\"py-3 px-4 text-left border-b w-2/4 font-semibold\">推荐处置方式</th>\n"
                         "                                                <th class=\"py-3 px-4 text-left border-b w-1/4 font-semibold\">核心目标</th>\n"
                         "                                            </tr>\n"
                         "                                        </thead>\n"
                         "                                        <tbody>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">正常可售</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">对外销售、股东分配、抵债</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">价值变现/债务清偿</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">残次/过期</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">低价变卖、合规报废</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">清理存货、规避风险</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr class=\"hover:bg-gray-50\">\n"
                         "                                                <td class=\"py-3 px-4 border-b font-medium\">非正常损失</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">盘亏处理</td>\n"
                         "                                                <td class=\"py-3 px-4 border-b text-gray-600\">合规核算、真实反映损失</td>\n"
                         "                                            </tr>\n"
                         "                                        </tbody>\n"
                         "                                    </table>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"step-number\">2</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h2 class=\"text-xl font-bold text-primary mb-2\">分类处置方式：附账务与税务处理</h2>\n"
                         "                            <div class=\"section-divider\"></div>\n"
                         "                            <p class=\"text-gray-600 mb-6\">\n"
                         "                                根据存货状态选择对应处置方式，重点关注“销售、分配、抵债、报废、非正常损失”五类场景，确保合规性。\n"
                         "                            </p>\n"
                         "                            <div class=\"mb-3\">\n"
                         "                                <div class=\"flex items-center mb-4 bg-primary/5 p-3 rounded-lg\">\n"
                         "                                    <div class=\"w-6 h-6 bg-secondary text-white rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span>1</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">正常可售存货：优先对外销售（最合规）</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">操作流程</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">\n"
                         "                                            <li>定价：按市场公允价（避免低于成本价的 70%，防止税务核定），"
                         "<strong style=\"color:#a61037;\">小技巧</strong>：可以选择材料降价的时机进行销售，留存好材料市场价等凭证，使得低价销售行为更合理</li>\n"
                         "                                            <li>开票：向购买方开具增值税发票（专票/普票按购买方身份选择），"
                         "<strong style=\"color:#a61037;\">小技巧</strong>：可以按无票销售处理，特别是真实情况是存货已经销售，只是在账面一直挂在存货的情况，如果再开票，会形成虚开</li>\n"
                         "                                            <li>收款：对公账户收款，留存银行回单、销售合同、出库单</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">账务处理（示例）</h4>\n"
                         "                                        <p class=\"text-gray-600 text-sm mb-2\">");
    QString strSL; // 注意资产负债表中的存货值，对于一般纳税人而言，是不含税价；对于小规模而言，是含税价
    double dzkxshsj  = 0.0f; // 折扣销售含税价
    double dzkxsbhsj = 0.0f; // 折扣销售不含税价
    double dzkxsse   = 0.0f; // 折扣销售税额
    if (eqylx == eqylx_ybnsr)
    {
        strSL     = "13";
        dzkxsbhsj = m_dch * 0.8;
        dzkxsse   = dzkxsbhsj * 0.13;
        dzkxshsj  = dzkxsbhsj + dzkxsse;
    }
    else
    {
        dzkxshsj  = m_dch * 0.8;
        strSL     = "1";
        dzkxsbhsj = dzkxshsj / 1.01;
        dzkxsse   = dzkxshsj / 1.01 * 0.01;
    }
    vecAllLine.push_back("                                            假设售价¥ " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "（含税，按存货打8折处理，税率" + strSL + "%），账面成本¥ "
                         + CWTJ_Base::GetLocaleDouble(m_dch) + "：\n"
                         "                                        </p>\n"
                         "                                        <div class=\"code-block\">");
    if (eqylx == eqylx_ybnsr)
    {
        vecAllLine.push_back("                                            借：银行存款/应收账款 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxsbhsj)
                             + "（" + CWTJ_Base::GetLocaleDouble(dzkxshsj) + " ÷ (1+" + strSL + "%)）<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税（销项税额） " + CWTJ_Base::GetLocaleDouble(dzkxsse)
                             + "<br><br>");
    }
    else
    {
        if (dzkxsbhsj > 300000.0f)
            vecAllLine.push_back("                                            借：银行存款/应收账款 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxsbhsj)
                                 + "（" + CWTJ_Base::GetLocaleDouble(dzkxshsj) + " ÷ (1+" + strSL + "%)）<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税 " + CWTJ_Base::GetLocaleDouble(dzkxsse) + "<br><br>");
        else
            vecAllLine.push_back("                                            借：银行存款/应收账款 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br><br>");
    }
    vecAllLine.push_back("                                            同时结转成本：<br>\n"
                         "                                            借：主营业务成本 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch) + "\n"
                         "                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">税务处理</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                            <li>增值税：按销项税额¥" + CWTJ_Base::GetLocaleDouble(dzkxsse)
                             + "申报，可抵扣购入时进项税额（未抵扣完可申请留抵退税）</li>");
    else
    {
        if (dzkxsbhsj > 300000.0f)
            vecAllLine.push_back("                                            <li>增值税：按销项税额¥" + CWTJ_Base::GetLocaleDouble(dzkxsse) + "申报</li>");
        else
            vecAllLine.push_back("                                            <li>增值税：折扣销售的不含税价未超 30 万（小规模季度免征额度），可享受增值税免征</li>");
    }
    vecAllLine.push_back("                                            <li>企业所得税：低价打折销售，未形成利润，无需缴纳</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"mb-3\">\n"
                         "                                <div class=\"flex items-center mb-4 bg-primary/5 p-3 rounded-lg\">\n"
                         "                                    <div class=\"w-6 h-6 bg-secondary text-white rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span>2</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">股东/投资者分配（需视同销售）</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">操作要求</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">\n"
                         "                                            <li>出具股东会决议：明确分配存货明细、公允价、全体股东签字</li>\n"
                         "                                            <li>视同销售：即使未收款，仍需按公允价申报增值税和企业所得税</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">账务处理</h4>\n"
                         "                                        <div class=\"code-block\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                            借：利润分配-应付股东股利 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxsbhsj) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税（销项税额） " + CWTJ_Base::GetLocaleDouble(dzkxsse)
                             + "<br><br>");
    else
    {
        if (dzkxsbhsj > 300000.0f)
            vecAllLine.push_back("                                            借：利润分配-应付股东股利 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxsbhsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税 " + CWTJ_Base::GetLocaleDouble(dzkxsse) + "<br><br>");
        else
            vecAllLine.push_back("                                            借：利润分配-应付股东股利 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br><br>");
    }
    vecAllLine.push_back("                                            结转成本：<br>\n"
                         "                                            借：主营业务成本 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br><br>\n"
                         "                                            实际分配：<br>\n"
                         "                                            借：利润分配-未分配利润 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：利润分配-应付股东股利 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "\n"
                         "                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">额外税务注意</h4>\n"
                         "                                        <p class=\"text-gray-600 text-sm\">\n"
                         "                                            股东需按“股息红利所得”缴 20% 个人所得税（企业代扣代缴），计算公式：<br>\n"
                         "                                            应代扣个税=（存货公允价-股东投资成本） × 20%<br>\n"
                         "                                            （法人股东需并入其应纳税所得额缴企业所得税）\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"mb-3\">\n"
                         "                                <div class=\"flex items-center mb-4 bg-primary/5 p-3 rounded-lg\">\n"
                         "                                    <div class=\"w-6 h-6 bg-secondary text-white rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span>3</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">抵债处置（抵偿应付账款）</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">操作流程</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">\n"
                         "                                            <li>签订《债务重组协议》：明确抵债存货明细、公允价、抵债金额，债权人签字</li>\n"
                         "                                            <li>交付存货：出具出库单，债权人签收，留存交接证明</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">账务处理（假设抵偿 ¥" + CWTJ_Base::GetLocaleDouble(dzkxshsj)
                         + " 应付账款）</h4>\n"
                         "                                        <div class=\"code-block\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                            借：应付账款-某供应商 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxsbhsj) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税（销项税额） " + CWTJ_Base::GetLocaleDouble(dzkxsse) + "<br><br>");
    else
    {
        if (dzkxsbhsj > 300000.0f)
            vecAllLine.push_back("                                            借：应付账款-某供应商 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxsbhsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税 " + CWTJ_Base::GetLocaleDouble(dzkxsse) + "<br><br>");
        else
            vecAllLine.push_back("                                            借：应付账款-某供应商 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br>\n"
                                 "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(dzkxshsj) + "<br><br>");
    }
    vecAllLine.push_back("                                            结转成本：<br>\n"
                         "                                            借：主营业务成本 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch) + "\n"
                         "                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">税务提示</h4>\n"
                         "                                        <p class=\"text-gray-600 text-sm\">\n"
                         "                                            若抵债金额与公允价有差额，差额部分计入“营业外支出”，证据链完整可税前扣除。\n"
                         "                                        </p>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"mb-3\">\n"
                         "                                <div class=\"flex items-center mb-4 bg-primary/5 p-3 rounded-lg\">\n"
                         "                                    <div class=\"w-6 h-6 bg-secondary text-white rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span>4</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">残次/过期存货：报废或低价变卖</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 grid md:grid-cols-2 gap-6\">\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">低价变卖</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">\n"
                         "                                            <li>操作：通过废品收购站、二手市场变卖，留存收购方收据/发票</li>\n"
                         "                                            <li>税务：按实际售价缴增值税，亏损部分可税前扣除</li>\n"
                         "                                        </ul>\n"
                         "                                        <div class=\"code-block mt-2\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                            借：银行存款/现金（实际变卖金额）<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：其他业务收入<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税（销项税额）<br><br>\n"
                             "                                            借：其他业务成本 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch));
    else
        vecAllLine.push_back("                                            借：银行存款/现金（实际变卖金额）<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：其他业务收入<br><br>\n"
                             "                                            借：其他业务成本 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch));
    vecAllLine.push_back("                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">报废处理</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">\n"
                         "                                            <li>操作：出具《存货报废说明》+质检报告/照片，大额报废需审计</li>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                            <li>税务：证据链完整可税前扣除，已抵扣进项需按“非正常损失”转出</li>");
    else
        vecAllLine.push_back("                                            <li>税务：证据链完整可税前扣除</li>");
    vecAllLine.push_back("                                        </ul>\n"
                         "                                        <div class=\"code-block mt-2\">\n"
                         "                                            借：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br><br>\n"
                         "                                            借：营业外支出 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                         "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dch) + "\n"
                         "                                        </div>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"mb-3\">\n"
                         "                                <div class=\"flex items-center mb-4 bg-primary/5 p-3 rounded-lg\">\n"
                         "                                    <div class=\"w-6 h-6 bg-secondary text-white rounded-full flex items-center justify-center mr-3 flex-shrink-0\">\n"
                         "                                        <span>5</span>\n"
                         "                                    </div>\n"
                         "                                    <h3 class=\"text-lg font-semibold text-neutral\">非正常损失的盘亏处理</h3>\n"
                         "                                </div>\n"
                         "                                <div class=\"ml-11 space-y-4\">\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">操作流程</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">\n"
                         "                                            <li>确认损失原因：需提供自然灾害、被盗、霉变等非正常损失的证明材料（如公安报案回执、质检报告、不可抗力证明）</li>\n"
                         "                                            <li>内部审批：出具股东会/董事会决议，说明盘亏原因、金额及处理意见，全体成员签字确认</li>\n"
                         "                                            <li>税务备案：重大损失（单票超过500万）需向税务机关专项申报，提交《资产损失税前扣除及纳税调整明细表》</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                    <div>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                        <h4 class=\"font-medium text-neutral mb-2\">账务处理（假设全部盘亏，账面成本¥" + CWTJ_Base::GetLocaleDouble(m_dch)
                             + "，已抵扣进项税¥" + CWTJ_Base::GetLocaleDouble(m_dch*0.13) + "）</h4>\n"
                             "                                        <div class=\"code-block\">\n"
                             "                                            发现盘亏时：<br>\n"
                             "                                            借：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dch*1.13) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：应交税费-应交增值税（进项税额转出） " + CWTJ_Base::GetLocaleDouble(m_dch*0.13)
                             + "<br><br>\n"
                             "                                            批准后处理：<br>\n"
                             "                                            借：营业外支出-非常损失 " + CWTJ_Base::GetLocaleDouble(m_dch*1.13) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dch*1.13));
    else
        vecAllLine.push_back("                                        <h4 class=\"font-medium text-neutral mb-2\">账务处理（假设全部盘亏，账面成本¥" + CWTJ_Base::GetLocaleDouble(m_dch)
                             + "）</h4>\n"
                             "                                        <div class=\"code-block\">\n"
                             "                                            发现盘亏时：<br>\n"
                             "                                            借：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：库存商品 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br><br>\n"
                             "                                            批准后处理：<br>\n"
                             "                                            借：营业外支出-非常损失 " + CWTJ_Base::GetLocaleDouble(m_dch) + "<br>\n"
                             "                                            &nbsp;&nbsp;&nbsp;&nbsp;贷：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dch));
    vecAllLine.push_back("                                        </div>\n"
                         "                                    </div>\n"
                         "                                    <div>\n"
                         "                                        <h4 class=\"font-medium text-neutral mb-2\">注意事项</h4>\n"
                         "                                        <ul class=\"list-disc pl-5 text-gray-600 text-sm space-y-1\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                            <li>进项税额转出：非正常损失的存货对应的已抵扣进项税额必须转出，否则视为违规抵扣</li>");
    vecAllLine.push_back("                                            <li>证据链要求：需完整保留损失证明材料（如灾害证明、公安机关证明、专业技术鉴定报告等），留存期不少于10年</li>\n"
                         "                                            <li>税前扣除限制：与生产经营无关的非正常损失不得税前扣除，需在企业所得税汇算清缴时纳税调增</li>\n"
                         "                                            <li>保险赔偿处理：如有保险赔偿，需冲减“营业外支出”，仅差额部分可税前扣除</li>\n"
                         "                                        </ul>\n"
                         "                                    </div>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-start\">\n"
                         "                        <div class=\"step-number\">3</div>\n"
                         "                        <div class=\"w-full\">\n"
                         "                            <h2 class=\"text-xl font-bold text-primary mb-2\">注销前收尾核查：避免遗留风险</h2>\n"
                         "                            <div class=\"section-divider\"></div>\n"
                         "                            <div class=\"grid md:grid-cols-3 gap-5\">\n"
                         "                                <div class=\"p-5 bg-light rounded-lg\">\n"
                         "                                    <div class=\"flex items-center mb-1\">\n"
                         "                                        <div class=\"w-10 h-10 bg-primary/10 text-primary rounded-full flex items-center justify-center mb-3\">\n"
                         "                                            <i class=\"fa fa-check-square-o\"></i>\n"
                         "                                        </div>\n"
                         "                                        <h3 class=\"font-semibold text-neutral ml-2 mb-3\">账务清零确认</h3>\n"
                         "                                    </div>\n"
                         "                                    <p class=\"text-gray-600 text-sm\">\n"
                         "                                        处置完成后确保“库存商品”科目余额为0，少量未处理残次需补充处置至清零。\n"
                         "                                    </p>\n"
                         "                                </div>\n"
                         "                                <div class=\"p-5 bg-light rounded-lg\">\n"
                         "                                    <div class=\"flex items-center mb-1\">\n"
                         "                                        <div class=\"w-10 h-10 bg-primary/10 text-primary rounded-full flex items-center justify-center mb-3\">\n"
                         "                                            <i class=\"fa fa-file-text-o\"></i>\n"
                         "                                        </div>\n"
                         "                                        <h3 class=\"font-semibold text-neutral ml-2 mb-3\">税务合规验证</h3>\n"
                         "                                    </div>\n"
                         "                                    <p class=\"text-gray-600 text-sm\">\n"
                         "                                        完成增值税、企业所得税申报，确保税款足额缴纳；留存资料（盘点表、合同、凭证等）不少于10年。\n"
                         "                                    </p>\n"
                         "                                </div>\n"
                         "                                <div class=\"p-5 bg-light rounded-lg\">\n"
                         "                                    <div class=\"flex items-center mb-1\">\n"
                         "                                        <div class=\"w-10 h-10 bg-primary/10 text-primary rounded-full flex items-center justify-center mb-3\">\n"
                         "                                            <i class=\"fa fa-building-o\"></i>\n"
                         "                                        </div>\n"
                         "                                        <h3 class=\"font-semibold text-neutral ml-2 mb-3\">工商注销配合</h3>\n"
                         "                                    </div>\n"
                         "                                    <p class=\"text-gray-600 text-sm\">\n"
                         "                                        清算报告中单独列明“存货处置情况”，含处置方式、金额、缴税情况，由清算组签字确认。\n"
                         "                                    </p>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-t-4 border-warning mt-5\">\n"
                         "                    <h2 class=\"text-xl font-bold mb-5 flex items-center\">\n"
                         "                        <i class=\"fa fa-exclamation-triangle text-warning mr-2\"></i>\n"
                         "                        关键风险提示\n"
                         "                    </h2>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"flex-shrink-0 w-6 h-6 bg-warning/10 text-warning rounded-full flex items-center justify-center mr-3 mt-0.5\">\n"
                         "                                <i class=\"fa fa-ban text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">禁止无偿赠送/隐匿处置</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    不得将存货无偿赠送或私下转移（如股东无偿拿走），否则可能被认定为“视同销售”，追缴税款+滞纳金+罚款。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"flex-shrink-0 w-6 h-6 bg-warning/10 text-warning rounded-full flex items-center justify-center mr-3 mt-0.5\">\n"
                         "                                <i class=\"fa fa-balance-scale text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">公允价合理性把控</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    处置价格需符合市场公允价，明显偏低（如低于成本 70%）可能被税务机关核定销售额，补征税款。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>");
    if (eqylx == eqylx_xgm)
        vecAllLine.push_back("                        <div class=\"flex items-start\">\n"
                             "                            <div class=\"flex-shrink-0 w-6 h-6 bg-warning/10 text-warning rounded-full flex items-center justify-center mr-3 mt-0.5\">\n"
                             "                                <i class=\"fa fa-user-o text-xs\"></i>\n"
                             "                            </div>\n"
                             "                            <div>\n"
                             "                                <p class=\"font-medium text-neutral\">小规模纳税人特殊处理</p>\n"
                             "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                             "                                    按 1% 征收率（可享受3%减按1%）缴增值税，不得抵扣进项，直接按实际销售额计算应纳税额；即使享受免税政策，也需在申报表对应栏目填写免税销售额，不能直接零申报，否则视为隐瞒收入。\n"
                             "                                </p>\n"
                             "                            </div>\n"
                             "                        </div>");
    vecAllLine.push_back("                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealGDZC(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-building text-primary mr-3\"></i>固定资产处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dgdzc) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                针对 ¥" + CWTJ_Base::GetLocaleDouble(m_dgdzc) + " 固定资产，遵循「合规处置、税务清算、账务清零」原则，确保注销流程无遗留风险。"
                         "            </p>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-5 mt-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置方式\n"
                         "            </h2>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number mr-4\">\n"
                         "                            <i class=\"fa fa-compass\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">处置原则与核心目标</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"section-divider\"></div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6 mt-6\">\n"
                         "                        <div class=\"bg-light rounded-xl p-5\">\n"
                         "                            <h3 class=\"font-semibold text-lg text-primary mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-check-circle mr-2\"></i>核心处置原则\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc pl-5 space-y-2 text-gray-600\">\n"
                         "                                <li>优先变现：通过变卖回收资金，降低注销资金压力</li>\n"
                         "                                <li>合规优先：所有处置流程符合税法及工商注销规定</li>\n"
                         "                                <li>账务清零：处置后「固定资产」「累计折旧」科目余额为0</li>\n"
                         "                                <li>证据留存：完整保存合同、发票、决议等备查资料（≥10年）</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div class=\"bg-light rounded-xl p-5\">\n"
                         "                            <h3 class=\"font-semibold text-lg text-primary mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-bullseye mr-2\"></i>关键目标\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc pl-5 space-y-2 text-gray-600\">\n"
                         "                                <li>完成固定资产所有权转移或报废核销</li>\n"
                         "                                <li>准确核算增值税、企业所得税等相关税费</li>\n"
                         "                                <li>确保资产处置信息在清算报告中完整披露</li>\n"
                         "                                <li>规避注销后税务追溯或资产权属纠纷风险</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number mr-4\">\n"
                         "                            <i class=\"fa fa-list-alt\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">核心处置方式（附账务与税务处理）</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"section-divider\"></div>\n"
                         "                    <div class=\"mb-5\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <div class=\"step-number mr-3\">1</div>\n"
                         "                            <h3 class=\"text-xl font-semibold text-neutral\">优先变卖（推荐首选方式）</h3>\n"
                         "                        </div>\n"
                         "                        <p class=\"text-gray-600 ml-14 mb-5\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                            适用于仍有使用价值的固定资产（如设备、房产、车辆等），通过市场公允价变卖回收资金，流程最合规。");
    else
        vecAllLine.push_back("                            适用于仍有使用价值的固定资产（如设备、小型车辆等），通过市场公允价变卖回收资金，流程最合规。");
    vecAllLine.push_back("                        </p>\n"
                         "                        <div class=\"ml-14 mb-6 bg-light rounded-xl p-5\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-3\">操作流程</h4>\n"
                         "                            <ol class=\"list-decimal pl-5 space-y-2 text-gray-600\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <li>资产评估：委托专业机构对固定资产价值评估（尤其是房产、大额设备），确定公允价范围</li>\n"
                             "                                <li>寻找买家：通过拍卖平台、行业渠道或中介机构寻找买家，签订《固定资产买卖合同》</li>\n"
                             "                                <li>收款过户：开具增值税发票，对公账户收取款项；完成产权过户（房产/车辆需到相关部门登记）</li>");
    else
        vecAllLine.push_back("                                <li>价值确认：参考市场同类资产价格确定变卖价（小规模纳税人可无需专业评估，金额较小时）</li>\n"
                             "                                <li>寻找买家：通过本地渠道、二手平台或熟人介绍寻找买家，签订《固定资产买卖合同》</li>\n"
                             "                                <li>收款开票：开具增值税普通发票（小规模纳税人通常不可开专票），对公账户收取款项；完成资产交接</li>");
    vecAllLine.push_back("                            </ol>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 mb-6\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-3\">账务处理（示例）</h4>\n"
                         "                            <p class=\"text-gray-600 mb-2\">");
    int nLJZJ = m_dgdzc; // 只取其整数部分
    nLJZJ = findMinNumberWithSameDigits(nLJZJ);
    int nXSJG = m_dgdzc - nLJZJ;
    nXSJG = findNumberWithSameFirstDigit(nXSJG);
    double dljzj = nLJZJ; // 累计折旧
    double dxsjg = nXSJG; // 销售价格
    if (dxsjg == m_dgdzc-dljzj)
        dxsjg = dxsjg * 0.9f;
    QString strSL;
    if (eqylx == eqylx_ybnsr)
        strSL = "13";
    else
        strSL = "1";
    vecAllLine.push_back("                                假设：变卖含税价¥" + CWTJ_Base::GetLocaleDouble(dxsjg) + "（税率" + strSL + "%），固定资产账面原值¥"
                         + CWTJ_Base::GetLocaleDouble(m_dgdzc) + "，累计折旧¥" + CWTJ_Base::GetLocaleDouble(dljzj) + "\n"
                         "                            </p>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                1. 转出固定资产账面原值及累计折旧：<br>\n"
                         "                                借：固定资产清理 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj) + "（" + CWTJ_Base::GetLocaleDouble(m_dgdzc) + " - "
                         + CWTJ_Base::GetLocaleDouble(dljzj) + "）<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;累计折旧 " + CWTJ_Base::GetLocaleDouble(dljzj) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产 " + CWTJ_Base::GetLocaleDouble(m_dgdzc) + "<br><br>\n"
                         "                                2. 确认变卖收入（价税分离）：<br>\n"
                         "                                借：银行存款 " + CWTJ_Base::GetLocaleDouble(dxsjg) + "<br>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dxsjg/1.13)
                             + "（" + CWTJ_Base::GetLocaleDouble(dxsjg) + "÷1.13）<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税（销项税额）" + CWTJ_Base::GetLocaleDouble(dxsjg/1.13*0.13)
                             + "（" + CWTJ_Base::GetLocaleDouble(dxsjg/1.13) + "×13%）<br><br>");
    else
    {
        if (dxsjg/1.01 > 300000.0f)
            vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dxsjg/1.01)
                                 + "（" + CWTJ_Base::GetLocaleDouble(dxsjg) + "÷1.01）<br>\n"
                                 "                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税（销项税额）" + CWTJ_Base::GetLocaleDouble(dxsjg/1.01*0.01)
                                 + "（" + CWTJ_Base::GetLocaleDouble(dxsjg/1.01) + "×1%）<br><br>");
        else
            vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dxsjg) + "<br><br>");
    }
    vecAllLine.push_back("                                3. 结转处置损失（收入＜账面净值）：<br>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                借：营业外支出-处置非流动资产损失 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg/1.13)
                             + "（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj) + " - " + CWTJ_Base::GetLocaleDouble(dxsjg/1.13) + "）<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg/1.13));
    else
    {
        if (dxsjg/1.01 > 300000.0f)
            vecAllLine.push_back("                                借：营业外支出-处置非流动资产损失 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg/1.01)
                                 + "（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj) + " - " + CWTJ_Base::GetLocaleDouble(dxsjg/1.01) + "）<br>\n"
                                 "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg/1.01));
        else
            vecAllLine.push_back("                                借：营业外支出-处置非流动资产损失 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg)
                                 + "（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj) + " - " + CWTJ_Base::GetLocaleDouble(dxsjg) + "）<br>\n"
                                 "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg));
    }
    vecAllLine.push_back("                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 bg-light rounded-xl p-5\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-3\">税务处理要点</h4>\n"
                         "                            <ul class=\"list-disc pl-5 space-y-2 text-gray-600\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <li>增值税：一般纳税人正常按13%税率申报；如果购进固定资产时未进行过抵扣，则可选择简易计税法缴纳增值税（即含税销售额 ÷(1+3%)×2%）；上面案例采用的是按13%计算的方式，您可以根据自身情况选择合适的税率</li>\n"
                             "                                <li>企业所得税：处置损失（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg/1.13) + "元）可在当期企业所得税汇算清缴时扣除，减少应纳税额</li>\n"
                             "                                <li>印花税：签订《买卖合同》需按“产权转移书据”缴纳印花税（税率0.5‰，"
                             + ((eqysx==eqysx_xwqy||eqylx==eqylx_xgm)?"当前企业可享受减半征收，":"") + "计税依据为合同金额）</li>");
    else
    {
        if (dxsjg/1.01 > 300000.0f)
            vecAllLine.push_back("                                <li>增值税：按1%征收率计算；另外还可按：含税销售额÷(1+3%)×2%的方式征收，该方式未明文废止；以上案例采取的直接减按1%征收的方式</li>\n"
                                 "                                <li>企业所得税：处置损失（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg/1.01) + "元）可在当期企业所得税汇算清缴时扣除，减少应纳税额</li>\n"
                                 "                                <li>印花税：签订《买卖合同》需按“产权转移书据”缴纳印花税（税率0.5‰，可享受减半征收，计税依据为合同金额）</li>");
        else
            vecAllLine.push_back("                                <li>增值税：变卖的不含税价未超30万，一般情况下，可以享受增值税免征</li>\n"
                                 "                                <li>企业所得税：处置损失（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dxsjg) + "元）可在当期企业所得税汇算清缴时扣除，减少应纳税额</li>\n"
                                 "                                <li>印花税：签订《买卖合同》需按“产权转移书据”缴纳印花税（税率0.5‰，可享受减半征收，计税依据为合同金额）</li>");
    }
    vecAllLine.push_back("                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-5\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <div class=\"step-number mr-3\">2</div>\n"
                         "                            <h3 class=\"text-xl font-semibold text-neutral\">报废处理（无变卖价值资产）</h3>\n"
                         "                        </div>\n"
                         "                        <p class=\"text-gray-600 ml-14 mb-5\">\n"
                         "                            适用于老化、损坏、无使用价值的固定资产（如报废设备、办公家具等），通过合规流程核销资产。\n"
                         "                        </p>\n"
                         "                        <div class=\"ml-14 mb-6 bg-light rounded-xl p-5\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-3\">操作流程</h4>\n"
                         "                            <ol class=\"list-decimal pl-5 space-y-2 text-gray-600\">\n"
                         "                                <li>内部决议：出具《固定资产报废决议》，说明报废原因（如老化、无法维修），全体股东/董事签字</li>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <li>技术鉴定：大额资产（单票＞500万）需提供第三方专业技术鉴定报告（如设备报废检测报告）</li>\n"
                             "                                <li>残值处理：通过废品回收站变卖残值，留存收购方收据或发票；无残值则直接核销</li>");
    else
        vecAllLine.push_back("                                <li>残值处理：通过废品回收站变卖残值（金额通常较小），留存收购方收据（无需开票，金额≤500元可凭收据入账）</li>\n"
                             "                                <li>资料留存：拍摄报废资产照片，与报废决议、收据一并归档备查</li>");
    vecAllLine.push_back("                            </ol>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 mb-6\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-3\">账务处理（示例）</h4>\n"
                         "                            <p class=\"text-gray-600 mb-2\">");
    double dczsr = 0.0f; // 残值收入
    if (m_dgdzc-dljzj > 1000000.0f)
        dczsr = 100000.0f;
    else if (m_dgdzc-dljzj > 500000.0f)
        dczsr = 10000.0f;
    else if (m_dgdzc-dljzj > 10000.0f)
        dczsr = 1000.0f;
    else if (m_dgdzc-dljzj > 1000.0f)
        dczsr = 100.0f;
    else if (m_dgdzc-dljzj > 100.0f)
        dczsr = 10.0f;
    else if (m_dgdzc-dljzj > 10.0f)
        dczsr = 1.0f;
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                假设：固定资产账面原值¥" + CWTJ_Base::GetLocaleDouble(m_dgdzc) + "，累计折旧¥" + CWTJ_Base::GetLocaleDouble(dljzj)
                             + "，残值变卖收入¥" + CWTJ_Base::GetLocaleDouble(dczsr) + "（含税，税率13%）");
    else
        vecAllLine.push_back("                                假设：固定资产账面原值¥" + CWTJ_Base::GetLocaleDouble(m_dgdzc) + "，累计折旧¥" + CWTJ_Base::GetLocaleDouble(dljzj)
                             + "，残值变卖收入¥" + CWTJ_Base::GetLocaleDouble(dczsr) + "（含税，征收率1%）");
    vecAllLine.push_back("                            </p>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                1. 转出固定资产账面原值及累计折旧：<br>\n"
                         "                                借：固定资产清理 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;累计折旧 " + CWTJ_Base::GetLocaleDouble(dljzj) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产 " + CWTJ_Base::GetLocaleDouble(m_dgdzc) + "<br><br>\n"
                         "                                2. 确认残值收入：<br>\n"
                         "                                借：银行存款 " + CWTJ_Base::GetLocaleDouble(dczsr) + "<br>");
    double dgdzcql = 0.0f;
    if (eqylx == eqylx_ybnsr)
    {
        dgdzcql = dczsr/1.13;
        vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dczsr/1.13) + "（" + CWTJ_Base::GetLocaleDouble(dczsr) + "÷1.13）<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税（销项税额）" + CWTJ_Base::GetLocaleDouble(dczsr/1.13*0.13) + "<br><br>");
    }
    else
    {
        if (dczsr/1.01 > 300000.0f)
        {
            dgdzcql = dczsr/1.01;
            vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dczsr/1.01) + "（" + CWTJ_Base::GetLocaleDouble(dczsr) + "÷1.01）<br>\n"
                                 "                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税" + CWTJ_Base::GetLocaleDouble(dczsr/1.01*0.01) + "<br><br>");
        }
        else
        {
            dgdzcql = dczsr;
            vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dczsr) + "<br><br>");
        }
    }
    vecAllLine.push_back("                                3. 结转报废损失：<br>\n"
                         "                                借：营业外支出-非常损失 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dgdzcql) + "（" + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj) + " - " + CWTJ_Base::GetLocaleDouble(dgdzcql) + "）<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(m_dgdzc-dljzj-dgdzcql) + "\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 bg-light rounded-xl p-5\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-3\">税务处理要点</h4>\n"
                         "                            <ul class=\"list-disc pl-5 space-y-2 text-gray-600\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <li>企业所得税：报废损失需凭《报废决议》《鉴定报告》《残值收入凭证》税前扣除，无证据链不可扣除</li>\n"
                             "                                <li>增值税：残值收入需按适用税率申报，无收入则无需缴纳</li>\n"
                             "                                <li>留存资料：需保存报废资产照片、鉴定报告、内部决议等，以备税务核查</li>");
    else
    {
        if (dczsr/1.01 > 300000.0f)
            vecAllLine.push_back("                                <li>增值税：残值收入按1%征收率申报</li>\n"
                                 "                                <li>企业所得税：报废损失需凭《报废决议》《残值收入收据》《资产照片》税前扣除，小规模纳税人账务简单，证据链可适当简化（但需完整）</li>\n"
                                 "                                <li>无需进项转出：小规模纳税人采购固定资产时通常未抵扣进项税额，报废时无需做“进项税额转出”</li>");
        else
            vecAllLine.push_back("                                <li>增值税：由于残值收入不含税部分未超30万（季度增值税免税额度），直接将" + CWTJ_Base::GetLocaleDouble(dczsr) + "元计入“固定资产清理”</li>\n"
                                 "                                <li>企业所得税：报废损失需凭《报废决议》《残值收入收据》《资产照片》税前扣除，小规模纳税人账务简单，证据链可适当简化（但需完整）</li>\n"
                                 "                                <li>无需进项转出：小规模纳税人采购固定资产时通常未抵扣进项税额，报废时无需做“进项税额转出”</li>");
    }
    vecAllLine.push_back("                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <div class=\"step-number mr-3\">3</div>\n"
                         "                            <h3 class=\"text-xl font-semibold text-neutral\">抵债或分配给股东（特殊场景）</h3>\n"
                         "                        </div>\n"
                         "                        <p class=\"text-gray-600 ml-14 mb-5\">\n"
                         "                            适用于企业有未清偿债务或需向股东分配剩余资产的情况，需按视同销售处理。\n"
                         "                        </p>\n"
                         "                        <div class=\"ml-14 grid md:grid-cols-2 gap-6\">\n"
                         "                            <div class=\"bg-light rounded-xl p-5\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-3\">3.1 抵债处理</h4>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <p class=\"text-gray-600 mb-3\">操作：与债权人签订《债务重组协议》，以固定资产抵偿应付账款，需明确资产评估价及抵债金额。</p>");
    else
        vecAllLine.push_back("                                <p class=\"text-gray-600 mb-3\">操作：与债权人签订《债务重组协议》，以固定资产抵偿应付账款，按评估价（或协商价）作为含税价核算。</p>");
    vecAllLine.push_back("                                <h5 class=\"font-medium text-neutral mb-2\">核心税务点</h5>\n"
                         "                                <ul class=\"list-disc pl-5 space-y-1 text-gray-600 text-sm\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                    <li>按评估价视同销售，计算增值税销项税额</li>\n"
                             "                                    <li>抵债金额与资产账面净值差额计入“营业外支出”或“营业外收入”</li>");
    else
        vecAllLine.push_back("                                    <li>按协商价视同销售，按1%征收率计算增值税</li>\n"
                             "                                    <li>无需专业评估，协商价需双方签字确认，作为计税依据</li>");
    vecAllLine.push_back("                                </ul>\n"
                         "                            </div>\n"
                         "                            <div class=\"bg-light rounded-xl p-5\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-3\">3.2 分配给股东</h4>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <p class=\"text-gray-600 mb-3\">操作：出具股东会决议，按评估价将固定资产分配给股东，需办理产权过户。</p>");
    else
        vecAllLine.push_back("                                <p class=\"text-gray-600 mb-3\">操作：出具股东会决议，按协商价将固定资产分配给股东，完成资产交接（无需收款）。</p>");
    vecAllLine.push_back("                                <h5 class=\"font-medium text-neutral mb-2\">核心税务点</h5>\n"
                         "                                <ul class=\"list-disc pl-5 space-y-1 text-gray-600 text-sm\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                    <li>企业按评估价视同销售，缴纳增值税及企业所得税</li>\n"
                             "                                    <li>股东需按“股息红利所得”缴纳20%个人所得税（企业代扣代缴）</li>");
    else
        vecAllLine.push_back("                                    <li>企业按协商价（含税）视同销售，按1%征收率缴增值税</li>\n"
                             "                                    <li>股东需按“股息红利所得”缴20%个人所得税（小规模企业需代扣代缴，金额较小时易遗漏，需重点关注）</li>");
    vecAllLine.push_back("                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number mr-4\">\n"
                         "                            <i class=\"fa fa-check-square-o\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">注销前收尾核查（关键步骤）</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"section-divider\"></div>\n"
                         "                    <div class=\"grid md:grid-cols-3 gap-6 mt-6\">\n"
                         "                        <div class=\"bg-light rounded-xl p-5 card-transition\">\n"
                         "                            <div class=\"flex items-center mb-1\">\n"
                         "                                <div class=\"text-primary text-2xl mb-3\">\n"
                         "                                    <i class=\"fa fa-book\"></i>\n"
                         "                                </div>\n"
                         "                                <h3 class=\"font-semibold text-lg text-neutral mb-2 ml-2\">账务清零确认</h3>\n"
                         "                            </div>"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                处置完成后，需确保“固定资产”“累计折旧”“固定资产清理”科目余额全部为0，无残留余额。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                        <div class=\"bg-light rounded-xl p-5 card-transition\">\n"
                         "                            <div class=\"flex items-center mb-1\">\n"
                         "                                <div class=\"text-primary text-2xl mb-3\">\n"
                         "                                    <i class=\"fa fa-file-text\"></i>\n"
                         "                                </div>\n"
                         "                                <h3 class=\"font-semibold text-lg text-neutral mb-2 ml-2\">税务合规验证</h3>\n"
                         "                            </div>"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                完成最后一期增值税、企业所得税申报，缴纳处置相关税费；留存所有凭证（发票、合同、决议）≥10年。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                        <div class=\"bg-light rounded-xl p-5 card-transition\">\n"
                         "                            <div class=\"flex items-center mb-1\">\n"
                         "                                <div class=\"text-primary text-2xl mb-3\">\n"
                         "                                    <i class=\"fa fa-building\"></i>\n"
                         "                                </div>\n"
                         "                                <h3 class=\"font-semibold text-lg text-neutral mb-2 ml-2\">工商清算配合</h3>\n"
                         "                            </div>"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                在清算报告中单独列明固定资产处置明细（方式、金额、税费），由清算组签字确认，提交工商部门"
                         + (QString)((eqylx==eqylx_xgm)?"（小规模企业清算报告可简化）":"") + "。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-t-4 border-danger\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number mr-4 bg-danger\">\n"
                         "                            <i class=\"fa fa-exclamation-triangle\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">关键风险提示</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4 mt-6\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"w-6 h-6 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-3 mt-0.5 flex-shrink-0\">\n"
                         "                                <i class=\"fa fa-ban text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">禁止隐匿或无偿转移</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    不得将固定资产无偿赠送他人或私下转移（如股东无偿占用），否则视为“视同销售”，需追缴税款+滞纳金+罚款。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"w-6 h-6 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-3 mt-0.5 flex-shrink-0\">\n"
                         "                                <i class=\"fa fa-balance-scale text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">公允价合理性把控</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    变卖/抵债/分配价格需符合市场公允价，明显偏低（如低于" + ((eqylx==eqylx_ybnsr)?"评估价70%":"同类资产价格50%")
                         + "）会被税务机关核定销售额，补征税款。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"w-6 h-6 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-3 mt-0.5 flex-shrink-0\">\n"
                         "                                <i class=\"fa fa-home text-xs\"></i>\n"
                         "                            </div>\n"
                         "                            <div>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <p class=\"font-medium text-neutral\">不动产处置特殊风险</p>\n"
                             "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                             "                                    处置房产、土地使用权需额外缴纳土地增值税（按增值额计算），未申报会导致注销流程停滞，需提前测算税费。");
    else
        vecAllLine.push_back("                                <p class=\"font-medium text-neutral\">小规模纳税人发票风险</p>\n"
                             "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                             "                                    不得为规避税款而不开票或开具“白条”，需按实际收入开具增值税普通发票；代开专票时需确保业务真实，避免虚开风险。");
    vecAllLine.push_back("                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealWXZC(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-copyright text-primary mr-3\"></i>无形资产处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                针对账面原值 ¥" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + " 无形资产，遵循「价值判定→合规处置→税务清算→账务清零」原则，确保注销流程无遗留风险。"
                         "            </p>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-5 mt-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置方式\n"
                         "            </h2>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number mr-4\">\n"
                         "                            <i class=\"fa fa-balance-scale\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">第一步：无形资产价值判定（处置基础）</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"section-divider\"></div>\n"
                         "                    <p class=\"text-gray-600 mb-8\">\n"
                         "                        注销前需先明确无形资产的“类型+价值状态”，避免盲目处置导致资产流失或税务风险，具体判定标准如下：\n"
                         "                    </p>\n"
                         "                    <div class=\"overflow-x-auto mb-8\">\n"
                         "                        <table class=\"w-full border-collapse text-sm\">\n"
                         "                            <thead>\n"
                         "                                <tr class=\"bg-light\">\n"
                         "                                    <th class=\"py-4 px-5 text-left border-b-2 border-gray-200 font-semibold w-1/4\">价值状态</th>\n"
                         "                                    <th class=\"py-4 px-5 text-left border-b-2 border-gray-200 font-semibold w-2/4\">判定标准（含常见场景）</th>\n"
                         "                                    <th class=\"py-4 px-5 text-left border-b-2 border-gray-200 font-semibold w-1/4\">核心处置方向</th>\n"
                         "                                </tr>\n"
                         "                            </thead>\n"
                         "                            <tbody>\n"
                         "                                <tr class=\"hover:bg-gray-50 card-transition\">\n"
                         "                                    <td class=\"py-4 px-5 border-b border-gray-100 font-medium text-primary\">仍有使用价值</td>\n"
                         "                                    <td class=\"py-4 px-5 border-b border-gray-100 text-gray-600\">\n"
                         "                                        <ul class=\"list-disc pl-5 space-y-1\">\n"
                         "                                            <li>专利：在保护期内，可授权他人使用或转让</li>\n"
                         "                                            <li>商标：已注册且在有效期内，可转让或许可使用</li>\n"
                         "                                            <li>软件著作权：软件仍可正常使用，无技术淘汰风险</li>\n"
                         "                                            <li>土地使用权：未到期，可转让或用于抵债</li>\n"
                         "                                        </ul>\n"
                         "                                    </td>\n"
                         "                                    <td class=\"py-4 px-5 border-b border-gray-100 text-gray-600\">对外转让、对外投资、授权使用</td>\n"
                         "                                </tr>\n"
                         "                                <tr class=\"hover:bg-gray-50 card-transition\">\n"
                         "                                    <td class=\"py-4 px-5 border-b border-gray-100 font-medium text-danger\">无使用价值</td>\n"
                         "                                    <td class=\"py-4 px-5 border-b border-gray-100 text-gray-600\">\n"
                         "                                        <ul class=\"list-disc pl-5 space-y-1\">\n"
                         "                                            <li>专利：保护期届满、被宣告无效或技术淘汰</li>\n"
                         "                                            <li>商标：有效期满未续展、被撤销或无市场价值</li>\n"
                         "                                            <li>软件：技术过时、无法兼容新系统或无使用需求</li>\n"
                         "                                            <li>土地使用权：被政府收回、土地性质变更或无法转让</li>\n"
                         "                                        </ul>\n"
                         "                                    </td>\n"
                         "                                    <td class=\"py-4 px-5 border-b border-gray-100 text-gray-600\">合规核销（报废）</td>\n"
                         "                                </tr>\n"
                         "                            </tbody>\n"
                         "                        </table>\n"
                         "                    </div>\n"
                         "                    <div class=\"bg-light rounded-xl p-6\">\n"
                         "                        <h3 class=\"font-semibold text-lg text-primary mb-4 flex items-center\">\n"
                         "                            <i class=\"fa fa-lightbulb-o mr-2\"></i>价值判定操作建议\n"
                         "                        </h3>\n"
                         "                        <div class=\"grid md:grid-cols-2 gap-4 text-gray-600 text-sm\">\n"
                         "                            <div class=\"flex items-start\">\n"
                         "                                <i class=\"fa fa-check-circle text-secondary mt-1 mr-3\"></i>\n"
                         "                                <p>复杂无形资产（如专利、土地使用权）建议委托<span class=\"font-medium\">专业评估机构</span>出具评估报告，作为定价依据</p>\n"
                         "                            </div>\n"
                         "                            <div class=\"flex items-start\">\n"
                         "                                <i class=\"fa fa-check-circle text-secondary mt-1 mr-3\"></i>\n"
                         "                                <p>简单无形资产（如普通软件）可参考<span class=\"font-medium\">市场同类资产价格</span>，无需强制评估</p>\n"
                         "                            </div>\n"
                         "                            <div class=\"flex items-start\">\n"
                         "                                <i class=\"fa fa-check-circle text-secondary mt-1 mr-3\"></i>\n"
                         "                                <p>留存判定证据（如评估报告、专利失效通知、软件停用说明），以备税务核查</p>\n"
                         "                            </div>\n"
                         "                            <div class=\"flex items-start\">\n"
                         "                                <i class=\"fa fa-check-circle text-secondary mt-1 mr-3\"></i>\n"
                         "                                <p>土地使用权需额外确认<span class=\"font-medium\">权属证明</span>（如土地使用证），避免权属纠纷</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number mr-4\">\n"
                         "                            <i class=\"fa fa-list-alt\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">第二步：核心处置方式（附账务与税务处理）</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"section-divider\"></div>\n"
                         "                    <p class=\"text-gray-600 mb-8\">\n"
                         "                        根据无形资产价值状态选择对应处置方式，重点关注“对外转让、对外投资、核销报废”三类场景，以下为详细操作方案：\n"
                         "                    </p>\n"
                         "                    <div class=\"mb-12\">\n"
                         "                        <div class=\"flex items-center mb-5 bg-primary/5 p-4 rounded-lg\">\n"
                         "                            <div class=\"step-number mr-3 w-10 h-10 text-sm\">1</div>\n"
                         "                            <h3 class=\"text-xl font-semibold text-neutral\">对外转让（可回收资金，推荐首选）</h3>\n"
                         "                        </div>\n"
                         "                        <p class=\"text-gray-600 ml-14 mb-6\">\n"
                         "                            适用于仍有市场价值的无形资产，通过转让所有权获取资金，流程合规且能降低注销资金压力。\n"
                         "                        </p>\n"
                         "                        <div class=\"ml-14 mb-7 bg-light rounded-xl p-6\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                <i class=\"fa fa-step-forward mr-2\"></i>操作流程（共3步）\n"
                         "                            </h4>\n"
                         "                            <ol class=\"list-decimal pl-5 space-y-3 text-gray-600\">");
    int npgj = m_dwxzc; // 评估价
    npgj = transformNumber1dot1(npgj);
    double dpgj = npgj;
    int nljtx = transformDouble14int(m_dwxzc); // 累计摊销
    nljtx = findNumberWithSameFirstDigit(nljtx);
    double dljtx = nljtx;
    vecAllLine.push_back("                                <li><span class=\"font-medium\">评估定价</span>：委托评估机构出具《无形资产评估报告》，假设评估价" + CWTJ_Base::GetLocaleDouble(dpgj)
                         + "元（高于账面成本" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "元）；</li>\n"
                         "                                <li><span class=\"font-medium\">签订协议</span>：与受让方签订《无形资产转让协议》，明确转让价" + CWTJ_Base::GetLocaleDouble(dpgj)
                         + "元、付款时间（如首付50%）、权属过户时间；</li>\n"
                         "                                <li><span class=\"font-medium\">过户收款</span>：完成权属变更登记（专利/商标需到对应部门备案），对公账户收取转让款，留存过户证明和银行回单。</li>\n"
                         "                            </ol>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 mb-7\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>账务处理（示例）\n"
                         "                            </h4>\n"
                         "                            <p class=\"text-gray-600 mb-3\">\n"
                         "                                假设：转让价" + CWTJ_Base::GetLocaleDouble(dpgj) + "元（含税），账面成本" + CWTJ_Base::GetLocaleDouble(m_dwxzc) +
                         "元，累计摊销" + CWTJ_Base::GetLocaleDouble(dljtx) + "元（账面净值" + CWTJ_Base::GetLocaleDouble(m_dwxzc-dljtx) + "元），适用"
                         + ((eqylx==eqylx_ybnsr)?"增值税税率6%":"增值税征收率1%") + "。\n"
                         "                            </p>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                1. 结转账面净值并确认收入：<br>\n"
                         "                                借：银行存款 " + CWTJ_Base::GetLocaleDouble(dpgj) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;累计摊销 " + CWTJ_Base::GetLocaleDouble(dljtx) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：无形资产 " + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "<br>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税（销项税额）" + CWTJ_Base::GetLocaleDouble(dpgj/1.06*0.06) +
                             "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "÷1.06×6%）<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;资产处置损益 "
                             + CWTJ_Base::GetLocaleDouble(dpgj-(m_dwxzc-dljtx)-dpgj/1.06*0.06) +
                             "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "-(" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "-" + CWTJ_Base::GetLocaleDouble(dljtx) +
                             ")-" + CWTJ_Base::GetLocaleDouble(dpgj/1.06*0.06) + "）<br><br>");
    else
    {
        if (dpgj/1.01 > 300000.0f)
            vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税" + CWTJ_Base::GetLocaleDouble(dpgj/1.01*0.01) +
                                 "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "÷1.01×1%）<br>\n"
                                 "                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;资产处置损益 "
                                 + CWTJ_Base::GetLocaleDouble(dpgj-(m_dwxzc-dljtx)-dpgj/1.01*0.01) +
                                 "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "-(" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "-" + CWTJ_Base::GetLocaleDouble(dljtx) +
                                 ")-" + CWTJ_Base::GetLocaleDouble(dpgj/1.01*0.01) + "）<br><br>");
        else
            vecAllLine.push_back("                                &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;资产处置损益 "
                                 + CWTJ_Base::GetLocaleDouble(dpgj-(m_dwxzc-dljtx)) +
                                 "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "-(" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "-" + CWTJ_Base::GetLocaleDouble(dljtx) +
                                 ")）<br><br>");
    }
    if (eqysx==eqysx_xwqy || eqylx==eqylx_xgm)
        vecAllLine.push_back("                                2. 缴纳印花税（按“产权转移书据”0.5‰，当前企业可享受减半征收）：<br>\n"
                             "                                借：税金及附加 " + CWTJ_Base::GetLocaleDouble(dpgj*0.0005/2) + "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "×0.5‰÷2）<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dpgj*0.0005/2));
    else
        vecAllLine.push_back("                                2. 缴纳印花税（按“产权转移书据”0.5‰）：<br>\n"
                             "                                借：税金及附加 " + CWTJ_Base::GetLocaleDouble(dpgj*0.0005) + "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "×0.5‰）<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;&nbsp;贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dpgj*0.0005));
    vecAllLine.push_back("                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 bg-light rounded-xl p-6\">\n"
                         "                            <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                <i class=\"fa fa-file-text-o mr-2\"></i>税务处理要点\n"
                         "                            </h4>\n"
                         "                            <ul class=\"list-disc pl-5 space-y-2 text-gray-600\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <li><span class=\"font-medium\">增值税</span>：按“销售无形资产”适用6%税率，销项税额=含税销售额÷(1+6%)×6%，可凭进项税额抵扣；</li>\n"
                             "                                <li><span class=\"font-medium\">企业所得税</span>：转让收益（如"
                             + CWTJ_Base::GetLocaleDouble(dpgj-(m_dwxzc-dljtx)-dpgj/1.06*0.06) + "元）计入应纳税所得额，亏损可税前扣除；</li>");
    else
    {
        if (dpgj/1.01 > 300000.0f)
            vecAllLine.push_back("                                <li><span class=\"font-medium\">增值税</span>：按“销售无形资产”适用1%征收率，应纳税额=含税销售额÷(1+1%)×1%；</li>\n"
                                 "                                <li><span class=\"font-medium\">企业所得税</span>：转让收益（如"
                                 + CWTJ_Base::GetLocaleDouble(dpgj-(m_dwxzc-dljtx)-dpgj/1.01*0.01) + "元）计入应纳税所得额，亏损可税前扣除；</li>");
        else
            vecAllLine.push_back("                                <li><span class=\"font-medium\">增值税</span>：评估价不含税价未超30万，一般情况下可享受增值税免征优惠；</li>\n"
                                 "                                <li><span class=\"font-medium\">企业所得税</span>：转让收益（如"
                                 + CWTJ_Base::GetLocaleDouble(dpgj-(m_dwxzc-dljtx)) + "元）计入应纳税所得额，亏损可税前扣除；</li>");
    }
    if (eqysx==eqysx_xwqy || eqylx==eqylx_xgm)
        vecAllLine.push_back("                                <li><span class=\"font-medium\">印花税</span>：按“产权转移书据”税目缴纳0.5‰，计税依据为合同所载金额，当前企业可享受减半征收；</li>");
    else
        vecAllLine.push_back("                                <li><span class=\"font-medium\">印花税</span>：按“产权转移书据”税目缴纳0.5‰，计税依据为合同所载金额；</li>");
    vecAllLine.push_back("                                <li><span class=\"font-medium\">土地使用权特殊</span>：转让时需按增值额缴纳土地增值税（税率30%-60%），需提前测算增值率。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-12\">\n"
                         "                        <div class=\"flex items-center mb-5 bg-primary/5 p-4 rounded-lg\">\n"
                         "                            <div class=\"step-number mr-3 w-10 h-10 text-sm\">2</div>\n"
                         "                            <h3 class=\"text-xl font-semibold text-neutral\">对外投资/抵债（无资金回收，特殊场景）</h3>\n"
                         "                        </div>\n"
                         "                        <p class=\"text-gray-600 ml-14 mb-6\">\n"
                         "                            适用于企业有未清偿债务，或想以无形资产入股其他公司的场景，需按“视同销售”处理，以双方协商的公允价值为基础，确保权属清晰。\n"
                         "                        </p>\n"
                         "                        <div class=\"ml-14 grid md:grid-cols-2 gap-8\">\n"
                         "                            <div class=\"bg-light rounded-xl p-6\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                    <i class=\"fa fa-step-forward mr-2\"></i>操作流程\n"
                         "                                </h4>\n"
                         "                                <ol class=\"list-decimal pl-5 space-y-2 text-gray-600\">");
    double dczje = transformNumber1dot1(m_dwxzc, 1.25); // 偿债金额
    vecAllLine.push_back("                                    <li>与被投资方/债权人协商，以公允价值" + CWTJ_Base::GetLocaleDouble(dpgj) + "元作为抵债金额（假设债务总额"
                         + CWTJ_Base::GetLocaleDouble(dczje) + "元）；</li>\n"
                         "                                    <li>签订《债务重组协议》，明确无形资产作价" + CWTJ_Base::GetLocaleDouble(dpgj) + "元、债务清偿金额及差额处理；</li>\n"
                         "                                    <li>完成权属过户（如专利转让备案），留存协议和过户证明。</li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                    <i class=\"fa fa-book mr-2\"></i>账务处理（示例）\n"
                         "                                </h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    假设：抵债金额" + CWTJ_Base::GetLocaleDouble(dpgj) + "元（含税），债务总额" + CWTJ_Base::GetLocaleDouble(dczje) +
                         "元，账面成本" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "元，累计摊销" + CWTJ_Base::GetLocaleDouble(dljtx) + "元（账面净值"
                         + CWTJ_Base::GetLocaleDouble(m_dwxzc-dljtx) + "元），适用" + ((eqylx==eqylx_ybnsr)?"增值税税率6%":"增值税征收率1%") + "。<br><br>"
                         "                                    借：应付账款" + CWTJ_Base::GetLocaleDouble(dczje) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;累计摊销 " + CWTJ_Base::GetLocaleDouble(dljtx) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;贷：无形资产 " + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "<br>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税（销项税额）"
                             + CWTJ_Base::GetLocaleDouble(dpgj/1.06*0.06) + "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "÷1.06×6%）<br>\n"
                             "                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;资产处置损益 "
                             + CWTJ_Base::GetLocaleDouble(dpgj+dljtx-m_dwxzc-dpgj/1.06*0.06) + "<br>");
    else
    {
        if (dpgj/1.01 > 300000.0f)
            vecAllLine.push_back("                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费-应交增值税"
                                 + CWTJ_Base::GetLocaleDouble(dpgj/1.01*0.01) + "（" + CWTJ_Base::GetLocaleDouble(dpgj) + "÷1.01×1%）<br>\n"
                                 "                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;资产处置损益 "
                                 + CWTJ_Base::GetLocaleDouble(dpgj+dljtx-m_dwxzc-dpgj/1.01*0.01) + "<br>");
        else
            vecAllLine.push_back("                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;资产处置损益 "
                                 + CWTJ_Base::GetLocaleDouble(dpgj+dljtx-m_dwxzc) + "<br>");
    }
    vecAllLine.push_back("                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;营业外收入-债务重组利得 " + CWTJ_Base::GetLocaleDouble(dczje-dpgj) +
                         "（" + CWTJ_Base::GetLocaleDouble(dczje) + "-" + CWTJ_Base::GetLocaleDouble(dpgj) + "）"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"ml-14 mt-7 bg-warning/10 rounded-xl p-5 border-l-4 border-warning\">\n"
                         "                            <h4 class=\"font-medium text-neutral mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-exclamation-circle text-warning mr-2\"></i>税务特殊提示\n"
                         "                            </h4>\n"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                1. 即使无实际收款，仍需按协商价" + CWTJ_Base::GetLocaleDouble(dpgj) + "元视同销售，计算销项税额并缴纳企业所得税；<br>\n"
                         "                                2. 债务重组利得" + CWTJ_Base::GetLocaleDouble(dczje-dpgj) + "元（" + CWTJ_Base::GetLocaleDouble(dczje) +
                         "-" + CWTJ_Base::GetLocaleDouble(dpgj) + "）需计入应纳税所得额，缴纳企业所得税；<br>\n"
                         "                                3. 关联方交易（如抵债给股东控制的公司）需确保协商价公允，避免被税务机关核定调整；<br>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                4. 资产处置收益" + CWTJ_Base::GetLocaleDouble(dpgj+dljtx-m_dwxzc-dpgj/1.06*0.06) +
                         "元与债务重组利得" + CWTJ_Base::GetLocaleDouble(dczje-dpgj) + "元均需在企业所得税汇算清缴中申报。");
    else
    {
        if (dpgj/1.01 > 300000.0f)
            vecAllLine.push_back("                                4. 资产处置收益" + CWTJ_Base::GetLocaleDouble(dpgj+dljtx-m_dwxzc-dpgj/1.01*0.01) +
                             "元与债务重组利得" + CWTJ_Base::GetLocaleDouble(dczje-dpgj) + "元均需在企业所得税汇算清缴中申报。");
        else
            vecAllLine.push_back("                                4. 资产处置收益" + CWTJ_Base::GetLocaleDouble(dpgj+dljtx-m_dwxzc) +
                             "元与债务重组利得" + CWTJ_Base::GetLocaleDouble(dczje-dpgj) + "元均需在企业所得税汇算清缴中申报。");
    }
    vecAllLine.push_back("                            </p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-5 bg-primary/5 p-4 rounded-lg\">\n"
                         "                            <div class=\"step-number mr-3 w-10 h-10 text-sm\">3</div>\n"
                         "                            <h3 class=\"text-xl font-semibold text-neutral\">核销报废（无使用价值，最终选择）</h3>\n"
                         "                        </div>\n"
                         "                        <p class=\"text-gray-600 ml-14 mb-6\">\n"
                         "                            适用于无形资产已无实际价值（如专利过期、软件淘汰），需通过内部决议和证据链合规核销，避免账务残留。\n"
                         "                        </p>\n"
                         "                        <div class=\"ml-14 space-y-7\">\n"
                         "                            <div class=\"bg-light rounded-xl p-6\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                    <i class=\"fa fa-step-forward mr-2\"></i>操作流程\n"
                         "                                </h4>\n"
                         "                                <ol class=\"list-decimal pl-5 space-y-2 text-gray-600\">\n"
                         "                                    <li>出具《无形资产核销决议》，说明核销原因（如专利已到期），全体股东签字；</li>\n"
                         "                                    <li>收集失效证明（如专利局过期通知、软件停用报告、第三方技术鉴定）；</li>\n"
                         "                                    <li>大额核销（单票＞500万）需向税务机关专项申报，提交《资产损失税前扣除及纳税调整明细表》。</li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                    <i class=\"fa fa-book mr-2\"></i>账务处理（示例）\n"
                         "                                </h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    1. 转入待处理资产：<br>\n"
                         "                                    借：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dwxzc-dljtx) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;累计摊销 " + CWTJ_Base::GetLocaleDouble(dljtx) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;贷：无形资产 " + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "<br><br>\n"
                         "                                    2. 批准后核销：<br>\n"
                         "                                    借：营业外支出-非流动资产损失 " + CWTJ_Base::GetLocaleDouble(m_dwxzc-dljtx) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;贷：待处理财产损溢 " + CWTJ_Base::GetLocaleDouble(m_dwxzc-dljtx) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"bg-light rounded-xl p-6\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-4 flex items-center\">\n"
                         "                                    <i class=\"fa fa-file-text-o mr-2\"></i>税务处理要点\n"
                         "                                </h4>\n"
                         "                                <ul class=\"list-disc pl-5 space-y-2 text-gray-600\">\n"
                         "                                    <li>无增值税：因无应税收入，无需计算销项税额；</li>\n"
                         "                                    <li>企业所得税：核销损失（" + CWTJ_Base::GetLocaleDouble(m_dwxzc-dljtx) +
                         "元）需凭《决议》《失效证明》等证据链税前扣除，证据不全需纳税调增；</li>\n"
                         "                                    <li>土地使用权特殊规定：仅当土地被政府收回或无法使用时才能核销，否则需按转让处理并缴纳相关税费。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number mr-4\">\n"
                         "                            <i class=\"fa fa-check-square-o\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">第三步：注销前收尾核查（关键步骤）</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"section-divider\"></div>\n"
                         "                    <div class=\"grid md:grid-cols-3 gap-6 mt-8\">\n"
                         "                        <div class=\"bg-light rounded-xl p-6 card-transition\">\n"
                         "                            <div class=\"flex items-center mb-1\">\n"
                         "                                <div class=\"text-primary text-2.5xl mb-4\">\n"
                         "                                    <i class=\"fa fa-book\"></i>\n"
                         "                                </div>\n"
                         "                                <h3 class=\"font-semibold text-lg text-neutral mb-3 ml-2\">账务清零确认</h3>\n"
                         "                            </div>\n"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                处置后确保“无形资产”“累计摊销”科目余额为0，无残留净值；“待处理财产损溢”“资产处置损益”需结转至“本年利润”。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                        <div class=\"bg-light rounded-xl p-6 card-transition\">\n"
                         "                            <div class=\"flex items-center mb-1\">\n"
                         "                                <div class=\"text-primary text-2.5xl mb-4\">\n"
                         "                                    <i class=\"fa fa-file-text\"></i>\n"
                         "                                </div>\n"
                         "                                <h3 class=\"font-semibold text-lg text-neutral mb-3 ml-2\">税务合规验证</h3>\n"
                         "                            </div>\n"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                完成增值税（" + ((eqylx==eqylx_ybnsr)?"销项税额申报":"按1%征收率申报") +
                         "）、企业所得税（处置损益申报）、印花税申报，缴纳欠缴税款；留存所有凭证≥10年。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                        <div class=\"bg-light rounded-xl p-6 card-transition\">\n"
                         "                            <div class=\"flex items-center mb-1\">\n"
                         "                                <div class=\"text-primary text-2.5xl mb-4\">\n"
                         "                                    <i class=\"fa fa-building\"></i>\n"
                         "                                </div>\n"
                         "                                <h3 class=\"font-semibold text-lg text-neutral mb-3 ml-2\">工商清算配合</h3>\n"
                         "                            </div>\n"
                         "                            <p class=\"text-gray-600 text-sm\">\n"
                         "                                在清算报告中单独列明“无形资产处置情况”（方式、金额、税费），由清算组签字确认后提交工商部门，确保材料完整。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift border-t-4 border-danger\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number mr-4 bg-danger\">\n"
                         "                            <i class=\"fa fa-exclamation-triangle\"></i>\n"
                         "                        </div>\n"
                         "                        <h2 class=\"text-2xl font-bold text-neutral\">关键风险提示（必看）</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-5 mt-8\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"w-8 h-8 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-4 mt-0.5 flex-shrink-0\">\n"
                         "                                <i class=\"fa fa-ban text-sm\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">禁止无偿赠送或隐匿</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    不得将无形资产无偿转让给股东或关联方，否则视为“视同销售”，需追缴增值税+企业所得税+滞纳金（每日0.05%）。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"w-8 h-8 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-4 mt-0.5 flex-shrink-0\">\n"
                         "                                <i class=\"fa fa-balance-scale text-sm\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">公允价合理性把控</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    转让/投资价不得低于账面净值或评估价的70%（如评估价" + CWTJ_Base::GetLocaleDouble(m_dwxzc) + "元，转让价≤"
                         + CWTJ_Base::GetLocaleDouble(m_dwxzc*0.7) + "元），否则有可能税务机关将核定销售额，补征税款。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                        <div class=\"flex items-start\">\n"
                             "                            <div class=\"w-8 h-8 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-4 mt-0.5 flex-shrink-0\">\n"
                             "                                <i class=\"fa fa-home text-sm\"></i>\n"
                             "                            </div>\n"
                             "                            <div>\n"
                             "                                <p class=\"font-medium text-neutral\">土地使用权特殊风险</p>\n"
                             "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                             "                                    土地使用权注销前需先确认“是否已缴纳土地出让金”“是否存在抵押”，未解决上述问题将导致权属无法过户，阻碍注销流程。\n"
                             "                                </p>\n"
                             "                            </div>\n"
                             "                        </div>");
    vecAllLine.push_back("                        <div class=\"flex items-start\">\n"
                         "                            <div class=\"w-8 h-8 bg-danger/10 text-danger rounded-full flex items-center justify-center mr-4 mt-0.5 flex-shrink-0\">\n"
                         "                                <i class=\"fa fa-file-text-o text-sm\"></i>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <p class=\"font-medium text-neutral\">证据链完整性要求</p>\n"
                         "                                <p class=\"text-gray-600 text-sm mt-1\">\n"
                         "                                    核销报废需留存“内部决议+失效证明+鉴定报告”，转让需留存“评估报告+协议+过户证明”，缺少任何一项将导致税务不认可，需纳税调增。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");
    return true;
}

bool HistoricalClosureSource::DealQTYSK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    if (m_dqtysk > 0.0f)
        return DealPositiveQTYSK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
    else
        return DealNegativeQTYSK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
}

bool HistoricalClosureSource::DealPositiveQTYSK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-money text-primary mr-3\"></i>其他应收款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dqtysk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                企业注销阶段，其他应收款的处置需结合款项性质（股东借款、员工借款、其他企业借款）及可收回性，采取针对性措施，同时确保税务合规。以下是分场景的完整处置方案。"
                         "            </p>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-5 mt-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置方式\n"
                         "            </h2>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <h2 class=\"chapter-title gradient-underline\">一、核心前提：先完成款项性质核查</h2>\n"
                         "                    <p>处置前需通过查阅记账凭证、借款合同、银行流水等资料，明确其他应收款的形成原因和债务方身份，避免因性质混淆导致处置失误。</p>\n"
                         "                    <div class=\"risk-safe mt-2\">\n"
                         "                        <h2>核查要点提示</h2>\n"
                         "                        <p>1. 需区分借款是否为“经营用途”或“非经营用途”，避免后续税务认定争议；2. 关联方借款（如股东、关联企业）需单独整理台账，税务机关审核更严格。</p>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <h2 class=\"chapter-title gradient-underline\">二、分场景处置方案</h2>\n"
                         "                    <h3 class=\"section-title\">（一）股东借款（企业为债权人，股东为债务人）</h3>\n"
                         "                    <p>核心关系：股东欠企业款项，需优先明确借款是否存在“抽逃出资”或“视同分红”的税务认定风险。</p>\n"
                         "                    <h4 class=\"sub-section-title\">1. 能收回的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 清算组向股东发送书面催收函，明确还款期限（建议预留15-30天缓冲期）；"
                         "② 股东通过银行转账将款项汇入企业清算账户；③ 财务部门核对到账金额，冲销其他应收款。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                                贷：其他应收款——股东 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：若借款期限超过1年且无合理经营用途，税务机关可能认定为“视同分红”，"
                         "需按“利息、股息、红利所得”代扣股东20%个人所得税；若借款用于企业经营且及时归还，无额外税费。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-alert mb-5\">\n"
                         "                        <h2>税务风险提示</h2>\n"
                         "                        <p>即使款项收回，若借款时间过长（如超过1年）且无经营相关证明，仍可能被税务机关追溯认定为“视同分红”，需提前准备用途证明材料（如业务合同、资金流向凭证）。</p>\n"
                         "                    </div>\n"
                         "                    <h4 class=\"sub-section-title\">2. 不能收回的情况</h4>\n"
                         "                    <p>需根据是否涉及“抽逃出资”或“股东还款能力”选择处置路径：</p>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <span class=\"sub-section-title\">路径一：按“视同股息红利分配”处理（最常见）</span><br>\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 签订《借款无法收回确认协议》（股东签字+清算组盖章）；"
                         "② 收集股东无力还款证明（如股东资产负债表、银行流水、无还款能力声明）；③ 冲减未分配利润。<br></li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：利润分配——未分配利润 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                            贷：其他应收款——股东 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                        </div></li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：股东需缴纳20%个人所得税（由清算组代扣代缴）；企业不涉及额外企业所得税。</li>\n"
                         "                        <span class=\"sub-section-title\">路径二：按“抽逃出资”补回（违规纠正）</span><br>\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 若税务/工商认定为抽逃出资（如出资后短期内借出、无经营用途），股东需通过自有资金或资产补回款项；"
                         "② 补回资金存入清算账户，冲销其他应收款。<br></li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                            贷：其他应收款——股东 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                        </div></li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：补回后无额外税费，但可能面临工商部门5%-15%抽逃金额的罚款。</li>\n"
                         "                        <div class=\"risk-danger mb-5\">\n"
                         "                            <h2>违规风险警示</h2>\n"
                         "                            <p>抽逃出资若未及时补回，可能导致注销程序中止，且股东需承担补缴责任及滞纳金，严重时可能涉及行政罚款。</p>\n"
                         "                        </div>\n"
                         "                        <span class=\"sub-section-title\">路径三：股东以“第三方债权”抵债</span><br>\n"
                         "                        <p class=\"text-gray-600\">即相当于有第三方欠这个股东的钱，经三方协商，让本企业去找这个第三方拿钱。</p>"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 签订《债权转让协议》（股东、企业、第三方债务人三方签字）；</li>"
                         "② 明确股东将对第三方的" + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "元债权转让给企业抵偿债务；③ 变更债权主体为企业，后续向第三方追讨。<br>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：其他应收款——第三方企业 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                            贷：其他应收款——股东 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                        </div></li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：债权转让无增值税；若转让有溢价（如"
                         + CWTJ_Base::GetLocaleDouble(transformNumber1dot1(m_dqtysk)) + "元），股东按溢价部分20%缴纳“财产转让所得”个税。</li>\n"
                         "                    </ul>\n"
                         "                    <h3 class=\"section-title\">（二）员工借款（企业为债权人，员工为债务人）</h3>\n"
                         "                    <p>核心关系：员工因公务或个人原因欠企业款项，处置需结合“是否为公务借款”及“员工在职状态”。</p>\n"
                         "                    <h4 class=\"sub-section-title\">1. 能收回的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 对在职员工：通过工资抵扣（需员工书面同意）或直接催收还款；"
                         "② 对离职员工：发送催收函，约定还款方式（银行转账/微信支付宝）；③ 收到款项后冲销台账。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：银行存款/应付职工薪酬 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                                贷：其他应收款——员工 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：正常收回无税费；若为个人借款且超过1年未还，可能被认定为“工资薪金所得”，需并入员工工资缴纳个税。</li>\n"
                         "                    </ul>\n"
                         "                    <h4 class=\"sub-section-title\">2. 不能收回的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 收集证明材料（员工离职证明、欠款确认书、催款记录）；"
                         "② 经清算组审批后确认为坏账损失；③ 转入清算损益。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：清算损益 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                                贷：其他应收款——员工 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：向税务机关专项申报后，可在企业所得税税前扣除；无需缴纳其他税费。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-safe mb-5\">\n"
                         "                        <h2>材料留存要求</h2>\n"
                         "                        <p>需留存员工离职证明（加盖公章）、3次以上催款记录（如邮件、短信截图），确保坏账损失税前扣除证据链完整。</p>\n"
                         "                    </div>\n"
                         "                    <h3 class=\"section-title\">（三）其他企业借款（企业为债权人，非关联/关联企业为债务人）</h3>\n"
                         "                    <p>核心关系：企业间往来款或借贷，处置需重点关注“是否符合坏账损失税前扣除条件”。</p>\n"
                         "                    <h4 class=\"sub-section-title\">1. 能收回的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 依据借款合同发送催收函，明确还款金额及期限；② 若对方提出延期，签订《还款延期协议》；"
                         "③ 收到款项后，区分本金和利息（如有）分别核算。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "（本金）+ 利息；<br>\n"
                         "                                贷：其他应收款——其他企业 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                                贷：财务费用/其他业务收入（利息）。\n"
                         "                            </div>\n"
                         "                        </li>");
    QString strSdssl;
    if (eqysx == eqysx_xwqy)
        strSdssl = "5";
    else if (eqysx == eqysx_gxqy)
        strSdssl = "15";
    else
        strSdssl = "25";
    vecAllLine.push_back("                        <li><span class=\"highlight\">税务处理</span>：利息收入需按“贷款服务”缴纳" + (QString)((eqylx==eqylx_ybnsr)?"6":"1")
                         + "%增值税，并计入应纳税所得额缴纳" + strSdssl + "%企业所得税。</li>\n"
                         "                    </ul>\n"
                         "                    <h4 class=\"sub-section-title\">2. 不能收回的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 收集坏账证据（债务人破产清算文件、法院判决书、吊销营业执照证明、第三方评估报告等）；"
                         "② 会计上计提坏账并转入清算损益；③ 向税务机关提交专项申报材料。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：清算损益 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "；<br>\n"
                         "                                贷：其他应收款——其他企业 " + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：符合《财政部 国家税务总局关于企业资产损失税前扣除政策的通知》条件的，可税前扣除；"
                         "若为关联企业借款无法收回，需提供更充分证据（如关联交易定价合理性说明），否则可能不被税务机关认可。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-alert\">\n"
                         "                        <h2>关联企业借款特别提示</h2>\n"
                         "                        <p>关联企业借款无法收回时，需额外提供“关联交易定价报告”“第三方审计意见”，证明借款定价公允且无转移利润嫌疑，否则税务机关可能不予认可坏账损失。</p>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <h2 class=\"chapter-title gradient-underline\">三、共性注意事项</h2>\n"
                         "                    <div class=\"blue-rounded-box\">\n"
                         "                        <p>以下注意事项适用于所有类型其他应收款处置，需重点关注：</p>\n"
                         "                    </div>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li>1. 所有处置需留存书面证据（协议、催收记录、证明材料等），以备税务和工商核查；</li>\n"
                         "                        <li>2. 清算阶段的资产处置需按“清算所得”计算企业所得税，公式为：<br>\n"
                         "                            <span class=\"highlight\">清算所得=全部资产可变现价值或交易价格-资产计税基础-清算费用-相关税费+债务清偿损益</span>；\n"
                         "                        </li>\n"
                         "                        <li>3. 若其他应收款涉及关联方（如股东、关联企业），税务机关会加强审核，需确保处置流程合规、证据充分。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-danger\">\n"
                         "                        <h2>注销前最终核查</h2>\n"
                         "                        <p>注销前需对其他应收款处置情况进行“自查”，重点检查：1. 证据链是否完整；2. 税费是否足额缴纳；3. 关联方交易是否合规，避免注销后被税务机关追溯稽查。</p>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealNegativeQTYSK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-money text-primary mr-3\"></i>其他应收款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dqtysk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                企业注销阶段，其他应收款出现贷方余额" + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "元，本质为“企业对债务方的负债”（而非债权），需先明确负余额形成原因，"
                         "再结合款项性质制定处置方案，确保清算负债清偿合规。以下是完整应对指南。"
                         "            </p>");
    vecAllLine.push_back("            <h2 class=\"text-xl font-semibold mb-5 mt-6 text-gray-700 flex items-center\">\n"
                         "                <i class=\"fa fa-list-ol text-secondary mr-2\"></i>处置方式\n"
                         "            </h2>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <h2 class=\"chapter-title gradient-underline\">一、核心前提：明确" + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "元负余额的形成原因</h2>\n"
                         "                    <p>其他应收款贷方余额（" + CWTJ_Base::GetLocaleDouble(m_dqtysk)
                         + "元）并非传统债权，而是企业需向债务方支付的款项，常见形成原因如下，需优先通过凭证核查确认：</p>\n"
                         "                    <div class=\"negative-balance-note\">\n"
                         "                        <h3>关键性质解读</h3>\n"
                         "                        <p>其他应收款科目核算“企业应收的各类非经营款项”，贷方余额表示“实际收到的款项超过应收金额”或“需退还/支付给对方的款项”，在注销清算中需归类为“其他应付款项”管理，"
                         "未清偿完毕将无法完成注销。</p>\n"
                         "                    </div>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li>1. <span class=\"highlight\">多收款项</span>：如预先向股东/员工/其他企业收取的保证金、押金，后续未足额抵扣或需退还（最为常见）；</li>\n"
                         "                        <li>2. <span class=\"highlight\">账务调整遗留</span>：如前期错将“其他应付款”计入“其他应收款”，导致科目余额为负；</li>\n"
                         "                        <li>3. <span class=\"highlight\">债务豁免反向</span>：如对方豁免企业债务后，企业未及时调整科目，导致应收余额转为负债；</li>\n"
                         "                        <li>4. <span class=\"highlight\">预收款性质</span>：如非经营相关的预收款（如股东代垫款超额部分），需退还对方。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-alert\">\n"
                         "                        <h2>核查风险提示</h2>\n"
                         "                        <p>1. 需重点核查是否存在“错账”导致的负余额，若为账务错误需先调整至正确科目（如“其他应付款”）再处置；"
                         "2. 关联方（股东/关联企业）相关的负余额，需单独留存资金流水证明，避免被认定为“隐匿收入”。</p>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <h2 class=\"chapter-title gradient-underline\">二、分场景处置方案（按负余额形成原因分类）</h2>\n"
                         "                    <h3 class=\"section-title\">（一）场景一：多收股东/员工/其他企业的保证金/押金</h3>\n"
                         "                    <p>核心关系：企业预先收取对方保证金/押金，后续未抵扣且需退还，形成" + CWTJ_Base::GetLocaleDouble(m_dqtysk) + "元负债，需优先完成退款。</p>\n"
                         "                    <h4 class=\"sub-section-title\">1. 可正常退款的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 联系债务方（股东/员工/其他企业），确认退款账户信息及金额；"
                         "② 清算组审批退款申请，留存对方签字确认的《退款确认书》；③ 通过企业清算账户转账退款，获取银行回单；④ 冲销其他应收款负余额。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：（先将负余额重分类至其他应付款，再做退款）\n"
                         "                            <div class=\"code-block\">\n"
                         "                                第一步：重分类调整<br>\n"
                         "                                借：其他应收款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：其他应付款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br><br>\n"
                         "                                第二步：实际退款<br>\n"
                         "                                借：其他应付款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：银行存款（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：正常退款不涉及税费，但需留存《退款确认书》《银行回单》《原收款凭证》，"
                         "证明款项往来真实，避免被认定为“未计收入”。</li>\n"
                         "                    </ul>\n"
                         "                    <h4 class=\"sub-section-title\">2. 无法联系对方或对方放弃收款的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 采取“公告催收”方式（如在省级以上报刊登报公告，或通过企业官网公告），"
                         "声明退款事宜及逾期处理方式，留存公告截图/报纸原件；② 公告满30天后，若仍无对方回应，形成《无法退款情况说明》（附公告证据）；③ 清算组决议将该款项转为“营业外收入”；"
                         "④ 纳入清算所得计算企业所得税。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：其他应收款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：营业外收入（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br><br>\n"
                         "                                清算阶段结转：<br>\n"
                         "                                借：营业外收入（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：清算所得（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）。\n"
                         "                            </div>\n"
                         "                        </li>");
    QString strSdssl;
    if (eqysx == eqysx_xwqy)
        strSdssl = "5";
    else if (eqysx == eqysx_gxqy)
        strSdssl = "15";
    else
        strSdssl = "25";
    vecAllLine.push_back("                        <li><span class=\"highlight\">税务处理</span>：转为营业外收入后，需计入“清算所得”，按" + strSdssl + "%税率缴纳企业所得税；"
                         "公告材料需完整（包括公告内容、发布载体、留存证据），否则税务机关可能不认可“无法退款”理由。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-danger\">\n"
                         "                        <h2>未退款风险警示</h2>\n"
                         "                        <p>若未采取公告等方式证明“无法联系对方”，直接将负余额转收入，税务机关可能质疑“人为制造无法退款”，要求补缴税款及滞纳金；"
                         "关联方（如股东）放弃收款的，需额外提供《放弃债权声明书》，明确无关联交易定价问题。</p>\n"
                         "                    </div>\n"
                         "                    <h3 class=\"section-title\">（二）场景二：账务错误导致的负余额（如错记科目）</h3>\n"
                         "                    <p>核心关系：前期会计处理错误（如将“其他应付款”计入“其他应收款”），导致科目余额为" + CWTJ_Base::GetLocaleDouble(m_dqtysk)
                         + "元，需先纠正账务再处置。</p>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 查阅历史记账凭证、原始单据，确认错账原因（如202X年X月凭证错记科目）；"
                         "② 编制《账务调整说明》，附错账凭证复印件、正确科目依据；③ 经清算组审批后，做账务调整，将负余额转入正确科目（如“其他应付款”“应付账款”）；"
                         "④ 按调整后科目的性质处置（如其他应付款按场景一退款，应付账款按正常债务清偿）。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：（假设错记至其他应收款，正确科目为其他应付款）\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：其他应收款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：其他应付款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br><br>\n"
                         "                                后续按“其他应付款”处置（如退款）：<br>\n"
                         "                                借：其他应付款——XX（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：银行存款（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：单纯账务调整不涉及税费，但需留存《账务调整说明》《错账凭证》《原始单据》，"
                         "向税务机关证明调整合理性，避免被认定为“人为调整利润”。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-safe\">\n"
                         "                        <h2>调整要点提示</h2>\n"
                         "                        <p>1. 账务调整需“追溯至错账发生月份”，按权责发生制纠正；2. 若错账涉及以前年度损益，无需追溯调整年报，仅在清算阶段调整至正确科目即可。</p>\n"
                         "                    </div>\n"
                         "                    <h3 class=\"section-title\">（三）场景三：股东代垫款超额形成的负余额</h3>\n"
                         "                    <p>核心关系：股东为企业代垫经营款项，代垫金额超过企业应还金额，形成" + CWTJ_Base::GetLocaleDouble(m_dqtysk)
                         + "元负余额（即企业欠股东款项），需按“股东借款”处置。</p>\n"
                         "                    <h4 class=\"sub-section-title\">1. 企业有清算资金可偿还的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 整理股东代垫款的原始凭证（如股东付款截图、企业收款凭证、代垫协议），确认超额金额"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "元；② 签订《股东代垫款还款协议》，明确还款金额、账户；③ 从清算账户向股东转账还款，获取银行回单；④ 冲销其他应收款负余额。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                第一步：重分类至其他应付款——股东<br>\n"
                         "                                借：其他应收款——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：其他应付款——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br><br>\n"
                         "                                第二步：偿还股东款项<br>\n"
                         "                                借：其他应付款——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：银行存款（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：偿还股东代垫款不涉及税费，但需提供《代垫协议》《代垫资金流水》，"
                         "证明代垫行为真实且用于企业经营，避免被认定为“股东抽逃出资反向操作”。</li>\n"
                         "                    </ul>\n"
                         "                    <h4 class=\"sub-section-title\">2. 企业无清算资金，需债转股的情况</h4>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li><span class=\"highlight\">操作流程</span>：① 股东与企业签订《债转股协议》，约定将"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "元负债转为股东对企业的增资；② 修改公司章程，明确注册资本增加金额及股东持股比例；"
                         "③ 办理工商变更登记（若涉及注册资本变更）；④ 完成账务调整，将负债转为实收资本。</li>\n"
                         "                        <li><span class=\"highlight\">会计处理</span>：\n"
                         "                            <div class=\"code-block\">\n"
                         "                                第一步：重分类至其他应付款——股东<br>\n"
                         "                                借：其他应收款——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：其他应付款——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br><br>\n"
                         "                                第二步：债转股调整<br>\n"
                         "                                借：其他应付款——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）；<br>\n"
                         "                                贷：实收资本——股东（" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtysk)) + "）。\n"
                         "                            </div>\n"
                         "                        </li>\n"
                         "                        <li><span class=\"highlight\">税务处理</span>：债转股过程中，企业与股东均无需缴纳增值税；股东层面，若债转股金额与原代垫款金额一致，无溢价，"
                         "不涉及“财产转让所得”个税；若有溢价，溢价部分需按20%缴纳个税。</li>\n"
                         "                    </ul>\n"
                         "                </section>\n"
                         "                <section class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <h2 class=\"chapter-title gradient-underline\">三、共性注意事项（针对负余额处置）</h2>\n"
                         "                    <div class=\"blue-rounded-box\">\n"
                         "                        <p>其他应收款" + CWTJ_Base::GetLocaleDouble(m_dqtysk) +
                         "元（贷方余额）处置需重点关注“负债清偿合规性”，避免因未清偿或证据不足导致注销受阻，核心注意事项如下：</p>\n"
                         "                    </div>\n"
                         "                    <ul class=\"content-list\">\n"
                         "                        <li>1. <span class=\"highlight\">科目重分类优先</span>：处置前需先将负余额重分类至正确负债科目（如其他应付款、应付账款），"
                         "避免用“应收科目”直接处理负债，导致账务逻辑混乱；</li>\n"
                         "                        <li>2. <span class=\"highlight\">证据链完整性</span>：无论退款、转收入还是债转股，均需留存完整证据（如退款确认书、公告材料、代垫协议、债转股协议），"
                         "税务机关对“负余额处置”审核更关注“款项真实性”；</li>\n"
                         "                        <li>3. <span class=\"highlight\">关联方特殊核查</span>：若负余额涉及股东/关联企业，需额外提供“非关联交易证明”（如代垫款用于经营的凭证、债转股定价依据），"
                         "避免被认定为“资金占用”或“隐匿收入”；</li>\n"
                         "                        <li>4. <span class=\"highlight\">清算顺序合规</span>：负余额对应的负债需按“清算债务清偿顺序”处理（优先清偿职工债务、税款，再清偿普通债务如保证金、代垫款），"
                         "未按顺序清偿将无法通过注销审核。</li>\n"
                         "                    </ul>\n"
                         "                    <div class=\"risk-danger\">\n"
                         "                        <h2>注销前最终核查要点</h2>\n"
                         "                        <p>1. 确认负余额已全部处置（无剩余贷方余额）；2. 所有处置凭证按“时间顺序+场景分类”整理归档；"
                         "3. 若涉及转收入，需确认企业所得税已足额申报缴纳，避免注销后被追溯稽查。</p>\n"
                         "                    </div>\n"
                         "                </section>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealDQJK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-rmb text-primary mr-3\"></i>短期借款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_ddqjk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">核实借款本息，补提未付利息</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-list-ul mr-2\"></i>操作要点\n"
                         "                            </h3>");
    int nlx = m_ddqjk/25;
    nlx = findNumberWithSameFirstDigit(nlx);
    double dlx = nlx;
    vecAllLine.push_back("                            <p class=\"text-gray-600\">查阅借款合同、银行流水，确认" + CWTJ_Base::GetLocaleDouble(m_ddqjk) + "元本金无差额，"
                         "计算截至处置日的未付利息（假设核算未付利息为<span class=\"font-bold text-dark\">" + CWTJ_Base::GetLocaleDouble(dlx) + "元</span>），与债权人确认金额无争议。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：财务费用-利息支出 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                         "                                贷：应付利息-XX债权人（如银行） " + CWTJ_Base::GetLocaleDouble(dlx) + "\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税费关联\n"
                         "                            </h3>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                            <p class=\"text-gray-600\">补提的" + CWTJ_Base::GetLocaleDouble(dlx) + "元利息支出，后续需凭债权人开具的"
                         "<span class=\"font-semibold\">利息发票</span>（增值税普票/专票），在企业所得税税前扣除（需满足利率不超金融机构同期同类利率），且一般纳税人企业，取得专票可抵扣进项税。</p>");
    else
        vecAllLine.push_back("                            <p class=\"text-gray-600\">补提的" + CWTJ_Base::GetLocaleDouble(dlx) + "元利息支出，后续需凭债权人开具的"
                         "<span class=\"font-semibold\">利息发票</span>（增值税普票/专票），在企业所得税税前扣除（需满足利率不超金融机构同期同类利率）</p>");
    vecAllLine.push_back("                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">清偿借款本金与利息</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-money mr-2\"></i>操作要点\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-600\">用企业清算资金（如银行存款、资产变现款），向债权人支付<span class=\"font-bold text-dark\">"
                         + CWTJ_Base::GetLocaleDouble(m_ddqjk) + "本金+" + CWTJ_Base::GetLocaleDouble(dlx) +
                         "利息</span>，转账备注“注销清算-短期借款本息清偿”，收回债权人开具的《债务清偿证明》及利息发票。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block space-y-3\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <div>① 偿还本金与已提利息</div>\n"
                             "                                借：短期借款-XX债权人 " + CWTJ_Base::GetLocaleDouble(m_ddqjk) + "<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;应付利息-XX债权人 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                             "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_ddqjk+dlx) + "<br>\n"
                             "                                <div>② 取得利息专票（假设对方开具的税率是6%，进项税" + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "元）</div>\n"
                             "                                借：应交税费-应交增值税（进项税额）" + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "<br>\n"
                             "                                贷：财务费用-利息支出 " + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "\n"
                             "                            </div>\n"
                             "                        </div>\n"
                             "                        <div>\n"
                             "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                             "                                <i class=\"fa fa-calculator mr-2\"></i>税费处理\n"
                             "                            </h3>\n"
                             "                            <ul class=\"list-disc list-inside space-y-1 pl-2\">\n"
                             "                                <li class=\"text-gray-600\">企业所得税：扣除进项税后的" + CWTJ_Base::GetLocaleDouble(dlx/1.06) +
                             "元（" + CWTJ_Base::GetLocaleDouble(dlx) +
                             "-" + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "元）利息支出，填入企业所得税申报表“财务费用”栏，税前扣除；</li>\n"
                             "                                <li class=\"text-gray-600\">增值税：进项税需在发票开具360日内完成认证抵扣，确保注销前无欠税或留抵异常。</li>");
    else
        vecAllLine.push_back("                                <div>偿还本金与已提利息</div>\n"
                             "                                借：短期借款-XX债权人 " + CWTJ_Base::GetLocaleDouble(m_ddqjk) + "<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;应付利息-XX债权人 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                             "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_ddqjk+dlx) + "<br>\n"
                             "                            </div>\n"
                             "                        </div>\n"
                             "                        <div>\n"
                             "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                             "                                <i class=\"fa fa-calculator mr-2\"></i>税费处理\n"
                             "                            </h3>\n"
                             "                            <ul class=\"list-disc list-inside space-y-1 pl-2\">\n"
                             "                                <li class=\"text-gray-600\">企业所得税：" + CWTJ_Base::GetLocaleDouble(dlx) +
                             "元利息支出，填入企业所得税申报表“财务费用”栏，税前扣除；</li>");
    vecAllLine.push_back("                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">无力全额清偿的特殊处理</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-exclamation-triangle mr-2\"></i>操作要点\n"
                         "                            </h3>");
    double dchje = 0.0f; // 偿还金额
    int nchje = m_ddqjk;
    nchje = transformNumber1dot1(nchje, 0.9);
    nchje = findNumberWithSameFirstDigit(nchje);
    dchje = nchje;
    vecAllLine.push_back("                            <p class=\"text-gray-600\">若企业仅能偿还<span class=\"font-bold text-dark\">" + CWTJ_Base::GetLocaleDouble(dchje) +
                         "元</span>，与债权人协商豁免" + CWTJ_Base::GetLocaleDouble(m_ddqjk-dchje) + "元本金+" + CWTJ_Base::GetLocaleDouble(dlx) +
                         "元利息，签订《债务重组协议》，按" + CWTJ_Base::GetLocaleDouble(dchje) + "支付后，取得债权人出具的《债务豁免证明》。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：短期借款-XX债权人 " + CWTJ_Base::GetLocaleDouble(m_ddqjk) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;应付利息-XX债权人 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                         "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dchje) + "<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;营业外收入-债务重组利得 " + CWTJ_Base::GetLocaleDouble(m_ddqjk-dchje+dlx) + "\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税费处理\n"
                         "                            </h3>");
    QString strSdssl;
    if (eqysx == eqysx_xwqy)
        strSdssl = "5";
    else if (eqysx == eqysx_gxqy)
        strSdssl = "15";
    else
        strSdssl = "25";
    vecAllLine.push_back("                            <p class=\"text-gray-600\">豁免的" + CWTJ_Base::GetLocaleDouble(m_ddqjk-dchje+dlx) +
                         "元属于“债务重组利得”，需计入企业应纳税所得额，按<span class=\"font-semibold\">" + strSdssl + "%企业所得税税率</span>缴纳，在《企业清算所得税申报表》“其他收入”栏次申报。</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-light rounded-xl p-6 card-shadow hover-lift border-l-4 border-primary\">\n"
                         "                    <h2 class=\"text-xl font-semibold text-dark mb-4 flex items-center\">\n"
                         "                        <i class=\"fa fa-folder-open mr-2 text-primary\"></i>关键凭证留存清单\n"
                         "                    </h2>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-4\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">短期借款合同、银行放款流水</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">利息发票（增值税普票/专票）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">银行转账回单（备注清晰）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">《债务清偿证明》或《债务豁免证明》</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">《债务重组协议》（无力清偿时）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">企业所得税" + ((eqylx==eqylx_ybnsr)?"、增值税":"") + "申报报表</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealCQJK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-rmb text-primary mr-3\"></i>长期借款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dcqjk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">确认借款条款与提前到期事宜</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-file-text-o mr-2\"></i>操作要点\n"
                         "                            </h3>");
    int nlx = m_ddqjk/25;
    nlx = findNumberWithSameFirstDigit(nlx);
    double dlx = nlx;
    int nhmlx = dlx/4.0f;
    nhmlx = findNumberWithSameFirstDigit(nhmlx);
    double dhmlx = nhmlx;    // 豁免的利息
    vecAllLine.push_back("                            <p class=\"text-gray-600\">查阅" + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "元长期借款合同（原期限1年以上），确认"
                         "<span class=\"font-bold text-dark\">提前到期条款、违约金约定、担保措施</span>（如房产/设备抵押、第三方保证）；向债权人发送《提前清偿申请函》，说明企业注销原因，"
                         "协商提前还款的利息计算截止日（通常为“申请日”或“实际还款日”）及是否减免未到期利息/违约金（假设协商后无需支付违约金，未到期利息豁免" + CWTJ_Base::GetLocaleDouble(dhmlx)
                         + "元，需支付截至申请日利息" + CWTJ_Base::GetLocaleDouble(dlx) + "元）。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录（补提截至申请日未付利息）\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：财务费用-利息支出 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                         "                                贷：应付利息-XX债权人（如银行） " + CWTJ_Base::GetLocaleDouble(dlx) + "\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税费关联\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-600\">补提的" + CWTJ_Base::GetLocaleDouble(dlx) + "元利息支出，"
                         "需凭债权人后续开具的利息发票（增值税普票/专票）在企业所得税税前扣除，扣除前提为：借款用途与企业经营相关、利率不超金融机构同期同类贷款利率"
                         + ((eqylx==eqylx_ybnsr)?"；另一般纳税人企业取得专票可抵扣进项税":"") + "。</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">解除借款担保措施</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-shield mr-2\"></i>操作要点\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-600\">针对长期借款常见的担保类型，按以下流程解除担保（以“固定资产抵押”为例）："
                         "① 与债权人共同委托第三方机构出具《抵押资产估值报告》（确认资产价值覆盖借款本息）；② 向抵押登记部门（如市场监管局、不动产登记中心）提交《抵押注销申请》，附《提前清偿申请函》《估值报告》；"
                         "③ 取得《抵押注销证明》，确保担保责任终止。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录（若前期计提抵押资产减值准备）\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：固定资产减值准备（如有余额，假设为5000） 5,000<br>\n"
                         "                                贷：资产减值损失 5,000<br>\n"
                         "                                （注：无减值准备则无需此分录，直接进行后续清偿步骤）\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-exclamation-circle mr-2\"></i>注意事项\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-600\">担保解除后需留存《抵押注销证明》《估值报告》，作为后续税务注销核查资料，"
                         "避免因担保未解除导致资产无法正常处置或清偿后仍承担担保责任。</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">清偿借款本金与利息</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-money mr-2\"></i>操作要点\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-600\">从企业清算专用账户向债权人指定账户支付<span class=\"font-bold text-dark\">"
                         + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "元本金+" + CWTJ_Base::GetLocaleDouble(dlx) + "元利息</span>，转账备注“注销清算-长期借款提前清偿（本金+利息）”；"
                         "收款后要求债权人出具《债务清偿完毕证明》，明确“" + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "元长期借款及对应利息已全部清偿，债权债务关系终止，无未结清款项”。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block space-y-3\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <div>① 偿还本金与已提利息</div>\n"
                             "                                借：长期借款-XX债权人 " + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;应付利息-XX债权人 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                             "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dcqjk+dlx) + "<br>\n"
                             "                                <div>② 一般纳税人取得利息专票（假设对方开具的税率是6%，进项税" + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "元）</div>\n"
                             "                                借：应交税费-应交增值税（进项税额）" + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "<br>\n"
                             "                                贷：财务费用-利息支出 " + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06));
    else
        vecAllLine.push_back("                                <div>偿还本金与已提利息</div>\n"
                             "                                借：长期借款-XX债权人 " + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "<br>\n"
                             "                                &nbsp;&nbsp;&nbsp;应付利息-XX债权人 " + CWTJ_Base::GetLocaleDouble(dlx) + "<br>\n"
                             "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dcqjk+dlx));
    vecAllLine.push_back("                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税费处理\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-1 pl-2\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <li class=\"text-gray-600\">企业所得税：扣除进项税后的" + CWTJ_Base::GetLocaleDouble(dlx/1.06) +
                             "元（" + CWTJ_Base::GetLocaleDouble(dlx) + "-" + CWTJ_Base::GetLocaleDouble(dlx/1.06*0.06) + "元）利息支出，填入《企业清算所得税申报表》“财务费用”栏，税前扣除；</li>\n"
                             "                                <li class=\"text-gray-600\">增值税：进项税需在发票开具360日内完成认证抵扣，确保注销前增值税申报无异常；</li>");
    else
        vecAllLine.push_back("                                <li class=\"text-gray-600\">企业所得税：" + CWTJ_Base::GetLocaleDouble(dlx) + "元利息支出，"
                             "填入《企业清算所得税申报表》“财务费用”栏，税前扣除；</li>");
    if (eqylx==eqylx_xgm || eqysx==eqysx_xwqy)
        vecAllLine.push_back("                                <li class=\"text-gray-600\">印花税：若签订长期借款合同时未缴纳印花税（税率0.05‰，可减半征收），需补缴"
                             + CWTJ_Base::GetLocaleDouble(m_dcqjk*0.00005/2) + "元（" + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "×0.05‰÷2），在税务注销前完成申报缴纳。</li>");
    else
        vecAllLine.push_back("                                <li class=\"text-gray-600\">印花税：若签订长期借款合同时未缴纳印花税（税率0.05‰），需补缴"
                             + CWTJ_Base::GetLocaleDouble(m_dcqjk*0.00005) + "元（" + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "×0.05‰），在税务注销前完成申报缴纳。</li>");
    vecAllLine.push_back("                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">4</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">无力全额清偿的债务重组</h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-4\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-exclamation-triangle mr-2\"></i>操作要点\n"
                         "                            </h3>");
    double dchje = 0.0f; // 偿还金额
    int nchje = m_dcqjk;
    nchje = transformNumber1dot1(nchje, 0.9);
    nchje = findNumberWithSameFirstDigit(nchje);
    dchje = nchje;
    vecAllLine.push_back("                            <p class=\"text-gray-600\">若企业仅能偿还" + CWTJ_Base::GetLocaleDouble(dchje) + "元，与债权人协商债务重组方案：豁免"
                         + CWTJ_Base::GetLocaleDouble(m_dcqjk-dchje) + "元本金+" + CWTJ_Base::GetLocaleDouble(dlx) + "元利息，签订《债务重组协议》，"
                         "明确“企业支付" + CWTJ_Base::GetLocaleDouble(dchje) + "元后，剩余款项债权人不再追讨”；按协议支付款项后，取得《债务豁免证明》，附协议作为账务与税务处理依据。</p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：长期借款-XX债权人 " + CWTJ_Base::GetLocaleDouble(m_dcqjk) + "元<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;应付利息-XX债权人 " + CWTJ_Base::GetLocaleDouble(dlx) + "元<br>\n"
                         "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dchje) + "元<br>\n"
                         "                                &nbsp;&nbsp;&nbsp;营业外收入-债务重组利得 " + CWTJ_Base::GetLocaleDouble(m_dcqjk+dlx-dchje) + "元\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税费处理\n"
                         "                            </h3>");
    QString strSdssl;
    if (eqysx == eqysx_xwqy)
        strSdssl = "5";
    else if (eqysx == eqysx_gxqy)
        strSdssl = "15";
    else
        strSdssl = "25";
    vecAllLine.push_back("                            <p class=\"text-gray-600\">豁免的" + CWTJ_Base::GetLocaleDouble(m_dcqjk+dlx-dchje) + "元“债务重组利得”需计入企业应纳税所得额，"
                         "按<span class=\"font-semibold\">" + strSdssl + "%企业所得税税率</span>缴纳，在《企业清算所得税申报表》“其他收入”栏次申报；重组过程不涉及增值税。</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-light rounded-xl p-6 card-shadow hover-lift border-l-4 border-primary\">\n"
                         "                    <h2 class=\"text-xl font-semibold text-dark mb-4 flex items-center\">\n"
                         "                        <i class=\"fa fa-folder-open mr-2 text-primary\"></i>关键凭证留存清单\n"
                         "                    </h2>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-4\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">长期借款合同、担保合同、放款流水</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">《提前清偿申请函》《债务重组协议》（如有）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">《抵押注销证明》《估值报告》（担保解除用）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">利息发票、银行转账回单</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">《债务清偿完毕证明》或《债务豁免证明》</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span class=\"text-gray-600\">企业所得税、增值税、印花税申报凭证</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealYFZK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    if (m_dyfzk > 0.0f)
        DealPositiveYFZK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
    else
        DealNegativeYFZK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
}

bool HistoricalClosureSource::DealPositiveYFZK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-euro text-primary mr-3\"></i>应付账款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核查应付账款明细，确认债务真实性\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-6\">\n"
                         "                        <div class=\"flex flex-col md:flex-row gap-4\">\n"
                         "                            <div class=\"md:w-1/4\">\n"
                         "                                <h3 class=\"font-medium text-primary text-lg mb-2 flex items-center\">\n"
                         "                                    <i class=\"fa fa-search mr-2\"></i>操作要点\n"
                         "                                </h3>\n"
                         "                            </div>\n"
                         "                            <div class=\"md:w-3/4\">\n"
                         "                                <p class=\"text-gray-700\">\n"
                         "                                    调取" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元应付账款的完整原始凭证，逐一确认以下信息，避免因债务争议导致注销受阻：\n"
                         "                                </p>\n"
                         "                                <ul class=\"list-disc list-inside space-y-2 mt-3 pl-2 text-gray-700\">\n"
                         "                                    <li>债务对象：明确是普通供应商、关联企业还是个体工商户（例：欠付A供应商" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元采购货款）；</li>\n"
                         "                                    <li>欠款依据：核对采购合同、入库单、供应商对账单与增值税发票，确保“票、货、款”匹配；</li>\n"
                         "                                    <li>争议排查：确认是否存在超期未付、供应商催收记录，或因货物质量/服务问题产生的付款争议（如有争议需优先协商解决）。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex flex-col md:flex-row gap-4\">\n"
                         "                            <div class=\"md:w-1/4\">\n"
                         "                                <h3 class=\"font-medium text-primary text-lg mb-2 flex items-center\">\n"
                         "                                    <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                                </h3>\n"
                         "                            </div>\n"
                         "                            <div class=\"md:w-3/4\">");
    int nkjje = transformNumber1dot1(m_dyfzk, 0.1);
    nkjje = findNumberWithSameFirstDigit(nkjje);
    double dkjje = nkjje; // 扣减金额
    vecAllLine.push_back("                                <p class=\"text-gray-700 mb-3\">无争议时无需调整分录；若存在质量争议（如供应商同意扣减" + CWTJ_Base::GetLocaleDouble(dkjje)
                         + "元货款），需补记调整分录：</p>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应付账款 - A供应商 " + CWTJ_Base::GetLocaleDouble(dkjje) + "<br>\n"
                         "                                    贷：营业外收入 - 债务扣减 " + CWTJ_Base::GetLocaleDouble(dkjje) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex flex-col md:flex-row gap-4\">\n"
                         "                            <div class=\"md:w-1/4\">\n"
                         "                                <h3 class=\"font-medium text-primary text-lg mb-2 flex items-center\">\n"
                         "                                    <i class=\"fa fa-calculator mr-2\"></i>税费关联\n"
                         "                                </h3>\n"
                         "                            </div>\n"
                         "                            <div class=\"md:w-3/4\">\n"
                         "                                <p class=\"text-gray-700\">");
    QString strSdssl;
    if (eqysx == eqysx_xwqy)
        strSdssl = "5";
    else if (eqysx == eqysx_gxqy)
        strSdssl = "15";
    else
        strSdssl = "25";
    vecAllLine.push_back("                                    若因质量争议扣减的" + CWTJ_Base::GetLocaleDouble(dkjje) + "元计入“营业外收入”，需并入企业应纳税所得额，按" + strSdssl +
                         "%企业所得税税率缴纳；无争议则暂不涉及税费，后续按清偿方式处理。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            根据清算资产状况，选择处置方式\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-10\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"badge mr-3\"><i class=\"fa fa-check-circle mr-1\"></i>场景1</span>\n"
                         "                            <h3 class=\"text-lg md:text-xl font-semibold text-dark\">企业有足够资金，全额清偿</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"space-y-4 pl-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <p class=\"text-gray-700\">\n"
                         "                                    1. 向供应商发送《清算债务清偿通知》，附企业注销公告、清算方案，明确还款金额（" + CWTJ_Base::GetLocaleDouble(m_dyfzk) +
                         "元）、还款时间及账户信息；<br>\n"
                         "                                    2. 从清算专用账户转账，备注“XX企业注销清算 - 应付账款清偿（A供应商）”，保留银行转账回单；<br>\n"
                         "                                    3. 要求供应商出具《债务清偿完毕证明》（需载明“XX企业欠付的" + CWTJ_Base::GetLocaleDouble(m_dyfzk) +
                         "元应付账款已全部结清，债权债务关系终止”），并加盖公章。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应付账款 - A供应商 " + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理</h4>\n"
                         "                                <p class=\"text-gray-700\">\n"
                         "                                    全额清偿不涉及额外税费，但需留存采购合同、入库单、增值税发票、银行转账回单、《债务清偿完毕证明》，证明应付账款真实且已合法清偿，"
                         "避免税务机关认定为“虚增负债”。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-10\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"badge mr-3\"><i class=\"fa fa-exclamation-triangle mr-1\"></i>场景2</span>\n"
                         "                            <h3 class=\"text-lg md:text-xl font-semibold text-dark\">企业资产不足，协商部分清偿或债务豁免</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"space-y-4 pl-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <p class=\"text-gray-700\">");
    int npcje = transformNumber1dot1(m_dyfzk, 0.6);
    npcje = findNumberWithSameFirstDigit(npcje);
    double dpcje = npcje; // 赔偿金额
    vecAllLine.push_back("                                    1. 向供应商提交《债务协商申请》，附《资产清查报告》（说明可用于清偿的资产总额不足" + CWTJ_Base::GetLocaleDouble(m_dyfzk) +
                         "元），协商方案（例：仅支付" + CWTJ_Base::GetLocaleDouble(dpcje) + "元，剩余" + CWTJ_Base::GetLocaleDouble(m_dyfzk-dpcje) + "元豁免）；<br>\n"
                         "                                    2. 签订《债务和解协议》，明确协商结果、付款时间及双方权利义务；<br>\n"
                         "                                    3. 按协议支付" + CWTJ_Base::GetLocaleDouble(dpcje) + "元，获取银行转账回单及供应商出具的《债务豁免证明》（载明“豁免剩余"
                         + CWTJ_Base::GetLocaleDouble(m_dyfzk-dpcje) + "元应付账款，不再追讨”）。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（以“支付" + CWTJ_Base::GetLocaleDouble(dpcje) + "元、豁免"
                         + CWTJ_Base::GetLocaleDouble(m_dyfzk-dpcje) + "元”为例）</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应付账款 - A供应商 " + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dpcje) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;营业外收入 - 债务豁免收益 " + CWTJ_Base::GetLocaleDouble(m_dyfzk-dpcje) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理</h4>\n"
                         "                                <p class=\"text-gray-700\">\n"
                         "                                    豁免的" + CWTJ_Base::GetLocaleDouble(m_dyfzk-dpcje) + "元“债务豁免收益”需计入企业“清算所得”，按" + strSdssl +
                         "%企业所得税税率缴纳；需留存《债务和解协议》《债务豁免证明》，作为税务申报的备查资料。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"badge mr-3\"><i class=\"fa fa-cubes mr-1\"></i>场景3</span>\n"
                         "                            <h3 class=\"text-lg md:text-xl font-semibold text-dark\">企业无资金，以资产抵偿</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"space-y-4 pl-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <p class=\"text-gray-700\">");
    int ndzje = transformNumber1dot1(m_dyfzk, 0.96);
    ndzje = findNumberWithSameFirstDigit(ndzje, 2);
    double ddzje = ndzje; // 抵债金额
    int nchcb = transformNumber1dot1(m_dyfzk, 0.8);
    nchcb = findNumberWithSameFirstDigit(nchcb);
    double dchcb = nchcb; // 存货成本
    vecAllLine.push_back("                                    1. 与供应商协商用闲置资产（如存货、固定资产等）抵偿" + CWTJ_Base::GetLocaleDouble(m_dyfzk) +
                         "元应付账款，共同委托第三方评估机构对资产估值（例：用一批估值" + CWTJ_Base::GetLocaleDouble(ddzje) + "元的存货抵偿，差额" + CWTJ_Base::GetLocaleDouble(m_dyfzk-ddzje)
                         + "元供应商同意豁免）；<br>\n"
                         "                                    2. 签订《以资抵债协议》，明确抵偿资产名称、估值、交付时间及差额处理方式；<br>\n"
                         "                                    3. 办理资产交付手续（如存货出库、固定资产过户），获取供应商出具的《资产接收确认书》及《债务结清证明》。\n"
                         "                                </p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（以“存货估值" + CWTJ_Base::GetLocaleDouble(ddzje) + "元抵偿、差额"
                         + CWTJ_Base::GetLocaleDouble(m_dyfzk-ddzje) + "元豁免”为例）</h4>\n"
                         "                                <p class=\"text-gray-700 mb-2\">假设存货成本" + CWTJ_Base::GetLocaleDouble(dchcb) + "元，先结转存货成本，再处理债务：</p>\n"
                         "                                <div class=\"code-block space-y-4\">\n"
                         "                                    <div>① 结转抵偿存货成本</div>\n"
                         "                                    借：主营业务成本 " + CWTJ_Base::GetLocaleDouble(dchcb) + "<br>\n"
                         "                                    贷：库存商品 " + CWTJ_Base::GetLocaleDouble(dchcb) + "<br>\n"
                         "                                    <div>② 抵偿应付账款并确认豁免收益</div>\n"
                         "                                    借：应付账款 - A供应商 " + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "<br>\n"
                         "                                    贷：主营业务收入 " + CWTJ_Base::GetLocaleDouble(ddzje) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;营业外收入 - 债务豁免收益 " + CWTJ_Base::GetLocaleDouble(m_dyfzk-ddzje) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-2 text-gray-700 pl-2\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                    <li>增值税：以存货抵偿需视同销售，按估值" + CWTJ_Base::GetLocaleDouble(ddzje) + "元计算缴纳（一般纳税人按13%税率）；</li>");
    else
        vecAllLine.push_back("                                    <li>增值税：以存货抵偿需视同销售，按估值" + CWTJ_Base::GetLocaleDouble(ddzje) + "元计算缴纳（小规模纳税人按1%征收率）；</li>");
    vecAllLine.push_back("                                    <li>企业所得税：主营业务收入" + CWTJ_Base::GetLocaleDouble(ddzje) + "元+债务豁免收益" + CWTJ_Base::GetLocaleDouble(m_dyfzk-ddzje)
                         + "元=" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元，需计入清算所得，按对应税率缴纳；</li>");
    if (eqylx==eqylx_xgm || eqysx==eqysx_xwqy)
        vecAllLine.push_back("                                    <li>印花税：《以资抵债协议》需按“产权转移书据”（固定资产抵偿）或“购销合同”（存货抵偿）缴纳，税率0.03%或0.05%，且当前企业可享受减半征收。</li>");
    else
        vecAllLine.push_back("                                    <li>印花税：《以资抵债协议》需按“产权转移书据”（固定资产抵偿）或“购销合同”（存货抵偿）缴纳，税率0.03%或0.05%。</li>");
    vecAllLine.push_back("                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-7\">\n"
                         "                        <div class=\"step-number\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            特殊情况：无法联系供应商或供应商放弃债权\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-bell mr-2\"></i>操作要点\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-700\">\n"
                         "                                1. 采取“公告送达”方式：在省级以上报纸或企业信用信息公示系统发布《债务清偿公告》，载明供应商名称、应付金额（"
                         + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元）、债权申报期限（不少于45天）及逾期处理方式（视为放弃债权）；<br>\n"
                         "                                2. 公告期满后，若供应商未联系或未申报债权，整理《公告截图/报纸原件》《无法联系证明》（如快递退回单据）；<br>\n"
                         "                                3. 经清算组决议，将" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元应付账款转为“营业外收入”，并留存决议文件。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-book mr-2\"></i>会计分录\n"
                         "                            </h3>\n"
                         "                            <div class=\"code-block\">\n"
                         "                                借：应付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "<br>\n"
                         "                                贷：营业外收入 - 无法支付的应付款项 " + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税费处理\n"
                         "                            </h3>\n"
                         "                            <p class=\"text-gray-700\">\n"
                         "                                转为营业外收入的" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元需计入企业清算所得，按" + strSdssl
                         + "%企业所得税税率缴纳；公告材料需完整（含公告内容、发布载体、留存凭证），否则税务机关可能不认可“无法支付”理由，要求补缴税款及滞纳金。\n"
                         "                            </p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-light rounded-xl p-6 card-shadow hover-lift border-l-4 border-primary\">\n"
                         "                    <h2 class=\"text-xl md:text-2xl font-semibold text-dark mb-6 flex items-center\">\n"
                         "                        <i class=\"fa fa-folder-open text-primary mr-3\"></i>关键凭证留存清单\n"
                         "                    </h2>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-5\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-success mt-1 mr-3 text-lg\"></i>\n"
                         "                            <span>应付账款原始凭证（采购合同、入库单、对账单、增值税发票）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-success mt-1 mr-3 text-lg\"></i>\n"
                         "                            <span>债务处理文件（《清偿通知》《和解协议》《豁免证明》《以资抵债协议》）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-success mt-1 mr-3 text-lg\"></i>\n"
                         "                            <span>资金/资产交付凭证（银行转账回单、资产接收确认书、过户证明）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-success mt-1 mr-3 text-lg\"></i>\n"
                         "                            <span>公告材料（公告报纸原件、截图、快递退回单据）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-success mt-1 mr-3 text-lg\"></i>\n"
                         "                            <span>税费申报资料（增值税申报表、企业所得税清算申报表、印花税完税证明）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-success mt-1 mr-3 text-lg\"></i>\n"
                         "                            <span>清算组决议文件（如债务转收入的决议）</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealNegativeYFZK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-euro text-primary mr-3\"></i>应付账款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核实" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元借方余额的形成原因\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <p class=\"mb-4\">通过原始凭证（付款流水、采购合同、供应商对账单）确认余额性质，避免账务错误导致处置偏差，常见成因及核查要点如下：</p>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>形成原因</th>\n"
                         "                                <th>核查要点</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">企业多付货款</td>");
    int nyfje = transformNumber1dot1(qAbs(m_dyfzk), 0.6);
    nyfje = findNumberWithSameFirstDigit(nyfje);
    double dyfje = nyfje; // 应付金额
    double dsfje = dyfje + qAbs(m_dyfzk); // 实付金额
    vecAllLine.push_back("                                <td>核对银行付款流水与采购合同约定金额，确认是否存在“超付”（如应付" + CWTJ_Base::GetLocaleDouble(dyfje) +
                         "元却付" + CWTJ_Base::GetLocaleDouble(dsfje) + "元，形成" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元）</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">供应商退款未入账</td>\n"
                         "                                <td>确认供应商是否已退还多付款项，但企业未做账务处理（需查银行流水是否有供应商回款）</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">账务调整遗留</td>\n"
                         "                                <td>检查前期是否错将“预付账款”“其他应收款”计入“应付账款”，导致科目余额为负</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">供应商货未发却收款</td>\n"
                         "                                <td>企业已付款但供应商未交付货物，且合同解除需收回款项（需留存《合同解除协议》）</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-book mr-2\"></i>会计分录（账务错误调整）\n"
                         "                        </h3>\n"
                         "                        <p class=\"mb-2\">若核查发现是错记科目（如应计入“预付账款”却记应付账款），先调整至正确科目：</p>\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：预付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "<br>\n"
                         "                            贷：应付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "\n"
                         "                        </div>\n"
                         "                        <p class=\"mt-2 text-sm text-neutral\">（调整后应付账款余额清零，后续按“预付账款”或“其他应收款”处置）</p>\n"
                         "                    </div>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-calculator mr-2\"></i>税费关联\n"
                         "                        </h3>\n"
                         "                        <p>单纯账务调整不涉及税费，但需留存调整依据（如错记凭证复印件、正确科目归属说明），以备税务核查。</p>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            分场景处置" + CWTJ_Base::GetLocaleDouble(m_dyfzk) + "元借方余额\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：可向供应商收回多付款项（优先选择）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>向供应商发送《款项核对函》，附付款流水、超付证明，明确要求收回" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "元；</li>\n"
                         "                                    <li>供应商无异议后，签订《退款协议》，约定退款金额、账户及时间；</li>\n"
                         "                                    <li>收到退款后，获取银行回单及供应商出具的《退款确认书》。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：银行存款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "<br>\n"
                         "                                    贷：应付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "\n"
                         "                                </div>\n"
                         "                                <p class=\"mt-2 text-sm text-neutral\">（注：若已调整至“预付账款”，则贷方为“预付账款 - XX供应商”）</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理</h4>\n"
                         "                                <p class=\"text-gray-700\">收回多付款项不涉及税费，但需留存《退款协议》《银行回单》，证明款项往来真实，避免被认定为“虚增支出”。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：用多付款项抵后续采购（供应商仍有合作）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>与供应商协商，用" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "元多付款项抵偿未来采购货款，签订《抵账协议》；</li>\n"
                         "                                    <li>注销前完成最后一批采购（如采购" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "元价税合计货物）；</li>\n"
                         "                                    <li>留存采购入库单、《抵账协议》，证明抵账真实性。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <h4 class=\"font-medium text-primary mb-2\">会计分录（采购抵账），假设采购货物税率13%</h4>\n"
                             "                                <div class=\"code-block space-y-3\">\n"
                             "                                    借：库存商品 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)/1.13) + "<br>\n"
                             "                                    &nbsp;&nbsp;&nbsp;应交税费-应交增值税（进项税额） " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)/1.13*0.13) + "<br>");
    else
        vecAllLine.push_back("                                <h4 class=\"font-medium text-primary mb-2\">会计分录（采购抵账）</h4>\n"
                             "                                <div class=\"code-block space-y-3\">\n"
                             "                                    借：库存商品 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "<br>");
    vecAllLine.push_back("                                    贷：应付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                    <li>采购货物取得增值税专用发票，进项税额可抵扣；</li>");
    vecAllLine.push_back("                                    <li>抵账过程不产生额外税费，但需确保《抵账协议》明确“抵账金额、采购关联”，避免税务质疑。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景3：无法收回（供应商失联或无退款能力）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>向供应商注册地址寄送《催收函》（留存快递回执），无法送达则在省级报纸发布《催收公告》（公告期≥45天）；</li>\n"
                         "                                    <li>公告期满仍无法联系，整理《催收记录》《供应商无能力证明》（如破产公告），经清算组决议转“营业外支出”；</li>\n"
                         "                                    <li>若为“供应商未发货且合同解除”，需额外留存《合同解除协议》。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：营业外支出 - 无法收回的多付款项 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "<br>\n"
                         "                                    贷：应付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyfzk)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>企业所得税：该笔营业外支出需符合“坏账损失”条件（提供催收记录、公告、无能力证明），经税务专项申报后可税前扣除；</li>");
    QString strSdssl;
    if (eqysx == eqysx_xwqy)
        strSdssl = "5";
    else if (eqysx == eqysx_gxqy)
        strSdssl = "15";
    else
        strSdssl = "25";
    vecAllLine.push_back("                                    <li>风险提示：无法提供完整证明材料的，税务机关可能不认可该支出，需调增清算所得缴纳" + strSdssl + "%企业所得税。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-light rounded-xl p-6 card-shadow hover-lift border-l-4 border-primary\">\n"
                         "                    <h2 class=\"text-xl font-semibold text-dark mb-4 flex items-center\">\n"
                         "                        <i class=\"fa fa-folder-open text-primary mr-2\"></i>关键凭证留存清单\n"
                         "                    </h2>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-4\">\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span>基础凭证：银行付款流水、采购合同、供应商对账单、《款项核对函》</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span>处置凭证：《退款协议》《抵账协议》《催收函》《催收公告》《合同解除协议》</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span>账务调整凭证：错记科目说明、清算组决议（转营业外支出用）</span>\n"
                         "                        </div>\n"
                         "                        <div class=\"flex items-start\">\n"
                         "                            <i class=\"fa fa-check-circle text-primary mt-1 mr-2\"></i>\n"
                         "                            <span>税费凭证：增值税专用发票（抵账采购用）、企业所得税申报附表（坏账扣除用）</span>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealYFZGXC(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-address-book-o text-primary mr-3\"></i>应付职工薪酬处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核实应付职工薪酬明细与真实性\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <p class=\"mb-4\">调取应付职工薪酬台账、工资表、考勤记录及劳动合同，确认" + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "元的构成与归属，避免争议：</p>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>核查维度</th>\n"
                         "                                <th>核心要点</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">人员范围</td>");
    double dgz  = m_dyfzgxc*0.6; // 工资
    dgz = findNumberWithSameFirstDigit(dgz);
    double dpcj = m_dyfzgxc - dgz; // 赔偿金
    vecAllLine.push_back("                                <td>区分“在职员工”、“离职员工”、“离退休人员”，明确各群体应付金额（例：在职工资" + CWTJ_Base::GetLocaleDouble(dgz) +
                         "元、离职补偿金" + CWTJ_Base::GetLocaleDouble(dpcj) + "元）</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">款项性质</td>\n"
                         "                                <td>拆解为“工资薪金”、“奖金补贴”、“经济补偿金”、“代扣未缴社保公积金”，避免科目混淆</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">支付状态</td>\n"
                         "                                <td>确认是否存在历史欠款、员工对金额是否有争议（有争议需优先协商）</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-book mr-2\"></i>会计分录（补提遗漏款项）\n"
                         "                        </h3>");
    int nlt = m_dyfzgxc * 0.1;
    nlt = findNumberWithSameFirstDigit(nlt);
    double dlt = nlt; // 漏提的
    vecAllLine.push_back("                        <p class=\"mb-2\">若存在漏提的离职员工经济补偿金（如漏提" + CWTJ_Base::GetLocaleDouble(dlt) + "元），补记分录：</p>\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：管理费用/生产成本 " + CWTJ_Base::GetLocaleDouble(dlt) + "（按员工岗位归属科目）<br>\n"
                         "                            贷：应付职工薪酬 - 经济补偿金 " + CWTJ_Base::GetLocaleDouble(dlt) + "\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"alert-box mt-6\">\n"
                         "                        <h3 class=\"font-medium text-warning mb-1 flex items-center\">\n"
                         "                            <i class=\"fa fa-bullhorn mr-2\"></i>合规要求\n"
                         "                        </h3>\n"
                         "                        <p>需在企业办公场所、官网发布《职工薪酬清算公告》，告知员工注销事宜、薪酬支付时间及异议反馈方式，公告期不少于7天。</p>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            按“优先清偿顺序”全额支付\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-success text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：企业有足够资金，全额支付</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>制定支付计划：明确支付时间（注销前15日内）、方式（银行转账）、员工个人账户信息；</li>\n"
                         "                                    <li>发送《薪酬支付确认函》：附应付金额明细，员工确认后签字留存；</li>\n"
                         "                                    <li>转账支付：从清算账户转账，备注“XX企业注销-职工薪酬（姓名+款项性质）”，获取回单；</li>\n"
                         "                                    <li>获取结清证明：要求员工签署《薪酬结清确认书》，载明“款项已全额结清，无未偿债务”。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（按性质拆分）</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应付职工薪酬 - 工资薪金 " + CWTJ_Base::GetLocaleDouble(dgz) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应付职工薪酬 - 经济补偿金 " + CWTJ_Base::GetLocaleDouble(dpcj) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税务与合规处理</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>个人所得税：按“工资薪金所得”代扣个税，经济补偿金在当地上年职工平均工资3倍内免征个税；</li>\n"
                         "                                    <li>社保公积金：若含代扣未缴部分（如" + CWTJ_Base::GetLocaleDouble(dlt) + "元），需先缴至对应机构（分录：借“应付职工薪酬-社保”"
                         + CWTJ_Base::GetLocaleDouble(dlt) + "，贷“银行存款”" + CWTJ_Base::GetLocaleDouble(dlt) + "）；</li>\n"
                         "                                    <li>凭证留存：工资表、回单、《结清确认书》、个税申报记录需归档。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：企业资产不足，需变现筹集资金</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>优先变现资产：处置闲置设备、存货，通过拍卖/变卖筹集资金，确保款项优先用于薪酬支付；</li>\n"
                         "                                    <li>协商延期支付：与员工签订《薪酬延期协议》，明确最长30天延期期限，无利息约定；</li>\n"
                         "                                    <li>到账后立即支付：变现资金到账24小时内完成支付，避免二次拖欠。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（资产变现+支付）</h4>\n"
                         "                                <div class=\"code-block space-y-3\">");
    int nyz = findMinNumberWithSameDigits(m_dyfzgxc*10);
    double dyz = nyz;
    int nzj = findNumberWithSameFirstDigit(m_dyfzgxc)+findMinNumberWithSameDigits(m_dyfzgxc);
    double dzj = nzj;
    vecAllLine.push_back("                                    <div>① 变卖设备（原值" + CWTJ_Base::GetLocaleDouble(dyz) + "元，已提折旧" + CWTJ_Base::GetLocaleDouble(dzj) +
                         "元，变现" + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "元）</div>\n"
                         "                                    借：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;累计折旧 " + CWTJ_Base::GetLocaleDouble(dzj) + "<br>\n"
                         "                                    贷：固定资产 " + CWTJ_Base::GetLocaleDouble(dyz) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;营业外收入 " + CWTJ_Base::GetLocaleDouble(m_dyfzgxc+dzj-dyz) + "<br>\n"
                         "                                    <div>② 支付职工薪酬</div>\n"
                         "                                    借：应付职工薪酬 " + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"alert-box\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">注意事项</h4>\n"
                         "                                <p>资产变现需委托有资质机构出具《资产评估报告》，确保价格公允；变现款需优先支付薪酬，不得用于其他债务清偿。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            特殊情况处理（员工失联、金额争议）\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                            <i class=\"fa fa-user-o mr-2\"></i>情况1：员工失联无法联系\n"
                         "                        </h3>\n"
                         "                        <div class=\"space-y-3 pl-2\">\n"
                         "                            <p>需通过“多渠道联系+公告提存”方式处理，确保合规：</p>\n"
                         "                            <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                <li>多渠道联系：通过预留电话、邮箱、紧急联系人、原部门协助联系，留存沟通记录；</li>\n"
                         "                                <li>发布公告：在省级报纸发布《薪酬支付公告》，载明员工姓名、金额、领取期限（≥60天）；</li>\n"
                         "                                <li>提存处理：公告期满无人领取，将款项提存至当地人社局指定账户，获取《提存证明》。</li>\n"
                         "                            </ul>\n"
                         "                            <div class=\"mt-3\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（提存处理）</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应付职工薪酬 " + CWTJ_Base::GetLocaleDouble(dlt) + "（假设失联员工应付金额）<br>\n"
                         "                                    贷：其他应付款 - 提存职工薪酬 " + CWTJ_Base::GetLocaleDouble(dlt) + "<br>\n"
                         "                                    <br>\n"
                         "                                    实际提存时：<br>\n"
                         "                                    借：其他应付款 - 提存职工薪酬 " + CWTJ_Base::GetLocaleDouble(dlt) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dlt) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                            <i class=\"fa fa-exclamation-triangle mr-2\"></i>情况2：员工对金额有争议\n"
                         "                        </h3>\n"
                         "                        <div class=\"space-y-3 pl-2\">\n"
                         "                            <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                <li>内部协商：提供工资表、考勤记录等证据，与员工沟通争议点，协商达成一致后签订《争议解决协议》；</li>\n"
                         "                                <li>外部调解/仲裁：协商无果的，向当地劳动争议调解委员会申请调解，或向仲裁委申请仲裁；</li>\n"
                         "                                <li>按生效文书支付：根据调解/仲裁结果支付，留存《调解协议书》或《仲裁裁决书》。</li>\n"
                         "                            </ul>\n"
                         "                            <div class=\"mt-3\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（仲裁后调整）</h4>\n"
                         "                                <p class=\"mb-2\">若仲裁后需增加支付（原应付" + CWTJ_Base::GetLocaleDouble(dlt*2) + "元，仲裁后"
                         + CWTJ_Base::GetLocaleDouble(dlt*2*1.2) + "元）：</p>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：管理费用 " + CWTJ_Base::GetLocaleDouble(dlt*2*1.2-dlt*2) + "<br>\n"
                         "                                    贷：应付职工薪酬 " + CWTJ_Base::GetLocaleDouble(dlt*2*1.2-dlt*2) + "<br>\n"
                         "                                    <br>\n"
                         "                                    支付时：<br>\n"
                         "                                    借：应付职工薪酬 " + CWTJ_Base::GetLocaleDouble(dlt*2*1.2) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dlt*2*1.2) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-number\">4</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            税务申报与凭证归档\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税务申报\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>个税申报：注销前完成最后一次个税申报，缴纳代扣税款，获取《个税完税证明》；</li>\n"
                         "                                <li>企业所得税：已支付的" + CWTJ_Base::GetLocaleDouble(m_dyfzgxc) + "元薪酬可在清算所得税税前扣除，"
                         "填报《企业清算所得税申报表》“职工薪酬支出”栏；</li>\n"
                         "                                <li>社保公积金申报：完成最后一期社保公积金缴费申报，确保无欠缴记录。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>凭证留存清单\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>基础凭证：工资表、考勤记录、劳动合同、《薪酬清算公告》；</li>\n"
                         "                                <li>支付凭证：银行回单、《薪酬结清确认书》、《提存证明》（如有）；</li>\n"
                         "                                <li>合规凭证：个税完税证明、社保缴费凭证、调解/仲裁文书（如有）。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"danger-box mt-6 bg-red-50 border-l-3 border-danger rounded p-4\">\n"
                         "                        <h3 class=\"font-medium text-danger mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-warning mr-2\"></i>关键风险提示\n"
                         "                        </h3>\n"
                         "                        <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                            <li>清偿顺序风险：未优先支付薪酬，可能面临50%-100%欠付金额的罚款；</li>\n"
                         "                            <li>个税代扣风险：未代扣个税，企业需补缴并承担滞纳金；</li>\n"
                         "                            <li>员工维权风险：未结清薪酬可能引发仲裁/诉讼，导致注销中止。</li>\n"
                         "                        </ul>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealYJSF(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript,
                       ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString &strError)
{
    if (m_dyjsf > 0.0f)
        return DealPositiveYJSF(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, edq, strError);
    else
        return DealNegativeYJSF(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, edq, strError);
}

bool HistoricalClosureSource::DealPositiveYJSF(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript,
                               ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-btc text-primary mr-3\"></i>应交税费处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                应交税费为法定优先清偿债务，未结清将无法完成注销。"
                         "            </p>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核查" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + "元应交税费的明细构成\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <p class=\"mb-4\">通过增值税申报表、企业所得税申报表、税费台账，拆分明细并确认关键信息，避免漏缴或错缴：</p>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>税种类型</th>\n"
                         "                                <th>核查核心要点</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">增值税</td>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <td>确认是“销项-进项”应缴额或出口退税倒挂金额；核查是否有未申报销售收入</td>");
    else
        vecAllLine.push_back("                                <td>确认是销售应缴额或出口退税倒挂金额；核查是否有未申报销售收入</td>");
    vecAllLine.push_back("                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">企业所得税（季度/年度/清算）</td>\n"
                         "                                <td>区分“季度预缴欠缴”、“年度汇算补税”、“清算所得补税”，确认计算依据</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">附加税费（城建税、教育费附加、地方教育附加）</td>");
    QString strfjssl, strcjs;
    if (edq == edq_sq)
    {
        strfjssl = "12";
        strcjs   = "7";
    }
    else if (edq == edq_xcz)
    {
        strfjssl = "10";
        strcjs   = "5";
    }
    else
    {
        strfjssl = "6";
        strcjs   = "1";
    }
    if (eqylx==eqylx_xgm || eqysx==eqysx_xwqy)
        vecAllLine.push_back("                                <td>以增值税为计税依据，按注册地税率" + strfjssl + "%（当前企业可享受减半征收）确认是否足额计提</td>");
    else
        vecAllLine.push_back("                                <td>以增值税为计税依据，按注册地税率" + strfjssl + "%确认是否足额计提</td>");
    vecAllLine.push_back("                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">房产税/城镇土地使用税</td>\n"
                         "                                <td>有自有房产/土地的，确认是否按季度/年度计提，有无长期欠缴</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">滞纳金/罚款</td>\n"
                         "                                <td>确认是否因逾期申报产生滞纳金（日万分之五）、是否有违规罚款</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-book mr-2\"></i>会计分录（补提遗漏税费）\n"
                         "                        </h3>");
    // Preserve the original x87 product before integer truncation (Issue #38).
    // Storing the product as double can round it up across an integer boundary.
    int nzzs = findNumberWithSameFirstDigit(static_cast<long double>(m_dyjsf) * 0.6);
    double dzzs = nzzs; // 应交税费中包含的增值税部分
    double dcjs    = dzzs*strcjs.toInt()/100.0f;
    double djyffj  = dzzs*0.03;
    double ddfjyfj = dzzs*0.02;
    if (eqylx==eqylx_xgm || eqysx==eqysx_xwqy)
    {
        dcjs /= 2.0f;
        djyffj /= 2.0f;
        ddfjyfj /= 2.0f;
    }
    vecAllLine.push_back("                        <p class=\"mb-2\">若漏提附加税费（如增值税" + CWTJ_Base::GetLocaleDouble(dzzs) + "元对应的城建税" + CWTJ_Base::GetLocaleDouble(dcjs)
                         + "元、教育费附加" + CWTJ_Base::GetLocaleDouble(djyffj) + "元、地方教育附加" + CWTJ_Base::GetLocaleDouble(ddfjyfj) + "元）：</p>\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：税金及附加 " + CWTJ_Base::GetLocaleDouble(dcjs+djyffj+ddfjyfj) + "<br>\n"
                         "                            贷：应交税费 - 城建税 " + CWTJ_Base::GetLocaleDouble(dcjs) + "<br>\n"
                         "                            &nbsp;&nbsp;&nbsp;应交税费 - 教育费附加 " + CWTJ_Base::GetLocaleDouble(djyffj) + "<br>\n"
                         "                            &nbsp;&nbsp;&nbsp;应交税费 - 地方教育附加 " + CWTJ_Base::GetLocaleDouble(ddfjyfj) + "\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            按“税种优先级”全额清缴税款\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-success text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：企业有足够资金，直接清缴</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>制定清缴计划：按“税费所属期从早到晚”排序（如先缴2023年增值税，再缴2024年企业所得税）；</li>\n"
                         "                                    <li>线上缴纳：通过电子税务局填写《注销期税费申报表》，勾选“注销清算”标识，提交后从企业账户扣款（备注“XX企业注销-清缴XX税种”）；</li>\n"
                         "                                    <li>线下缴纳：携带营业执照副本、公章、申报表到办税服务厅，现场刷卡/转账缴纳；</li>\n"
                         "                                    <li>获取凭证：缴纳后下载电子《税收完税证明》或领取纸质证明，确保每笔税款均有对应凭证。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（按税种拆分）</h4>");
    int nsds = findNumberWithSameFirstDigit(static_cast<long double>(m_dyjsf) * 0.3, 2);
    double dsds = nsds;
    double dfjs      = m_dyjsf-dzzs-dsds;
    double dcjssl    = strcjs.toInt();
    double djfyfjsl  = 3;
    double ddfjyfjsl = 2;
    if (eqylx==eqylx_xgm || eqysx==eqysx_xwqy)
    {
        dcjssl /= 2.0f;
        djfyfjsl /= 2.0f;
        ddfjyfjsl /= 2.0f;
    }
    vecAllLine.push_back("                                <p class=\"mb-2\">假设" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + "元含增值税" + CWTJ_Base::GetLocaleDouble(dzzs)
                         + "元、企业所得税" + CWTJ_Base::GetLocaleDouble(dsds) + "元、附加税费" + CWTJ_Base::GetLocaleDouble(dfjs) + "元：</p>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应交税费 - 未交增值税 " + CWTJ_Base::GetLocaleDouble(dzzs) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应交税费 - 应交企业所得税 " + CWTJ_Base::GetLocaleDouble(dsds) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应交税费 - 城建税 " + CWTJ_Base::GetLocaleDouble(dfjs/(dcjssl+djfyfjsl+ddfjyfjsl)*dcjssl) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应交税费 - 教育费附加 " + CWTJ_Base::GetLocaleDouble(dfjs/(dcjssl+djfyfjsl+ddfjyfjsl)*djfyfjsl) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应交税费 - 地方教育附加 " + CWTJ_Base::GetLocaleDouble(dfjs/(dcjssl+djfyfjsl+ddfjyfjsl)*ddfjyfjsl) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dyjsf) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"tax-alert\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">滞纳金处理</h4>");
    int nznj = m_dyjsf/10;
    nznj = findNumberWithSameFirstDigit(nznj);
    double dznj = nznj;
    vecAllLine.push_back("                                <p>若存在" + CWTJ_Base::GetLocaleDouble(dznj) + "元滞纳金，需一并清缴（不可税前扣除），分录：<br>\n"
                         "                                <span class=\"text-sm\">借：营业外支出 - 税收滞纳金 " + CWTJ_Base::GetLocaleDouble(dznj) +
                         "；贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dznj) + "</span></p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：企业资产不足，申请特殊处理</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>申请延期缴纳：提交《延期缴纳税款申请》+《资产负债表》，说明资金困难，申请延期3个月（需税务局审批）；</li>\n"
                         "                                    <li>申请税费减免：因自然灾害/重大事故导致困难的，可申请减免附加税费或滞纳金（需提供受灾证明）；</li>");
    int nsbgz = m_dyjsf * 0.8;
    nsbgz = findNumberWithSameFirstDigit(nsbgz); // 设备估值
    double dsbgz = nsbgz; // 设备估值
    double dsbyz = dsbgz * 0.6 / 0.4; // 设备原值
    double dzj   = dsbyz - dsbgz; // 折旧
    int nTemp = m_dyjsf * 0.1;
    dzj += findNumberWithSameFirstDigit(nTemp);
    dzzs *= 0.8;
    dfjs = dzzs * (dcjssl+djfyfjsl+ddfjyfjsl) / 100.0f;
    dsds = dsbgz - dzzs - dfjs;
    vecAllLine.push_back("                                    <li>以资抵债：与税务局协商用闲置资产（如设备）抵偿税款，需委托评估机构估值（例：估值" + CWTJ_Base::GetLocaleDouble(dsbgz) +
                         "元设备抵偿" + CWTJ_Base::GetLocaleDouble(dsbgz) + "元税款，剩余" + CWTJ_Base::GetLocaleDouble(m_dyjsf-dsbgz) + "元后续筹集）。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（以资抵债示例）</h4>\n"
                         "                                <p class=\"mb-2\">用估值" + CWTJ_Base::GetLocaleDouble(dsbgz) + "元设备（原值" + CWTJ_Base::GetLocaleDouble(dsbyz)
                         + "元，已提折旧" + CWTJ_Base::GetLocaleDouble(dzj) + "元）抵偿" + CWTJ_Base::GetLocaleDouble(dsbgz) + "元税款：</p>\n"
                         "                                <div class=\"code-block space-y-3\">\n"
                         "                                    <div>① 结转设备成本</div>\n"
                         "                                    借：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dsbyz-dzj) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;累计折旧 " + CWTJ_Base::GetLocaleDouble(dzj) + "<br>\n"
                         "                                    贷：固定资产 " + CWTJ_Base::GetLocaleDouble(dsbyz) + "<br>\n"
                         "                                    <div>② 抵偿税款</div>\n"
                         "                                    借：应交税费 - 未交增值税 " + CWTJ_Base::GetLocaleDouble(dzzs) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应交税费 - 附加税费 " + CWTJ_Base::GetLocaleDouble(dfjs) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;应交税费 - 企业所得税 " + CWTJ_Base::GetLocaleDouble(dsds) + "<br>\n"
                         "                                    贷：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dsbgz) + "<br>\n"
                         "                                    <div>③ 结转清理损益</div>\n"
                         "                                    借：固定资产清理 " + CWTJ_Base::GetLocaleDouble(dsbgz-(dsbyz-dzj)) + "<br>\n"
                         "                                    贷：营业外收入 " + CWTJ_Base::GetLocaleDouble(dsbgz-(dsbyz-dzj)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"tax-alert\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">风险提示</h4>\n"
                         "                                <p>延期缴纳获批概率低，需提供充分资金困难证明；以资抵债后剩余税款仍需按期缴纳，否则面临稽查与罚款。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            税务注销申请与完税核查\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"space-y-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-file-text-o mr-2\"></i>1. 提交税务注销资料\n"
                         "                            </h3>\n"
                         "                            <p class=\"mb-2\">税款清缴完成后，向主管税务局提交以下资料：</p>\n"
                         "                            <ul class=\"list-disc list-inside space-y-1 text-gray-700 pl-2\">\n"
                         "                                <li>《注销税务登记申请表》（加盖企业公章）；</li>\n"
                         "                                <li>所有税种的《税收完税证明》（电子件需打印盖章）；</li>\n"
                         "                                <li>《企业清算所得税申报表》及清算报告；</li>\n"
                         "                                <li>营业执照副本复印件、经办人身份证复印件；</li>\n"
                         "                                <li>剩余发票（空白发票剪角作废）及《发票缴销证明》。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-search mr-2\"></i>2. 税务局核查内容\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-1 text-gray-700 pl-2\">\n"
                         "                                <li>税款是否全额清缴（无欠缴、无滞纳金、无罚款）；</li>\n"
                         "                                <li>申报数据准确性（如增值税销项与收入匹配、企业所得税计算正确）；</li>\n"
                         "                                <li>发票管理合规性（无虚开、无丢失、已完成缴销）。</li>\n"
                         "                            </ul>\n"
                         "                            <p class=\"mt-2 text-sm text-neutral\">核查周期：10-15个工作日</p>\n"
                         "                        </div>\n"
                         "                        <div class=\"tax-success\">\n"
                         "                            <h3 class=\"font-medium text-success mb-2 flex items-center\">\n"
                         "                                <i class=\"fa fa-check-circle mr-2\"></i>3. 获取《清税证明》\n"
                         "                            </h3>\n"
                         "                            <p>核查通过后，税务局出具《清税证明》，该证明是工商注销的必备文件（无此证明无法办理工商注销），需妥善归档保存。</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">4</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            凭证留存与风险防范\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>必备凭证清单\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>税费明细台账（标注税种、所属期、金额）；</li>\n"
                         "                                <li>所有《税收完税证明》《清税证明》；</li>\n"
                         "                                <li>延期/减免申请及审批文件（如有）；</li>\n"
                         "                                <li>以资抵债评估报告、抵偿协议（如有）；</li>\n"
                         "                                <li>发票缴销证明、税务注销申请表。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-shield mr-2\"></i>核心风险防范\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>逾期未缴风险：未清缴将加收日万分之五滞纳金，限制法定代表人高消费；</li>\n"
                         "                                <li>申报错误风险：明细拆分错误导致漏缴，需提前与税务专管员确认数据；</li>\n"
                         "                                <li>凭证丢失风险：《清税证明》丢失需补办，延长注销周期，需及时归档。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealNegativeYJSF(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript,
                               ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-btc text-primary mr-3\"></i>应交税费处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                应交税费借方余额本质为企业多缴/预缴税款，需优先申请退税或合规结转。"
                         "            </p>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核查" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + "元借方余额的构成与性质\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <p class=\"mb-4\">通过增值税申报表、完税证明、预缴台账确认余额来源，避免账务错误导致处置偏差：</p>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>形成原因</th>\n"
                         "                                <th>核查核心要点</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                <td class=\"font-medium\">增值税留抵税额</td>\n"
                             "                                <td>一般纳税人“进项税额＞销项税额”形成（核对申报表第20栏“期末留抵税额”）；确认是否为出口退税相关留抵</td>");
    else
        vecAllLine.push_back("                                <td class=\"font-medium\">增值税留抵税额</td>\n"
                             "                                <td>确认是否为出口退税相关留抵</td>");
    vecAllLine.push_back("                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">企业所得税超额预缴</td>\n"
                         "                                <td>季度预缴多缴或年度汇算后未退税部分（核对年度所得税申报表“应补（退）税额”为负数）</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">附加税费多缴</td>\n"
                         "                                <td>因增值税申报错误导致多缴（如增值税红字冲销但附加税费未同步调整）</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">账务处理错误</td>\n"
                         "                                <td>错将“其他应收款”计入“应交税费”（如代垫税费误记，需通过原始凭证区分）</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-book mr-2\"></i>会计分录（账务错误调整）\n"
                         "                        </h3>\n"
                         "                        <p class=\"mb-2\">若为错记科目（如应计入“其他应收款”），先调整至正确科目：</p>\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：其他应收款 - 代垫税费 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "<br>\n"
                         "                            贷：应交税费 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            分场景处置" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + "元借方余额\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-success text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：符合退税条件，申请全额退税（优先选择）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
    if (eqylx == eqylx_ybnsr)
        vecAllLine.push_back("                                    <li>增值税留抵税额（一般纳税人进项留抵退税）；</li>");
    else
        vecAllLine.push_back("                                    <li>增值税留抵税额（小微企业、出口企业等符合退税政策的行业）；</li>");
    vecAllLine.push_back("                                    <li>企业所得税超额预缴（无欠税且未过3年退税期限）；</li>\n"
                         "                                    <li>附加税费多缴（可提供原缴税凭证及更正申报表）。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ol class=\"list-decimal list-inside space-y-2 text-gray-700\">\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">准备资料</span>：《退（抵）税申请表》、完税证明、对应税种申报表、企业银行账户信息（与税务登记一致）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">提交申请</span>：线上通过电子税务局“退抵税管理”模块上传，线下到办税厅提交，获取《受理回执》（审核期约20个工作日）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">接收退税</span>：审核通过后，税款退至企业账户（备注“注销退税”），打印银行回单归档。\n"
                         "                                    </li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：银行存款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "<br>\n"
                         "                                    贷：应交税费 - 增值税留抵税额/应交企业所得税等 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"tax-note\">\n"
                         "                                <h4 class=\"font-medium text-primary mb-1\">政策提示</h4>\n"
                         "                                <p>增值税留抵退税需符合“连续6个月增量留抵税额＞0”等条件（参考财税〔2019〕39号文）；退税账户需为企业对公账户，注销前确保账户正常。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：用多缴税款抵缴其他欠税</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>");
    double dqsje = qAbs(m_dyjsf) * 0.6;
    int nqsje = findNumberWithSameFirstDigit(dqsje);
    dqsje = nqsje; // 欠税金额
    vecAllLine.push_back("                                <p class=\"text-gray-700\">企业同时存在其他税种欠缴（如房产税、土地使用税欠缴" + CWTJ_Base::GetLocaleDouble(dqsje) +
                         "元），可用" + CWTJ_Base::GetLocaleDouble(m_dyjsf) + "元抵缴欠税及滞纳金。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>与税务局沟通确认抵缴范围（通常不限税种，含滞纳金）；</li>\n"
                         "                                    <li>填写《抵缴税款确认书》，注明多缴金额、抵缴税种及所属期；</li>\n"
                         "                                    <li>抵缴后若有剩余（如" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "元抵" + CWTJ_Base::GetLocaleDouble(dqsje) +
                         "元欠税后剩" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)-dqsje) + "元），剩余部分按场景1申请退税。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（抵缴" + CWTJ_Base::GetLocaleDouble(dqsje) + "元欠税）</h4>\n"
                         "                                <div class=\"code-block space-y-3\">\n"
                         "                                    <div>① 抵缴欠税</div>\n"
                         "                                    借：应交税费 - 房产税/土地使用税 " + CWTJ_Base::GetLocaleDouble(dqsje) + "<br>\n"
                         "                                    贷：应交税费 - 增值税留抵税额/预缴企业所得税 " + CWTJ_Base::GetLocaleDouble(dqsje) + "<br>\n"
                         "                                    <div>② 剩余" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)-dqsje) + "元申请退税</div>\n"
                         "                                    借：银行存款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)-dqsje) + "<br>\n"
                         "                                    贷：应交税费 - 增值税留抵税额/预缴企业所得税 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)-dqsje) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-danger text-white text-sm mr-3\">3</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景3：无法退税（不符合条件或超期）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>增值税留抵税额（非可退税行业，如房地产、餐饮）；</li>\n"
                         "                                    <li>超过退税申请期限（自缴税日起满3年）；</li>\n"
                         "                                    <li>税务局审核后认定不符合退税条件（如凭证不全）。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>获取税务局《不予退税通知书》，注明原因及金额；</li>\n"
                         "                                    <li>形成清算组决议（全体股东签字），将" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "转为“清算损益”；</li>\n"
                         "                                    <li>在《企业清算所得税申报表》“其他所得”栏填列，参与清算所得计算。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：清算损益 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "<br>\n"
                         "                                    贷：应交税费 - 增值税留抵税额/预缴企业所得税等 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">企业所得税影响</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
    QString strSdssl;
    int nsdssl = 0;
    if (eqysx == eqysx_xwqy)
    {
        strSdssl = "5";
        nsdssl   = 5;
    }
    else if (eqysx == eqysx_gxqy)
    {
        strSdssl = "15";
        nsdssl   = 15;
    }
    else
    {
        strSdssl = "25";
        nsdssl   = 25;
    }
    vecAllLine.push_back("                                    <li>清算所得为正数时，" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)) + "元可抵减清算所得，"
                         "减少应纳税额（按" + strSdssl + "%税率计算，可少缴" + CWTJ_Base::GetLocaleDouble(qAbs(m_dyjsf)*nsdssl/100.0f) + "元）；</li>\n"
                         "                                    <li>清算所得为负数时，该损失不可结转以后年度弥补。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            凭证留存与税务注销申报\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>必备凭证清单\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>税种构成明细台账（标注多缴原因、所属期）；</li>\n"
                         "                                <li>完税证明、退（抵）税申请表、《受理回执》；</li>\n"
                         "                                <li>《不予退税通知书》（场景3用）；</li>\n"
                         "                                <li>银行回单（退税或抵缴相关）；</li>\n"
                         "                                <li>清算组决议（转清算损益用）；</li>\n"
                         "                                <li>《清税证明》（需注明多缴税款处理结果）。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-file-text-o mr-2\"></i>税务注销申报要点\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>在《注销税务登记申请表》“其他事项”栏注明处理方式（退税/抵缴/结转）；</li>\n"
                         "                                <li>附全套处理凭证复印件，确保税务局认可处理结果；</li>\n"
                         "                                <li>增值税留抵税额未退税的，需在注销申请表中单独说明原因。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"tax-alert mt-6\">\n"
                         "                        <h3 class=\"font-medium text-warning mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-exclamation-triangle mr-2\"></i>核心风险提示\n"
                         "                        </h3>\n"
                         "                        <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                            <li>退税时效风险：超过3年未申请的，税务局不予受理，需提前核查多缴税款形成时间；</li>\n"
                         "                            <li>行业限制风险：房地产、餐饮等行业的增值税留抵税额通常不予退税，需提前与专管员确认；</li>\n"
                         "                            <li>凭证缺失风险：无法提供完税证明或申报表的，可能导致退税失败，需提前整理历史资料。</li>\n"
                         "                        </ul>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealQTYFK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    if (m_dqtyfk > 0.0f)
        return DealPositiveQTYFK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
    else
        return DealNegativeQTYFK(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
}

bool HistoricalClosureSource::DealPositiveQTYFK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-credit-card-alt text-primary mr-3\"></i>其他应付款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核查" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元其他应付款的性质与真实性\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <p class=\"mb-4\">通过合同、银行流水、挂账依据等原始凭证，明确款项性质及债权方，避免后续争议：</p>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>债权类型</th>\n"
                         "                                <th>常见构成</th>\n"
                         "                                <th>核查要点</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">关联方借款</td>\n"
                         "                                <td>股东/关联企业借款</td>\n"
                         "                                <td>提供借款合同（注明利率、期限）、银行转账凭证，确认还款约定</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">非关联方应付款</td>\n"
                         "                                <td>供应商押金、客户预付款、代垫款项</td>\n"
                         "                                <td>核查业务合同（押金协议/预收款合同），确认与业务实质匹配</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">员工往来款</td>\n"
                         "                                <td>员工备用金、代垫费用</td>\n"
                         "                                <td>核对费用报销单、备用金申请单，确认未结清公务垫款</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">挂账性质款项</td>\n"
                         "                                <td>长期未支付款、账务调整遗留</td>\n"
                         "                                <td>说明挂账原因（对方失联/发票未到），提供历年对账记录</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-book mr-2\"></i>会计分录（账务错误调整）\n"
                         "                        </h3>\n"
                         "                        <p class=\"mb-2\">若错记科目（如应计入“应付账款”），先调整至正确科目：</p>\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：其他应付款 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "<br>\n"
                         "                            贷：应付账款 - XX供应商 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            分场景处置" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元其他应付款\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-success text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：真实债务且债权方明确，全额清偿</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <p class=\"text-gray-700\">关联方借款（股东要求还款）、供应商押金（需退还）、员工代垫费用（需报销）。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>向债权方发送《债务清偿确认函》，确认金额、支付方式及收款账户，债权方签字/盖章；</li>\n"
                         "                                    <li>从清算账户转账，备注“XX企业注销-清偿其他应付款”，获取银行回单；</li>\n"
                         "                                    <li>要求债权方出具《债务结清确认书》，载明“" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元已全额清偿，无其他债权债务纠纷”。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：其他应付款 - XX债权方 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"alert-box\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">合规要求</h4>\n"
                         "                                <p>支付关联方（若为个人）借款时，若约定利息未支付，需按“贷款服务”代扣个人所得税（20%）；大额支付（超5万元）需留存债权方身份证明。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：债权方同意豁免债务（无需支付）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <p class=\"text-gray-700\">关联方（股东）自愿放弃债权、非关联方因业务合作减免债务（如供应商减免尾款）。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>签订《债务豁免协议》，明确豁免金额（" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元）、原因及“债权方自愿放弃追索权”条款；</li>\n"
                         "                                    <li>关联方豁免需附加《股东决议》，非关联方豁免需加盖对方公章（个人需签字按手印）；</li>\n"
                         "                                    <li>将协议作为附件，在企业所得税清算申报时说明，避免税务争议。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：其他应付款 - XX债权方 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "<br>\n"
                         "                                    贷：营业外收入 - 债务豁免 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税务处理</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
    QString strSdssl;
    int nsdssl = 0;
    if (eqysx == eqysx_xwqy)
    {
        strSdssl = "5";
        nsdssl   = 5;
    }
    else if (eqysx == eqysx_gxqy)
    {
        strSdssl = "15";
        nsdssl   = 15;
    }
    else
    {
        strSdssl = "25";
        nsdssl   = 25;
    }
    vecAllLine.push_back("                                    <li>非关联方豁免：" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元需计入清算所得，按" + strSdssl +
                         "%缴纳企业所得税（应纳税额" + CWTJ_Base::GetLocaleDouble(m_dqtyfk*nsdssl/100.0f) + "元）；</li>\n"
                         "                                    <li>关联方豁免：符合“股东投资未到位”或“合理商业目的”，可不计入清算所得（需提供股东决议、投资协议）。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-danger text-white text-sm mr-3\">3</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景3：债权方失联或无法联系（无法支付）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <p class=\"text-gray-700\">债权方为个人（离职后失联）、债权方企业已注销或失联，无法取得联系。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>多渠道联系：通过原联系方式、公开信息（企业信用公示系统）、关联方协助联系，留存通话记录、邮件截图；</li>\n"
                         "                                    <li>公告送达：在“国家企业信用信息公示系统”或省级报纸发布《债务清偿公告》，申报期限不少于45天；</li>\n"
                         "                                    <li>归档证据链：将公告截图、报纸原件、联系记录整理，证明“已尽合理催收义务”。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：其他应付款 - XX债权方 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "<br>\n"
                         "                                    贷：营业外收入 - 无法支付款项 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"alert-box\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">税务处理</h4>\n"
                         "                                <p>" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元需全额计入清算所得，按" + strSdssl + "%缴纳企业所得税；"
                         "后续债权方主张权利时，可从清算剩余财产支付，已缴税款可申请退还或抵减。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>");
    if (m_dwfplr > m_dqtyfk)
    {
        vecAllLine.push_back("                    <div>\n"
                             "                        <div class=\"flex items-center mb-4\">\n"
                             "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-neutral text-white text-sm mr-3\">4</span>\n"
                             "                            <h3 class=\"text-lg font-semibold text-dark\">场景4：债务与股东分配抵消（仅适用于关联方）</h3>\n"
                             "                        </div>\n"
                             "                        <div class=\"pl-11 space-y-4\">\n"
                             "                            <div class=\"highlight-box\">\n"
                             "                                <h4 class=\"font-medium text-primary mb-1\">核心逻辑：债务抵消而非直接转分配</h4>\n"
                             "                                <p class=\"text-gray-700\">公司注销时有剩余利润需向股东分配（如清算后可分配利润" + CWTJ_Base::GetLocaleDouble(m_dwfplr) +
                             "元），股东对公司的" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元债权与“公司应向股东支付的利润分配款”相抵消，本质是“双向支付的抵消”，而非负债直接转为分配。</p>\n"
                             "                           </div>\n"
                             "                           <div>\n"
                             "                               <h4 class=\"font-medium text-primary mb-2\">适用前提</h4>\n"
                             "                               <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                             "                                   <li>公司清算后有可分配利润（需先清偿税款、员工薪酬等优先债务）；</li>\n"
                             "                                   <li>股东既是债权人（公司欠其" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元），又是利润分配权利人（公司应向其分配利润）；</li>\n"
                             "                                   <li>抵消金额不超过可分配利润（如可分配利润" + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "元，最多抵消"
                             + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元）。</li>\n"
                             "                                </ul>\n"
                             "                            </div>\n"
                             "                            <div>\n"
                             "                                <h4 class=\"font-medium text-primary mb-2\">操作步骤</h4>\n"
                             "                                <ol class=\"list-decimal list-inside space-y-2 text-gray-700\">\n"
                             "                                    <li>\n"
                             "                                        <span class=\"font-medium\">确认可分配利润</span>：完成清算后，经审计确认向该股东的可分配利润为"
                             + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "元；\n"
                             "                                    </li>\n"
                             "                                    <li>\n"
                             "                                        <span class=\"font-medium\">签订抵消协议</span>：明确“以股东对公司的" + CWTJ_Base::GetLocaleDouble(m_dqtyfk)
                             + "元债权，抵消公司应向股东支付的" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元利润分配款”；\n"
                             "                                    </li>\n"
                             "                                    <li>\n"
                             "                                        <span class=\"font-medium\">个税处理</span>：利润分配需按20%代扣个税，抵消部分仍需缴税（"
                             + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "×20%=" + CWTJ_Base::GetLocaleDouble(m_dqtyfk*0.2) + "元）。\n"
                             "                                    </li>\n"
                             "                                </ol>\n"
                             "                            </div>\n"
                             "                            <div>\n"
                             "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                             "                                <div class=\"code-block space-y-3\">\n"
                             "                                    <div>① 确认应付股东利润</div>\n"
                             "                                    借：利润分配 - 未分配利润 " + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "<br>\n"
                             "                                    贷：应付股利 - XX股东 " + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "<br>\n"
                             "                                    <div>② 债务与分配抵消（" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元）</div>\n"
                             "                                    借：其他应付款 - XX股东 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "<br>\n"
                             "                                    贷：应付股利 - XX股东 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "<br>\n"
                             "                                    <div>③ 支付剩余分配款及代扣个税</div>\n"
                             "                                    借：应付股利 - XX股东 " + CWTJ_Base::GetLocaleDouble(m_dwfplr-m_dqtyfk) + "（"
                             + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "元-" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元）<br>\n"
                             "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble((m_dwfplr-m_dqtyfk)*0.8) + "<br>\n"
                             "                                    &nbsp;&nbsp;&nbsp;应交税费 - 代扣个税 " + CWTJ_Base::GetLocaleDouble((m_dwfplr-m_dqtyfk)*0.2) + "（"
                             + CWTJ_Base::GetLocaleDouble(m_dwfplr-m_dqtyfk) + "元×20%）<br>\n"
                             "                                    <div>④ 缴纳个税（抵消" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元部分）</div>\n"
                             "                                    借：应交税费 - 代扣个税 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk*0.2) + "（" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) +
                             "元×20%）<br>\n"
                             "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dqtyfk*0.2) + "\n"
                             "                                </div>\n"
                             "                            </div>\n"
                             "                            <div class=\"alert-box\">\n"
                             "                                <h4 class=\"font-medium text-warning mb-1\">风险提示</h4>\n"
                             "                                <p>若公司无实际可分配利润，强行将“股东债权”转为分配，会被认定为“虚构利润分配”，面临补征个税（20%）及罚款风险。"
                             "此方案仅适用于有真实可分配利润的场景。</p>\n"
                             "                            </div>\n"
                             "                        </div>\n"
                             "                    </div>");
    };
    vecAllLine.push_back("                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            税务申报与凭证归档\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-calculator mr-2\"></i>税务申报要点\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>企业所得税清算：将“营业外收入”（债务豁免/无法支付款）填入《企业清算所得税申报表》“其他所得”栏；</li>\n"
                         "                                <li>关联方交易申报：关联方豁免需附《关联业务往来报告表》，证明交易合理性；</li>\n"
                         "                                <li>个税申报：转为股东分配时，需在“自然人电子税务局”完成代扣代缴申报，获取完税证明。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>必备凭证清单\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>基础凭证：借款合同、押金协议、挂账依据（证明债务真实性）；</li>\n"
                         "                                <li>处置凭证：银行回单、《债务结清确认书》《债务豁免协议》《股东会决议》；</li>\n"
                         "                                <li>公示凭证：《债务清偿公告》截图/报纸原件、联系记录；</li>\n"
                         "                                <li>税务凭证：个税完税证明、企业所得税清算申报表、关联业务报告表。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"alert-box mt-6\">\n"
                         "                        <h3 class=\"font-medium text-warning mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-exclamation-triangle mr-2\"></i>核心风险提示\n"
                         "                        </h3>\n"
                         "                        <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                            <li>隐瞒收入风险：无法证明债务真实性，可能被认定为未申报收入，补税并加收滞纳金；</li>\n"
                         "                            <li>关联交易风险：关联方豁免无合理目的，可能被税务机关纳税调整；</li>\n"
                         "                            <li>股东连带责任风险：未优先清偿税款/员工薪酬，优先支付股东借款，股东需承担连带责任。</li>\n"
                         "                        </ul>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealNegativeQTYFK(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-credit-card-alt text-primary mr-3\"></i>其他应付款处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                其他应付款属于负债类科目，正常余额在贷方（企业欠别人钱）；借方余额（" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) +
                         "元）表示科目性质反转，即别人欠企业的钱（企业拥有债权），需按债权追偿逻辑处置。"
                         "            </p>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            核查" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元借方余额的形成原因\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <p class=\"mb-4\">通过银行流水、合同等凭证，确认债权形成原因（对方欠企业钱的具体场景）：</p>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>债权形成原因</th>\n"
                         "                                <th>通俗解释（谁欠谁的钱）</th>\n"
                         "                                <th>核心凭证</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">企业向对方多付款项</td>");
    double dygzf = qAbs(m_dqtyfk) * 0.6;
    int nygzf = findNumberWithSameFirstDigit(dygzf);
    dygzf = nygzf; // 应该支付
    vecAllLine.push_back("                                <td>企业应付对方" + CWTJ_Base::GetLocaleDouble(dygzf) + "元，但实际支付了"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)+dygzf) + "元→对方欠企业" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元</td>\n"
                         "                                <td>付款银行回单、合同（约定应付金额）、对方确认多收的书面证明</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">对方预收企业款项后未履约</td>\n"
                         "                                <td>企业向对方预付" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元采购款，但对方未发货且未退款→对方欠企业"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元</td>\n"
                         "                                <td>预付款合同、企业付款凭证、对方未履约证明（如终止协议）</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">对方代垫款超额收回</td>\n"
                         "                                <td>对方为企业代垫费用" + CWTJ_Base::GetLocaleDouble(dygzf) + "元，企业却向其支付了"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)+dygzf) + "元→对方欠企业" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元</td>\n"
                         "                                <td>代垫费用清单、企业付款流水、费用报销凭证</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">账务科目错记</td>\n"
                         "                                <td>应计入“其他应收款”（企业债权）却误计入“其他应付款”→形成借方余额</td>\n"
                         "                                <td>原始记账凭证、科目归属说明</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"mt-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-book mr-2\"></i>会计分录（科目错记调整）\n"
                         "                        </h3>\n"
                         "                        <p class=\"mb-2\">若本质为债权却错记“其他应付款”，需调整至“其他应收款”：</p>\n"
                         "                        <div class=\"code-block\">\n"
                         "                            借：其他应收款 - XX单位/个人 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "<br>\n"
                         "                            贷：其他应付款 - XX单位/个人 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "<br>\n"
                         "                            （调整后债权性质明确，便于后续追偿）\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            分场景处置" + CWTJ_Base::GetLocaleDouble(m_dqtyfk) + "元借方余额\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-success text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：向对方收回多付款项</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <p class=\"text-gray-700\">对方认可债务（如确认多收款项、承认未履约需退款），且有能力偿还"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>发函确认：向对方发送《债权确认函》，附付款凭证、合同等，明确欠款金额及还款要求；</li>\n"
                         "                                    <li>签订还款协议：约定还款时间、账户（企业清算账户）及违约金（逾期按日0.05%计算）；</li>\n"
                         "                                    <li>收款并确认：收到款项后，银行回单需备注“偿还欠款-XX业务”，并要求对方出具《债务结清证明》。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：银行存款 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "<br>\n"
                         "                                    贷：其他应付款 - XX单位/个人 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "<br>\n"
                         "                                    （若已调整至“其他应收款”，贷方为对应科目）"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"success-box\">\n"
                         "                                <h4 class=\"font-medium text-success mb-1\">税务说明</h4>\n"
                         "                                <p>追回欠款属于债权收回，不涉及增值税和企业所得税，只需留存《还款协议》《银行回单》证明业务真实性。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：用债权抵偿应付对方款项</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <p class=\"text-gray-700\">企业同时应付对方其他款项（如应付对方货款" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk))
                         + "元），双方同意“以对方欠企业的" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元，抵消企业欠对方的" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元”。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>签订《债务抵消协议》，明确双方互欠金额、抵消依据（附各自债权凭证）；</li>\n"
                         "                                    <li>协议需注明“抵消后双方互不拖欠”，并由双方法定代表人签字盖章；</li>\n"
                         "                                    <li>企业留存协议原件及双方债权凭证复印件，作为账务处理依据。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（假设抵偿应付账款）</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：应付账款 - XX单位 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "<br>\n"
                         "                                    贷：其他应付款 - XX单位 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-danger text-white text-sm mr-3\">3</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景3：无法收回（对方失联/无偿还能力）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>\n"
                         "                                <p class=\"text-gray-700\">对方企业注销/破产/失联、个人失踪，或经法院判决无财产可供执行，无法收回"
                         + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元债权。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点（需形成完整证据链）</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>多渠道联系：通过电话、邮件、地址寄送《催收函》，留存联系记录（如快递退回单据）；</li>\n"
                         "                                    <li>公告催收：在省级以上报纸或企业信用信息公示系统发布《催收公告》，公告期不少于60天；</li>\n"
                         "                                    <li>获取无能力证明：对方企业提供破产证明、法院裁定书，或由清算组出具《债权无法收回说明》；</li>\n"
                         "                                    <li>清算组决议：将" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "元转为“清算损失”，需全体股东签字确认。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：清算损益 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "<br>\n"
                         "                                    贷：其他应付款 - XX单位/个人 " + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税务处理</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">");
    QString strSdssl;
    int nsdssl = 0;
    if (eqysx == eqysx_xwqy)
    {
        strSdssl = "5";
        nsdssl   = 5;
    }
    else if (eqysx == eqysx_gxqy)
    {
        strSdssl = "15";
        nsdssl   = 15;
    }
    else
    {
        strSdssl = "25";
        nsdssl   = 25;
    }
    vecAllLine.push_back("                                    <li>企业所得税：" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)) +
                         "元清算损失可在企业清算所得中扣除，减少应纳税额（按" + strSdssl + "%税率计算，可少缴" + CWTJ_Base::GetLocaleDouble(qAbs(m_dqtyfk)*nsdssl/100.0f) + "元）；</li>\n"
                         "                                    <li>凭证要求：需提供《催收公告》《无能力证明》《清算组决议》，否则税务机关可能不认可该损失。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div class=\"alert-box\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">风险提示</h4>\n"
                         "                                <p>无充分证明材料的“无法收回”债权，税务机关可能认定为“虚增损失”，需调增清算所得并补缴企业所得税。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            凭证留存与税务注销申报\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>必备凭证清单（需保存10年）\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>债权形成凭证：银行付款流水、合同、对方收款确认书；</li>\n"
                         "                                <li>追偿凭证：《债权确认函》《催收函》《还款协议》《催收公告》；</li>\n"
                         "                                <li>处置结果凭证：银行收款回单、《债务结清证明》《债务抵消协议》《无偿还能力证明》；</li>\n"
                         "                                <li>内部决策凭证：清算组决议、股东签字的《债权处置确认书》。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-file-text-o mr-2\"></i>税务注销申报要点\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>在《企业清算所得税申报表》“其他支出”栏填写无法收回的债权损失，附《损失明细表》及证据链；</li>\n"
                         "                                <li>已收回或抵消的债权，需在《注销税务登记申请表》“资产处置情况”中注明处理方式；</li>\n"
                         "                                <li>税务机关实地核查时，需能提供完整凭证，证明债权真实性及处置合规性。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealSSZB(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-gg-circle text-primary mr-3\"></i>实收资本处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dsszb) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                实收资本处置需以“清偿全部债务”为前提，剩余部分按股权比例分配。"
                         "            </p>");
    vecAllLine.push_back("            <div class=\"space-y-10\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            实收资本处置的前提与核心逻辑\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"info-box mb-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2\">什么是实收资本？</h3>\n"
                         "                        <p>实收资本是股东投入企业的注册资本金（" + CWTJ_Base::GetLocaleDouble(m_dsszb) +
                         "元），属于企业所有者权益，注销时需在清偿所有债务后，根据剩余资产情况进行处置。</p>\n"
                         "                    </div>\n"
                         "                    <h3 class=\"text-lg font-semibold text-dark mb-3\">处置的法定前提</h3>\n"
                         "                    <ol class=\"list-decimal list-inside space-y-2 mb-6 pl-4\">\n"
                         "                        <li>完成企业所有资产变现（如存货、固定资产变卖）；</li>\n"
                         "                        <li>清偿全部债务（优先顺序：职工工资/社保→税款→其他债务）；</li>\n"
                         "                        <li>编制《清算资产负债表》，确认可向股东分配的剩余财产。</li>\n"
                         "                    </ol>\n"
                         "                    <h3 class=\"text-lg font-semibold text-dark mb-3\">不同清算结果下的处置逻辑</h3>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>清算结果</th>\n"
                         "                                <th>实收资本处置方式</th>\n"
                         "                                <th>核心依据</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td>资产变现后＞债务总额（有剩余财产）</td>\n"
                         "                                <td>按股权比例向股东分配剩余财产（含实收资本及增值部分）</td>\n"
                         "                                <td>《公司法》第186条清算顺序</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td>资产变现后＝债务总额（无剩余财产）</td>\n"
                         "                                <td>实收资本清零，股东无分配</td>\n"
                         "                                <td>资本优先用于偿债</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td>资产变现后＜债务总额（资不抵债）</td>\n"
                         "                                <td>实收资本不足以偿债，需按《破产法》清算</td>\n"
                         "                                <td>股东以出资额为限承担责任</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            分场景处置" + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元实收资本\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-success text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：企业清算后有剩余财产（最常见）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>");
    double dsycc = m_dsszb * 0.8 / 0.5;
    int nsycc = findNumberWithSameFirstDigit(dsycc, 2);
    dsycc = nsycc; // 剩余财产
    vecAllLine.push_back("                                <p>资产变现后扣除债务、清算费用等，仍有剩余财产（假设剩余" + CWTJ_Base::GetLocaleDouble(dsycc) +
                         "元，含原始实收资本" + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元+经营积累" + CWTJ_Base::GetLocaleDouble(dsycc-m_dsszb) + "元）。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">分配步骤</h4>\n"
                         "                                <ol class=\"list-decimal list-inside space-y-2 text-gray-700\">\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">确认股权比例</span>：如股东A占60%、股东B占40%（需与公司章程一致）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">编制分配方案</span>：明确分配金额（" + CWTJ_Base::GetLocaleDouble(dsycc) +
                         "元）、方式（银行转账）、各股东应得份额（A:" + CWTJ_Base::GetLocaleDouble(dsycc*0.6) + "元，B:" + CWTJ_Base::GetLocaleDouble(dsycc*0.4) + "元）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">股东会决议</span>：全体股东签字确认分配方案，注明“已清偿全部债务，同意按此方案分配剩余财产”；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">支付并完税</span>：向股东转账（备注“注销清算分配款”），代扣代缴自然人股东个税。\n"
                         "                                    </li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block space-y-3\">\n"
                         "                                    <div>① 结转剩余财产</div>\n"
                         "                                    借：实收资本 " + CWTJ_Base::GetLocaleDouble(m_dsszb) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;利润分配 - 未分配利润 " + CWTJ_Base::GetLocaleDouble(dsycc-m_dsszb) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：清算损益 " + CWTJ_Base::GetLocaleDouble(dsycc) + "<br>\n"
                         "                                    <div>② 向股东分配</div>\n"
                         "                                    借：清算损益 " + CWTJ_Base::GetLocaleDouble(dsycc) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dsycc-(dsycc-m_dsszb)*0.2) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费 - 代扣个人所得税 " + CWTJ_Base::GetLocaleDouble((dsycc-m_dsszb)*0.2) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税务处理（关键）</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">自然人股东</span>：分配额中超过原始出资的部分（" + CWTJ_Base::GetLocaleDouble(dsycc-m_dsszb) +
                         "元）需按“财产转让所得”缴纳20%个税（" + CWTJ_Base::GetLocaleDouble(dsycc-m_dsszb) + "×20%=" + CWTJ_Base::GetLocaleDouble((dsycc-m_dsszb)*0.2) + "元）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">法人股东</span>：从居民企业分回的剩余财产，符合条件的可免征企业所得税（《企业所得税法》第26条）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">完税凭证</span>：需在“自然人电子税务局”申报个税，取得《税收完税证明》作为分配依据。\n"
                         "                                    </li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：资产变现后无剩余财产（刚好清偿债务）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>");
    double dzw = m_dsszb * 2;
    int nzw = findNumberWithSameFirstDigit(dzw, 2);
    dzw = nzw; // 总债务
    vecAllLine.push_back("                                <p>资产变现金额扣除债务、清算费用后为零（如资产变现后含实收资本一起共" + CWTJ_Base::GetLocaleDouble(dzw) +
                         "元，债务及费用合计" + CWTJ_Base::GetLocaleDouble(dzw) + "元），实收资本" + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元全部用于偿债。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>编制《债务清偿完毕证明》，由债权人签字确认所有债务已结清；</li>\n"
                         "                                    <li>股东会决议确认“企业无剩余财产可分配，实收资本清零”；</li>\n"
                         "                                    <li>在清算报表中注明“实收资本" + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元已用于清偿债务，无余额”。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    借：实收资本 " + CWTJ_Base::GetLocaleDouble(m_dsszb) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;利润分配 - 未分配利润 （如有亏损需结转）<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：清算损益 " + CWTJ_Base::GetLocaleDouble(m_dsszb) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-danger text-white text-sm mr-3\">3</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景3：资不抵债（资产＜债务）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">适用情况</h4>");
    double dallzc = m_dsszb * 0.8 / 0.5;
    int nallzc = findNumberWithSameFirstDigit(dallzc, 2);
    dallzc = nallzc; // 变现后的所有资产
    vecAllLine.push_back("                                <p>资产变现后不足以清偿债务（如资产变现后含实收资本一起共" + CWTJ_Base::GetLocaleDouble(dallzc) +
                         "元，债务总额" + CWTJ_Base::GetLocaleDouble(dzw) + "元），实收资本" + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元全部用于偿债后仍有缺口。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">操作要点（需法律程序）</h4>\n"
                         "                                <ol class=\"list-decimal list-inside space-y-2 text-gray-700\">\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">申请破产清算</span>：向法院申请破产，由破产管理人按法定顺序（职工债权→税款→普通债权）分配资产；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">股东责任界定</span>：有限责任公司股东以出资额为限承担责任（"
                         + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元已缴足则无需额外承担）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">注销登记</span>：凭法院《破产终结裁定书》办理税务及工商注销，实收资本账户清零。\n"
                         "                                    </li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div class=\"alert-box\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">风险提示</h4>");
    double dsj = m_dsszb * 0.4;
    int nsj = findNumberWithSameFirstDigit(dsj, 2);
    dsj = nsj; // 实缴的部分
    vecAllLine.push_back("                                <p>若股东存在“出资不实”、“抽逃出资”等情况（如注册资本" + CWTJ_Base::GetLocaleDouble(m_dsszb) + "元实际只缴"
                         + CWTJ_Base::GetLocaleDouble(dsj) + "元），需补足差额用于偿债，否则可能承担连带责任。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            必备凭证与注销申报要点\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>核心凭证清单\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>基础文件：公司章程（含股权比例）、股东出资证明（银行进账单）；</li>\n"
                         "                                <li>清算文件：《清算报告》《股东会决议》《债务清偿证明》；</li>\n"
                         "                                <li>分配文件：剩余财产分配方案、银行转账回单、个税完税证明；</li>\n"
                         "                                <li>特殊情况：法院《破产裁定书》（资不抵债时）、出资补足证明（抽逃出资时）。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-file-text-o mr-2\"></i>税务与工商注销申报\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>税务注销：在《企业清算所得税申报表》中填列“剩余财产分配情况”，附股东分配明细及个税完税凭证；</li>\n"
                         "                                <li>工商注销：提交《清算报告》《股东会决议》，注明实收资本处置结果（分配/清零/用于偿债）；</li>\n"
                         "                                <li>银行注销：凭工商注销证明注销对公账户，剩余资金按分配方案支付给股东。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"alert-box mt-6\">\n"
                         "                        <h3 class=\"font-medium text-warning mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-exclamation-triangle mr-2\"></i>常见误区与风险\n"
                         "                        </h3>\n"
                         "                        <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                            <li>未清偿债务先分配资本：违反《公司法》清算顺序，股东需退还分配款用于偿债，并处以罚款；</li>\n"
                         "                            <li>漏缴股东个税：自然人股东分配所得未代扣个税，企业可能被追缴税款及滞纳金（每日万分之五）；</li>\n"
                         "                            <li>凭证缺失：无法证明资本处置合规性，可能导致注销受阻，需重新补充材料。</li>\n"
                         "                        </ul>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealZBGJ(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-gg text-primary mr-3\"></i>资本公积处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            资本公积的性质与分类（处置基础）\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"info-box mb-6\">\n"
                         "                        <h3 class=\"font-medium text-primary mb-2\">什么是资本公积？</h3>\n"
                         "                        <p>资本公积是企业收到的投资者超出其在注册资本中所占份额的投资，以及直接计入所有者权益的利得和损失，<strong>不属于企业经营利润</strong>，"
                         "注销时需按法定顺序参与剩余财产分配。</p>\n"
                         "                    </div>\n"
                         "                    <h3 class=\"text-lg font-semibold text-dark mb-3\">" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "元资本公积的常见构成及处置差异</h3>\n"
                         "                    <table class=\"table-style\">\n"
                         "                        <thead>\n"
                         "                            <tr>\n"
                         "                                <th>资本公积类型</th>\n"
                         "                                <th>形成原因</th>\n"
                         "                                <th>注销处置核心差异</th>\n"
                         "                            </tr>\n"
                         "                        </thead>\n"
                         "                        <tbody>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">资本溢价/股本溢价</td>");
    double dzczb = m_dsszb + m_dzbgj; // 注册资本
    if (qFuzzyCompare(dzczb, m_dzbgj))
    {
        dzczb = m_dzbgj * 2.0f;
        int nzczb = findNumberWithSameFirstDigit(dzczb, 2);
        dzczb = nzczb;
    }
    vecAllLine.push_back("                                <td>股东出资超出注册资本的部分（如注册资本" + CWTJ_Base::GetLocaleDouble(dzczb) + "元，股东实缴"
                         + CWTJ_Base::GetLocaleDouble(dzczb-m_dzbgj) + "元，其中" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "计入资本公积）</td>\n"
                         "                                <td>属于股东原始投入的延伸，分配时可能免税</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">其他资本公积</td>\n"
                         "                                <td>\n"
                         "                                    非投资形成的权益变动（如长期股权投资权益法核算产生的变动、自用房地产转换为公允价值模式计量的投资性房地产产生的增值等）\n"
                         "                                </td>\n"
                         "                                <td>多为未实现损益转化，分配时需缴纳所得税</td>\n"
                         "                            </tr>\n"
                         "                            <tr>\n"
                         "                                <td class=\"font-medium\">拨款转入</td>\n"
                         "                                <td>政府专项拨款无需偿还的部分计入资本公积</td>\n"
                         "                                <td>需区分是否为应税收入，已缴税部分可正常分配</td>\n"
                         "                            </tr>\n"
                         "                        </tbody>\n"
                         "                    </table>\n"
                         "                    <div class=\"alert-box\">\n"
                         "                        <h4 class=\"font-medium text-warning mb-1\">关键提示</h4>\n"
                         "                        <p>处置前必须通过原始凭证（如出资协议、政府拨款文件、会计账簿）明确" + CWTJ_Base::GetLocaleDouble(m_dzbgj) +
                         "元资本公积的具体构成，不同类型的税务处理差异极大（免税/应税）。</p>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            分类型处置" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "元资本公积（核心场景）\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-accent text-white text-sm mr-3\">1</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景1：" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "元为资本溢价（股东超额出资形成）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">核心性质</h4>\n"
                         "                                <p>属于股东原始投资的一部分（股东实际投入超过注册资本的金额），本质是“准资本”，而非经营收益。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">处置步骤（需与实收资本同步处理）</h4>\n"
                         "                                <ol class=\"list-decimal list-inside space-y-2 text-gray-700\">\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">前提条件</span>：清偿全部债务（税款、工资、其他负债）后仍有剩余财产（含资本公积"
                         + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "元）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">纳入分配基数</span>：将" + CWTJ_Base::GetLocaleDouble(m_dzbgj) +
                         "元资本溢价与实收资本、未分配利润等合并，形成可供股东分配的剩余财产总额；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">按股权比例分配</span>：根据公司章程约定的股权比例向股东分配（如股东A占60%，应分得"
                         + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "×60%=" + CWTJ_Base::GetLocaleDouble(m_dzbgj*0.6) + "元）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">税务处理</span>：区分股东类型履行纳税义务（自然人股东/法人股东差异显著）。\n"
                         "                                    </li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录（合并剩余财产分配）</h4>\n"
                         "                                <div class=\"code-block space-y-3\">\n"
                         "                                    <div>① 结转所有者权益</div>\n"
                         "                                    借：实收资本 XXX（账面金额）<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;资本公积 - 资本溢价 " + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;利润分配 - 未分配利润 XXX（账面金额）<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：清算损益 XXX（剩余财产总额）<br>\n"
                         "                                    <div>② 向股东分配</div>\n"
                         "                                    借：清算损益 XXX<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：银行存款 XXX<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费 - 代扣个人所得税 XXX\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税务处理（关键差异）</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">自然人股东</span>：\n"
                         "                                        <br>• 资本溢价部分对应分配额（如" + CWTJ_Base::GetLocaleDouble(m_dzbgj*0.6) +
                         "元）属于“原始投资收回”，<strong>不缴纳个人所得税</strong>；\n"
                         "                                        <br>• 若分配总额包含未分配利润等经营收益，仅该部分需按20%缴纳个税。\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">法人股东</span>：\n"
                         "                                        <br>• 从居民企业分回的资本溢价及税后利润，符合条件的<strong>免征企业所得税</strong>（《企业所得税法实施条例》第83条）。\n"
                         "                                    </li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <div class=\"flex items-center mb-4\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-warning text-white text-sm mr-3\">2</span>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark\">场景2：" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "元为其他资本公积（非投资形成）</h3>\n"
                         "                        </div>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">常见构成</h4>\n"
                         "                                <p>如长期股权投资权益法下被投资单位其他权益变动、自用房地产转为投资性房地产的公允价值增值等，多为“未实现损益”在所有者权益中的临时存放。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">处置关键：先确认应税所得，再分配</h4>\n"
                         "                                <ol class=\"list-decimal list-inside space-y-2 text-gray-700\">\n"
                         "                                    <li>");
    QString strSdssl;
    int nsdssl = 0;
    if (eqysx == eqysx_xwqy)
    {
        strSdssl = "5";
        nsdssl   = 5;
    }
    else if (eqysx == eqysx_gxqy)
    {
        strSdssl = "15";
        nsdssl   = 15;
    }
    else
    {
        strSdssl = "25";
        nsdssl   = 25;
    }
    vecAllLine.push_back("                                        <span class=\"font-medium\">税务转化</span>：注销清算时，" + CWTJ_Base::GetLocaleDouble(m_dzbgj) +
                         "元其他资本公积需全部转入“清算所得”，计算缴纳企业所得税（" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "×" + strSdssl + "%="
                         + CWTJ_Base::GetLocaleDouble(m_dzbgj*nsdssl/100.0f) + "元）；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">税后分配</span>：缴纳企业所得税后的余额（" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "-"
                         + CWTJ_Base::GetLocaleDouble(m_dzbgj*nsdssl/100.0f) + "=" + CWTJ_Base::GetLocaleDouble(m_dzbgj-m_dzbgj*nsdssl/100.0f)
                         + "元），与其他剩余财产合并，按股权比例向股东分配；\n"
                         "                                    </li>\n"
                         "                                    <li>\n"
                         "                                        <span class=\"font-medium\">股东层面纳税</span>：自然人股东对分配额按“财产转让所得”缴纳20%个税（"
                         + CWTJ_Base::GetLocaleDouble(m_dzbgj-m_dzbgj*nsdssl/100.0f) + "×股权比例×20%）。\n"
                         "                                    </li>\n"
                         "                                </ol>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录</h4>\n"
                         "                                <div class=\"code-block space-y-3\">\n"
                         "                                    <div>① 结转其他资本公积至清算所得</div>\n"
                         "                                    借：资本公积 - 其他资本公积 " + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：清算所得 " + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "<br>\n"
                         "                                    <div>② 计提企业所得税</div>\n"
                         "                                    借：清算所得 " + CWTJ_Base::GetLocaleDouble(m_dzbgj*nsdssl/100.0f) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：应交税费 - 企业所得税 " + CWTJ_Base::GetLocaleDouble(m_dzbgj*nsdssl/100.0f) + "<br>\n"
                         "                                    <div>③ 缴纳企业所得税</div>\n"
                         "                                    借：应交税费 - 企业所得税 " + CWTJ_Base::GetLocaleDouble(m_dzbgj*nsdssl/100.0f) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dzbgj*nsdssl/100.0f) + "<br>\n"
                         "                                    <div>④ 剩余部分参与分配</div>\n"
                         "                                    借：清算所得 " + CWTJ_Base::GetLocaleDouble(m_dzbgj-m_dzbgj*nsdssl/100.0f) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;贷：清算损益 " + CWTJ_Base::GetLocaleDouble(m_dzbgj-m_dzbgj*nsdssl/100.0f) + "（后续与其他财产合并分配）\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"alert-box\">\n"
                         "                                <h4 class=\"font-medium text-warning mb-1\">风险提示</h4>\n"
                         "                                <p>其他资本公积若未先缴纳企业所得税直接分配，税务机关会认定为“逃避纳税义务”，除追缴税款外，还将按日加收万分之五的滞纳金。</p>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            共性处置要求与凭证留存\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-check-circle mr-2\"></i>处置前提与法定程序\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>必须先清偿全部债务（优先顺序：职工工资→社保→税款→其他债务），不得先分配资本公积；</li>\n"
                         "                                <li>需编制《清算报告》，详细列明资本公积的构成、处置方式及分配明细，经全体股东签字确认；</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"font-medium text-primary text-lg mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open mr-2\"></i>必备凭证清单（保存10年）\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>资本公积形成凭证：出资协议（资本溢价）、政府拨款文件（拨款转入）、资产评估报告（公允价值变动）；</li>\n"
                         "                                <li>清算文件：《清算报告》《股东会决议》《债务清偿完毕证明》；</li>\n"
                         "                                <li>税务凭证：企业所得税完税证明（其他资本公积）、个人所得税代扣代缴凭证、印花税缴纳凭证；</li>\n"
                         "                                <li>分配凭证：银行转账回单（备注“资本公积清算分配”）、股东收款确认书。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealYYGJAndWFPLR(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    if (m_dyygj+m_dwfplr > 0.0f)
        return DealPositiveYYGJAndWFPLR(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
    else
        return DealNegativeYYGJAndWFPLR(vecAllChart, vecAllLine, vecAllScript, eqylx, eqysx, strError);
}

bool HistoricalClosureSource::DealPositiveYYGJAndWFPLR(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-500px text-primary mr-3\"></i>盈余公积+未分配利润处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（盈余公积 " + CWTJ_Base::GetLocaleDouble(m_dyygj)
                         + " 元 + 未分配利润 " + CWTJ_Base::GetLocaleDouble(m_dwfplr) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <p class=\"text-gray-600\">\n"
                         "                盈余公积（含法定/任意公积金，当前为" + CWTJ_Base::GetLocaleDouble(m_dyygj) + "元）和未分配利润（当前为" + CWTJ_Base::GetLocaleDouble(m_dwfplr)
                         + "元）均来源于企业税后利润（前者是强制/自主提取的积累，后者是未分配的利润余额），本质均为“股东应享有的利润权益”，注销时无本质处置差异，需合并参与清算流程。"
                         "            </p>");
    vecAllLine.push_back("            <div class=\"space-y-3\">\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">1</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            企业注销前基础财务状况\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-3\">\n"
                         "                        <div class=\"grid grid-cols-1 lg:grid-cols-2 gap-5\">\n"
                         "                            <div class=\"flex flex-col h-full\">\n"
                         "                                <div class=\"overflow-x-auto h-full flex flex-col p-3 rounded\">\n"
                         "                                    <h3 class=\"text-lg font-semibold text-dark mb-4 flex items-center\">\n"
                         "                                        <i class=\"fa fa-balance-scale text-primary mr-2\"></i>资产负债表核心项目（单位：元）\n"
                         "                                    </h3>\n"
                         "                                    <table class=\"min-w-full border-collapse text-base flex-grow\">\n"
                         "                                        <thead>\n"
                         "                                            <tr class=\"bg-gray-100\">\n"
                         "                                                <th class=\"py-2 px-3 border border-gray-200 text-left\">项目类别</th>\n"
                         "                                                <th class=\"py-2 px-3 border border-gray-200 text-left\">金额</th>\n"
                         "                                                <th class=\"py-2 px-3 border border-gray-200 text-left\">备注</th>\n"
                         "                                            </tr>\n"
                         "                                        </thead>\n"
                         "                                        <tbody>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">资产合计</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">" + CWTJ_Base::GetLocaleDouble(m_dzchj)
                         + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">相关可变现资产</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">负债合计</td>");
    double dfzhj = m_dfzhj + (m_dyygj+m_dwfplr)*0.5;
    int nfzhj = findNumberWithSameFirstDigit(dfzhj, 2);
    dfzhj = nfzhj; // 清算时实际的负债
    if (qFuzzyCompare(dfzhj, m_dfzhj))
    {
        dfzhj = m_dfzhj + (m_dyygj+m_dwfplr)*0.5;
        nfzhj = findNumberWithSameFirstDigit(dfzhj, 3);
        dfzhj = nfzhj;
    }
    if (qFuzzyCompare(dfzhj, m_dfzhj))
    {
        dfzhj = m_dfzhj + (m_dyygj+m_dwfplr)*0.5;
        nfzhj = findNumberWithSameFirstDigit(dfzhj, 4);
        dfzhj = nfzhj;
    }
    if (qFuzzyCompare(dfzhj, m_dfzhj))
    {
        dfzhj = m_dfzhj + (m_dyygj+m_dwfplr)*0.5;
        nfzhj = findNumberWithSameFirstDigit(dfzhj, 5);
        dfzhj = nfzhj;
    }
    vecAllLine.push_back("                                                <td class=\"py-2 px-3 border border-gray-200 text-left text-red-600 font-bold\">"
                         + CWTJ_Base::GetLocaleDouble(dfzhj) + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">清算确认需清偿的债务（较报表中增加"
                         + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "元）</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">所有者权益合计</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">"
                         + CWTJ_Base::GetLocaleDouble(m_dzchj-m_dfzhj) + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">资产合计-负债合计="
                         + CWTJ_Base::GetLocaleDouble(m_dzchj) + "-" + CWTJ_Base::GetLocaleDouble(m_dfzhj) + "</td>\n"
                         "                                            </tr>\n"
                         "                                        </tbody>\n"
                         "                                    </table>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                            <div class=\"flex flex-col h-full\">\n"
                         "                                <div class=\"overflow-x-auto h-full flex flex-col p-3 rounded\">\n"
                         "                                    <h3 class=\"text-lg font-semibold text-dark mb-4 flex items-center\">\n"
                         "                                        <i class=\"fa fa-user-circle text-primary mr-2\"></i>所有者权益明细（单位：元）\n"
                         "                                    </h3>\n"
                         "                                    <table class=\"min-w-full border-collapse text-base flex-grow\">\n"
                         "                                        <thead>\n"
                         "                                            <tr class=\"bg-gray-100\">\n"
                         "                                                <th class=\"py-2 px-3 border border-gray-200 text-left\">权益项目</th>\n"
                         "                                                <th class=\"py-2 px-3 border border-gray-200 text-left\">金额</th>\n"
                         "                                                <th class=\"py-2 px-3 border border-gray-200 text-left\">性质</th>\n"
                         "                                            </tr>\n"
                         "                                        </thead>\n"
                         "                                        <tbody>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">实收资本</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">"
                         + CWTJ_Base::GetLocaleDouble(m_dsszb) + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">股东原始出资</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">资本公积</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">"
                         + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">股东超额出资或其他资本性投入</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">盈余公积</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">"
                         + CWTJ_Base::GetLocaleDouble(m_dyygj) + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">税后利润提取的积累资金（利润类权益）</td>\n"
                         "                                            </tr>\n"
                         "                                            <tr>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left font-medium\">未分配利润</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">"
                         + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "</td>\n"
                         "                                                <td class=\"py-2 px-3 border border-gray-200 text-left\">累计未分配的税后利润（利润类权益）</td>\n"
                         "                                            </tr>\n"
                         "                                        </tbody>\n"
                         "                                    </table>\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"equity-box\">\n"
                         "                        <p class=\"font-medium text-equity\">利润类权益合计：" + CWTJ_Base::GetLocaleDouble(m_dyygj) + "（盈余公积）+ "
                         + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "（未分配利润）= " + CWTJ_Base::GetLocaleDouble(m_dyygj+m_dwfplr) + "元</p>\n"
                         "                        <p class=\"text-sm text-gray-700\">注：这里假设最终清算负债高于原报表中负债合计的" + CWTJ_Base::GetLocaleDouble(m_dfzhj) +
                         "元，资产变现资金先全额用于偿债后仍有缺口，需通过权益冲减弥补，利润类权益将优先参与债务清偿，即需用盈余公积和未分配利润优先进行偿债。</p>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">2</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            利润类权益处置全流程（债务超额情形）\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"debt-box mb-8\">\n"
                         "                        <h3 class=\"font-medium text-debt mb-2 flex items-center\">\n"
                         "                            <i class=\"fa fa-question-circle mr-2\"></i>关键逻辑：债务超额时利润类权益的作用\n"
                         "                        </h3>\n"
                         "                        <p>当资产变现资金不足以清偿全部债务（" + CWTJ_Base::GetLocaleDouble(dfzhj) + "元）时，需按以下顺序处理：<br>\n"
                         "                        1. 先用全部资产变现资金清偿债务<br>\n"
                         "                        2. 若仍有未清偿债务，需通过冲减所有者权益弥补（优先冲减利润类权益，再冲减资本类权益）<br>\n"
                         "                        3. 本次案例中资产变现资金可完全覆盖债务，但剩余可分配权益因债务增加而减少，直接影响利润类权益的最终分配金额</p>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <h3 class=\"text-lg font-semibold text-dark mb-3 flex items-center\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-debt text-white text-sm mr-3\">1</span>\n"
                         "                            资产变现与负债清偿（法定优先）\n"
                         "                        </h3>\n"
                         "                        <div class=\"pl-11 space-y-3\">\n"
                         "                            <p class=\"text-gray-700\">1. 完成所有资产变现，归集全部资金至企业清算账户；</p>\n"
                         "                            <p class=\"text-gray-700\">2. 用变现资金中的" + CWTJ_Base::GetLocaleDouble(dfzhj) + "元，按法定顺序清偿全部负债（含新增的"
                         + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "元债务）；</p>\n"
                         "                            <p class=\"text-gray-700\">3. 清偿后剩余可分配资金 = " + CWTJ_Base::GetLocaleDouble(m_dzchj) + "（资产）- "
                         + CWTJ_Base::GetLocaleDouble(dfzhj) + "（负债）= " + CWTJ_Base::GetLocaleDouble(m_dzchj-dfzhj) + "元（较原预计减少"
                         + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "元）。</p>\n"
                         "                            <div class=\"warning-box mt-2\">\n"
                         "                                <p class=\"font-medium text-dark\">注意事项：</p>\n"
                         "                                <p class=\"text-sm text-gray-700\">本次债务增加的" + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) +
                         "元，直接导致可分配给股东的权益总额减少" + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "元，其中利润类权益分配额相应减少</p>\n"
                         "                            </div>\n"
                         "                            <div class=\"code-block mt-2\">\n"
                         "                                <div>① 资产变现归集</div>\n"
                         "                                借：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dzchj) + "<br>\n"
                         "                                贷：各类资产科目（如存货、固定资产等） " + CWTJ_Base::GetLocaleDouble(m_dzchj) + "<br><br>\n"
                         "                                <div>② 清偿全部负债（含新增" + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "元）</div>\n"
                         "                                借：应付账款/应交税费等（负债科目） " + CWTJ_Base::GetLocaleDouble(dfzhj) + "<br>\n"
                         "                                贷：银行存款 " + CWTJ_Base::GetLocaleDouble(dfzhj) + "\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div class=\"mb-8\">\n"
                         "                        <h3 class=\"text-lg font-semibold text-dark mb-3 flex items-center\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-equity text-white text-sm mr-3\">2</span>\n"
                         "                            剩余" + CWTJ_Base::GetLocaleDouble(m_dzchj-dfzhj) + "元资金分配（利润类权益相应调整）\n"
                         "                        </h3>\n"
                         "                        <div class=\"pl-11 space-y-4\">\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">分配前提：明确股东结构</h4>\n"
                         "                                <p class=\"text-gray-700\">假设为：自然人股东A（占股70%）、法人股东B（占股30%），按股权比例分配剩余资金。</p>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">分配计算：利润类权益分配相应减少</h4>\n"
                         "                                <table class=\"table-style\">\n"
                         "                                    <thead>\n"
                         "                                        <tr>\n"
                         "                                            <th>股东</th>\n"
                         "                                            <th>总分配金额（" + CWTJ_Base::GetLocaleDouble(m_dzchj-dfzhj) + "×股权比例）</th>\n"
                         "                                            <th>其中：资本类权益分配（" + CWTJ_Base::GetLocaleDouble(m_dsszb+m_dzbgj) + "×股权比例）</th>\n"
                         "                                            <th>其中：利润类权益分配（" + CWTJ_Base::GetLocaleDouble(m_dzchj-dfzhj-m_dsszb-m_dzbgj) + "×股权比例）</th>\n"
                         "                                            <th>利润类权益减少额</th>\n"
                         "                                        </tr>\n"
                         "                                    </thead>\n"
                         "                                    <tbody>\n"
                         "                                        <tr>\n"
                         "                                            <td>自然人股东A（70%）</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((m_dzchj-dfzhj)*0.7) + "元</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((m_dsszb+m_dzbgj)*0.7) + "元（" + CWTJ_Base::GetLocaleDouble(m_dsszb)
                         + "+" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "）×70%</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((m_dzchj-dfzhj-m_dsszb-m_dzbgj)*0.7) + "元（原"
                         + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr)*0.7) + "-" + CWTJ_Base::GetLocaleDouble((dfzhj-m_dfzhj)*0.7) + "）</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((dfzhj-m_dfzhj)*0.7) + "元（"
                         + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "×70%）</td>\n"
                         "                                        </tr>\n"
                         "                                        <tr>\n"
                         "                                            <td>法人股东B（30%）</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((m_dzchj-dfzhj)*0.3) + "元</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((m_dsszb+m_dzbgj)*0.3) + "元（" + CWTJ_Base::GetLocaleDouble(m_dsszb)
                         + "+" + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "）×30%</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((m_dzchj-dfzhj-m_dsszb-m_dzbgj)*0.3) + "元（原"
                         + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr)*0.3) + "-" + CWTJ_Base::GetLocaleDouble((dfzhj-m_dfzhj)*0.3) + "）</td>\n"
                         "                                            <td>" + CWTJ_Base::GetLocaleDouble((dfzhj-m_dfzhj)*0.3) + "元（"
                         + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "×30%）</td>\n"
                         "                                        </tr>\n"
                         "                                    </tbody>\n"
                         "                                </table>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">税费处理：按调整后利润类分配额计税</h4>\n"
                         "                                <ul class=\"list-disc list-inside space-y-1 text-gray-700\">\n"
                         "                                    <li>自然人股东A：利润类分配" + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7) +
                         "元，按“利息、股息、红利所得”缴纳20%个税，应缴税额=" + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7) + "×20%="
                         + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7*0.2) + "元；"
                         "<strong style=\"color:#a61037;\">小技巧</strong>：如果剩余的未分配利润过高，可以通过给股东发放工资和离职补偿金等途径，从而消耗掉一部分未分配利润达到降低分红个税的作用；</li>\n"
                         "                                    <li>法人股东B：从居民企业分回的利润类权益" + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.3)
                         + "元，符合条件免征企业所得税（《企业所得税法》第26条）。</li>\n"
                         "                                </ul>\n"
                         "                            </div>\n"
                         "                            <div>\n"
                         "                                <h4 class=\"font-medium text-primary mb-2\">会计分录：利润类权益处置调整</h4>\n"
                         "                                <div class=\"code-block\">\n"
                         "                                    <div>① 结转所有所有者权益至清算损益</div>\n"
                         "                                    借：实收资本 " + CWTJ_Base::GetLocaleDouble(m_dsszb) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;资本公积 " + CWTJ_Base::GetLocaleDouble(m_dzbgj) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;盈余公积 " + CWTJ_Base::GetLocaleDouble(m_dyygj) + "<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;利润分配 - 未分配利润 " + CWTJ_Base::GetLocaleDouble(m_dwfplr) + "<br>\n"
                         "                                    贷：清算损益 " + CWTJ_Base::GetLocaleDouble(m_dsszb+m_dzbgj+m_dyygj+m_dwfplr) + "<br><br>\n"
                         "                                    <div>② 确认债务超额导致的权益减少</div>\n"
                         "                                    借：清算损益 " + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "<br>\n"
                         "                                    贷：待清偿债务 " + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) + "<br><br>\n"
                         "                                    <div>③ 向股东分配并代扣个税</div>\n"
                         "                                    借：清算损益 " + CWTJ_Base::GetLocaleDouble(m_dzchj-dfzhj) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble(m_dzchj-dfzhj-(m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7*0.2)
                         + "（" + CWTJ_Base::GetLocaleDouble((m_dzchj-dfzhj)*0.7) + "-"
                         + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7*0.2) + "+" + CWTJ_Base::GetLocaleDouble((m_dzchj-dfzhj)*0.3) + "）<br>\n"
                         "                                    &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;应交税费 - 代扣个人所得税 "
                         + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7*0.2) + "<br><br>\n"
                         "                                    <div>④ 缴纳代扣个税</div>\n"
                         "                                    借：应交税费 - 代扣个人所得税 " + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7*0.2) + "<br>\n"
                         "                                    贷：银行存款 " + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7*0.2) + "\n"
                         "                                </div>\n"
                         "                            </div>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                    <div>\n"
                         "                        <h3 class=\"text-lg font-semibold text-dark mb-3 flex items-center\">\n"
                         "                            <span class=\"inline-flex items-center justify-center w-8 h-8 rounded-full bg-primary text-white text-sm mr-3\">3</span>\n"
                         "                            盈余公积与未分配利润处置结果\n"
                         "                        </h3>\n"
                         "                        <div class=\"pl-11 space-y-2\">\n"
                         "                            <p class=\"text-gray-700\">1. 因债务增加，实际分配额为" + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.7) + "元（"
                         + CWTJ_Base::GetLocaleDouble(m_dyygj+m_dwfplr-(dfzhj-m_dfzhj)) + "×70%）分配给自然人A，"
                         + CWTJ_Base::GetLocaleDouble((m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))*0.3) + "元（" + CWTJ_Base::GetLocaleDouble(m_dyygj+m_dwfplr-(dfzhj-m_dfzhj))
                         + "×30%）分配给法人B；</p>\n"
                         "                            <p class=\"text-gray-700\">2. 最终结果：利润类权益合计减少" + CWTJ_Base::GetLocaleDouble(dfzhj-m_dfzhj) +
                         "元（与债务增加额一致），剩余" + CWTJ_Base::GetLocaleDouble(m_dyygj+m_dwfplr-(dfzhj-m_dfzhj)) + "元全部分配完毕，无余额留存。</p>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "                <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                    <div class=\"flex items-center mb-6\">\n"
                         "                        <div class=\"step-icon\">3</div>\n"
                         "                        <h2 class=\"text-xl md:text-2xl font-semibold text-dark gradient-underline\">\n"
                         "                            合规凭证与风险提示（债务超额情形补充）\n"
                         "                        </h2>\n"
                         "                    </div>\n"
                         "                    <div class=\"grid md:grid-cols-2 gap-6\">\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-folder-open text-primary mr-2\"></i>必备合规凭证（新增部分）\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>债务增加证明：新增债务的原始凭证、债权人主张债权的法律文件；</li>\n"
                         "                                <li>债务确认文件：《清算债务核查确认书》（需全体债权人签字）；</li>\n"
                         "                                <li>权益调整说明：股东会关于债务超额及权益分配调整的专项决议；</li>\n"
                         "                                <li>税务变更说明：向税务机关提交的利润分配调整及个税计算依据。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                        <div>\n"
                         "                            <h3 class=\"text-lg font-semibold text-dark mb-3 flex items-center\">\n"
                         "                                <i class=\"fa fa-exclamation-triangle text-primary mr-2\"></i>特殊风险提示\n"
                         "                            </h3>\n"
                         "                            <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                                <li>债务确认风险：新增债务未取得合法凭证，可能被认定为违规冲减权益，面临税务处罚；</li>\n"
                         "                                <li>分配顺序风险：未优先用利润类权益弥补债务缺口，直接冲减资本类权益，违反《公司法》规定；</li>\n"
                         "                                <li>税务差异风险：因利润分配额变化导致的个税计算差异，需及时向税务机关报备调整。</li>\n"
                         "                            </ul>\n"
                         "                        </div>\n"
                         "                    </div>\n"
                         "                </div>\n"
                         "            </div>");
    vecAllLine.push_back("        </div>");

    return true;
}

bool HistoricalClosureSource::DealNegativeYYGJAndWFPLR(vector<QString> &vecAllChart, vector<QString> &vecAllLine, vector<QString> &vecAllScript, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, QString &strError)
{
    vecAllLine.push_back("        <div class=\"section\">");
    vecAllLine.push_back("            <h1 class=\"text-[clamp(1rem,2vw,2rem)] font-bold text-gray-800 mb-2 flex items-center\">");
    vecAllLine.push_back("                <i class=\"fa fa-500px text-primary mr-3\"></i>盈余公积+未分配利润处置");
    vecAllLine.push_back("                <span class=\"text-base text-gray-600 ml-2\">（盈余公积 " + CWTJ_Base::GetLocaleDouble(m_dyygj)
                         + " 元 + 未分配利润 " + CWTJ_Base::GetLocaleDouble(m_dwfplr) + " 元）</span>");
    vecAllLine.push_back("            </h1>");
    vecAllLine.push_back("            <div class=\"bg-white rounded-xl p-6 card-shadow hover-lift\">\n"
                         "                <h2 class=\"text-xl font-semibold text-dark gradient-underline mb-6\">\n"
                         "                    一、核心结论：利润类权益为负时无法向股东分配\n"
                         "                </h2>\n"
                         "                <div class=\"loss-box mb-6\">\n"
                         "                    <p class=\"font-medium text-primary flex items-center\">\n"
                         "                        <i class=\"fa fa-exclamation-circle mr-2 text-primary\"></i>关键判定\n"
                         "                    </p>\n"
                         "                    <p class=\"text-gray-700 mt-1\">当企业注销时，<strong>盈余公积与未分配利润合计为负数</strong>（即企业存在累计亏损），意味着所有者权益中的“利润积累部分”已耗尽，<strong>无任何可向股东分配的利润类资金</strong>。</p>\n"
                         "                </div>\n"
                         "                <h2 class=\"text-xl font-semibold text-dark gradient-underline mb-4\">\n"
                         "                    二、注销流程中的处置要求\n"
                         "                </h2>\n"
                         "                <ul class=\"list-disc list-inside space-y-3 text-gray-700 pl-2\">\n"
                         "                    <li>\n"
                         "                        <strong class=\"text-primary\">优先清偿债务</strong>：无论利润类权益是否为负，企业需先用全部可变现资产按法定顺序清偿债务（职工工资/社保→税款→其他负债）；\n"
                         "                    </li>\n"
                         "                    <li>\n"
                         "                        <strong class=\"text-primary\">亏损无需额外弥补</strong>：累计亏损已体现在所有者权益负数中，注销时无需股东额外出资弥补（有限责任公司股东以出资额为限承担责任）；\n"
                         "                    </li>\n"
                         "                    <li>\n"
                         "                        <strong class=\"text-primary\">无剩余权益分配</strong>：若资产清偿债务后有剩余，剩余部分为股东原始出资收回（与利润类权益无关）；若资产不足以偿债，按破产程序处理，股东无权益可分配。\n"
                         "                    </li>\n"
                         "                </ul>\n"
                         "                <h2 class=\"text-xl font-semibold text-dark gradient-underline mt-8 mb-4\">\n"
                         "                    三、合规要点\n"
                         "                </h2>\n"
                         "                <div class=\"bg-light p-4 rounded-lg\">\n"
                         "                    <ul class=\"list-disc list-inside space-y-2 text-gray-700\">\n"
                         "                        <li>需出具《累计亏损确认说明》，证明亏损真实性（附历年利润表）；</li>\n"
                         "                        <li>债务清偿需保留完整凭证（付款回单、债权人确认书）；</li>\n"
                         "                        <li>注销申报时需向税务机关说明利润类权益为负的情况，无需申报利润分配个税。</li>\n"
                         "                    </ul>\n"
                         "                </div>\n"
                         "            </div>");

    return true;
}
