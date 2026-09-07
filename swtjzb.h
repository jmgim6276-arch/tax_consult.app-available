#ifndef SWTJZB_H
#define SWTJZB_H

#include "cwtjbase.h"
#include "cwtjms.h"
#include <vector>
#include <set>
using namespace std;

class SWTJ_ZB
{
public:
    // 得到综合分析的风险指标
    bool GetZHFXZB(CWBB& cwbb, SWFX_RESULT& swfxresult, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx, ENUM_CWBB_DQ edq);

    // 得到利润参数的综合分析
    QString GetLRCS_ZHFX(CWBB& cwbb, ENUM_SW_FXDJ& efxdj,
                         ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 其他收益、投资收益、净敞口套期收益、公允价值变动收益、信用减值损失、资产减值损失、资产处置收益
    QString GetLRCS_FX(CWBB& cwbb, QString strName, QString strKSName, double dValue);

    // 利润参数对应的资产情况
    void GetLRCS_ZCQK(bool bYuan, QString strName, double dqm, QString& strMS, int& nKMCount);

    // 得到其他收益的分析
    void GetQTSY_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到投资收益的分析
    void GetTZSY_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到公允价值变动收益的分析
    // 情况：持有的交易性金融资产（或投资性房地产等）期末升值，确认了+10万的公允价值变动收益。
    // 会计处理：
    // 利润表中“公允价值变动收益”科目增加10万。
    // 这导致会计利润增加了10万。
    // 税务处理：
    // 税务局认为，这项资产只是“纸上富贵”，公司并没有真正出售它，没有实际现金流入，因此这笔10万的收益是未实现的收益。
    // 在计算应纳税所得额时，这笔收益不能计入。所以需要将会计利润中这10万的“水分”挤掉。
    // 因此，需要纳税调减10万。（即：应纳税所得额 = 会计利润 - 10万）
    // 正数调减、负数调增
    void GetGYJZBDSY_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到信用减值损失的分析
    // 情况一：信用减值损失为负数（代表计提了损失，即“-10万”）
    // 会计处理：利润表中显示为负值（如：信用减值损失 -10万），这减少了会计利润。
    // 税务处理：这笔计提的损失是预估的，税法不认可。因此，为了还原回税务口径，需要纳税调增。
    // 调整方向：调增
    // 逻辑：会计上多扣了10万费用（税法不认可），所以计算税款时要把它加回来
    //
    // 情况二：信用减值损失为正数（代表转回了以前年度计提的损失，即“+5万”）
    // 会计背景：之前计提坏账时，借记了“信用减值损失”（减少利润）。后来情况好转（如：预计无法收回的客户突然还款了），原来计提的坏账准备就不再需要，需要转回。
    // 会计处理：利润表中显示为正值（如：信用减值损失 +5万），这增加了会计利润。
    // 税务处理：
    // 当初计提这笔损失时（比如是在2022年），税务上已经做了纳税调增（增加了2022年的应税所得）。
    // 现在会计上转回了，相当于说之前多虑了，利润又增加了5万。
    // 但站在税务局的角度：当初我没让你扣这5万，所以你也没少交税。现在这笔钱收回来了，是正常的收款，不应该再额外增加你的利润来交税，因为这笔收入本质上已经在你的应收账款里了。
    // 因此，为了匹配税务口径，需要将这5万的转回收益从会计利润中扣除。
    // 调整方向：调减
    // 逻辑：会计上因为这5万的转回增加了利润，但税法认为这不属于应税收益，所以要把它减掉
    void GetXYJZSS_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到资产减值损失的分析
    // “资产减值损失”：是资产价值下降的费用科目。它在价值下跌的时点使用，记录的是“持有损失”。
    // “资产处置损益”：是资产处置环节的损益科目。它在最终出售或报废的时点使用，记录的是“处置损失”（或利得），这个损失是资产的账面价值与售价之间的差额。
    // 假设公司有一台设备，原值100万，已计提折旧20万，账面价值80万；年底发现该设备发生减值，可收回金额仅为50万；在当年利润表中，“资产减值损失”科目会显示 -30万，从而减少当期利润
    // 假设第二年公司以40万的价格将该设备出售（发生实际损失10万），利润表会显示“资产处置损益 -10万”
    // 最终结论：是正数，代表转回收益，汇算清缴时做调减；是负数，代表损失，汇算清缴时做调增
    void GetZCJZSS_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到资产处置收益的分析
    void GetZCCZSY_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到净敞口套期收益的分析
    void GetJCKTQSY_FX(CWBB& cwbb, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到应交税费的综合评估
    QString GetYJSF_ZHFX(CWBB& cwbb, ENUM_SW_FXDJ& efxdj,
                         ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到应交税费的风险描述
    bool GetYJSF_FXMS(CWBB& cwbb, QStringList& lstTitle, QStringList& lstSubTitle, vector<QStringList>& vecMS,
                      ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到资产类的综合分析
    QString GetZC_ZHFX(CWBB& cwbb, ENUM_SW_FXDJ& efxdj,
                       ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到金融类资产的风险分析
    QStringList GetZC_FXMS(CWBB& cwbb, QString strName, double dqc, double dqm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到存货的风险描述
    QStringList GetCH_FXMS(CWBB& cwbb, double dch_qc, double dch_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到固定资产的风险描述
    QStringList GetGDZC_FXMS(CWBB& cwbb, double dgdzc_qc, double dgdzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到只有固定资产的风险描述
    QStringList GetOnlyGDZC_FXMS(CWBB& cwbb, double dgdzc_qc, double dgdzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到带累计折旧的固定资产的风险描述
    QStringList GetZjGDZC_FXMS(CWBB& cwbb, double dgdzc_qc, double dgdzc_qm, double dgdzcyj_qc, double dgdzcyj_qm, double dljzj_qc, double dljzj_qm,
                               ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到无形资产的风险描述
    QStringList GetWXZC_FXMS(CWBB& cwbb, double dwxzc_qc, double dwxzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到递延所得税资产的风险描述
    QStringList GetDYSDSZC_FXMS(CWBB& cwbb, double ddysdszc_qc, double ddysdszc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到长期股权投资的风险描述
    QStringList GetCQGQTZ_FXMS(CWBB& cwbb, double dcqgqtz_qc, double dcqgqtz_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到交易性金融资产的风险描述
    QStringList GetJYXJRZC_FXMS(CWBB& cwbb, double djyxjrzc_qc, double djyxjrzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到以公允价值计量且其变动计入当期损益的金融资产的风险描述
    QStringList GetJRZC_FXMS(CWBB& cwbb, double djrzc_qc, double djrzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到债权投资的风险描述
    QStringList GetZQTZ_FXMS(CWBB& cwbb, double dzqtz_qc, double dzqtz_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到其他债权投资的风险描述，变动跟所有者权益中的“其他综合收益”相关
    QStringList GetQTZQTZ_FXMS(CWBB& cwbb, double dqtzqtz_qc, double dqtzqtz_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到其他权益工具投资的风险描述，变动跟所有者权益中的“其他综合收益”相关
    QStringList GetQTQYGJTZ_FXMS(CWBB& cwbb, double dqtqygjtz_qc, double dqtqygjtz_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到衍生金融资产的风险描述
    QStringList GetYSJRZC_FXMS(CWBB& cwbb, double dysjrzc_qc, double dysjrzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到应收股利的风险描述
    QStringList GetYSGL_FXMS(CWBB& cwbb, double dysgl_qc, double dysgl_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到应收利息的风险描述
    QStringList GetYSLX_FXMS(CWBB& cwbb, double dyslx_qc, double dyslx_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到其他非流动金融资产的风险描述
    QStringList GetQTFLDJRZC_FXMS(CWBB& cwbb, double dqtfldjrzc_qc, double dqtfldjrzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到可供出售金融资产的风险描述
    QStringList GetKGCSJRZC_FXMS(CWBB& cwbb, double dkgcsjrzc_qc, double dkgcsjrzc_qm, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到所有者的整体风险描述
    QString GetSYZ_ZHFX(CWBB& cwbb, ENUM_SW_FXDJ& efxdj,
                        ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到实收资本的风险描述
    QStringList GetSSZB_FXMS(CWBB& cwbb, double dsszb_qc, double dsszb_qm, QString& strTitle, QString& strSubTitle, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到资本公积的风险描述
    QStringList GetZBGJ_FXMS(CWBB& cwbb, double dzbgj_qc, double dzbgj_qm, QString& strTitle, QString& strSubTitle, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到未分配利润的风险描述，有可能出现负数
    QStringList GetWFPLR_FXMS(CWBB& cwbb, double dwfplr_qc, double dwfplr_qm, QString& strTitle, QString& strSubTitle, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到盈余公积的风险描述
    QStringList GetYYGJ_FXMS(CWBB& cwbb, double dyygj_qc, double dyygj_qm, QString& strTitle, QString& strSubTitle, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到其他综合收益的风险描述，有可能出现负数
    QStringList GetQTZHSY_FXMS(CWBB& cwbb, double dqtzhsy_qc, double dqtzhsy_qm, QString& strTitle, QString& strSubTitle, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到专项储备的风险描述
    QStringList GetZXCB_FXMS(CWBB& cwbb, double dzxcb_qc, double dzxcb_qm, QString& strTitle, QString& strSubTitle, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到收入、成本部分的税务风险总结
    QString GetSRCB_ZJ(CWBB& cwbb, ENUM_SW_FXDJ& efxdj, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到收入、成本的风险描述
    QStringList GetSRCB_FXMS(CWBB& cwbb, ENUM_CWBB_SRCB_SWFX ezb, ENUM_CWBB_QYLX eqylx);

    // 得到收入、成本的风险主题
    QString GetSRCB_Title(ENUM_CWBB_SRCB_SWFX ezb);

    // 得到收入、成本的副标题
    QString GetSRCB_SubTitle(CWBB& cwbb, ENUM_CWBB_SRCB_SWFX ezb, ENUM_CWTJ_HY ehy);

    // 得到收入成本相关的税务风险指标
    bool GetSRCB_FXZB(CWBB& cwbb, vector<ENUM_CWBB_SRCB_SWFX>& vecZB, ENUM_CWTJ_HY ehy);

    // 得到往来款的综合分析，应收账款、预付账款、其他应收款、应付账款、预收账款、其他应付款可能出现负数
    QString GetWL_ZHFX(CWBB& cwbb, ENUM_SW_FXDJ& efxdj,
                       ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

    // 得到往来款项的分析
    void GetWL_FX(CWBB& cwbb, QString strName, double d_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到应收账款的分析
    void GetYSZK_FX(CWBB& cwbb, double dyszk_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到应收票据的分析
    void GetYSPJ_FX(CWBB& cwbb, double dyspj_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到预付账款的分析
    void GetYuFZK_FX(CWBB& cwbb, double dyufzk_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到其他应收款的分析
    void GetQTYSK_FX(CWBB& cwbb, double dqtysk_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到应付账款的分析
    void GetYFZK_FX(CWBB& cwbb, double dyfzk_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到应付票据的分析
    void GetYFPJ_FX(CWBB& cwbb, double dyfpj_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到预收账款的分析
    void GetYuSZK_FX(CWBB& cwbb, double dyszk_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到其他应付款的分析
    void GetQTYFK_FX(CWBB& cwbb, double dqtyfk_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到合同负债的分析
    void GetHTFZ_FX(CWBB& cwbb, double dhtfz_qm, QStringList& lstFX, QStringList& lstYD, ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx);

    // 得到往来账款的副标题
    QString GetWLZK_SubTitle(QString strName);

    // 得到毛利率的合理范围
    QString GetMLL_HLFW(ENUM_CWTJ_HY ehy);

    // 得到毛利率的合理值，nReturnType为0返回最小值，1返回平均值，2返回最大值
    double GetMLL_HLZ(double& dmin, double& dmax, double& dave, int nReturnType, ENUM_CWTJ_HY ehy);

    // 得到毛利率的分析
    QString GetMLL_FX(CWBB& cwbb, double dmll, ENUM_SW_FXDJ& efxdj, ENUM_CWTJ_HY ehy);

    // 得到增值税税负率的合理范围
    QString GetZZSSFL_HLFW(ENUM_CWTJ_HY ehy);

    // 得到增值税税负率的合理值，nReturnType为0返回最小值，1返回平均值，2返回最大值
    double GetZZSSFL_HLZ(double& dmin, double& dmax, double& dave, int nReturnType, ENUM_CWTJ_HY ehy);

    // 得到增值税税负率的分析
    QString GetZZSSFL_FX(CWBB& cwbb, double dzzssfl, ENUM_SW_FXDJ& efxdj, ENUM_CWTJ_HY ehy);

    // 得到所得税税负率的合理范围
    QString GetSDSSFL_HLFW(ENUM_CWTJ_HY ehy);

    // 得到所得税税负率的合理值，nReturnType为0返回最小值，1返回平均值，2返回最大值
    double GetSDSSFL_HLZ(double& dmin, double& dmax, double& dave, int nReturnType, ENUM_CWTJ_HY ehy);

    // 得到所得税的分析
    QString GetSDSSFL_FX(CWBB& cwbb, double dsdssfl, ENUM_SW_FXDJ& efxdj, ENUM_CWTJ_HY ehy);

    // 得到费用率的合理范围
    QString GetFYL_HLFW(ENUM_CWTJ_HY ehy);

    // 得到费用率的合理值，nReturnType为0返回最小值，1返回平均值，2返回最大值
    double GetFYL_HLZ(double& dmin, double& dmax, double& dave, int nReturnType, ENUM_CWTJ_HY ehy);

    // 得到费用率的分析
    QString GetFYL_FX(CWBB& cwbb, double dfyl, ENUM_SW_FXDJ& efxdj, ENUM_CWTJ_HY ehy);

    // 得到税负率的综合分析
    QString GetSFL_ZHFX(CWBB& cwbb, double dmll, double dzzssfl, double dsdssfl, double dfyl, bool bHaveZZSSFL, ENUM_SW_FXDJ& efxdj,
                        ENUM_CWTJ_HY ehy, ENUM_CWBB_QYLX eqylx, ENUM_CWBB_QYSX eqysx);

private:
    int GetRandomInt(int nMax);
};

#endif // SWTJZB_H

#if 0
        if (dmll==1.0f && dfyl==0.0f) // 空壳公司的情况
        {
            if ((cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq>SWFX_YJJE) || (!cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_bq>SWFX_YJJE)) // 收入有一定规模
            {
                strList.append("这种情况通常反映其经营数据异常，存在极高税务风险，易被认定为空壳公司对外提供虚开销售发票等违规行为；"
                               "一旦被查处，将面临税务机关的行政处罚，情节严重构成犯罪的，还会被追究刑事责任（如拘役、有期徒刑并处罚金等）；"
                               "企业如涉及以上违规行为应立即停止，并调整为根据真实经营情况开票报税，平时各项用于公司经营的成本费用，也应取得有效凭证，正常记账申报，以降低税务上的风险");
                strList.append("这种情况往往表明企业经营数据存在异常，税务风险极高，很可能被认定为空壳公司对外虚开销售发票等违规行为；"
                               "一旦查实，会面临税务机关的行政处罚，情节严重构成犯罪的，还将被追究刑事责任（如拘役、有期徒刑及罚金等）；"
                               "企业若有此类违规行为需立即终止，转为依据真实经营情况开票报税，日常经营的各项成本费用也应获取有效凭证，规范记账申报，以此降低税务风险");
                strList.append("这种情况通常反映其经营数据反常，存在极大税务风险，易被判定为空壳公司对外提供虚开销售发票等违规操作；"
                               "一经查处，将遭受税务机关的行政处罚，情节严重构成犯罪的，还会被追究刑事责任（如拘役、有期徒刑并处罚金等）；"
                               "涉及此类违规行为的企业应马上停止，按真实经营状况开票报税，平时公司经营的各项成本费用也要取得有效凭证，正常记账申报，从而降低税务方面的风险");
                strList.append("一般说明企业经营数据存在异常，税务风险极高，容易被认定为空壳公司对外虚开销售发票等违规行为；"
                               "一旦被查处，不仅会面临税务机关的行政处罚，情节严重构成犯罪的，还将被追究刑事责任（如拘役、有期徒刑及罚金等）；"
                               "企业如存在以上违规行为应立即中止，调整为根据真实经营情况开票报税，日常用于公司经营的各项成本费用，也需取得有效凭证，规范记账申报，以减少税务风险");
                strList.append("通常体现其经营数据异常，存在极高税务风险，易被视作空壳公司对外提供虚开销售发票等违规行径；"
                               "一旦查实，将面临税务机关的行政处罚，情节严重构成犯罪的，还会被追究刑事责任（如拘役、有期徒刑并处罚金等）；"
                               "涉及此类违规行为的企业应立即停止，转为依据真实经营情况开票报税，平时公司经营的各项成本费用也应获取有效凭证，正常记账申报，以此降低税务上的风险");
                strList.append("往往显示企业经营数据存在异常，税务风险极大，很可能被认定为空壳公司对外虚开销售发票等违规行为；"
                               "一经查处，会遭受税务机关的行政处罚，情节严重构成犯罪的，还将被追究刑事责任（如拘役、有期徒刑及罚金等）；"
                               "企业若有以上违规行为需马上停止，按真实经营状况开票报税，日常经营的各项成本费用也要取得有效凭证，规范记账申报，从而降低税务风险");

                efxdj = efx_gfx;
            }
            else
            {
                strList.append("这种情况通常反映其经营数据异常，易被认定为空壳公司对外提供虚开销售发票等违规行为，存在潜在税务风险；"
                               "但由于整体收入规模有限，税务风险相对可控。"
                               "企业平时应注意的是，用于公司经营的合理成本费用需取得有效入账凭证，正常记账申报，以降低此类税务风险");
                strList.append("这种情况往往体现经营数据存在异常，容易被认定为空壳公司对外虚开销售发票等违规行为，存在潜在税务风险；"
                               "不过因整体收入规模不大，税务风险相对可控。"
                               "企业日常需留意，用于经营的合理成本费用要获取有效入账凭证，正常记账申报，以此降低这类税务风险");
                strList.append("这种情况通常反映经营数据反常，易被判定为空壳公司对外提供虚开销售发票等违规行为，存在潜在税务风险；"
                               "但由于整体收入规模有限，税务风险相对较小。"
                               "企业平时应关注，用于公司经营的合理成本费用需取得有效入账凭证，规范记账申报，以减少此类税务风险");
                strList.append("一般说明经营数据存在异常，易被视作空壳公司对外虚开销售发票等违规行为，存在潜在税务风险；"
                               "但因整体收入规模不大，税务风险相对可控。"
                               "企业日常要注意，用于经营的合理成本费用应获取有效入账凭证，正常记账申报，从而降低这类税务风险");
                strList.append("这种情况通常显示经营数据异常，容易被认定为空壳公司对外提供虚开销售发票等违规行为，存在潜在税务风险；"
                               "不过由于整体收入规模有限，税务风险相对较低。"
                               "企业平时应留意，用于公司经营的合理成本费用需取得有效入账凭证，正常记账申报，以降低此类税务风险");
                strList.append("这种情况往往反映经营数据存在异常，易被判定为空壳公司对外虚开销售发票等违规行为，存在潜在税务风险；"
                               "但因整体收入规模不大，税务风险相对可控。"
                               "企业日常需关注，用于经营的合理成本费用要获取有效入账凭证，规范记账申报，以此减少这类税务风险");

                efxdj = efx_dfx;
            }

            if (!strList.empty())
                strReturn += strList.at(GetRandomInt(strList.count()-1));
            return strReturn;
        }

        if (dmll==1.0f && dfyl>=1.0f)
        {
            if ((cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq>SWFX_YJJE) || (!cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_bq>SWFX_YJJE)) // 收入有一定规模
            {
                strList.append("这种情况可能存在成本核算不规范（未将应计入成本的支出如实核算），或企业提供的是无实体成本的服务（如咨询或技术服务等）；"
                               "另费用率过高可能是为了拓展业务而进行了大量的投入，也可能存在费用列支不实的情况，如将与经营无关的费用计入进来；"
                               "此类情况容易引起税务部门的关注，可能被怀疑存在通过人为调节成本费用、隐瞒收入等方式少缴税款，一旦被认定存在违规行为，可能需要进行纳税调整，并面临相应的罚款；"
                               "企业平时应注意如实核算成本费用，确保费用与收入匹配，并注意留存相关凭证以证明业务真实性");
                strList.append("这种情况可能是成本核算不规范（未如实核算应计入成本的支出），或是企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "而费用率过高，可能是为拓展业务投入过多，也可能存在费用列支不实，比如将与经营无关的费用纳入其中；"
                               "这类情况易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，若被认定违规，可能需纳税调整并面临相应罚款；"
                               "企业日常应如实核算成本费用，保证费用与收入匹配，同时注意留存相关凭证以证明业务真实性");
                strList.append("此类情况可能存在成本核算不规范（未将应计入成本的支出如实核算），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "另外，费用率过高可能是为拓展业务进行了大量投入，也可能存在费用列支不实，如把与经营无关的费用计入；"
                               "这种情况容易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，一旦被认定违规，可能需要纳税调整并面临相应罚款；"
                               "企业平时要注意如实核算成本费用，确保费用与收入匹配，且注意留存相关凭证证明业务真实性");
                strList.append("这种情况可能是成本核算不规范（未如实核算应计入成本的支出），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "费用率过高或许是为拓展业务投入大量资金，也可能存在费用列支不实，比如将与经营无关的费用计入；"
                               "这类情况易引发税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，若被认定违规，可能需纳税调整并面临相应罚款；"
                               "企业日常应如实核算成本费用，保证费用与收入匹配，同时注意留存相关凭证以证明业务真实性");
                strList.append("此类情况可能存在成本核算不规范（未将应计入成本的支出如实核算），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "此外，费用率过高可能是为拓展业务进行了大量投入，也可能存在费用列支不实，如将与经营无关的费用纳入；"
                               "这种情况容易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，一旦被认定违规，可能需要纳税调整并面临相应罚款；"
                               "企业平时要注意如实核算成本费用，确保费用与收入匹配，并注意留存相关凭证证明业务真实性");
                strList.append("这种情况可能是成本核算不规范（未如实核算应计入成本的支出），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "而费用率过高，可能是为拓展业务投入过多，也可能存在费用列支不实，比如将与经营无关的费用计入其中；"
                               "这类情况易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，若被认定违规，可能需纳税调整并面临相应罚款；"
                               "企业日常应如实核算成本费用，保证费用与收入匹配，同时注意留存相关凭证以证明业务真实性");

                efxdj = efx_gfx;
            }
            else
            {
                strList.append("这种情况可能存在成本核算不规范（未将应计入成本的支出如实核算），或企业提供的是无实体成本的服务（如咨询或技术服务等）；"
                               "另费用率过高可能是为了拓展业务而进行了大量的投入，也可能存在费用列支不实的情况，如将与经营无关的费用计入进来；"
                               "此类情况容易引起税务部门的关注，可能被怀疑存在通过人为调节成本费用、隐瞒收入等方式少缴税款，但由于收入规模有限，税务风险等级一般；"
                               "企业平时还是应注意如实核算成本费用，确保费用与收入匹配，并注意留存相关凭证以证明业务真实性");
                strList.append("这种情况可能存在成本核算不规范（未如实核算应计入成本的支出），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "另外，费用率过高可能是为拓展业务投入大量资金，也可能存在费用列支不实（如将与经营无关的费用计入）；"
                               "此类情况易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，但因收入规模有限，税务风险等级一般；"
                               "企业日常仍需注意如实核算成本费用，确保费用与收入匹配，并留存相关凭证证明业务真实性");
                strList.append("此类情况可能是成本核算不规范（未将应计入成本的支出如实核算），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "而费用率过高，可能是为拓展业务进行了大量投入，也可能存在费用列支不实（如纳入与经营无关的费用）；"
                               "这类情况容易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，但由于收入规模有限，税务风险等级一般；"
                               "企业平时还是要注意如实核算成本费用，保证费用与收入匹配，并注意留存相关凭证以证明业务真实性");
                strList.append("这种情况可能存在成本核算不规范（未如实核算应计入成本的支出），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "此外，费用率过高可能是为拓展业务投入过多，也可能存在费用列支不实（如将与经营无关的费用计入）；"
                               "此类情况易引发税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，但因收入规模有限，税务风险等级一般；"
                               "企业日常仍应注意如实核算成本费用，确保费用与收入匹配，并留存相关凭证证明业务真实性");
                strList.append("此类情况可能是成本核算不规范（未将应计入成本的支出如实核算），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "另外，费用率过高可能是为拓展业务投入大量资金，也可能存在费用列支不实（如计入与经营无关的费用）；"
                               "这类情况容易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，但由于收入规模有限，税务风险等级一般；"
                               "企业平时还是需注意如实核算成本费用，保证费用与收入匹配，并注意留存相关凭证以证明业务真实性");
                strList.append("这种情况可能存在成本核算不规范（未如实核算应计入成本的支出），或企业提供无实体成本的服务（如咨询、技术服务等）；"
                               "而费用率过高，可能是为拓展业务进行了大量投入，也可能存在费用列支不实（如纳入与经营无关的费用）；"
                               "此类情况易引起税务部门关注，可能被怀疑通过人为调节成本费用、隐瞒收入等方式少缴税款，但因收入规模有限，税务风险等级一般；"
                               "企业日常仍要注意如实核算成本费用，确保费用与收入匹配，并留存相关凭证证明业务真实性");

                efxdj = efx_dfx;
            }

            if (!strList.empty())
                strReturn += strList.at(GetRandomInt(strList.count()-1));
            return strReturn;
        }

        if (dsdssfl<=0.0f && dmll>dmllmin*0.7 && dmll<dmllmax*1.2 && dfyl>dfylmin && dfyl<dfylmax)
        {
            if (bHaveZZSSFL && dzzssfl<=0.0f)
            {
                if ((cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_sq>SWFX_YJJE) || (!cwbb.lrb.bSQIsBNLJ&&cwbb.lrb.dyysr_bq>SWFX_YJJE))
                {
                    strList.append("所得税税负率存在异常，可能存在如上所描述的税会差异方面的调整，但也有可能存在人为调节少缴税款；"
                                   "增值税税负率异常则可能存在进项税额大于销项税额的情况，但也有可能是虚增进项、隐瞒收入导致；"
                                   "从税务角度看，长期如此容易引发税务部门的关注，被怀疑存在隐匿收入、虚增成本费用、违规抵扣等问题，面临核查风险；"
                                   "企业应确保收入如实核算、成本费用及进项抵扣真实合规，留存完整的交易凭证和涉税资料，以使后续相关指标回归正常区间，降低税务风险");
                    strList.append("所得税税负率出现异常，可能存在如前面所述的税会差异调整，也可能是人为调节以少缴税款；"
                                   "增值税税负率异常，可能是进项税额大于销项税额，也可能因虚增进项、隐瞒收入所致；"
                                   "从税务层面看，长期如此易引起税务部门关注，可能被怀疑存在隐匿收入、虚增成本费用、违规抵扣等问题，面临核查风险；"
                                   "企业应保证收入核算真实、成本费用及进项抵扣合规，留存完整交易凭证和涉税资料，促使后续相关指标回归正常区间，减少税务风险");
                    strList.append("所得税税负率存在异常，或许存在如上所述的税会差异调整情况，也可能有人为调节少缴税款的问题；"
                                   "增值税税负率异常，或许是进项税额大于销项税额，也可能是虚增进项、隐瞒收入造成的；"
                                   "从税务角度而言，长期这样容易引发税务部门的注意，被怀疑存在隐匿收入、虚增成本费用、违规抵扣等问题，存在核查风险；"
                                   "企业需确保收入如实核算、成本费用及进项抵扣真实合规，留存完整的交易凭证和涉税资料，让后续相关指标回到正常区间，降低税务风险");
                    strList.append("所得税税负率出现异常，可能存在如前面所提的税会差异调整，也可能存在人为调节少缴税款的情况；"
                                   "增值税税负率异常，则可能存在进项税额大于销项税额的情形，也可能是虚增进项、隐瞒收入导致的；"
                                   "从税务方面来看，长期如此易被税务部门关注，可能被怀疑有隐匿收入、虚增成本费用、违规抵扣等问题，面临核查风险；"
                                   "企业应做到收入核算真实、成本费用及进项抵扣合规，留存完整交易凭证和涉税资料，使后续相关指标回归正常区间，以降低税务风险");
                    strList.append("所得税税负率存在异常，可能有前文所述的税会差异调整因素，也可能存在人为调节少缴税款的问题；"
                                   "增值税税负率异常，可能有进项税额大于销项税额的情况，也可能是虚增进项、隐瞒收入所致；"
                                   "从税务角度讲，长期这种情况容易引起税务部门关注，被怀疑存在隐匿收入、虚增成本费用、违规抵扣等问题，存在核查风险；"
                                   "企业要确保收入如实核算、成本费用及进项抵扣真实合规，留存完整的交易凭证和涉税资料，促使后续相关指标回归正常区间，减少税务风险");
                    strList.append("所得税税负率出现异常，或许存在如上述的税会差异调整，也可能有人为调节少缴税款的情况；"
                                   "增值税税负率异常，或许存在进项税额大于销项税额的情形，也可能是虚增进项、隐瞒收入导致的；"
                                   "从税务层面来说，长期如此易引发税务部门的关注，被怀疑存在隐匿收入、虚增成本费用、违规抵扣等问题，面临核查风险；"
                                   "企业应保证收入核算真实、成本费用及进项抵扣合规，留存完整交易凭证和涉税资料，让后续相关指标回到正常区间，降低税务风险");
                }
            }
        }
#endif
#if 0
    if (GetRandomInt(1) == 0)
    {
        if (eqylx == eqylx_ybnsr)
        {
            strList.clear();
            strList.append("若涉及跨境金融资产，需确认是否需代扣代缴增值税（金融商品转让需按“卖出价-买入价”缴纳 6% 增值税）");
            strList.append("若涉及跨境金融资产，需确认是否需履行代扣代缴增值税义务 —— 按照规定，金融商品转让需以 “卖出价减去买入价” 为计税依据，按 6% 税率缴纳增值税");
            strList.append("当涉及跨境金融资产时，需核实是否需要代扣代缴增值税，因金融商品转让业务需依照 “卖出价 - 买入价” 的差额，按 6% 税率计算缴纳增值税");
            strList.append("若业务涉及跨境金融资产，需确认是否存在代扣代缴增值税的要求，根据规定，金融商品转让需以 “卖出价与买入价的差额” 作为计税基础，按 6% 税率缴纳增值税");
            strList.append("当资产为跨境金融资产时，需核查是否需代扣代缴增值税，鉴于金融商品转让需按 “卖出价减去买入价” 计算应纳税额，并按 6% 税率缴纳增值税");
            strList.append("若涉及跨境金融资产，需确认是否需承担代扣代缴增值税责任，按照相关规定，金融商品转让需以 “卖出价 - 买入价” 的差额为计税依据，适用 6% 税率缴纳增值税");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else
        {
            strList.clear();
            strList.append("若涉及跨境金融资产，需确认是否需代扣代缴增值税（金融商品转让需按“卖出价-买入价”缴纳增值税）");
            strList.append("若业务涉及跨境金融资产，需确认是否需履行代扣代缴增值税义务，其中金融商品转让业务需按 “卖出价减去买入价” 的差额缴纳增值税");
            strList.append("当涉及跨境金融资产时，需核实是否存在代扣代缴增值税的要求，按照规定，金融商品转让需以 “卖出价 - 买入价” 为计税依据缴纳增值税");
            strList.append("若资产类别为跨境金融资产，需确认是否需承担代扣代缴增值税责任，因金融商品转让需按 “卖出价与买入价的差额” 计算并缴纳增值税");
            strList.append("当业务涉及跨境金融资产时，需核查是否需代扣代缴增值税，根据相关规则，金融商品转让需依照 “卖出价减去买入价” 的金额缴纳增值税");
            strList.append("若涉及跨境金融资产，需确认是否需执行代扣代缴增值税操作，其中金融商品转让需以 “卖出价 - 买入价” 为基础缴纳相应增值税");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
    }
#endif
#if 0
            else
            {
                strList.clear();
                strList.append("营收仅 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且应交税费为 0，最大税务风险在于可能存在税收优惠政策适用不合规（如超范围套用免税政策）或计税依据填报错误（如未如实区分应税与免税收入）的情况，"
                               "虽因金额小引发预警概率低，但仍可能被税务机关要求说明零税费合理性");
                strList.append("营收仅 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且应交税费为 0，最大税务风险在于可能存在税收优惠政策适用不合规（如超范围套用免税政策）或计税依据填报错误（如未如实区分应税与免税收入）的情况，"
                               "虽因金额小引发预警概率低，但仍可能被税务机关要求说明零税费的合理性");
                strList.append("营收仅 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元而应交税费为 0，最大税务风险在于可能存在税收优惠政策适用不合规（如超范围套用免税政策）或计税依据填报错误（如未如实区分应税与免税收入）的情形，"
                               "虽因金额小引发预警概率低，但仍可能被税务机关要求说明零税费合理性");
                strList.append("营收仅 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且应交税费为 0，最大税务风险在于可能存在税收优惠政策适用不合规（如超范围套用免税政策）或计税依据填报错误（如未如实区分应税与免税收入）的问题，"
                               "虽因金额小引发预警概率低，但仍可能被税务机关要求说明零税费的合理性");
                strList.append("营收仅 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元而应交税费为 0，最大税务风险在于可能存在税收优惠政策适用不合规（如超范围套用免税政策）或计税依据填报错误（如未如实区分应税与免税收入）的情况，"
                               "虽因金额小引发预警概率低，但仍可能被税务机关要求解释零税费的合理性");
                strList.append("营收仅 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且应交税费为 0，最大税务风险在于可能存在税收优惠政策适用不合规（如超范围套用免税政策）或计税依据填报错误（如未如实区分应税与免税收入）的情形，"
                               "虽因金额小引发预警概率低，但仍可能被税务机关要求解释零税费合理性");
            }
#endif
#if 0
        else if (dyjsf_qm > SWFX_YJJE(bYuan))
        {
            strList.clear();
            strList.append("应交税费金额 " + CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) +
                           " 万，占营收比例为 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，处于行业正常税负区间，且与企业经营规模、业务结构及适用税种的计税规则相匹配，"
                           "表明各项税费的计提、申报及缴纳流程基本符合税法规定，未出现显著偏离常规的异常情况，税务风险整体较低，主要风险集中于细节操作层面（如个别凭证合规性、政策适用时效把控等），"
                           "但此类问题通常不会构成重大违规");
            strList.append("应交税费金额 " + CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) +
                           " 万，占营收比例为 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，处于行业正常税负区间，且与企业经营规模、业务结构及适用税种的计税规则相匹配，"
                           "表明各项税费的计提、申报及缴纳流程基本符合税法规定，未出现显著偏离常规的异常情况，税务风险整体较低，主要风险集中于细节操作层面（如个别凭证合规性、政策适用时效把控等），"
                           "此类问题通常不会构成重大违规");
            strList.append("应交税费金额 " + CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) +
                           " 万，占营收比例为 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，处于行业正常税负区间，且与企业经营规模、业务结构及适用税种的计税规则相契合，"
                           "表明各项税费的计提、申报及缴纳流程基本符合税法规定，未出现显著偏离常规的异常情况，税务风险整体较低，主要风险集中于细节操作层面（如个别凭证合规性、政策适用时效把控等），"
                           "此类问题通常不会构成重大违规");
            strList.append("应交税费金额 " + CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) +
                           " 万，占营收比例为 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，处于行业正常税负区间，且与企业经营规模、业务结构及适用税种的计税规则适配，"
                           "显示各项税费的计提、申报及缴纳流程基本符合税法规定，未出现显著偏离常规的异常情况，税务风险整体较低，主要风险集中于细节操作层面（如个别凭证合规性、政策适用时效把控等），"
                           "此类问题通常不会构成重大违规");
            strList.append("应交税费金额 " + CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) +
                           " 万，占营收比例为 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，处于行业正常税负区间，且与企业经营规模、业务结构及适用税种的计税规则相匹配，"
                           "说明各项税费的计提、申报及缴纳流程基本符合税法规定，未出现显著偏离常规的异常情况，税务风险整体较低，主要风险集中于细节操作层面（如个别凭证合规性、政策适用时效把控等），"
                           "此类问题通常不会构成重大违规");
            strList.append("应交税费金额 " + CWTJ_Base::GetLocaleDouble(bYuan?dyjsf_qm/10000.0f:dyjsf_qm) +
                           " 万，占营收比例为 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，处于行业正常税负区间，且与企业经营规模、业务结构及适用税种的计税规则协调，"
                           "表明各项税费的计提、申报及缴纳流程基本符合税法规定，未出现显著偏离常规的异常情况，税务风险整体较低，主要风险集中于细节操作层面（如个别凭证合规性、政策适用时效把控等），"
                           "此类问题通常不会构成重大违规");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
        }
#endif
#if 0
            else
            {
                strList.clear();
                strList.append("应交税费 " + CWTJ_Base::GetLocaleDouble(dyjsf_qm) +
                               " 元，金额虽不高，但占营业收入比例仅 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，显著低于行业常规税负水平，其税务风险主要源于税负率异常可能反映的计税合规性问题，"
                               "例如存在少量收入未足额计税、成本费用扣除边界把控不严谨或优惠政策适用存在细微偏差等情况；不过由于涉及的税款金额较小，通常不会构成重大偷逃税行为，整体风险处于有限范围");
                strList.append("应交税费 " + CWTJ_Base::GetLocaleDouble(dyjsf_qm) +
                               " 元，金额虽不高，但占营业收入比例仅 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，明显低于行业常规税负水平，其税务风险主要在于税负率异常可能隐含的计税合规性问题，"
                               "比如存在少量收入未足额计税、成本费用扣除边界把控不严谨或优惠政策适用存在细微偏差等情况；不过由于涉及的税款金额较小，一般不会构成重大偷逃税行为，整体风险处于有限范围");
                strList.append("应交税费 " + CWTJ_Base::GetLocaleDouble(dyjsf_qm) +
                               " 元，金额虽不高，但占营业收入比例仅 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，显著低于行业常规税负水平，其税务风险主要源于税负率异常可能反映的计税合规性问题，"
                               "例如存在少量收入未足额计税、成本费用扣除边界把控不严谨或优惠政策适用存在细微偏差等；但因涉及的税款金额较小，通常不会构成重大偷逃税行为，整体风险处于有限范围");
                strList.append("应交税费 " + CWTJ_Base::GetLocaleDouble(dyjsf_qm) +
                               " 元，金额虽不高，但占营业收入比例仅 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，大幅低于行业常规税负水平，其税务风险主要在于税负率异常可能隐含的计税合规性问题，"
                               "比如存在少量收入未足额计税、成本费用扣除边界把控不严谨或优惠政策适用存在细微偏差等情况；不过由于涉及的税款金额较小，一般不会构成重大偷逃税行为，整体风险处于有限范围");
                strList.append("应交税费 " + CWTJ_Base::GetLocaleDouble(dyjsf_qm) +
                               " 元，金额虽不高，但占营业收入比例仅 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，显著低于行业常规税负水平，其税务风险主要源于税负率异常可能反映的计税合规性问题，"
                               "例如存在少量收入未足额计税、成本费用扣除边界把控不严谨或优惠政策适用存在细微偏差等；但因涉及的税款金额较小，通常不会构成重大偷逃税行为，整体风险处于有限范围");
                strList.append("应交税费 " + CWTJ_Base::GetLocaleDouble(dyjsf_qm) +
                               " 元，金额虽不高，但占营业收入比例仅 " + CWTJ_Base::GetBFB(dyjsf_qm, dyysr) + "，明显低于行业常规税负水平，其税务风险主要在于税负率异常可能隐含的计税合规性问题，"
                               "比如存在少量收入未足额计税、成本费用扣除边界把控不严谨或优惠政策适用存在细微偏差等；不过由于涉及的税款金额较小，一般不会构成重大偷逃税行为，整体风险处于有限范围");
            }
#endif
#if 0
            else
            {
                strList.clear();
                strList.append("营收 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且金额较小，对应的税金及附加为 0，可能存在应税业务却未计提税金及附加（如未如实申报增值税导致附加税费为 0，或错误套用免税政策）的计税违规行为，"
                               "不过由于营收规模小，引发预警概率较低，整体风险处于较低水平");
                strList.append("营收 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且金额较小，对应税金及附加为 0，可能存在应税业务未计提相关税费（如增值税未如实申报致使附加税费为 0，或违规套用免税政策）的计税不合规情况，"
                               "不过因营收规模有限，触发预警的概率较低，整体风险程度处于较低水平");
                strList.append("营收 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且金额较小，税金及附加为 0，潜在风险在于应税业务未按规定计提税金及附加（如未如实申报增值税导致附加税费为 0，或对免税政策套用错误）的计税违规行为，"
                               "鉴于营收规模较小，引发预警的可能性较低，整体风险处于较低水平");
                strList.append("营收 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且金额较小，对应的税金及附加为 0，可能存在应税业务未合规计提税金及附加（如增值税未如实申报造成附加税费为 0，或违规适用免税政策）的计税不合规情形，"
                               "由于营收规模不大，触发预警的概率较低，整体风险程度处于较低水平");
                strList.append("营收 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且金额较小，税金及附加为 0，可能存在应税业务未计提相关税费（如未如实申报增值税致使附加税费为 0，或对免税政策套用错误）的计税违规行为，"
                               "不过因营收规模较小，引发预警的可能性较低，整体风险处于较低水平");
                strList.append("营收 " + CWTJ_Base::GetLocaleDouble(dyysr) +
                               " 元且金额较小，对应税金及附加为 0，潜在风险在于应税业务未按规定计提税金及附加（如增值税未如实申报导致附加税费为 0，或违规适用免税政策）的计税不合规情况，"
                               "鉴于营收规模有限，触发预警的概率较低，整体风险程度处于较低水平");
            }
#endif
#if 0
        else if (dsjjfj > SWFX_YJJE(bYuan))
        {
            strList.clear();
            strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(bYuan?dsjjfj/10000.0f:dsjjfj) +
                           " 万且占营收比例为 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + "，处于行业正常水平，通常表明其计税基础与经营规模、业务结构的匹配性符合常规，整体税务风险较低");
            strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(bYuan?dsjjfj/10000.0f:dsjjfj) +
                           " 万且占营收比例为 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + "，处于行业常规水平，通常说明其计税基础与经营规模、业务结构的适配性符合常态，整体税务风险较低");
            strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(bYuan?dsjjfj/10000.0f:dsjjfj) +
                           " 万且占营收比例为 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + "，处于行业正常水平，一般表明其计税基础与经营规模、业务结构的匹配度符合常规，整体税务风险较低");
            strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(bYuan?dsjjfj/10000.0f:dsjjfj) +
                           " 万且占营收比例为 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + "，处于行业常规水平，通常反映其计税基础与经营规模、业务结构的契合性符合常态，整体税务风险较低");
            strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(bYuan?dsjjfj/10000.0f:dsjjfj) +
                           " 万且占营收比例为 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + "，处于行业正常水平，一般说明其计税基础与经营规模、业务结构的匹配情况符合常规，整体税务风险较低");
            strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(bYuan?dsjjfj/10000.0f:dsjjfj) +
                           " 万且占营收比例为 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + "，处于行业常规水平，通常显示其计税基础与经营规模、业务结构的适配情况符合常态，整体税务风险较低");
        }
#endif
#if 0
            else
            {
                strList.clear();
                strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(dsjjfj) +
                               " 元，金额虽不高，但占营收比例仅 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + " 处于偏低水平，存在一定税务风险，可能反映出计税环节的潜在问题，"
                               "例如增值税等主税的计税依据存在少量隐瞒（如部分应税收入未足额申报），导致以主税为基数的附加税费相应减少；或存在对免税政策的过度适用，将部分应税业务错误归入免税范围，"
                               "从而压低了税金及附加总额；不过涉及金额较小，引发重大预警概率较低");
                strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(dsjjfj) +
                               " 元，金额虽不高，但占营收比例仅 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + " 处于偏低水平，存在一定税务风险，可能反映出计税环节的潜在问题，"
                               "例如增值税等主税的计税依据存在少量隐匿（如部分应税收入未足额申报），导致以主税为基数的附加税费相应减少；或存在对免税政策的过度适用，将部分应税业务错误归入免税范围，"
                               "从而压低了税金及附加总额；不过涉及金额较小，引发重大预警的可能性较低");
                strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(dsjjfj) +
                               " 元，金额虽不高，但占营收比例仅 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + " 处于偏低水平，存在一定税务风险，可能体现出计税环节的潜在问题，"
                               "例如增值税等主税的计税依据存在少量隐瞒（如部分应税收入未足额申报），致使以主税为基数的附加税费相应减少；或存在对免税政策的过度适用，将部分应税业务错误归入免税范围，"
                               "进而压低了税金及附加总额；不过涉及金额较小，引发重大预警的概率较低");
                strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(dsjjfj) +
                               " 元，金额虽不高，但占营收比例仅 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + " 处于偏低水平，存在一定税务风险，可能反映出计税环节的潜在问题，"
                               "例如增值税等主税的计税依据存在少量隐匿（如部分应税收入未足额申报），使得以主税为基数的附加税费相应减少；或存在对免税政策的过度适用，将部分应税业务错误归入免税范围，"
                               "从而压低了税金及附加总额；不过涉及金额较小，引发重大预警的可能性较低");
                strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(dsjjfj) +
                               " 元，金额虽不高，但占营收比例仅 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + " 处于偏低水平，存在一定税务风险，可能体现出计税环节的潜在问题，"
                               "例如增值税等主税的计税依据存在少量隐瞒（如部分应税收入未足额申报），导致以主税为基数的附加税费相应减少；或存在对免税政策的过度适用，将部分应税业务错误归入免税范围，"
                               "进而压低了税金及附加总额；不过涉及金额较小，引发重大预警的概率较低");
                strList.append("税金及附加 " + CWTJ_Base::GetLocaleDouble(dsjjfj) +
                               " 元，金额虽不高，但占营收比例仅 " + CWTJ_Base::GetBFB(dsjjfj, dyysr) + " 处于偏低水平，存在一定税务风险，可能反映出计税环节的潜在问题，"
                               "例如增值税等主税的计税依据存在少量隐匿（如部分应税收入未足额申报），导致以主税为基数的附加税费相应减少；或存在对免税政策的过度适用，将部分应税业务错误归入免税范围，"
                               "从而压低了税金及附加总额；不过涉及金额较小，引发重大预警的概率较低");
            }
#endif
#if 0
            else
            {
                strList.clear();
                strList.append("所得税费用为 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元，若源于前期预缴所得税时的小幅多缴（本期申请退税或抵减）、合规范围内的小额亏损结转，或对递延所得税资产的合理调整（如前期计提的递延资产因实际税负变化转回），"
                               "且相关凭证和计税依据完整合规，则风险较低；但若是通过虚增小额成本费用、违规确认可抵扣项目等方式人为制造负数（如虚构少量费用以虚增亏损），则属于计税违规；"
                               "不过由于金额较小，引发预警的概率较低，整体风险处于有限范围");
                strList.append("所得税费用为 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元，若源于前期预缴所得税时的小幅多缴（本期申请退税或抵减）、合规范围内的小额亏损结转，或对递延所得税资产的合理调整（如前期计提的递延资产因实际税负变化转回），"
                               "且相关凭证和计税依据完整合规，则风险较低；但若是通过虚增小额成本费用、违规确认可抵扣项目等方式人为制造负数（如虚构少量费用以虚增亏损），则属于计税违规；"
                               "不过由于金额较小，引发预警的概率较低，整体风险处于有限范围");
                strList.append("所得税费用为 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元，若源于前期预缴所得税时的小幅多缴（本期申请退税或抵减）、合规范围内的小额亏损结转，或对递延所得税资产的合理调整（如前期计提的递延资产因实际税负变化转回），"
                               "且相关凭证和计税依据完整合规，则风险较低；但若是通过虚增小额成本费用、违规确认可抵扣项目等方式人为制造负数（如虚构少量费用以虚增亏损），则属于计税不合规；"
                               "不过由于金额较小，引发预警的概率较低，整体风险处于有限范围");
                strList.append("所得税费用为 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元，若源于前期预缴所得税时的小幅多缴（本期申请退税或抵减）、合规范围内的小额亏损结转，或对递延所得税资产的合理调整（如前期计提的递延资产因实际税负变化转回），"
                               "且相关凭证和计税依据完整合规，则风险较低；但若是通过虚增小额成本费用、违规确认可抵扣项目等方式人为制造负数（如虚构少量费用以虚增亏损），则属于计税违规；"
                               "不过由于金额较小，触发预警的概率较低，整体风险处于有限范围");
                strList.append("所得税费用为 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元，若因前期预缴所得税时的小幅多缴（本期申请退税或抵减）、合规范围内的小额亏损结转，或对递延所得税资产的合理调整（如前期计提的递延资产因实际税负变化转回），"
                               "且相关凭证和计税依据完整合规，则风险较低；但若是通过虚增小额成本费用、违规确认可抵扣项目等方式人为制造负数（如虚构少量费用以虚增亏损），则属于计税违规；"
                               "不过由于金额较小，引发预警的概率较低，整体风险处于有限范围");
                strList.append("所得税费用为 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元，若源于前期预缴所得税时的小幅多缴（本期申请退税或抵减）、合规范围内的小额亏损结转，或对递延所得税资产的合理调整（如前期计提的递延资产因实际税负变化转回），"
                               "且相关凭证和计税依据完整合规，则风险较低；但若是通过虚增小额成本费用、违规确认可抵扣项目等方式人为制造负数（如虚构少量费用以虚增亏损），则属于计税违规；"
                               "不过由于金额较小，引发预警的可能性较低，整体风险处于有限范围");
            }
#endif
#if 0
        else if (dsdsfy > SWFX_YJJE(bYuan))
        {
            strList.clear();
            strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(bYuan?dsdsfy/10000.0f:dsdsfy) +
                           " 万且占营业收入比例为 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + "，处于行业正常水平，通常表明其计税逻辑与经营规模、业务结构的匹配性符合行业常规，整体税务风险较低");
            strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(bYuan?dsdsfy/10000.0f:dsdsfy) +
                           " 万且占营业收入比例为 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + "，处于行业正常水平，通常说明其计税逻辑与经营规模、业务结构的匹配性符合行业常规，整体税务风险较低");
            strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(bYuan?dsdsfy/10000.0f:dsdsfy) +
                           " 万且占营业收入比例为 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + "，处于行业常规水平，通常表明其计税逻辑与经营规模、业务结构的匹配性符合行业常态，整体税务风险较低");
            strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(bYuan?dsdsfy/10000.0f:dsdsfy) +
                           " 万且占营业收入比例为 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + "，处于行业正常水平，一般显示其计税逻辑与经营规模、业务结构的匹配性符合行业常规，整体税务风险较低");
            strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(bYuan?dsdsfy/10000.0f:dsdsfy) +
                           " 万且占营业收入比例为 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + "，处于行业常规水平，通常说明其计税逻辑与经营规模、业务结构的匹配性符合行业常态，整体税务风险较低");
            strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(bYuan?dsdsfy/10000.0f:dsdsfy) +
                           " 万且占营业收入比例为 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + "，处于行业正常水平，一般表明其计税逻辑与经营规模、业务结构的匹配性符合行业常规，整体税务风险较低");
        }
#endif
#if 0
                strList.clear();
                strList.append("信用减值损失为 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额虽不大但占利润总额比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dlrze) +
                               " 且占比偏高，这种情况下最大的税务风险在于：信用减值损失的转回属于会计上的损益调整，而税务处理中通常仅认可实际发生的减值损失在税前扣除，其转回部分需纳税调增，"
                               "因占比偏高会导致会计利润与应纳税所得额产生显著差异，若企业未准确对这部分转回进行纳税调整，或存在通过操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失为 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额不大但占利润总额比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dlrze) +
                               " 且占比偏高，这种情况下最大的税务风险在于：信用减值损失转回属会计上的损益调整，税务处理中一般仅认可实际发生的减值损失税前扣除，其转回部分需作纳税调增，"
                               "因占比偏高导致会计利润与应纳税所得额显著差异，若企业未准确对这部分转回进行纳税调整，或存在通过操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额虽不大但占利润总额比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dlrze) +
                               " 且占比偏高，此情况下最大的税务风险是：信用减值损失的转回属于会计层面的损益调整，税务处理中通常仅允许实际发生的减值损失在税前扣除，其转回部分需纳税调增，"
                               "因占比偏高造成会计利润与应纳税所得额产生显著差异，若企业未准确对这部分转回进行纳税调整，或存在借助操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失为 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额不大但占利润总额 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dlrze) +
                               " 且占比偏高，这种情况下的最大税务风险在于：信用减值损失转回为会计上的损益调整，税务处理中一般仅认可实际发生的减值损失税前扣除，其转回部分需作纳税调增，"
                               "因占比偏高使会计利润与应纳税所得额产生显著差异，若企业未准确对这部分转回进行纳税调整，或存在操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额虽不大但占利润总额比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dlrze) +
                               " 且占比偏高，这种情况下最大的税务风险在于：信用减值损失的转回属于会计核算中的损益调整，税务处理中通常仅允许实际发生的减值损失在税前扣除，其转回部分需纳税调增，"
                               "因占比偏高导致会计利润与应纳税所得额显著差异，若企业未准确对这部分转回进行纳税调整，或存在通过操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
#endif
#if 0
                strList.clear();
                strList.append("信用减值损失为 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额虽不大但占营业收入比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dyysr) +
                               " 且占比偏高，这种情况下最大的税务风险在于：信用减值损失的转回属于会计上的损益调整，而税务处理中通常仅认可实际发生的减值损失在税前扣除，其转回部分需纳税调增，"
                               "因占比偏高会导致会计利润与应纳税所得额产生显著差异，若企业未准确对这部分转回进行纳税调整，或存在通过操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失为 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额不大但占营业收入比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dyysr) +
                               " 且占比偏高，这种情况下最大的税务风险在于：信用减值损失转回属会计上的损益调整，税务处理中一般仅认可实际发生的减值损失税前扣除，其转回部分需作纳税调增，"
                               "因占比偏高导致会计利润与应纳税所得额显著差异，若企业未准确对这部分转回进行纳税调整，或存在通过操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额虽不大但占营业收入比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dyysr) +
                               " 且占比偏高，此情况下最大的税务风险是：信用减值损失的转回属于会计层面的损益调整，税务处理中通常仅允许实际发生的减值损失在税前扣除，其转回部分需纳税调增，"
                               "因占比偏高造成会计利润与应纳税所得额产生显著差异，若企业未准确对这部分转回进行纳税调整，或存在借助操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失为 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额不大但占营业收入 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dyysr) +
                               " 且占比偏高，这种情况下的最大税务风险在于：信用减值损失转回为会计上的损益调整，税务处理中一般仅认可实际发生的减值损失税前扣除，其转回部分需作纳税调增，"
                               "因占比偏高使会计利润与应纳税所得额产生显著差异，若企业未准确对这部分转回进行纳税调整，或存在操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
                strList.append("信用减值损失 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss) +
                               " 万（属转回或收益），金额虽不大但占营业收入比例达 " + CWTJ_Base::GetBFB(qAbs(dxyjzss), dyysr) +
                               " 且占比偏高，这种情况下最大的税务风险在于：信用减值损失的转回属于会计核算中的损益调整，税务处理中通常仅允许实际发生的减值损失在税前扣除，其转回部分需纳税调增，"
                               "因占比偏高导致会计利润与应纳税所得额显著差异，若企业未准确对这部分转回进行纳税调整，或存在通过操纵信用减值损失转回人为调节利润以影响应税所得的行为，"
                               "易引发对其利润真实性和税务合规性的核查");
#endif
#if 0
            strList.clear();
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万增加了会计利润，但根据税法规定，此前计提的资产减值准备在计提时不得税前扣除；因此，该笔 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元的转回收益应作为纳税调增项目，计入当期应纳税所得额缴纳企业所得税，否则将导致少缴税款");
            strList.append("该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元收益使会计利润有所增加，但依据税法规定，此前计提的资产减值准备在计提当期无法获得税前扣除；因此，这 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元的转回收益需作为纳税调增项目，纳入当期应纳税所得额计算并缴纳企业所得税，若不如此，将造成企业所得税少缴");
            strList.append("此笔 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元收益提高了会计利润，然而按照税法要求，此前计提的资产减值准备在计提时不得从税前扣除；故而，该 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元转回收益应列为纳税调增项目，计入当期应纳税所得额以缴纳企业所得税，否则会导致企业所得税缴纳不足");
            strList.append("该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元收益增加了会计利润，但根据税法条款，此前计提的资产减值准备在计提阶段不允许税前扣除；所以，这 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元的转回收益必须作为纳税调增项目，归入当期应纳税所得额缴纳企业所得税，若未执行，将出现少缴税款的情况");
            strList.append("此笔 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元收益让会计利润得以增加，不过依据税法规定，此前计提的资产减值准备在计提时无法享受税前扣除；因此，该 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元转回收益需作为纳税调增内容，计入当期应纳税所得额并缴纳企业所得税，否则将引发企业所得税少缴问题");
            strList.append("该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元收益使会计利润增加，但按照税法要求，此前计提的资产减值准备在计提当期不得税前扣除；故而，这 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss) + " 万元的转回收益应作为纳税调增项目，纳入当期应纳税所得额计算企业所得税并缴纳，若不处理，将导致少缴税款");
            lstFX.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
            strList.clear();
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元增加了会计利润，但根据税法规定，此前计提的资产减值准备在计提时不得税前扣除；因此，该笔 "
                           + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元的转回收益应作为纳税调增项目，计入当期应纳税所得额缴纳企业所得税，否则将导致少缴税款");
            strList.append("该 " + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元收益使会计利润有所增加，但依据税法规定，此前计提的资产减值准备在计提当期无法获得税前扣除；因此，这 "
                           + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元的转回收益需作为纳税调增项目，纳入当期应纳税所得额计算并缴纳企业所得税，若不如此，将造成企业所得税少缴");
            strList.append("此笔 " + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元收益提高了会计利润，然而按照税法要求，此前计提的资产减值准备在计提时不得从税前扣除；故而，该 "
                           + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元转回收益应列为纳税调增项目，计入当期应纳税所得额以缴纳企业所得税，否则会导致企业所得税缴纳不足");
            strList.append("该 " + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元收益增加了会计利润，但根据税法条款，此前计提的资产减值准备在计提阶段不允许税前扣除；所以，这 "
                           + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元的转回收益必须作为纳税调增项目，归入当期应纳税所得额缴纳企业所得税，若未执行，将出现少缴税款的情况");
            strList.append("此笔 " + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元收益让会计利润得以增加，不过依据税法规定，此前计提的资产减值准备在计提时无法享受税前扣除；因此，该 "
                           + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元转回收益需作为纳税调增内容，计入当期应纳税所得额并缴纳企业所得税，否则将引发企业所得税少缴问题");
            strList.append("该 " + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元收益使会计利润增加，但按照税法要求，此前计提的资产减值准备在计提当期不得税前扣除；故而，这 "
                           + CWTJ_Base::GetLocaleDouble(dzcjzss) + " 元的转回收益应作为纳税调增项目，纳入当期应纳税所得额计算企业所得税并缴纳，若不处理，将导致少缴税款");
            lstFX.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
        strList.clear();
        strList.append("资产减值准备的转回需要确凿证据（如市价回升、资产经济绩效显著提高等）；若缺乏充分的客观证据支持，税务机关可能质疑企业通过转回操纵利润，从而否定该收益的税务处理，仍要求进行纳税调增");
        strList.append("资产减值准备的转回需以确凿证据为支撑（例如资产市价回升、资产经济绩效明显提高等）；若缺乏充分的客观证据，税务机关可能质疑企业通过转回行为操纵利润，进而否定该笔收益的税务处理方式，"
                       "仍会要求企业进行纳税调增");
        strList.append("转回资产减值准备必须具备确凿证据（如资产市价上涨、资产经济绩效显著提升等）；倘若没有充足的客观证据作为依据，税务机关或许会怀疑企业借助转回操纵利润，从而不认可该收益对应的税务处理，"
                       "依旧要求开展纳税调增");
        strList.append("资产减值准备的转回需要确凿的证明材料（例如资产市价回升、资产经济绩效大幅提高等）；若客观证据不够充分，税务机关可能对企业通过转回操纵利润的行为提出质疑，进而否定该笔收益的税务处理结果，"
                       "仍要求企业进行纳税调增");
        strList.append("转回资产减值准备需有确凿证据（如资产市价回升、资产经济绩效显著改善等）；如果缺乏足够的客观证据，税务机关或许会质疑企业利用转回操纵利润，从而不承认该收益的税务处理方式，依旧要求落实纳税调增");
        strList.append("资产减值准备的转回必须以确凿证据为依据（例如资产市价上涨、资产经济绩效明显提升等）；若客观证据不充分，税务机关可能怀疑企业通过转回行为操纵利润，进而否定该笔收益的税务处理，"
                       "仍会要求企业完成纳税调增");
        lstFX.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
        if ((dch_qc!=0.0f||dch_qm!=0.0f) && (dgdzc_qc!=0.0f||dgdzc_qm!=0.0f))
        {
            strList.clear();
            strList.append("立即系统梳理并归档支持资产减值（如存货跌价、固定资产减值）的客观证据，如市场报价、技术鉴定报告、企业停工通知等，确保其真实、充分且符合税法规定");
            strList.append("需即刻有条理地梳理并归档支撑资产减值（如存货跌价、固定资产减值）的客观证据，例如市场报价单、技术鉴定文件、企业停工公告等，确保这些证据真实可靠、内容充分且符合税法要求");
            strList.append("应立即系统地归集并保存支持资产减值（如存货跌价、固定资产减值）的客观材料，像市场交易价格、技术鉴定报告、企业停工通知函等，保证其真实有效、依据充分且契合税法规定");
            strList.append("要马上全面梳理并归档能够佐证资产减值（如存货跌价、固定资产减值）的客观证据，包括市场报价信息、技术鉴定文书、企业停工通知等，确保这些证据真实可信、要素齐全且符合税法条款");
            strList.append("需迅速系统地整理并保存支持资产减值（如存货跌价、固定资产减值）的客观证明材料，例如市场实时报价、技术鉴定报告、企业停工通知文件等，保证其真实准确、依据充分且符合税法要求");
            strList.append("应即刻有条理地归集并归档支撑资产减值（如存货跌价、固定资产减值）的客观证据，像市场价格数据、技术鉴定文件、企业停工公告等，确保这些证据真实合规、内容充分且契合税法规定");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else if (dch_qc!=0.0f || dch_qm!=0.0f)
        {
            strList.clear();
            strList.append("立即系统梳理并归档支持资产减值（如存货跌价）的客观证据，如市场报价、技术鉴定报告、企业停工通知等，确保其真实、充分且符合税法规定");
            strList.append("需即刻有条理地梳理并归档支撑资产减值（如存货跌价）的客观证据，例如市场报价单、技术鉴定文件、企业停工公告等，确保这些证据真实可靠、内容充分且符合税法要求");
            strList.append("应立即系统地归集并保存支持资产减值（如存货跌价）的客观材料，像市场交易价格、技术鉴定报告、企业停工通知函等，保证其真实有效、依据充分且契合税法规定");
            strList.append("要马上全面梳理并归档能够佐证资产减值（如存货跌价）的客观证据，包括市场报价信息、技术鉴定文书、企业停工通知等，确保这些证据真实可信、要素齐全且符合税法条款");
            strList.append("需迅速系统地整理并保存支持资产减值（如存货跌价）的客观证明材料，例如市场实时报价、技术鉴定报告、企业停工通知文件等，保证其真实准确、依据充分且符合税法要求");
            strList.append("应即刻有条理地归集并归档支撑资产减值（如存货跌价）的客观证据，像市场价格数据、技术鉴定文件、企业停工公告等，确保这些证据真实合规、内容充分且契合税法规定");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else if (dgdzc_qc!=0.0f || dgdzc_qm!=0.0f)
        {
            strList.clear();
            strList.append("立即系统梳理并归档支持资产减值（如固定资产减值）的客观证据，如市场报价、技术鉴定报告、企业停工通知等，确保其真实、充分且符合税法规定");
            strList.append("需即刻有条理地梳理并归档支撑资产减值（如固定资产减值）的客观证据，例如市场报价单、技术鉴定文件、企业停工公告等，确保这些证据真实可靠、内容充分且符合税法要求");
            strList.append("应立即系统地归集并保存支持资产减值（如固定资产减值）的客观材料，像市场交易价格、技术鉴定报告、企业停工通知函等，保证其真实有效、依据充分且契合税法规定");
            strList.append("要马上全面梳理并归档能够佐证资产减值（如固定资产减值）的客观证据，包括市场报价信息、技术鉴定文书、企业停工通知等，确保这些证据真实可信、要素齐全且符合税法条款");
            strList.append("需迅速系统地整理并保存支持资产减值（如固定资产减值）的客观证明材料，例如市场实时报价、技术鉴定报告、企业停工通知文件等，保证其真实准确、依据充分且符合税法要求");
            strList.append("应即刻有条理地归集并归档支撑资产减值（如固定资产减值）的客观证据，像市场价格数据、技术鉴定文件、企业停工公告等，确保这些证据真实合规、内容充分且契合税法规定");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else
        {
            strList.clear();
            strList.append("立即系统梳理并归档支持资产减值的客观证据，如市场报价、技术鉴定报告、企业停工通知等，确保其真实、充分且符合税法规定");
            strList.append("需即刻有条理地梳理并归档支撑资产减值的客观证据，例如市场报价单、技术鉴定文件、企业停工公告等，确保这些证据真实可靠、内容充分且符合税法要求");
            strList.append("应立即系统地归集并保存支持资产减值的客观材料，像市场交易价格、技术鉴定报告、企业停工通知函等，保证其真实有效、依据充分且契合税法规定");
            strList.append("要马上全面梳理并归档能够佐证资产减值的客观证据，包括市场报价信息、技术鉴定文书、企业停工通知等，确保这些证据真实可信、要素齐全且符合税法条款");
            strList.append("需迅速系统地整理并保存支持资产减值的客观证明材料，例如市场实时报价、技术鉴定报告、企业停工通知文件等，保证其真实准确、依据充分且符合税法要求");
            strList.append("应即刻有条理地归集并归档支撑资产减值的客观证据，像市场价格数据、技术鉴定文件、企业停工公告等，确保这些证据真实合规、内容充分且契合税法规定");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
#endif
#if 0
        if ((bYuan&&qAbs(dzcjzss)>=100.0f) || !bYuan)
        {
            strList.clear();
            strList.append("在汇算清缴时，主动对该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss)
                           + " 万资产减值损失进行纳税调增处理，增加应纳税所得额，并准确计算应补缴的企业所得税款，避免产生滞纳金风险");
            strList.append("开展汇算清缴工作时，企业需主动对这 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss)
                           + " 万元资产减值损失进行纳税调增处理，以此增加应纳税所得额，并精准计算需补缴的企业所得税款，从而避免产生滞纳金风险");
            strList.append("在汇算清缴环节，应主动将该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss)
                           + " 万元资产减值损失纳入纳税调增范围，提高应纳税所得额，同时准确核算应补缴的企业所得税金额，防止出现滞纳金风险");
            strList.append("进行汇算清缴时，需主动对这 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss)
                           + " 万元资产减值损失执行纳税调增操作，增加应纳税所得额，并精确计算应补缴的企业所得税款，避免引发滞纳金相关风险");
            strList.append("汇算清缴过程中，企业应主动将该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss)
                           + " 万元资产减值损失作为纳税调增项目处理，提升应纳税所得额，同时准确计算需补缴的企业所得税，确保不产生滞纳金风险");
            strList.append("在汇算清缴时，需主动对这 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss)
                           + " 万元资产减值损失进行纳税调增，增加应纳税所得额，并准确核算应补缴的企业所得税款，以此规避滞纳金风险");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else
        {
            strList.clear();
            strList.append("在汇算清缴时，主动对该 " + CWTJ_Base::GetLocaleDouble(dzcjzss)
                           + " 元资产减值损失进行纳税调增处理，增加应纳税所得额，并准确计算应补缴的企业所得税款，避免产生滞纳金风险");
            strList.append("开展汇算清缴工作时，企业需主动对这 " + CWTJ_Base::GetLocaleDouble(dzcjzss)
                           + " 元资产减值损失进行纳税调增处理，以此增加应纳税所得额，并精准计算需补缴的企业所得税款，从而避免产生滞纳金风险");
            strList.append("在汇算清缴环节，应主动将该 " + CWTJ_Base::GetLocaleDouble(dzcjzss)
                           + " 元资产减值损失纳入纳税调增范围，提高应纳税所得额，同时准确核算应补缴的企业所得税金额，防止出现滞纳金风险");
            strList.append("进行汇算清缴时，需主动对这 " + CWTJ_Base::GetLocaleDouble(dzcjzss)
                           + " 元资产减值损失执行纳税调增操作，增加应纳税所得额，并精确计算应补缴的企业所得税款，避免引发滞纳金相关风险");
            strList.append("汇算清缴过程中，企业应主动将该 " + CWTJ_Base::GetLocaleDouble(dzcjzss)
                           + " 元资产减值损失作为纳税调增项目处理，提升应纳税所得额，同时准确计算需补缴的企业所得税，确保不产生滞纳金风险");
            strList.append("在汇算清缴时，需主动对这 " + CWTJ_Base::GetLocaleDouble(dzcjzss)
                           + " 元资产减值损失进行纳税调增，增加应纳税所得额，并准确核算应补缴的企业所得税款，以此规避滞纳金风险");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
#endif
#if 0
        strList.clear();
        strList.append("核实本次会计处理是依据资产价值确已恢复的客观证据（如市价回升、资产不再闲置），确保冲回操作符合会计准则，并非随意调节利润");
        strList.append("核查本次会计处理是否以资产价值确已恢复的客观证据为依据（如资产市价回升、资产不再处于闲置状态），确保冲回操作符合会计准则要求，而非出于随意调节利润的目的");
        strList.append("核实本次会计处理的依据是否为资产价值确实恢复的客观证据（例如市价上涨、资产不再闲置），保证冲回操作遵循会计准则，不存在随意调节利润的情况");
        strList.append("查验本次会计处理是否基于资产价值确已恢复的客观材料（如资产市价回升、资产不再闲置），确保冲回操作符合会计准则规定，并非为了随意调节利润");
        strList.append("核查本次会计处理是否以资产价值确实回升的客观证据为支撑（例如市价回升、资产不再处于闲置状态），保证冲回操作符合会计准则，不涉及随意调节利润的行为");
        strList.append("核实本次会计处理的依据是否为资产价值确已恢复的客观证据（如资产市价上涨、资产不再闲置），确保冲回操作遵循会计准则要求，而非随意调节利润的手段");
        lstYD.append(strList.at(GetRandomInt(strList.count()-1)));

        if ((bYuan&&qAbs(dzcjzss)>=100.0f) || !bYuan)
        {
            strList.clear();
            strList.append("确认当初计提这笔 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss).remove("-")
                           + " 万减值时，是否已在当年进行了纳税调增；如果当初已正确调增，本次调减才有基础；如果当初未调增，则可能存在过往税务风险，需谨慎处理");
            strList.append("需确认当初计提这 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss).remove("-")
                           + " 万元减值时，是否已在当年完成纳税调增；若当初已依法正确调增，本次调减才具备合规基础；若当初未进行调增，则可能存在过往税务问题，需谨慎应对处理");
            strList.append("要核实当初计提该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss).remove("-")
                           + " 万元减值准备时，是否在当年开展了纳税调增；若当初已按规定正确调增，本次调减才有合理依据；若当初未落实调增，可能潜藏过往税务风险，需谨慎处理");
            strList.append("需确认当初计提这 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss).remove("-")
                           + " 万元减值时，是否在当年进行了纳税调增操作；若当初已正确完成调增，本次调减才具备前提条件；若当初未做调增，则可能存在过往税务隐患，需谨慎处理");
            strList.append("要核查当初计提该 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss).remove("-")
                           + " 万元减值时，是否已在当年落实纳税调增；若当初已合规正确调增，本次调减才有合法基础；若当初未进行调增，可能存在过往税务风险，需谨慎应对");
            strList.append("需核实当初计提这 " + CWTJ_Base::GetLocaleDouble(bYuan?dzcjzss/10000.0f:dzcjzss).remove("-")
                           + " 万元减值准备时，是否在当年完成纳税调增；若当初已正确调增，本次调减才具备合规前提；若当初未做调增，则可能存在过往税务问题，需谨慎处理");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else
        {
            strList.clear();
            strList.append("确认当初计提这笔 " + CWTJ_Base::GetLocaleDouble(dzcjzss).remove("-")
                           + " 元减值时，是否已在当年进行了纳税调增；如果当初已正确调增，本次调减才有基础；如果当初未调增，则可能存在过往税务风险，需谨慎处理");
            strList.append("需确认当初计提这 " + CWTJ_Base::GetLocaleDouble(dzcjzss).remove("-")
                           + " 元减值时，是否已在当年完成纳税调增；若当初已依法正确调增，本次调减才具备合规基础；若当初未进行调增，则可能存在过往税务问题，需谨慎应对处理");
            strList.append("要核实当初计提该 " + CWTJ_Base::GetLocaleDouble(dzcjzss).remove("-")
                           + " 元减值准备时，是否在当年开展了纳税调增；若当初已按规定正确调增，本次调减才有合理依据；若当初未落实调增，可能潜藏过往税务风险，需谨慎处理");
            strList.append("需确认当初计提这 " + CWTJ_Base::GetLocaleDouble(dzcjzss).remove("-")
                           + " 元减值时，是否在当年进行了纳税调增操作；若当初已正确完成调增，本次调减才具备前提条件；若当初未做调增，则可能存在过往税务隐患，需谨慎处理");
            strList.append("要核查当初计提该 " + CWTJ_Base::GetLocaleDouble(dzcjzss).remove("-")
                           + " 元减值时，是否已在当年落实纳税调增；若当初已合规正确调增，本次调减才有合法基础；若当初未进行调增，可能存在过往税务风险，需谨慎应对");
            strList.append("需核实当初计提这 " + CWTJ_Base::GetLocaleDouble(dzcjzss).remove("-")
                           + " 元减值准备时，是否在当年完成纳税调增；若当初已正确调增，本次调减才具备合规前提；若当初未做调增，则可能存在过往税务问题，需谨慎处理");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }

        if (GetRandomInt(1) == 0)
        {
            strList.clear();
            strList.append("整理并归档所有证明资产价值得以恢复的证据（如最新的市场价格证明、资产评估报告、产能利用率提升记录等），以备税务机关后续核查，证明冲回操作的合理性与真实性");
            strList.append("梳理并保存所有能证明资产价值已恢复的证据（如最新市场价格凭证、资产评估文件、产能利用率提升记录等），为税务机关后续核查做好准备，以此证明冲回操作的合理性与真实性");
            strList.append("整理并归档所有佐证资产价值得以恢复的材料（如最新市场价格证明文件、资产评估报告、产能利用率提升台账等），以备税务机关后续开展核查，从而证实冲回操作的合理性与真实性");
            strList.append("归集并保存所有能证明资产价值已恢复的证据（如最新市场价格资料、资产评估报告、产能利用率提升记录等），为税务机关后续核查提供依据，确保冲回操作的合理性与真实性得到证明");
            strList.append("梳理并归档所有佐证资产价值得以恢复的证据（如最新市场价格证明、资产评估文书、产能利用率提升统计记录等），以备税务机关后续核查查验，以此证实冲回操作的合理性与真实性");
            strList.append("整理并保存所有能证明资产价值已恢复的材料（如最新市场价格凭证、资产评估报告、产能利用率提升记录等），为税务机关后续核查做好准备，确保冲回操作的合理性与真实性可被验证");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
        }
#endif
#if 0
            strList.clear();
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万增加了会计利润，但根据税法“实际发生”原则，此前计提的坏账准备在税务上并未扣除；因此，该笔收益应作为纳税调增项目，计入当期应纳税所得额并计算企业所得税；若企业未主动调整，"
                             "将构成少缴税款的风险");
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万使会计利润有所增加，但依据税法 “实际发生” 原则，之前计提的坏账准备在税务层面并未得到扣除；所以，这笔收益需作为纳税调增项，计入当期应纳税所得额并计算企业所得税；"
                           "若企业未自行进行调整，将会面临少缴税款的风险");
            strList.append("此收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万提升了会计利润，然而按照税法 “实际发生” 要求，此前计提的坏账准备在税务处理中并未允许扣除；故而，该笔收益应列为纳税调增项目，纳入当期应纳税所得额以计算企业所得税；"
                           "若企业未主动作出调整，会产生少缴税款的风险");
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万增加了会计利润，但根据税法 “实际发生” 原则，之前计提的坏账准备在税务上未获得扣除资格；因此，这笔收益需作为纳税调增内容，计入当期应纳税所得额并核算企业所得税；"
                           "若企业未自行调整，将存在少缴税款的隐患");
            strList.append("此收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万让会计利润得以增加，不过依据税法 “实际发生” 规定，此前计提的坏账准备在税务处理中并未被允许扣除；所以，该笔收益应作为纳税调增项目，归入当期应纳税所得额来计算企业所得税；"
                           "若企业未主动调整，会构成少缴税款的风险");
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万提高了会计利润，但按照税法 “实际发生” 原则，之前计提的坏账准备在税务层面未得到扣除；故而，这笔收益需列为纳税调增项，计入当期应纳税所得额并计算企业所得税；"
                           "若企业未自行进行调整，将面临少缴税款的风险");
            lstFX.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
            strList.clear();
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元增加了会计利润，但根据税法“实际发生”原则，此前计提的坏账准备在税务上并未扣除；因此，该笔收益应作为纳税调增项目，计入当期应纳税所得额并计算企业所得税；若企业未主动调整，"
                             "将构成少缴税款的风险");
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元使会计利润有所增加，但依据税法 “实际发生” 原则，之前计提的坏账准备在税务层面并未得到扣除；所以，这笔收益需作为纳税调增项，计入当期应纳税所得额并计算企业所得税；"
                           "若企业未自行进行调整，将会面临少缴税款的风险");
            strList.append("此收益 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元提升了会计利润，然而按照税法 “实际发生” 要求，此前计提的坏账准备在税务处理中并未允许扣除；故而，该笔收益应列为纳税调增项目，纳入当期应纳税所得额以计算企业所得税；"
                           "若企业未主动作出调整，会产生少缴税款的风险");
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元增加了会计利润，但根据税法 “实际发生” 原则，之前计提的坏账准备在税务上未获得扣除资格；因此，这笔收益需作为纳税调增内容，计入当期应纳税所得额并核算企业所得税；"
                           "若企业未自行调整，将存在少缴税款的隐患");
            strList.append("此收益 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元让会计利润得以增加，不过依据税法 “实际发生” 规定，此前计提的坏账准备在税务处理中并未被允许扣除；所以，该笔收益应作为纳税调增项目，归入当期应纳税所得额来计算企业所得税；"
                           "若企业未主动调整，会构成少缴税款的风险");
            strList.append("该收益 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元提高了会计利润，但按照税法 “实际发生” 原则，之前计提的坏账准备在税务层面未得到扣除；故而，这笔收益需列为纳税调增项，计入当期应纳税所得额并计算企业所得税；"
                           "若企业未自行进行调整，将面临少缴税款的风险");
            lstFX.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
            strList.clear();
            strList.append("在企业所得税汇算清缴时，主动将该笔 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万元的收益计入《纳税调整项目明细表》进行调增，确保当期应纳税所得额计算准确，避免因未调增而导致的少缴税款及滞纳金风险");
            strList.append("企业在进行所得税汇算清缴时，主动将这 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万元收益填入《纳税调整项目明细表》并作调增处理，能保证当期应纳税所得额计算精准，从而规避因未调增引发的少缴税款及产生滞纳金的风险");
            strList.append("在企业所得税汇算清缴环节，企业若主动将该笔 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万元收益纳入《纳税调整项目明细表》进行调增，可确保当期应纳税所得额核算准确，避免因未及时调增而出现少缴税款及面临滞纳金的风险");
            strList.append("企业开展所得税汇算清缴工作时，主动把这 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万元收益计入《纳税调整项目明细表》并完成调增，能够保证当期应纳税所得额计算无误，防止因未调增导致少缴税款及产生滞纳金的问题");
            strList.append("在企业所得税汇算清缴过程中，主动将该笔 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万元收益填入《纳税调整项目明细表》进行调增处理，可确保当期应纳税所得额计算准确，进而避免因未调增而造成少缴税款及承担滞纳金的风险");
            strList.append("企业进行所得税汇算清缴时，若主动将这 " + CWTJ_Base::GetLocaleDouble(bYuan?dxyjzss/10000.0f:dxyjzss)
                           + " 万元收益纳入《纳税调整项目明细表》并作调增，能保障当期应纳税所得额核算精准，有效规避因未调增引发的少缴税款及滞纳金风险");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
            strList.clear();
            strList.append("在企业所得税汇算清缴时，主动将该笔 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元的收益计入《纳税调整项目明细表》进行调增，确保当期应纳税所得额计算准确，避免因未调增而导致的少缴税款及滞纳金风险");
            strList.append("企业在进行所得税汇算清缴时，主动将这 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元收益填入《纳税调整项目明细表》并作调增处理，能保证当期应纳税所得额计算精准，从而规避因未调增引发的少缴税款及产生滞纳金的风险");
            strList.append("在企业所得税汇算清缴环节，企业若主动将该笔 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元收益纳入《纳税调整项目明细表》进行调增，可确保当期应纳税所得额核算准确，避免因未及时调增而出现少缴税款及面临滞纳金的风险");
            strList.append("企业开展所得税汇算清缴工作时，主动把这 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元收益计入《纳税调整项目明细表》并完成调增，能够保证当期应纳税所得额计算无误，防止因未调增导致少缴税款及产生滞纳金的问题");
            strList.append("在企业所得税汇算清缴过程中，主动将该笔 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元收益填入《纳税调整项目明细表》进行调增处理，可确保当期应纳税所得额计算准确，进而避免因未调增而造成少缴税款及承担滞纳金的风险");
            strList.append("企业进行所得税汇算清缴时，若主动将这 " + CWTJ_Base::GetLocaleDouble(dxyjzss)
                           + " 元收益纳入《纳税调整项目明细表》并作调增，能保障当期应纳税所得额核算精准，有效规避因未调增引发的少缴税款及滞纳金风险");
            lstYD.append(strList.at(GetRandomInt(strList.count()-1)));
#endif
#if 0
            else
            {
                strList.clear();
                strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元且金额不大，但其占营业收入比例仅 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + " 处于明显偏低水平，存在一定税务风险，可能反映出计税环节存在潜在问题 —— "
                               "例如，通过虚增小额成本费用、违规扩大税前扣除范围（如超标准列支部分费用）等方式小幅压低应纳税所得额，导致所得税费用与营收规模的匹配性偏离常态；尽管 "
                               + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元的绝对金额较小，引发预警概率较低，但这种比例异常仍可能引起税务机关对计税依据真实性的关注");
                strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元且金额不大，但其占营业收入比例仅 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + " 处于明显偏低水平，存在一定税务风险，可能体现出计税环节存在潜在问题 —— "
                               "例如，通过虚增小额成本费用、违规扩大税前扣除范围（如超标准列支部分费用）等方式小幅压低应纳税所得额，导致所得税费用与营收规模的匹配性偏离常态；尽管 "
                               + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元的绝对金额较小，引发预警概率较低，但这种比例异常仍可能引起税务机关对计税依据真实性的关注");
                strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元且金额不大，但其占营业收入比例仅 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + " 处于明显偏低水平，存在一定税务风险，可能反映出计税环节存在潜在问题 —— "
                               "例如，通过虚增小额成本费用、违规扩大税前扣除范围（如超标准列支部分费用）等方式小幅压低应纳税所得额，导致所得税费用与营收规模的匹配性偏离常规；尽管 "
                               + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元的绝对金额较小，引发预警概率较低，但这种比例异常仍可能引起税务机关对计税依据真实性的关注");
                strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元且金额不大，但其占营业收入比例仅 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + " 处于明显偏低水平，存在一定税务风险，可能显示出计税环节存在潜在问题 —— "
                               "例如，通过虚增小额成本费用、违规扩大税前扣除范围（如超标准列支部分费用）等方式小幅压低应纳税所得额，导致所得税费用与营收规模的匹配性偏离常态；尽管 "
                               + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元的绝对金额较小，引发预警概率较低，但这种比例异常仍可能引起税务机关对计税依据真实性的关注");
                strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元且金额不大，但其占营业收入比例仅 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + " 处于明显偏低水平，存在一定税务风险，可能反映出计税环节存在潜在问题 —— "
                               "例如，通过虚增小额成本费用、违规扩大税前扣除范围（如超标准列支部分费用）等方式小幅压低应纳税所得额，导致所得税费用与营收规模的匹配性偏离常态；尽管 "
                               + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元的绝对金额较小，触发预警概率较低，但这种比例异常仍可能引起税务机关对计税依据真实性的关注");
                strList.append("所得税费用 " + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元且金额不大，但其占营业收入比例仅 " + CWTJ_Base::GetBFB(dsdsfy, dyysr) + " 处于明显偏低水平，存在一定税务风险，可能体现出计税环节存在潜在问题 —— "
                               "例如，通过虚增小额成本费用、违规扩大税前扣除范围（如超标准列支部分费用）等方式小幅压低应纳税所得额，导致所得税费用与营收规模的匹配性偏离常规；尽管 "
                               + CWTJ_Base::GetLocaleDouble(dsdsfy) +
                               " 元的绝对金额较小，引发预警概率较低，但这种比例异常仍可能引起税务机关对计税依据真实性的关注");
            }
#endif
#if 0
    nTemp = 0;
    vecTemp.clear();
    if (qAbs(dgdzc_qm) > SWFX_YJJE(bYuan))
        vecTemp.push_back(1);
    if (qAbs(dgdzc_qc-dgdzc_qm) > SWFX_YJJE(bYuan))
        vecTemp.push_back(2);
    if (!qFuzzyCompare(dgdzc_qc, dgdzc_qm) && qAbs(dgdzc_qc-dgdzc_qm)<=SWFX_YJJE(bYuan))
            ++nXFBDCount;
    if (!vecTemp.empty())
        nTemp = vecTemp.at(GetRandomInt(vecTemp.size()-1));
    switch (nTemp)
    {
    case 1: // 期末大
        if (dgdzc_qm/dfldzchj_qm > dgdzcmaxzb)
        {
            strList.clear();
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产的比例达 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                           + " 的警戒线，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多计提折旧以增加税前扣除，或存在应费用化的支出违规资本化计入固定资产以延后纳税，导致少缴税款，面临补税与处罚风险");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例达 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                           + " 警戒线，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多计提折旧以增加税前扣除，或应费用化的支出违规资本化计入固定资产以延后纳税，造成少缴税款，面临补税与处罚风险");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产的比例为 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                           + " 的警戒线，最大税务风险在于通过虚增固定资产（如虚构采购、高估价值）多计提折旧来增加税前扣除，或存在应费用化的支出违规资本化计入固定资产以延后纳税，导致少缴税款，面临补税与处罚风险");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例达 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超出行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                           + " 的警戒线，最大税务风险是借助虚增固定资产（如虚构采购、高估价值）多计提折旧以增加税前扣除，或应费用化的支出违规资本化计入固定资产以延后纳税，致使少缴税款，面临补税与处罚风险");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产的比例达 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                           + " 警戒线，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多计提折旧从而增加税前扣除，或存在应费用化的支出违规资本化计入固定资产以延后纳税，导致少缴税款，面临补税与处罚风险");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例为 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                           + " 的警戒线，最大税务风险在于通过虚增固定资产（如虚构采购、高估价值）多计提折旧以增加税前扣除，或应费用化的支出违规资本化计入固定资产以延后纳税，造成少缴税款，面临补税与处罚风险");

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，处于合理水平，表明其规模与结构匹配经营实际，虚增资产、违规核算等调节税前扣除的可能性低，税务风险基本可控");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，处于合理水平，显示其规模与结构契合经营实际，虚增资产、违规核算等调节税前扣除的可能性低，税务风险基本可控");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产的比例为 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，处于合理水平，表明其规模与结构匹配经营实际，通过虚增资产、违规核算等调节税前扣除的可能性小，税务风险基本可控");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，处于合理水平，反映其规模与结构符合经营实际，虚增资产、违规核算等调节税前扣除的可能性较低，税务风险基本可控");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产的比例为 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，处于合理水平，意味着其规模与结构匹配经营实际，虚增资产、违规核算等调节税前扣除的可能性低，税务风险基本可控");
            strList.append("固定资产期末余额 " + CWTJ_Base::GetLocaleDouble(bYuan?dgdzc_qm/10000.0f:dgdzc_qm) + " 万，占非流动资产比例 "
                           + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，处于合理水平，体现其规模与结构契合经营实际，通过虚增资产、违规核算等调节税前扣除的可能性小，税务风险基本可控");
        }
        strReturn += strList.at(GetRandomInt(strList.count()-1));
        strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
        break;
    case 2: // 变动大
        if (dgdzc_qm/dfldzchj_qm > dgdzcmaxzb)
        {
            if (dgdzc_qm > dgdzc_qc)
            {
                strList.clear();
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，且其占非流动资产合计的比例达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超过行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 的警戒线，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多计提折旧以增加税前扣除，"
                               "或存在应资本化的支出违规计入固定资产以延后纳税，导致税款少缴，面临补税及处罚风险");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，且其占非流动资产合计的比例达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多提折旧以增加税前扣除，或应资本化支出违规计入固定资产以延后纳税，导致税款少缴，面临补税及处罚");
                strList.append("期末固定资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，且占非流动资产合计比例为 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超过行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大风险是虚增固定资产（如虚构采购、高估价值）多计提折旧来增加税前扣除，或应资本化支出违规计入固定资产延后纳税，造成税款少缴，面临补税及处罚风险");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，其占非流动资产合计的比例达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大税务风险是通过虚构采购、高估价值等虚增固定资产以多提折旧增加税前扣除，或应资本化支出违规计入固定资产延后纳税，导致税款少缴，面临补税及处罚");
                strList.append("期末固定资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，且占非流动资产合计比例达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超过行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大风险是虚增固定资产（如虚构采购、高估价值）多计提折旧以增加税前扣除，或应资本化支出违规计入固定资产延后纳税，致使税款少缴，面临补税及处罚风险");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，其占非流动资产合计的比例为 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大税务风险是通过虚构采购、高估价值等方式虚增固定资产多提折旧增加税前扣除，或应资本化支出违规计入固定资产延后纳税，导致税款少缴，面临补税及处罚");
            }
            else
            {
                strList.clear();
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，且其占非流动资产合计的比例仍达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "，超过行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 的警戒线，最大税务风险是通过违规处置固定资产（如隐瞒处置收入、虚增处置损失）少计应税收入或多列税前扣除，"
                                 "或存在提前报废、不合理计提减值等方式虚减资产以调节利润少缴税款，而该比例异常进一步印证了此类操作的可能性，面临补税及处罚风险");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，且其占非流动资产合计的比例仍为 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "、超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大税务风险是通过违规处置固定资产（如隐瞒处置收入、虚增处置损失）少计应税收入或多列税前扣除，"
                                 "或通过提前报废、不合理计提减值等虚减资产调节利润少缴税款，该比例异常进一步印证了此类操作的可能性，面临补税及处罚风险");
                strList.append("期末固定资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，且占非流动资产合计的比例仍达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "、超过行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大风险是违规处置固定资产（如隐瞒处置收入、虚增处置损失）导致少计应税收入或多列税前扣除，"
                                 "或存在提前报废、不合理计提减值等虚减资产以调节利润少缴税款的情况，而该比例异常更印证了此类操作的可能性，面临补税及处罚");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，其占非流动资产合计的比例仍达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "、超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大税务风险是通过隐瞒处置收入、虚增处置损失等违规处置固定资产行为少计应税收入或多列税前扣除，"
                                 "或通过提前报废、不合理计提减值虚减资产调节利润少缴税款，该比例异常进一步佐证了此类操作的可能性，面临补税及处罚风险");
                strList.append("期末固定资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，且其占非流动资产合计的比例仍为 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "、超过行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大风险是违规处置固定资产（如隐瞒处置收入、虚增处置损失）造成少计应税收入或多列税前扣除，"
                                 "或存在提前报废、不合理计提减值等虚减资产以调节利润少缴税款的行为，该比例异常进一步印证了此类操作的可能性，面临补税及处罚");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，其占非流动资产合计的比例仍达 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + "、超行业 " + CWTJ_Base::GetBFB(dgdzcmaxzb, 1.0f)
                               + " 警戒线，最大税务风险是通过违规处置固定资产（如隐瞒处置收入、虚增处置损失）少计应税收入或多列税前扣除，"
                                 "或借助提前报废、不合理计提减值等虚减资产调节利润少缴税款，而该比例异常更印证了此类操作的可能性，面临补税及处罚风险");
            }

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            if (dgdzc_qm > dgdzc_qc)
            {
                strList.clear();
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，虽变动不小，但占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超行业警戒线，与经营需求匹配合理，无显著虚增或违规扣除迹象，税务风险有但不高");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，虽变动不小，但占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超行业警戒线，与经营需求匹配合理，无明显虚增或违规扣除迹象，税务风险有但不高");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，虽变动较大，但其占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超行业警戒线，与经营需求匹配合理，无显著虚增或违规扣除迹象，税务风险存在但程度不高");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，虽变动不小，且占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超行业警戒线，与经营需求匹配合理，无显著虚增或违规扣除情况，税务风险有但不高");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，虽变动较大，可占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超行业警戒线，与经营需求匹配合理，无明显虚增或违规扣除迹象，税务风险存在但不高");
                strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                               + " 万，虽变动不小，但其占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超行业警戒线，与经营需求匹配合理，无显著虚增或违规扣除问题，税务风险有但不高");
            }
            else
            {
                strList.clear();
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，虽变动较大，但占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超警戒线，与经营调整匹配合理，无显著违规避税迹象，税务风险有但不高");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，虽变动较大，但占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超警戒线，与经营调整匹配合理，无明显违规避税迹象，税务风险有但不高");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，虽变动较大，且占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超警戒线，与经营调整匹配合理，无显著违规避税情况，税务风险存在但不高");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，虽变动较大，但其占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超警戒线，与经营调整匹配合理，无显著违规避税迹象，税务风险有但程度不高");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，虽变动较大，可占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超警戒线，与经营调整匹配合理，无明显违规避税迹象，税务风险有但不高");
                strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                               + " 万，虽变动较大，但其占非流动资产比例 " + CWTJ_Base::GetBFB(dgdzc_qm, dfldzchj_qm) + " 未超警戒线，与经营调整匹配合理，无显著违规避税问题，税务风险存在但不高");
            }

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
        strReturn += strList.at(GetRandomInt(strList.count()-1));
        strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
        break;
    }
#endif
#if 0
        if (dxsfy<=SWFX_YJJE(bYuan) && dglfy<=SWFX_YJJE(bYuan) && dyffy<=SWFX_YJJE(bYuan))
        {
            if (dxsfy!=0.0f && dglfy!=0.0f && dyffy!=0.0f)
            {
                strList.append("营收为 0 却产生销售、管理及研发费用，税务风险主要在于费用真实性易受质疑，可能被认定为虚列支出或与经营无关而无法税前扣除，研发费用若资料不全也会丧失加计扣除资格；"
                               "但由于费用规模不大，税务风险等级相对不高；"
                               "应对方面需确保费用与经营相关，留存合同、发票等凭证，研发费用单独核算并完备备查资料，主动说明零营收原因以证明合理性；"
                               "另要注意营收如长期为 0 却持续产生相关费用，则税务风险较高，更需强化证据留存以防止被查");
                strList.append("营收为 0 却有销售、管理及研发费用，虽因规模不大风险等级较低，但仍存在费用真实性遭疑、被认定为虚列或与经营无关而无法税前扣除的可能，研发费用资料不全也会失去加计扣除资格；"
                               "应对需保证费用与经营相关，留存凭证、单独核算研发费用并备好备查资料，主动说明零营收原因，且长期如此需强化证据留存以防核查");
                strList.append("零营收状态下产生销售、管理及研发费用，尽管费用规模不大使风险等级不高，但税务上仍可能因费用真实性受质疑、被判定为虚列或与经营无关而无法税前扣除，研发费用资料不全还会丧失加计扣除资格；"
                               "应对要确保费用与经营相关，留存合同发票等，研发费用单独核算并完善备查资料，主动解释零营收原因，长期如此则风险较高，需加强证据留存");
                strList.append("营收为 0 却发生销售、管理及研发费用，因费用规模有限风险等级相对较低，但存在费用真实性存疑、被视作虚列或与经营无关而不能税前扣除的风险，研发费用资料不全也会失去加计扣除资格；"
                               "应对需保证费用与经营相关，留存凭证、单独核算研发费用并备好资料，主动说明零营收原因，长期如此风险较高，更要强化证据留存");
                strList.append("零营收时产生销售、管理及研发费用，虽费用规模不大导致风险等级不高，但税务上可能质疑费用真实性，认定为虚列或与经营无关而不予税前扣除，研发费用资料不全也会丧失加计扣除资格；"
                               "应对需确保费用与经营相关，留存合同发票等，研发费用单独核算并完善备查资料，主动解释零营收原因，长期如此风险较高，需加强证据留存以防被查");
                strList.append("营收为 0 却有销售、管理及研发费用，由于费用规模不大，税务风险等级较低，但仍可能面临费用真实性受疑、被认定为虚列或与经营无关而无法税前扣除的情况，研发费用资料不全也会失去加计扣除资格；"
                               "应对要保证费用与经营相关，留存凭证、单独核算研发费用并备好备查资料，主动说明零营收原因，且长期如此风险较高，需强化证据留存避免被查");

                efxdj = efx_dfx;
            }
            else if (dxsfy!=0.0f && dglfy!=0.0f)
            {
                strList.append("营收为 0 却产生一定量销售费用和管理费用，税务风险主要在于费用真实性易受质疑，可能被认定为虚列支出或与经营活动无关而无法税前扣除，进而面临补税、滞纳金等风险；"
                               "但由于费用规模不大，税务风险等级相对不高；"
                               "应对方面需确保费用与企业经营行为直接相关，留存完整的合同、发票、支付凭证等佐证资料，可主动向税务机关说明零营收原因（如初创期、业务调整期等），以证明费用的合理性与必要性；"
                               "另要注意营收如长期为 0 却持续产生相关费用，则税务风险较高，更需强化证据留存以防止被查");
                strList.append("营收为 0 但有一定销售费用和管理费用，税务上易因费用真实性受疑，被认定为虚列或与经营无关而无法税前扣除，可能面临补税、滞纳金等；"
                               "不过费用规模不大时风险等级较低，应对需保证费用与经营直接相关，留存合同、发票等凭证，可主动说明零营收原因（如初创、业务调整）以证合理，长期如此则风险较高，需强化证据留存防核查");
                strList.append("零营收状态下产生一定销售和管理费用，税务风险主要是费用真实性可能遭质疑，被判定为虚列或与经营无关而无法税前扣除，进而有补税、滞纳金等风险；"
                               "因费用规模不大，风险等级相对不高，应对要确保费用与经营行为相关，留存完整凭证，主动解释零营收原因，长期如此则风险上升，需加强证据留存");
                strList.append("营收为 0 却发生一定销售费用和管理费用，可能因费用真实性存疑被认定为虚列或与经营无关，导致无法税前扣除，面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与经营直接相关，留存合同、发票等资料，主动说明零营收原因，长期如此风险较高，需强化证据留存");
                strList.append("零营收时产生一定销售和管理费用，税务上易因费用真实性受质疑，被视作虚列或与经营无关而无法税前扣除，存在补税、滞纳金等风险；"
                               "由于费用规模不大，风险等级相对不高，应对要确保费用与经营相关，留存完整凭证，可主动说明零营收原因，长期如此则风险较高，需加强证据留存防被查");
                strList.append("营收为 0 但有一定销售和管理费用，税务风险在于费用真实性可能被质疑，被认定为虚列或与经营无关而无法税前扣除，进而面临补税等风险；"
                               "因费用规模不大，风险等级较低，应对需保证费用与经营行为直接相关，留存凭证，主动解释零营收原因，长期如此风险较高，需强化证据留存");

                efxdj = efx_dfx;
            }
            else if (dxsfy!=0.0f && dyffy!=0.0f)
            {
                strList.append("营收为 0 却产生一定量销售费用和研发费用，税务风险主要体现在费用真实性易受质疑，可能被认定为虚列支出或与经营活动无关而无法税前扣除；"
                               "其中研发费用若未留存完整的立项、实验记录等备查资料，还可能丧失加计扣除资格，进而面临补税、滞纳金等风险；但由于费用规模不大，税务风险等级相对不高；"
                               "应对方面需确保费用与企业筹备、市场开拓或研发项目直接相关，留存合同、发票、支付凭证及研发活动全过程资料，以防被查时能证明费用的合理性与必要性");
                strList.append("营收为 0 却有一定销售费用和研发费用，税务上易因费用真实性存疑被认定为虚列或与经营无关，导致无法税前扣除；"
                               "研发费用若备查资料不全（如立项、实验记录缺失），还会失去加计扣除资格，面临补税、滞纳金等风险；"
                               "但因费用规模不大，风险等级相对较低，应对需保证费用与筹备、开拓或研发直接相关，留存合同、发票及研发全流程资料，以备核查时证明合理性");
                strList.append("零营收状态下产生一定销售和研发费用，税务风险主要是费用真实性可能遭质疑，被判定为虚列或与经营无关而无法税前扣除，研发费用若缺乏完整备查资料还会丧失加计扣除资格，存在补税等风险；"
                               "由于费用规模不大，风险等级不高，应对需确保费用与经营、研发相关，留存合同、发票及研发全过程资料，以防核查时能证明合理性");
                strList.append("营收为 0 却发生一定销售费用和研发费用，可能因费用真实性受质疑被认定为虚列或与经营无关，导致无法税前扣除，研发费用若备查资料不全（如立项记录缺失）还会失去加计扣除资格，面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与筹备、开拓或研发直接相关，留存完整凭证及研发资料，以备核查");
                strList.append("零营收时产生一定销售和研发费用，税务上易因费用真实性存疑被视作虚列或与经营无关，无法税前扣除，研发费用若缺乏立项、实验记录等资料还会丧失加计扣除资格，存在补税风险；"
                               "因费用规模不大，风险等级相对不高，应对需确保费用与经营、研发相关，留存合同、发票及研发全流程资料，以防被查时能证明合理性");
                strList.append("营收为 0 但有一定销售费用和研发费用，税务风险体现在费用真实性可能被质疑，被认定为虚列或与经营无关而无法税前扣除，研发费用若备查资料不全还会失去加计扣除资格，面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与筹备、开拓或研发直接相关，留存完整凭证及研发资料，以备核查时证明必要性");

                efxdj = efx_dfx;
            }
            else if (dglfy!=0.0f && dyffy!=0.0f)
            {
                strList.append("营收为 0 却产生一定量管理费用和研发费用，税务风险主要在于费用真实性易受质疑，可能被认定为虚列支出或与经营活动无关而无法税前扣除；"
                               "其中研发费用若未留存立项文件、实验记录等完整备查资料，还可能丧失加计扣除资格，进而面临补税、滞纳金等风险；但由于费用规模不大，税务风险等级相对不高；"
                               "应对需确保费用与企业筹备、日常运营或研发项目直接相关，留存合同、发票、支付凭证及研发活动全过程资料，以被核查时能证明费用的合理性与必要性");
                strList.append("营收为 0 却产生一定管理费用和研发费用，税务上易因费用真实性存疑被认定为虚列或与经营无关，导致无法税前扣除；"
                               "研发费用若缺乏立项文件、实验记录等完整资料，还会丧失加计扣除资格，面临补税等风险；"
                               "但因费用规模不大，风险等级较低，应对需保证费用与筹备、运营或研发相关，留存合同、发票及研发全流程资料，以备核查时证明合理性");
                strList.append("零营收状态下产生一定管理和研发费用，税务风险主要是费用真实性可能遭质疑，被判定为虚列或与经营无关而无法税前扣除，研发费用若备查资料不全还会失去加计扣除资格，存在补税、滞纳金等风险；"
                               "由于费用规模不大，风险等级相对不高，应对需确保费用与经营、研发相关，留存完整凭证及研发资料，以防核查时能证明必要性");
                strList.append("营收为 0 却发生一定管理费用和研发费用，可能因费用真实性受质疑被认定为虚列或与经营无关，导致无法税前扣除，研发费用若立项、实验记录等资料不全还会丧失加计扣除资格，面临补税风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与筹备、运营或研发直接相关，留存合同、发票及研发资料，以备核查");
                strList.append("零营收时产生一定管理和研发费用，税务上易因费用真实性存疑被视作虚列或与经营无关，无法税前扣除，研发费用若缺乏完整备查资料还会失去加计扣除资格，存在补税等风险；"
                               "因费用规模不大，风险等级相对不高，应对需确保费用与经营、研发相关，留存完整凭证及研发全过程资料，以防被查时能证明合理性");
                strList.append("营收为 0 但有一定管理费用和研发费用，税务风险体现在费用真实性可能被质疑，被认定为虚列或与经营无关而无法税前扣除，研发费用若备查资料不全（如立项文件缺失）还会丧失加计扣除资格，面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与筹备、运营或研发直接相关，留存凭证及研发资料，以备核查时证明必要性");

                efxdj = efx_dfx;
            }
            else if (dxsfy != 0.0f)
            {
                strList.append("营收为 0 却产生一定量销售费用，税务风险主要在于费用真实性易受质疑，可能被认定为虚列支出或与经营活动无关而无法税前扣除，进而面临补税、滞纳金等风险；"
                               "但由于费用规模不大，税务风险等级相对不高；"
                               "应对需确保费用与企业市场开拓、客户维护等经营行为直接相关，留存完整的合同、发票、支付凭证及费用支出明细，以证明费用的合理性与必要性");
                strList.append("营收为 0 却有一定销售费用，税务上易因费用真实性存疑被认定为虚列或与经营无关，导致无法税前扣除，面临补税、滞纳金等风险；"
                               "但因费用规模不大，风险等级较低，应对需保证费用与市场开拓、客户维护等经营行为相关，留存合同、发票及支出明细以证合理");
                strList.append("零营收状态下产生一定销售费用，税务风险主要是费用真实性可能遭质疑，被判定为虚列或与经营无关而无法税前扣除，存在补税等风险；"
                               "由于费用规模不大，风险等级相对不高，应对需确保费用与经营行为相关，留存完整凭证及明细以证明必要性");
                strList.append("营收为 0 却发生一定销售费用，可能因费用真实性受质疑被认定为虚列或与经营无关，导致无法税前扣除，面临补税风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与市场开拓等经营行为直接相关，留存合同、发票及支出明细以备核查");
                strList.append("零营收时产生一定销售费用，税务上易因费用真实性存疑被视作虚列或与经营无关，无法税前扣除，存在补税、滞纳金等风险；"
                               "因费用规模不大，风险等级相对不高，应对需确保费用与经营行为相关，留存完整凭证及明细以证合理");
                strList.append("营收为 0 但有一定销售费用，税务风险在于费用真实性可能被质疑，被认定为虚列或与经营无关而无法税前扣除，进而面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与市场开拓等经营行为直接相关，留存凭证及明细以证明必要性");

                efxdj = efx_dfx;
            }
            else if (dglfy != 0.0f)
            {
                strList.append("营收为 0 却产生一定量管理费用，税务风险主要在于费用真实性易受质疑，可能被认定为虚列支出或与经营活动无关（如混入股东个人消费等）而无法税前扣除，进而面临补税、滞纳金等风险；"
                               "但由于费用规模不大，税务风险等级相对不高；"
                               "应对需确保费用与企业筹备、日常运营等经营行为直接相关，留存完整的合同、发票、支付凭证及费用用途说明，以证明费用的合理性与必要性");
                strList.append("营收为 0 却有一定管理费用，税务上易因费用真实性存疑被认定为虚列或与经营无关（如包含股东个人消费等），导致无法税前扣除，面临补税、滞纳金等风险；"
                               "但因费用规模不大，风险等级较低，应对需保证费用与筹备、日常运营等经营行为相关，留存合同、发票及用途说明以证合理");
                strList.append("零营收状态下产生一定管理费用，税务风险主要是费用真实性可能遭质疑，被判定为虚列或与经营无关（如混入个人消费）而无法税前扣除，存在补税等风险；"
                               "由于费用规模不大，风险等级相对不高，应对需确保费用与经营行为相关，留存完整凭证及用途说明以证明必要性");
                strList.append("营收为 0 却发生一定管理费用，可能因费用真实性受质疑被认定为虚列或与经营无关（如股东个人消费列支），导致无法税前扣除，面临补税风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与筹备、运营等经营行为直接相关，留存合同、发票及用途说明以备核查");
                strList.append("零营收时产生一定管理费用，税务上易因费用真实性存疑被视作虚列或与经营无关（如含个人消费），无法税前扣除，存在补税、滞纳金等风险；"
                               "因费用规模不大，风险等级相对不高，应对需确保费用与经营行为相关，留存完整凭证及用途说明以证合理");
                strList.append("营收为 0 但有一定管理费用，税务风险在于费用真实性可能被质疑，被认定为虚列或与经营无关（如混入股东个人消费）而无法税前扣除，进而面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与筹备、日常运营等经营行为直接相关，留存凭证及用途说明以证明必要性");

                efxdj = efx_dfx;
            }
            else if (dyffy != 0.0f)
            {
                strList.append("营收为 0 却产生一定量研发费用，税务风险主要在于费用真实性易受质疑，可能被认定为虚列支出或与研发活动无关而无法税前扣除，"
                               "且若未留存完整的立项文件、实验记录、成果报告等备查资料，还可能丧失研发费用加计扣除资格，进而面临补税、滞纳金等风险；但由于费用规模不大，税务风险等级相对不高；"
                               "应对需确保费用与具体研发项目直接相关，规范归集研发人员薪酬、设备折旧、材料消耗等支出，留存全套研发过程资料，以证明费用的合理性与合规性");
                strList.append("营收为 0 却有一定研发费用，税务上易因费用真实性存疑被认定为虚列或与研发无关，导致无法税前扣除，且若缺乏立项文件、实验记录等完整资料，还会丧失加计扣除资格，面临补税等风险；"
                               "但因费用规模不大，风险等级较低，应对需保证费用与具体研发项目相关，规范归集支出并留存全套资料以证合理合规");
                strList.append("零营收状态下产生一定研发费用，税务风险主要是费用真实性可能遭质疑，被判定为虚列或与研发无关而无法税前扣除，备查资料不全还会失去加计扣除资格，存在补税、滞纳金等风险；"
                               "由于费用规模不大，风险等级相对不高，应对需确保费用与研发项目直接相关，规范归集支出并留存全套资料");
                strList.append("营收为 0 却发生一定研发费用，可能因费用真实性受质疑被认定为虚列或与研发无关，导致无法税前扣除，且立项、实验记录等资料不全时会丧失加计扣除资格，面临补税风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与具体研发项目相关，规范归集支出并留存全套资料以证合理合规");
                strList.append("零营收时产生一定研发费用，税务上易因费用真实性存疑被视作虚列或与研发无关，无法税前扣除，备查资料不全还会失去加计扣除资格，存在补税等风险；"
                               "因费用规模不大，风险等级相对不高，应对需确保费用与研发项目直接相关，规范归集支出并留存全套资料");
                strList.append("营收为 0 但有一定研发费用，税务风险在于费用真实性可能被质疑，被认定为虚列或与研发无关而无法税前扣除，且资料不全时会丧失加计扣除资格，面临补税等风险；"
                               "但费用规模不大时风险等级较低，应对需保证费用与具体研发项目相关，规范归集支出并留存全套资料以证合理合规");

                efxdj = efx_dfx;
            }
        }
        else
        {
            if (dxsfy>SWFX_YJJE(bYuan) && dglfy>SWFX_YJJE(bYuan) && dyffy>SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的销售费用、管理费用和研发费用，税务风险显著升高：费用真实性极易被税务机关质疑，可能被认定为虚列支出、与经营或研发活动无关（如混入无关消费）而无法税前扣除，"
                               "其中研发费用若备查资料不全还会丧失加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保费用与市场开拓、日常运营或具体研发项目直接相关，详细归集支出明细，留存完整的合同、发票、支付凭证及研发全流程资料（如立项文件、实验记录等），"
                               "通过充分举证证明费用的合理性与合规性，降低被重点核查风险");
                strList.append("营收为 0 却产生大额销售、管理及研发费用，税务风险明显上升：税务机关极易质疑费用真实性，可能认定为虚列支出或与经营、研发无关（如混入无关消费）而不予税前扣除，"
                               "研发费用若资料不全还会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需确保费用与市场开拓、运营或研发项目直接相关，细化支出归集，留存完整凭证及研发资料，通过充分举证证明合理合规，减少被重点核查可能");
                strList.append("零营收状态下产生大额销售、管理及研发费用，税务风险显著提高：费用真实性易遭税务机关质疑，可能被判定为虚列或与经营、研发无关而无法税前扣除，"
                               "研发费用备查资料不全还会丧失加计扣除资格，进而面临补税、罚款等；"
                               "应对需严格保证费用与市场开拓、运营或研发项目相关，详细归集支出，留存完整合同、发票及研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("营收为 0 却发生大额销售、管理及研发费用，税务风险大幅升高：税务机关极易质疑费用真实性，可能认定为虚列支出或与经营、研发无关（如含无关消费）而不予税前扣除，"
                               "研发费用资料不全还会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需确保费用与市场开拓、运营或研发项目直接相关，细化支出明细，留存完整凭证及研发资料，通过充分举证证明合理合规，减少被重点核查的可能");
                strList.append("零营收时产生大额销售、管理及研发费用，税务风险显著增加：费用真实性易被税务机关质疑，可能被视作虚列或与经营、研发无关而无法税前扣除，"
                               "研发费用备查资料不全还会丧失加计扣除资格，进而面临补税、罚款等；"
                               "应对需严格保证费用与市场开拓、运营或研发项目相关，详细归集支出，留存完整合同、发票及研发资料，通过充分举证证明合理合规，降低被重点核查风险");

                efxdj = efx_gfx;
            }
            else if (dxsfy>SWFX_YJJE(bYuan) && dglfy>SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的销售费用和管理费用，税务风险显著升高：费用真实性极易被税务机关质疑，"
                               "可能被认定为虚列支出或与经营活动无关（如混入股东个人消费、无关支出等）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保费用与市场开拓、客户维护、日常运营等经营行为直接相关，详细归集支出明细，留存完整的合同、发票、支付凭证及费用用途说明，"
                               "通过充分举证证明费用的合理性与必要性，降低被重点核查的风险");
                strList.append("营收为 0 却有大额销售费用和管理费用，税务风险明显上升：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营无关（如含股东个人消费、无关支出等）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与市场开拓、客户维护、日常运营等经营行为相关，细化支出明细，留存完整合同、发票、支付凭证及用途说明，通过充分举证证明合理必要，降低被重点核查风险");
                strList.append("零营收状态下产生大额销售和管理费用，税务风险显著升高：费用真实性易遭税务机关质疑，可能被判定为虚列或与经营活动无关（如混入个人消费、无关支出）而无法税前扣除，面临补税、罚款等；"
                               "应对需确保费用与市场开拓、客户维护、日常运营等直接相关，详细归集支出，留存完整凭证及用途说明，通过充分举证证明合理性与必要性，减少被重点核查的可能");
                strList.append("营收为 0 却发生大额销售费用和管理费用，税务风险大幅增加：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营无关（如包含股东个人消费、无关支出）而不予税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与市场开拓、客户维护、日常运营等经营行为直接相关，细化支出明细，留存完整合同、发票、支付凭证及用途说明，通过充分举证证明合理必要，降低被重点核查风险");
                strList.append("零营收时产生大额销售和管理费用，税务风险显著提高：费用真实性易被税务机关质疑，可能被视作虚列或与经营活动无关（如混入个人消费、无关支出等）而无法税前扣除，面临补税、罚款等；"
                               "应对需确保费用与市场开拓、客户维护、日常运营等相关，详细归集支出，留存完整凭证及用途说明，通过充分举证证明合理性与必要性，减少被重点核查的风险");
                strList.append("营收为 0 但有大额销售费用和管理费用，税务风险明显升高：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营无关（如含股东个人消费、无关支出）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与市场开拓、客户维护、日常运营等经营行为直接相关，细化支出明细，留存完整合同、发票、支付凭证及用途说明，通过充分举证证明合理必要，降低被重点核查的可能");

                efxdj = efx_gfx;
            }
            else if (dxsfy>SWFX_YJJE(bYuan) && dyffy>SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的销售费用和研发费用，税务风险显著升高：费用真实性极易被税务机关质疑，"
                               "可能被认定为虚列支出或与经营、研发活动无关（如混入无关消费）而无法税前扣除，其中研发费用若备查资料不全（如立项文件、实验记录缺失）还会丧失加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保费用分别与市场开拓等经营行为、具体研发项目直接相关，详细归集两类费用的支出明细，留存完整的合同、发票、支付凭证及研发全流程资料，"
                               "通过充分举证证明费用的合理性与合规性，降低被重点核查的风险");
                strList.append("营收为 0 却有大额销售费用和研发费用，税务风险明显上升：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营、研发无关（如含无关消费）而无法税前扣除，研发费用若备查资料不全（如缺立项文件、实验记录）还会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用分别与市场开拓等经营行为、具体研发项目相关，细化两类费用明细，留存完整凭证及研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("零营收状态下产生大额销售和研发费用，税务风险显著升高：费用真实性易遭税务机关质疑，"
                               "可能被判定为虚列或与经营、研发活动无关（如混入无关消费）而无法税前扣除，研发费用资料不全还会丧失加计扣除资格，进而面临补税、罚款等；"
                               "应对需确保费用分别与市场开拓等、具体研发项目直接相关，详细归集两类支出，留存完整合同、发票及研发资料，通过充分举证证明合理合规，减少被重点核查可能");
                strList.append("营收为 0 却发生大额销售费用和研发费用，税务风险大幅增加：税务机关极易质疑费用真实性，可能认定为虚列支出或与经营、研发无关（如包含无关消费）而不予税前扣除，"
                               "研发费用若缺立项文件等资料还会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用分别与市场开拓等经营行为、具体研发项目相关，细化两类费用明细，留存完整凭证及研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("零营收时产生大额销售和研发费用，税务风险显著提高：费用真实性易被税务机关质疑，可能被视作虚列或与经营、研发活动无关（如混入无关消费等）而无法税前扣除，"
                               "研发费用备查资料不全还会丧失加计扣除资格，面临补税、罚款等；"
                               "应对需确保费用分别与市场开拓等、具体研发项目直接相关，详细归集两类支出，留存完整合同、发票及研发资料，通过充分举证证明合理合规，减少被重点核查风险");
                strList.append("营收为 0 但有大额销售费用和研发费用，税务风险明显升高：税务机关极易质疑费用真实性，可能认定为虚列支出或与经营、研发无关（如含无关消费）而无法税前扣除，"
                               "研发费用若缺实验记录等资料还会失去加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用分别与市场开拓等经营行为、具体研发项目相关，细化两类费用明细，留存完整凭证及研发资料，通过充分举证证明合理合规，降低被重点核查可能");

                efxdj = efx_gfx;
            }
            else if (dglfy>SWFX_YJJE(bYuan) && dyffy>SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的管理费用和研发费用，税务风险显著升高：费用真实性极易被税务机关质疑，"
                               "可能被认定为虚列支出或与经营、研发活动无关（如混入股东个人消费、无关支出等）而无法税前扣除，"
                               "其中研发费用若备查资料不全（如立项文件、实验记录缺失）还会丧失加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保管理费用与企业日常运营、筹备等经营行为直接相关，研发费用与具体研发项目直接相关，详细归集两类费用的支出明细，"
                               "留存完整的合同、发票、支付凭证、费用用途说明及研发全流程资料，通过充分举证证明费用的合理性与合规性，降低被重点核查的风险");
                strList.append("营收为 0 却有大额管理费用和研发费用，税务风险明显上升：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营、研发无关（如含股东个人消费、无关支出等）而无法税前扣除，研发费用若备查资料不全（如缺立项文件、实验记录）还会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需严格保证管理费用与日常运营、筹备等经营行为相关，研发费用与具体研发项目相关，细化两类费用明细，留存完整凭证、用途说明及研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("零营收状态下产生大额管理和研发费用，税务风险显著升高：费用真实性易遭税务机关质疑，"
                               "可能被判定为虚列或与经营、研发活动无关（如混入个人消费、无关支出）而无法税前扣除，研发费用资料不全还会丧失加计扣除资格，进而面临补税、罚款等；"
                               "应对需确保管理费用与日常运营等经营行为直接相关，研发费用与具体研发项目直接相关，详细归集两类支出，留存完整合同、发票、用途说明及研发资料，通过充分举证证明合理合规，减少被重点核查可能");
                strList.append("营收为 0 却发生大额管理费用和研发费用，税务风险大幅增加：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营、研发无关（如包含股东个人消费、无关支出）而不予税前扣除，研发费用若缺立项文件等资料还会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需严格保证管理费用与日常运营等经营行为相关，研发费用与具体研发项目相关，细化两类费用明细，留存完整凭证、用途说明及研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("零营收时产生大额管理和研发费用，税务风险显著提高：费用真实性易被税务机关质疑，可能被视作虚列或与经营、研发活动无关（如混入个人消费、无关支出等）而无法税前扣除，"
                               "研发费用备查资料不全还会丧失加计扣除资格，面临补税、罚款等；"
                               "应对需确保管理费用与日常运营等经营行为直接相关，研发费用与具体研发项目直接相关，详细归集两类支出，留存完整合同、发票、用途说明及研发资料，通过充分举证证明合理合规，减少被重点核查风险");
                strList.append("营收为 0 但有大额管理费用和研发费用，税务风险明显升高：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与经营、研发无关（如含股东个人消费、无关支出）而无法税前扣除，研发费用若缺实验记录等资料还会失去加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证管理费用与日常运营等经营行为相关，研发费用与具体研发项目相关，细化两类费用明细，留存完整凭证、用途说明及研发资料，通过充分举证证明合理合规，降低被重点核查可能");

                efxdj = efx_gfx;
            }
            else if (dxsfy > SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的销售费用，税务风险显著升高：费用真实性极易被税务机关质疑，"
                               "可能被认定为虚列支出或与市场开拓、客户维护等经营活动无关（如混入无关消费、不合理支出）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保费用与企业市场拓展、品牌推广等经营行为直接相关，详细归集支出明细（如广告投放、业务招待等具体用途），"
                               "留存完整的合同、发票、支付凭证及费用支出依据，通过充分举证证明费用的合理性与必要性，降低被重点核查的风险");
                strList.append("营收为 0 却有大额销售费用，税务风险明显上升：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与市场开拓、客户维护等经营活动无关（如含无关消费、不合理支出）而无法税前扣除，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与市场拓展、品牌推广等经营行为相关，细化支出明细（如广告投放、业务招待等具体用途），留存完整凭证及支出依据，通过充分举证证明合理必要，降低被重点核查风险");
                strList.append("零营收状态下产生大额销售费用，税务风险显著升高：费用真实性易遭税务机关质疑，"
                               "可能被判定为虚列或与市场开拓等经营活动无关（如混入无关消费、不合理支出）而无法税前扣除，进而面临补税、罚款等；"
                               "应对需确保费用与市场拓展、品牌推广等直接相关，详细归集支出明细（如广告投放等具体用途），留存完整合同、发票及支出依据，通过充分举证证明合理性与必要性，减少被重点核查可能");
                strList.append("营收为 0 却发生大额销售费用，税务风险大幅增加：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与市场开拓等经营活动无关（如包含不合理支出）而不予税前扣除，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与市场拓展、品牌推广等经营行为相关，细化支出明细（如业务招待等具体用途），留存完整凭证及支出依据，通过充分举证证明合理必要，降低被重点核查风险");
                strList.append("零营收时产生大额销售费用，税务风险显著提高：费用真实性易被税务机关质疑，可能被视作虚列或与市场开拓等经营活动无关（如混入无关消费、不合理支出等）而无法税前扣除，面临补税、罚款等；"
                               "应对需确保费用与市场拓展、品牌推广等直接相关，详细归集支出明细（如广告投放等具体用途），留存完整合同、发票及支出依据，通过充分举证证明合理性与必要性，减少被重点核查风险");
                strList.append("营收为 0 但有大额销售费用，税务风险明显升高：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与市场开拓等经营活动无关（如含无关消费、不合理支出）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与市场拓展、品牌推广等经营行为相关，细化支出明细（如业务招待等具体用途），留存完整凭证及支出依据，通过充分举证证明合理必要，降低被重点核查可能");

                efxdj = efx_gfx;
            }
            else if (dglfy > SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的管理费用，税务风险显著升高：费用真实性极易被税务机关质疑，"
                               "可能被认定为虚列支出或与企业日常运营、筹备等经营活动无关（如混入股东个人消费、不合理行政支出等）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保费用与企业组织管理、行政办公等经营行为直接相关，详细归集支出明细（如人员薪酬、办公租赁、水电通讯等具体用途），"
                               "留存完整的合同、发票、支付凭证及费用用途说明，通过充分举证证明费用的合理性与必要性，降低被重点核查的风险");
                strList.append("营收为 0 却有大额管理费用，税务风险明显上升：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与企业日常运营、筹备等经营活动无关（如含股东个人消费、不合理行政支出等）而无法税前扣除，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与组织管理、行政办公等经营行为相关，细化支出明细（如人员薪酬、办公租赁等具体用途），留存完整凭证及用途说明，通过充分举证证明合理必要，降低被重点核查风险");
                strList.append("零营收状态下产生大额管理费用，税务风险显著升高：费用真实性易遭税务机关质疑，"
                               "可能被判定为虚列或与日常运营等经营活动无关（如混入个人消费、不合理行政支出）而无法税前扣除，进而面临补税、罚款等；"
                               "应对需确保费用与组织管理、行政办公等直接相关，详细归集支出明细（如水电通讯等具体用途），留存完整合同、发票及用途说明，通过充分举证证明合理性与必要性，减少被重点核查可能");
                strList.append("营收为 0 却发生大额管理费用，税务风险大幅增加：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与日常运营等经营活动无关（如包含不合理行政支出）而不予税前扣除，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与组织管理、行政办公等经营行为相关，细化支出明细（如人员薪酬等具体用途），留存完整凭证及用途说明，通过充分举证证明合理必要，降低被重点核查风险");
                strList.append("零营收时产生大额管理费用，税务风险显著提高：费用真实性易被税务机关质疑，"
                               "可能被视作虚列或与日常运营等经营活动无关（如混入股东个人消费、不合理支出等）而无法税前扣除，面临补税、罚款等；"
                               "应对需确保费用与组织管理、行政办公等直接相关，详细归集支出明细（如办公租赁等具体用途），留存完整合同、发票及用途说明，通过充分举证证明合理性与必要性，减少被重点核查风险");
                strList.append("营收为 0 但有大额管理费用，税务风险明显升高：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与日常运营等经营活动无关（如含个人消费、不合理行政支出）而无法税前扣除，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与组织管理、行政办公等经营行为相关，细化支出明细（如水电通讯等具体用途），留存完整凭证及用途说明，通过充分举证证明合理必要，降低被重点核查可能");

                efxdj = efx_gfx;
            }
            else if (dyffy > SWFX_YJJE(bYuan))
            {
                strList.append("营收为 0 却产生金额较大的研发费用，税务风险显著升高：费用真实性极易被税务机关质疑，"
                               "可能被认定为虚列支出或与具体研发项目无关（如混入无关成本、非研发性支出等）而无法税前扣除，"
                               "且若未留存完整的立项文件、实验记录、成果报告等备查资料，还会丧失研发费用加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格确保费用与特定研发项目直接相关，规范归集研发人员薪酬、设备折旧、材料消耗等支出明细，留存全套研发过程资料，通过充分举证证明费用的合理性与合规性，降低被重点核查的风险");
                strList.append("营收为 0 却有大额研发费用，税务风险明显上升：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与具体研发项目无关（如含无关成本、非研发性支出等）而无法税前扣除，且若缺乏完整立项文件、实验记录等备查资料，"
                               "还会失去研发费用加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与特定研发项目相关，规范归集研发人员薪酬等支出明细，留存全套研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("零营收状态下产生大额研发费用，税务风险显著升高：费用真实性易遭税务机关质疑，"
                               "可能被判定为虚列或与具体研发项目无关（如混入无关成本、非研发支出）而无法税前扣除，备查资料不全还会丧失加计扣除资格，进而面临补税、罚款等；"
                               "应对需确保费用与特定研发项目直接相关，规范归集设备折旧等支出明细，留存全套研发过程资料，通过充分举证证明合理性与合规性，减少被重点核查可能");
                strList.append("营收为 0 却发生大额研发费用，税务风险大幅增加：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与具体研发项目无关（如包含非研发性支出）而不予税前扣除，且未留存完整成果报告等资料会失去加计扣除资格，面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与特定研发项目相关，规范归集材料消耗等支出明细，留存全套研发资料，通过充分举证证明合理合规，降低被重点核查风险");
                strList.append("零营收时产生大额研发费用，税务风险显著提高：费用真实性易被税务机关质疑，"
                               "可能被视作虚列或与具体研发项目无关（如混入无关成本、非研发性支出等）而无法税前扣除，备查资料不全还会丧失加计扣除资格，面临补税、罚款等；"
                               "应对需确保费用与特定研发项目直接相关，规范归集研发人员薪酬等支出明细，留存全套研发过程资料，通过充分举证证明合理性与合规性，减少被重点核查风险");
                strList.append("营收为 0 但有大额研发费用，税务风险明显升高：税务机关极易质疑费用真实性，"
                               "可能认定为虚列支出或与具体研发项目无关（如含非研发性支出、无关成本）而无法税前扣除，且若缺完整立项文件等备查资料，还会失去研发费用加计扣除资格，进而面临补税、滞纳金及罚款；"
                               "应对需严格保证费用与特定研发项目相关，规范归集设备折旧等支出明细，留存全套研发资料，通过充分举证证明合理合规，降低被重点核查可能");

                efxdj = efx_gfx;
            }
        }

        if (!strList.empty())
            strReturn = strList.at(GetRandomInt(strList.count()-1));

        return strReturn;
#endif
#if 0
if (dch_qm-dch_qc > SWFX_YJJE(bYuan)) // 增长的金额较大
{
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        if (cwbb.lrb.dyysr_bq < cwbb.lrb.dyysr_sq)
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增长至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额较大而营收却反而下降，存在虚增存货成本以少缴税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额较大而营收反降，存在虚增存货成本以少缴税款的风险");
            strList.append("营收下降之际，存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额较大，隐含虚增存货成本少缴税款的可能");
            strList.append("存货增长金额较大（从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），营收却反而下降，不排除通过虚增存货成本减少纳税的情况");
            strList.append("营收反降但存货增长金额较大（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万升至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），存在以虚增存货成本方式规避税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额显著，营收却下降，可能存在虚增存货成本少缴税款的问题");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else if (cwbb.lrb.dyysr_bq == cwbb.lrb.dyysr_bq)
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额较大而营收却持平，存在虚增存货成本以少缴税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额较大而营收持平，存在虚增存货成本以少缴税款的风险");
            strList.append("营收维持不变，存货却从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额较大，隐含通过虚增存货成本减少纳税的可能");
            strList.append("存货增长金额较大（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）而营收持平，不排除虚增存货成本以少缴税款的情况");
            strList.append("营收持平但存货增长金额较大（从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万升至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），存在以虚增存货成本方式规避税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额显著，营收却未变动，可能存在虚增存货成本少缴税款的问题");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else // 营收也是增长的
        {
            if (dch_qc!=0.0f && cwbb.lrb.dyysr_sq!=0.0f)
            {
                if ((dch_qm-dch_qc)/qAbs(dch_qc) > (cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)/qAbs(cwbb.lrb.dyysr_sq))
                {
                    strList.clear();
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc))
                                   + "（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）高于营收的增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + "，存在虚增存货成本的风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（从 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）超营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + "，存在虚增存货成本的风险");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 低于存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc)
                                   + " 万至 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），隐含虚增存货成本的可能");
                    strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），高于营收 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 的增幅，不排除虚增存货成本的情况");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 不及存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc)
                                   + " 万升至 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），存在虚增存货成本的风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）较营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 偏高，可能存在虚增存货成本的问题");
                    lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
                }
                else if (qFuzzyCompare((dch_qm-dch_qc)/qAbs(dch_qc), (cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)/qAbs(cwbb.lrb.dyysr_sq)))
                {
                    strList.clear();
                    strList.append("存货与营收同幅增长（" + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），需关注存货计价准确性及成本结转合规性风险");
                    strList.append("存货与营收均增长 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc)
                                   + " 万至 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需警惕存货计价及成本结转的税务合规风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc)
                                   + " 万到 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）与营收增幅持平，应关注存货计价准确性及成本结转合规性");
                    strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc))
                                   + "）与营收增幅一致，存在存货计价及成本结转不合规风险");
                    strList.append("存货和营收同增 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（存货 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需核查存货计价与成本结转的税务合规性");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）与营收增幅相同，应警惕存货计价及成本结转的税务风险");
                    lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
                }
                else
                {
                    strList.clear();
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）低于营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + "，需关注存货成本结转是否过度或收入确认合规性风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）不及营收 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 的增幅，需警惕存货成本结转过度或收入确认不合规风险");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq))
                                   + " 高于存货 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），应关注存货成本结转是否过度及收入确认合规性");
                    strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 更大，存在存货成本结转过度或收入确认风险");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 超存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc)
                                   + " 万至 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需核查存货成本结转是否过度及收入确认合规性");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）低于营收 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 的增幅，应警惕存货成本结转或收入确认的税务合规风险");
                    lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
                }
            }
            else
            {
                strList.clear();
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万 增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需关注存货成本结转与收入确认的匹配性及合规性风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认的匹配度及合规风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需警惕存货成本结转与收入确认的匹配性及合规性问题");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需核查存货成本结转与收入确认的匹配情况及合规性风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认是否匹配及合规性风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需留意存货成本结转与收入确认的匹配性及合规性风险");
                lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
            }
        }
    }
    else // 营收不能同比
    {
        if (dch_qc != 0.0f)
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅"
                           + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），需关注存货增长与营收规模匹配性及成本核算合规性风险");
            strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），应关注其与营收规模的匹配性及成本核算合规风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                           + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），需警惕存货增长与营收规模的匹配度及成本核算合规性");
            strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需关注其与营收规模是否匹配及成本核算是否合规的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                           + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），应关注存货增长与营收规模的适配性及成本核算合规风险");
            strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需核查其与营收规模的匹配情况及成本核算合规性风险");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万 增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需关注存货成本结转与收入确认的匹配性及合规性风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认的匹配度及合规风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需警惕存货成本结转与收入确认的匹配性及合规性问题");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需核查存货成本结转与收入确认的匹配情况及合规性风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认是否匹配及合规性风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需留意存货成本结转与收入确认的匹配性及合规性风险");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
    }
}
else // 增长幅度不大
{
    if (!cwbb.lrb.bSQIsBNLJ)
    {
        if (cwbb.lrb.dyysr_bq < cwbb.lrb.dyysr_sq)
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增长至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额虽有限但营收却反而下降，存在虚增存货成本以少缴税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额有限而营收反降，存在虚增存货成本少缴税款的风险");
            strList.append("营收下降而存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额有限，隐含通过虚增存货成本减少纳税的可能");
            strList.append("存货增长金额有限（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），营收却反而下降，不排除虚增存货成本以少缴税款的情况");
            strList.append("营收反降但存货增长金额有限（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万升至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），存在以虚增存货成本方式规避税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增长至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额有限，营收却下降，可能存在虚增存货成本少缴税款的问题");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else if (cwbb.lrb.dyysr_bq == cwbb.lrb.dyysr_bq)
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额有限而营收却持平，不排除虚增存货成本以少缴税款的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，增长金额有限而营收持平，或存在虚增存货成本以少缴税款的情况");
            strList.append("营收维持不变，存货却从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额有限，隐含通过虚增存货成本减少纳税的风险");
            strList.append("存货增长金额有限（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）而营收持平，可能存在虚增存货成本以少缴税款的问题");
            strList.append("营收持平但存货增长金额有限（从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万升至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），不排除以虚增存货成本方式规避税款的可能");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增长至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万且增长金额有限，营收未变，存在虚增存货成本少缴税款的潜在风险");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else // 营收也是增长的
        {
            if (dch_qc!=0.0f && cwbb.lrb.dyysr_sq!=0.0f)
            {
                if ((dch_qm-dch_qc)/qAbs(dch_qc) > (cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)/qAbs(cwbb.lrb.dyysr_sq))
                {
                    strList.clear();
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc)
                                   + " 万至 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）高于营收的增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + "，存在虚增存货成本的风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（从 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）超营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + "，存在虚增存货成本的风险");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 低于存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），隐含虚增存货成本的可能");
                    strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），高于营收 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 的增幅，不排除虚增存货成本的情况");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 不及存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（" + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万升至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），存在虚增存货成本的风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）较营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 偏高，可能存在虚增存货成本的问题");
                    lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
                }
                else if (qFuzzyCompare((dch_qm-dch_qc)/qAbs(dch_qc), (cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq)/qAbs(cwbb.lrb.dyysr_sq)))
                {
                    strList.clear();
                    strList.append("存货与营收同幅增长（" + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），需关注存货计价准确性及成本结转合规性风险");
                    strList.append("存货与营收均增长 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需警惕存货计价及成本结转的税务合规风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）与营收增幅持平，应关注存货计价准确性及成本结转合规性");
                    strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "）与营收增幅一致，存在存货计价及成本结转不合规风险");
                    strList.append("存货和营收同增 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（存货 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需核查存货计价与成本结转的税务合规性");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）与营收增幅相同，应警惕存货计价及成本结转的税务风险");
                    lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
                }
                else
                {
                    strList.clear();
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）低于营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + "，需关注存货成本结转是否过度或收入确认合规性风险");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）不及营收 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 的增幅，需警惕存货成本结转过度或收入确认不合规风险");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 高于存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），应关注存货成本结转是否过度及收入确认合规性");
                    strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），营收增幅 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 更大，存在存货成本结转过度或收入确认风险");
                    strList.append("营收增幅 " + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 超存货 "
                                   + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + " 的增幅（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需核查存货成本结转是否过度及收入确认合规性");
                    strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                                   + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万）低于营收 "
                                   + CWTJ_Base::GetBFB(cwbb.lrb.dyysr_bq-cwbb.lrb.dyysr_sq, qAbs(cwbb.lrb.dyysr_sq)) + " 的增幅，应警惕存货成本结转或收入确认的税务合规风险");
                    lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
                }
            }
            else
            {
                strList.clear();
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万 增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需关注存货成本结转与收入确认的匹配性及合规性风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认的匹配度及合规风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需警惕存货成本结转与收入确认的匹配性及合规性问题");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需核查存货成本结转与收入确认的匹配情况及合规性风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认是否匹配及合规性风险");
                strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                               + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需留意存货成本结转与收入确认的匹配性及合规性风险");
                lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
            }
        }
    }
    else // 营收不能同比
    {
        if (dch_qc != 0.0f)
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                           + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），需关注存货增长与营收规模匹配性及成本核算合规性风险");
            strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），应关注其与营收规模的匹配性及成本核算合规风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                           + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），需警惕存货增长与营收规模的匹配度及成本核算合规性");
            strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万到 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需关注其与营收规模是否匹配及成本核算是否合规的风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万（增幅 "
                           + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "），应关注存货增长与营收规模的适配性及成本核算合规风险");
            strList.append("存货增幅 " + CWTJ_Base::GetBFB(dch_qm-dch_qc, qAbs(dch_qc)) + "（"
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万），需核查其与营收规模的匹配情况及成本核算合规性风险");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
        else
        {
            strList.clear();
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万 增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需关注存货成本结转与收入确认的匹配性及合规性风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认的匹配度及合规风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需警惕存货成本结转与收入确认的匹配性及合规性问题");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需核查存货成本结转与收入确认的匹配情况及合规性风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，应关注存货成本结转与收入确认是否匹配及合规性风险");
            strList.append("存货从 " + CWTJ_Base::GetLocaleDouble(bYuan?dch_qc/10000.0f:dch_qc) + " 万增至 "
                           + CWTJ_Base::GetLocaleDouble(bYuan?dch_qm/10000.0f:dch_qm) + " 万，需留意存货成本结转与收入确认的匹配性及合规性风险");
            lstReturn.append(strList.at(GetRandomInt(strList.count()-1)));
        }
    }
}
#endif

#if 0
    if (dch_qm>dch_qc && dch_qm-dch_qc>SWFX_YJJE(bYuan))
    {
        if (dldzchj_qm!=0.0f && dch_qm/dldzchj_qm>dchmaxzb)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("存货期末大幅增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qm-dch_qc)/10000.0f:(dch_qm-dch_qc))
                           + " 万，最大税务风险是虚增存货以多列成本少缴税款，或存在已实现销售（如货物已发出但未开票）就不确认收入、不结转成本，导致应税收入少计，面临补税及处罚风险");
            strList.append("存货期末大幅增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qm-dch_qc)/10000.0f:(dch_qm-dch_qc))
                           + " 万，最大税务风险在于虚增存货以多列成本少缴税款，或已实现销售（如货物已发出但未开票）却不确认收入、不结转成本，导致应税收入少计，面临补税及处罚");
            strList.append("期末存货增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qm-dch_qc)/10000.0f:(dch_qm-dch_qc))
                           + " 万，最大风险是通过虚增存货多列成本少缴税款，或存在已实现销售（如货物发出未开票）却不确认收入、不结转成本的情况，致使应税收入少计，有补税及处罚风险");
            strList.append("存货期末大幅增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qm-dch_qc)/10000.0f:(dch_qm-dch_qc))
                           + " 万，最大税务风险为虚增存货多列成本少缴税，或已实现销售（如货物已发出但未开票）就不确认收入、不结转成本，导致应税收入少计，面临补税和处罚");
            strList.append("期末存货增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qm-dch_qc)/10000.0f:(dch_qm-dch_qc))
                           + " 万，最大风险是虚增存货以多列成本少缴税款，或已实现销售（如货物发出未开票）却不确认收入、不结转成本，使应税收入少计，面临补税及处罚");
            strList.append("存货期末大幅增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qm-dch_qc)/10000.0f:(dch_qm-dch_qc))
                           + " 万，最大税务风险在于虚增存货多列成本少缴税款，或存在已实现销售（如货物已发出但未开票）却不确认收入、不结转成本，致使应税收入少计，有补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (dch_qm<dch_qc && dch_qc-dch_qm>SWFX_YJJE(bYuan))
    {
        if (dldzchj_qm!=0.0f && dch_qm/dldzchj_qm>dchmaxzb)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("存货期末大幅减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qc-dch_qm)/10000.0f:(dch_qc-dch_qm))
                           + " 万，最大税务风险是实际有销售增长却隐瞒部分销售行为（如销售未开票就不计收入）或虚增成本（如人为提高单位成本、超额结转数量），导致应税收入少计或税前扣除超标，面临补税及处罚风险");
            strList.append("存货期末大幅减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qc-dch_qm)/10000.0f:(dch_qc-dch_qm))
                           + " 万，最大税务风险在于实际销售增长却隐瞒部分销售（如未开票便不计收入），或通过人为提高单位成本、超额结转数量等虚增成本，导致应税收入少计或税前扣除超标，面临补税及处罚");
            strList.append("期末存货减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qc-dch_qm)/10000.0f:(dch_qc-dch_qm))
                           + " 万，最大风险是实际有销售增长却隐瞒部分销售行为（如销售未开票就不计收入），或存在人为提高单位成本、超额结转数量等虚增成本情况，致使应税收入少计或扣除超标，有补税及处罚风险");
            strList.append("存货期末大幅减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qc-dch_qm)/10000.0f:(dch_qc-dch_qm))
                           + " 万，最大税务风险为实际销售增长时隐瞒部分销售（如未开票就不计收入），或虚增成本（如人为提高单位成本、超额结转数量），导致应税收入少计或税前扣除超标，面临补税和处罚");
            strList.append("期末存货减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qc-dch_qm)/10000.0f:(dch_qc-dch_qm))
                           + " 万，最大风险是实际销售增长却隐瞒部分销售（如未开票便不计收入），或通过人为提高单位成本、超额结转数量虚增成本，使应税收入少计或扣除超标，面临补税及处罚");
            strList.append("存货期末大幅减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dch_qc-dch_qm)/10000.0f:(dch_qc-dch_qm))
                           + " 万，最大税务风险在于实际有销售增长却隐瞒部分销售行为（如销售未开票不计收入），或虚增成本（如人为提高单位成本、超额结转数量），致使应税收入少计或税前扣除超标，有补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(dch_qc, dch_qm))
        ++nXFBDCount;
#endif
#if 0
    if (dgdzc_qm>dgdzc_qc && dgdzc_qm-dgdzc_qc>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && dgdzc_qm/dfldzchj_qm>dgdzcmaxzb)
        {
            strList.clear();
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                           + " 万，最大的税务风险是通过虚增固定资产（如虚构采购业务、高估资产价值）多计提折旧以增加税前扣除，或存在应费用化的支出违规资本化计入固定资产以延迟纳税，"
                             "导致当期应纳税额少缴，面临税务机关核查后的补税及处罚风险");
            strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                           + " 万，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多提折旧以增加税前扣除，或把应费用化的支出违规资本化计入固定资产来延迟纳税，"
                             "造成当期应纳税额少缴，面临税务机关核查后的补税及处罚");
            strList.append("期末固定资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                           + " 万，最大风险是虚增固定资产（如虚构采购业务、高估资产价值）以多计提折旧增加税前扣除，或存在应费用化的支出违规资本化计入固定资产从而延迟纳税，"
                             "导致当期应纳税额少缴，面临税务核查后的补税及处罚风险");
            strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                           + " 万，最大税务风险是通过虚构采购、高估价值等虚增固定资产，多计提折旧以增加税前扣除，或应费用化支出违规资本化计入固定资产来延迟纳税，"
                             "致使当期应纳税额少缴，面临税务机关核查后的补税及处罚");
            strList.append("期末固定资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                           + " 万，最大风险是虚增固定资产（如虚构采购业务、高估资产价值）多提折旧以增加税前扣除，或把应费用化的支出违规资本化计入固定资产以延迟纳税，"
                             "导致当期应纳税额少缴，面临税务核查后的补税及处罚");
            strList.append("固定资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qm-dgdzc_qc)/10000.0f:(dgdzc_qm-dgdzc_qc))
                           + " 万，最大税务风险是通过虚增固定资产（如虚构采购、高估价值）多计提折旧增加税前扣除，或存在应费用化的支出违规资本化计入固定资产从而延迟纳税，"
                             "造成当期应纳税额少缴，面临税务机关核查后的补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (dgdzc_qm<dgdzc_qc && dgdzc_qc-dgdzc_qm>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && dgdzc_qm/dfldzchj_qm>dgdzcmaxzb)
        {
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                           + " 万，最大的税务风险是通过隐瞒固定资产处置收入（如销售未确认收入）少计应税所得，或虚增处置损失、违规计提减值准备等方式多列税前扣除，"
                             "亦或是提前报废资产以不合理结转成本，导致当期应纳税额少缴，面临补税及处罚风险");
            strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                           + " 万，最大税务风险是隐瞒固定资产处置收入（如销售未确认收入）以少计应税所得，或通过虚增处置损失、违规计提减值准备等多列税前扣除，"
                             "亦或是提前报废资产不合理结转成本，导致当期应纳税额少缴，面临补税及处罚风险");
            strList.append("期末固定资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                           + " 万，最大风险是通过隐瞒处置收入（如销售未确认收入）少计应税所得，或虚增处置损失、违规计提减值准备等多列税前扣除，"
                             "亦或是提前报废资产以不合理结转成本，造成当期应纳税额少缴，面临补税及处罚");
            strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                           + " 万，最大税务风险是隐瞒固定资产处置收入（如销售未确认收入）少计应税所得，或虚增处置损失、违规计提减值准备等多列税前扣除，"
                             "以及提前报废资产不合理结转成本，导致当期应纳税额少缴，面临补税及处罚风险");
            strList.append("期末固定资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                           + " 万，最大风险是通过隐瞒固定资产处置收入（如销售未确认收入）少计应税所得，或虚增处置损失、违规计提减值准备等方式多列税前扣除，"
                             "亦或是提前报废资产不合理结转成本，致使当期应纳税额少缴，面临补税及处罚");
            strList.append("固定资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dgdzc_qc-dgdzc_qm)/10000.0f:(dgdzc_qc-dgdzc_qm))
                           + " 万，最大税务风险是隐瞒处置收入（如销售未确认收入）以少计应税所得，或虚增处置损失、违规计提减值准备等多列税前扣除，"
                             "亦或是提前报废资产不合理结转成本，导致当期应纳税额少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(dgdzc_qc, dgdzc_qm))
        ++nXFBDCount;
#endif
#if 0
    if (dwxzc_qm>dwxzc_qc && dwxzc_qm-dwxzc_qc>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && dwxzc_qm/dfldzchj_qm>dwxzcmaxzb)
        {
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("无形资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qm-dwxzc_qc)/10000.0f:(dwxzc_qm-dwxzc_qc))
                           + " 万，最大税务风险是通过虚构取得成本、高估价值等虚增无形资产，或违规将应费用化支出资本化，多计提摊销以增加税前扣除，导致当期税款少缴，面临补税及处罚风险");
            strList.append("无形资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qm-dwxzc_qc)/10000.0f:(dwxzc_qm-dwxzc_qc))
                           + " 万，最大税务风险是通过虚构取得成本、高估价值等虚增该资产，或违规将应费用化支出资本化，进而多计提摊销增加税前扣除，导致当期税款少缴，面临补税及处罚风险");
            strList.append("期末无形资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qm-dwxzc_qc)/10000.0f:(dwxzc_qm-dwxzc_qc))
                           + " 万，最大税务风险是虚构取得成本、高估价值等虚增无形资产，或违规将应费用化支出资本化，多计提摊销以增加税前扣除，造成当期税款少缴，面临补税及处罚");
            strList.append("无形资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qm-dwxzc_qc)/10000.0f:(dwxzc_qm-dwxzc_qc))
                           + " 万，最大税务风险是借助虚构取得成本、高估价值等虚增该资产，或违规将应费用化支出资本化，多计提摊销增加税前扣除，致使当期税款少缴，面临补税及处罚风险");
            strList.append("期末无形资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qm-dwxzc_qc)/10000.0f:(dwxzc_qm-dwxzc_qc))
                           + " 万，最大税务风险是通过虚构取得成本、高估价值等虚增无形资产，或违规将应费用化支出资本化，多计提摊销以增加税前扣除，导致当期税款少缴，面临补税及处罚");
            strList.append("无形资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qm-dwxzc_qc)/10000.0f:(dwxzc_qm-dwxzc_qc))
                           + " 万，最大税务风险是虚构取得成本、高估价值等虚增该资产，或违规将应费用化支出资本化，多计提摊销增加税前扣除，造成当期税款少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (dwxzc_qm<dwxzc_qc && dwxzc_qc-dwxzc_qm>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && dwxzc_qm/dfldzchj_qm>dwxzcmaxzb)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("无形资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qc-dwxzc_qm)/10000.0f:(dwxzc_qc-dwxzc_qm))
                           + " 万，最大税务风险是通过隐瞒处置收入、虚增处置损失，或违规核销、提前摊销等方式少计应税所得或多列扣除，导致税款少缴，面临补税及处罚风险");
            strList.append("无形资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qc-dwxzc_qm)/10000.0f:(dwxzc_qc-dwxzc_qm))
                           + " 万，最大税务风险是通过隐瞒处置收入、虚增处置损失，或违规核销、提前摊销等少计应税所得或多列扣除，导致税款少缴，面临补税及处罚风险");
            strList.append("期末无形资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qc-dwxzc_qm)/10000.0f:(dwxzc_qc-dwxzc_qm))
                           + " 万，最大风险是隐瞒处置收入、虚增处置损失，或违规核销、提前摊销等少计应税所得或多列扣除，造成税款少缴，面临补税及处罚");
            strList.append("无形资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qc-dwxzc_qm)/10000.0f:(dwxzc_qc-dwxzc_qm))
                           + " 万，最大税务风险是借助隐瞒处置收入、虚增处置损失，或违规核销、提前摊销等少计应税所得或多列扣除，致使税款少缴，面临补税及处罚风险");
            strList.append("期末无形资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qc-dwxzc_qm)/10000.0f:(dwxzc_qc-dwxzc_qm))
                           + " 万，最大风险是通过隐瞒处置收入、虚增处置损失，或违规核销、提前摊销等少计应税所得或多列扣除，导致税款少缴，面临补税及处罚");
            strList.append("无形资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dwxzc_qc-dwxzc_qm)/10000.0f:(dwxzc_qc-dwxzc_qm))
                           + " 万，最大税务风险是隐瞒处置收入、虚增处置损失，或违规核销、提前摊销等少计应税所得或多列扣除，造成税款少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";
            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(dwxzc_qc, dwxzc_qm))
        ++nXFBDCount;
#endif
#if 0
    if (ddysdszc_qm>ddysdszc_qc && ddysdszc_qm-ddysdszc_qc>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && ddysdszc_qm/dfldzchj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("递延所得税资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qm-ddysdszc_qc)/10000.0f:(ddysdszc_qm-ddysdszc_qc))
                           + " 万，最大的税务风险是通过不合理确认该资产（如过度计提资产减值准备、违规确认可抵扣暂时性差异等）虚增金额，从而少计当期所得税费用，"
                             "导致当期应纳税款少缴，面临税务机关核查后补税及处罚的风险");
            strList.append("递延所得税资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qm-ddysdszc_qc)/10000.0f:(ddysdszc_qm-ddysdszc_qc))
                           + " 万，最大税务风险是通过不合理确认该资产（如过度计提资产减值准备、违规确认可抵扣暂时性差异等）虚增金额，进而少计当期所得税费用，"
                             "导致当期应纳税款少缴，面临税务机关核查后的补税及处罚风险");
            strList.append("期末递延所得税资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qm-ddysdszc_qc)/10000.0f:(ddysdszc_qm-ddysdszc_qc))
                           + " 万，最大风险是通过过度计提资产减值准备、违规确认可抵扣暂时性差异等不合理方式确认并虚增该资产金额，从而少计当期所得税费用，"
                             "造成当期应纳税款少缴，面临税务机关核查后的补税及处罚");
            strList.append("递延所得税资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qm-ddysdszc_qc)/10000.0f:(ddysdszc_qm-ddysdszc_qc))
                           + " 万，最大税务风险是借助不合理确认（如过度计提资产减值准备、违规确认可抵扣暂时性差异等）虚增该资产金额，以少计当期所得税费用，"
                             "导致当期应纳税款少缴，面临税务机关核查后补税及处罚的风险");
            strList.append("期末递延所得税资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qm-ddysdszc_qc)/10000.0f:(ddysdszc_qm-ddysdszc_qc))
                           + " 万，最大风险是通过不合理确认该资产（如过度计提资产减值准备、违规确认可抵扣暂时性差异等）虚增金额，致使少计当期所得税费用，"
                             "造成当期应纳税款少缴，面临税务机关核查后的补税及处罚风险");
            strList.append("递延所得税资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qm-ddysdszc_qc)/10000.0f:(ddysdszc_qm-ddysdszc_qc))
                           + " 万，最大税务风险是通过过度计提资产减值准备、违规确认可抵扣暂时性差异等不合理方式确认该资产以虚增金额，进而少计当期所得税费用，"
                             "导致当期应纳税款少缴，面临税务机关核查后补税及处罚");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (ddysdszc_qm<ddysdszc_qc && ddysdszc_qc-ddysdszc_qm>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && ddysdszc_qm/dfldzchj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("递延所得税资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qc-ddysdszc_qm)/10000.0f:(ddysdszc_qc-ddysdszc_qm))
                           + " 万，最大税务风险是前期不合理确认的该资产被转回时，未按规定调整应纳税所得额，或通过违规减少该资产掩盖前期虚增问题，导致税款核算不实，面临补税及处罚风险");
            strList.append("递延所得税资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qc-ddysdszc_qm)/10000.0f:(ddysdszc_qc-ddysdszc_qm))
                           + " 万，最大税务风险是前期不合理确认的该资产转回时，未按规定调整应纳税所得额，或违规减少该资产以掩盖前期虚增问题，导致税款核算不实，面临补税及处罚风险");
            strList.append("期末递延所得税资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qc-ddysdszc_qm)/10000.0f:(ddysdszc_qc-ddysdszc_qm))
                           + " 万，最大风险是前期不合理确认的该资产被转回时，未按规定调整应纳税所得额，或通过违规减少该资产掩盖前期虚增问题，造成税款核算不实，面临补税及处罚");
            strList.append("递延所得税资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qc-ddysdszc_qm)/10000.0f:(ddysdszc_qc-ddysdszc_qm))
                           + " 万，最大税务风险是前期不合理确认的该资产转回时，未按规定调整应纳税所得额，或违规减少该资产以掩盖前期虚增问题，致使税款核算不实，面临补税及处罚风险");
            strList.append("期末递延所得税资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qc-ddysdszc_qm)/10000.0f:(ddysdszc_qc-ddysdszc_qm))
                           + " 万，最大风险是前期不合理确认的该资产被转回时，未按规定调整应纳税所得额，或通过违规减少该资产掩盖前期虚增问题，导致税款核算不实，面临补税及处罚");
            strList.append("递延所得税资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(ddysdszc_qc-ddysdszc_qm)/10000.0f:(ddysdszc_qc-ddysdszc_qm))
                           + " 万，最大税务风险是前期不合理确认的该资产转回时，未按规定调整应纳税所得额，或违规减少该资产以掩盖前期虚增问题，造成税款核算不实，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(ddysdszc_qc, ddysdszc_qm))
        ++nXFBDCount;
#endif
#if 0
    if (dcqgqtz_qm>dcqgqtz_qc && dcqgqtz_qm-dcqgqtz_qc>SWFX_YJJE(bYuan))
    {
        if (dsyzqyhj_qm>0.0f && dcqgqtz_qm/dsyzqyhj_qm>0.5)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("长期股权投资期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qm-dcqgqtz_qc)/10000.0f:(dcqgqtz_qm-dcqgqtz_qc))
                           + " 万，最大税务风险是通过虚构投资、高估价值虚增资产，或对非货币性资产投资未按规定视同销售缴税、权益法核算收益税会差异调整不当，导致税款少缴，面临补税及处罚");
            strList.append("长期股权投资期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qm-dcqgqtz_qc)/10000.0f:(dcqgqtz_qm-dcqgqtz_qc))
                           + " 万，最大税务风险是通过虚构投资、高估价值虚增资产，或对非货币性资产投资未按规定视同销售缴税、权益法核算收益税会差异调整不当，造成税款少缴，面临补税及处罚");
            strList.append("期末长期股权投资增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qm-dcqgqtz_qc)/10000.0f:(dcqgqtz_qm-dcqgqtz_qc))
                           + " 万，最大税务风险是借助虚构投资、高估价值虚增资产，或对非货币性资产投资未按规定视同销售缴税、权益法核算收益税会差异调整不当，导致税款少缴，面临补税及处罚");
            strList.append("长期股权投资期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qm-dcqgqtz_qc)/10000.0f:(dcqgqtz_qm-dcqgqtz_qc))
                           + " 万，最大税务风险是通过虚构投资、高估价值虚增资产，或对非货币性资产投资未按规定视同销售缴税、权益法核算收益税会差异调整不当，致使税款少缴，面临补税及处罚");
            strList.append("期末长期股权投资增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qm-dcqgqtz_qc)/10000.0f:(dcqgqtz_qm-dcqgqtz_qc))
                           + " 万，最大税务风险是虚构投资、高估价值虚增资产，或对非货币性资产投资未按规定视同销售缴税、权益法核算收益税会差异调整不当，导致税款少缴，面临补税及处罚");
            strList.append("长期股权投资期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qm-dcqgqtz_qc)/10000.0f:(dcqgqtz_qm-dcqgqtz_qc))
                           + " 万，最大税务风险是通过虚构投资、高估价值虚增资产，或对非货币性资产投资未按规定视同销售缴税、权益法核算收益税会差异调整不当，导致税款少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (dcqgqtz_qm<dcqgqtz_qc && dcqgqtz_qc-dcqgqtz_qm>SWFX_YJJE(bYuan))
    {
        if (dsyzqyhj_qm>0.0f && dcqgqtz_qm/dsyzqyhj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("长期股权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qc-dcqgqtz_qm)/10000.0f:(dcqgqtz_qc-dcqgqtz_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增处置损失，或对投资损失未按规定申报扣除，导致应税所得少计，面临补税及处罚风险");
            strList.append("长期股权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qc-dcqgqtz_qm)/10000.0f:(dcqgqtz_qc-dcqgqtz_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增处置损失，或对投资损失未按规定申报扣除，造成应税所得少计，面临补税及处罚风险");
            strList.append("期末长期股权投资减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qc-dcqgqtz_qm)/10000.0f:(dcqgqtz_qc-dcqgqtz_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增处置损失，或对投资损失未按规定申报扣除，导致应税所得少计，面临补税及处罚");
            strList.append("长期股权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qc-dcqgqtz_qm)/10000.0f:(dcqgqtz_qc-dcqgqtz_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增处置损失，或对投资损失未按规定申报扣除，致使应税所得少计，面临补税及处罚风险");
            strList.append("期末长期股权投资减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qc-dcqgqtz_qm)/10000.0f:(dcqgqtz_qc-dcqgqtz_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增处置损失，或对投资损失未按规定申报扣除，造成应税所得少计，面临补税及处罚");
            strList.append("长期股权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dcqgqtz_qc-dcqgqtz_qm)/10000.0f:(dcqgqtz_qc-dcqgqtz_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增处置损失，或对投资损失未按规定申报扣除，导致应税所得少计，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(dcqgqtz_qc, dcqgqtz_qm))
        ++nXFBDCount;
#endif
#if 0
    if (djyxjrzc_qm>djyxjrzc_qc && djyxjrzc_qm-djyxjrzc_qc>SWFX_YJJE(bYuan))
    {
        if (dldzchj_qm!=0.0f && djyxjrzc_qm/dldzchj_qm>djyxjrzcmaxzb)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("交易性金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qm-djyxjrzc_qc)/10000.0f:(djyxjrzc_qm-djyxjrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴纳增值税，导致税款少缴，面临补税及处罚");
            strList.append("交易性金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qm-djyxjrzc_qc)/10000.0f:(djyxjrzc_qm-djyxjrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴纳增值税，造成税款少缴，面临补税及处罚");
            strList.append("期末交易性金融资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qm-djyxjrzc_qc)/10000.0f:(djyxjrzc_qm-djyxjrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴纳增值税，导致税款少缴，面临补税及处罚");
            strList.append("交易性金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qm-djyxjrzc_qc)/10000.0f:(djyxjrzc_qm-djyxjrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴纳增值税，致使税款少缴，面临补税及处罚");
            strList.append("期末交易性金融资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qm-djyxjrzc_qc)/10000.0f:(djyxjrzc_qm-djyxjrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴纳增值税，造成税款少缴，面临补税及处罚风险");
            strList.append("交易性金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qm-djyxjrzc_qc)/10000.0f:(djyxjrzc_qm-djyxjrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴纳增值税，导致税款少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (djyxjrzc_qm<djyxjrzc_qc && djyxjrzc_qc-djyxjrzc_qm>SWFX_YJJE(bYuan))
    {
        if (dldzchj_qm!=0.0f && djyxjrzc_qm/dldzchj_qm>djyxjrzcmaxzb)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("交易性金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qc-djyxjrzc_qm)/10000.0f:(djyxjrzc_qc-djyxjrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，导致应税所得少计，面临补税及处罚");
            strList.append("交易性金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qc-djyxjrzc_qm)/10000.0f:(djyxjrzc_qc-djyxjrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，造成应税所得少计，面临补税及处罚");
            strList.append("期末交易性金融资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qc-djyxjrzc_qm)/10000.0f:(djyxjrzc_qc-djyxjrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，导致应税所得少计，面临补税及处罚");
            strList.append("交易性金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qc-djyxjrzc_qm)/10000.0f:(djyxjrzc_qc-djyxjrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，致使应税所得少计，面临补税及处罚");
            strList.append("期末交易性金融资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qc-djyxjrzc_qm)/10000.0f:(djyxjrzc_qc-djyxjrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，造成应税所得少计，面临补税及处罚风险");
            strList.append("交易性金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djyxjrzc_qc-djyxjrzc_qm)/10000.0f:(djyxjrzc_qc-djyxjrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，导致应税所得少计，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(djyxjrzc_qc, djyxjrzc_qm))
        ++nXFBDCount;
#endif
#if 0
    if (djrzc_qm>djrzc_qc && djrzc_qm-djrzc_qc>SWFX_YJJE(bYuan))
    {
        if (dldzchj_qm!=0.0f && djrzc_qm/dldzchj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qm-djrzc_qc)/10000.0f:(djrzc_qm-djrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴税，导致税款少缴，面临补税及处罚");
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qm-djrzc_qc)/10000.0f:(djrzc_qm-djrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴税，造成税款少缴，面临补税及处罚");
            strList.append("期末以公允价值计量且其变动计入当期损益的金融资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qm-djrzc_qc)/10000.0f:(djrzc_qm-djrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴税，导致税款少缴，面临补税及处罚");
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qm-djrzc_qc)/10000.0f:(djrzc_qm-djrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴税，致使税款少缴，面临补税及处罚");
            strList.append("期末以公允价值计量且其变动计入当期损益的金融资产增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qm-djrzc_qc)/10000.0f:(djrzc_qm-djrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴税，造成税款少缴，面临补税及处罚风险");
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末增加 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qm-djrzc_qc)/10000.0f:(djrzc_qm-djrzc_qc))
                           + " 万，最大税务风险是未按税法规定对公允价值变动收益进行纳税调整，或涉及金融商品转让未足额缴税，导致税款少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (djrzc_qm<djrzc_qc && djrzc_qc-djrzc_qm>SWFX_YJJE(bYuan))
    {
        if (dldzchj_qm!=0.0f && djrzc_qm/dldzchj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qc-djrzc_qm)/10000.0f:(djrzc_qc-djrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，导致应税所得少计，面临补税及处罚");
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qc-djrzc_qm)/10000.0f:(djrzc_qc-djrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，造成应税所得少计，面临补税及处罚");
            strList.append("期末以公允价值计量且其变动计入当期损益的金融资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qc-djrzc_qm)/10000.0f:(djrzc_qc-djrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，导致应税所得少计，面临补税及处罚");
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qc-djrzc_qm)/10000.0f:(djrzc_qc-djrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，致使应税所得少计，面临补税及处罚");
            strList.append("期末以公允价值计量且其变动计入当期损益的金融资产减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qc-djrzc_qm)/10000.0f:(djrzc_qc-djrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，造成应税所得少计，面临补税及处罚风险");
            strList.append("以公允价值计量且其变动计入当期损益的金融资产期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(djrzc_qc-djrzc_qm)/10000.0f:(djrzc_qc-djrzc_qm))
                           + " 万，最大税务风险是处置时隐瞒转让收入、虚增损失，或未按规定对金融商品转让损益计算缴纳增值税，导致应税所得少计，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(djrzc_qc, djrzc_qm))
        ++nXFBDCount;
#endif
#if 0
    if (dzqtz_qm>dzqtz_qc && dzqtz_qm-dzqtz_qc>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && dzqtz_qm/dfldzchj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("债权投资期末增长 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qm-dzqtz_qc)/10000.0f:(dzqtz_qm-dzqtz_qc))
                           + " 万，最大税务风险是隐瞒利息收入、违规税前扣除相关损失，或通过虚增投资成本调节应纳税所得，导致税款少缴，面临补税及处罚");
            strList.append("债权投资期末增长 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qm-dzqtz_qc)/10000.0f:(dzqtz_qm-dzqtz_qc))
                           + " 万，最大税务风险是隐瞒利息收入、违规税前扣除相关损失，或通过虚增投资成本调节应纳税所得，造成税款少缴，面临补税及处罚");
            strList.append("期末债权投资增长 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qm-dzqtz_qc)/10000.0f:(dzqtz_qm-dzqtz_qc))
                           + " 万，最大税务风险是隐瞒利息收入、违规税前扣除相关损失，或通过虚增投资成本调节应纳税所得，导致税款少缴，面临补税及处罚");
            strList.append("债权投资期末增长 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qm-dzqtz_qc)/10000.0f:(dzqtz_qm-dzqtz_qc))
                           + " 万，最大税务风险是隐瞒利息收入、违规税前扣除相关损失，或通过虚增投资成本调节应纳税所得，致使税款少缴，面临补税及处罚");
            strList.append("期末债权投资增长 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qm-dzqtz_qc)/10000.0f:(dzqtz_qm-dzqtz_qc))
                           + " 万，最大税务风险是隐瞒利息收入、违规税前扣除相关损失，或通过虚增投资成本调节应纳税所得，造成税款少缴，面临补税及处罚风险");
            strList.append("债权投资期末增长 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qm-dzqtz_qc)/10000.0f:(dzqtz_qm-dzqtz_qc))
                           + " 万，最大税务风险是隐瞒利息收入、违规税前扣除相关损失，或通过虚增投资成本调节应纳税所得，导致税款少缴，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (dzqtz_qm<dzqtz_qc && dzqtz_qc-dzqtz_qm>SWFX_YJJE(bYuan))
    {
        if (dfldzchj_qm!=0.0f && dzqtz_qm/dfldzchj_qm>0.5f)
        {

            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_gfx)
                efxdj = efx_gfx;
        }
        else
        {
            strList.clear();
            strList.append("债权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qc-dzqtz_qm)/10000.0f:(dzqtz_qc-dzqtz_qm))
                           + " 万，最大税务风险是虚增处置损失、隐瞒转让收益，或违规扣除不可税前扣除的支出，导致应税所得少计，面临补税及处罚");
            strList.append("债权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qc-dzqtz_qm)/10000.0f:(dzqtz_qc-dzqtz_qm))
                           + " 万，最大税务风险是虚增处置损失、隐瞒转让收益，或违规扣除不可税前扣除的支出，造成应税所得少计，面临补税及处罚");
            strList.append("期末债权投资减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qc-dzqtz_qm)/10000.0f:(dzqtz_qc-dzqtz_qm))
                           + " 万，最大税务风险是虚增处置损失、隐瞒转让收益，或违规扣除不可税前扣除的支出，导致应税所得少计，面临补税及处罚");
            strList.append("债权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qc-dzqtz_qm)/10000.0f:(dzqtz_qc-dzqtz_qm))
                           + " 万，最大税务风险是虚增处置损失、隐瞒转让收益，或违规扣除不可税前扣除的支出，致使应税所得少计，面临补税及处罚");
            strList.append("期末债权投资减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qc-dzqtz_qm)/10000.0f:(dzqtz_qc-dzqtz_qm))
                           + " 万，最大税务风险是虚增处置损失、隐瞒转让收益，或违规扣除不可税前扣除的支出，造成应税所得少计，面临补税及处罚风险");
            strList.append("债权投资期末减少 " + CWTJ_Base::GetLocaleDouble(bYuan?(dzqtz_qc-dzqtz_qm)/10000.0f:(dzqtz_qc-dzqtz_qm))
                           + " 万，最大税务风险是虚增处置损失、隐瞒转让收益，或违规扣除不可税前扣除的支出，导致应税所得少计，面临补税及处罚风险");
            strReturn += strList.at(GetRandomInt(strList.count()-1));
            strReturn += "；</p>\n                <p class=\"text-gray-600 text-lg\">";

            if (efxdj < efx_dfx)
                efxdj = efx_dfx;
        }
    }
    else if (!qFuzzyCompare(dzqtz_qc, dzqtz_qm))
        ++nXFBDCount;
#endif
