// Generated from original complete active flows. See tests/smart-tax-restoration/generate-flows.py.
#include "historicalsmarttaxflows.h"
#include "historicaltaxcalculations.h"
#include "historicalsmarttaxsupport.h"
#include <vector>
#include <set>
#include <cmath>
#if defined(__GNUC__)
#pragma GCC optimize ("float-store")
#endif
namespace HistoricalSmartTaxFlows {
using namespace HistoricalTaxCalculations;
using namespace HistoricalSmartTaxSupport;
using namespace std;
static const double g_dFJS_YHBL=0.5;
enum ENUM_KGS_LX {ekgs_nojyzt=0,ekgs_hdgth,ekgs_czgth,ekgs_grdz,ekgs_hhqy,ekgs_xgm,ekgs_ybr,ekgs_1ryx};
static QString OriginalText(const QString& pattern,std::initializer_list<QString> args){
    QString out;int position=0;
    for(const QString& value:args){int next=pattern.indexOf("%s",position);Q_ASSERT(next>=0);out+=pattern.mid(position,next-position)+value;position=next+2;}
    return out+pattern.mid(position);
}

QStringList Industries(){return QString::fromUtf8("畜牧业|种植业|水产养殖|动物医学|农产品质量检测|专用设备制造|专用机械制造|造纸及纸制品业|塑料制品业|化学原料制造|通用设备制造|电子设备制造|饮料制造|食品制造|农副食品加工|木材加工|木/竹/藤/棕/草制品业|工艺品制造|家具制造|建筑材料制造|纺织业|金属制品业|非金属矿物制品|废旧材料加工|医药及医疗器械制造|电气机械制造|电力、热力生产供应|其他制造业|技术服务|计算机服务|咨询服务|商务服务|批发业|零售业|农林牧渔服务业|居民生活服务|道路运输|物业服务|房屋建筑|土木工程|建筑安装|室内设计|动产租赁|不动产租赁|房地产业|金融业|医疗及医疗器械制造").split('|');}
static int GetYBNSR_ZZSSL(QString strHY, QString& strMS)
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
static void GetGTHSL_KCS(double dlr, int &nsl, int &nkcs)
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
static double CalcXGMZZS(const QMap<QString,double>& v,QString strJYZT, vector<QString>& vecImg){

    QString strTemp, strValue;
    double dzzs = 0.0;
    double dxse = v["gross"];

    strTemp = "<pbegin>" + strJYZT;
    vecImg.push_back(strTemp);
    vecImg.push_back("<p>可享受季度销售额");
    vecImg.push_back("<p>30万");
    vecImg.push_back("<p>以内，开具普票增值税免征的优惠，所以一年相当于有");
    vecImg.push_back("<p>120万");
    vecImg.push_back("<p>的增值税免税额度，");
    if (dxse <= 1200000)
    {
        vecImg.push_back("<p>当前的销售额");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dxse);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>未超");
        vecImg.push_back("<p>120万");
        vecImg.push_back("<p>，所以其需要缴纳的增值税为");
        vecImg.push_back("<strong#121a87>0");
        vecImg.push_back("<p>元。");
    }
    else
    {
        vecImg.push_back("<p>当前的销售额已经超了");
        vecImg.push_back("<p>120万");
        vecImg.push_back("<p>。前");
        vecImg.push_back("<p>3");
        vecImg.push_back("<p>个季度仍然可以控制每个季度销售额在30万以内，所以全年有");
        vecImg.push_back("<p>90万");
        vecImg.push_back("<p>的增值税免税额度，剩下的减按1%全额缴纳增值税为：");
        strTemp = "<p>(";
        strTemp += GetCutZeroDouble(dxse);
        strTemp += " - 90万) ÷ (1+1%) × 1% = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        dzzs = (dxse-900000)/1.01*0.01;
        strTemp += GetCutZeroDouble(dzzs);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }

    return dzzs;
}
static double CalcYBRZZS(const QMap<QString,double>& v,QString strJYZT, vector<QString>& vecImg){

    QString strTemp, strValue;
    double dzzs   = 0.0;
    double dxse   = v["gross"];
    QString strHY = Industries().value(int(v["industry"]));

    int nsl = GetYBNSR_ZZSSL(strHY, strValue);
    strTemp = "<pbegin>" + strValue;
    vecImg.push_back(strTemp);
    vecImg.push_back("<p>，");
    vecImg.push_back("<p>不考虑");
    vecImg.push_back("<p>增值税进项抵扣，计算需要缴纳的增值税为：");
    strTemp = "<p>销售额";
    strTemp += GetCutZeroDouble(dxse);
    strTemp += " ÷ ";
    strValue.sprintf("(1+%d\%) × %d\% = ", nsl, nsl);
    strTemp += strValue;
    vecImg.push_back(strTemp);
    strTemp = "<strong#121a87>";
    dzzs = dxse/(1+nsl/100.0)*nsl/100.0;
    strTemp += GetCutZeroDouble(dzzs);
    vecImg.push_back(strTemp);
    vecImg.push_back("<p>元。");

    return dzzs;
}
void BusinessEntity(const QMap<QString,double>& v,QStringList& m_strList,QString& error){
QString m_strHDGTH="<img>hdgth";
QString m_strCZGTH="<img>czgth";
QString m_strGRDZQY="<img>grdzqy";
QString m_strHHQY="<img>hhqy";
QString m_str1RYXGS="<img>1ryxgs";
QString m_strXGMYXGS="<img>xgmyxgs";
QString m_strYBRYXGS="<img>ybryxgs";

    double dxse = v["gross"];
    if (dxse == 0.0)
    {
        error = QString::fromUtf8("请填写一年预估的销售额");
        return;
    }

    double dcbfy = v["cost"];
    if (dcbfy == 0.0)
    {
        error = QString::fromUtf8("请填写一年预估的成本费用");
        return;
    }

    QString strHY = Industries().value(int(v["industry"]));
    if (strHY.isEmpty())
    {
        error = QString::fromUtf8("请选择所处的行业");
        return;
    }



    int ngdcount = int(v["founders"])-1+1; // 1代表1个股东，2代表多个股东
    bool bchange = (v["futureChange"]==1);           // 未来有可能会发生变化

    ENUM_KGS_LX exgmzzs = ekgs_nojyzt; // 小规模的增值税
    ENUM_KGS_LX eybrzzs = ekgs_nojyzt; // 一般人的增值税
    ENUM_KGS_LX egs     = ekgs_nojyzt;
    ENUM_KGS_LX exgmsds = ekgs_nojyzt; // 是否计算过小规模的所得税
    ENUM_KGS_LX eybrsds = ekgs_nojyzt;
    double dxgmzzs   = 0.0;
    double dybrzzs   = 0.0;
    double dgswjb    = 0.0; // 未减半的个税
    double dxgmsds   = 0.0;
    double dxgmfh    = 0.0;
    double dybrsds   = 0.0;
    double dybrfh    = 0.0;

    QString strTemp, strValue;
    int nTemp  = 0;
    int nTemp2 = 0;
    vector<QString> vecJYZT;
    vector<QString> vecBFH;
    vector<QString> vecImg;
    if (ngdcount==1 && dxse<=500000
            && strHY!="动物医学" && strHY!="农产品质量检测" && strHY!="物业服务" && strHY!="房屋建筑" && strHY!="房地产业" && strHY!="金融业" && strHY!="医疗及医疗器械制造" && strHY!="咨询服务"
            && !bchange)
    {
        vecJYZT.push_back("核定个体户");
        vecImg.push_back(/*"<img>:/report/rep/hdgth.png"*/m_strHDGTH);

        vecImg.push_back("<pbegin>核定个体户一年销售额");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dxse);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元，分布在每个季度，且都开具普票的话，增值税可以全部享受");
        vecImg.push_back("<p>免征");
        vecImg.push_back("<p>的优惠；经营所得个税在很多地区也有");
        vecImg.push_back("<p>免税额度");
        vecImg.push_back("<p>的优惠。所以年销售额");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dxse);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元，很多地区的核定个体户最终整体缴税为：");
        vecImg.push_back("<strong#121a87>0");
        vecImg.push_back("<p>元。");

        vecImg.push_back("<pbegin>即使按最差的情况，核定个体户完全没有个税免税额度，按最高的个税税率");
        vecImg.push_back("<p>3.5%");
        vecImg.push_back("<p>来计算个税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dxse);
        strTemp += " × 3.5% = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dxse*0.035);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元，减半征收之后是：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dxse*0.035);
        strTemp += " ÷ 2 = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dxse*0.035/2);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }
    else
    {
        int i = 1;
        vecBFH.push_back("<pbegin>不适合注册核定个体户，是因为：");
        if (strHY=="动物医学" || strHY=="农产品质量检测" || strHY=="物业服务" || strHY=="房屋建筑" || strHY=="房地产业" || strHY=="金融业" || strHY=="医疗及医疗器械制造" || strHY=="咨询服务")
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）所选择的行业，不允许注册核定个体户", i++);
            else
                strTemp.sprintf("<p>%d）所选择的行业，不允许注册核定个体户", i++);
            vecBFH.push_back(strTemp);
        }
        if (ngdcount != 1)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）合伙人/股东人数超过了1个人", i++);
            else
                strTemp.sprintf("<p>%d）合伙人/股东人数超过了1个人", i++);
            vecBFH.push_back(strTemp);
        }
        if (dxse > 500000)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）年销售额超50万，大部分地区会要求取消核定，转查账个体户", i++);
            else
                strTemp.sprintf("<p>%d）年销售额超50万，大部分地区会要求取消核定，转查账个体户", i++);
            vecBFH.push_back(strTemp);
        }
        if (bchange)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）未来有可能会发生股权上的变化，不适合用核定个体户", i++);
            else
                strTemp.sprintf("<p>%d）未来有可能会发生股权上的变化，不适合用核定个体户", i++);
            vecBFH.push_back(strTemp);
        }
        vecBFH.push_back("<p>。");
    }

    if (ngdcount==1 && dxse<=5000000
            && strHY!="动物医学" && strHY!="农产品质量检测" && strHY!="物业服务" && strHY!="房屋建筑" && strHY!="房地产业" && strHY!="金融业" && strHY!="医疗及医疗器械制造"
            && !bchange)
    {
        vecJYZT.push_back("查账个体户");
        vecImg.push_back(/*"<img>:/report/rep/czgth.png"*/m_strCZGTH);

        dxgmzzs = CalcXGMZZS(v, "查账个体户", vecImg);
        exgmzzs = ekgs_czgth;
        egs     = ekgs_czgth;

        double dlr  = 0.0;
        double dgs  = 0.0;

        vecImg.push_back("<pbegin>接下来计算查账个体户的经营所得个税，第一步计算利润 = ");
        strTemp = "<p>销售额";
        strTemp += GetCutZeroDouble(dxse);
        strTemp += " - 增值税";
        strTemp += GetCutZeroDouble(dxgmzzs);
        /*strTemp += " - 附加税";
        strTemp += GetCutZeroDouble(dxgmfjs);*/
        strTemp += " - 成本费用";
        strTemp += GetCutZeroDouble(dcbfy);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        dlr = dxse-dxgmzzs/*-dxgmfjs*/-dcbfy;
        strTemp += GetCutZeroDouble(dlr);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元，");
        if (dlr <= 0)
        {
            vecImg.push_back("<p>由于利润");
            vecImg.push_back("<p>≤0");
            vecImg.push_back("<p>，所以此时的经营所得个税为");
            vecImg.push_back("<strong#121a87>0");
            vecImg.push_back("<p>元。");
        }
        else
        {
            vecImg.push_back("<p>结合上面查账个体户的5级差额累进税率表，利润");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元所处的税率挡位为");
            GetGTHSL_KCS(dlr, nTemp, nTemp2);
            strTemp = "<p>";
            strValue.sprintf("%d\%", nTemp);
            strTemp += strValue;
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>，扣除数为");
            strTemp = "<p>";
            strValue.sprintf("%d", nTemp2);
            strTemp += strValue;
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>，所以其经营所得个税 = ");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            strValue.sprintf(" × %d\% - %d = ", nTemp, nTemp2);
            strTemp += strValue;
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            dgswjb  = dlr*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dgswjb);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元，");

            if (dlr <= 2000000)
            {
                vecImg.push_back("<p>减半征收之后是：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dgswjb);
                strTemp += " ÷ 2 = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dgs = dgswjb/2;
                strTemp += GetCutZeroDouble(dgs);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<p>由于利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>已超200万，只有200万以内的部分可以减半征收，所以减半之后是：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dgswjb);
                strTemp += " - (2000000×35%-65500)÷2 = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dgs = dgswjb - (2000000*0.35-65500)/2;
                strTemp += GetCutZeroDouble(dgs);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
        }

        vecImg.push_back("<pbegin>所以查账个体户最终整体缴税：");
        strTemp = "<p>增值税";
        strTemp += GetCutZeroDouble(dxgmzzs);
        strTemp += " + 经营所得个税";
        strTemp += GetCutZeroDouble(dgs);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dxgmzzs+dgs);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }
    else
    {
        int i = 1;
        vecBFH.push_back("<pbegin>不适合注册查账个体户，是因为：");
        if (strHY=="动物医学" || strHY=="农产品质量检测" || strHY=="物业服务" || strHY=="房屋建筑" || strHY=="房地产业" || strHY=="金融业" || strHY=="医疗及医疗器械制造")
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）所选择的行业，不允许注册个体户", i++);
            else
                strTemp.sprintf("<p>%d）所选择的行业，不允许注册个体户", i++);
            vecBFH.push_back(strTemp);
        }
        if (ngdcount != 1)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）合伙人/股东人数超过了1个人", i++);
            else
                strTemp.sprintf("<p>%d）合伙人/股东人数超过了1个人", i++);
            vecBFH.push_back(strTemp);
        }
        if (dxse > 5000000)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）年销售额超500万，建议注册一般纳税人有限公司", i++);
            else
                strTemp.sprintf("<p>%d）年销售额超500万，建议注册一般纳税人有限公司", i++);
            vecBFH.push_back(strTemp);
        }
        if (bchange)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）未来有可能会发生股权上的变化，不适合用个体户", i++);
            else
                strTemp.sprintf("<p>%d）未来有可能会发生股权上的变化，不适合用个体户", i++);
            vecBFH.push_back(strTemp);
        }
        vecBFH.push_back("<p>。");
    }

    if (ngdcount==1 && dxse<=5000000)
    {
        vecJYZT.push_back("个人独资企业");
        vecImg.push_back(/*"<img>:/report/rep/grdzqy.png"*/m_strGRDZQY);

        if (exgmzzs != ekgs_nojyzt) // 前面已经计算过增值税了
        {
            vecImg.push_back("<pbegin>个人独资企业的增值税计算方法与查账个体户相同，所以其需要缴纳的增值税也为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dxgmzzs);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");
        }
        else
        {
            dxgmzzs = CalcXGMZZS(v, "个人独资企业", vecImg);
            exgmzzs = ekgs_grdz;
        }

        double dlr = 0.0;
        double dgs = 0.0;

        if (egs != ekgs_nojyzt)
        {
            vecImg.push_back("<pbegin>个人独资企业的经营所得个税方法与查账个体户类似，区别在于");
            vecImg.push_back("<strong#121a87>不能");
            vecImg.push_back("<p>享受减半征收的优惠，所以其个税为查账个体户减半之前的个税：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dgswjb);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");

            dgs = dgswjb;
        }
        else
        {
            egs = ekgs_grdz;

            vecImg.push_back("<pbegin>接下来计算个人独资企业的经营所得个税，第一步计算利润 = ");
            strTemp = "<p>销售额";
            strTemp += GetCutZeroDouble(dxse);
            strTemp += " - 增值税";
            strTemp += GetCutZeroDouble(dxgmzzs);
            /*strTemp += " - 附加税";
            strTemp += GetCutZeroDouble(dxgmfjs);*/
            strTemp += " - 成本费用";
            strTemp += GetCutZeroDouble(dcbfy);
            strTemp += " = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            dlr = dxse-dxgmzzs/*-dxgmfjs*/-dcbfy;
            strTemp += GetCutZeroDouble(dlr);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元，");
            if (dlr <= 0)
            {
                vecImg.push_back("<p>由于利润");
                vecImg.push_back("<p>≤0");
                vecImg.push_back("<p>，所以此时的经营所得个税为");
                vecImg.push_back("<strong#121a87>0");
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<p>结合上面个人独资企业的5级差额累进税率表，利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元所处的税率挡位为");
                GetGTHSL_KCS(dlr, nTemp, nTemp2);
                strTemp = "<p>";
                strValue.sprintf("%d\%", nTemp);
                strTemp += strValue;
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>，扣除数为");
                strTemp = "<p>";
                strValue.sprintf("%d", nTemp2);
                strTemp += strValue;
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>，所以其经营所得个税 = ");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                strValue.sprintf(" × %d\% - %d = ", nTemp, nTemp2);
                strTemp += strValue;
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dgswjb  = dlr*nTemp/100-nTemp2;
                strTemp += GetCutZeroDouble(dgswjb);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");

                dgs = dgswjb;
            }
        }

        vecImg.push_back("<pbegin>所以个人独资企业最终整体缴税：");
        strTemp = "<p>增值税";
        strTemp += GetCutZeroDouble(dxgmzzs);
        strTemp += " + 经营所得个税";
        strTemp += GetCutZeroDouble(dgs);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dxgmzzs+dgs);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }
    else
    {
        int i = 1;
        vecBFH.push_back("<pbegin>不适合注册个人独资企业，是因为：");
        if (ngdcount != 1)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）合伙人/股东人数超过了1个人", i++);
            else
                strTemp.sprintf("<p>%d）合伙人/股东人数超过了1个人", i++);
            vecBFH.push_back(strTemp);
        }
        if (dxse > 5000000)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）年销售额超500万，建议注册一般纳税人有限公司", i++);
            else
                strTemp.sprintf("<p>%d）年销售额超500万，建议注册一般纳税人有限公司", i++);
            vecBFH.push_back(strTemp);
        }
        vecBFH.push_back("<p>。");
    }

    if (ngdcount!=1 && dxse<=5000000)
    {
        vecJYZT.push_back("合伙企业");
        vecImg.push_back(/*"<img>:/report/rep/hhqy.png"*/m_strHHQY);

        if (exgmzzs != ekgs_nojyzt) // 前面已经计算过增值税了
        {
            vecImg.push_back("<pbegin>合伙企业的增值税计算方法与");
            if (exgmzzs == ekgs_czgth)
                vecImg.push_back("<p>查账个体户");
            else if (exgmzzs == ekgs_grdz)
                vecImg.push_back("<p>个人独资企业");
            vecImg.push_back("<p>相同，所以其需要缴纳的增值税也为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dxgmzzs);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");
        }
        else
        {
            dxgmzzs = CalcXGMZZS(v, "合伙企业", vecImg);
            exgmzzs = ekgs_hhqy;
        }

        double dlr = 0.0;
        double dgs = 0.0;

        if (egs != ekgs_nojyzt)
        {
            vecImg.push_back("<pbegin>合伙企业的经营所得个税方法与");
            if (egs == ekgs_czgth)
            {
                vecImg.push_back("<p>查账个体户类似，区别在于");
                vecImg.push_back("<strong#121a87>不能");
                vecImg.push_back("<p>享受减半征收的优惠，所以其个税为查账个体户减半之前的个税：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dgswjb);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else if (egs == ekgs_grdz)
            {
                vecImg.push_back("<p>个人独资企业相同，所以其个税为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dgswjb);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }

            dgs = dgswjb;
        }
        else
        {
            egs = ekgs_hhqy;

            vecImg.push_back("<pbegin>接下来计算合伙企业的经营所得个税，第一步计算利润 = ");
            strTemp = "<p>销售额";
            strTemp += GetCutZeroDouble(dxse);
            strTemp += " - 增值税";
            strTemp += GetCutZeroDouble(dxgmzzs);
            strTemp += " - 成本费用";
            strTemp += GetCutZeroDouble(dcbfy);
            strTemp += " = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            dlr = dxse-dxgmzzs-dcbfy;
            strTemp += GetCutZeroDouble(dlr);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元，");
            if (dxse - dcbfy <= 0)
            {
                vecImg.push_back("<p>由于利润");
                vecImg.push_back("<p>≤0");
                vecImg.push_back("<p>，所以此时的经营所得个税为");
                vecImg.push_back("<strong#121a87>0");
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<p>结合上面合伙企业的5级差额累进税率表，利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元所处的税率挡位为");
                GetGTHSL_KCS(dlr, nTemp, nTemp2);
                strTemp = "<p>";
                strValue.sprintf("%d\%", nTemp);
                strTemp += strValue;
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>，扣除数为");
                strTemp = "<p>";
                strValue.sprintf("%d", nTemp2);
                strTemp += strValue;
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>，所以其经营所得个税 = ");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                strValue.sprintf(" × %d\% - %d = ", nTemp, nTemp2);
                strTemp += strValue;
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dgswjb  = dlr*nTemp/100-nTemp2;
                strTemp += GetCutZeroDouble(dgswjb);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");

                dgs = dgswjb;
            }
        }

        vecImg.push_back("<pbegin>所以合伙企业最终整体缴税：");
        strTemp = "<p>增值税";
        strTemp += GetCutZeroDouble(dxgmzzs);
        strTemp += " + 经营所得个税";
        strTemp += GetCutZeroDouble(dgs);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dxgmzzs+dgs);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }
    else
    {
        int i = 1;
        vecBFH.push_back("<pbegin>不适合注册合伙企业，是因为：");
        if (ngdcount == 1)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）合伙人/股东人数应该有多个人", i++);
            else
                strTemp.sprintf("<p>%d）合伙人/股东人数应该有多个人", i++);
            vecBFH.push_back(strTemp);
        }
        if (dxse > 5000000)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）年销售额超500万，建议注册一般纳税人有限公司", i++);
            else
                strTemp.sprintf("<p>%d）年销售额超500万，建议注册一般纳税人有限公司", i++);
            vecBFH.push_back(strTemp);
        }
        vecBFH.push_back("<p>。");
    }

    if (ngdcount!=1 && dxse<=5000000)
    {
        vecJYZT.push_back("小规模有限公司");
        vecImg.push_back(/*"<img>:/report/rep/xgmyxgs.png"*/m_strXGMYXGS);

        if (exgmzzs != ekgs_nojyzt) // 前面已经计算过小规模增值税了
        {
            vecImg.push_back("<pbegin>小规模有限公司的增值税计算方法与");
            if (exgmzzs == ekgs_czgth)
                vecImg.push_back("<p>查账个体户");
            else if (exgmzzs == ekgs_grdz)
                vecImg.push_back("<p>个人独资企业");
            else if (exgmzzs == ekgs_hhqy)
                vecImg.push_back("<p>合伙企业");
            vecImg.push_back("<p>相同，所以其需要缴纳的增值税也为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dxgmzzs);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");
        }
        else
        {
            dxgmzzs = CalcXGMZZS(v, "小规模有限公司", vecImg);
            exgmzzs = ekgs_xgm;
        }

        double dlr = 0.0;
        exgmsds = ekgs_xgm;

        vecImg.push_back("<pbegin>接下来计算小规模有限公司的企业所得税和分红个税，第一步计算利润 = ");
        strTemp = "<p>销售额";
        strTemp += GetCutZeroDouble(dxse);
        strTemp += " - 增值税";
        strTemp += GetCutZeroDouble(dxgmzzs);
        strTemp += " - 成本费用";
        strTemp += GetCutZeroDouble(dcbfy);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        dlr = dxse-dxgmzzs-dcbfy;
        strTemp += GetCutZeroDouble(dlr);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元，");
        if (dlr <= 0)
        {
            vecImg.push_back("<p>由于利润");
            vecImg.push_back("<p>≤0");
            vecImg.push_back("<p>，所以此时的企业所得税为");
            vecImg.push_back("<strong#121a87>0");
            vecImg.push_back("<p>元，相应的分红个税也为");
            vecImg.push_back("<strong#121a87>0");
            vecImg.push_back("<p>元。");

            dxgmsds = 0.0;
            dxgmfh  = 0.0;
        }
        else
        {
            if (dlr <= 3000000)
            {
                vecImg.push_back("<p>由于利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>未超300万，属于");
                vecImg.push_back("<p>小微企业");
                vecImg.push_back("<p>，所得税税率为");
                vecImg.push_back("<p>5%");
                vecImg.push_back("<p>，计算企业所得税 = ");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                strTemp += " × 5% = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dxgmsds = dlr*0.05;
                strTemp += GetCutZeroDouble(dxgmsds);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<p>由于利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>已超300万，所以要按一般企业");
                vecImg.push_back("<p>25%");
                vecImg.push_back("<p>的税率来计算所得税，计算企业所得税 = ");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                strTemp += " × 25% = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dxgmsds = dlr*0.25;
                strTemp += GetCutZeroDouble(dxgmsds);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }

            vecImg.push_back("<pbegin>缴完企业所得税之后的净利润为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(dxgmsds);
            strTemp += " = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            strTemp += GetCutZeroDouble(dlr-dxgmsds);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元，计算老板提取利润的分红个税为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr-dxgmsds);
            strTemp += " × 20% = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            dxgmfh = (dlr-dxgmsds)*0.2;
            strTemp += GetCutZeroDouble(dxgmfh);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");
        }

        vecImg.push_back("<pbegin>所以小规模有限公司最终整体缴税：");
        strTemp = "<p>增值税";
        strTemp += GetCutZeroDouble(dxgmzzs);
        strTemp += " + 企业所得税";
        strTemp += GetCutZeroDouble(dxgmsds);
        strTemp += " + 分红个税";
        strTemp += GetCutZeroDouble(dxgmfh);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dxgmzzs+dxgmsds+dxgmfh);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }
    else
    {
        int i = 1;
        vecBFH.push_back("<pbegin>不适合注册小规模有限公司，是因为：");
        if (ngdcount == 1)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）合伙人/股东人数应该有多个人", i++);
            else
                strTemp.sprintf("<p>%d）合伙人/股东人数应该有多个人", i++);
            vecBFH.push_back(strTemp);
        }
        if (dxse > 5000000)
        {
            if (i > 1)
                strTemp.sprintf("<p>；%d）年销售额超500万，需注册一般纳税人有限公司", i++);
            else
                strTemp.sprintf("<p>%d）年销售额超500万，需注册一般纳税人有限公司", i++);
            vecBFH.push_back(strTemp);
        }
        vecBFH.push_back("<p>。");
    }

    if (ngdcount != 1)
    {
        vecJYZT.push_back("一般纳税人有限公司");
        vecImg.push_back(/*"<img>:/report/rep/ybryxgs.png"*/m_strYBRYXGS);

        dybrzzs = CalcYBRZZS(v, "一般纳税人有限公司", vecImg);
        eybrzzs = ekgs_ybr;

        double dlr = 0.0;
        eybrsds = ekgs_1ryx;

        vecImg.push_back("<pbegin>接下来计算一般纳税人有限公司的企业所得税和分红个税，第一步计算利润 = ");
        strTemp = "<p>销售额";
        strTemp += GetCutZeroDouble(dxse);
        strTemp += " - 增值税";
        strTemp += GetCutZeroDouble(dybrzzs);
        strTemp += " - 成本费用";
        strTemp += GetCutZeroDouble(dcbfy);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        dlr = dxse-dybrzzs-dcbfy;
        strTemp += GetCutZeroDouble(dlr);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元，");
        if (dlr <= 0)
        {
            vecImg.push_back("<p>由于利润");
            vecImg.push_back("<p>≤0");
            vecImg.push_back("<p>，所以此时的企业所得税为");
            vecImg.push_back("<strong#121a87>0");
            vecImg.push_back("<p>元，相应的分红个税也为");
            vecImg.push_back("<strong#121a87>0");
            vecImg.push_back("<p>元。");

            dybrsds = 0.0;
            dybrfh  = 0.0;
        }
        else
        {
            if (dlr <= 3000000)
            {
                vecImg.push_back("<p>由于利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>未超300万，属于");
                vecImg.push_back("<p>小微企业");
                vecImg.push_back("<p>，所得税税率为");
                vecImg.push_back("<p>5%");
                vecImg.push_back("<p>，计算企业所得税 = ");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                strTemp += " × 5% = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dybrsds = dlr*0.05;
                strTemp += GetCutZeroDouble(dybrsds);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<p>由于利润");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>已超300万，所以要按");
                vecImg.push_back("<p>一般企业");
                vecImg.push_back("<p>25%");
                vecImg.push_back("<p>的税率来计算所得税，计算企业所得税 = ");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dlr);
                strTemp += " × 25% = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dybrsds = dlr*0.25;
                strTemp += GetCutZeroDouble(dybrsds);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }

            vecImg.push_back("<pbegin>缴完企业所得税之后的净利润为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(dybrsds);
            strTemp += " = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            strTemp += GetCutZeroDouble(dlr-dybrsds);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元，计算老板提取利润的分红个税为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr-dybrsds);
            strTemp += " × 20% = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            dybrfh = (dlr-dybrsds)*0.2;
            strTemp += GetCutZeroDouble(dybrfh);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");
        }

        vecImg.push_back("<pbegin>所以一般纳税人有限公司最终整体缴税：");
        strTemp = "<p>增值税";
        strTemp += GetCutZeroDouble(dybrzzs);
        strTemp += " + 企业所得税";
        strTemp += GetCutZeroDouble(dybrsds);
        strTemp += " + 分红个税";
        strTemp += GetCutZeroDouble(dybrfh);
        strTemp += " = ";
        vecImg.push_back(strTemp);
        strTemp = "<strong#121a87>";
        strTemp += GetCutZeroDouble(dybrzzs+dybrsds+dybrfh);
        vecImg.push_back(strTemp);
        vecImg.push_back("<p>元。");
    }
    else
        vecBFH.push_back("<pbegin>不适合注册一般纳税人有限公司，是因为：1）合伙人/股东人数应该有多个人。");

    if (ngdcount == 1)
    {
        vecJYZT.push_back("1人有限公司");
        vecImg.push_back(/*"<img>:/report/rep/1ryxgs.png"*/m_str1RYXGS);

        if (dxse <= 5000000) // 可以用小规模
        {
            vecImg.push_back("<pbegin>由于销售额未超");
            vecImg.push_back("<p>500万");
            vecImg.push_back("<p>，所以可以注册小规模的1人有限公司，");

            if (exgmzzs != ekgs_nojyzt) // 前面已经计算过增值税了
            {
                vecImg.push_back("<p>1人有限公司的增值税计算方法与");
                if (exgmzzs == ekgs_czgth)
                    vecImg.push_back("<p>查账个体户");
                else if (exgmzzs == ekgs_grdz)
                    vecImg.push_back("<p>个人独资企业");
                else if (exgmzzs == ekgs_hhqy)
                    vecImg.push_back("<p>合伙企业");
                else if (exgmzzs == ekgs_xgm)
                    vecImg.push_back("<p>小规模有限公司");

                vecImg.push_back("<p>相同，所以其需要缴纳的增值税也为");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dxgmzzs);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
                dxgmzzs = CalcXGMZZS(v, "1人有限公司", vecImg);
        }
        else
        {
            vecImg.push_back("<pbegin>由于销售额已超");
            vecImg.push_back("<p>500万");
            vecImg.push_back("<p>，所以要注册一般纳税人的1人有限公司，");

            if (eybrzzs != ekgs_nojyzt) // 前面已经计算过增值税了
            {
                vecImg.push_back("<p>1有限公司的增值税计算方法与一般纳税人有限公司");
                vecImg.push_back("<p>相同，所以其需要缴纳的增值税也为");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dybrzzs);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
                dybrzzs = CalcYBRZZS(v, "1人有限公司", vecImg); // 按一般人的方式计算增值税
        }

        double dlr = 0.0;
        if (dxse <= 5000000)
        {
            if (exgmsds != ekgs_nojyzt)
            {
                vecImg.push_back("<pbegin>小规模的1人有限公司，与前面的小规模有限公司，其企业所得税和分红个税的计算方式");
                vecImg.push_back("<p>相同");
                vecImg.push_back("<p>，所以其企业所得税为");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dxgmsds);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元，分红个税为");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dxgmfh);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<pbegin>接下来计算小规模1人有限公司的企业所得税和分红个税，第一步计算利润 = ");
                strTemp = "<p>销售额";
                strTemp += GetCutZeroDouble(dxse);
                strTemp += " - 增值税";
                strTemp += GetCutZeroDouble(dxgmzzs);
                strTemp += " - 成本费用";
                strTemp += GetCutZeroDouble(dcbfy);
                strTemp += " = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dlr = dxse-dxgmzzs-dcbfy;
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元，");
                if (dlr <= 0)
                {
                    vecImg.push_back("<p>由于利润");
                    vecImg.push_back("<p>≤0");
                    vecImg.push_back("<p>，所以此时的企业所得税为");
                    vecImg.push_back("<strong#121a87>0");
                    vecImg.push_back("<p>元，相应的分红个税也为");
                    vecImg.push_back("<strong#121a87>0");
                    vecImg.push_back("<p>元。");

                    dxgmsds = 0.0;
                    dxgmfh  = 0.0;
                }
                else
                {
                    if (dlr <= 3000000)
                    {
                        vecImg.push_back("<p>由于利润");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>未超300万，属于");
                        vecImg.push_back("<p>小微企业");
                        vecImg.push_back("<p>，所得税税率为");
                        vecImg.push_back("<p>5%");
                        vecImg.push_back("<p>，计算企业所得税 = ");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        strTemp += " × 5% = ";
                        vecImg.push_back(strTemp);
                        strTemp = "<strong#121a87>";
                        dxgmsds = dlr*0.05;
                        strTemp += GetCutZeroDouble(dxgmsds);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>元。");
                    }
                    else
                    {
                        vecImg.push_back("<p>由于利润");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>已超300万，所以要按一般企业");
                        vecImg.push_back("<p>25%");
                        vecImg.push_back("<p>的税率来计算所得税，计算企业所得税 = ");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        strTemp += " × 25% = ";
                        vecImg.push_back(strTemp);
                        strTemp = "<strong#121a87>";
                        dxgmsds = dlr*0.25;
                        strTemp += GetCutZeroDouble(dxgmsds);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>元。");
                    }

                    vecImg.push_back("<pbegin>缴完企业所得税之后的净利润为：");
                    strTemp = "<p>";
                    strTemp += GetCutZeroDouble(dlr);
                    strTemp += " - ";
                    strTemp += GetCutZeroDouble(dxgmsds);
                    strTemp += " = ";
                    vecImg.push_back(strTemp);
                    strTemp = "<strong#121a87>";
                    strTemp += GetCutZeroDouble(dlr-dxgmsds);
                    vecImg.push_back(strTemp);
                    vecImg.push_back("<p>元，计算老板提取利润的分红个税为：");
                    strTemp = "<p>";
                    strTemp += GetCutZeroDouble(dlr-dxgmsds);
                    strTemp += " × 20% = ";
                    vecImg.push_back(strTemp);
                    strTemp = "<strong#121a87>";
                    dxgmfh = (dlr-dxgmsds)*0.2;
                    strTemp += GetCutZeroDouble(dxgmfh);
                    vecImg.push_back(strTemp);
                    vecImg.push_back("<p>元。");
                }
            }

            vecImg.push_back("<pbegin>所以1人有限公司最终整体缴税：");
            strTemp = "<p>增值税";
            strTemp += GetCutZeroDouble(dxgmzzs);
            strTemp += " + 企业所得税";
            strTemp += GetCutZeroDouble(dxgmsds);
            strTemp += " + 分红个税";
            strTemp += GetCutZeroDouble(dxgmfh);
            strTemp += " = ";
            vecImg.push_back(strTemp);
            strTemp = "<strong#121a87>";
            strTemp += GetCutZeroDouble(dxgmzzs+dxgmsds+dxgmfh);
            vecImg.push_back(strTemp);
            vecImg.push_back("<p>元。");
        }
        else
        {
            if (eybrsds != ekgs_nojyzt)
            {
                vecImg.push_back("<pbegin>1人有限公司，与前面的一般纳税人有限公司，其企业所得税和分红个税的计算方式");
                vecImg.push_back("<p>相同");
                vecImg.push_back("<p>，所以其企业所得税为");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dybrsds);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元，分红个税为");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dybrfh);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
            else
            {
                vecImg.push_back("<pbegin>接下来计算1人有限公司的企业所得税和分红个税，第一步计算利润 = ");
                strTemp = "<p>销售额";
                strTemp += GetCutZeroDouble(dxse);
                strTemp += " - 增值税";
                strTemp += GetCutZeroDouble(dybrzzs);
                strTemp += " - 成本费用";
                strTemp += GetCutZeroDouble(dcbfy);
                strTemp += " = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                dlr = dxse-dybrzzs-dcbfy;
                strTemp += GetCutZeroDouble(dlr);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元，");
                if (dlr <= 0)
                {
                    vecImg.push_back("<p>由于利润");
                    vecImg.push_back("<p>≤0");
                    vecImg.push_back("<p>，所以此时的企业所得税为");
                    vecImg.push_back("<strong#121a87>0");
                    vecImg.push_back("<p>元，相应的分红个税也为");
                    vecImg.push_back("<strong#121a87>0");
                    vecImg.push_back("<p>元。");

                    dybrsds = 0.0;
                    dybrfh  = 0.0;
                }
                else
                {
                    if (dlr <= 3000000)
                    {
                        vecImg.push_back("<p>由于利润");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>未超300万，属于");
                        vecImg.push_back("<p>小微企业");
                        vecImg.push_back("<p>，所得税税率为");
                        vecImg.push_back("<p>5%");
                        vecImg.push_back("<p>，计算企业所得税 = ");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        strTemp += " × 5% = ";
                        vecImg.push_back(strTemp);
                        strTemp = "<strong#121a87>";
                        dybrsds = dlr*0.05;
                        strTemp += GetCutZeroDouble(dybrsds);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>元。");
                    }
                    else
                    {
                        vecImg.push_back("<p>由于利润");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>已超300万，所以要按");
                        vecImg.push_back("<p>一般企业");
                        vecImg.push_back("<p>25%");
                        vecImg.push_back("<p>的税率来计算所得税，计算企业所得税 = ");
                        strTemp = "<p>";
                        strTemp += GetCutZeroDouble(dlr);
                        strTemp += " × 25% = ";
                        vecImg.push_back(strTemp);
                        strTemp = "<strong#121a87>";
                        dybrsds = dlr*0.25;
                        strTemp += GetCutZeroDouble(dybrsds);
                        vecImg.push_back(strTemp);
                        vecImg.push_back("<p>元。");
                    }

                    vecImg.push_back("<pbegin>缴完企业所得税之后的净利润为：");
                    strTemp = "<p>";
                    strTemp += GetCutZeroDouble(dlr);
                    strTemp += " - ";
                    strTemp += GetCutZeroDouble(dybrsds);
                    strTemp += " = ";
                    vecImg.push_back(strTemp);
                    strTemp = "<strong#121a87>";
                    strTemp += GetCutZeroDouble(dlr-dybrsds);
                    vecImg.push_back(strTemp);
                    vecImg.push_back("<p>元，计算老板提取利润的分红个税为：");
                    strTemp = "<p>";
                    strTemp += GetCutZeroDouble(dlr-dybrsds);
                    strTemp += " × 20% = ";
                    vecImg.push_back(strTemp);
                    strTemp = "<strong#121a87>";
                    dybrfh = (dlr-dybrsds)*0.2;
                    strTemp += GetCutZeroDouble(dybrfh);
                    vecImg.push_back(strTemp);
                    vecImg.push_back("<p>元。");
                }

                vecImg.push_back("<pbegin>所以1人有限公司最终整体缴税：");
                strTemp = "<p>增值税";
                strTemp += GetCutZeroDouble(dybrzzs);
                strTemp += " + 企业所得税";
                strTemp += GetCutZeroDouble(dybrsds);
                strTemp += " + 分红个税";
                strTemp += GetCutZeroDouble(dybrfh);
                strTemp += " = ";
                vecImg.push_back(strTemp);
                strTemp = "<strong#121a87>";
                strTemp += GetCutZeroDouble(dybrzzs+dybrsds+dybrfh);
                vecImg.push_back(strTemp);
                vecImg.push_back("<p>元。");
            }
        }
    }
    else
        vecBFH.push_back("<pbegin>不适合注册1人有限公司，是因为：1）合伙人/股东人数超过了1个人。");

    vector<QString> vecContent;
    vecContent.push_back("<pbegin>根据输入的条件，可注册的经营主体类型有：");
    for (int i=0; i<vecJYZT.size(); ++i)
    {
        strTemp = "<strong>";
        strTemp += vecJYZT.at(i);
        vecContent.push_back(strTemp);
        if (i == vecJYZT.size()-1)
            vecContent.push_back("<p>。");
        else
            vecContent.push_back("<p>、");
    }
    for (int i=0; i<vecBFH.size(); ++i)
    {
        vecContent.push_back(vecBFH.at(i));
    }
    vecContent.push_back("<pbegin>");
    vecContent.push_back("<pbegin>不同经营主体各自需要缴纳的税种、一年的税负水平，以及相应的优劣势如下：");
    for (int i=0; i<vecImg.size(); ++i)
    {
        vecContent.push_back(vecImg.at(i));
    }

    for(const QString& part:vecContent)m_strList.append(part);
}
static double UpdateNoPriceItem(const QMap<QString,double>& v,QList<QStringList>& table,int nColumn){

    QString strTemp;
    double dfp = table[0][nColumn].toDouble();

    double dcb = 0.0;
    switch (nColumn)
    {
    case 2:
        dcb = dfp / 1.13;
        break;
    case 3:
        dcb = dfp / 1.09;
        break;
    case 4:
        dcb = dfp / 1.06;
        break;
    case 5:
        dcb = dfp / 1.03;
        break;
    case 6:
        dcb = dfp / 1.01;
        break;
    default: // 普票和不开票，成本部分空着
        break;
    }
    if (dcb > 0.0)
    {
        strTemp.sprintf("%.2f", dcb);
        CutDoubleStringTailZero(strTemp);
        table[1][nColumn]=strTemp;
    }
    else
        table[1][nColumn]="";

    double dzzs = 0.0;
    if ((v["general"]==1)) // 是一般纳税人，才可以抵扣增值税
    {
        switch (nColumn)
        {
        case 2:
            dzzs = dfp / 1.13 * 0.13;
            break;
        case 3:
            dzzs = dfp / 1.09 * 0.09;
            break;
        case 4:
            dzzs = dfp / 1.06 * 0.06;
            break;
        case 5:
            dzzs = dfp / 1.03 * 0.03;
            break;
        case 6:
            dzzs = dfp / 1.01 * 0.01;
            break;
        default:
            break;
        }
        if (dzzs > 0.0)
        {
            strTemp.sprintf("%.2f", dzzs);
            CutDoubleStringTailZero(strTemp);
            table[2][nColumn]=strTemp;
        }
        else
            table[2][nColumn]="";
    }
    else
        table[2][nColumn]="";

    double dfjs = 0.0;
    if ((v["general"]==1)) // 小规模或者小微企业可以享受附加税减半，普通的一般纳税人不能享受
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

        if ((v["incomeRate"]==5))
            dfjs *= 0.5;
        if (dfjs > 0.0)
        {
            strTemp.sprintf("%.2f", dfjs);
            CutDoubleStringTailZero(strTemp);
            table[3][nColumn]=strTemp;
        }
        else
            table[3][nColumn]="";
    }
    else
        table[3][nColumn]="";

    double dsds = 0.0;
    if (nColumn < 8) // 没有成本票的模式，就不能抵所得税
    {
        if ((v["general"]==1)) // 是一般纳税人，拿成本部分抵所得税，如果是取得的普通发票，那就是拿价税合计来抵所得税
        {
            if ((v["incomeRate"]==25))
                dsds = ((dcb>0.0)?(dcb-dfjs):dfp) * 0.25;
            else if ((v["incomeRate"]==15))
                dsds = ((dcb>0.0)?(dcb-dfjs):dfp) * 0.15;
            else if ((v["incomeRate"]==5))
                dsds = ((dcb>0.0)?(dcb-dfjs):dfp) * 0.05;
        }
        else // 小规模是拿价税合计来抵所得税
        {
            if ((v["incomeRate"]==25))
                dsds = dfp * 0.25;
            else if ((v["incomeRate"]==15))
                dsds = dfp * 0.15;
            else if ((v["incomeRate"]==5))
                dsds = dfp * 0.05;
        }
    }
    if (dsds > 0.0)
    {
        strTemp.sprintf("%.2f", dsds);
        CutDoubleStringTailZero(strTemp);
        table[4][nColumn]=strTemp;
    }
    else
        table[4][nColumn]="";

    double dsjzc = dfp - dzzs - dfjs - dsds;
    strTemp.sprintf("%.2f", dsjzc);
    CutDoubleStringTailZero(strTemp);
    table[5][nColumn]=strTemp;


    ;

    return dsjzc;
}
static double UpdatePriceItem(const QMap<QString,double>& v,QList<QStringList>& table,int nColumn,double dSale,double dSalezzs,double dSalefjs){

    QString strTemp;
    double dfp   = table[0][nColumn].toDouble();
    double dfpcb = 0.0;

    double dzzs = 0.0; // 应缴增值税，销项减掉进项之后的增值税税额
    double dfjs = 0.0; // 应缴附加税
    if ((v["general"]==1)) // 一般纳税人的增值税是销项减进项
    {
        switch (nColumn)
        {
        case 2: // 13%专票
            dzzs  = dSalezzs - dfp/1.13*0.13;
            dfpcb = dfp/1.13;
            break;
        case 3: // 9%专票
            dzzs  = dSalezzs - dfp/1.09*0.09;
            dfpcb = dfp/1.09;
            break;
        case 4: // 6%专票
            dzzs  = dSalezzs - dfp/1.06*0.06;
            dfpcb = dfp/1.06;
            break;
        case 5: // 3%专票
            dzzs  = dSalezzs - dfp/1.03*0.03;
            dfpcb = dfp/1.03;
            break;
        case 6: // 1%专票
            dzzs  = dSalezzs - dfp/1.01*0.01;
            dfpcb = dfp/1.01;
            break;
        default: // 普票和不开票
            dzzs  = dSalezzs;
            dfpcb = dfp;
            break;
        }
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
        if ((v["incomeRate"]==5))
            dfjs *= 0.5;
    }
    else // 小规模纳税人，进项不能抵扣
    {
        dzzs  = dSalezzs;
        dfjs  = dSalefjs;
        dfpcb = dfp;
    }
    strTemp.sprintf("%.2f", dzzs);
    CutDoubleStringTailZero(strTemp);
    table[1][nColumn]=strTemp;
    strTemp.sprintf("%.2f", dfjs);
    CutDoubleStringTailZero(strTemp);
    table[2][nColumn]=strTemp;

    double dlr = 0.0;
    if ((v["general"]==1))
    {
        if (nColumn <= 6)
        {
            dlr = (dSale-dSalezzs) /*- dzzs*/ - dfjs; // 利润
            if (nColumn != 9-1)
                dlr -= dfpcb;
        }
        else
        {
            dlr = dSale - dzzs - dfjs; // 利润
            if (nColumn != 9-1)
                dlr -= dfp;
        }
    }
    else
    {
        dlr = dSale - dzzs - dfjs;
        if (nColumn != 9-1)
            dlr -= dfp;
    }






































    strTemp.sprintf("%.2f", dlr);
    CutDoubleStringTailZero(strTemp);
    table[3][nColumn]=strTemp;

    double dsds = 0.0;
    if (dlr > 0.0) // 有利润才交企业所得税
    {
        if ((v["incomeRate"]==25))
            dsds = dlr * 0.25;
        else if ((v["incomeRate"]==15))
            dsds = dlr * 0.15;
        else if ((v["incomeRate"]==5))
            dsds = dlr * 0.05;
    }
    strTemp.sprintf("%.2f", dsds);
    CutDoubleStringTailZero(strTemp);
    table[4][nColumn]=strTemp;

    double djlr = 0.0; // 净利润
    if (dlr > 0.0)
        djlr = dlr - dsds;
    strTemp.sprintf("%.2f", djlr);
    CutDoubleStringTailZero(strTemp);
    table[5][nColumn]=strTemp;

    double dfh = 0.0; // 分红个税
    if (djlr > 0.0)
        dfh = djlr * 0.2;
    strTemp.sprintf("%.2f", dfh);
    CutDoubleStringTailZero(strTemp);
    table[6][nColumn]=strTemp;

    double dlbds = 0.0;
    dlbds = dSale - dzzs - dfjs - dsds - dfh - dfp;
    strTemp.sprintf("%.2f", dlbds);
    CutDoubleStringTailZero(strTemp);
    table[7][nColumn]=strTemp;


    ;

    return dlbds;
}
static void UpdateNoPrice(const QMap<QString,double>& v,QList<QStringList>& table,int& bestColumn){

    double dMinsjzc = 100000000.00; // 先设置一个超大的数
    int nMinColumn  = 0;


    for (int nColumn=2; nColumn<9; ++nColumn)
    {
        if (table[0][nColumn].isEmpty())
        {
            table[1][nColumn]="";
            table[2][nColumn]="";
            table[3][nColumn]="";
            table[4][nColumn]="";
            table[5][nColumn]="";
            ;
        }
        else
        {
            double dsjzc = UpdateNoPriceItem(v, table, nColumn);
            if (dsjzc < dMinsjzc)
            {
                dMinsjzc   = dsjzc;
                nMinColumn = nColumn;
            }
        }
    }

    if (nMinColumn != 0)
        bestColumn=nMinColumn;
}
static void UpdatePrice(const QMap<QString,double>& v,QList<QStringList>& table,int& bestColumn){

    double dMaxlbds = -100000000.0; // 老板到手，有没有可能为负数，有的，卖得比买的要便宜，就有可能到手为负数，先设置一个超级小的数
    int nMaxColumn  = 0;


    double dSale = v["salePrice"];
    if (dSale == 0.0) // 没有写销售价格，将所有表格清空，并设置默认颜色
    {
        for (int i=1; i<8; ++i)
        {
            for (int j=2; j<9; ++j)
            {
                table[i][j]="";

                if (i == 8-1)
                    ;
            }
        }
        return;
    }

    double dSalezzs = 0.0; // 销售环节的增值税
    double dSalefjs = 0.0; // 销售环节的附加税
    if ((v["general"]==1)) // 一般纳税人的情况下
    {
        switch (int(v["invoiceType"]))
        {
        case 0: // 13%发票
            dSalezzs = dSale / 1.13 * 0.13;
            break;
        case 1: // 9%发票
            dSalezzs = dSale / 1.09 * 0.09;
            break;
        case 2: // 6%发票
            dSalezzs = dSale / 1.06 * 0.06;
            break;
        case 3: // 免税发票，这种情况下，增值税和附加税都是0，不需要做处理
            break;
        default: // 增值税和附加税都是0，不需要做处理
            break;
        }

        switch (int(v["region"]))
        {
        case 0:
            dSalefjs = dSalezzs * 0.12;
            break;
        case 1:
            dSalefjs = dSalezzs * 0.1;
            break;
        case 2:
            dSalefjs = dSalezzs * 0.06;
            break;
        }
        if ((v["incomeRate"]==5))
            dSalefjs *= 0.5;
    }
    else // 小规模纳税人
    {
        switch (int(v["invoiceType"]))
        {
        case 0: // 普票未超30万，增值税和附加税都是0
            break;
        case 1: // 普票已超30万，按1个点缴纳
            dSalezzs = dSale / 1.01 * 0.01;
            break;
        case 2: // 3%专票
            dSalezzs = dSale / 1.03 * 0.03;
            break;
        case 3: // 1%专票
            dSalezzs = dSale / 1.01 * 0.01;
            break;
        case 4: // 免税发票，增值税和附加税都是0
            break;
        default:
            break;
        }
        switch (int(v["region"]))
        {
        case 0:
            dSalefjs = dSalezzs * 0.12 * 0.5;
            break;
        case 1:
            dSalefjs = dSalezzs * 0.1 * 0.5;
            break;
        case 2:
            dSalefjs = dSalezzs * 0.06 * 0.5;
            break;
        }
    }

    for (int j=2; j<9; ++j)
    {
        if (table[0][j].isEmpty()) // 供应商报价为空
        {
            table[1][j]="";
            table[2][j]="";
            table[3][j]="";
            table[4][j]="";
            table[5][j]="";
            table[6][j]="";
            table[7][j]="";
            ;
        }
        else
        {
            double dlbds = UpdatePriceItem(v, table, j, dSale, dSalezzs, dSalefjs);
            if (dlbds > dMaxlbds)
            {
                dMaxlbds   = dlbds;
                nMaxColumn = j;
            }
        }
    }

    if (nMaxColumn != 0)
        bestColumn=nMaxColumn;
}
void Procurement(const QMap<QString,double>& v,QList<QStringList>& table,int& bestColumn){
        for(int row=0;row<8;++row){QStringList cells;for(int col=0;col<9;++col)cells<<QString();table<<cells;}
        for(int col=2;col<9;++col){double quote=v.value("quote"+QString::number(col));if(quote>0)table[0][col]=QString::number(quote,'f',2);}
        if(v["withSale"]==1)UpdatePrice(v,table,bestColumn);else UpdateNoPrice(v,table,bestColumn);
    }
static void ReductionRatios(QList<QStringList>& table,int m_nUserCount){

    double dtotaltzje = 0.0;
    double dtotalsjje = 0.0;
    double dtotaljzje = 0.0;
    double dtotaldsje = 0.0;
    for (int i=0; i<m_nUserCount; ++i)
    {
        dtotaltzje += table[i][3].toDouble();
        dtotalsjje += table[i][5].toDouble();
        dtotaljzje += table[i][7].toDouble();
        dtotaldsje += table[i][8].toDouble();
    }

    QString strTemp;
    for (int i=0; i<m_nUserCount; ++i)
    {
        strTemp.sprintf("%.2f", table[i][3].toDouble()/dtotaltzje*100.0);
        CutDoubleStringTailZero(strTemp);
        strTemp += "\%";
        table[i][4]=strTemp;

        if (dtotalsjje == 0.0)
            table[i][6]="0%";
        else
        {
            strTemp.sprintf("%.2f", table[i][5].toDouble()/dtotalsjje*100.0);
            CutDoubleStringTailZero(strTemp);
            strTemp += "\%";
            table[i][6]=strTemp;
        }

        strTemp.sprintf("%d", i+1);
        table[i][0]=strTemp;
    }

    if (m_nUserCount > 0) // 陶良升于2025-11-17增加了这个判断
    {
        strTemp.sprintf("%.2f", dtotaltzje);
        CutDoubleStringTailZero(strTemp);
        table[m_nUserCount][3]=strTemp;
        strTemp.sprintf("%.2f", dtotalsjje);
        CutDoubleStringTailZero(strTemp);
        table[m_nUserCount][5]=strTemp;
        strTemp.sprintf("%.2f", dtotaljzje);
        CutDoubleStringTailZero(strTemp);
        table[m_nUserCount][7]=strTemp;
        strTemp.sprintf("%.2f", dtotaldsje);
        CutDoubleStringTailZero(strTemp);
        table[m_nUserCount][8]=strTemp;
        table[m_nUserCount][4]="100%";
        if (dtotalsjje == 0.0)
            table[m_nUserCount][6]="0%";
        else
            table[m_nUserCount][6]="100%";
    }
}
static void ReductionAmounts(const QMap<QString,double>& v,QList<QStringList>& table,int m_nUserCount){

    double dbl = v["reductionRate"];
    QString strTemp;
    double dtotaljzje = 0.0;
    for (int i=0; i<m_nUserCount; ++i)
    {
        double dtzje = table[i][3].toDouble();
        double djzje = dtzje*dbl/100.0;
        strTemp.sprintf("%.2f", djzje);
        CutDoubleStringTailZero(strTemp);
        if (strTemp == "0")
            strTemp.clear();
        table[i][7]=strTemp;

        table[i][9]="";

        dtotaljzje += djzje;
    }

    if (m_nUserCount > 0)
    {
        strTemp.sprintf("%.2f", dtotaljzje);
        CutDoubleStringTailZero(strTemp);
        table[m_nUserCount][7]=strTemp;


    }
}
static void ReductionCalculate(const QMap<QString,double>& v,QList<QStringList>& table,int m_nUserCount,QString& error){

    if (m_nUserCount == 0)
    {
        error = QString::fromUtf8("请先录入股东信息");
        return;
    }

    if (false)
    {
        error = QString::fromUtf8("请填写账面未分配利润金额");
        return;
    }



    QString strTemp;
    QString strValue, strValue2, strValue3, strValue4;
    bool bAllRJ = true;  // 是否所有股东都是认缴的
    // 不能所有股东的减资金额都为空；每个股东的减资金额，不能超过其投资金额；不能每个股东的减资比例都一致
    bool bAllZero = true;
    set<double> setAllBL;
    double dtotalsjjz = 0.0; // 所有人的实缴部分的减资
    for (int i=0; i<m_nUserCount; ++i)
    {
        double dtzje = table[i][3].toDouble();
        double djzje = table[i][7].toDouble();
        if (djzje > dtzje)
        {
            strTemp.sprintf("第 %d 个股东的减资金额超过了其投资金额，请重新填写", i+1);
            error=strTemp;
            return;
        }

        if (djzje > 0.0)
            bAllZero = false;

        double dbl = djzje/dtzje;
        if (setAllBL.find(dbl) == setAllBL.end())
            setAllBL.insert(dbl);

        dtotalsjjz += djzje - (dtzje-table[i][5].toDouble()); // 所有人的实缴部分的减资金额
    }

    if (bAllZero)
    {
        error = QString::fromUtf8("所有股东的减资金额均为0，无需进行评估");
        return;
    }

    if (setAllBL.size()==1 && (v["reductionMode"]==1))
    {
        error = QString::fromUtf8("所有股东的减资比例相同，请使用“等比例减资”进行计算");
        return;
    }

    if (table[m_nUserCount][6] != "0%")
        bAllRJ = false;



    QString strAllFH, strFH, strZCZRSD;
    double dTemp = 0.0;
    if ((v["reductionMode"]==0))
    {
        for (int i=0; i<m_nUserCount; ++i)
        {
            double dtzje = table[i][3].toDouble();
            double dsjje = table[i][5].toDouble();
            double djzje = table[i][7].toDouble();
            double ddsje = table[i][8].toDouble();
            strTemp = table[i][4];
            strTemp = strTemp.left(strTemp.length()-1);
            double dtzbl = strTemp.toDouble(); // 投资比例
            strTemp = table[i][6];
            strTemp = strTemp.left(strTemp.length()-1);
            double dsjbl = strTemp.toDouble(); // 实缴比例
            bool bgr     = (table[i][1] == "个人");
            strTemp.clear();

            if (djzje <= dtzje-dsjje) // 形式减资
            {
                if (ddsje == 0.0)
                    strTemp = "缴税为0。\n减的“认缴”部分，没有到手收益，不交税";
                else // 有获得收益
                {
                    if (bgr) // 个人
                    {
                        strValue.sprintf("%.2f", ddsje*0.2);
                        CutDoubleStringTailZero(strValue);
                        strTemp = "个税为" + strValue + "元。\n减的“认缴”部分，有获得收益，按到手金额的20%缴纳分红个税";
                    }
                    else // 公司
                    {
                        if (GetCutZeroDouble(v["retainedProfit"]).toDouble() > 0.0) // 要考虑分红的影响
                        {
                            if (dtotalsjjz > 0.0) // 当前公司股东形式减资，但是有其他股东实质减资，所以此股东没有分红
                            {
                                if (ddsje > 0.0)
                                {
                                    strValue.sprintf("%.2f", ddsje*0.25);
                                    CutDoubleStringTailZero(strValue);
                                    strValue2.sprintf("%.2f", ddsje*0.05);
                                    CutDoubleStringTailZero(strValue2);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "减的是“认缴”部分，但其他股东减了“实缴”部分，所以该股东不能参与分红，获得的到手收益，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue,strValue2});
                                }
                                else
                                {
                                    strTemp.sprintf("缴税为0。\n"
                                                    "减的是“认缴”部分，并且到手金额为0，无需缴税");
                                }
                            }
                            else // 所有人减的都是认缴的部分
                            {
                                double dallfh = GetCutZeroDouble(v["retainedProfit"]).toDouble()
                                        * (table[m_nUserCount][7].toDouble()/table[m_nUserCount][3].toDouble());
                                strAllFH.sprintf("%.2f", dallfh);
                                CutDoubleStringTailZero(strAllFH);
                                double dfh = 0.0;
                                if (bAllRJ) // 所有人都是认缴的，那么按照投资比例进行分红
                                    dfh = dallfh * dtzbl / 100.0;
                                else // 有人是实缴的，按照实缴比例分红
                                    dfh = dallfh * dsjbl / 100.0;
                                strFH.sprintf("%.2f", dfh);
                                CutDoubleStringTailZero(strFH);
                                if (ddsje > dfh)
                                {
                                    strValue.sprintf("%.2f", (ddsje-dfh)*0.25);
                                    CutDoubleStringTailZero(strValue);
                                    strValue2.sprintf("%.2f", (ddsje-dfh)*0.05);
                                    CutDoubleStringTailZero(strValue2);
                                    dTemp = ddsje - dfh;
                                    strZCZRSD.sprintf("%.2f", dTemp);
                                    CutDoubleStringTailZero(strZCZRSD);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "减的是“认缴”部分，有获得收益，先计算通过分红获得的收益：\n"
                                                    "所有股东的分红=未分配利润%s×(所有股东减资金额%s÷所有股东投资金额%s)=%s元，\n"
                                                    "当前股东的分红=所有股东分红%s×%s%s=%s元%s，该分红可享受免征，\n"
                                                    "剩余的%s-%s=%s，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue,strValue2,GetCutZeroDouble(v["retainedProfit"]),table[m_nUserCount][7],table[m_nUserCount][3],strAllFH,strAllFH,bAllRJ?"当前股东的持股比例":"当前股东的实缴比例",bAllRJ?(table[i][4]):(table[i][6]),strFH,bAllRJ?"(按持股比例分红)":"(按实缴比例分红)",table[i][8],strFH,strZCZRSD});
                                }
                                else
                                {
                                    strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                                    "减的是“认缴”部分，有获得收益，先计算通过分红可获得的最大收益：\n"
                                                    "所有股东的分红=未分配利润%s×(所有股东减资金额%s÷所有股东投资金额%s)=%s元，\n"
                                                    "当前股东的分红=所有股东分红%s×%s%s=%s元，\n"
                                                    "分红大于等于到手金额，所以到手金额可全部通过分红取得，可享受免征"),{GetCutZeroDouble(v["retainedProfit"]),table[m_nUserCount][7],table[m_nUserCount][3],strAllFH,strAllFH,bAllRJ?"当前股东的持股比例":"当前股东的实缴比例",bAllRJ?(table[i][4]):(table[i][6]),strFH});
                                }
                            }

                        }
                        else
                        {
                            strValue.sprintf("%.2f", ddsje*0.25);
                            CutDoubleStringTailZero(strValue);
                            strValue2.sprintf("%.2f", ddsje*0.05);
                            CutDoubleStringTailZero(strValue2);
                            strTemp = "该股东公司盈利情况下，如果是一般企业，缴企业所得税" + strValue + "元；如果是小微企业，缴所得税" + strValue2 + "元。\n"
                                      "减的是“认缴”部分，在没有“未分配利润”的情况下，有获得到手收益，将收益按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)";
                        }
                    }
                }
            }
            else // 实质减资
            {
                if (ddsje == 0.0) // 未获取收益
                {
                    if (GetCutZeroDouble(v["retainedProfit"]).toDouble() > 0.0) // 实质减资，有未分配利润的话，没有收益，会采取核定的方式
                    {
                        double dfh = GetCutZeroDouble(v["retainedProfit"]).toDouble()
                                * (djzje-(dtzje-dsjje)) / (table[m_nUserCount][5].toDouble());
                        strFH.sprintf("%.2f", dfh);
                        CutDoubleStringTailZero(strFH);

                        if (bgr)
                        {
                            dTemp = dfh * 0.2;
                            strValue.sprintf("%.2f", dTemp);
                            CutDoubleStringTailZero(strValue);
                            strValue2.sprintf("%.2f", djzje-(dtzje-dsjje));
                            CutDoubleStringTailZero(strValue2);
                            strTemp=OriginalText(QString::fromUtf8("一般情况下，缴税为0。\n"
                                            "有概率重新核定，缴个税%s元。\n"
                                            "该股东“实缴”部分减资%s元，在有未分配利润的情况下，会认为进行了分红，计算分红收益：\n"
                                            "该股东实缴部分减资金额%s÷所有股东实缴金额%s×未分配利润%s=%s元，\n"
                                            "再按20%缴纳分红个税"),{strValue,strValue2,strValue2,table[m_nUserCount][5],GetCutZeroDouble(v["retainedProfit"]),strFH});
                        }
                        else // 公司的情况下
                            strTemp = "一般情况下，缴税为0。\n"
                                      "减了“实缴”的部分，有未分配利润，到手金额为0，一般会重新核定，认为进行了分红，但居民企业之间分红免税，所以缴税为0";
                    }
                    else // 没有未分配利润
                    {
                        strTemp = "一般情况下，缴税为0。\n"
                                  "减了“实缴”部分，但没有利润，也没有到手收益，一般无需缴税，\n"
                                  "但要注意存在查账风险，即税局有可能会进一步确认，企业到底是“真亏”还是“假亏”，为何减了“实缴”部分，到手金额依旧不赚钱";
                    }
                }
                else // 有获得到手金额
                {
                    if (bgr)
                    {
                        double dsjjz = djzje-(dtzje-dsjje); // 实缴部分减资多少，实质减资的情况下，这个值是正数
                        strValue.sprintf("%.2f", dsjjz);
                        CutDoubleStringTailZero(strValue);
                        if (ddsje > dsjjz) // 有收益，是赚的
                        {
                            strValue2.sprintf("%.2f", (ddsje-dsjjz)*0.2);
                            CutDoubleStringTailZero(strValue2);
                            strValue3.sprintf("%.2f", ddsje-dsjjz);
                            CutDoubleStringTailZero(strValue3);
                            strTemp=OriginalText(QString::fromUtf8("缴个税%s元。\n"
                                            "该股东实缴部分减资%s元，到手收益%s元，收益大于成本，赚取了%s元，\n"
                                            "赚取的部分按20%缴纳个税"),{strValue2,strValue,table[i][8],strValue3});
                        }
                        else // 是亏的
                        {
                            if (GetCutZeroDouble(v["retainedProfit"]).toDouble() > 0.0)
                            {
                                double dfh = GetCutZeroDouble(v["retainedProfit"]).toDouble() * (djzje-(dtzje-dsjje)) / (table[m_nUserCount][5].toDouble());
                                strFH.sprintf("%.2f", dfh);
                                CutDoubleStringTailZero(strFH);
                                strValue2.sprintf("%.2f", dfh*0.2);
                                CutDoubleStringTailZero(strValue2);

                                strTemp=OriginalText(QString::fromUtf8("正常来讲，该股东的到手金额，未超过实缴部分的减资金额，个税一般为0\n"
                                                "但由于有未分配利润，有概率重新核定，缴个税%s元。\n"
                                                "重新核定分析：\n"
                                                "该股东“实缴”部分减资%s元，在有未分配利润的情况下，会认为进行了分红，计算分红收益：\n"
                                                "该股东实缴部分减资金额%s÷所有股东实缴金额%s×未分配利润%s=%s元，\n"
                                                "再按20%缴纳分红个税"),{strValue2,strValue,strValue,table[m_nUserCount][5],GetCutZeroDouble(v["retainedProfit"]),strFH});
                            }
                            else
                            {
                                strTemp = "一般情况下，缴税为0。\n"
                                          "减了“实缴”部分，但未分配利润小于等于0，而且到手金额也未赚到钱，一般无需缴税，\n"
                                          "但要注意存在查账风险，即税局有可能会进一步确认，企业到底是“真亏”还是“假亏”，为何减了“实缴”部分，到手金额依旧不赚钱";
                            }
                        }
                    }
                    else // 公司有到手金额
                    {
                        if (GetCutZeroDouble(v["retainedProfit"]).toDouble() > 0.0)
                        {
                            double dsjjz = djzje-(dtzje-dsjje);
                            strValue4.sprintf("%.2f", dsjjz);
                            CutDoubleStringTailZero(strValue4);
                            if (ddsje > dsjjz) // 到手金额超过了实缴部分的减资金额
                            {
                                double dfh = GetCutZeroDouble(v["retainedProfit"]).toDouble()
                                        * (djzje-(dtzje-dsjje)) / (table[m_nUserCount][5].toDouble());
                                strFH.sprintf("%.2f", dfh);
                                CutDoubleStringTailZero(strFH);
                                double dsy = ddsje - dsjjz;
                                strValue3.sprintf("%.2f", djzje-(dtzje-dsjje));
                                CutDoubleStringTailZero(strValue3);

                                if (dsy > dfh)
                                {
                                    strValue.sprintf("%.2f", (ddsje-dsjjz-dfh)*0.25);
                                    CutDoubleStringTailZero(strValue);
                                    strValue2.sprintf("%.2f", (ddsje-dsjjz-dfh)*0.05);
                                    CutDoubleStringTailZero(strValue2);
                                    dTemp = ddsje - dsjjz - dfh;
                                    strZCZRSD.sprintf("%.2f", dTemp);
                                    CutDoubleStringTailZero(strZCZRSD);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "该股东实缴部分减资%s元；\n"
                                                    "通过分红获得收益为：\n"
                                                    "该股东的分红=未分配利润%s×(该股东实缴部分减资金额%s÷所有股东实缴金额%s)=%s元，该分红可享受免征；\n"
                                                    "剩余的%s-%s-%s=%s，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue,strValue2,strValue4,GetCutZeroDouble(v["retainedProfit"]),strValue3,table[m_nUserCount][5],strFH,table[i][8],strValue4,strFH,strZCZRSD});
                                }
                                else
                                {
                                    strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                                    "该股东实缴部分减资%s元，\n"
                                                    "通过分红可获得的最大收益：\n"
                                                    "该股东的分红=未分配利润%s×(该股东实缴部分减资金额%s÷所有股东实缴金额%s)=%s元，\n"
                                                    "实缴部分的减资+该股东的分红，大于等于到手金额，所以到手金额无需缴税"),{strValue4,GetCutZeroDouble(v["retainedProfit"]),strValue3,table[m_nUserCount][3],strFH});
                                }
                            }
                            else // 到手金额未超过实缴部分的减资金额
                            {
                                strTemp.sprintf("该股东的到手金额，未超过实缴部分的减资金额，缴税一般为0\n"
                                                "由于有未分配利润，一般会重新核定，认为进行了分红，但居民企业之间分红免税，所以缴税为0");
                            }
                        }
                        else // 没有未分配利润
                        {
                            double dsjjz = djzje-(dtzje-dsjje);
                            strValue4.sprintf("%.2f", dsjjz);
                            CutDoubleStringTailZero(strValue4);
                            if (ddsje > dsjjz) // 到手金额超过了实缴部分的减资金额
                            {
                                strValue.sprintf("%.2f", (ddsje-dsjjz)*0.25);
                                CutDoubleStringTailZero(strValue);
                                strValue2.sprintf("%.2f", (ddsje-dsjjz)*0.05);
                                CutDoubleStringTailZero(strValue2);
                                strZCZRSD.sprintf("%.2f", ddsje-dsjjz);
                                CutDoubleStringTailZero(strZCZRSD);
                                strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                "该股东实缴部分减资%s元；\n"
                                                "剩余的%s-%s=%s，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue,strValue2,strValue4,table[i][8],strValue4,strZCZRSD});
                            }
                            else
                            {
                                strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                                "该股东实缴部分减资%s元，\n"
                                                "到手金额未超过实缴部分的减资金额，所以无需缴税"),{strValue4});
                            }
                        }
                    }
                }
            }

            table[i][9]=strTemp;
        }
    }

    if ((v["reductionMode"]==1)) // 不等比例减资
    {
        for (int i=0; i<m_nUserCount; ++i)
        {
            double dtzje = table[i][3].toDouble();
            double dsjje = table[i][5].toDouble();
            double djzje = table[i][7].toDouble();
            double ddsje = table[i][8].toDouble();
            double dsjjz = djzje - (dtzje-dsjje); // 有可能为负数的，为负数表示没有减到实缴的部分
            strTemp = table[i][4];
            strTemp = strTemp.left(strTemp.length()-1);
            double dtzbl = strTemp.toDouble(); // 投资比例
            strTemp = table[i][6];
            strTemp = strTemp.left(strTemp.length()-1);
            double dsjbl = strTemp.toDouble(); // 实缴比例
            bool bgr     = (table[i][1] == "个人");
            strTemp.clear();

            if (djzje == 0)
                continue;

            if (GetCutZeroDouble(v["retainedProfit"]).toDouble() > 0.0) // 有未分配利润，减资会认为发生了股权转让
            {
                if (bgr)
                {
                    if (ddsje == 0.0) // 有未分配利润，不等比例减资，会认为发生了股权转让，不管是形式减资还是实质减资
                    {
                        double dfh = GetCutZeroDouble(v["retainedProfit"]).toDouble() * djzje / (table[m_nUserCount][3].toDouble());
                        strFH.sprintf("%.2f", dfh);
                        CutDoubleStringTailZero(strFH);
                        strValue2.sprintf("%.2f", dfh*0.2);
                        CutDoubleStringTailZero(strValue2);
                        strTemp=OriginalText(QString::fromUtf8("不等比例减资相当于发生了股权转让，大概率会重新核定，缴个税%s元。\n"
                                        "重新核定分析：\n"
                                        "在有未分配利润的情况下，会认为进行了分红，计算分红收益：\n"
                                        "该股东减资金额%s÷所有股东投资金额%s×未分配利润%s=%s元，\n"
                                        "再按20%缴纳分红个税"),{strValue2,table[i][7],table[m_nUserCount][3],GetCutZeroDouble(v["retainedProfit"]),strFH});
                    }
                    else // 有到手收益
                    {
                        if (ddsje > dsjjz) // 到手收益超过了实缴减资金额
                        {
                            if (dsjjz > 0.0)
                            {
                                strValue.sprintf("%.2f", dsjjz);
                                CutDoubleStringTailZero(strValue);
                                strValue2.sprintf("%.2f", ddsje-dsjjz);
                                CutDoubleStringTailZero(strValue2);
                                strValue3.sprintf("%.2f", (ddsje-dsjjz)*0.2);
                                CutDoubleStringTailZero(strValue3);
                                strTemp=OriginalText(QString::fromUtf8("缴个税%s元。\n"
                                                "该股东实缴部分减资%s元，到手收益%s元，收益大于成本，赚取了%s元，\n"
                                                "赚取的部分按20%缴纳个税"),{strValue3,strValue,table[i][8],strValue2});
                            }
                            else // 减的全部是认缴的部分
                            {
                                strValue.sprintf("%.2f", ddsje*0.2);
                                CutDoubleStringTailZero(strValue);
                                strTemp=OriginalText(QString::fromUtf8("个税为%s元。\n"
                                                "减的“认缴”部分，有获得收益，按到手金额的20%缴纳分红个税"),{strValue});
                            }
                        }
                        else // 到手收益不及实缴减资金额
                        {
                            strValue.sprintf("%.2f", dsjjz);
                            CutDoubleStringTailZero(strValue);
                            strValue2.sprintf("%.2f", djzje/table[m_nUserCount][3].toDouble()*GetCutZeroDouble(v["retainedProfit"]).toDouble());
                            CutDoubleStringTailZero(strValue2);
                            strValue3.sprintf("%.2f", djzje/table[m_nUserCount][3].toDouble()*GetCutZeroDouble(v["retainedProfit"]).toDouble()*0.2);
                            CutDoubleStringTailZero(strValue3);
                            strTemp=OriginalText(QString::fromUtf8("到手金额%s元，未超过实缴减资金额%s元，在有未分配利润的情况下，有概率会认为到手金额不合理，会进行重新核定缴个税%s元。\n"
                                            "重新核定分析：\n"
                                            "在有未分配利润的情况下，会认为进行了分红，计算分红收益：\n"
                                            "该股东减资金额%s÷所有股东投资金额%s×未分配利润%s=%s元，\n"
                                            "再按20%缴纳分红个税"),{table[i][8],strValue,strValue3,table[i][7],table[m_nUserCount][3],GetCutZeroDouble(v["retainedProfit"]),strValue2});
                        }
                    }
                }
                else // 是公司的情况
                {
                    if (ddsje == 0.0) // 有未分配利润，不等比例减资，会认为发生了股权转让，不管是形式减资还是实质减资
                    {
                        strTemp.sprintf("缴税为0。\n"
                                        "不等比例减资相当于发生了股权转让，大概率会重新核定，在有未分配利润的情况下，会认为进行了分红，但居民企业之间分红免税，所以缴税为0");
                    }
                    else // 有到手收益
                    {
                        if (ddsje > dsjjz) // 到手收益超过了实缴减资金额
                        {
                            strValue.sprintf("%.2f", dsjjz);
                            CutDoubleStringTailZero(strValue);
                            strFH.sprintf("%.2f", djzje/table[m_nUserCount][3].toDouble()*GetCutZeroDouble(v["retainedProfit"]).toDouble());
                            CutDoubleStringTailZero(strFH);
                            if (dsjjz > 0.0)
                            {
                                if (ddsje-dsjjz > strFH.toDouble()) // 到手金额超过了分红
                                {
                                    strValue2.sprintf("%.2f", (ddsje-dsjjz-strFH.toDouble())*0.25);
                                    CutDoubleStringTailZero(strValue2);
                                    strValue3.sprintf("%.2f", (ddsje-dsjjz-strFH.toDouble())*0.05);
                                    CutDoubleStringTailZero(strValue3);
                                    strValue4.sprintf("%.2f", ddsje-dsjjz-strFH.toDouble());
                                    CutDoubleStringTailZero(strValue4);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "该股东实缴部分减资金额%s元；\n"
                                                    "通过分红获得的收益为：\n"
                                                    "该股东的分红=未分配利润%s×(该股东减资金额%s÷所有股东投资金额%s)=%s元，该分红可享受免征；\n"
                                                    "剩余的%s-%s-%s=%s，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue2,strValue3,strValue,GetCutZeroDouble(v["retainedProfit"]),table[i][7],table[m_nUserCount][3],strFH,table[i][8],strValue,strFH,strValue4});
                                }
                                else
                                {
                                    strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                                    "该股东实缴部分减资%s元，\n"
                                                    "通过分红可获得的最大收益：\n"
                                                    "该股东的分红=未分配利润%s×(该股东减资金额%s÷所有股东投资金额%s)=%s元，\n"
                                                    "实缴部分的减资+该股东的分红，大于等于到手金额，所以到手金额无需缴税"),{strValue,GetCutZeroDouble(v["retainedProfit"]),table[i][7],table[m_nUserCount][3],strFH});
                                }
                            }
                            else // 减的全部是认缴的部分
                            {
                                if (ddsje > strFH.toDouble()) // 到手金额超过了分红
                                {
                                    strValue2.sprintf("%.2f", (ddsje-strFH.toDouble())*0.25);
                                    CutDoubleStringTailZero(strValue2);
                                    strValue3.sprintf("%.2f", (ddsje-strFH.toDouble())*0.05);
                                    CutDoubleStringTailZero(strValue3);
                                    strValue4.sprintf("%.2f", ddsje-strFH.toDouble());
                                    CutDoubleStringTailZero(strValue4);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "减的是“认缴”部分，有获得收益，先计算通过分红获得的收益：\n"
                                                    "该股东的分红=未分配利润%s×(该股东减资金额%s÷所有股东投资金额%s)=%s元，该分红可享受免征；\n"
                                                    "剩余的%s-%s=%s，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue2,strValue3,GetCutZeroDouble(v["retainedProfit"]),table[i][7],table[m_nUserCount][3],strFH,table[i][8],strFH,strValue4});
                                }
                                else // 到手金额未超过分红
                                {
                                    strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                                    "减的是“认缴”部分，有获得收益，先计算通过分红获得的收益：\n"
                                                    "该股东的分红=未分配利润%s×(该股东减资金额%s÷所有股东投资金额%s)=%s元，\n"
                                                    "分红大于等于到手金额，所以到手金额可全部通过分红取得，可享受免征"),{GetCutZeroDouble(v["retainedProfit"]),table[i][7],table[m_nUserCount][3],strFH});
                                }
                            }
                        }
                        else // 到手收益不及实缴减资金额
                        {
                            strValue.sprintf("%.2f", dsjjz);
                            CutDoubleStringTailZero(strValue);
                            strTemp=OriginalText(QString::fromUtf8("该股东的到手金额，未超过实缴部分的减资金额%s元，缴税一般为0\n"
                                            "由于有未分配利润，一般会重新核定，认为进行了分红，但居民企业之间分红免税，所以缴税为0"),{strValue});
                        }
                    }
                }
            }
            else // 未分配利润小于等于0，是亏的
            {
                if (bgr)
                {
                    if (ddsje == 0.0) // 没有未分配利润，不等比例减资，会认为发生了股权转让，不管是形式减资还是实质减资
                    {
                        strTemp.sprintf("一般情况下，缴税为0。\n"
                                        "没有未分配利润，也没有到手收益，一般无需缴税，\n"
                                        "但要注意存在查账风险，即税局有可能进一步确认，企业到底是“真亏”还是“假亏”，为何减资没有任何到手收益");
                    }
                    else // 有到手收益
                    {
                        if (ddsje > dsjjz) // 到手收益超过了实缴减资金额
                        {
                            if (dsjjz > 0.0)
                            {
                                strValue.sprintf("%.2f", dsjjz);
                                CutDoubleStringTailZero(strValue);
                                strValue2.sprintf("%.2f", ddsje-dsjjz);
                                CutDoubleStringTailZero(strValue2);
                                strValue3.sprintf("%.2f", (ddsje-dsjjz)*0.2);
                                CutDoubleStringTailZero(strValue3);
                                strTemp=OriginalText(QString::fromUtf8("缴个税%s元。\n"
                                                "该股东实缴部分减资%s元，到手收益%s元，收益大于成本，赚取了%s元，\n"
                                                "赚取的部分按20%缴纳个税"),{strValue3,strValue,table[i][8],strValue2});
                            }
                            else // 减的全部是认缴的部分
                            {
                                strValue.sprintf("%.2f", ddsje*0.2);
                                CutDoubleStringTailZero(strValue);
                                strTemp=OriginalText(QString::fromUtf8("个税为%s元。\n"
                                                "减的“认缴”部分，有获得收益，按到手金额的20%缴纳分红个税"),{strValue});
                            }
                        }
                        else // 到手收益不及实缴减资金额
                        {
                            strTemp.sprintf("一般情况下，缴税为0。\n"
                                            "减了“实缴”部分，但未分配利润小于等于0，而且到手金额也未赚到钱，一般无需缴税，\n"
                                            "但要注意存在查账风险，即税局有可能进一步确认，企业到底是“真亏”还是“假亏”，为何减了“实缴”部分，到手金额依旧不赚钱");
                        }
                    }
                }
                else // 是公司的情况
                {
                    if (ddsje == 0.0) // 没有未分配利润，不等比例减资，会认为发生了股权转让，不管是形式减资还是实质减资
                    {
                        strTemp.sprintf("缴税为0。\n"
                                        "没有未分配利润，也没有到手收益，一般无需缴税，\n"
                                        "但要注意存在查账风险，即税局有可能进一步确认，企业到底是“真亏”还是“假亏”，为何减资没有任何到手收益");
                    }
                    else // 有到手收益
                    {
                        strValue.sprintf("%.2f", dsjjz);
                        CutDoubleStringTailZero(strValue);
                        if (ddsje > dsjjz) // 到手收益超过了实缴减资金额
                        {
                            if (dsjjz > 0.0)
                            {
                                if (ddsje > dsjjz) // 到手金额超过了分红
                                {
                                    strValue2.sprintf("%.2f", (ddsje-dsjjz)*0.25);
                                    CutDoubleStringTailZero(strValue2);
                                    strValue3.sprintf("%.2f", (ddsje-dsjjz)*0.05);
                                    CutDoubleStringTailZero(strValue3);
                                    strValue4.sprintf("%.2f", ddsje-dsjjz);
                                    CutDoubleStringTailZero(strValue4);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "该股东实缴部分减资金额%s元；\n"
                                                    "剩余的%s-%s=%s，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue2,strValue3,strValue,table[i][8],strValue,strValue4});
                                }
                                else
                                {
                                    strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                                    "该股东实缴部分减资%s元，\n"
                                                    "实缴部分的减资，大于等于到手金额，所以到手金额无需缴税"),{strValue});
                                }
                            }
                            else // 减的全部是认缴的部分
                            {
                                if (ddsje > 0.0) // 有到手金额
                                {
                                    strValue2.sprintf("%.2f", ddsje*0.25);
                                    CutDoubleStringTailZero(strValue2);
                                    strValue3.sprintf("%.2f", ddsje*0.05);
                                    CutDoubleStringTailZero(strValue3);
                                    strTemp=OriginalText(QString::fromUtf8("该股东公司盈利情况下，如果是一般企业，缴企业所得税%s元；如果是小微企业，缴所得税%s元。\n"
                                                    "减的是“认缴”部分，有获得收益%s元，需按资产转让所得缴纳企业所得税(一般企业税率25%，小微企业5%)"),{strValue2,strValue3,table[i][8]});
                                }
                                else // 没有到手金额
                                {
                                    strTemp.sprintf("缴税为0。\n"
                                                    "减的是“认缴”部分，也没有到手收益，也没有利润，一般无需缴税");
                                }
                            }
                        }
                        else // 到手收益不及实缴减资金额
                        {
                            strTemp=OriginalText(QString::fromUtf8("缴税为0。\n"
                                            "该股东实缴部分减资%s元，\n"
                                            "到手金额未超过实缴部分的减资金额，所以无需缴税"),{strValue});
                        }
                    }
                }
            }

            table[i][9]=strTemp;
        }
    }


}
void CapitalReduction(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QString& error){
        for(int row=0;row<=records.size();++row){QStringList cells;for(int col=0;col<10;++col)cells<<QString();table<<cells;}
        for(int i=0;i<records.size();++i){
            const auto& record=records[i];
            table[i][1]=record["ownerType"]==0?QString::fromUtf8("个人"):QString::fromUtf8("公司");
            table[i][2]=QString::fromUtf8("股东 %1").arg(i+1);
            table[i][3]=QString::number(record["investment"],'f',2);table[i][5]=QString::number(record["paid"],'f',2);
            table[i][7]=QString::number(v["reductionMode"]==0?record["investment"]*v["reductionRate"]/100:record["reduction"],'f',2);
            table[i][8]=QString::number(record["received"],'f',2);
        }
        if(v["reductionMode"]==0)ReductionAmounts(v,table,records.size());
        ReductionRatios(table,records.size());ReductionCalculate(v,table,records.size(),error);
    }
}
