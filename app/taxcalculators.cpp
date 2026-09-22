// Tax calculation module extracted from func.cpp / the characterized application adapter.
// Original func.cpp SHA256: 392a2d8db994e2be7e308ebb7d4c041a569e39d130267a90d3acfb03662e140e
// Arithmetic, branches, QString two-decimal comparison and historical descriptions are preserved.
// Default concession factors remain 0.5, as in the existing application adapter.
#include "taxcalculators.h"
#include <QString>
#if defined(__GNUC__)
#pragma GCC optimize ("float-store")
#endif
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

int GetYBNSR_ZZSSL(QString strHY, QString& strMS)
{
    int nsl = 0;
    if (strHY == "畜牧业")
    {
        strMS = "一般纳税人销售非自产的畜牧初级产品，适用9%的增值税税率，如一般纳税人的商贸企业从养殖户手中收购生猪后直接销售，适用9%的税率";
        nsl   = 9;
    }
    else if (strHY == "种植业")
    {
        strMS = "一般纳税人销售非自产的初级农产品，适用9%的增值税税率，如一般纳税人的商贸企业从种植户手中收购水果后直接销售，适用9%的税率";
        nsl   = 9;
    }
    else if (strHY == "水产养殖")
    {
        strMS = "一般纳税人在流通环节销售水产品，适用9%的增值税税率";
        nsl   = 9;
    }
    else if (strHY == "动物医学")
    {
        strMS = "一般纳税人从事动物医学的技术研发、技术转让，增值税税率为6%；提供动物疾病预防、诊断、治疗和动物绝育手术等动物诊疗服务免征增值税；"
                "如果是销售动物药品和医疗器械，请选择“医药及医疗器械制造”这个行业；“动物医学”的增值税税率，这里以6%为准";
        nsl   = 6;
    }
    else if (strHY == "农产品质量检测")
    {
        strMS = "一般纳税人从事农产品质量检测服务，适用的增值税税率是 6%";
        nsl   = 6;
    }
    else if (strHY=="专用设备制造" || strHY=="专用机械制造" || strHY=="造纸及纸制品业" || strHY=="塑料制品业" || strHY=="化学原料制造"
             || strHY=="通用设备制造" || strHY=="电子设备制造" || strHY=="饮料制造" || strHY=="食品制造" || strHY=="农副食品加工"
             || strHY=="木材加工" || strHY=="木/竹/藤/棕/草制品业" || strHY=="工艺品制造" || strHY=="家具制造" || strHY=="建筑材料制造"
             || strHY=="纺织业" || strHY=="金属制品业" || strHY=="非金属矿物制品" || strHY=="废旧材料加工" || strHY=="医药及医疗器械制造"
             || strHY=="电气机械制造" || strHY=="电力、热力生产供应" || strHY=="其他制造业")
    {
        strMS = strHY + "属于制造业，一般纳税人从事制造业的，增值税税率一般为13%；销售自产的农产品适用9%税率；出口货物一般适用0税率；这里将以13%为准";
        nsl   = 13;
    }
    else if (strHY=="技术服务" || strHY=="计算机服务" || strHY=="咨询服务" || strHY=="商务服务")
    {
        strMS = strHY + "属于现代服务，一般纳税人从事现代服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY=="批发业" || strHY=="零售业")
    {
        strMS = "一般纳税人从事批发零售的，增值税税率13%";
        nsl   = 13;
    }
    else if (strHY == "农林牧渔服务业")
    {
        strMS = "一般纳税人从事农、林、牧、渔服务业的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY == "居民生活服务")
    {
        strMS = "一般纳税人从事居民生活服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY == "道路运输")
    {
        strMS = "一般纳税人从事道路运输服务的，增值税税率9%";
        nsl   = 9;
    }
    else if (strHY == "物业服务")
    {
        strMS = "一般纳税人从事物业服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY=="房屋建筑" || strHY=="土木工程" || strHY=="建筑安装")
    {
        strMS = "一般纳税人提供" + strHY + "服务的，增值税税率9%";
        nsl   = 9;
    }
    else if (strHY == "室内设计")
    {
        strMS = "一般纳税人提供室内设计服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY == "动产租赁")
    {
        strMS = "一般纳税人出租动产的，如机械设备、汽车等，增值税税率13%";
        nsl   = 13;
    }
    else if (strHY == "不动产租赁")
    {
        strMS = "一般纳税人出租不动产的，如写字楼、商铺等，增值税税率9%";
        nsl   = 9;
    }
    else if (strHY == "房地产业")
    {
        strMS = "一般纳税人从事房地产业的，增值税税率9%(自2026年1月1日起执行，现行是5%)，这里以9%为准";
        nsl   = 9;
    }
    else if (strHY == "金融业")
    {
        strMS = "一般纳税人从事金融业的，增值税税率6%";
        nsl   = 6;
    }

    return nsl;
}

// Original seven-argument interface; explicit-factor callers keep the existing overload.
int GetLWBC_yjse(double gross, int region, double& taxable, double& expense,
                 double& vat, double& surcharge, double& tax)
{
    return GetLWBC_yjse(gross, region, taxable, expense, vat, surcharge, tax, 0.5);
}