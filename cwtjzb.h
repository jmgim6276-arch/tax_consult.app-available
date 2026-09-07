#ifndef CWTJZB_H
#define CWTJZB_H

#include "cwtjbase.h"
#include "cwtjms.h"
#include <vector>
#include <set>
using namespace std;

// 财务体检的一些指标的分析
class CWTJ_ZB
{
public:
    // 资产类要重点关注的是货币资金、应收账款、存货、其他应收款；固定资产、在建工程、无形资产和商誉、长期股权投资
    QString GetZCZBFX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    // 得到负债类的指标分析
    QString GetFZZBFX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    // 得到利润表的指标分析
    QString GetLRB_SRCBFX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    // 得到所有者权益类的指标分析
    QString GetSYZQYFX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    // 得到流动比率的解释
    QString GetLDBLFX(double dbl, double dch_qm, ENUM_CWTJ_HY ehy);

    // 得到流动比率的合理值
    QString GetLDBL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到速动比率的解释
    QString GetSDBLFX(double dbl, ENUM_CWTJ_HY ehy);

    // 得到速动比率的合理值
    QString GetSDBL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到资产负债率的解释
    QString GetZCFZLFX(double dbl, ENUM_CWTJ_HY ehy);

    // 得到资产负债率的合理值
    QString GetZCFZL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到流动比率的定义
    QString GetLDBLDY();

    // 得到速动比率的定义
    QString GetSDBLDY();

    // 得到资产负债率的定义
    QString GetZCFZLDY();

    // 得到所有者权益分析的标题
    QString GetSYZQY_Title(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到收入端的标题
    QString GetSRD_Title(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到净利润的描述
    QString GetJLR_MS(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到毛利率的分析
    QString GetMLL_FX(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到利润率的分析
    QString GetLRL_FX(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到净利率的分析
    QString GetJLL_FX(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到不同行业毛利率的合理值
    QString GetMLL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到不同行业的利润率的合理值
    QString GetLRL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到不同行业的净利率的合理值
    QString GetJLL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到净资产收益率的合理值
    QString GetJZCSYL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到应收账款周转率的合理值
    QString GetYSZKZZL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到存货周转率的合理值
    QString GetCHZZL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到营业费用率的合理值
    QString GetYYFYL_HLZ(ENUM_CWTJ_HY ehy);

    // 得到费用收入比的合理值
    QString GetFYSRB_HLZ(ENUM_CWTJ_HY ehy);

    // 得到不同行业的投资收益占比的合理值
    QString GetTZSYZB_HLZ(ENUM_CWTJ_HY ehy);

    // 得到不同行业利息保障倍数的合理值
    QString GetLXBZBS_HLZ(ENUM_CWTJ_HY ehy);

    // 得到指标变化情况
    QString GetZB_Change(QString strName, double dbq, double dsq);

    // 得到流动比例的评价
    QString GetLDBL_PJ(CWBB& cwbb, double dldbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到速动比率的评价
    QString GetSDBL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到资产负债率的评价
    QString GetZCFZL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到毛利率的评价
    QString GetMLL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到利润率的评价
    QString GetLRL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到净利率的评价
    QString GetJLL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到净资产收益率的评价
    QString GetJZCSYL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到应收账款周转率的评价
    QString GetYSZKZZL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到存货周转率的评价
    QString GetCHZZL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到营业费用率的评价
    QString GetYYFYL_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到费用收入比的评价
    QString GetFYSRB_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到投资收益占比的评价
    QString GetTZSYZB_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到利息保障倍数的评价
    QString GetLXBZBS_PJ(CWBB& cwbb, double dbl, bool bHaveSQ, double dsq, ENUM_CWTJ_HY ehy);

    // 得到财务报表的优点
    void GetAdvantage(CWBB& cwbb, vector<ENUM_CWBB_TD>& vecAdv, ENUM_CWTJ_HY ehy);

    // 得到财务报表的问题和风险
    void GetWeakness(CWBB& cwbb, vector<ENUM_CWBB_TD>& vecAdv, ENUM_CWTJ_HY ehy);

    // 得到优点的极简描述
    QString GetAdvJJMS(CWBB& cwbb, ENUM_CWBB_TD etd, ENUM_CWTJ_HY ehy);

    // 得到风险的极简描述
    QString GetWeakJJMS(CWBB& cwbb, ENUM_CWBB_TD etd, ENUM_CWTJ_HY ehy);

    // 得到风险应对的极简描述
    QString GetWeakYDJJMS(CWBB& cwbb, ENUM_CWBB_TD etd, ENUM_CWTJ_HY ehy);

    // 得到优点的极简描述
    QString GetAdvMS(CWBB& cwbb, ENUM_CWBB_TD etd, ENUM_CWTJ_HY ehy);

    // 得到风险的极简描述
    QString GetWeakMS(CWBB& cwbb, ENUM_CWBB_TD etd, ENUM_CWTJ_HY ehy);

    // 得到风险应对的极简描述
    QString GetWeakYDMS(CWBB& cwbb, ENUM_CWBB_TD etd, ENUM_CWTJ_HY ehy);

    // 得到最终结尾总结
    QString GetEnding(CWBB& cwbb, ENUM_CWTJ_HY ehy);

    // 得到结尾的一句话极简描述
    QString GetEndingJJMS(CWBB& cwbb, ENUM_CWBB_ZJ ezj, ENUM_CWTJ_HY ehy);

    // 得到结尾的应对方式
    QString GetEndingYDMS(CWBB& cwbb, ENUM_CWBB_ZJ ezj, ENUM_CWTJ_HY ehy);

    // 得到结尾的劣势描述
    QString GetEndingWeakMS(CWBB& cwbb, set<ENUM_CWBB_ZJ>& setWeak, ENUM_CWTJ_HY ehy);

private:
    QString GetHBZJ_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetYSZK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetCH_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetQTYSK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetGDZC_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetZJGC_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetWXZC_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetCQDTFY_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetJRZC_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetYFZK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetYFZGXC_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetHTFZ_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetDYSDSFZ_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetYJSJ_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetQTYFK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetQTYJK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetYuSZK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetDQJK_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetSSZB_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetWFPLR_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetQTZHSY_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetZXCB_FX(CWBB& cwbb, ZCFZB_Item& item, ENUM_CWTJ_HY ehy);

    QString GetYYSR_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetOtherSY_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetYYCB_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetSJJFJ_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetXSFY_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetGLFY_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetCWFY_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetYFFY_FX(CWBB& cwbb, QString strName, double dbq, double dsq, double dBQTotal, ENUM_CWTJ_HY ehy);

    QString GetSRCB_Name(int nType);

    // nFindType为1：找变动最大的那个；
    // 为2：找对利润增长贡献最大的那个
    // 为3：找对利润下降贡献最大的那个
    // nExcept：排除某一项
    int GetSRCB_BDType(CWBB& cwbb, int nFindType, int nExcept, bool& bAdd);

    // nFindType为1：找占比最大的那个；
    // 为2：找对利润为正贡献最大的那个
    // 为3：找对利润为负贡献最大的那个
    int GetSRCB_ZBType(CWBB& cwbb, int nFindType, bool& bAdd, double& dValue, int nExcept=0);
private:
    int GetRandomInt(int nMax);
};

#endif // CWTJZB_H
