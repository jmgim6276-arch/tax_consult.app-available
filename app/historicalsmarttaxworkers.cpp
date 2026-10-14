// Generated from original optimizer and dialog methods. Request-local state, no singleton or GUI access.
#include "historicalsmarttaxworkers.h"
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
#include <cmath>
#include <vector>
#if defined(__GNUC__)
#pragma GCC optimize ("float-store")
#endif
namespace HistoricalSmartTaxWorkers {
using namespace HistoricalTaxCalculations;using namespace HistoricalSmartTaxSupport;using namespace std;
static const double g_dFJS_YHBL=0.5;
static const double g_dGTH_YHBL=0.5;
class ComparisonWorker {public:
bool m_bRun=false;
bool m_bUseThread=false;
bool m_bgz_qtdw=false;
double m_dcb=0;
double m_dgjj=0;
double m_dnzjqt=0;
double m_dsb=0;
double m_dsr=0;
double m_dygzqt=0;
double m_dzxfjkc=0;
int m_nfjsmode=0;
int m_nzfms=0;
QStringList m_strlst;
void SetInfo(double dsr, double dcb, int nfjsmode, int nzfms, bool bgz_qtdw,
                             double dygzqt, double dnzjqt, double dsb, double dgjj, double dzxfjkc){

    m_dsr      = dsr;
    m_dcb      = dcb;
    m_nfjsmode = nfjsmode;
    m_nzfms    = nzfms;
    m_bgz_qtdw = bgz_qtdw;
    m_dygzqt   = dygzqt;
    m_dnzjqt   = dnzjqt;
    m_dsb      = dsb;
    m_dgjj     = dgjj;
    m_dzxfjkc  = dzxfjkc;
    m_bRun     = true;

    if (!m_bgz_qtdw)
    {
        m_dygzqt = 0.0;
        m_dnzjqt = 0.0;
    }

    m_bUseThread = true;
}
void NotUseThread(){

    m_bUseThread = false;
}
void CalcYXGS_SR(double dSRPart, double& dzzs, double& dfjs, double& dsds, double& dfh, QString& strGSXZ){


    double dlr = dSRPart - m_dcb - dzzs - dfjs;
    if (!m_bgz_qtdw)
        dlr -= (m_dsb*2.5*12.0 + m_dgjj*12.0);

    dsds = 0.0;
    if (dlr < 0.0)
    {
        dsds = 0.0;
        strGSXZ += "小微企业";
    }
    else if (dlr <= 3000000.0)
    {
        dsds = dlr * 0.05;
        strGSXZ += "小微企业";
    }
    else
    {
        dsds = dlr * 0.25;
        strGSXZ += "一般企业";
    }

    if (dlr - dsds > 0.0)
        dfh = (dlr-dsds) * 0.2;
    else
        dfh = 0.0;
}
void run(){

    double dzzs = 0.0;
    double dfjs = 0.0;

    QString strGSXZ;
    int nSeasonCount = 4;
    if (m_nzfms == 0)
    {
        if (m_dsr > 300000.0)
            dzzs = m_dsr/1.01 * 0.01;
    }
    else
    {
        if (m_dsr > nSeasonCount*300000)
            dzzs = (m_dsr-(nSeasonCount-1)*300000) / 1.01 * 0.01;
    }
    switch (m_nfjsmode)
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

    m_strlst.clear();

    double dAllCKX = 5000.0*12 + m_dzxfjkc*12.0 + m_dsb*12.0 + m_dgjj*12.0;

    bool byjhbjs       = false;
    double dyjgs       = 0.0;
    double dgzyjgs     = 0.0;
    double dnzjyjgs    = 0.0;
    double dyjhbgs     = 0.0;
    double dgzyjynssde = m_dygzqt*12 - dAllCKX;

    if (m_bgz_qtdw)
        byjhbjs = GetGZOptgs(dgzyjynssde, m_dnzjqt, dgzyjgs, dnzjyjgs, dyjhbgs, dyjgs);

    double dygz_zh    = 0.0;
    double dnzj_zh    = 0.0;
    double dsds_zh    = 0.0;
    double dfh_zh     = 0.0;
    double dgs_zh     = 0.0;
    double dAllMin_zh = 100000000;
    bool bOpthbjs     = false;

    double dMaxgzPart = 0.0;
    if (m_bgz_qtdw)
        dMaxgzPart = m_dsr-dzzs-dfjs;
    else
        dMaxgzPart = m_dsr-m_dsb*2.5*12.0-m_dgjj*1.0*12.0-dzzs-dfjs;

    if (dMaxgzPart < 0.0)
        dMaxgzPart = 0.0;

    double dgzPart  = 0.0;
    bool bfirstover = true;
    bool bhbjstemp  = false;
    while (true)
    {
        if (dgzPart > dMaxgzPart)
            break;

        double dMings  = 100000000.0;
        double dOptygz = 0.0;
        double dOptnzj = 0.0;
        if (dgzPart + m_dygzqt*12 + m_dnzjqt <= dAllCKX+36000)
        {
            if (dgzPart+m_dygzqt*12+m_dnzjqt <= dAllCKX)
                dMings = 0.0;
            else
                dMings = (dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX) * 0.03;

            dOptygz   = dgzPart / 12.0;
            dOptnzj   = 0.0;
            bhbjstemp = true;

            QString strGSXZTemp;
            double dsds = 0.0;
            double dfh  = 0.0;
            CalcYXGS_SR(m_dsr-dgzPart, dzzs, dfjs, dsds, dfh, strGSXZTemp);
            if (dzzs+dfjs+dsds+dfh+dMings < dAllMin_zh)
            {
                dygz_zh    = dOptygz;
                dnzj_zh    = dOptnzj;
                dsds_zh    = dsds;
                dfh_zh     = dfh;
                dgs_zh     = dMings;
                strGSXZ    = strGSXZTemp;
                bOpthbjs   = bhbjstemp;
                dAllMin_zh = dzzs+dfjs+dsds+dfh+dMings;
            }
        }
        else
        {
            double dgzgs  = 0.0;
            double dnzjgs = 0.0;
            double dhbgs  = 0.0;

            double dnzjynssde1 = 36000;
            double dnzjynssde2 = 144000;
            double dnzjynssde3 = 300000;
            double dnzjynssde4 = 420000;
            double dnzjynssde5 = 660000;
            double dnzjynssde6 = 960000;

            double dmax_nzj_cj = dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX;
            if (dgzPart < dmax_nzj_cj)
                dmax_nzj_cj = dgzPart;

            double dMings0 = 100000000;
            bool bOpthbjs0 = GetGZOptgs(dgzPart+m_dygzqt*12-dAllCKX, m_dnzjqt, dgzgs, dnzjgs, dhbgs, dMings0);

            double dMings1=100000000, dMings2=100000000, dMings3=100000000, dMings4=100000000, dMings5=100000000, dMings6=100000000;
            if (dmax_nzj_cj > dnzjynssde6)
            {
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde6, dnzjynssde6, dgzgs, dnzjgs, dhbgs, dMings6);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde5, dnzjynssde5, dgzgs, dnzjgs, dhbgs, dMings5);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4, dnzjynssde4, dgzgs, dnzjgs, dhbgs, dMings4);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
            }
            else if (dmax_nzj_cj > dnzjynssde5)
            {
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde5, dnzjynssde5, dgzgs, dnzjgs, dhbgs, dMings5);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4, dnzjynssde4, dgzgs, dnzjgs, dhbgs, dMings4);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
            }
            else if (dmax_nzj_cj > dnzjynssde4)
            {
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4, dnzjynssde4, dgzgs, dnzjgs, dhbgs, dMings4);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
            }
            else if (dmax_nzj_cj > dnzjynssde3)
            {
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
            }
            else if (dmax_nzj_cj > dnzjynssde2)
            {
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
            }
            else if (dmax_nzj_cj > dnzjynssde1)
            {
                GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
            }

            if (dMings0 < dMings)
            {
                dMings    = dMings0;
                dOptygz   = dgzPart / 12;
                dOptnzj   = 0;
                bhbjstemp = bOpthbjs0;
            }
            if (dMings1 < dMings)
            {
                dMings    = dMings1;
                dOptygz   = (dgzPart-dnzjynssde1)/12;
                dOptnzj   = dnzjynssde1;
                bhbjstemp = false;
            }
            if (dMings2 < dMings)
            {
                dMings    = dMings2;
                dOptygz   = (dgzPart-dnzjynssde2)/12;
                dOptnzj   = dnzjynssde2;
                bhbjstemp = false;
            }
            if (dMings3 < dMings)
            {
                dMings    = dMings3;
                dOptygz   = (dgzPart-dnzjynssde3)/12;
                dOptnzj   = dnzjynssde3;
                bhbjstemp = false;
            }
            if (dMings4 < dMings)
            {
                dMings    = dMings4;
                dOptygz   = (dgzPart-dnzjynssde4)/12;
                dOptnzj   = dnzjynssde4;
                bhbjstemp = false;
            }
            if (dMings5 < dMings)
            {
                dMings    = dMings5;
                dOptygz   = (dgzPart-dnzjynssde5)/12;
                dOptnzj   = dnzjynssde5;
                bhbjstemp = false;
            }
            if (dMings6 < dMings)
            {
                dMings    = dMings6;
                dOptygz   = (dgzPart-dnzjynssde6)/12;
                dOptnzj   = dnzjynssde6;
                bhbjstemp = false;
            }
        }

        QString strGSXZTemp;
        double dsds = 0.0;
        double dfh  = 0.0;
        CalcYXGS_SR(m_dsr-dgzPart, dzzs, dfjs, dsds, dfh, strGSXZTemp);
        if (dzzs+dfjs+dsds+dfh+dMings < dAllMin_zh)
        {
            dygz_zh    = dOptygz;
            dnzj_zh    = dOptnzj;
            dsds_zh    = dsds;
            dfh_zh     = dfh;
            dgs_zh     = dMings;
            strGSXZ    = strGSXZTemp;
            bOpthbjs   = bhbjstemp;
            dAllMin_zh = dzzs+dfjs+dsds+dfh+dMings;
        }

        dgzPart += 50.0*12;

        if (dgzPart > dMaxgzPart)
        {
            if (bfirstover)
            {
                dgzPart    = dMaxgzPart;
                bfirstover = false;
            }
        }

        if (m_dsr < 3000000)
        {
            if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.24)
                break;
        }
        else if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.4)
            break;

        ;

        if (!m_bRun)
            return;
    }

    QString strTemp, strValue;
    strTemp.sprintf("<p>小规模公司的增值税、附加税的缴纳情况，与个体户<strong style=\"color:#e8e810;\">相同</strong></p>", dfjs);
    m_strlst.append(strTemp);
    if (dygz_zh>0.0 || dnzj_zh>0.0)
    {
        strTemp.sprintf("<p>在当前公司给老板发月工资<strong style=\"color:#ef63fc;\">%.2f</strong>元", dygz_zh);
        if (dnzj_zh > 0.0)
        {
            strValue.sprintf("，发年终奖<strong style=\"color:#ef63fc;\">%.2f</strong>元", dnzj_zh);
            if (bOpthbjs)
                strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(合并计税)</span></p>";
            else
                strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(单独计税)</span></p>";
        }
        else
            strValue = "</p>";
        strTemp += strValue;
    }
    else
        strTemp.sprintf("<p>在当前公司<strong style=\"color:#e8e810;\">不需要</strong>给老板发工资</p>");
    m_strlst.append(strTemp);

    if (m_bgz_qtdw)
    {
        strTemp.sprintf("<p>之前上班缴个税：<strong style=\"color:#d87819;\">%.2f</strong> 元，"
                        "现在两处领工资缴个税：<strong style=\"color:#d87819;\">%.2f</strong> 元，"
                        "个税增加：<strong style=\"color:#d87819;\">%.2f</strong> 元</p>",
                        dyjgs, dgs_zh, dgs_zh-dyjgs);
        m_strlst.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>工资和年终奖一起缴个税：<strong style=\"color:#d87819;\">%.2f</strong> 元</p>", dgs_zh);
        m_strlst.append(strTemp);
    }

    double dlr = m_dsr-m_dcb-dzzs-dfjs-dygz_zh*12.0-dnzj_zh;
    if (m_bgz_qtdw)
        strTemp.sprintf("<p>公司总利润为：<strong style=\"color:#d87819;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(收入扣除掉成本费用、增值税、附加税、老板工资+年终奖)</span></p>", dlr);
    else
    {
        dlr -= (m_dsb*2.5*12.0+m_dgjj*12.0);
        strTemp.sprintf("<p>公司总利润为：<strong style=\"color:#d87819;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(收入扣除掉成本费用、增值税、附加税、老板工资+年终奖、以及公司为老板承担的社保公积金部分)</span></p>", dlr);
    }
    m_strlst.append(strTemp);

    if (dlr <= 0.0)
        strTemp.sprintf("<p>由于利润<strong style=\"color:#f4550c;\">≤0</strong>，所以就"
                        "<strong style=\"color:#f4550c;\">没有</strong>企业所得税，以及净利润分红的分红个税</p>");
    else
    {
        if (dlr <= 3000000.0)
        {
            strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">≤300万</strong>，属于<strong style=\"color:#e3dfdc;\">小微企业</strong>"
                            "，按<strong style=\"color:#f4550c;\">5%</strong>缴纳企业所得税为："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                            dsds_zh, dfh_zh);
        }
        else
        {
            strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">>300万</strong>，属于<strong style=\"color:#e3dfdc;\">一般企业</strong>"
                            "，按<strong style=\"color:#f4550c;\">25%</strong>缴纳企业所得税为："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                            dsds_zh, dfh_zh);
        }
    }
    m_strlst.append(strTemp);

    if (m_bgz_qtdw)
    {
        strTemp.sprintf("<p>公司整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含增值税/附加税/所得税/分红个税/工资个税</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">增加</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">的部分)</span>"
                        "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，税后到手："
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                        dzzs+dfjs+dgs_zh+dsds_zh+dfh_zh-dyjgs,
                        (dzzs+dfjs+dgs_zh+dsds_zh+dfh_zh-dyjgs)/m_dsr*100,
                        m_dsr-dzzs-dfjs-dgs_zh-dsds_zh-dfh_zh+dyjgs-m_dcb);
    }
    else
    {
        if (m_dsb>0.0 || m_dgjj>0.0)
            strTemp.sprintf("<p>公司整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含增值税/附加税/所得税/分红+工资个税)</span>"
                            "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，"
                            "扣除掉老板的社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong>元，最后到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dAllMin_zh, dAllMin_zh/m_dsr*100,
                            m_dsb*3.5*12.0+m_dgjj*2.0*12.0,
                            m_dsr-dAllMin_zh-m_dcb-(m_dsb*3.5*12.0+m_dgjj*2.0*12.0));
        else
            strTemp.sprintf("<p>公司整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含增值税/附加税/所得税/分红+工资个税)</span>"
                            "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，税后到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dAllMin_zh, dAllMin_zh/m_dsr*100, m_dsr-dAllMin_zh-m_dcb);
    }
    m_strlst.append(strTemp);
















































    if (m_bUseThread)
        ;
}
void GetResult(QStringList &strlst){

    strlst = m_strlst;
}
};
class IntermediaryWorker {public:
bool m_bRun=false;
bool m_bUseThread=false;
bool m_byxgs_hbjs=false;
double m_dcb=0;
double m_dgjj=0;
double m_djjf=0;
double m_dlbgz=0;
double m_dnzjqt=0;
double m_dsb=0;
double m_dygzqt=0;
double m_dyxgs_fjs=0;
double m_dyxgs_nzj=0;
double m_dyxgs_ygz=0;
double m_dyxgs_zzs=0;
double m_dzxfjkc=0;
int m_nMonth=0;
int m_nfjsmode=0;
int m_nsbgjjmode=0;
int m_nzfms=0;
QStringList m_strlst;
void SetJJF_YXGS_Info(double djjf, int nsbgjjmode, int nfjsmode, int nzfms, int nMonth,
                                  double dcb, double dlbgz, double dygzqt, double dnzjqt, double dsb, double dgjj, double dzxfjkc){

    m_djjf       = djjf;
    m_nsbgjjmode = nsbgjjmode;
    m_nfjsmode   = nfjsmode;
    m_nzfms      = nzfms;
    m_nMonth     = nMonth,
    m_dcb        = dcb;
    m_dlbgz      = dlbgz;
    m_dygzqt     = dygzqt;
    m_dnzjqt     = dnzjqt;
    m_dsb        = dsb;
    m_dgjj       = dgjj;
    m_dzxfjkc    = dzxfjkc;
    m_bRun       = true;

    if (m_nsbgjjmode == 1)
    {
        m_dygzqt = 0.0;
        m_dnzjqt = 0.0;
    }
    else if (m_nsbgjjmode == 2)
    {
        m_dygzqt = 0.0;
        m_dnzjqt = 0.0;
        m_dsb    = 0.0;
        m_dgjj   = 0.0;
    }

    m_bUseThread = true;
}
void NotUseThread(){

    m_bUseThread = false;
}
void CalcYXGS_SR(double dSRPart, double& dzzs, double& dfjs, double& dsds, double& dfh, QString& strGSXZ){


    double dlr = dSRPart - m_dcb - dzzs - dfjs;
    if (m_nsbgjjmode == 1)
        dlr -= (m_dsb/3.5*2.5*m_nMonth + m_dgjj/2*m_nMonth);




    dsds = 0.0;
    if (dlr < 0.0)
    {
        dsds = 0.0;
        strGSXZ += "小微企业";
    }
    else if (dlr <= 3000000.0)
    {
        dsds = dlr * 0.05;
        strGSXZ += "小微企业";
    }
    else
    {
        dsds = dlr * 0.25;
        strGSXZ += "一般企业";

    }

    if (dlr - dsds > 0.0)
        dfh = (dlr-dsds) * 0.2;
    else
        dfh = 0.0;
}
void CalcLBGZ_Mode(double djjf, double dzzs, double dfjs,
                               double &dygz_zh, double &dnzj_zh, double &dsds_zh, double &dfh_zh, double &dgs_zh, double &dAllMin_zh, bool &bOpthbjs,
                               QString strYBR_XGM){

    double dyjgs = 0.0;
    if (m_nsbgjjmode == 0)
    {
        double dAllCKX = 5000.0*12 + m_dzxfjkc*12.0 + m_dsb*12.0 + m_dgjj*12.0;

        bool byjhbjs       = false;
        double dgzyjgs     = 0.0;
        double dnzjyjgs    = 0.0;
        double dyjhbgs     = 0.0;
        double dgzyjynssde = m_dygzqt*12 - dAllCKX;
        byjhbjs = GetGZOptgs(dgzyjynssde, m_dnzjqt, dgzyjgs, dnzjyjgs, dyjhbgs, dyjgs);

        double dMings = 100000000.0;
        if (m_dlbgz + m_dygzqt*12 + m_dnzjqt <= dAllCKX)
        {
            dgs_zh   = 0;
            dygz_zh  = m_dlbgz/12;
            dnzj_zh  =  0;
            bOpthbjs = true;
        }
        else
        {

            double dgzynssde  = m_dygzqt*12.0+m_dlbgz - dAllCKX;
            double dnzjynssde = m_dnzjqt;
            double dgzgs      = 0.0;
            double dnzjgs     = 0.0;
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bOpthbjsOld = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            double dMingsOld = dyjOptgs;
            dMings           = dMingsOld;
            dgs_zh           = dMings;


            double dnzjTemp = 0.0;
            while (true)
            {
                if (dnzjTemp > m_dlbgz)
                    break;


                dgzynssde  = m_dygzqt*12.0+(m_dlbgz-dnzjTemp)+m_dnzjqt - dAllCKX;
                dnzjynssde = dnzjTemp;
                dgzgs      = 0.0;
                dnzjgs     = 0.0;
                dhbgs      = 0.0;
                dyjOptgs   = 0.0;

                bool bhbjsTemp  = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

                if (dyjOptgs < dMings)
                {
                    dMings   = dyjOptgs;
                    dygz_zh  = (m_dlbgz-dnzjTemp)/12.0;
                    dnzj_zh  = dnzjTemp;
                    bOpthbjs = bhbjsTemp;
                    dgs_zh   = dMings;
                }

                dnzjTemp += 50.0;
            }

            if (dMings >= dMingsOld)
            {
                dygz_zh  = m_dlbgz / 12.0;
                dnzj_zh  = 0.0;
                dgs_zh   = dMingsOld;
                bOpthbjs = bOpthbjsOld;
            }
        }

    }
    else if (m_nsbgjjmode == 1)
    {
        double dTotalsb  = m_dsb;
        double dTotalgjj = m_dgjj;
        double dzxfjkc   = m_dzxfjkc;

        double dsb  = dTotalsb/3.5;
        double dgjj = dTotalgjj/2;

        double dMings  = 100000000.0;
        double dAllCKX = 5000.0*12 + dzxfjkc*12.0 + dsb*m_nMonth + dgjj*m_nMonth + (dTotalsb+dTotalgjj)*(12-m_nMonth);
        if (m_dlbgz <= dAllCKX)
        {
            dMings   = 0.0;
            dygz_zh  = m_dlbgz / 12.0;
            dnzj_zh  = 0.0;
            dgs_zh   = 0;
            bOpthbjs = true;
        }
        else
        {
            int nffyf = 12;
            double dygzTemp = dAllCKX / nffyf;
            int nygz = dygzTemp;
            if (nygz % 50 != 0)
            {
                nygz += (50-(nygz%50));
                dygzTemp = nygz;
            }

            if (dygzTemp*nffyf > m_dlbgz)
            {
                double dgzynssde  = 0;
                double dnzjynssde = m_dlbgz - dAllCKX;
                double dgzgs      = 0.0;
                double dnzjgs     = 0.0;
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bOpthbjs = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
                dMings   = dyjOptgs;
                dygz_zh  = dAllCKX / nffyf;
                dnzj_zh  = m_dlbgz - dAllCKX;
                dgs_zh   = dyjOptgs;
            }

            while (true)
            {
                if (dygzTemp*nffyf > m_dlbgz)
                    break;

                double dgzynssde  = dygzTemp*nffyf - dAllCKX;
                double dnzjynssde = m_dlbgz - dygzTemp*nffyf;
                double dgzgs      = 0.0;
                double dnzjgs     = 0.0;
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

                if (dyjOptgs < dMings)
                {
                    dMings   = dyjOptgs;
                    dygz_zh  = dygzTemp;
                    dnzj_zh  = m_dlbgz-dygzTemp*nffyf;
                    dgs_zh   = dMings;
                    bOpthbjs = bhbjsTemp;
                }

                dygzTemp += 50.0;
            }
        }

    }
    else
    {
        double dAllKCX    = 60000+m_dzxfjkc*12;
        double dTotalgzgs = 0.0;
        bOpthbjs = GetMingsGZNZJ(m_dlbgz, dAllKCX, 12, dygz_zh, dnzj_zh, dgs_zh, dTotalgzgs);
    }

    QString strGSXZ;
    CalcYXGS_SR(m_djjf-m_dlbgz, dzzs, dfjs, dsds_zh, dfh_zh, strGSXZ);
    dAllMin_zh = dzzs+dfjs+dsds_zh+dfh_zh+dgs_zh;

    m_strlst.clear();
    QString strTemp, strValue;
    if (dygz_zh>0.0 || dnzj_zh>0.0)
    {
        strTemp.sprintf("<p>给老板发工资<strong style=\"color:#01c5e0;\">%.2f</strong>元", dygz_zh*12);
        if (dnzj_zh > 0.0)
        {
            strValue.sprintf("，发年终奖<strong style=\"color:#01c5e0;\">%.2f</strong>元", dnzj_zh);
            if (bOpthbjs)
                strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(合并计税)</span></p>";
            else
                strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(单独计税)</span></p>";
        }
        else
            strValue = "</p>";
        strTemp += strValue;
    }
    else
        strTemp.sprintf("<p><strong style=\"color:#e8e810;\">不需要</strong>给老板发工资</p>");
    m_strlst.append(strTemp);

    if (m_nsbgjjmode == 0)
    {
        strTemp.sprintf("<p>之前缴个税：<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dyjgs);
        m_strlst.append(strTemp);
        strTemp.sprintf("<p>现在缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dzzs+dfjs+dsds_zh+dfh_zh+dgs_zh);
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+所得税+分红及工资个税)</span></p>";
        m_strlst.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dzzs+dfjs+dsds_zh+dfh_zh+dgs_zh);
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+所得税+分红及工资个税)</span></p>";
        m_strlst.append(strTemp);
    }

    if (m_nsbgjjmode == 0)
    {
        if (dyjgs > 0.0)
        {
            if (dAllMin_zh > dyjgs)
                strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dAllMin_zh-dyjgs, m_djjf-(dAllMin_zh-dyjgs)-m_dcb);
            else if (dAllMin_zh < dyjgs)
                strTemp.sprintf("<p>缴税减少：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                                "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元<p>",
                                dyjgs-dAllMin_zh, m_djjf-(dAllMin_zh-dyjgs)-m_dcb);
            else
                strTemp.sprintf("<p>缴税未产生变化，"
                                "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元<p>", m_djjf-m_dcb);
        }
        else
        {
            strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                        "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dAllMin_zh, m_djjf-dAllMin_zh-m_dcb);
        }
        m_strlst.append(strTemp);
    }
    else if (m_nsbgjjmode == 1)
    {
        if (m_dsb>0.0 || m_dgjj>0.0)
        {
            strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (m_dsb+m_dgjj)*m_nMonth);
            m_strlst.append(strTemp);
        }
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", m_djjf-dAllMin_zh-(m_dsb+m_dgjj)*m_nMonth-m_dcb);
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、所得税、分红个税、工资个税";
        if (m_dsb>0.0 || m_dgjj>0.0)
            strTemp += "、社保公积金)</span></p>";
        else
            strTemp += ")</span></p>";
        m_strlst.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", m_djjf-dAllMin_zh-m_dcb);
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、所得税、分红个税、工资个税)</span></p>";
        m_strlst.append(strTemp);
    }

    strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">此时应注册</span>"
              "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">";
    strTemp += strYBR_XGM + strGSXZ;
    strTemp += "</span></p>";
    m_strlst.append(strTemp);
}
void run(){

    double dzzs = 0.0;
    double dfjs = 0.0;

    QString strYBR_XGM;
    QString strGSXZ;

    if (m_djjf > 5000000.0)
    {
        dzzs = m_djjf/1.06 * 0.06;
        switch (m_nfjsmode)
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

        strYBR_XGM = "一般人";


    }
    else
    {
        int nSeasonCount = 4;
        if (m_nMonth <= 3)
            nSeasonCount = 1;
        else if (m_nMonth <= 6)
            nSeasonCount = 2;
        else if (m_nMonth <= 9)
            nSeasonCount = 3;
        else
            nSeasonCount = 4;
        if (m_nzfms == 0)
        {
            if (m_djjf/1.01 >= 300000.0)
                dzzs = m_djjf/1.01 * 0.01;
        }
        else
        {
            if (m_djjf/1.01 >= nSeasonCount*300000)
                dzzs = (m_djjf/1.01-(nSeasonCount-1)*300000)  * 0.01;
        }
        switch (m_nfjsmode)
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

        strYBR_XGM = "小规模";

    }

    m_dyxgs_zzs = dzzs;
    m_dyxgs_fjs = dfjs;

    m_strlst.clear();

    double dAllCKX = 0.0;
    if (m_nsbgjjmode == 0)
        dAllCKX = 5000.0*12 + m_dzxfjkc*12.0 + m_dsb*12.0 + m_dgjj*12.0;
    else
        dAllCKX = 5000.0*12 + m_dzxfjkc*12.0 + (m_dsb/3.5+m_dgjj/2)*m_nMonth + (m_dsb+m_dgjj)*(12-m_nMonth);

    bool byjhbjs       = false;
    double dyjgs       = 0.0;
    double dgzyjgs     = 0.0;
    double dnzjyjgs    = 0.0;
    double dyjhbgs     = 0.0;
    double dgzyjynssde = m_dygzqt*12 - dAllCKX;

    if (m_nsbgjjmode == 0)
        byjhbjs = GetGZOptgs(dgzyjynssde, m_dnzjqt, dgzyjgs, dnzjyjgs, dyjhbgs, dyjgs);

    double dygz_zh    = 0.0;
    double dnzj_zh    = 0.0;
    double dsds_zh    = 0.0;
    double dfh_zh     = 0.0;
    double dgs_zh     = 0.0;
    double dAllMin_zh = 100000000;
    bool bOpthbjs     = false;

    if  (m_dlbgz == 0.0)
    {
        double dMaxgzPart = 0.0;
        if (m_nsbgjjmode != 1)
            dMaxgzPart = m_djjf-dzzs-dfjs;
        else
            dMaxgzPart = m_djjf-m_dsb/3.5f*2.5f*m_nMonth-m_dgjj/2.0f*m_nMonth-dzzs-dfjs;
        if (dMaxgzPart < 0.0)
            dMaxgzPart = 0.0;

        double dgzPart  = 0.0;
        bool bfirstover = true;
        bool bhbjstemp  = false;
        while (true)
        {
            if (dgzPart > dMaxgzPart)
                break;

            double dMings  = 100000000.0;
            double dOptygz = 0.0;
            double dOptnzj = 0.0;
            if (dgzPart + m_dygzqt*12 + m_dnzjqt <= dAllCKX+36000)
            {
                if (dgzPart+m_dygzqt*12+m_dnzjqt <= dAllCKX)
                    dMings = 0.0;
                else
                    dMings = (dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX) * 0.03;

                dOptygz   = dgzPart / 12.0;
                dOptnzj   = 0.0;
                bhbjstemp = true;

                QString strGSXZTemp;
                double dsds = 0.0;
                double dfh  = 0.0;
                CalcYXGS_SR(m_djjf-dgzPart, dzzs, dfjs, dsds, dfh, strGSXZTemp);
                if (dzzs+dfjs+dsds+dfh+dMings < dAllMin_zh)
                {
                    dygz_zh    = dOptygz;
                    dnzj_zh    = dOptnzj;
                    dsds_zh    = dsds;
                    dfh_zh     = dfh;
                    dgs_zh     = dMings;
                    strGSXZ    = strGSXZTemp;
                    bOpthbjs   = bhbjstemp;
                    dAllMin_zh = dzzs+dfjs+dsds+dfh+dMings;
                }
            }
            else
            {
                double dgzgs  = 0.0;
                double dnzjgs = 0.0;
                double dhbgs  = 0.0;

                double dnzjynssde1 = 36000;
                double dnzjynssde2 = 144000;
                double dnzjynssde3 = 300000;
                double dnzjynssde4 = 420000;
                double dnzjynssde5 = 660000;
                double dnzjynssde6 = 960000;

                double dmax_nzj_cj = dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX;
                if (dgzPart < dmax_nzj_cj)
                    dmax_nzj_cj = dgzPart;

                double dMings0 = 100000000;
                bool bOpthbjs0 = GetGZOptgs(dgzPart+m_dygzqt*12-dAllCKX, m_dnzjqt, dgzgs, dnzjgs, dhbgs, dMings0);

                double dMings1=100000000, dMings2=100000000, dMings3=100000000, dMings4=100000000, dMings5=100000000, dMings6=100000000;
                if (dmax_nzj_cj > dnzjynssde6)
                {
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde6, dnzjynssde6, dgzgs, dnzjgs, dhbgs, dMings6);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde5, dnzjynssde5, dgzgs, dnzjgs, dhbgs, dMings5);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4, dnzjynssde4, dgzgs, dnzjgs, dhbgs, dMings4);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
                }
                else if (dmax_nzj_cj > dnzjynssde5)
                {
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde5, dnzjynssde5, dgzgs, dnzjgs, dhbgs, dMings5);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4, dnzjynssde4, dgzgs, dnzjgs, dhbgs, dMings4);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
                }
                else if (dmax_nzj_cj > dnzjynssde4)
                {
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4, dnzjynssde4, dgzgs, dnzjgs, dhbgs, dMings4);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
                }
                else if (dmax_nzj_cj > dnzjynssde3)
                {
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3, dnzjynssde3, dgzgs, dnzjgs, dhbgs, dMings3);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
                }
                else if (dmax_nzj_cj > dnzjynssde2)
                {
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2, dnzjynssde2, dgzgs, dnzjgs, dhbgs, dMings2);
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
                }
                else if (dmax_nzj_cj > dnzjynssde1)
                {
                    GetGZOptgs(dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1, dnzjynssde1, dgzgs, dnzjgs, dhbgs, dMings1);
                }

                if (dMings0 < dMings)
                {
                    dMings    = dMings0;
                    dOptygz   = dgzPart / 12;
                    dOptnzj   = 0;
                    bhbjstemp = bOpthbjs0;
                }
                if (dMings1 < dMings)
                {
                    dMings    = dMings1;
                    dOptygz   = (dgzPart-dnzjynssde1)/12;
                    dOptnzj   = dnzjynssde1;
                    bhbjstemp = false;
                }
                if (dMings2 < dMings)
                {
                    dMings    = dMings2;
                    dOptygz   = (dgzPart-dnzjynssde2)/12;
                    dOptnzj   = dnzjynssde2;
                    bhbjstemp = false;
                }
                if (dMings3 < dMings)
                {
                    dMings    = dMings3;
                    dOptygz   = (dgzPart-dnzjynssde3)/12;
                    dOptnzj   = dnzjynssde3;
                    bhbjstemp = false;
                }
                if (dMings4 < dMings)
                {
                    dMings    = dMings4;
                    dOptygz   = (dgzPart-dnzjynssde4)/12;
                    dOptnzj   = dnzjynssde4;
                    bhbjstemp = false;
                }
                if (dMings5 < dMings)
                {
                    dMings    = dMings5;
                    dOptygz   = (dgzPart-dnzjynssde5)/12;
                    dOptnzj   = dnzjynssde5;
                    bhbjstemp = false;
                }
                if (dMings6 < dMings)
                {
                    dMings    = dMings6;
                    dOptygz   = (dgzPart-dnzjynssde6)/12;
                    dOptnzj   = dnzjynssde6;
                    bhbjstemp = false;
                }
            }

            QString strGSXZTemp;
            double dsds = 0.0;
            double dfh  = 0.0;
            CalcYXGS_SR(m_djjf-dgzPart, dzzs, dfjs, dsds, dfh, strGSXZTemp);
            if (dzzs+dfjs+dsds+dfh+dMings < dAllMin_zh)
            {
                dygz_zh    = dOptygz;
                dnzj_zh    = dOptnzj;
                dsds_zh    = dsds;
                dfh_zh     = dfh;
                dgs_zh     = dMings;
                strGSXZ    = strGSXZTemp;
                bOpthbjs   = bhbjstemp;
                dAllMin_zh = dzzs+dfjs+dsds+dfh+dMings;
            }

            dgzPart += 50.0*12;

            if (dgzPart > dMaxgzPart)
            {
                if (bfirstover)
                {
                    dgzPart    = dMaxgzPart;
                    bfirstover = false;
                }
            }

            if (m_djjf < 3000000)
            {
                if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.24)
                    break;
            }
            else if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.4)
                break;

            ;

            if (!m_bRun)
                return;
        }

        QString strTemp, strValue;
        if (dygz_zh>0.0 || dnzj_zh>0.0)
        {
            strTemp.sprintf("<p>给老板发工资<strong style=\"color:#01c5e0;\">%.2f</strong>元", dygz_zh*12);
            if (dnzj_zh > 0.0)
            {
                strValue.sprintf("，发年终奖<strong style=\"color:#01c5e0;\">%.2f</strong>元", dnzj_zh);
                if (bOpthbjs)
                    strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(合并计税)</span></p>";
                else
                    strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(单独计税)</span></p>";
            }
            else
                strValue = "</p>";
            strTemp += strValue;
        }
        else
            strTemp.sprintf("<p><strong style=\"color:#e8e810;\">不需要</strong>给老板发工资</p>");
        m_strlst.append(strTemp);

        if (m_nsbgjjmode == 0)
        {
            strTemp.sprintf("<p>之前缴个税：<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dyjgs);
            m_strlst.append(strTemp);
            strTemp.sprintf("<p>现在缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dzzs+dfjs+dsds_zh+dfh_zh+dgs_zh);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+所得税+分红及工资个税)</span></p>";
            m_strlst.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dzzs+dfjs+dsds_zh+dfh_zh+dgs_zh);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+所得税+分红及工资个税)</span></p>";
            m_strlst.append(strTemp);
        }

        if (m_nsbgjjmode == 0)
        {
            if (dyjgs > 0.0)
            {
                if (dAllMin_zh > dyjgs)
                    strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                                "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                                dAllMin_zh-dyjgs, m_djjf-(dAllMin_zh-dyjgs)-m_dcb);
                else if (dAllMin_zh < dyjgs)
                    strTemp.sprintf("<p>缴税减少：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                                    "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元<p>",
                                    dyjgs-dAllMin_zh, m_djjf-(dAllMin_zh-dyjgs)-m_dcb);
                else
                    strTemp.sprintf("<p>缴税未产生变化，"
                                    "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元<p>", m_djjf-m_dcb);
            }
            else
            {
                strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dAllMin_zh, m_djjf-dAllMin_zh-m_dcb);
            }
            m_strlst.append(strTemp);
        }
        else if (m_nsbgjjmode == 1)
        {
            if (m_dsb>0.0 || m_dgjj>0.0)
            {
                strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (m_dsb+m_dgjj)*m_nMonth);
                m_strlst.append(strTemp);
            }
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", m_djjf-dAllMin_zh-(m_dsb+m_dgjj)*m_nMonth-m_dcb);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、所得税、分红个税、工资个税";
            if (m_dsb>0.0 || m_dgjj>0.0)
                strTemp += "、社保公积金)</span></p>";
            else
                strTemp += ")</span></p>";
            m_strlst.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", m_djjf-dAllMin_zh-m_dcb);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、所得税、分红个税、工资个税)</span></p>";
            m_strlst.append(strTemp);
        }

        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">此时应注册</span>"
                  "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">";
        strTemp += strYBR_XGM + strGSXZ;
        strTemp += "</span></p>";
        m_strlst.append(strTemp);
    }
    else
        CalcLBGZ_Mode(m_djjf, dzzs, dfjs, dygz_zh, dnzj_zh, dsds_zh, dfh_zh, dgs_zh, dAllMin_zh, bOpthbjs, strYBR_XGM);

    m_byxgs_hbjs = bOpthbjs;
    m_dyxgs_ygz  = dygz_zh;
    m_dyxgs_nzj  = dnzj_zh;




    if (m_bUseThread)
        ;
}
void GetResult(QStringList &strlst){

    strlst = m_strlst;
}
};
class BossWorker {public:
bool m_bRun=false;
bool m_bUseThread=false;
double m_dcb=0;
double m_dgjj=0;
double m_dnzjqt=0;
double m_dsb=0;
double m_dsr=0;
double m_dygzqt=0;
double m_dzxfjkc=0;
int m_nfjsmode=0;
int m_nqysx=0;
int m_nrscount=0;
QStringList m_strlst;
void SetInfo(double dsr, double dsb, double dgjj, double dzxfjkc, int nrscount, int nqysx){

    m_dsr      = dsr;
    m_dcb      = 0.0f;
    m_nfjsmode = 0;
    m_dsb      = dsb;
    m_dgjj     = dgjj;
    m_dzxfjkc  = dzxfjkc;
    m_nrscount = nrscount;
    m_bRun     = true;
    m_dygzqt   = 0.0;
    m_dnzjqt   = 0.0;
    m_nqysx    = nqysx;
    m_bUseThread = true;
}
void NotUseThread(){

    m_bUseThread = false;
}
void CalcYXGS_SR(double dSRPart, double& dzzs, double& dfjs, double& dsds, double& dfh, QString& strGSXZ){


    double dlr = dSRPart - m_dcb - dzzs - dfjs;

    dlr -= (m_dsb*2.5*12.0 + m_dgjj*12.0);

    dsds = 0.0;
    if (dlr < 0.0)
    {
        dsds = 0.0;
        strGSXZ += "小微企业";
    }
    else if (m_nqysx == 0)
    {
        dsds = dlr * 0.05;
        strGSXZ += "小微企业";
    }
    else if (m_nqysx == 1)
    {
        dsds = dlr * 0.15;
        strGSXZ += "高新企业";
    }
    else if (m_nqysx == 2)
    {
        dsds = dlr * 0.25;
        strGSXZ += "一般企业";
    }

    if (dlr - dsds > 0.0)
        dfh = (dlr-dsds) * 0.2;
    else
        dfh = 0.0;
}
void run(){

    m_strlst.clear();

    QString strGSXZ;
    double dzzs    = 0.0f;
    double dfjs    = 0.0f;
    double dAllCKX = 5000.0*m_nrscount*12.0f + (m_dsb+m_dgjj+m_dzxfjkc)*12.0f;

    bool byjhbjs    = false;
    double dyjgs    = 0.0;
    double dgzyjgs  = 0.0;
    double dnzjyjgs = 0.0;
    double dyjhbgs  = 0.0;





    double dygz_zh    = 0.0;
    double dnzj_zh    = 0.0;
    double dsds_zh    = 0.0;
    double dfh_zh     = 0.0;
    double dgs_zh     = 0.0;
    double dAllMin_zh = 100000000;
    bool bOpthbjs     = false;

    double dMaxgzPart = 0.0;



        dMaxgzPart = m_dsr-m_dsb*2.5*12.0-m_dgjj*1*12.0-dzzs-dfjs;
    if (dMaxgzPart < 0.0)
        dMaxgzPart = 0.0;

    double dgzPart  = 0.0;
    bool bfirstover = true;
    bool bhbjstemp  = false;
    while (true)
    {
        if (dgzPart > dMaxgzPart)
            break;

        double dMings  = 100000000.0;
        double dOptygz = 0.0;
        double dOptnzj = 0.0;
        if (dgzPart + m_dygzqt*12 + m_dnzjqt <= dAllCKX+36000.0f*m_nrscount)
        {
            if (dgzPart+m_dygzqt*12+m_dnzjqt <= dAllCKX)
                dMings = 0.0;
            else
                dMings = (dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX) * 0.03;

            dOptygz   = dgzPart / 12.0;
            dOptnzj   = 0.0;
            bhbjstemp = true;

            QString strGSXZTemp;
            double dsds = 0.0;
            double dfh  = 0.0;
            CalcYXGS_SR(m_dsr-dgzPart, dzzs, dfjs, dsds, dfh, strGSXZTemp);
            if (dzzs+dfjs+dsds+dfh+dMings < dAllMin_zh)
            {
                dygz_zh    = dOptygz;
                dnzj_zh    = dOptnzj;
                dsds_zh    = dsds;
                dfh_zh     = dfh;
                dgs_zh     = dMings;
                strGSXZ    = strGSXZTemp;
                bOpthbjs   = bhbjstemp;
                dAllMin_zh = dzzs+dfjs+dsds+dfh+dMings;


            }
        }
        else
        {
            double dgzgs  = 0.0;
            double dnzjgs = 0.0;
            double dhbgs  = 0.0;

            double dnzjynssde1 = 36000*m_nrscount;
            double dnzjynssde2 = 144000*m_nrscount;
            double dnzjynssde3 = 300000*m_nrscount;
            double dnzjynssde4 = 420000*m_nrscount;
            double dnzjynssde5 = 660000*m_nrscount;
            double dnzjynssde6 = 960000*m_nrscount;

            double dmax_nzj_cj = dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX;
            if (dgzPart < dmax_nzj_cj)
                dmax_nzj_cj = dgzPart;

            double dMings0 = 100000000;
            bool bOpthbjs0 = GetGZOptgs((dgzPart+m_dygzqt*12-dAllCKX)/m_nrscount, m_dnzjqt, dgzgs, dnzjgs, dhbgs, dMings0);

            double dMings1=100000000, dMings2=100000000, dMings3=100000000, dMings4=100000000, dMings5=100000000, dMings6=100000000;
            if (dmax_nzj_cj > dnzjynssde6)
            {
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde6)/m_nrscount, dnzjynssde6/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings6);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde5)/m_nrscount, dnzjynssde5/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings5);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4)/m_nrscount, dnzjynssde4/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings4);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3)/m_nrscount, dnzjynssde3/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2)/m_nrscount, dnzjynssde2/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1)/m_nrscount, dnzjynssde1/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings1);
            }
            else if (dmax_nzj_cj > dnzjynssde5)
            {
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde5)/m_nrscount, dnzjynssde5/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings5);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4)/m_nrscount, dnzjynssde4/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings4);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3)/m_nrscount, dnzjynssde3/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2)/m_nrscount, dnzjynssde2/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1)/m_nrscount, dnzjynssde1/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings1);

            }
            else if (dmax_nzj_cj > dnzjynssde4)
            {
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde4)/m_nrscount, dnzjynssde4/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings4);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3)/m_nrscount, dnzjynssde3/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2)/m_nrscount, dnzjynssde2/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1)/m_nrscount, dnzjynssde1/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings1);

            }
            else if (dmax_nzj_cj > dnzjynssde3)
            {
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde3)/m_nrscount, dnzjynssde3/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings3);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2)/m_nrscount, dnzjynssde2/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1)/m_nrscount, dnzjynssde1/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings1);

            }
            else if (dmax_nzj_cj > dnzjynssde2)
            {
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde2)/m_nrscount, dnzjynssde2/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings2);
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1)/m_nrscount, dnzjynssde1/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings1);

            }
            else if (dmax_nzj_cj > dnzjynssde1)
            {
                GetGZOptgs((dgzPart+m_dygzqt*12+m_dnzjqt-dAllCKX-dnzjynssde1)/m_nrscount, dnzjynssde1/m_nrscount, dgzgs, dnzjgs, dhbgs, dMings1);

            }

            if (dMings0 < dMings)
            {
                dMings    = dMings0;
                dOptygz   = dgzPart / 12;
                dOptnzj   = 0;
                bhbjstemp = bOpthbjs0;
            }
            if (dMings1 < dMings)
            {
                dMings    = dMings1;
                dOptygz   = (dgzPart-dnzjynssde1)/12;
                dOptnzj   = dnzjynssde1;
                bhbjstemp = false;
            }
            if (dMings2 < dMings)
            {
                dMings    = dMings2;
                dOptygz   = (dgzPart-dnzjynssde2)/12;
                dOptnzj   = dnzjynssde2;
                bhbjstemp = false;
            }
            if (dMings3 < dMings)
            {
                dMings    = dMings3;
                dOptygz   = (dgzPart-dnzjynssde3)/12;
                dOptnzj   = dnzjynssde3;
                bhbjstemp = false;
            }
            if (dMings4 < dMings)
            {
                dMings    = dMings4;
                dOptygz   = (dgzPart-dnzjynssde4)/12;
                dOptnzj   = dnzjynssde4;
                bhbjstemp = false;
            }
            if (dMings5 < dMings)
            {
                dMings    = dMings5;
                dOptygz   = (dgzPart-dnzjynssde5)/12;
                dOptnzj   = dnzjynssde5;
                bhbjstemp = false;
            }
            if (dMings6 < dMings)
            {
                dMings    = dMings6;
                dOptygz   = (dgzPart-dnzjynssde6)/12;
                dOptnzj   = dnzjynssde6;
                bhbjstemp = false;
            }
            dMings *= m_nrscount;
        }

        QString strGSXZTemp;
        double dsds = 0.0;
        double dfh  = 0.0;
        CalcYXGS_SR(m_dsr-dgzPart, dzzs, dfjs, dsds, dfh, strGSXZTemp);
        if (dzzs+dfjs+dsds+dfh+dMings < dAllMin_zh)
        {
            dygz_zh    = dOptygz;
            dnzj_zh    = dOptnzj;
            dsds_zh    = dsds;
            dfh_zh     = dfh;
            dgs_zh     = dMings;
            strGSXZ    = strGSXZTemp;
            bOpthbjs   = bhbjstemp;
            dAllMin_zh = dzzs+dfjs+dsds+dfh+dMings;


        }

        dgzPart += 50.0*12;

        if (dgzPart > dMaxgzPart)
        {
            if (bfirstover)
            {
                dgzPart    = dMaxgzPart;
                bfirstover = false;
            }
        }

        if (m_nqysx == 0)
        {
            if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.24)
                break;
        }
        else if (m_nqysx == 1)
        {
            if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.32)
                break;
        }
        else
        {
            if (dMings/(dygz_zh*12+dnzj_zh+m_dygzqt*12+m_dnzjqt) > 0.4)
                break;
        }

        ;

        if (!m_bRun)
            return;
    }

    QString strTemp, strValue;
    if (dygz_zh>0.0f || dnzj_zh>0.0f)
    {
        if (m_nrscount == 1)
            strTemp.sprintf("<p>每月发工资<strong style=\"color:#ef63fc;\">%.2f</strong>元", dygz_zh);
        else
            strTemp.sprintf("<p>%d人合计每月发工资<strong style=\"color:#ef63fc;\">%.2f</strong>元", m_nrscount, dygz_zh);
        if (dnzj_zh > 0.0f)
        {
            if (m_nrscount == 1)
                strValue.sprintf("，发年终奖<strong style=\"color:#ef63fc;\">%.2f</strong>元", dnzj_zh);
            else
                strValue.sprintf("，每个人都发年终奖<strong style=\"color:#ef63fc;\">%.2f</strong>元", dnzj_zh/m_nrscount);
            if (bOpthbjs)
                strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(合并计税)</span></p>";
            else
                strValue += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(单独计税)</span></p>";
        }
        else
            strValue = "</p>";
        strTemp += strValue;
    }
    else
        strTemp.sprintf("<p>当前情况下<strong style=\"color:#e8e810;\">不需要</strong>发工资和年终奖</p>");
    m_strlst.append(strTemp);

    if (m_nrscount == 1)
        strTemp.sprintf("<p>工资和年终奖一起缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dgs_zh);
    else
        strTemp.sprintf("<p>%d人的工资和年终奖一起合计缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", m_nrscount, dgs_zh);
    m_strlst.append(strTemp);

    double dlr = m_dsr-m_dcb-dzzs-dfjs-dygz_zh*12.0-dnzj_zh;
    dlr -= (m_dsb*2.5f*12.0+m_dgjj*1.0f*12.0);
    strTemp.sprintf("<p>公司实际最后的利润为：<strong style=\"color:#d87819;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉工资+年终奖、以及公司承担的社保公积金部分)</span></p>", dlr);
    m_strlst.append(strTemp);

    if (dygz_zh>0.0f || dnzj_zh>0.0f)
    {
        if (qFuzzyCompare(m_dsr, dygz_zh*12.0f+dnzj_zh+dlr))
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">相当于：公司赚钱%.2f元 = 老板收入%.2f元 + 真正的利润%.2f元</span></p>",
                            m_dsr, dygz_zh*12.0f+dnzj_zh, dlr);
        else
            strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;\">相当于：公司赚钱%.2f元 = 老板收入%.2f元 + 公司方面承担的社保公积金%.2f元 + 真正的利润%.2f元</span></p>",
                            m_dsr, dygz_zh*12.0f+dnzj_zh, m_dsr-(dygz_zh*12.0f+dnzj_zh+dlr), dlr);
        m_strlst.append(strTemp);
    }

    if (dlr <= 0.0)
        strTemp.sprintf("<p>由于利润<strong style=\"color:#f4550c;\">≤0</strong>，所以就"
                        "<strong style=\"color:#f4550c;\">没有</strong>企业所得税，以及净利润分红的分红个税</p>");
    else
    {
        if (m_nqysx == 0)
        {
            strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">%.2f</strong> 元，由于是<strong style=\"color:#e3dfdc;\">小微企业</strong>"
                            "，按<strong style=\"color:#f4550c;\">5%</strong>缴纳企业所得税为："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                            dlr, dsds_zh, dfh_zh);
        }
        else if (m_nqysx == 1)
        {
            strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">%.2f</strong> 元，由于是<strong style=\"color:#e3dfdc;\">高新企业</strong>"
                            "，按<strong style=\"color:#f4550c;\">15%</strong>缴纳企业所得税为："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                            dlr, dsds_zh, dfh_zh);
        }
        else
        {
            strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">%.2f</strong> 元，由于是<strong style=\"color:#e3dfdc;\">一般企业</strong>"
                            "，按<strong style=\"color:#f4550c;\">25%</strong>缴纳企业所得税为："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                            "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                            dlr, dsds_zh, dfh_zh);
        }
    }
    m_strlst.append(strTemp);

    if (m_dsb>0.0 || m_dgjj>0.0)
    {
        if (m_nrscount == 1)
            strTemp.sprintf("<p>最后整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含工资个税+所得税+分红个税)</span>"
                            "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，"
                            "扣除掉老板的社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含个人+公司承担的2部分)</span>，最后到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dAllMin_zh, dAllMin_zh/m_dsr*100,
                            m_dsb*3.5*12.0+m_dgjj*2.0*12.0,
                            m_dsr-dAllMin_zh-m_dcb-(m_dsb*3.5*12.0+m_dgjj*2.0*12.0));
        else
            strTemp.sprintf("<p>最后整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含工资个税+所得税+分红个税)</span>"
                            "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，"
                            "扣除掉%d人的社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含个人+公司承担的2部分)</span>，最后到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dAllMin_zh, dAllMin_zh/m_dsr*100, m_nrscount,
                            m_dsb*3.5*12.0+m_dgjj*2.0*12.0,
                            m_dsr-dAllMin_zh-m_dcb-(m_dsb*3.5*12.0+m_dgjj*2.0*12.0));
    }
    else
        strTemp.sprintf("<p>最后整体缴税：<strong style=\"color:#e8e810;\">%.2f</strong> 元"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含工资个税+所得税+分红个税)</span>"
                        "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，税后到手："
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                        dAllMin_zh, dAllMin_zh/m_dsr*100, m_dsr-dAllMin_zh-m_dcb);
    m_strlst.append(strTemp);

    if (m_bUseThread)
        ;
}
void GetResult(QStringList &strlst){

    strlst = m_strlst;
}
};
class IndividualCompanyCalculation {public:const QMap<QString,double>& v;QString& error;ComparisonWorker worker;
QStringList m_strListCALC;
QStringList m_strlst;
IndividualCompanyCalculation(const QMap<QString,double>& values,QString& e):v(values),error(e){}
void Calculate(){

    double dsr = v["gross"];
    if (dsr == 0.0)
    {
        error = QString::fromUtf8("请输入一年的总收入");
        return;
    }

    double dygz    = v["salary"];
    double dnzj    = v["bonus"];
    double dcbfy   = v["cost"];
    double dsb     = v["social"];
    double dgjj    = v["fund"];
    double dzxfjkc = v["special"];
    double dqzd    = 5000.0;

    if ((v["companySalary"]==0) || (v["companySalary"]==2))
    {
        if (dygz < dsb+dgjj)
        {
            error = QString::fromUtf8("填写的月工资，不足以支付个人承担的社保、公积金");
            return;
        }
    }

    if ((v["companySalary"]==2))
    {
        if (dygz == 0.0)
        {
            error = QString::fromUtf8("请填写在其他单位上班的月工资");
            return;
        }
    }

    if ((v["companySalary"]==0))
    {
        if (dygz==0.0 && dnzj==0.0)
        {
            error = QString::fromUtf8("在本单位领取固定工资，工资和年终奖请至少填写一项");
            return;
        }

        if (dsr < dygz*12.0+dnzj)
        {
            error = QString::fromUtf8("一年的总收入，不足以支付老板全年的工资和年终奖");
            return;
        }
    }


    int nSeasonCount = 4;
    if ((v["individualSocial"]==1))
    {
        dsb  = 0.0;
        dgjj = 0.0;
    }
    else if ((v["individualSocial"]==2))
    {
        dsb     = 0.0;
        dgjj    = 0.0;
        dzxfjkc = 0.0;
        dqzd    = 0.0;
    }

    double dzzs = 0.0;
    double dfjs = 0.0;
    double dgs  = 0.0;
    double dzzs_msed = 0.0;
    if ((int(v["payment"])) == 0)
    {
        if (dsr/1.01 >= 300000.0)
        {
            dzzs = dsr / 1.01 * 0.01;
            dzzs_msed = 300000;
        }
    }
    else
    {
        if (dsr/1.01 >= 300000.0*nSeasonCount)
        {
            dzzs = (dsr/1.01-300000.0*(nSeasonCount-1))  * 0.01;
            dzzs_msed = 300000*nSeasonCount;
        }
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

    double dlr = dsr-dzzs-dfjs-dcbfy-(dqzd+dsb*3.5+dgjj*2+dzxfjkc)*(nSeasonCount*3);
    dgs = GetCZGTH_GS(dlr);

    m_strlst.clear();

    QString strTemp, strValue;
    strTemp.sprintf("<p>个体户缴增值税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", dzzs);
    if (dzzs > 0.0)
    {
        if (dzzs_msed == 300000)
            strValue.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(收入</span>"
                             "<span style=\"font-size:14px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">全部</span>"
                             "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">交增值税)</span>");
        else
            strValue.sprintf("<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(前</span>"
                             "<span style=\"font-size:14px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">%d</span>"
                             "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">季度有</span>"
                             "<span style=\"font-size:14px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">%.2f元</span>"
                             "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">免税额度)</span>", nSeasonCount-1, dzzs_msed-300000.0);
        strTemp += strValue;
    }
    strValue.sprintf("，缴附加税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dfjs);
    strTemp += strValue;
    m_strlst.append(strTemp);
    strTemp.sprintf("<p>缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元", dgs);
    if ((v["individualSocial"]==0))
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(起征点、社保、公积金、专项附加扣除可税前扣除)</span></p>";
    else if ((v["individualSocial"]==1))
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(不交社保和公积金，仅</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">起征点</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">、</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">专项附加扣除</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">可税前扣除)</span></p>";
    else if ((v["individualSocial"]==2))
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(其他单位上班交社保公积金，起征点、社保、公积金、专项附加扣除在其他单位已扣除过，在个体户交个税时</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">不能重复</span>"
                   "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">扣除)</span></p>";
    m_strlst.append(strTemp);
    if (dsb>0.0 || dgjj>0.0)
        strTemp.sprintf("<p>个体户整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，"
                        "给老板交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元，最后到手："
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                        dzzs+dfjs+dgs, (dzzs+dfjs+dgs)/dsr*100, dsb*3.5*12.0+dgjj*2.0*12.0,
                        dsr-dzzs-dfjs-dgs-dcbfy-(dsb*3.5*12.0+dgjj*2.0*12.0));
    else
        strTemp.sprintf("<p>个体户整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，税后到手："
                        "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs, (dzzs+dfjs+dgs)/dsr*100, dsr-dzzs-dfjs-dgs-dcbfy);
    m_strlst.append(strTemp);
    m_strlst.append("");


    dsb     = v["social"];
    dgjj    = v["fund"];
    dzxfjkc = v["special"];
    worker.SetInfo(dsr, dcbfy,
                                           int(v["region"]),
                                           (int(v["payment"])),
                                           (v["companySalary"]==2),
                                           v["salary"],
                                           v["bonus"],
                                           v["social"],
                                           v["fund"],
                                           v["special"]);
    if ((v["companySalary"]==0))
    {
        strTemp.sprintf("<p>小规模公司的增值税、附加税的缴纳情况，与个体户<strong style=\"color:#e8e810;\">相同</strong></p>", dfjs);
        m_strlst.append(strTemp);

        double dAllKCX = (5000+dsb+dgjj+dzxfjkc)*12.0;
        double dgzgs   = 0.0;
        double dnzjgs  = 0.0;
        double dhbgs   = 0.0;
        double dOptgs  = 0.0;
        bool bhbjs = GetGZOptgs(v["salary"]*12.0-dAllKCX, v["bonus"],
                                dgzgs, dnzjgs, dhbgs, dOptgs);
        if (bhbjs && v["bonus"]>0.0)
            strTemp.sprintf("<p>在本单位给老板发的工资和年终奖应该合并计税，总计缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptgs);
        else
        {
            if (v["bonus"] > 0.0)
                strTemp.sprintf("<p>工资缴个税："
                                "<strong style=\"color:#01c5e0;\">%.2f</strong> 元，年终奖缴个税："
                                "<strong style=\"color:#01c5e0;\">%.2f</strong> 元，合计缴个税"
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dgzgs, dnzjgs, dOptgs);
            else
                strTemp.sprintf("<p>工资缴个税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dOptgs);
        }
        m_strlst.append(strTemp);

        double dlr = dsr-dcbfy-v["salary"]*12.0-v["bonus"]
                -dzzs-dfjs-v["social"]*2.5*12.0-v["fund"]*12.0;
        strTemp.sprintf("<p>公司总利润为：<strong style=\"color:#d87819;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(收入扣除掉成本费用、增值税、附加税、老板工资+年终奖、以及公司为老板承担的社保公积金部分)</span></p>", dlr);
        m_strlst.append(strTemp);

        double dsds = 0.0;
        double dfh  = 0.0;
        if (dlr <= 0.0)
            strTemp.sprintf("<p>由于利润<strong style=\"color:#f4550c;\">≤0</strong>，所以就"
                            "<strong style=\"color:#f4550c;\">没有</strong>企业所得税，以及净利润分红的分红个税</p>");
        else
        {
            if (dlr <= 3000000.0)
            {
                dsds = dlr * 0.05;
                dfh  = dlr * 0.95 * 0.2;
                strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">≤300万</strong>，属于<strong style=\"color:#e3dfdc;\">小微企业</strong>"
                                "，按<strong style=\"color:#f4550c;\">5%</strong>缴纳企业所得税为："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                                dsds, dfh);
            }
            else
            {
                dsds = dlr * 0.25;
                dfh  = dlr * 0.75 * 0.2;
                strTemp.sprintf("<p>利润<strong style=\"color:#f4550c;\">>300万</strong>，属于<strong style=\"color:#e3dfdc;\">一般企业</strong>"
                                "，按<strong style=\"color:#f4550c;\">25%</strong>缴纳企业所得税为："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元，剩下的净利润按<strong style=\"color:#f4550c;\">20%</strong>分红缴个税："
                                "<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>",
                                dsds, dfh);
            }
        }
        m_strlst.append(strTemp);

        if (dsb>0.0 || dgjj>0.0)
            strTemp.sprintf("<p>公司整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong>元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含增值税/附加税/所得税/分红和工资个税)</span>"
                            "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，"
                            "扣除掉老板的社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong>元，最后到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong>元</p>",
                            dzzs+dfjs+dOptgs+dsds+dfh, (dzzs+dfjs+dOptgs+dsds+dfh)/dsr*100,
                            (dsb*3.5*12.0+dgjj*2.0*12.0),
                            dsr-dzzs-dfjs-dOptgs-dsds-dfh-dcbfy-(dsb*3.5*12.0+dgjj*2.0*12.0));
        else
            strTemp.sprintf("<p>公司整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元"
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(含增值税/附加税/所得税/分红和工资个税)</span>"
                            "，综合税负：<strong style=\"color:#f4550c;\">%.2f\%</strong>，税后到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dzzs+dfjs+dOptgs+dsds+dfh, (dzzs+dfjs+dOptgs+dsds+dfh)/dsr*100,
                            dsr-dzzs-dfjs-dOptgs-dsds-dfh-dcbfy);

        m_strlst.append(strTemp);


        m_strListCALC = m_strlst;



    }
    else
    {

            worker.NotUseThread();
            worker.run();




            m_strListCALC = m_strlst;
            m_strlst.clear();
            worker.GetResult(m_strlst);
            for (int i=0; i<m_strlst.size(); ++i)
            {

                m_strListCALC.append(m_strlst.at(i));
            }





}

}
void Output(QStringList& out){out=m_strListCALC;}
};
void IndividualCompany(const QMap<QString,double>& v,QStringList& out,QString& error){IndividualCompanyCalculation calculation(v,error);calculation.Calculate();if(error.isEmpty())calculation.Output(out);}
class IntermediaryCalculation {public:const QMap<QString,double>& v;QString& error;IntermediaryWorker worker;
bool m_bewsbgjj=false;
bool m_bgz_hbjs=false;
bool m_bgz_oldhbjs=false;
bool m_blwbc_hbjs=false;
bool m_byxgs_hbjs=false;
double m_dczgth_cb=0;
double m_dczgth_gs=0;
double m_dgdhh_cb=0;
double m_dgdhh_gs=0;
double m_dgjj=0;
double m_dgz_gs=0;
double m_dgz_nzj=0;
double m_dgz_oldgs=0;
double m_dgz_ygz=0;
double m_dhdgth_gs=0;
double m_dhdsl=0;
double m_djjf=0;
double m_dlwbc_bhsje=0;
double m_dlwbc_fjs=0;
double m_dlwbc_gs=0;
double m_dlwbc_yjgs=0;
double m_dlwbc_ynssde=0;
double m_dlwbc_zzs=0;
double m_dmsed=0;
double m_dnzjqt=0;
double m_dsb=0;
double m_dxgm_fjs=0;
double m_dxgm_zzs=0;
double m_dygzqt=0;
double m_dyxgs_cb=0;
double m_dyxgs_fjs=0;
double m_dyxgs_lbgz=0;
double m_dyxgs_nzj=0;
double m_dyxgs_ygz=0;
double m_dyxgs_zzs=0;
double m_dzxfjkc=0;
int m_nfjsmode=0;
int m_nmonth=0;
int m_nsbgjjmode=0;
int m_nzfms=0;
QStringList m_strListCZ;
QStringList m_strListGDHH;
QStringList m_strListGZ;
QStringList m_strListHD;
QStringList m_strListLWBC;
QStringList m_strListYXGS;
IntermediaryCalculation(const QMap<QString,double>& values,QString& e):v(values),error(e){}
void CalcGZ(double djjf){

    if ((int(v["socialMode"])) == 0)
    {
        double dygzqt  = v["salary"];
        double dnzjqt  = v["bonus"];
        double dsb     = v["social"];
        double dgjj    = v["fund"];
        double dzxfjkc = v["special"];
        double dAllCKX = 5000.0*12 + dzxfjkc*12.0 + dsb*12.0 + dgjj*12.0;

        bool byjhbjs       = false;
        double dyjgs       = 0.0;
        double dgzyjgs     = 0.0;
        double dnzjyjgs    = 0.0;
        double dyjhbgs     = 0.0;
        double dgzyjynssde = dygzqt*12 - dAllCKX;
        byjhbjs = GetGZOptgs(dgzyjynssde, dnzjqt, dgzyjgs, dnzjyjgs, dyjhbgs, dyjgs);

        m_bgz_oldhbjs = byjhbjs;
        m_dgz_oldgs   = dyjgs;

        double dMings   = 100000000.0;
        double dOptygz  = 0.0;
        double dOptnzj  = 0.0;
        bool   bOpthbjs = false;
        if (djjf + dygzqt*12 + dnzjqt <= dAllCKX)
        {
            dMings   = 0.0;
            dOptygz  = djjf / 12.0;
            dOptnzj  = 0.0;
            bOpthbjs = true;
        }
        else
        {

            double dgzynssde  = dygzqt*12.0+djjf - dAllCKX;
            double dnzjynssde = dnzjqt;
            double dgzgs      = 0.0;
            double dnzjgs     = 0.0;
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bOpthbjsOld = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            double dMingsOld = dyjOptgs;
            dMings           = dMingsOld;


            double dnzjTemp = 0.0;
            while (true)
            {
                if (dnzjTemp > djjf)
                    break;


                dgzynssde  = dygzqt*12.0+(djjf-dnzjTemp)+dnzjqt - dAllCKX;
                dnzjynssde = dnzjTemp;
                dgzgs      = 0.0;
                dnzjgs     = 0.0;
                dhbgs      = 0.0;
                dyjOptgs   = 0.0;

                bool bhbjsTemp  = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

                if (dyjOptgs < dMings)
                {
                    dMings   = dyjOptgs;
                    dOptygz  = (djjf-dnzjTemp)/12.0;
                    dOptnzj  = dnzjTemp;
                    bOpthbjs = bhbjsTemp;
                }

                dnzjTemp += 50.0;
            }

            if (dMings >= dMingsOld)
            {
                dMings   = dMingsOld;
                dOptygz  = djjf / 12.0;
                dOptnzj  = 0.0;
                bOpthbjs = bOpthbjsOld;
            }
        }

        m_dgz_ygz  = dOptygz;
        m_dgz_nzj  = dOptnzj;
        m_dgz_gs   = dMings;
        m_bgz_hbjs = bOpthbjs;


        m_strListGZ.clear();

        QString strTemp, strValue;
        if (dOptnzj == 0.0)
        {
            strTemp = "<p>居间费<strong style=\"color:#e8e810;\">全部作为工资</strong>发放，不需要拆分成工资和年终奖两部分</p>";

            m_strListGZ.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费<strong style=\"color:#e8e810;\">拆成工资</strong>(<strong style=\"color:#01c5e0;\">%.2f</strong>元)和"
                            "<strong style=\"color:#e8e810;\">年终奖</strong>(<strong style=\"color:#01c5e0;\">%.2f</strong>元)两部分</p>", djjf-dOptnzj, dOptnzj);

            m_strListGZ.append(strTemp);
            if (dnzjqt > 0.0)
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">注意：原来单位的年终奖，需并入到工资中</span>"
                                "<span style=\"font-size:15px;font-family:'微软雅黑';color:#f4550c;font-weight:bold;\">合并计税</span></p>");

                m_strListGZ.append(strTemp);
            }
        }

        strTemp.sprintf("<p>之前缴个税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dyjgs);
        if (dnzjqt > 0.0)
        {
            if (byjhbjs)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(原来单位的年终奖合并计税)</span></p>";
            else
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(原来单位的年终奖单独计税)</span></p>";
        }
        else
            strTemp += "</p>";

        m_strListGZ.append(strTemp);
        strTemp.sprintf("<p>现在缴个税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dMings);
        if (dOptnzj > 0.0)
        {
            if (bOpthbjs)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(现在单位的年终奖合并计税)</span></p>";
            else
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(现在单位的年终奖单独计税)</span></p>";
        }
        else if (dnzjqt > 0.0)
        {
            if (bOpthbjs)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(原来单位的年终奖合并计税)</span></p>";
            else
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(原来单位的年终奖单独计税)</span></p>";
        }

        m_strListGZ.append(strTemp);

        if (dyjgs > 0.0)
        {
            if (dMings > dyjgs)
                strTemp.sprintf("<p>个税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                            dMings-dyjgs, djjf-(dMings-dyjgs));
            else if (dMings < dyjgs)
                strTemp.sprintf("<p>个税减少：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                                "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                                dyjgs-dMings, djjf-(dMings-dyjgs));
            else
                strTemp.sprintf("<p>个税未产生变化，"
                                "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf);
        }
        else
        {
            strTemp.sprintf("<p>个税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                        "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dMings, djjf-dMings);
        }

        m_strListGZ.append(strTemp);
    }
    else if ((int(v["socialMode"])) == 1)
    {
        double dTotalsb  = v["social"];
        double dTotalgjj = v["fund"];
        double dzxfjkc   = v["special"];

        double dsb  = dTotalsb/3.5;
        double dgjj = dTotalgjj/2;

        double dzsr = 0.0;
        if ((v["extraSocial"]==1))
            dzsr = djjf;
        else
            dzsr = djjf - dsb*2.5*((int(v["months"])-1)+1) - dgjj*((int(v["months"])-1)+1);

        double dMings  = 100000000.0;
        double dOptygz = 0.0;
        double dOptnzj = 0.0;
        double dshsr   = 0.0;
        bool bOpthbjs  = false;
        double dAllCKX = 5000.0*12 + dzxfjkc*12.0 + dsb*((int(v["months"])-1)+1) + dgjj*((int(v["months"])-1)+1)
                + dTotalsb*(12-(int(v["months"])-1)-1) + dTotalgjj*(12-(int(v["months"])-1)-1);
        if (dzsr <= dAllCKX)
        {
            dMings   = 0.0;
            dOptygz  = djjf / 12.0;
            dOptnzj  = 0.0;
            dshsr    = dzsr - (dsb+dgjj)*((int(v["months"])-1)+1) ;
            bOpthbjs = true;
        }
        else
        {
            int nffyf = 12;
            double dygzTemp = dAllCKX / nffyf;
            int nygz = dygzTemp;
            if (nygz % 50 != 0)
            {
                nygz += (50-(nygz%50));
                dygzTemp = nygz;
            }

            if (dygzTemp*nffyf > dzsr)
            {
                double dgzynssde  = 0;
                double dnzjynssde = dzsr - dAllCKX;
                double dgzgs      = 0.0;
                double dnzjgs     = 0.0;
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
                dMings         = dyjOptgs;
                dOptygz        = dAllCKX / nffyf;
                dOptnzj        = dzsr - dAllCKX;
                dshsr          = dzsr - (dsb+dgjj)*((int(v["months"])-1)+1)  - dMings;
                bOpthbjs       = bhbjsTemp;
            }

            while (true)
            {
                if (dygzTemp*nffyf > dzsr)
                    break;

                double dgzynssde  = dygzTemp*nffyf - dAllCKX;
                double dnzjynssde = dzsr - dygzTemp*nffyf;
                double dgzgs      = 0.0;
                double dnzjgs     = 0.0;
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

                if (dyjOptgs < dMings)
                {
                    dMings   = dyjOptgs;
                    dOptygz  = dygzTemp;
                    dOptnzj  = dzsr-dygzTemp*nffyf;
                    dshsr    = dzsr - (dsb+dgjj)*((int(v["months"])-1)+1)  - dMings;
                    bOpthbjs = bhbjsTemp;
                }

                dygzTemp += 50.0;
            }
        }

        m_dgz_ygz  = (dzsr-dOptnzj)/12;
        m_dgz_nzj  = dOptnzj;
        m_dgz_gs   = dMings;
        m_bgz_hbjs = bOpthbjs;


        m_strListGZ.clear();

        QString strTemp, strValue;
        if (dzsr == djjf)
        {
            if (dsb>0.0 || dgjj>0.0)
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">单位额外承担社保公积金</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元，单位实际支出：</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>",
                                (dsb*2.5+dgjj)*((int(v["months"])-1)+1), dzsr+(dsb*2.5+dgjj)*((int(v["months"])-1)+1));

                m_strListGZ.append(strTemp);
            }
        }
        else
        {
            if (dsb>0.0 || dgjj>0.0)
            {
                strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">居间费有</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元用于支付单位的社保公积金，实际发工资</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">%.2f</span>"
                                "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">元</span></p>",
                                (dsb*2.5+dgjj)*((int(v["months"])-1)+1), djjf-(dsb*2.5+dgjj)*((int(v["months"])-1)+1));

                m_strListGZ.append(strTemp);
            }
        }

        if (dOptnzj == 0.0)
        {
            strTemp = "<p>居间费<strong style=\"color:#e8e810;\">全部作为工资</strong>发放，不需要拆分成工资和年终奖两部分</p>";

            m_strListGZ.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费<strong style=\"color:#e8e810;\">拆成工资</strong>(<strong style=\"color:#01c5e0;\">%.2f</strong>元)和"
                            "<strong style=\"color:#e8e810;\">年终奖</strong>(<strong style=\"color:#01c5e0;\">%.2f</strong>元)两部分", dzsr-dOptnzj, dOptnzj);
            if (bOpthbjs)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(年终奖合并计税)</span></p>";
            else
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(年终奖单独计税)</span></p>";

            m_strListGZ.append(strTemp);
        }

        strTemp.sprintf("<p>总计缴个税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dMings);

        m_strListGZ.append(strTemp);
        if (dsb>0.0 || dgjj>0.0)
        {
            if (dzsr == djjf)
                strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>",
                                (dsb+dgjj)*((int(v["months"])-1)+1));
            else
                strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>",
                                (dsb*3.5+dgjj*2)*((int(v["months"])-1)+1));

            m_strListGZ.append(strTemp);
        }
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", dshsr);
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉个税";
                    if (dsb>0.0 || dgjj>0.0)
                        strTemp += "、社保公积金)</span></p>";
                    else
                        strTemp += ")</span></p>";

        m_strListGZ.append(strTemp);
    }
    else
    {
        double dAllKCX    = 60000+v["special"]*12;
        double dygz       = 0.0;
        double dnzj       = 0.0;
        double dMings     = 0.0;
        double dTotalgzgs = 0.0;
        bool bhbjs = GetMingsGZNZJ(djjf, dAllKCX, 12, dygz, dnzj, dMings, dTotalgzgs);

        if (dnzj == 0.0)
            m_dgz_ygz = djjf / 12;
        else
            m_dgz_ygz  = (djjf-dnzj) / 12;
        m_dgz_nzj  = dnzj;
        m_dgz_gs   = dMings;
        m_bgz_hbjs = bhbjs;


        m_strListGZ.clear();

        QString strTemp;
        if (dnzj == 0.0)
        {
            strTemp = "<p>居间费<strong style=\"color:#e8e810;\">全部作为工资</strong>发放，不需要拆分成工资和年终奖两部分</p>";

            m_strListGZ.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费<strong style=\"color:#e8e810;\">拆成工资</strong>(<strong style=\"color:#01c5e0;\">%.2f</strong>元)和"
                            "<strong style=\"color:#e8e810;\">年终奖</strong>(<strong style=\"color:#01c5e0;\">%.2f</strong>元)两部分", djjf-dnzj, dnzj);
            if (bhbjs)
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(年终奖合并计税)</span></p>";
            else
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(年终奖单独计税)</span></p>";

            m_strListGZ.append(strTemp);
        }

        strTemp.sprintf("<p>总计缴个税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dMings);

        m_strListGZ.append(strTemp);
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dMings);
        strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉个税)</span></p>";

        m_strListGZ.append(strTemp);
    }






}
void CalcLWBC(double djjf){

    double dzzs        = 0.0;
    double dfjs        = 0.0;
    double dlwbcynssde = 0.0;
    double dlwyjgs     = 0.0;
    double dcb         = 0.0;
    if ((int(v["payment"])) == 0)
        GetLWBC_yjse(djjf, int(v["region"]), dlwbcynssde, dcb, dzzs, dfjs, dlwyjgs);
    else
    {
        int nSeasonCount = 4;
        int nMonth = (int(v["months"])-1)+1;
        if (nMonth <= 3)
            nSeasonCount = 1;
        else if (nMonth <= 6)
            nSeasonCount = 2;
        else if (nMonth <= 9)
            nSeasonCount = 3;
        else if (nMonth <= 12)
            nSeasonCount = 4;

        double djjfTemp = djjf / nSeasonCount;
        double dlwbcynssdeTemp = 0.0;
        double dzzsTemp        = 0.0;
        double dfjsTemp        = 0.0;
        double dlwyjgsTemp     = 0.0;
        double dcbTemp         = 0.0;
        for (int i=0; i<nSeasonCount; ++i)
        {
            GetLWBC_yjse(djjfTemp, int(v["region"]), dlwbcynssdeTemp, dcbTemp, dzzsTemp, dfjsTemp, dlwyjgsTemp);
            dlwbcynssde += dlwbcynssdeTemp;
            dzzs        += dzzsTemp;
            dfjs        += dfjsTemp;
            dlwyjgs     += dlwyjgsTemp;
            dcb         += dcbTemp;
        }
    }

    m_dlwbc_bhsje  = djjf - dzzs;
    m_dlwbc_zzs    = dzzs;
    m_dlwbc_fjs    = dfjs;
    m_dlwbc_yjgs   = dlwyjgs;
    m_dlwbc_ynssde = dlwbcynssde;

    if ((int(v["socialMode"])) == 0)
    {
        double dygzqt  = v["salary"];
        double dnzjqt  = v["bonus"];
        double dsb     = v["social"];
        double dgjj    = v["fund"];
        double dzxfjkc = v["special"];

        double dAllCKX = 60000.0 + dsb*12.0 + dgjj*12.0 + dzxfjkc*12.0;

        bool byjhbjs       = false;
        double dyjgs       = 0.0;
        double dgzyjgs     = 0.0;
        double dnzjyjgs    = 0.0;
        double dgzyjynssde = dygzqt*12 - dAllCKX;
        double dhbgs       = 0.0;

        byjhbjs = GetGZOptgs(dgzyjynssde, dnzjqt, dgzyjgs, dnzjyjgs, dhbgs, dyjgs);

        bool bOpthbjs     = false;
        double dgzynssde  = dygzqt*12.0+dlwbcynssde - dAllCKX;
        double dgzgs      = 0.0;
        double dnzjgs     = 0.0;
        dhbgs             = 0.0;
        double dOptgs     = 0.0;
        bOpthbjs = GetGZOptgs(dgzynssde, dnzjqt, dgzgs, dnzjgs, dhbgs, dOptgs);
        m_blwbc_hbjs = bOpthbjs;
        m_dlwbc_gs   = dOptgs;

        double dshsr = dygzqt*12.0+dnzjqt+djjf-dzzs-dfjs-dOptgs-(dsb+dgjj)*12;


        m_strListLWBC.clear();

        QString strTemp, strValue;
        if (dzzs==0.0f && dlwyjgs==0.0f)
        {
            strTemp.sprintf("<p>居间费<strong style=\"color:#e8e810;\">无需</strong>缴纳任何税费</p>");

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">0.00</strong> 元，居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf);

            m_strListLWBC.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>缴增值税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，附加税:"
                            "<strong style=\"color:#01c5e0;\">%.2f</strong>元，预缴个税:"
                            "<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dzzs, dfjs, dlwyjgs);

            m_strListLWBC.append(strTemp);

            strTemp.sprintf("<p>之前缴个税：<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dyjgs);

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>现在缴税：<strong style=\"color:#e8e810;\">%.2f</strong>元", dOptgs+dzzs+dfjs);
            if (dnzjqt > 0.0)
            {
                if (bOpthbjs)
                    strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+个税汇算清缴，年终奖合并计税)</span></p>";
                else
                    strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+个税汇算清缴，年终奖单独计税)</span></p>";
            }
            else
                strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(增值税+附加税+个税汇算清缴)</span></p>";

            m_strListLWBC.append(strTemp);

            if (dyjgs > 0.0)
            {
                if (dOptgs+dzzs+dfjs > dyjgs)
                    strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                                "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                                dOptgs+dzzs+dfjs-dyjgs, djjf-(dOptgs+dzzs+dfjs-dyjgs));
                else if (dOptgs+dzzs+dfjs < dyjgs)
                    strTemp.sprintf("<p>缴税减少：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                                    "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>",
                                    dyjgs-(dOptgs+dzzs+dfjs), djjf-((dOptgs+dzzs+dfjs)-dyjgs));
                else
                    strTemp.sprintf("<p>缴税未产生变化，"
                                    "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf);
            }
            else
            {
                strTemp.sprintf("<p>缴税增加：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                            "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzzs+dfjs+dOptgs, djjf-(dOptgs+dzzs+dfjs));
            }

            m_strListLWBC.append(strTemp);
        }
    }
    else if ((int(v["socialMode"])) == 1)
    {
        double dsb     = v["social"];
        double dgjj    = v["fund"];
        double dzxfjkc = v["special"];
        double dAllCKX = 60000.0 + dsb*12.0 + dgjj*12.0 + dzxfjkc*12.0;

        double dgzynssde = dlwbcynssde - dAllCKX;
        double dgzgs     = GetGZGS(dgzynssde);

        m_blwbc_hbjs = true;
        m_dlwbc_gs   = dgzgs;


        m_strListLWBC.clear();

        QString strTemp, strValue;
        if (dzzs==0.0f && dlwyjgs==0.0f)
        {
            strTemp.sprintf("<p>居间费<strong style=\"color:#e8e810;\">无需</strong>缴纳任何税费</p>");

            m_strListLWBC.append(strTemp);
            if (dsb>0.0 || dgjj>0.0)
            {
                strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (dsb+dgjj)*((int(v["months"])-1)+1));

                m_strListLWBC.append(strTemp);
            }
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf-(dsb+dgjj)*((int(v["months"])-1)+1));

            m_strListLWBC.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>缴增值税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，附加税:"
                            "<strong style=\"color:#01c5e0;\">%.2f</strong>元，预缴个税:"
                            "<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dzzs, dfjs, dlwyjgs);

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>最终汇算清缴缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dgzgs);

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgzgs);

            m_strListLWBC.append(strTemp);
            if (dsb>0.0 || dgjj>0.0)
            {
                strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (dsb+dgjj)*((int(v["months"])-1)+1));

                m_strListLWBC.append(strTemp);
            }
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgzgs-(dsb+dgjj)*((int(v["months"])-1)+1));
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税";
            if (dsb>0.0 || dgjj>0.0)
                strTemp += "、社保公积金)</span></p>";
            else
                strTemp += ")</span></p>";

            m_strListLWBC.append(strTemp);
        }
    }
    else
    {
        double dzxfjkc = v["special"];
        double dAllCKX = 60000.0 + dzxfjkc*12.0;

        double dgzynssde = dlwbcynssde - dAllCKX;
        double dgzgs     = GetGZGS(dgzynssde);

        m_blwbc_hbjs = true;
        m_dlwbc_gs   = dgzgs;


        m_strListLWBC.clear();

        QString strTemp, strValue;
        if (dzzs==0.0f && dlwyjgs==0.0f)
        {
            strTemp.sprintf("<p>居间费<strong style=\"color:#e8e810;\">无需</strong>缴纳任何税费</p>");

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf);

            m_strListLWBC.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>缴增值税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，附加税:"
                            "<strong style=\"color:#01c5e0;\">%.2f</strong>元，预缴个税:"
                            "<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dzzs, dfjs, dlwyjgs);

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>最终汇算清缴缴个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元</p>", dgzgs);

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgzgs);

            m_strListLWBC.append(strTemp);
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgzgs);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税)</span></p>";

            m_strListLWBC.append(strTemp);
        }
    }






}
void CalcHDGTH(double djjf){

    if (false || v["assessedRate"]==0.0)
        ;

    double dsb  = v["social"];
    double dgjj = v["fund"];
    double dzzs = 0.0;
    double dfjs = 0.0;
    double dgs  = 0.0;

    int nSeasonCount = 4;
    int nMonth = (int(v["months"])-1)+1;
    if (nMonth <= 3)
        nSeasonCount = 1;
    else if (nMonth <= 6)
        nSeasonCount = 2;
    else if (nMonth <= 9)
        nSeasonCount = 3;
    else
        nSeasonCount = 4;
    if ((int(v["payment"])) == 0)
    {
        if (djjf/1.01 >= 300000.0)
            dzzs = djjf / 1.01 * 0.01;
    }
    else
    {
        if (djjf/1.01 >= nSeasonCount*300000)
            dzzs = (djjf/1.01-(nSeasonCount-1)*300000)  * 0.01;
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

    m_dxgm_zzs = dzzs;
    m_dxgm_fjs = dfjs;

    int nDecMonth = 3;
    if ((int(v["payment"])) == 1)
        nDecMonth = nSeasonCount*3;
    if (djjf-dzzs > v["exemptAmount"]*nDecMonth)
        dgs = (djjf-dzzs-v["exemptAmount"]*nDecMonth) * (v["assessedRate"]/100.0) * g_dGTH_YHBL;
    if (djjf-dzzs-v["exemptAmount"]*nDecMonth > 2000000.0)
        dgs += (djjf-dzzs-v["exemptAmount"]*nDecMonth-2000000.0) * (v["assessedRate"]/100.0) * g_dGTH_YHBL;

    m_dhdgth_gs = dgs;


    m_strListHD.clear();

    QString strTemp, strValue;
    strTemp.sprintf("<p>缴增值税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，附加税:"
                    "<strong style=\"color:#01c5e0;\">%.2f</strong>元，个税:"
                    "<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dzzs, dfjs, dgs);

    m_strListHD.append(strTemp);
    if ((int(v["socialMode"])) == 0)
    {
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">成立个体户，对原来工资个税</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无影响</span></p>");

        m_strListHD.append(strTemp);
    }
    if ((int(v["socialMode"])) == 0)
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                        "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs, djjf-dzzs-dfjs-dgs);

        m_strListHD.append(strTemp);
    }
    else if ((int(v["socialMode"])) == 2)
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);

        m_strListHD.append(strTemp);
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf-dzzs-dfjs-dgs);

        m_strListHD.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);

        m_strListHD.append(strTemp);
        if (dsb>0.0 || dgjj>0.0)
        {
            strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (dsb+dgjj)*nMonth);

            m_strListHD.append(strTemp);
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgs-(dsb+dgjj)*nMonth);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税、社保公积金)</span></p>";

            m_strListHD.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgs);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税)</span></p>";

            m_strListHD.append(strTemp);
        }
    }

    if (djjf >= 5000000.0)
    {
        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">年收入达500万，原则上不能使用个体户，而应该注册一般人公司</span></p>";

        m_strListHD.append(strTemp);
    }
    else if (djjf >= 500000)
    {
        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">年收入达50万，需注意业务真实性防止被查，以及转查账征收的风险</span></p>";

        m_strListHD.append(strTemp);
    }





}
void CalcCZGTH(double djjf){

    double dsb  = v["social"];
    double dgjj = v["fund"];
    double dkcx = v["special"];
    double dzzs = 0.0;
    double dfjs = 0.0;
    double dgs  = 0.0;

    int nSeasonCount = 4;
    int nMonth = (int(v["months"])-1)+1;
    if (nMonth <= 3)
        nSeasonCount = 1;
    else if (nMonth <= 6)
        nSeasonCount = 2;
    else if (nMonth <= 9)
        nSeasonCount = 3;
    else
        nSeasonCount = 4;
    if ((int(v["payment"])) == 0)
    {
        if (djjf/1.01 >= 300000.0)
            dzzs = djjf / 1.01 * 0.01;
    }
    else
    {
        if (djjf/1.01 >= nSeasonCount*300000)
            dzzs = (djjf/1.01-(nSeasonCount-1)*300000)  * 0.01;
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

    double dynssde = djjf-dzzs-dfjs-v["cost"];
    if ((int(v["socialMode"])) == 1)
        dynssde -= (60000.0+dsb*12.0+dgjj*12.0+dkcx*12.0);
    else if ((int(v["socialMode"])) == 2)
        dynssde -= (60000.0+dkcx*12.0);
    dgs = GetCZGTH_GS(dynssde);
    m_dczgth_gs = dgs;


    m_strListCZ.clear();

    QString strTemp, strValue;
    strTemp.sprintf("<p>缴增值税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，附加税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，"
                    "个税:<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dzzs, dfjs, dgs);

    m_strListCZ.append(strTemp);
    if ((int(v["socialMode"])) == 0)
    {
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">成立个体户，对原来工资个税</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无影响</span></p>");

        m_strListCZ.append(strTemp);
    }
    if ((int(v["socialMode"])) == 0)
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                        "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs, djjf-dzzs-dfjs-dgs-v["cost"]);

        m_strListCZ.append(strTemp);
    }
    else if ((int(v["socialMode"])) == 2)
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);

        m_strListCZ.append(strTemp);
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf-dzzs-dfjs-dgs-v["cost"]);

        m_strListCZ.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);

        m_strListCZ.append(strTemp);
        if (dsb>0.0 || dgjj>0.0)
        {
            strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (dsb+dgjj)*nMonth);

            m_strListCZ.append(strTemp);
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgs-(dsb+dgjj)*nMonth-v["cost"]);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税、社保公积金)</span></p>";

            m_strListCZ.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费到手："
                            "<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgs-v["cost"]);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税)</span></p>";

            m_strListCZ.append(strTemp);
        }
    }

    if (djjf >= 5000000)
    {
        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">年收入达500万，原则上不能使用个体户，而应该注册一般人公司</span></p>";

        m_strListCZ.append(strTemp);
    }
    else if (djjf >= 1200000.0)
    {
        strTemp = "<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#e8e810;\">年收入达120万，需注意业务真实性防止被查</span></p>";

        m_strListCZ.append(strTemp);
    }





}
void CalcGDHH(double djjf){

    double dsb  = v["social"];
    double dgjj = v["fund"];
    double dkcx = v["special"];
    double dzzs = 0.0;
    double dfjs = 0.0;
    double dgs  = 0.0;

    int nSeasonCount = 4;
    int nMonth = (int(v["months"])-1)+1;
    if (nMonth <= 3)
        nSeasonCount = 1;
    else if (nMonth <= 6)
        nSeasonCount = 2;
    else if (nMonth <= 9)
        nSeasonCount = 3;
    else
        nSeasonCount = 4;
    if ((int(v["payment"])) == 0)
    {
        if (djjf/1.01 >= 300000.0)
            dzzs = djjf / 1.01 * 0.01;
    }
    else
    {
        if (djjf/1.01 >= nSeasonCount*300000)
            dzzs = (djjf/1.01-(nSeasonCount-1)*300000)  * 0.01;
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

    double dynssde = djjf-dzzs-dfjs-v["partnershipCost"];
    if ((int(v["socialMode"])) == 1)
        dynssde -= (60000.0+dsb*12.0+dgjj*12.0+dkcx*12.0);
    else if ((int(v["socialMode"])) == 2)
        dynssde -= (60000.0+dkcx*12.0);
    if (dynssde > 0.0)
    {
        if (dynssde <= 30000.0)
            dgs = dynssde*0.05;
        else if (dynssde <= 90000.0)
            dgs = (dynssde*0.1-1500.0);
        else if (dynssde <= 300000.0)
            dgs = (dynssde*0.2-10500.0);
        else if (dynssde <= 500000.0)
            dgs = (dynssde*0.3-40500.0);
        else
            dgs = (dynssde*0.35-65500.0);
    }

    m_dgdhh_gs = dgs;


    m_strListGDHH.clear();

    QString strTemp, strValue;
    strTemp.sprintf("<p>缴增值税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，附加税:<strong style=\"color:#01c5e0;\">%.2f</strong>元，"
                    "个税:<strong style=\"color:#e8e810;\">%.2f</strong>元</p>", dzzs, dfjs, dgs);

    m_strListGDHH.append(strTemp);
    if ((int(v["socialMode"])) == 0)
    {
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">成立个人独资/合伙企业，对原来工资个税</span>"
                        "<span style=\"font-size:15px;font-family:'微软雅黑';color:#e8e810;font-weight:bold;\">无影响</span></p>");

        m_strListGDHH.append(strTemp);
    }
    if ((int(v["socialMode"])) == 0)
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元，"
                        "居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs, djjf-dzzs-dfjs-dgs-v["partnershipCost"]);

        m_strListGDHH.append(strTemp);
    }
    else if ((int(v["socialMode"])) == 2)
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);

        m_strListGDHH.append(strTemp);
        strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", djjf-dzzs-dfjs-dgs-v["partnershipCost"]);

        m_strListGDHH.append(strTemp);
    }
    else
    {
        strTemp.sprintf("<p>整体缴税：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", dzzs+dfjs+dgs);

        m_strListGDHH.append(strTemp);
        if (dsb>0.0 || dgjj>0.0)
        {
            strTemp.sprintf("<p>接收居间费期间，个人交社保公积金：<strong style=\"color:#f4550c;\">%.2f</strong> 元</p>", (dsb+dgjj)*nMonth);

            m_strListGDHH.append(strTemp);
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgs-(dsb+dgjj)*nMonth-v["partnershipCost"]);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税、社保公积金)</span></p>";

            m_strListGDHH.append(strTemp);
        }
        else
        {
            strTemp.sprintf("<p>居间费到手：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元", djjf-dzzs-dfjs-dgs-v["partnershipCost"]);
            strTemp += "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉增值税、附加税、个税)</span></p>";

            m_strListGDHH.append(strTemp);
        }
    }








}
void Calculate(){

    double djjf = v["gross"];
    if (djjf == 0.0)
    {
        error = QString::fromUtf8("请输入居间费金额");
        return;
    }

    double dlbgz = v["bossSalary"];
    if (dlbgz > djjf)
    {
        error = QString::fromUtf8("有限公司模式中，老板工资超过了居间费");
        return;
    }

    double dygzqt  = v["salary"];
    double dnzjqt  = v["bonus"];
    double dsb     = v["social"];
    double dgjj    = v["fund"];
    double dzxfjkc = v["special"];
    if ((int(v["socialMode"])) == 0)
    {
        if (dygzqt < dsb+dgjj)
        {
            error = QString::fromUtf8("个人在其他单位上班的月工资，不足以支付个人每月承担的社保公积金费用");
            return;
        }

        if (dygzqt==0.0 && dnzjqt==0.0)
        {
            error = QString::fromUtf8("个人在其他单位上班，月工资和年终奖，请至少输入一个值");
            return;
        }
    }
    else if ((int(v["socialMode"])) == 1)
    {
        if (djjf < (dsb+dgjj)*((int(v["months"])-1)+1))
        {
            error = QString::fromUtf8("以前交灵活就业社保，\n"
                                               "现在入职成为员工或者注册有限公司，\n"
                                               "灵活就业社保需转变为职工社保，\n"
                                               "但是居间费不足以支付社保公积金费用");
            return;
        }
    }













    m_djjf       = djjf;
    m_nfjsmode   = int(v["region"]);
    m_nsbgjjmode = (int(v["socialMode"]));
    m_nzfms      = (int(v["payment"]));
    m_nmonth     = (int(v["months"])-1)+1;
    m_dygzqt     = dygzqt;
    m_dnzjqt     = dnzjqt;
    m_dsb        = dsb;
    m_dgjj       = dgjj;
    m_dzxfjkc    = dzxfjkc;
    m_bewsbgjj   = (v["extraSocial"]==1);
    m_dhdsl      = v["assessedRate"];
    m_dmsed      = v["exemptAmount"];
    m_dczgth_cb  = v["cost"];
    m_dgdhh_cb   = v["partnershipCost"];
    m_dyxgs_cb   = v["companyCost"];
    m_dyxgs_lbgz = v["bossSalary"];





    worker.SetJJF_YXGS_Info(djjf,
                                                (int(v["socialMode"])),
                                                int(v["region"]),
                                                (int(v["payment"])),
                                                (int(v["months"])-1)+1,
                                                v["companyCost"],
                                                v["bossSalary"],
                                                v["salary"],
                                                v["bonus"],
                                                v["social"],
                                                v["fund"],
                                                v["special"]);

        worker.NotUseThread();
        worker.run();
        CalcGZ(djjf);
        CalcLWBC(djjf);
        CalcHDGTH(djjf);
        CalcCZGTH(djjf);
        CalcGDHH(djjf);

        m_strListYXGS.clear();
        worker.GetResult(m_strListYXGS);












        m_byxgs_hbjs = worker.m_byxgs_hbjs;
        m_dyxgs_zzs  = worker.m_dyxgs_zzs;
        m_dyxgs_fjs  = worker.m_dyxgs_fjs;
        m_dyxgs_ygz  = worker.m_dyxgs_ygz;
        m_dyxgs_nzj  = worker.m_dyxgs_nzj;







}
#include "intermediaryreport.inc"
void Report(QStringList& out) {
    vector<QString> content;
    bool showSalary=false,showBonus=false;
    content.push_back(QStringLiteral("<title>6种模式取得居间费 ")+GetCutZeroDouble(m_djjf)+QStringLiteral("元 税负分析报告"));
    content.push_back("<pbegin>");
    ReportOld(content,showSalary,showBonus);
    ReportGZ(content,showSalary,showBonus);
    ReportLWBC(content,showSalary,showBonus);
    ReportHDGTH(content);ReportCZGTH(content);ReportGDHH(content);ReportYXGS(content);
    for(const QString& part:content)out.append(part);
}
void Output(QStringList& out){out.append(QString::fromUtf8("<h3>工资奖金</h3>"));out.append(m_strListGZ);out.append(QString::fromUtf8("<h3>劳务报酬</h3>"));out.append(m_strListLWBC);out.append(QString::fromUtf8("<h3>核定个体户</h3>"));out.append(m_strListHD);out.append(QString::fromUtf8("<h3>查账个体户</h3>"));out.append(m_strListCZ);out.append(QString::fromUtf8("<h3>个独及合伙企业</h3>"));out.append(m_strListGDHH);out.append(QString::fromUtf8("<h3>有限公司</h3>"));out.append(m_strListYXGS);}
};
void Intermediary(const QMap<QString,double>& v,QStringList& out,QString& error,QStringList* reportParts){
    if(reportParts)reportParts->clear();
    IntermediaryCalculation calculation(v,error);calculation.Calculate();
    if(error.isEmpty()) {
        calculation.Output(out);
        if(reportParts)calculation.Report(*reportParts);
    }
}
class BossIncomeCalculation {public:const QMap<QString,double>& v;QString& error;BossWorker worker;
QStringList m_strListYXGS;
BossIncomeCalculation(const QMap<QString,double>& values,QString& e):v(values),error(e){}
void Calculate(){

    double dlr = v["profit"];
    if (dlr == 0.0f)
    {
        error = QString::fromUtf8("请先预估公司一年的利润");
        return;
    }

    double dsb     = v["social"];
    double dgjj    = v["fund"];
    double dzxfjkc = v["special"];
    if (dlr < (dsb*3.5f+dgjj*2.0f)*12.0f)
    {
        error = QString::fromUtf8("预估的利润，还不足以支付全年的社保公积金费用");
        return;
    }

    int nrs   = int(v["people"]);
    int nqysx = 0;
    if ((v["incomeRate"]==5))
        nqysx = 0;
    else if ((v["incomeRate"]==15))
        nqysx = 1;
    else
        nqysx = 2;


    worker.SetInfo(dlr, dsb, dgjj, dzxfjkc, nrs, nqysx);

        worker.NotUseThread();
        worker.run();

        m_strListYXGS.clear();
        worker.GetResult(m_strListYXGS);





}
void Output(QStringList& out){out=m_strListYXGS;}
};
void BossIncome(const QMap<QString,double>& v,QStringList& out,QString& error){BossIncomeCalculation calculation(v,error);calculation.Calculate();if(error.isEmpty())calculation.Output(out);}
}
