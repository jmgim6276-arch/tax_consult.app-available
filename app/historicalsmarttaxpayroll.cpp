// Generated from original active methods by generate-payroll.py.
#include "historicalsmarttaxpayroll.h"
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
#include "socialcontribution.h"
#include "deductionitems.h"
#include "taxsearchgrid.h"
#include <cmath>
using namespace HistoricalTaxCalculations;
using namespace HistoricalSmartTaxSupport;
#pragma GCC optimize ("float-store")
namespace HistoricalSmartTaxPayroll {
class AnnualWorker{public:QMap<QString,double> v,adjusted;QList<QStringList> table;QStringList m_strList;QString error;double m_dgjj=0;double m_dgzgs=0;double m_dgzynssde=0;double m_dnzjynssde=0;double m_dsb=0;double m_dygz=0;double m_dzxfjkc=0;int m_nffyf=0;
    const SocialContributionRules* socialRules=nullptr;
    const DeductionResult* deductions=nullptr;
    double SocialForBase(double base) const {return socialRules?
        SocialContribution::Calculate(*socialRules,base).employeeSocial/100.0:
        base*v["pensionRate"]/100.0 + base*v["medicalRate"]/100.0 + base*v["unemploymentRate"]/100.0;}
    double HousingForBase(double base) const {return socialRules?
        SocialContribution::Calculate(*socialRules,base).employeeHousing/100.0:
        base*v["fundRate"]/100.0 + base*v["extraFundRate"]/100.0;}
    std::vector<double> linkedSalaries(double first, double gross, int months, double special, bool linkedFund) const {
        const double last = gross/months;
        std::vector<double> cuts = {first,last,v["socialMin"],v["socialMax"],v["fundMin"],v["fundMax"]};
        if (socialRules && !socialRules->useActualBases) {
            cuts.insert(cuts.end(), {socialRules->socialMin,socialRules->socialMax,
                                     socialRules->housingMin,socialRules->housingMax});
        }
        std::sort(cuts.begin(),cuts.end());
        auto deduction = [&](double salary) {
            const double social = SocialForBase(qBound(v["socialMin"],salary,v["socialMax"]));
            const double fund = linkedFund ? HousingForBase(qBound(v["fundMin"],salary,v["fundMax"])) : v["fund"];
            return (5000+special+social+fund)*months;
        };
        std::vector<double> result;
        // Each contribution rate is stored in basis points. At a 100-yuan
        // interval it advances by whole cents, even for per-item rounding.
        for (int parity=0; parity<2; ++parity) {
            const double origin=first+50*parity;
            TaxSearch::Grid grid(origin,last,100);
            for (size_t i=1; i<cuts.size(); ++i) {
                const double left=std::max(origin,cuts[i-1]), right=std::min(last,cuts[i]);
                if (right<left) continue;
                grid.near(left);
                grid.near(right);
                const double a=origin+100*std::ceil((left-origin)/100);
                const double b=origin+100*std::floor((right-origin)/100);
                if (b<=a) continue;
                const double da=deduction(a), db=deduction(b);
                for (double tax : TaxSearch::brackets) {
                    TaxSearch::crossing(grid,a,b,a*months-da,b*months-db,tax);
                    TaxSearch::crossing(grid,a,b,gross-da,gross-db,tax);
                    grid.near((gross-tax)/months);
                }
            }
            auto points=grid.points();
            result.insert(result.end(),points.begin(),points.end());
        }
        std::sort(result.begin(),result.end());
        return result;
    }
    void on_pushButton_calc_clicked(){
    double dygz  = 0.0; // 最优月工资
    double dnzj  = 0.0; // 最优年终奖
    double dgs   = 0.0; // 最低个税
    double dsfl  = 0.0; // 最低税负率
    double dshsr = 0.0; // 税后收入

    double dzsr = v["gross"];    // 总收入
    double dsb  = v["social"];     // 社保
    double dgjj = v["fund"];    // 公积金
    int nffyf   = int(v["months"]);         // 工资总的发放月份
    // The historical optimizer expects a per-pay-month equivalent. Derive it
    // from the structured annual amount, never from the dialog's 12-month preview.
    double dckx = deductions?deductions->AnnualCents(nffyf)/100.0/nffyf:v["special"];

    if (dzsr == 0.0)
    {
        error = QString::fromUtf8("请输入年收入总额");
        return;
    }

    bool bhbjs = false;
    if ((v["linked"]==2))
    {
        if (!socialRules && (dsb==0.0 || dgjj==0.0))
        {
            error = QString::fromUtf8("请设置社保公积金缴纳地区和比例\n点击【每月社保个人承担金额】右侧的小按钮进行设置");
            return;
        }

        QString strValue; // 先看最低社保的情况
        dsb  = SocialForBase(v["socialMin"]);
        dgjj = HousingForBase(v["fundMin"]);

        double dMinKCX = 5000.0*nffyf + dckx*nffyf + dsb*nffyf + dgjj*nffyf; // 最小扣除项
        if (dzsr <= dMinKCX)
        {
            dygz = dzsr / nffyf;
            qint64 nygz = dygz;
            if (nygz % 50 != 0) // 往50取整
            {
                nygz += (50-(nygz%50));
                dygz = nygz;
            }

            dnzj    = 0.0;
            dgs     = 0.0;
            dsfl    = 0.0;
            m_dgzgs = 0.0; // 此时工资不用交税

            double dsbjs = 0.0;
            if (dygz < v["socialMin"])
                dsbjs = v["socialMin"];
            else if (dygz>=v["socialMin"] && dygz<=v["socialMax"])
                dsbjs = dygz;
            else
                dsbjs = v["socialMax"];
            dsb = SocialForBase(dsbjs);

            double dgjjjs = 0.0;
            if (dygz < v["fundMin"])
                dgjjjs = v["fundMin"];
            else if (dygz>=v["fundMin"] && dygz<=v["fundMax"])
                dgjjjs = dygz;
            else
                dgjjjs = v["fundMax"];
            dgjj = HousingForBase(dgjjjs);

            dshsr = dzsr - (dsb+dgjj)*nffyf;
            bhbjs = true;
        }
        else
        {
            double dygzTemp = dMinKCX / nffyf;
            qint64 nygz = dygzTemp;
            if (nygz % 50 != 0) // 往50取整
            {
                nygz += (50-(nygz%50));
                dygzTemp = nygz;
            }

            double dOptygz = 0.0;         // 最优的月工资
            double dMings  = std::numeric_limits<double>::infinity();
            double dMaxds  = 0.0;         // 社保、公积金不固定，要看到手最多，不然都是发高工资，去交社保了

            if (dygzTemp*nffyf > dzsr)
            {
                double dsbjs = 0.0;
                if (dygzTemp < v["socialMin"])
                    dsbjs = v["socialMin"];
                else if (dygzTemp>=v["socialMin"] && dygzTemp<=v["socialMax"])
                    dsbjs = dygzTemp;
                else
                    dsbjs = v["socialMax"];
                double dThisSB = SocialForBase(dsbjs);

                double dgjjjs = 0.0;
                if (dygzTemp < v["fundMin"])
                    dgjjjs = v["fundMin"];
                else if (dygzTemp>=v["fundMin"] && dygzTemp<=v["fundMax"])
                    dgjjjs = dygzTemp;
                else
                    dgjjjs = v["fundMax"];
                double dThisGJJ = HousingForBase(dgjjjs);

                double dAllCKX = 5000.0*nffyf + dckx*nffyf + dThisSB*nffyf + dThisGJJ*nffyf;

                double dgzynssde  = 0;
                double dnzjynssde = dzsr - dAllCKX;    // 年终奖应纳税所得额，这里也不可能为负数
                double dgzgs      = 0.0; // 工资个税
                double dnzjgs     = 0.0; // 年终奖个税
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
                dMaxds  = dgzynssde+dnzjynssde-/*dgzgs+dnzjgs*/dyjOptgs+5000.0*nffyf+dckx*nffyf;
                bhbjs   = bhbjsTemp;
                dMings  = dyjOptgs;
                dOptygz = dAllCKX / nffyf;
                dsb     = dThisSB;
                dgjj    = dThisGJJ;
                m_dgzgs = dgzgs; // 没错，这个就是每个月工资扣的个税
                bhbjs   = bhbjsTemp;
            }

            for (double candidate : linkedSalaries(dygzTemp, dzsr, nffyf, dckx, true))
            {
                dygzTemp = candidate;

                double dsbjs = 0.0;
                if (dygzTemp < v["socialMin"])
                    dsbjs = v["socialMin"];
                else if (dygzTemp>=v["socialMin"] && dygzTemp<=v["socialMax"])
                    dsbjs = dygzTemp;
                else
                    dsbjs = v["socialMax"];
                double dThisSB = SocialForBase(dsbjs);

                double dgjjjs = 0.0;
                if (dygzTemp < v["fundMin"])
                    dgjjjs = v["fundMin"];
                else if (dygzTemp>=v["fundMin"] && dygzTemp<=v["fundMax"])
                    dgjjjs = dygzTemp;
                else
                    dgjjjs = v["fundMax"];
                double dThisGJJ = HousingForBase(dgjjjs);

                double dAllCKX = 5000.0*nffyf + dckx*nffyf + dThisSB*nffyf + dThisGJJ*nffyf;

                double dgzynssde  = dygzTemp*nffyf - dAllCKX;
                double dnzjynssde = dzsr - dygzTemp*nffyf;
                double dgzgs      = 0.0; // 工资个税
                double dnzjgs     = 0.0; // 年终奖个税
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

                if (dgzynssde+dnzjynssde-dyjOptgs+5000.0*nffyf+dckx*nffyf > dMaxds)
                {
                    dMaxds  = dgzynssde+dnzjynssde-dyjOptgs+5000.0*nffyf+dckx*nffyf;
                    dOptygz = dygzTemp;
                    dsb     = dThisSB;
                    dgjj    = dThisGJJ;
                    dMings  = dyjOptgs;
                    m_dgzgs = dgzgs; // 没错，这个就是每个月工资扣的个税
                    bhbjs   = bhbjsTemp;
                }

            }

            dygz  = dOptygz;
            dnzj  = dzsr - dygz*nffyf;
            dgs   = dMings;
            dsfl  = dgs / dzsr * 100.0;
            dshsr = dzsr - (dsb+dgjj)*nffyf - dgs;
        }

        strValue.sprintf("%.2f", dsb);
        CutDoubleStringTailZero(strValue);
        adjusted["sb"]=strValue.toDouble();
        strValue.sprintf("%.2f", dgjj);
        CutDoubleStringTailZero(strValue);
        adjusted["gjj"]=strValue.toDouble();
    }
    else if ((v["linked"]==1)) // 仅社保随工资变化
    {
        if (!socialRules && dsb == 0.0)
        {
            error = QString::fromUtf8("请设置社保缴纳地区和比例\n点击【每月社保个人承担金额】右侧的小按钮进行设置");
            return;
        }

        QString strValue; // 先看最低社保的情况
        dsb  = SocialForBase(v["socialMin"]);
        dgjj = v["fund"];

        double dMinKCX = 5000.0*nffyf + dckx*nffyf + dsb*nffyf + dgjj*nffyf; // 最小扣除项
        if (dzsr <= dMinKCX)
        {
            dygz = dzsr / nffyf;
            qint64 nygz = dygz;
            if (nygz % 50 != 0) // 往50取整
            {
                nygz += (50-(nygz%50));
                dygz = nygz;
            }

            dnzj    = 0.0;
            dgs     = 0.0;
            dsfl    = 0.0;
            m_dgzgs = 0.0; // 此时工资不用交税

            double dsbjs = 0.0;
            if (dygz < v["socialMin"])
                dsbjs = v["socialMin"];
            else if (dygz>=v["socialMin"] && dygz<=v["socialMax"])
                dsbjs = dygz;
            else
                dsbjs = v["socialMax"];
            dsb = SocialForBase(dsbjs);

            dshsr = dzsr - (dsb+dgjj)*nffyf;
            bhbjs = true;
        }
        else
        {
            double dygzTemp = dMinKCX / nffyf;
            qint64 nygz = dygzTemp;
            if (nygz % 50 != 0) // 往50取整
            {
                nygz += (50-(nygz%50));
                dygzTemp = nygz;
            }

            double dOptygz = 0.0;         // 最优的月工资
            double dMings  = std::numeric_limits<double>::infinity();
            double dMaxds  = 0.0;         // 社保、公积金不固定，要看到手最多，不然都是发高工资，去交社保了

            if (dygzTemp*nffyf > dzsr)
            {
                double dsbjs = 0.0;
                if (dygzTemp < v["socialMin"])
                    dsbjs = v["socialMin"];
                else if (dygzTemp>=v["socialMin"] && dygzTemp<=v["socialMax"])
                    dsbjs = dygzTemp;
                else
                    dsbjs = v["socialMax"];
                double dThisSB = SocialForBase(dsbjs);

                double dAllCKX = 5000.0*nffyf + dckx*nffyf + dThisSB*nffyf + dgjj*nffyf;

                double dgzynssde  = 0;
                double dnzjynssde = dzsr - dAllCKX;    // 年终奖应纳税所得额，这里也不可能为负数
                double dgzgs      = 0.0; // 工资个税
                double dnzjgs     = 0.0; // 年终奖个税
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
                dMaxds  = dgzynssde+dnzjynssde-/*dgzgs+dnzjgs*/dyjOptgs+5000.0*nffyf+dckx*nffyf;
                bhbjs   = bhbjsTemp;
                dMings  = dyjOptgs;
                dOptygz = dAllCKX / nffyf;
                dsb     = dThisSB;
                m_dgzgs = dgzgs; // 没错，这个就是每个月工资扣的个税
                bhbjs   = bhbjsTemp;
            }

            for (double candidate : linkedSalaries(dygzTemp, dzsr, nffyf, dckx, false))
            {
                dygzTemp = candidate;

                double dsbjs = 0.0;
                if (dygzTemp < v["socialMin"])
                    dsbjs = v["socialMin"];
                else if (dygzTemp>=v["socialMin"] && dygzTemp<=v["socialMax"])
                    dsbjs = dygzTemp;
                else
                    dsbjs = v["socialMax"];
                double dThisSB = SocialForBase(dsbjs);

                double dAllCKX = 5000.0*nffyf + dckx*nffyf + dThisSB*nffyf + dgjj*nffyf;

                double dgzynssde  = dygzTemp*nffyf - dAllCKX;
                double dnzjynssde = dzsr - dygzTemp*nffyf;
                double dgzgs      = 0.0; // 工资个税
                double dnzjgs     = 0.0; // 年终奖个税
                double dhbgs      = 0.0;
                double dyjOptgs   = 0.0;

                bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

                if (dgzynssde+dnzjynssde-dyjOptgs+5000.0*nffyf+dckx*nffyf > dMaxds)
                {
                    dMaxds  = dgzynssde+dnzjynssde-dyjOptgs+5000.0*nffyf+dckx*nffyf;
                    dOptygz = dygzTemp;
                    dsb     = dThisSB;
                    dMings  = dyjOptgs;
                    m_dgzgs = dgzgs; // 没错，这个就是每个月工资扣的个税
                    bhbjs   = bhbjsTemp;
                }

            }

            dygz  = dOptygz;
            dnzj  = dzsr - dygz*nffyf;
            dgs   = dMings;
            dsfl  = dgs / dzsr * 100.0;
            dshsr = dzsr - (dsb+dgjj)*nffyf - dgs;
        }

        strValue.sprintf("%.2f", dsb);
        CutDoubleStringTailZero(strValue);
        adjusted["sb"]=strValue.toDouble();
    }
    else
    {
        if (dzsr < dsb*nffyf+dgjj*nffyf)
        {
            error = QString::fromUtf8("总收入不足以负担社保和公积金");
            return;
        }

        double dAllCKX = 5000.0*nffyf + dsb*nffyf + dgjj*nffyf + dckx*nffyf;
        double dMings  = 0.0;
        bhbjs = GetMingsGZNZJ(dzsr, dAllCKX, nffyf, dygz, dnzj, dMings, m_dgzgs);
        dgs   = dMings;
        dsfl  = dgs / dzsr * 100.0;
        dshsr = dzsr - (dsb+dgjj)*nffyf - dgs;
    }

    m_dygz    = dygz;
    m_nffyf   = nffyf;
    m_dsb     = dsb;
    m_dgjj    = dgjj;
    m_dzxfjkc = dckx;


    if (dnzj>0.0 && bhbjs)
        m_dgzynssde = dygz*nffyf-(5000.0+dsb+dgjj+dckx)*nffyf + dnzj;
    else
        m_dgzynssde = dygz*nffyf-(5000.0+dsb+dgjj+dckx)*nffyf;


    if (dnzj>0.0 && !bhbjs)
        m_dnzjynssde = dnzj;
    else
        m_dnzjynssde = 0.0;



    m_strList.clear();
    QString strTemp, strValue;
    strTemp.sprintf("<p>月工资：<strong style=\"color:#ef63fc;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(平均每月到手：</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#e3dfdc;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元)</span></p>",
                    dygz, m_dygz-dsb-dgjj-m_dgzgs/nffyf);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    if (dnzj>0.0 && bhbjs)
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">全年工资与年终奖合并计税后的应纳税所得额为：</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">%.2f</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span></p>", m_dgzynssde);
    else
        strTemp.sprintf("<p><span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">全年工资应纳税所得额为：</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#d87819;font-weight:bold;\">%.2f</span>"
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元</span></p>", m_dgzynssde);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    if (dnzj > 0.0)
        strTemp.sprintf("<p>年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> "
                        "元 <span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%s</span></p>", dnzj, bhbjs?"(合并计税)":"(单独计税)");
    else
        strTemp.sprintf("<p>年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> 元</p>", dnzj);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);

    strTemp.sprintf("<p>个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元，"
                    "税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dgs, dsfl);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    if (dgs > 0.0)
    {
        if (dsb>0.0 && dgjj>0.0)
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保、公积金、个税后到手的部分)</span></p>", dshsr);
        else if (dsb > 0.0)
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保、个税后到手的部分)</span></p>", dshsr);
        else if (dgjj > 0.0)
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉公积金、个税后到手的部分)</span></p>", dshsr);
        else
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉个税后到手的部分)</span></p>", dshsr);
    }
    else
    {
        if (dsb>0.0 && dgjj>0.0)
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保和公积金后到手的部分)</span></p>", dshsr);
        else if (dsb > 0.0)
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保后到手的部分)</span></p>", dshsr);
        else if (dgjj > 0.0)
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉公积金后到手的部分)</span></p>", dshsr);
        else
            strTemp.sprintf("<p>税后年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dshsr);
    }
    //m_strList.append(strTemp);
    m_strList.append(strTemp);











    strTemp.clear();
    if (dsb > 0.0)
    {
        strTemp = "单位承担的社保大约是个人的2.5倍左右";
        if (dsb > 0.0)
            strTemp += "，单位还要承担同等的公积金费用，";
    }
    else if (dgjj > 0.0)
    {
        strTemp = "单位要承担同等的公积金费用，";
    }
    strTemp += "单位实际总支出:";
    m_strList.append(strTemp);
    strValue.sprintf("%.2f", dzsr+dsb*nffyf*2.5+dgjj*nffyf);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    m_strList.append(strValue);

    strTemp = "如果不发";
    strTemp += strValue;
    strTemp += "的工资费用，直接提取";
    strTemp += strValue;
    strTemp += "的利润，交税情况如下：";
    m_strList.append(strTemp);



    QString itemValue=strValue;

    table[0][0]=itemValue;

    itemValue=strValue;

    table[1][0]=itemValue;

    itemValue=strValue;

    table[2][0]=itemValue;

    itemValue="小微企业";

    table[0][1]=itemValue;

    itemValue="高新企业";

    table[1][1]=itemValue;

    itemValue="一般企业";

    table[2][1]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.05);
    CutDoubleStringTailZero(strValue);
    strValue += "元(5\%)";
    itemValue=strValue;

    table[0][2]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.15);
    CutDoubleStringTailZero(strValue);
    strValue += "元(15\%)";
    itemValue=strValue;

    table[1][2]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.25);
    CutDoubleStringTailZero(strValue);
    strValue += "元(25\%)";
    itemValue=strValue;

    table[2][2]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.95*0.2);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    itemValue=strValue;

    table[0][3]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.85*0.2);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    itemValue=strValue;

    table[1][3]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.75*0.2);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    itemValue=strValue;

    table[2][3]=itemValue;


    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.05+(dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.95*0.2);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    itemValue=strValue;



    table[0][4]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.15+(dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.85*0.2);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    itemValue=strValue;



    table[1][4]=itemValue;

    strValue.sprintf("%.2f", (dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.25+(dzsr+dsb*nffyf*2.5+dgjj*nffyf)*0.75*0.2);
    CutDoubleStringTailZero(strValue);
    strValue += "元";
    itemValue=strValue;



    table[2][4]=itemValue;

    itemValue="24%";



    table[0][5]=itemValue;

    itemValue="32%";



    table[1][5]=itemValue;

    itemValue="40%";



    table[2][5]=itemValue;








    }};
void Annual(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QStringList& text,QMap<QString,double>& adjusted,QString& error,const SocialContributionRules* socialRules,const DeductionResult* deductions){AnnualWorker w;w.v=v;w.socialRules=socialRules;w.deductions=deductions;for(int r=0;r<3;++r){QStringList row;for(int c=0;c<6;++c)row<<QString();w.table<<row;}w.on_pushButton_calc_clicked();table=w.table;text=w.m_strList;if(deductions && deductions->annualMedicalCents>0 && !text.isEmpty())text[0].replace(QStringLiteral("平均每月到手："),QStringLiteral("汇算后月均到手："));adjusted=w.adjusted;error=w.error;}
class PeopleWorker{public:QMap<QString,double> v,adjusted;QList<QStringList> table;QStringList m_strList;QString error;double m_dallgjj=0;double m_dallkcx=0;double m_dallsb=0;double m_dgjj1=0;double m_dgjj2=0;double m_dgjj3=0;double m_dgjj4=0;double m_dgjj5=0;double m_dkcx1=0;double m_dkcx2=0;double m_dkcx3=0;double m_dkcx4=0;double m_dkcx5=0;double m_dsb1=0;double m_dsb2=0;double m_dsb3=0;double m_dsb4=0;double m_dsb5=0;double m_dzsr=0;int m_nUserCount=0;int m_nffyf=0;void on_pushButton_calc_clicked(){
    double dzsr = v["gross"];
    if (dzsr == 0.0)
    {
        error = QString::fromUtf8("请输入年收入总额");
        return;
    }

    if (m_nUserCount <= 1)
    {
        error = QString::fromUtf8("多人领取收入的情况中，\n请至少输入2名及2名以上人员的扣除信息");
        return;
    }

    int nffyf   = int(v["months"]);
    double dsb  = v["social"];
    double dgjj = v["fund"];
    double dkcx = v["special"];
    if (dzsr < (dsb+dgjj)*nffyf)
    {
        error = QString::fromUtf8("1个人领取收入的情况中，\n总收入不足以支付该员工全部的社保、公积金个人部分的费用");
        return;
    }

    double dsb1  = table[0][1].toDouble();
    double dsb2  = table[1][1].toDouble();
    double dsb3  = table[2][1].toDouble();
    double dsb4  = table[3][1].toDouble();
    double dsb5  = table[4][1].toDouble();
    double dgjj1 = table[0][2].toDouble();
    double dgjj2 = table[1][2].toDouble();
    double dgjj3 = table[2][2].toDouble();
    double dgjj4 = table[3][2].toDouble();
    double dgjj5 = table[4][2].toDouble();
    double dkcx1 = table[0][3].toDouble();
    double dkcx2 = table[1][3].toDouble();
    double dkcx3 = table[2][3].toDouble();
    double dkcx4 = table[3][3].toDouble();
    double dkcx5 = table[4][3].toDouble();

    double dallsb  = dsb1 + dsb2 + dsb3 + dsb4 + dsb5;
    double dallgjj = dgjj1 + dgjj2 + dgjj3 + dgjj4 + dgjj5;
    double dallkcx = dkcx1 + dkcx2 + dkcx3 + dkcx4 + dkcx5;
    if (dzsr < (dallsb+dallgjj)*nffyf)
    {
        error = QString::fromUtf8("多人领取收入的情况中，\n总收入不足以支付所有员工全部的社保、公积金个人部分的费用");
        return;
    }

    m_dzsr    = dzsr;
    m_dallsb  = dallsb;
    m_dallgjj = dallgjj;
    m_dallkcx = dallkcx;
    m_nffyf   = nffyf;
    m_dsb1    = dsb1;
    m_dsb2    = dsb2;
    m_dsb3    = dsb3;
    m_dsb4    = dsb4;
    m_dsb5    = dsb5;
    m_dgjj1   = dgjj1;
    m_dgjj2   = dgjj2;
    m_dgjj3   = dgjj3;
    m_dgjj4   = dgjj4;
    m_dgjj5   = dgjj5;
    m_dkcx1   = dkcx1;
    m_dkcx2   = dkcx2;
    m_dkcx3   = dkcx3;
    m_dkcx4   = dkcx4;
    m_dkcx5   = dkcx5;

    // 先来计算发给一个人的情况
    double dAllKCX = (5000+dsb+dgjj+dkcx)*nffyf;
    double dygz = 0.0;
    double dnzj = 0.0;
    double dgs  = 0.0;
    double dtotalgzgs = 0.0;
    bool bhbjs = GetMingsGZNZJ(dzsr, dAllKCX, nffyf, dygz, dnzj, dgs, dtotalgzgs);
    double dshsr = dzsr - (dsb+dgjj)*nffyf - dgs;
    QString strTemp, strValue;

    m_strList.clear();

    strTemp.sprintf("<p>发月工资：<strong style=\"color:#ef63fc;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(平均每月到手：</span>"
                    "<span style=\"font-size:16px;font-family:'微软雅黑';color:#e3dfdc;font-weight:bold;\">%.2f</span>"
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\"> 元)</span> ， ", dygz, dygz-dsb-dgjj-dgs/nffyf);
    if (dnzj > 0.0)
        strValue.sprintf("发年终奖：<strong style=\"color:#ef63fc;\">%.2f</strong> 元 "
                        "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">%s</span></p>", dnzj, bhbjs?"(合并计税)":"(单独计税)");
    else
        strValue.sprintf("发年终奖：<strong style=\"color:#ef63fc;\">0</strong> 元</p>", dnzj);
    strTemp += strValue;
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>个税：<strong style=\"color:#e8e810;\">%.2f</strong> 元，税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dgs, dgs/dzsr*100);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    //strTemp.sprintf("<p>税负率：<strong style=\"color:#f4550c;\">%.2f\%</strong></p>", dgs/dzsr*100);
    //m_strList.append(strTemp);
    //m_strList.append(strTemp);
    if (dgs > 0.0)
    {
        if (dsb>0.0 && dgjj>0.0)
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保、公积金、个税后到手的部分)</span></p>", dshsr);
        else if (dsb > 0.0)
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保、个税后到手的部分)</span></p>", dshsr);
        else if (dgjj > 0.0)
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉公积金、个税后到手的部分)</span></p>", dshsr);
        else
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉个税后到手的部分)</span></p>", dshsr);
    }
    else
    {
        if (dsb>0.0 && dgjj>0.0)
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保和公积金后到手的部分)</span></p>", dshsr);
        else if (dsb > 0.0)
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉社保后到手的部分)</span></p>", dshsr);
        else if (dgjj > 0.0)
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元 "
                            "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(扣除掉公积金后到手的部分)</span></p>", dshsr);
        else
            strTemp.sprintf("<p>到手年收入：<strong style=\"color:#e3dfdc;\">%.2f</strong> 元</p>", dshsr);
    }
    //m_strList.append(strTemp);
    m_strList.append(strTemp);
    strTemp.sprintf("<p>单位实际总支出：<strong style=\"color:#d87819;\">%.2f</strong> 元 "
                    "<span style=\"font-size:14px;font-family:'微软雅黑';color:#01c5e0;\">(单位承担的社保是个人的2.5倍，公积金与个人承担的相同)</span></p>", dzsr+(dsb*2.5+dgjj)*nffyf);
    //m_strList.append(strTemp);
    m_strList.append(strTemp);






    for (int i=0; i<6; ++i)
    {
        for (int j=4; j<10; ++j)
        {
            table[i][j]="";
        }
    }}
void CalcDR(double dzsr, double dallsb, double dallgjj, double dallkcx, int nffyf,
                        double dsb1, double dgjj1, double dkcx1,
                        double dsb2, double dgjj2, double dkcx2,
                        double dsb3, double dgjj3, double dkcx3,
                        double dsb4, double dgjj4, double dkcx4,
                        double dsb5, double dgjj5, double dkcx5){
    // 接下来再来计算多人领取收入的情况
    QString strTemp;
    double dAllKCX = (5000*m_nUserCount+dallsb+dallgjj+dallkcx)*nffyf; // 所有人加在一起的扣除项
    double dallgz  = 0.0;
    double dallnzj = 0.0;
    double dallgs  = 0.0;
    double dsrjkc  = dzsr - dAllKCX;
    double dtotalgzgs = 0.0;
    GetMingsGZNZJ(dzsr/m_nUserCount, dAllKCX/m_nUserCount, nffyf, dallgz, dallnzj, dallgs, dtotalgzgs);
    dallgz  = dallgz*nffyf*m_nUserCount;
    dallnzj = dallnzj*m_nUserCount;
    dallgs  = dallgs*m_nUserCount;

    double dAllKCX1, dAllKCX2, dAllKCX3, dAllKCX4, dAllKCX5;
    if (m_nUserCount >= 1)
        dAllKCX1 = (5000+dsb1+dgjj1+dkcx1)*nffyf;
    else
        dAllKCX1 = 0.0;
    if (m_nUserCount >= 2)
        dAllKCX2 = (5000+dsb2+dgjj2+dkcx2)*nffyf;
    else
        dAllKCX2 = 0.0;
    if (m_nUserCount >= 3)
        dAllKCX3 = (5000+dsb3+dgjj3+dkcx3)*nffyf;
    else
        dAllKCX3 = 0.0;
    if (m_nUserCount >= 4)
        dAllKCX4 = (5000+dsb4+dgjj4+dkcx4)*nffyf;
    else
        dAllKCX4 = 0.0;
    if (m_nUserCount >= 5)
        dAllKCX5 = (5000+dsb5+dgjj5+dkcx5)*nffyf;
    else
        dAllKCX5 = 0.0;
    double dgz1  = 0.0;
    double dgz2  = 0.0;
    double dgz3  = 0.0;
    double dgz4  = 0.0;
    double dgz5  = 0.0;
    double dnzj1 = 0.0;
    double dnzj2 = 0.0;
    double dnzj3 = 0.0;
    double dnzj4 = 0.0;
    double dnzj5 = 0.0;
    if (dallgz <= dAllKCX) // 这个时候该如何分配，根据扣除项，按比例分配
    {
        dgz1  = dAllKCX1/dAllKCX*dallgz;
        dnzj1 = dallnzj/m_nUserCount;
        //dnzj1 = abs(dnzj1);
        //dgz1  = dgz1 + dallnzj/m_nUserCount-abs(dnzj1);

        dgz2  = dAllKCX2/dAllKCX*dallgz;
        dnzj2 = dallnzj/m_nUserCount;

        dgz3  = dAllKCX3/dAllKCX*dallgz;
        dnzj3 = dallnzj/m_nUserCount;

        dgz4  = dAllKCX4/dAllKCX*dallgz;
        dnzj4 = dallnzj/m_nUserCount;

        dgz5  = dAllKCX5/dAllKCX*dallgz;
        dnzj5 = dallnzj/m_nUserCount;
    }
    else
    {
        dgz1  = (dallgz-dAllKCX)/m_nUserCount + dAllKCX1;
        dnzj1 = dallnzj/m_nUserCount;

        dgz2  = (dallgz-dAllKCX)/m_nUserCount + dAllKCX2;
        dnzj2 = dallnzj/m_nUserCount;

        dgz3  = (dallgz-dAllKCX)/m_nUserCount + dAllKCX3;
        dnzj3 = dallnzj/m_nUserCount;

        dgz4  = (dallgz-dAllKCX)/m_nUserCount + dAllKCX4;
        dnzj4 = dallnzj/m_nUserCount;

        dgz5  = (dallgz-dAllKCX)/m_nUserCount + dAllKCX5;
        dnzj5 = dallnzj/m_nUserCount;
    }

    double dgs1 = 0.0;
    double dgs2 = 0.0;
    double dgs3 = 0.0;
    double dgs4 = 0.0;
    double dgs5 = 0.0;
    double dallygz = 0.0;
    double dshds1  = 0.0;
    double dshds2  = 0.0;
    double dshds3  = 0.0;
    double dshds4  = 0.0;
    double dshds5  = 0.0;
    double dgszc1  = 0.0;
    double dgszc2  = 0.0;
    double dgszc3  = 0.0;
    double dgszc4  = 0.0;
    double dgszc5  = 0.0;
    if (m_nUserCount >= 1)
    {
        strTemp.sprintf("%.2f", dgz1/nffyf);
        CutDoubleStringTailZero(strTemp);
        table[0][4]=strTemp;
        strTemp.sprintf("%.2f", dnzj1);
        CutDoubleStringTailZero(strTemp);
        table[0][5]=strTemp;

        dgs1     = GetGZGS(dgz1-dAllKCX1);
        dgs1    += GetNZJGS(dnzj1);
        dallygz += dgz1/nffyf;

        dshds1 = dgz1+dnzj1-dgs1-(dsb1+dgjj1)*nffyf;
        dgszc1 = dgz1+dnzj1+(dsb1*2.5+dgjj1)*nffyf;

        strTemp.sprintf("%.2f", dgs1);
        CutDoubleStringTailZero(strTemp);
        table[0][6]=strTemp;
        double dsfl = dgs1/(dgz1+dnzj1)*100;
        strTemp.sprintf("%.2f", dsfl);
        CutDoubleStringTailZero(strTemp);
        strTemp += "%";
        table[0][7]=strTemp;
        strTemp.sprintf("%.2f", dshds1);
        CutDoubleStringTailZero(strTemp);
        table[0][8]=strTemp;
        strTemp.sprintf("%.2f", dgszc1);
        CutDoubleStringTailZero(strTemp);
        table[0][9]=strTemp;
    }
    if (m_nUserCount >= 2)
    {
        strTemp.sprintf("%.2f", dgz2/nffyf);
        CutDoubleStringTailZero(strTemp);
        table[1][4]=strTemp;
        strTemp.sprintf("%.2f", dnzj2);
        CutDoubleStringTailZero(strTemp);
        table[1][5]=strTemp;

        dgs2     = GetGZGS(dgz2-dAllKCX2);
        dgs2    += GetNZJGS(dnzj2);
        dallygz += dgz2/nffyf;

        dshds2 = dgz2+dnzj2-dgs2-(dsb2+dgjj2)*nffyf;
        dgszc2 = dgz2+dnzj2+(dsb2*2.5+dgjj2)*nffyf;

        strTemp.sprintf("%.2f", dgs2);
        CutDoubleStringTailZero(strTemp);
        table[1][6]=strTemp;
        double dsfl = dgs2/(dgz2+dnzj2)*100;
        strTemp.sprintf("%.2f", dsfl);
        CutDoubleStringTailZero(strTemp);
        strTemp += "%";
        table[1][7]=strTemp;
        strTemp.sprintf("%.2f", dshds2);
        CutDoubleStringTailZero(strTemp);
        table[1][8]=strTemp;
        strTemp.sprintf("%.2f", dgszc2);
        CutDoubleStringTailZero(strTemp);
        table[1][9]=strTemp;
    }
    if (m_nUserCount >= 3)
    {
        strTemp.sprintf("%.2f", dgz3/nffyf);
        CutDoubleStringTailZero(strTemp);
        table[2][4]=strTemp;
        strTemp.sprintf("%.2f", dnzj3);
        CutDoubleStringTailZero(strTemp);
        table[2][5]=strTemp;

        dgs3     = GetGZGS(dgz3-dAllKCX3);
        dgs3    += GetNZJGS(dnzj3);
        dallygz += dgz3/nffyf;

        dshds3 = dgz3+dnzj3-dgs3-(dsb3+dgjj3)*nffyf;
        dgszc3 = dgz3+dnzj3+(dsb3*2.5+dgjj3)*nffyf;

        strTemp.sprintf("%.2f", dgs3);
        CutDoubleStringTailZero(strTemp);
        table[2][6]=strTemp;
        double dsfl = dgs3/(dgz3+dnzj3)*100;
        strTemp.sprintf("%.2f", dsfl);
        CutDoubleStringTailZero(strTemp);
        strTemp += "%";
        table[2][7]=strTemp;
        strTemp.sprintf("%.2f", dshds3);
        CutDoubleStringTailZero(strTemp);
        table[2][8]=strTemp;
        strTemp.sprintf("%.2f", dgszc3);
        CutDoubleStringTailZero(strTemp);
        table[2][9]=strTemp;
    }
    if (m_nUserCount >= 4)
    {
        strTemp.sprintf("%.2f", dgz4/nffyf);
        CutDoubleStringTailZero(strTemp);
        table[3][4]=strTemp;
        strTemp.sprintf("%.2f", dnzj4);
        CutDoubleStringTailZero(strTemp);
        table[3][5]=strTemp;

        dgs4     = GetGZGS(dgz4-dAllKCX4);
        dgs4    += GetNZJGS(dnzj4);
        dallygz += dgz4/nffyf;

        dshds4 = dgz4+dnzj4-dgs4-(dsb4+dgjj4)*nffyf;
        dgszc4 = dgz4+dnzj4+(dsb4*2.5+dgjj4)*nffyf;

        strTemp.sprintf("%.2f", dgs4);
        CutDoubleStringTailZero(strTemp);
        table[3][6]=strTemp;
        double dsfl = dgs4/(dgz4+dnzj4)*100;
        strTemp.sprintf("%.2f", dsfl);
        CutDoubleStringTailZero(strTemp);
        strTemp += "%";
        table[3][7]=strTemp;
        strTemp.sprintf("%.2f", dshds4);
        CutDoubleStringTailZero(strTemp);
        table[3][8]=strTemp;
        strTemp.sprintf("%.2f", dgszc4);
        CutDoubleStringTailZero(strTemp);
        table[3][9]=strTemp;
    }
    if (m_nUserCount >= 5)
    {
        strTemp.sprintf("%.2f", dgz5/nffyf);
        CutDoubleStringTailZero(strTemp);
        table[4][4]=strTemp;
        strTemp.sprintf("%.2f", dnzj5);
        CutDoubleStringTailZero(strTemp);
        table[4][5]=strTemp;

        dgs5     = GetGZGS(dgz5-dAllKCX5);
        dgs5    += GetNZJGS(dnzj5);
        dallygz += dgz5/nffyf;

        dshds5 = dgz5+dnzj5-dgs5-(dsb5+dgjj5)*nffyf;
        dgszc5 = dgz5+dnzj5+(dsb5*2.5+dgjj5)*nffyf;

        strTemp.sprintf("%.2f", dgs5);
        CutDoubleStringTailZero(strTemp);
        table[4][6]=strTemp;
        double dsfl = dgs5/(dgz5+dnzj5)*100;
        strTemp.sprintf("%.2f", dsfl);
        CutDoubleStringTailZero(strTemp);
        strTemp += "%";
        table[4][7]=strTemp;
        strTemp.sprintf("%.2f", dshds5);
        CutDoubleStringTailZero(strTemp);
        table[4][8]=strTemp;
        strTemp.sprintf("%.2f", dgszc5);
        CutDoubleStringTailZero(strTemp);
        table[4][9]=strTemp;
    }

    strTemp.sprintf("%.2f", dallygz);
    CutDoubleStringTailZero(strTemp);
    table[5][4]=strTemp;
    strTemp.sprintf("%.2f", dallnzj);
    CutDoubleStringTailZero(strTemp);
    table[5][5]=strTemp;
    strTemp.sprintf("%.2f", dgs1+dgs2+dgs3+dgs4+dgs5);
    CutDoubleStringTailZero(strTemp);
    table[5][6]=strTemp;
    double dsfl = dallgs/dzsr*100;
    strTemp.sprintf("%.2f", dsfl);
    CutDoubleStringTailZero(strTemp);
    strTemp += "%";
    table[5][7]=strTemp;
    strTemp.sprintf("%.2f", dshds1+dshds2+dshds3+dshds4+dshds5);
    CutDoubleStringTailZero(strTemp);
    table[5][8]=strTemp;
    strTemp.sprintf("%.2f", dgszc1+dgszc2+dgszc3+dgszc4+dgszc5);
    CutDoubleStringTailZero(strTemp);
    table[5][9]=strTemp;}};
void People(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QStringList& text,QMap<QString,double>& adjusted,QString& error){PeopleWorker w;w.v=v;for(int r=0;r<6;++r){QStringList row;for(int c=0;c<10;++c)row<<QString();w.table<<row;}w.m_nUserCount=records.size();for(int i=0;i<records.size();++i){w.table[i][0]=QString::number(i+1);const char* keys[]={"social","fund","special"};for(int c=0;c<3;++c)w.table[i][c+1]=QString::number(records[i][keys[c]],'f',2);}w.on_pushButton_calc_clicked();if(w.error.isEmpty())w.CalcDR(w.m_dzsr,w.m_dallsb,w.m_dallgjj,w.m_dallkcx,w.m_nffyf,w.m_dsb1,w.m_dgjj1,w.m_dkcx1,w.m_dsb2,w.m_dgjj2,w.m_dkcx2,w.m_dsb3,w.m_dgjj3,w.m_dkcx3,w.m_dsb4,w.m_dgjj4,w.m_dkcx4,w.m_dsb5,w.m_dgjj5,w.m_dkcx5);table=w.table;text=w.m_strList;adjusted=w.adjusted;error=w.error;}
bool Batch(double dzsr,double dsb,double dgjj,double dckx,double& dygz,double& dnzj,double& dgs,double& dsfl,double& dshsr){
    if (dzsr <= 0.0)
        return false;

    int nffyf = 12;
    if (dzsr < dsb*nffyf+dgjj*nffyf)
        return false;

    double dAllCKX = 5000.0*nffyf + dsb*nffyf + dgjj*nffyf + dckx*nffyf;
    double dtgzgs  = 0.0;
    bool bhbjs = GetMingsGZNZJ(dzsr, dAllCKX, nffyf, dygz, dnzj, dgs, dtgzgs);
    dsfl  = dgs / dzsr * 100.0;
    dshsr = dzsr - dgs - (dsb+dgjj)*nffyf;

    return true;}
}
