// Recovered calculation bodies from the supplied calculator archive.
// func.cpp SHA-256: 392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e
// Changes: namespace isolation; explicit surcharge parameter; fixed individual-business 50% factor.
// Characterized before extraction: tests/smart-tax/oracle.json. No UI/account/parser dependencies.
#include "historicaltaxcalculations.h"
#include <QString>

namespace HistoricalTaxCalculations {
const double g_dGTH_YHBL = 0.5;

double GetGZGS(double dgzynssde)
{
    double dgzgs = 0.0;
    if (dgzynssde>=0.0 && dgzynssde<=36000.0)
        dgzgs = dgzynssde * 0.03;
    else if (dgzynssde>36000.0 && dgzynssde<=144000.0)
        dgzgs = dgzynssde * 0.1 - 2520.0;
    else if (dgzynssde>144000.0 && dgzynssde<=300000.0)
        dgzgs = dgzynssde * 0.2 - 16920.0;
    else if (dgzynssde>300000.0 && dgzynssde<=420000.0)
        dgzgs = dgzynssde * 0.25 - 31920.0;
    else if (dgzynssde>420000.0 && dgzynssde<=660000.0)
        dgzgs = dgzynssde * 0.3 - 52920.0;
    else if (dgzynssde>660000.0 && dgzynssde<=960000.0)
        dgzgs = dgzynssde * 0.35 - 85920.0;
    else if (dgzynssde > 960000.0)
        dgzgs = dgzynssde * 0.45 - 181920.0;

    return dgzgs;
}

double GetNZJGS(double dnzjynssde)
{
    double dnzjgs = 0.0;
    if (dnzjynssde>=0.0 && dnzjynssde<=36000.0)
        dnzjgs = dnzjynssde * 0.03;
    else if (dnzjynssde>36000.0 && dnzjynssde<=144000.0)
        dnzjgs = dnzjynssde * 0.1 - 2520.0/12.0;
    else if (dnzjynssde>144000.0 && dnzjynssde<=300000.0)
        dnzjgs = dnzjynssde * 0.2 - 16920.0/12.0;
    else if (dnzjynssde>300000.0 && dnzjynssde<=420000.0)
        dnzjgs = dnzjynssde * 0.25 - 31920.0/12.0;
    else if (dnzjynssde>420000.0 && dnzjynssde<=660000.0)
        dnzjgs = dnzjynssde * 0.3 - 52920.0/12.0;
    else if (dnzjynssde>660000.0 && dnzjynssde<=960000.0)
        dnzjgs = dnzjynssde * 0.35 - 85920.0/12.0;
    else if (dnzjynssde > 960000.0)
        dnzjgs = dnzjynssde * 0.45 - 181920.0/12.0;
    return dnzjgs;
}

bool GetGZOptgs(double dgzynssde, double dnzjynssde, double &dgzgs, double &dnzjgs, double &dhbgs, double& dyjOptgs, bool bOnlyddjs/*=false*/)
{
    dgzgs  = GetGZGS(dgzynssde);
    dnzjgs = GetNZJGS(dnzjynssde);

    if (bOnlyddjs)
    {
        dhbgs    = dgzgs + dnzjgs;
        dyjOptgs = dhbgs;
        return false;
    }
    else
    {
        // 合并计税看一下
        dhbgs = GetGZGS(dgzynssde+dnzjynssde);

        bool bhbjs = false;

        QString strhbgs, strddgs;
        strhbgs.sprintf("%.2f", dhbgs);
        strddgs.sprintf("%.2f", dgzgs+dnzjgs);
        if (strhbgs == strddgs)
        {
            dyjOptgs = dgzgs + dnzjgs;
            bhbjs    = true;
        }
        else
        {
            if (dhbgs < dgzgs+dnzjgs)
            {
                dyjOptgs = dhbgs;
                bhbjs    = true;
            }
            else
            {
                dyjOptgs = dgzgs + dnzjgs;
                bhbjs    = false;
            }
        }

        return bhbjs;
    }
}

bool GetMingsGZNZJ(double dzsr, double dAllCKX, int nffyf, double &dygz, double &dnzj, double &dMings, double& dTotalgzgs)
{
    if (dzsr <= dAllCKX)
    {
        dygz = dzsr / nffyf;
        int nygz = dygz;
        if (nygz % 50 != 0) // 往50取整
        {
            nygz += (50-(nygz%50));
            dygz = nygz;
        }

        dnzj       = 0.0;
        dMings     = 0.0;
        dTotalgzgs = 0.0;
        return true;
    }
    else
    {
        double dygzTemp = dAllCKX / nffyf; // 从最低的月工资开始递增，寻求最优的工资和个税组合，这里的月工资起步是能涵盖住每个月的社保和公积金的
        int nygz = dygzTemp;
        if (nygz % 50 != 0) // 往50取整
        {
            nygz += (50-(nygz%50));
            dygzTemp = nygz;
        }
        if (dygzTemp == 0.0)
            dygzTemp = 50.0;

        double dOptygz = 0.0;          // 最优的月工资
        dMings         = 1000000000.0; // 最少的个税，先设置为1个亿
        bool bhbjs     = false;

        if (dygzTemp*nffyf > dzsr)    // 一开始就不可能进入循环
        {
            double dgzynssde  = 0;
            double dnzjynssde = dzsr - dAllCKX;    // 年终奖应纳税所得额，这里也不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            bhbjs          = bhbjsTemp;
            dMings         = dyjOptgs;
            dOptygz        = dAllCKX / nffyf;
            dTotalgzgs     = 0.0;
        }

        while (true)
        {
            if (dygzTemp*nffyf > dzsr)
                break;

            double dgzynssde  = dygzTemp*nffyf - dAllCKX; // 工资部分应纳税所得额，这里不会出现负数
            double dnzjynssde = dzsr - dygzTemp*nffyf;    // 年终奖应纳税所得额，这里也不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

            if (dyjOptgs < dMings)
            {
                dMings     = dyjOptgs;
                dOptygz    = dygzTemp;
                bhbjs      = bhbjsTemp;
                dTotalgzgs = dgzgs;
            }

            dygzTemp += 50.0; // 月工资每次按50递增
        }

        dygz = dOptygz;
        dnzj = dzsr - dygz*nffyf;

        return bhbjs;
    }
}

double GetCZGTH_GS(double dlr)
{
    double dgs = 0.0;
    if (dlr > 0.0)
    {
        if (dlr <= 30000.0)
            dgs = dlr*0.05*g_dGTH_YHBL; // 减半征收
        else if (dlr <= 90000.0)
            dgs = (dlr*0.1-1500.0)*g_dGTH_YHBL;
        else if (dlr <= 300000.0)
            dgs = (dlr*0.2-10500.0)*g_dGTH_YHBL;
        else if (dlr <= 500000.0)
            dgs = (dlr*0.3-40500.0)*g_dGTH_YHBL;
        else if (dlr <= 2000000)
            dgs = (dlr*0.35-65500.0)*g_dGTH_YHBL;
        else
            dgs = (dlr*0.35-65500.0) - (2000000*0.35-65500)*g_dGTH_YHBL;
    }
    return dgs;
}

int GetLWBC_yjse(double dlwbc, int nfjsdq, double &dynssde, double& dcb, double &dzzs, double &dfjs, double &dyjgs, double surchargeFactor)
{
    dzzs    = 0.0;
    dfjs    = 0.0;
    dyjgs   = 0.0;
    dynssde = 0.0;
    dcb     = 800.0;

    int nyjsl = 0;
    if (dlwbc >= 1010.0) // 附加税中，包含有城市维护建设税(市区7%/县城、镇5%/其他地区1%)、教育费附加3%、地方教育附加2%；从26年开始，增值税的起征点为1000元，陶良升于2026-02-18修改
    {
        dzzs = dlwbc / 1.01*0.01;
        if (dlwbc-dzzs > 100000.0f) // 单次大于10万，附加税才全部交，否则就只交城市维护建设税
        {
            switch (nfjsdq)
            {
            case 0:
                dfjs = dzzs * 0.12 * surchargeFactor;
                break;
            case 1:
                dfjs = dzzs * 0.1 * surchargeFactor;
                break;
            case 2:
                dfjs = dzzs * 0.06 * surchargeFactor;
                break;
            }
        }
        else
        {
            switch (nfjsdq)
            {
            case 0:
                dfjs = dzzs * 0.07 * surchargeFactor;
                break;
            case 1:
                dfjs = dzzs * 0.05 * surchargeFactor;
                break;
            case 2:
                dfjs = dzzs * 0.01 * surchargeFactor;
                break;
            }
        }

        if (dlwbc-dzzs <= 4000.0)
            dcb = 800.0;
        else
            dcb = (dlwbc-dzzs) * 0.2;

        dynssde = dlwbc-dzzs-dcb-dfjs;
        if (dynssde < 0.0)
            dynssde = 0.0;

        // 计算劳务报酬预缴个税
        if (dynssde <= 0.0)
            dyjgs = 0.0;
        else if (dynssde <= 20000.0)
        {
            dyjgs = dynssde * 0.2;
            nyjsl = 20;
        }
        else if (dynssde <= 50000.0)
        {
            dyjgs = dynssde * 0.3 - 2000.0;
            nyjsl = 30;
        }
        else
        {
            dyjgs = dynssde * 0.4 - 7000.0;
            nyjsl = 40;
        }
    }
    else if (dlwbc > 800.0f) // 从26年起，超过800不到1000元，没有增值税但有个税，陶良升于2026-02-18修改
    {
        dcb     = 800.0f;
        dynssde = dlwbc - dcb;
        dyjgs   = dynssde * 0.2;
        //qDebug() << "劳务报酬预缴个税：" << dyjgs;
        nyjsl   = 20;
    }

    return nyjsl;
}

void GetGZSL_KCS(double dgzynssde, int &nsl, int &nkcs)
{
    if (dgzynssde <= 36000)
    {
        nsl  = 3;
        nkcs = 0;
    }
    else if (dgzynssde <= 144000)
    {
        nsl  = 10;
        nkcs = 2520;
    }
    else if (dgzynssde <= 300000)
    {
        nsl  = 20;
        nkcs = 16920;
    }
    else if (dgzynssde <= 420000)
    {
        nsl  = 25;
        nkcs = 31920;
    }
    else if (dgzynssde <= 660000)
    {
        nsl  = 30;
        nkcs = 52920;
    }
    else if (dgzynssde <= 960000)
    {
        nsl  = 35;
        nkcs = 85920;
    }
    else
    {
        nsl  = 45;
        nkcs = 181920;
    }
}

void GetNZJSL_KCS(double dnzj, int &nsl, int &nkcs)
{
    if (dnzj <= 36000)
    {
        nsl  = 3;
        nkcs = 0;
    }
    else if (dnzj <= 144000)
    {
        nsl  = 10;
        nkcs = 210;
    }
    else if (dnzj <= 300000)
    {
        nsl  = 20;
        nkcs = 1410;
    }
    else if (dnzj <= 420000)
    {
        nsl  = 25;
        nkcs = 2660;
    }
    else if (dnzj <= 660000)
    {
        nsl  = 30;
        nkcs = 4410;
    }
    else if (dnzj <= 960000)
    {
        nsl  = 35;
        nkcs = 7160;
    }
    else
    {
        nsl  = 45;
        nkcs = 15160;
    }
}

void GetLWBCSL_KCS(double dlwbcynssde, int &nsl, int &nkcs)
{
    if (dlwbcynssde <= 20000)
    {
        nsl  = 20;
        nkcs = 0;
    }
    else if (dlwbcynssde <= 50000)
    {
        nsl  = 30;
        nkcs = 2000;
    }
    else
    {
        nsl  = 40;
        nkcs = 7000;
    }
}

void GetGTHSL_KCS(double dlr, int &nsl, int &nkcs)
{
    if (dlr <= 30000)
    {
        nsl  = 5;
        nkcs = 0;
    }
    else if (dlr <= 90000)
    {
        nsl  = 10;
        nkcs = 1500;
    }
    else if (dlr <= 300000)
    {
        nsl  = 20;
        nkcs = 10500;
    }
    else if (dlr <= 500000)
    {
        nsl  = 30;
        nkcs = 40500;
    }
    else
    {
        nsl  = 35;
        nkcs = 65500;
    }
}
}
