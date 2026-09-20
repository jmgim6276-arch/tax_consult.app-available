#ifndef CWTJBASE_H
#define CWTJBASE_H

#include <QString>
#include "app/financialvalues.h"
#include <QColor>
#include <QDate>
#include <vector>
#include <QRect>
#include <set>
using namespace std;

enum ENUM_SWFX_Part
{
    eswfx_part_sflzb = 0,
    eswfx_part_wl,
    eswfx_part_srcbfy,
    eswfx_part_syzqy,
    eswfx_part_zc,
    eswfx_part_yjsf,
    eswfx_part_lrsyzb,
};

typedef struct _SWFX_UNIT
{
    ENUM_SWFX_Part epart;
    bool bHaveValue;
    double dfs;
    double dqz;
public:
    _SWFX_UNIT()
    {
        epart      = eswfx_part_sflzb;
        bHaveValue = false;
        dfs        = 1.0;
        dqz        = 0.0;
    }
}SWFX_UNIT;

typedef struct _SWFX_MS
{
    ENUM_SWFX_Part epart;
    QString strTitle;
    QString strMS;
}SWFX_MS;

typedef struct _CWZT_RESULT
{
    // Values of ENUM_CWBB_TD (declared below); selection order matches titles.
    vector<int> advantageRuleIds;
    vector<int> weaknessRuleIds;
    QStringList strListAdv;
    QStringList strListWeak;
    QStringList strListYD;
    QStringList strListAdvMS;
    QStringList strListWeakMS;
    QStringList strListYDMS;
    QString strEnding;
}CWZT_RESULT;

typedef struct _SWFX_RESULT
{
    int nfs;
    SWFX_UNIT sflzb;
    SWFX_UNIT wl;
    SWFX_UNIT srcbfy;
    SWFX_UNIT syzqy;
    SWFX_UNIT zc;
    SWFX_UNIT yjsf;
    SWFX_UNIT lrsyzb;
    QString strFSTitle;
    QString strFSMS;
    vector<SWFX_MS> vecAdv;
    vector<SWFX_MS> vecWeak;
public:
    _SWFX_RESULT()
    {
        nfs = 0;
        sflzb.epart  = eswfx_part_sflzb;
        wl.epart     = eswfx_part_wl;
        srcbfy.epart = eswfx_part_srcbfy;
        syzqy.epart  = eswfx_part_syzqy;
        zc.epart     = eswfx_part_zc;
        yjsf.epart   = eswfx_part_yjsf;
        lrsyzb.epart = eswfx_part_lrsyzb;
    }
}SWFX_RESULT;

enum ENUM_SW_FX
{
    eswfx_gmll_dfyl_gsfl = 0, // 高毛利、高税负率和低费用率，有可能是虚开卖发票
    eswfx_dmll_gfyl_dsfl,     // 低毛利、低税负率和高费用率，可能存在虚增成本、隐瞒收入
    eswfx_dmll_dsfl,          // 低毛利、低税负率，可能隐瞒收入、虚增采购成本
    eswfx_gmll_gfyl_dsdssfl,    // 高毛利、低所得税税负率、高费用率：虚增费用
    eswfx_mllzc_fylzc_dsdssfl_gyffy, // 毛利率正常、费用率正常、所得税税负率低下，研发费用高
    eswfx_gmll_gfyl_sdssflzc,        // 高毛利率、高费用率、所得税税负率正常
    eswfx_dmll_dfyl_sdssflzc,        // 低毛利率、低费用率、所得税税负率正常
    eswfx_gmll_fylzc_dsfl,           // 高毛利率、费用率正常，税负率偏低
    eswfx_gfyl,                      // 高费用率
    eswfx_gmll_dfyl,                 // 高毛利率、低费用率
    eswfx_dmll,                      // 毛利率低下
    eswfx_gmll,                      // 高毛利率
    eswfx_dsdssfl,                   // 所得税税负率低下
    eswfx_gsdssfl,                   // 所得税税负率高
    eswfx_dzzssfl,                   // 增值税税负率低下
    eswfx_gzzssfl,                   // 增值税税负率高
    eswfx_dfyl,                      // 费用率低下
    eswfx_yysris0_yycbandfygg,       // 营业收入为0，但是营业成本和费用都高
    eswfx_yysris0_yycbgg,            // 营业收入为0，营业成本高
    eswfx_yysris0_fygg,              // 营业收入为0，费用高
    //eswfx_gfyl,                      // 高费用率
    //eswfx_gmll_gfyl_sdssflzc,        // 高毛利，高费用率，
    //eswfx_dmll_dfyl_sdssflzc,

    eswfx_fszc_cfl_error,            // 负数资产重分类错误
    eswfx_qtysk_jeg_zbg,             // 其他应收款，金额高，占比高
    eswfx_qtysk_jeg_zbd,             // 其他应收款，金额高，占比低
    eswfx_qtysk_jeg,                 // 其他应收款，金额高
    eswfx_qtysk_fsjeg_zbg,           // 其他应收款，负数金额高，占比高
    eswfx_qtysk_fsjeg_zbd,           // 其他应收款，负数金额高，占比低
    eswfx_qtysk_fsjeg,               // 其他应收款，负数金额高
    eswfx_qtyfk_jeg_zbg,             // 其他应付款，金额高，占比高
    eswfx_qtyfk_jeg_zbd,             // 其他应付款，金额高，占比低
    eswfx_qtyfk_jeg,                 // 其他应付款，金额高
    eswfx_qtyfk_fsjeg_zbg,           // 其他应付款，负数金额高，占比高
    eswfx_qtyfk_fsjeg_zbd,           // 其他应付款，负数金额高，占比低
    eswfx_qtyfk_fsjeg,               // 其他应付款，负数金额高
    eswfx_yuszk_jeg_zbg,             // 预收账款，金额高，占比高
    eswfx_yuszk_jeg_zbd,             // 预收账款，金额高，占比低
    eswfx_yuszk_jeg,                 // 预收账款，金额高
    eswfx_yuszk_fsjeg_zbg,           // 预收账款，负数金额高，占比高
    eswfx_yuszk_fsjeg_zbd,           // 预收账款，负数金额高，占比低
    eswfx_yuszk_fsjeg,               // 预收账款，负数金额高
    eswfx_htfz_jeg_zbg,              // 合同负债，金额高，占比高
    eswfx_htfz_jeg_zbd,              // 合同负债，金额高，占比低
    eswfx_htfz_jeg,                  // 合同负债，金额高

    eswfx_yycb_jeg_zbg,              // 营业成本金额高、占比高
    eswfx_yycb_zbg,                  // 营业成本占比高
    eswfx_yycb_jeg_zbd,              // 营业成本金额高、占比低
    eswfx_yycb_zbd,                  // 营业成本占比低
    eswfx_xsfy_jeg_zbg,              // 销售费用金额高、占比高
    eswfx_xsfy_zbg,                  // 销售费用占比高
    eswfx_glfy_jeg_zbg,              // 管理费用金额高、占比高
    eswfx_glfy_zbg,                  // 管理费用占比高
    eswfx_yffy_jeg_zbg,              // 研发费用金额高、占比高
    eswfx_yffy_zbg,                  // 研发费用占比高
    eswfx_ywzdf_jeg_zbg,             // 业务招待费金额高，占比高
    eswfx_ywzdf_zbg,                 // 业务招待费占比高
    eswfx_yysris0_yycbg,             // 营业收入为0，营业成本高
    eswfx_yysris0_xsfyg,             // 营业收入为0，销售费用高
    eswfx_yysris0_glfyg,             // 营业收入为0，管理费用高
    eswfx_yysris0_yffyg,             // 营业收入为0，研发费用高
    eswfx_yysris0_ywzdfg,            // 营业收入为0，业务招待费高
    eswfx_yysris0_cbfyis0,           // 营业收入为0，成本费用也为0

    eswfx_sszb_dfbd,                 // 实收资本大幅变动
    eswfx_sszb_bd,                   // 实收资本变动
    eswfx_zbgj_dfbd,                 // 资本公积大幅变动
    eswfx_zbgj_bd,                   // 资本公积变动
    eswfx_wfplr_dfbd,                // 未分配利润大幅变动
    eswfx_wfplr_bd,                  // 未分配利润变动
    eswfx_yygj_dfbd,                 // 盈余公积大幅变动
    eswfx_yygj_bd,                   // 盈余公积变动
    eswfx_qtzhsy_dfbd,               // 其他综合收益大幅变动
    eswfx_qtzhsy_bd,                 // 其他综合收益变动
    eswfx_zxcb_dfbd,                 // 专项储备大幅变动
    eswfx_zxcb_bd,                   // 专项储备变动

    eswfx_ch_qmd_zbg,                // 存货期末大、占比高
    eswfx_ch_bdd_zbg,                // 存货变动大、占比高
    eswfx_ch_bdd_zbd,                // 存货变动大、占比低
    eswfx_gdzc_qmd_zbg,              // 固定资产期末大、占比高
    eswfx_gdzc_bdd_zbg,              // 固定资产变动大、占比高
    eswfx_gdzc_bdd_zbd,              // 固定资产变动大、占比低
    eswfx_wxzc_qmd_zbg,              // 无形资产期末大、占比高
    eswfx_wxzc_bdd_zbg,              // 无形资产变动大、占比高
    eswfx_wxzc_bdd_zbd,              // 无形资产变动大、占比低
    eswfx_dysdszc_qmd_zbg,           // 递延所得税资产期末大、占比高
    eswfx_dysdszc_bdd_zbg,           // 递延所得税资产变动大、占比高
    eswfx_dysdszc_bdd_zbd,           // 递延所得税资产变动大、占比低
    eswfx_cqgqtz_qmd_zbg,            // 长期股权投资期末大、占比高
    eswfx_cqgqtz_bdd_zbg,            // 长期股权投资变动大、占比高
    eswfx_cqgqtz_bdd_zbd,            // 长期股权投资变动大、占比低
    eswfx_jyxjrzc_qmd_zbg,           // 交易性金融资产期末大、占比高
    eswfx_jyxjrzc_bdd_zbg,           // 交易性金融资产变动大、占比高
    eswfx_jyxjrzc_bdd_zbd,           // 交易性金融资产变动大、占比低
    eswfx_jrzc_qmd_zbg,              // 金融资产期末大、占比高
    eswfx_jrzc_bdd_zbg,              // 金融资产变动大、占比高
    eswfx_jrzc_bdd_zbd,              // 金融资产变动大、占比低
    eswfx_zqtz_qmd_zbg,              // 债权投资期末大、占比高
    eswfx_zqtz_bdd_zbg,              // 债权投资变动大、占比高
    eswfx_zqtz_bdd_zbd,              // 债权投资变动大、占比低
    eswfx_qtzqtz_qmd_zbg,            // 其他债权投资期末大、占比高
    eswfx_qtzqtz_bdd_zbg,            // 其他债权投资变动大、占比高
    eswfx_qtzqtz_bdd_zbd,            // 其他债权投资变动大、占比低
    eswfx_qtqygjtz_qmd_zbg,          // 其他权益工具投资期末大、占比高
    eswfx_qtqygjtz_bdd_zbg,          // 其他权益工具投资变动大、占比高
    eswfx_qtqygjtz_bdd_zbd,          // 其他权益工具投资变动大、占比低
    eswfx_ysjrzc_qmd_zbg,            // 衍生金融资产期末大、占比高
    eswfx_ysjrzc_bdd_zbg,            // 衍生金融资产变动大、占比高
    eswfx_ysjrzc_bdd_zbd,            // 衍生金融资产变动大、占比低
    eswfx_ysgl_qmd_zbg,              // 应收股利期末大、占比高
    eswfx_ysgl_bdd_zbg,              // 应收股利变动大、占比高
    eswfx_ysgl_bdd_zbd,              // 应收股利变动大、占比低
    eswfx_yslx_qmd_zbg,              // 应收利息期末大、占比高
    eswfx_yslx_bdd_zbg,              // 应收利息变动大、占比高
    eswfx_yslx_bdd_zbd,              // 应收利息变动大、占比低
    eswfx_qtfldjrzc_qmd_zbg,         // 其他非流动金融资产期末大、占比高
    eswfx_qtfldjrzc_bdd_zbg,         // 其他非流动金融资产变动大、占比高
    eswfx_qtfldjrzc_bdd_zbd,         // 其他非流动金融资产变动大、占比低
    eswfx_kgcsjrzc_qmd_zbg,          // 可供出售金融资产期末大、占比高
    eswfx_kgcsjrzc_bdd_zbg,          // 可供出售金融资产变动大、占比高
    eswfx_kgcsjrzc_bdd_zbd,          // 可供出售金融资产变动大、占比低

    eswfx_yjsf_fsjegd,               // 应交税费负数金额过大
    eswfx_yjsf_fs,                   // 应交税费为负数
    eswfx_yjsfis0_yysrgd,            // 应交税费为0，营业收入过大
    eswfx_yjsfis0_yysrjd,            // 应交税费为0，营业收入较大
    eswfx_yjsfgd_zbgx,               // 应交税费过大，占比过小
    eswfx_yjsfjd_zbgx,               // 应交税费较大，占比过小
    eswfx_sjjfj_fsjegd,              // 税金及附加，负数金额过大
    eswfx_sjjfj_fs,                  // 税金及附加负数
    eswfx_sjjfjis0_yysrgd,           // 税金及附加为0，营业收入过大
    eswfx_sjjfjis0_yysrjd,           // 税金及附加为0，营业收入较大
    eswfx_sjjfjgd_zbgx,              // 税金及附加过大，占比过小
    eswfx_sjjfjjd_zbgx,              // 税金及附加较大，占比过小
    eswfx_sdsfy_fsjegd,              // 所得税费用负数金额过大
    eswfx_sdsfy_fs,                  // 所得税费用负数
    eswfx_sdsfyis0_lrzegd,           // 所得税费用为0，利润总额过大
    eswfx_sdsfyis0_lrzejd,           // 所得税费用为0，利润总额较大
    eswfx_sdsfygd_zbgx,              // 所得税费用过大，占比过小
    eswfx_sdsfyjd_zbgx,              // 所得税费用较大，占比过小

    eswfx_qtsyzsbg_lrzezbg,          // 其他收益正数金额不高，但是在利润总额中占比高
    eswfx_qtsyzsbg_yysrzbg,          // 其他收益正数金额不高，但是在营业收入中占比高
    eswfx_qtsyzsg_lrzezbg,           // 其他收益正数金额高，但是在利润总额中占比高
    eswfx_qtsyzsg_yysrzbg,           // 其他收益正数金额高，但是在营业收入中占比高
    eswfx_qtsyzsg,                   // 其他收益正数金额高
    eswfx_qtsyfsbg_lrzezbg,          // 其他收益负数金额不高，但是在利润总额中占比高
    eswfx_qtsyfsbg_yysrzbg,          // 其他收益负数金额不高，但是在营业收入中占比高
    eswfx_qtsyfsg_lrzezbg,           // 其他收益负数金额高，但是在利润总额中占比高
    eswfx_qtsyfsg_yysrzbg,           // 其他收益负数金额高，但是在营业收入中占比高
    eswfx_qtsyfsg,                   // 其他收益负数金额高
    eswfx_tzsyzsbg_lrzezbg,          // 投资收益正数金额不高，但是在利润总额中占比高
    eswfx_tzsyzsbg_yysrzbg,          // 投资收益正数金额不高，但是在营业收入中占比高
    eswfx_tzsyzsg_lrzezbg,           // 投资收益正数金额高，但是在利润总额中占比高
    eswfx_tzsyzsg_yysrzbg,           // 投资收益正数金额高，但是在营业收入中占比高
    eswfx_tzsyzsg,                   // 投资收益正数金额高
    eswfx_tzsyfsbg_lrzezbg,          // 投资收益负数金额不高，但是在利润总额中占比高
    eswfx_tzsyfsbg_yysrzbg,          // 投资收益负数金额不高，但是在营业收入中占比高
    eswfx_tzsyfsg_lrzezbg,           // 投资收益负数金额高，但是在利润总额中占比高
    eswfx_tzsyfsg_yysrzbg,           // 投资收益负数金额高，但是在营业收入中占比高
    eswfx_tzsyfsg,                   // 投资收益负数金额高
    eswfx_jcktqsyzsbg_lrzezbg,       // 净敞口套期收益正数金额不高，但是在利润总额中占比高
    eswfx_jcktqsyzsbg_yysrzbg,       // 净敞口套期收益正数金额不高，但是在营业收入中占比高
    eswfx_jcktqsyzsg_lrzezbg,        // 净敞口套期收益正数金额高，但是在利润总额中占比高
    eswfx_jcktqsyzsg_yysrzbg,        // 净敞口套期收益正数金额高，但是在营业收入中占比高
    eswfx_jcktqsyzsg,                // 净敞口套期收益正数金额高
    eswfx_jcktqsyfsbg_lrzezbg,       // 净敞口套期收益负数金额不高，但是在利润总额中占比高
    eswfx_jcktqsyfsbg_yysrzbg,       // 净敞口套期收益负数金额不高，但是在营业收入中占比高
    eswfx_jcktqsyfsg_lrzezbg,        // 净敞口套期收益负数金额高，但是在利润总额中占比高
    eswfx_jcktqsyfsg_yysrzbg,        // 净敞口套期收益负数金额高，但是在营业收入中占比高
    eswfx_jcktqsyfsg,                // 净敞口套期收益负数金额高
    eswfx_gyjzbdsyzsbg_lrzezbg,      // 公允价值变动收益正数金额不高，但是在利润总额中占比高
    eswfx_gyjzbdsyzsbg_yysrzbg,      // 公允价值变动收益正数金额不高，但是在营业收入中占比高
    eswfx_gyjzbdsyzsg_lrzezbg,       // 公允价值变动收益正数金额高，但是在利润总额中占比高
    eswfx_gyjzbdsyzsg_yysrzbg,       // 公允价值变动收益正数金额高，但是在营业收入中占比高
    eswfx_gyjzbdsyzsg,               // 公允价值变动收益正数金额高
    eswfx_gyjzbdsyfsbg_lrzezbg,      // 公允价值变动收益负数金额不高，但是在利润总额中占比高
    eswfx_gyjzbdsyfsbg_yysrzbg,      // 公允价值变动收益负数金额不高，但是在营业收入中占比高
    eswfx_gyjzbdsyfsg_lrzezbg,       // 公允价值变动收益负数金额高，但是在利润总额中占比高
    eswfx_gyjzbdsyfsg_yysrzbg,       // 公允价值变动收益负数金额高，但是在营业收入中占比高
    eswfx_gyjzbdsyfsg,               // 公允价值变动收益负数金额高
    eswfx_xyjzsszsbg_lrzezbg,        // 信用减值损失收益正数金额不高，但是在利润总额中占比高
    eswfx_xyjzsszsbg_yysrzbg,        // 信用减值损失收益正数金额不高，但是在营业收入中占比高
    eswfx_xyjzsszsg_lrzezbg,         // 信用减值损失收益正数金额高，但是在利润总额中占比高
    eswfx_xyjzsszsg_yysrzbg,         // 信用减值损失收益正数金额高，但是在营业收入中占比高
    eswfx_xyjzsszsg,                 // 信用减值损失收益正数金额高
    eswfx_xyjzssfsbg_lrzezbg,        // 信用减值损失收益负数金额不高，但是在利润总额中占比高
    eswfx_xyjzssfsbg_yysrzbg,        // 信用减值损失收益负数金额不高，但是在营业收入中占比高
    eswfx_xyjzssfsg_lrzezbg,         // 信用减值损失收益负数金额高，但是在利润总额中占比高
    eswfx_xyjzssfsg_yysrzbg,         // 信用减值损失收益负数金额高，但是在营业收入中占比高
    eswfx_xyjzssfsg,                 // 信用减值损失收益负数金额高
    eswfx_zcjzsszsbg_lrzezbg,        // 资产减值损失收益正数金额不高，但是在利润总额中占比高
    eswfx_zcjzsszsbg_yysrzbg,        // 资产减值损失收益正数金额不高，但是在营业收入中占比高
    eswfx_zcjzsszsg_lrzezbg,         // 资产减值损失收益正数金额高，但是在利润总额中占比高
    eswfx_zcjzsszsg_yysrzbg,         // 资产减值损失收益正数金额高，但是在营业收入中占比高
    eswfx_zcjzsszsg,                 // 资产减值损失收益正数金额高
    eswfx_zcjzssfsbg_lrzezbg,        // 资产减值损失收益负数金额不高，但是在利润总额中占比高
    eswfx_zcjzssfsbg_yysrzbg,        // 资产减值损失收益负数金额不高，但是在营业收入中占比高
    eswfx_zcjzssfsg_lrzezbg,         // 资产减值损失收益负数金额高，但是在利润总额中占比高
    eswfx_zcjzssfsg_yysrzbg,         // 资产减值损失收益负数金额高，但是在营业收入中占比高
    eswfx_zcjzssfsg,                 // 资产减值损失收益负数金额高
    eswfx_zcczsyzsbg_lrzezbg,        // 资产处置收益正数金额不高，但是在利润总额中占比高
    eswfx_zcczsyzsbg_yysrzbg,        // 资产处置收益正数金额不高，但是在营业收入中占比高
    eswfx_zcczsyzsg_lrzezbg,         // 资产处置收益正数金额高，但是在利润总额中占比高
    eswfx_zcczsyzsg_yysrzbg,         // 资产处置收益正数金额高，但是在营业收入中占比高
    eswfx_zcczsyzsg,                 // 资产处置收益正数金额高
    eswfx_zcczsyfsbg_lrzezbg,        // 资产处置收益负数金额不高，但是在利润总额中占比高
    eswfx_zcczsyfsbg_yysrzbg,        // 资产处置收益负数金额不高，但是在营业收入中占比高
    eswfx_zcczsyfsg_lrzezbg,         // 资产处置收益负数金额高，但是在利润总额中占比高
    eswfx_zcczsyfsg_yysrzbg,         // 资产处置收益负数金额高，但是在营业收入中占比高
    eswfx_zcczsyfsg,                 // 资产处置收益负数金额高
};

enum ENUM_YJSF_FX
{
    eyjsf_dfjd = 0,  // 大幅降低
    eyjsf_dfzz,      // 大幅增加
    eyjsf_lrzzbutxj, // 利润增长但是应交税费下降
    eyjsf_lrxjbutzz, // 利润下降但是应交税费增长
    eyjsf_sjjfjis0,  // 税金及附加为0
    eyjsf_sjjfjdx,   // 税金及附加低下
    eyjsf_fskd,      // 负数进一步扩大
    eyjsf_fs,        // 出现负数
    eyjsf_qcfs,      // 期初负数
    eyjsf_zysbldx,   // 占营收比例低下
    eyjsf_xjbutfjsdszz, // 应交税费减少，但税金及附加、所得税上升
    eyjsf_zzbugfjsdsxj, // 应交税费增长，但税金及附加、所得税下降
    eyjsf_zfoverys,     // 增幅超营收
    eyjsf_jfoverys,     // 降幅超营收
    eyjsf_zfoverjlrjf,  // 增幅超净利润降幅
    eyjsf_jfoverjlrzf,  // 降幅超净利润增幅
    eyjsf_sdssfldx,     // 所得税税负率低下
    eyjsf_sdssflgg,     // 所得税税负率过高
    eyjsf_lrzefssdswz,  // 利润总额负数，但是所得税为正
    eyjsf_sdsfs,        // 所得税出现负数
    eyjsf_yjsfdx,       // 应交税费低下，几乎清零
    eyjsf_zzs0sb,       // 增值税0申报
    eyjsf_sds0sb,       // 所得税0申报
    //eyjsf_gmysbpp,      // 规模营收不匹配
    //eyjsf_yczz,         // 异常增加
    //eyjsf_ycxj,
};

enum ENUM_CWBB_SRCB_SWFX
{
    esrcb_swfx_jlrxj = 0,     // 净利润下降，都为正但下降，可能存在人为调节利润以少缴企业所得税的风险
    esrcb_swfx_ysdfxj,        // 营收下降幅度超过50%
    esrcb_swfx_ysxjbutyylrzj, // 营收下降但是营业利润增加，1.成本结转是否与收入配比2.是否存在营业外收入未足额申报3.税率适用是否准确
    esrcb_swfx_yszjbutyylrxj, // 营收增加但是营业利润下降
    esrcb_swfx_yycbis0,       // 营业成本为0
    esrcb_swfx_cbldx,         // 成本率低下的问题，1.成本结转不完整（如未结转人工成本）2.隐匿关联交易收入
    esrcb_swfx_cblgg,         // 成本率过高的问题1.成本结转是否与收入确认原则一致2.是否存在多结转成本或少计收入的情况
    esrcb_swfx_cblover1,      // 成本率超过1
    esrcb_swfx_cblis1,        // 成本率100%
    esrcb_swfx_cblzz,         // 成本率上升，1.成本结转是否与收入确认原则一致（避免多结转成本少缴所得税）2.是否存在与收入无关的成本列支（如关联方成本分摊不合理）
    esrcb_swfx_cblxj,         // 成本率下降
    esrcb_swfx_sdsfyfs,       // 所得税费用负数，可能是预缴税款超过应纳税额或存在可抵扣亏损导致的退税。但需检查亏损的真实性和合法性
    esrcb_swfx_cblzc,         // 成本率正常

    esrcb_swfx_fysrbover1,    // 费用收入比超过100%，即营业成本+销管财研超过了营业收入
    esrcb_swfx_fysrbis1,      // 费用收入比达100%
    esrcb_swfx_xsfycyysr,     // 销售费用超营业收入，1.费用真实性（如大额无凭证支出）2.是否存在与收入无关的费用税前扣除
    esrcb_swfx_glfycyysr,     // 管理费用超营业收入
    esrcb_swfx_glfycyysr_ywzdfnot0, // 管理费用超营业收入且业务招待费不为0，
                                    // 按税法规定，业务招待费可扣除限额为 “实际发生额的 60%（918.60 元）与当年销售（营业）收入的 5‰（5.45 元）孰低”，需纳税调增 1,525.55 元
    esrcb_swfx_xsandglfycyysr,// 销售费用+管理费用超营业收入，1.费用真实性：大额费用（如管理费用 10.3 万元）是否取得合规发票，有无与经营无关的支出（如股东个人消费）
                              // 2.税前扣除合规性：业务招待费、办公费等是否超支，需按税法规定做纳税调整
    esrcb_swfx_xsandglfycyysr_ywzdfnot0, // 销售费用+管理费用超营业收入，并且业务招待费不为0，1、业务招待费 15,585 元，按税法规定可扣除限额为 “收入 5‰（5,599.55 元）与实际 60%（9,351 元）孰低”，
                                         // 需纳税调增 9,985.45 元  2、大额费用（如销售费用中 198 万元）是否取得合规发票，有无虚列服务费、咨询费（需匹配合同、银行流水）
    esrcb_swfx_ywzdfgg,          // 业务招待费占营业收入的比重过高
    esrcb_swfx_xsfynot0_yycbis0, // 销售费用不为0，但营业成本为0
    esrcb_swfx_glfynot0_yycbis0, // 管理费用不为0，但营业成本为0
    esrcb_swfx_xsandglfynot0_yycbis0, // 销售和管理费用都不为0，但营业成本为0
    esrcb_swfx_sjjfjnot0,     // 税金及附加不为0，需与应交税金等科目进行勾稽核对，检查其计算是否准确，是否以实际缴纳的增值税、消费税等为计税依据，税率是否适用正确，避免因计算错误导致税费缴纳不足或过多
    esrcb_swfx_xsfyzbgg,      // 单项费用占营收超10%，如销售费用、管理费用单项等；1.大额费用是否取得合规税前扣除凭证2.业务招待费、广告费等有扣除限额的费用是否超支3.是否存在与生产经营无关的费用列支
    esrcb_swfx_glfyzbgg,      // 管理占比过高
    esrcb_swfx_xsandglzbgg,   // 销售和管理费用占比过高
    esrcb_swfx_xsfyyczz,      // 销售费用异常增长，收入下降的时候，销售费用增加；1.大额费用支出的真实性（如无凭证支出、虚列服务费）2.广告费和业务宣传费是否超支（税法规定扣除限额为收入的 15%）
                              // 3.是否存在与生产经营无关的费用列支（如股东个人消费）
    esrcb_swfx_glfyyczz,      // 管理费用异常增长
    esrcb_swfx_xsandglfyyczz, // 销售和管理费用异常增长
    esrcb_swfx_yywzcnot0,     // 营业外支出不为0，1.是否包含税收滞纳金、罚款等不得税前扣除的项目2.资产损失是否按规定申报扣除（需留存资产处置协议、清单等资料）
    esrcb_swfx_yffynot0,      // 研发费用不为0，若享受加计扣除优惠,1.研发项目立项资料完整，属于税法规定的研发活动范围。2.费用归集准确，未包含非研发人员薪酬、非研发用设备折旧等无关支出。
                              // 3.留存研发过程资料（如实验记录、成果报告）以备税务核查。
    esrcb_swfx_cwfyfs,        // 财务费用负数，若有利息收入需确认是否按规定缴纳增值税（若为非金融机构间借款利息，可能涉及缴税义务）
    esrcb_swfx_xsfyzz,        // 销售费用增长
    esrcb_swfx_glfyzz,        // 管理费用增长，需核查费用真实性，尤其是大额支出（如咨询费、服务费）是否取得合规发票，有无与生产经营无关的支出（如股东个人消费）列支，避免税前扣除风险
    esrcb_swfx_lxsrnot0,      // 利息收入不为0；财务费用中利息收入 196.22 元未申报增值税（按 6% 税率需缴 11.8 元），存在漏报风险
};

enum ENUM_SW_FXDJ
{
    efx_nofx = 0, // 没有风险
    efx_dfx,      // 低风险
    efx_gfx,      // 高风险
};

enum ENUM_CWBB_QYLX
{
    eqylx_xgm = 0,
    eqylx_ybnsr,
};

enum ENUM_CWBB_QYSX
{
    eqysx_xwqy = 0,
    eqysx_gxqy,
    eqysx_ybqy,
};


enum ENUM_CWBB_DQ
{
    edq_sq = 0,
    edq_xcz,
    edq_qt,
};

enum ENUM_Report_Theme // 报告的主题
{
    etheme_lively = 0, // 活泼
    etheme_dark,       // 暗黑
    etheme_official,   // 正式
    etheme_retro,      // 复古
    etheme_simple,     // 简洁
    etheme_random,     // 随机
    etheme_ppt_commercial, // ppt商业风格
    etheme_ppt_dark,
    etheme_ppt_red,
    etheme_ppt_green,
    etheme_ppt_white,
    etheme_ppt_color,
};

enum ENUM_CWBB_END_Weak
{
    ecwbb_endweak_yhzcpz = 0, // 优化资产配置
    ecwbb_endweak_tszcyyxl,   // 提升资产运营效率
    ecwbb_endweak_zcldxts,    // 资产流动性提升
    ecwbb_endweak_cbhlx,      // 成本合理性
    ecwbb_endweak_fyhlx,      // 费用合理性
    ecwbb_endweak_cbfyhlx,    // 成本费用合理性
    ecwbb_endweak_lrjg,       // 利润结构问题
    ecwbb_endweak_chzzlts,    // 存货周转率提升
    ecwbb_endweak_yszkzzlts,  // 应收账款周转率提升
};

enum ENUM_CWBB_ZJ
{
    ecwbb_zj_zcwj = 0, // 资产稳健
    ecwbb_zj_zcis0,    // 0资产运营
    ecwbb_zj_zcql,     // 资产轻量，轻资产运营
    ecwbb_zj_zcyyxlg,  // 资产运营效率高
    ecwbb_zj_zcyyxld,  // 资产运营效率低下
    ecwbb_zj_zcjrh,    // 资产偏向金融化
    ecwbb_zj_zcss,     // 资产缩水
    ecwbb_zj_zcldxc,   // 资产流动性差
    ecwbb_zj_zcldxzq,  // 资产流动性增强

    ecwbb_zj_ysdx,     // 营收低下
    ecwbb_zj_ysg,      // 营收高，高于行业水平
    ecwbb_zj_ysdzz,    // 营收低增长，营收高于行业水平，但是比上期少，涨幅8个点以内
    ecwbb_zj_ysgzz,    // 营收高增长，营收变多，涨幅超过20%
    ecwbb_zj_yszz,     // 营收增长，在8个点到20个点之间
    ecwbb_zj_ysxj,     // 营收下降，降幅20%以内
    ecwbb_zj_ysws,     // 营收萎缩，营收大幅下降20%以上
    ecwbb_zj_ystt,     // 营收坍塌，营收大幅下降50%以上
    ecwbb_zj_yskj,     // 营收枯竭

    ecwbb_zj_fzjgyh,   // 负债结构优化，指负债有大幅降低，也可叫做“负债压力减轻”
    ecwbb_zj_fzjgeh,   // 负债结构恶化，出现大额短期借款
    ecwbb_zj_fzcq,     // 负债出清，大额短期借款清零
    ecwbb_zj_fzdqyl,   // 短期偿债压力
    ecwbb_zj_fzdqcznlq,// 短期偿债能力强
    ecwbb_zj_fzgq,     // 负债高企
    ecwbb_zj_fzdx,     // 低负债

    ecwbb_zj_cbkk,     // 成本可控
    ecwbb_zj_fykk,     // 费用可控
    ecwbb_zj_cbgq,     // 成本高企
    ecwbb_zj_fygq,     // 费用高企
    ecwbb_zj_mllg,     // 高毛利
    ecwbb_zj_mlld,     // 低毛利

    ecwbb_zj_yldts,    // 盈利待提升
    ecwbb_zj_ylts,     // 盈利质量提升
    ecwbb_zj_ylgmg,    // 盈利规模高
    ecwbb_zj_ylbr,     // 盈利薄弱
    ecwbb_zj_ylnkwy,   // 扭亏为盈
    ecwbb_zj_ylcx,     // 持续盈利
    ecwbb_zj_ylxj,     // 盈利下降
    ecwbb_zj_ylfs,     // 盈利为负
    ecwbb_zj_lryltzsy,     // 利润依赖投资
    ecwbb_zj_lrylqtsy,     // 利润依赖其他收益
    ecwbb_zj_lryljcktqsy,  // 利润依赖净敞口套期收益
    ecwbb_zj_lrylgyjzbdsy, // 利润依赖公允价值变动收益
    ecwbb_zj_lrylxyjzss,   // 利润依赖信用减值损失
    ecwbb_zj_lrylzcjzss,   // 利润依赖资产减值损失
    ecwbb_zj_lrylzcczsy,   // 利润依赖资产处置收益
    ecwbb_zj_ksg,      // 高亏损
    ecwbb_zj_kskd,     // 亏损扩大
    ecwbb_zj_cxks,     // 持续亏损

    ecwbb_zj_qyhj,     // 所有者权益耗尽
    ecwbb_zj_qyzj,     // 权益骤减
    ecwbb_zj_qyzbss,   // 资本缩水
    ecwbb_zj_qyzbzz,   // 资本增长
    ecwbb_zj_jzcfs,    // 净资产负数
    ecwbb_zj_wfplrjl,  // 未分配利润积累
    ecwbb_zj_wfplrcqfs,// 未分配利润长期负数
    ecwbb_zj_wfplrfs,  // 未分配负数
    ecwbb_zj_zbgjgg,   // 资本公积过高
    //ecwbb_zj_yygjwtq,  // 未提取盈余公积

    ecwbb_zj_chzzldx,   // 存货周转率低下
    ecwbb_zj_yszkzzldx, // 应收账款周转率低下
};

// 1. 盈利能力：利润表的 “质” 与 “量”
// 指标 1：净利润规模与增长率
// 优势点：净利润绝对值高（如行业领先）或同比增速快（如连续 3 年 > 20%），说明业务扩张能力强。
// 案例：某企业净利润从 5000 万增长至 1 亿，增速 100%，远超行业平均 30%，体现高成长性。
// 指标 2：毛利率与净利率
// 优势点：毛利率高于行业均值（如制造业 > 30%，服务业 > 50%），且净利率同步提升，说明成本控制能力强或产品溢价高。
// 示例：毛利率从 35% 提升至 40%，净利率从 10% 提升至 12%，可能因原材料降价或品牌溢价增强。
// 指标 3：利润结构（经营性利润占比）
// 优势点：经营性利润（主营业务利润）占净利润比例高（如 > 80%），而非依赖投资收益或营业外收入，利润质量更稳定。
// 反例：若净利润中 50% 来自出售资产，则可持续性存疑。
// 2. 资产质量：资产负债表的 “效率”
// 指标 1：资产周转率
// 优势点：总资产周转率或应收账款周转率高于行业（如制造业总资产周转率 > 1 次 / 年），说明资产运营效率高。
// 案例：应收账款周转率从 4 次提升至 6 次，表明回款速度加快，资金占用减少。
// 指标 2：资产结构（轻资产化程度）
// 优势点：固定资产占比低（如科技企业 < 20%），流动资产（尤其是现金、存货）占比高，资产流动性强，抗风险能力佳。
// 示例：某互联网企业固定资产占比 10%，现金及等价物占比 30%，便于快速应对市场变化。
// 指标 3：不良资产比例
// 优势点：存货跌价准备、应收账款坏账准备计提充分，且长期闲置资产（如在建工程、长期待摊费用）占比低，资产 “含金量” 高。
// 3. 负债与偿债能力：资产负债表的 “安全性”
// 指标 1：资产负债率与负债结构
// 优势点：资产负债率低于行业警戒线（如制造业 < 50%，服务业 < 60%），且以流动负债为主（如应付账款占比高，无长期高息负债），财务风险低。
// 案例：资产负债率从 60% 降至 45%，且长期借款占比从 30% 降至 10%，说明偿债压力减轻。
// 指标 2：利息保障倍数
// 优势点：净利润 / 利息费用 > 5 倍，说明盈利对利息的覆盖能力强，偿债安全性高。
// 示例：利息保障倍数从 3 倍提升至 6 倍，表明企业抗利率波动风险能力增强。
// 4. 现金流支撑：利润与现金流的 “匹配度”
// 指标 1：经营活动现金流净额 / 净利润
// 优势点：该比值 > 1，说明净利润有真实现金流入支撑，利润 “含金量” 高。
// 反例：若净利润 1 亿但经营现金流净额仅 5000 万，可能存在应收账款积压或存货滞销问题。
// 指标 2：自由现金流（FCF）
// 优势点：经营活动现金流净额 - 资本开支 > 0，且持续为正，说明企业在维持经营的同时可用于分红、回购或扩张，财务弹性强。
//
// 一、资产负债表相关风险指标
// 资产负债表反映企业某一时点的财务状况，核心风险集中在偿债能力、资产质量、资本结构等方面。
// 1. 偿债能力指标异常
// 流动比率过低（通常低于 1）
// 流动比率 = 流动资产 ÷ 流动负债
// 风险：流动资产不足以覆盖流动负债，短期偿债能力极弱，可能无法支付到期债务（如应付账款、短期借款），存在资金链断裂风险。
// 极端情况：若流动资产中存货占比过高且滞销，或应收账款坏账率高，实际偿债能力会更差。
// 速动比率过低（通常低于 0.5）
// 速动比率 = （流动资产 - 存货）÷ 流动负债
// 风险：剔除变现能力差的存货后，速动资产（现金、短期投资、应收账款）仍无法覆盖流动负债，短期偿债危机显著（如依赖存货抵押融资但存货滞销）。
// 资产负债率过高（通常超过 70%）
// 资产负债率 = 总负债 ÷ 总资产 × 100%
// 风险：负债占比过高，企业利息负担重，若经营利润下滑，可能无法偿还本息，甚至资不抵债（如房地产企业过度杠杆，销售疲软时易爆发债务危机）。
// 利息保障倍数过低（通常低于 2）
// 利息保障倍数 = （税前利润 + 利息费用）÷ 利息费用
// 风险：经营利润不足以覆盖利息支出，企业可能靠借新还旧维持，长期可能丧失融资能力（如高负债的制造业，若毛利率下降，利息保障倍数会骤降）。
// 2. 资产质量指标异常
// 应收账款占比过高（如超过流动资产的 50%）
// 风险：应收账款是 “账面资产”，若客户违约或长期拖欠，可能形成坏账，导致现金流与利润严重脱节（如某企业利润高但应收账款激增，实际回款困难，资金链紧张）。
// 存货周转率过低（或存货积压）
// 存货周转率 = 营业成本 ÷ 平均存货
// 风险：存货积压意味着产品滞销，可能需降价处理（导致毛利率下降），或存货贬值（如电子产品、生鲜），甚至因过时报废（如季节性商品）。
// 固定资产 / 无形资产占比过高且周转率低
// 固定资产周转率 = 营业收入 ÷ 平均固定资产
// 风险：大量资金投入固定资产（如厂房、设备）但未产生对应收入，可能存在产能过剩或投资决策失误（如某工厂扩建后市场需求萎缩，设备闲置）。
// 其他应收款金额大且长期挂账
// 风险：其他应收款多为关联方借款、代垫款项等，若长期未收回，可能是 “隐性坏账” 或资金被挪用（如大股东占用上市公司资金），实质是资产流失。
// 3. 资本结构指标异常
// 短期借款占比过高（如超过总负债的 60%）
// 风险：短期借款需在 1 年内偿还，若企业长期资产（如固定资产）依赖短期融资，会形成 “短贷长投”，到期时可能因无法续贷导致流动性危机。
// 所有者权益中 “未分配利润” 为负数且金额大
// 风险：累计亏损严重，所有者权益被侵蚀，若持续亏损，可能导致 “资不抵债”（总资产 < 总负债），触发破产风险（如连续多年亏损的企业，未分配利润为负且逐年扩大）。
// 二、利润表相关风险指标
// 利润表反映企业一定时期的经营成果，核心风险集中在盈利质量、成本控制、可持续性等方面。
// 1. 盈利质量指标异常
// 营业收入增长但经营活动现金流净额下降
// 风险：收入增长依赖赊销（应收账款增加），而非实际回款，可能是 “虚增收入” 或市场竞争力弱（被迫放宽信用政策），长期会导致现金流枯竭。
// 毛利率骤降（如同比下降 10% 以上）
// 毛利率 = （营业收入 - 营业成本）÷ 营业收入 × 100%
// 风险：可能因原材料涨价、产品降价促销、产能利用率低（固定成本分摊增加），若毛利率低于行业平均水平，企业盈利能力持续恶化（如某行业价格战导致全行业毛利率下滑）。
// 净利润高但营业利润低（依赖非经常性损益）
// 风险：净利润主要来自政府补助、资产处置收益等非经常性损益，而非核心业务（营业利润低），说明主营业务亏损，盈利不可持续（如某企业靠卖资产 “保壳”，次年易亏损）。
// 2. 成本费用控制指标异常
// 销售费用 / 管理费用率过高（远高于行业平均）
// 风险：销售费用过高可能是过度依赖广告或渠道返利（如某企业为冲销量大幅增加促销费，导致净利润被侵蚀）；管理费用过高可能是行政效率低或存在冗余成本（如高管薪酬过高、办公费用浪费）。
// 研发费用异常（骤降或虚增）
// 风险：研发费用骤降可能导致企业技术落后，失去竞争力；虚增研发费用（如将日常支出计入研发）则可能是为操纵利润或骗取税收优惠，存在财务造假风险。
// 3. 盈利可持续性指标异常
// 营业利润连续多年为负
// 风险：主营业务持续亏损，若无法通过外部融资（如股东增资、借款）弥补，最终会耗尽现金流，导致破产（如某些创业公司长期依赖融资，未实现盈利即资金链断裂）。
// 营业收入与营业成本反向变动（收入降但成本升）
// 风险：可能因销量下降导致单位固定成本上升（如工厂产能闲置，折旧分摊增加），或成本控制失效，企业经营效率极低（如某企业收入下滑但原材料采购成本因管理混乱而增加）。
// 三、跨报表联动风险指标
// 部分风险需结合资产负债表和利润表分析：
// 应收账款周转率与营业收入增速不匹配
// 若营业收入增速远高于应收账款周转率，可能是通过 “放宽信用政策” 强行拉收入，未来坏账风险高（如收入增长 20%，但应收账款周转率下降 10%）。
// 存货周转率与毛利率反向变动
// 若存货周转率下降（存货积压）但毛利率上升，可能是虚增存货价值（少结转成本）或操纵利润（如某企业通过高估存货单价维持高毛利率，实际存货已贬值）。
// 资产周转率与资产负债率同向上升
// 资产周转率 = 营业收入 ÷ 平均总资产，若该指标上升的同时资产负债率也上升，可能是通过加杠杆扩大营收（如大量借款增加资产），但盈利能否覆盖负债成本存疑（如高负债扩张的企业，若市场波动，风险会放大）。
enum ENUM_CWBB_TD // 财务报表的特点
{
    ecwbb_adv_jlrgmd = 0, // 净利润规模大
    ecwbb_adv_jlrnlq,  // 净利润能力强
    ecwbb_adv_jlrjghl, // 结构合理
    ecwbb_adv_zcyyxlg, // 资产运营效率高
    ecwbb_adv_zcjgyh,  // 资产结构优化
    ecwbb_adv_zcldxq,  // 资产流动性强
    ecwbb_adv_cwwj,    // 财务结构稳健
    ecwbb_adv_fzfxd,   // 负债风险低
    ecwbb_adv_syzzz,   // 所有者权益增长
    ecwbb_adv_lcsygmd, // 留存收益规模大
    ecwbb_adv_cbkzyx,  // 成本控制有效
    ecwbb_adv_fykzyx,  // 费用控制有效
    ecwbb_adv_yysrzz,  // 营收增长
    ecwbb_adv_nkwy,    // 扭亏为盈
    ecwbb_adv_cxyl,    // 持续盈利
    ecwbb_adv_hknlq,   // 回款能力较强
    ecwbb_adv_dyhsy,   // 多元化收益
    ecwbb_adv_c0to1,   // 从0到1的突破
    ecwbb_adv_dqjkto0, // 清零短期借款

    ecwbb_weak_ysdfxh,  // 营收同比大幅下滑，下滑50%以上
    ecwbb_weak_ysxh,    // 营收下滑
    ecwbb_weak_ysto0,   // 营收几乎归0，累计亏损持续扩大
    ecwbb_weak_ysis0,   // 营收为0
    ecwbb_weak_yswffgcb,// 营收无法覆盖成本
    ecwbb_weak_yswffgfy,// 营收无法覆盖营业费用等某一项相关费用
    ecwbb_weak_chjz,    // 存货激增
    ecwbb_weak_xsfyjz,  // 销售费用激增
    ecwbb_weak_glfyjz,  // 管理费用激增
    ecwbb_weak_xsfygg,  // 销售费用占比过高
    ecwbb_weak_glfygg,  // 管理费用过高
    ecwbb_weak_yftrxj,  // 研发投入下降
    ecwbb_weak_yfzbgg,  // 研发占比过高
    ecwbb_weak_qtyskgg, // 其他应收款过高
    ecwbb_weak_qtyskzj, // 其他应收款激增
    ecwbb_weak_qtyskfs, // 其他应收款负数
    ecwbb_weak_qtyfkgg, // 其他应付款过高
    ecwbb_weak_qtyfkfs, // 其他应付款负数
    ecwbb_weak_fyjgsh,  // 营业费用率超过100%，费用结构失衡
    ecwbb_weak_cxks,    // 持续亏损
    ecwbb_weak_wfplrfzz,// 未分配利润负增长
    ecwbb_weak_syzxj,   // 所有者权益缩水
    ecwbb_weak_jzfx,    // 实收资本大幅减少的减资风险
    ecwbb_weak_lrsh,    // 利润失衡，过度依赖投资收益等
    ecwbb_weak_zcjgdy,  // 资产结构单一，依赖现金和待摊费用，缺乏固定资产或无形资产，业务可持续性存疑
    ecwbb_weak_zcxldx,  // 资产效率低下，应收账款周转缓慢，存货积压，资产流动性和营利性双低
    ecwbb_weak_zceh,    // 资产质量恶化，应收账款激增且周转率暴跌，可能存在大额坏账风险
    ecwbb_weak_jrzcfx,  // 交易性金融资产风险，交易性金融资产占流动资产 68.27%，市场波动可能影响利润稳定性
    ecwbb_weak_gdzcgmxj,// 固定资产规模下降
    ecwbb_weak_gdzcdfsz,// 固定资产大幅上涨
    ecwbb_weak_cqdtfyxj,// 长期待摊费用大幅下降
    ecwbb_weak_ylxldx,  // 盈利效率低下，毛利率、净利率远低于行业，成本率高企
    ecwbb_weak_dqczyl,  // 短期偿债压力，流动比率小于1
    ecwbb_weak_ldfzzz,  // 流动负债大幅增长
    ecwbb_weak_ldfzzbg, // 流动负债占总负债占比高
    ecwbb_weak_hbzjbz,  // 货币资金不足，虽流动比例大于1
    ecwbb_weak_hbzjjs,  // 货币资金减少
    ecwbb_weak_hbzjjz,  // 货币资金激增
    ecwbb_weak_ldzcjs,  // 流动资产大幅减少
    ecwbb_weak_dqczxj,  // 短期偿债能力下降，流动比率下降，应付账款激增
    ecwbb_weak_yingfzkzj,// 应付账款增加
    ecwbb_weak_yingfzk, // 应付账款大幅减少
    ecwbb_weak_yingfzkfs,// 应付账款负数
    ecwbb_weak_zbdz,    // 资不抵债
    ecwbb_weak_yuszkgg, // 预收账款过高、增加
    ecwbb_weak_yfzkgg,  // 预付账款过高
    ecwbb_weak_yszkgg,  // 应收账款过高、增加
    ecwbb_weak_yszkyc,  // 应收账款异常
    ecwbb_weak_yszkxj,  // 应收账款下降
    ecwbb_weak_mlldx,   // 毛利率低下
    ecwbb_weak_scdxwj,  // 生存底线危机，货币资金不到10万元
    ecwbb_weak_ljksbw,  // 累计亏损过百万，有股东弃盘风险
    ecwbb_weak_cwggfx,  // 财务杠杆风险，短期借款激增，利息保障倍数为负数
    ecwbb_weak_dqjkcx,  // 短期借款出现
    ecwbb_weak_dqjkfs,  // 短期借款负数
    ecwbb_weak_ldxkj,   // 流动性枯竭
    ecwbb_weak_yjsfzz,  // 应交税费转正，需及时缴纳税款
    ecwbb_weak_yjsffs,  // 应交税费负数
    ecwbb_weak_sdszz,   // 所得税增长
    ecwbb_weak_cqgqtz,  // 长期股权投资
    ecwbb_weak_zqtz,    // 债权投资
    ecwbb_weak_qtzqtz,  // 其他债权投资
    ecwbb_weak_qtqygjtz,// 其他权益工具投资
    ecwbb_weak_qtfldjrzc,// 其他非流动金融资产
};

enum ENUM_CWTJ_HY
{
    ehy_KXP_LSY = 0, // 快消品、零售业、电商
    ehy_ZZY,         // 制造业
    ehy_FDC,         // 房地产/建筑/工程类
    ehy_JZGC,        // 建筑工程类
    ehy_RJ_HLW,      // 软件/互联网/服务业
    ehy_SHFW,        // 生活服务
    ehy_XDFW,        // 现代服务
    ehy_YL,          // 医疗
    ehy_JR,          // 金融
    ehy_QT,          // 其他
};

enum ENUM_Change_FD
{
    efd_df = 0, // 大幅变动
    efd_xz,     // 显著
    efd_qw,     // 轻微
    efd_qczero, // 期初为0
};

enum ENUM_ZCFZ_Type
{
    ezcfz_zc = 0,
    ezcfz_fz,
    ezcfz_syzqy,
    ezcfz_fldzc, // 非流动资产
    ezcfz_ldzc,  // 流动资产
};

#define MAX_XZ_FD 30 // 超过30%认为是显著
#define MAX_DF_FD 50 // 超过50%认为是大幅

typedef struct _ZCFZB_Item
{
    QString strName;
    double dqc;
    double dqm;
    QRect rectTop;
    QRect rectBottom;
    QRect rectThis;
    vector<_ZCFZB_Item> vecSubItem;
public:
    _ZCFZB_Item()
    {
        dqc = 0.0f;
        dqm = 0.0f;
    }
}ZCFZB_Item;

typedef struct _ZCFZB_New
{
    FinancialStatementValues values;
    bool bNB;
    QString strGS;      // 公司名称
    QString strQCName;
    QString strQMName;
    QString strDW;
    QDate dateBSRQ;     // 报送日期
    QDate dateSSQStart; // 税款所属期起
    QDate dateSSQEnd;   // 税款所属期止
    vector<ZCFZB_Item> vecItem;
public:
    _ZCFZB_New()
    {
        bNB = true;
    }
    bool isEmpty()
    {
        return vecItem.empty();
    }
    double GetValue(QString strName, bool bqc);
    void Get_xm(vector<ZCFZB_Item>& vecxm, ENUM_ZCFZ_Type eType);
}ZCFZB_New;

// 期末都是指的当前状态的值
// “长期负债”和“非流动负债”，基本上是相同的意思，两者存在互斥关系
typedef struct _ZCFZB
{
    bool bUseFldfz;      // 一般默认情况下，都是使用的非流动负债合计，而不使用长期负债合计
    bool bNB;
    double dhbzj_qc;     // 货币资金
    double dhbzj_qm;
    double ddqyjzq_qc;   // 短期有价证券，一般不会有这个值的
    double ddqyjzq_qm;
    double dch_qc;       // 存货
    double dch_qm;
    double dldzchj_qc;   // 流动资产合计，包括货币资金、应收账款、存货等
    double dldzchj_qm;
    double dgdzc_qc;     // 固定资产
    double dgdzc_qm;
    double dgdzcyj_qc;   // 固定资产原价
    double dgdzcyj_qm;
    double dgdzcljzj_qc; // 减：固定资产累计折旧
    double dgdzcljzj_qm;
    double dgdzcjz_qc;   // 固定资产净值
    double dgdzcjz_qm;
    double dgdzcjzzb_qc; // 固定资产减值准备
    double dgdzcjzzb_qm;
    double dgdzcje_qc;   // 固定资产净额
    double dgdzcje_qm;
    double dgdzczmjz_qc; // 固定资产账面价值
    double dgdzczmjz_qm;
    double dfldzchj_qc;  // 非流动资产合计，包括长期投资、固定资产、无形资产、其他非流动资产、在建工程、商誉等；存在不会单独列举非流动资产合计的情况
    double dfldzchj_qm;
    double dzchj_qc;     // 资产合计
    double dzchj_qm;
    double dldfzhj_qc;   // 流动负债合计
    double dldfzhj_qm;
    double dcqjk_qc;     // 长期借款
    double dcqjk_qm;
    double dyfzq_qc;     // 应付债券
    double dyfzq_qm;
    double dcqyfk_qc;    // 长期应付款
    double dcqyfk_qm;
    double dzxyfk_qc;    // 专项应付款
    double dzxyfk_qm;
    double dqtcqfz_qc;   // 其他长期负债
    double dqtcqfz_qm;
    double dcqfzhj_qc;   // 长期负债合计
    double dcqfzhj_qm;
    double dfldfzhj_qc;  // 非流动负债合计
    double dfldfzhj_qm;
    double dfzhj_qc;     // 负债合计
    double dfzhj_qm;
    double dsyzqyhj_qc;  // 所有者权益（或股东权益）合计
    double dsyzqyhj_qm;
    double dfzhsyzqyhj_qc; // 负债和所有者权益合计
    double dfzhsyzqyhj_qm;
    QString strGS;      // 公司名称
    QString strQCName;
    QString strQMName;
    QString strDW;
    QDate dateBSRQ;     // 报送日期
    QDate dateSSQStart; // 税款所属期起
    QDate dateSSQEnd;   // 税款所属期止
public:
    _ZCFZB()
    {
        bUseFldfz      = true;
        bNB            = true;
        dhbzj_qc       = 0.0f;
        dhbzj_qm       = 0.0f;
        ddqyjzq_qc     = 0.0f;
        ddqyjzq_qm     = 0.0f;
        dch_qc         = 0.0f;
        dch_qm         = 0.0f;
        dldzchj_qc     = 0.0f;
        dldzchj_qm     = 0.0f;
        dgdzc_qc       = 0.0f;
        dgdzc_qm       = 0.0f;
        dgdzcyj_qc     = 0.0f;
        dgdzcyj_qm     = 0.0f;
        dgdzcljzj_qc   = 0.0f;
        dgdzcljzj_qm   = 0.0f;
        dgdzcjz_qc     = 0.0f;
        dgdzcjz_qm     = 0.0f;
        dgdzcjzzb_qc   = 0.0f;
        dgdzcjzzb_qm   = 0.0f;
        dgdzcje_qc     = 0.0f;
        dgdzcje_qm     = 0.0f;
        dgdzczmjz_qc   = 0.0f;
        dgdzczmjz_qm   = 0.0f;
        dfldzchj_qc    = 0.0f;
        dfldzchj_qm    = 0.0f;
        dzchj_qc       = 0.0f;
        dzchj_qm       = 0.0f;
        dldfzhj_qc     = 0.0f;
        dldfzhj_qm     = 0.0f;
        dcqjk_qc       = 0.0f;
        dcqjk_qm       = 0.0f;
        dyfzq_qc       = 0.0f;
        dyfzq_qm       = 0.0f;
        dcqyfk_qc      = 0.0f;
        dcqyfk_qm      = 0.0f;
        dzxyfk_qc      = 0.0f;
        dzxyfk_qm      = 0.0f;
        dqtcqfz_qc     = 0.0f;
        dqtcqfz_qm     = 0.0f;
        dcqfzhj_qc     = 0.0f;
        dcqfzhj_qm     = 0.0f;
        dfldfzhj_qc    = 0.0f;
        dfldfzhj_qm    = 0.0f;
        dfzhj_qc       = 0.0f;
        dfzhj_qm       = 0.0f;
        dsyzqyhj_qc    = 0.0f;
        dsyzqyhj_qm    = 0.0f;
        dfzhsyzqyhj_qc = 0.0f;
        dfzhsyzqyhj_qm = 0.0f;
    }
    bool isEmpty()
    {
        if (dhbzj_qc!=0.0f || dhbzj_qm!=0.0f || ddqyjzq_qc!=0.0f || ddqyjzq_qm!=0.0f || dch_qc!=0.0f || dch_qm!=0.0f
                || dldzchj_qc!=0.0f || dldzchj_qm!=0.0f || dgdzc_qc!=0.0f || dgdzc_qm!=0.0f || dgdzcyj_qc!=0.0f || dgdzcyj_qm!=0.0f
                || dgdzcljzj_qc!=0.0f || dgdzcljzj_qm!=0.0f || dgdzcjz_qc!=0.0f || dgdzcjz_qm!=0.0f || dgdzcjzzb_qc!=0.0f || dgdzcjzzb_qm!=0.0f
                || dgdzcje_qc!=0.0f || dgdzcje_qm!=0.0f || dgdzczmjz_qc!=0.0f || dgdzczmjz_qm!=0.0f || dfldzchj_qc!=0.0f || dfldzchj_qm!=0.0f
                || dzchj_qc!=0.0f || dzchj_qm!=0.0f
                || dldfzhj_qc!=0.0f || dldfzhj_qm!=0.0f || dcqjk_qc!=0.0f || dcqjk_qm!=0.0f || dyfzq_qc!=0.0f || dyfzq_qm!=0.0f
                || dcqyfk_qc!=0.0f || dcqyfk_qm!=0.0f || dzxyfk_qc!=0.0f || dzxyfk_qm!=0.0f || dqtcqfz_qc!=0.0f || dqtcqfz_qm!=0.0f
                || dcqfzhj_qc!=0.0f || dcqfzhj_qm!=0.0f || dfldfzhj_qc!=0.0f || dfldfzhj_qm!=0.0f || dfzhj_qc!=0.0f || dfzhj_qm!=0.0f
                || dsyzqyhj_qc!=0.0f || dsyzqyhj_qm!=0.0f || dfzhsyzqyhj_qc!=0.0f || dfzhsyzqyhj_qm!=0.0f)
            return false;

        return true;
    }
}ZCFZB;

// 当利润表里面是本期、上年同期的形式时
// bq存放的是本期的数据、sq存放的是上期的数据
// 而当利润表里面是本期、本年累计时
// bq存放的是本期数据、sq存放的是本年累计数据
typedef struct _LRB
{
    FinancialStatementValues values;
    bool bNB;         // 默认是年报
    bool bSQIsBNLJ;   // 上期指的是本年累计：在Q1的季报里面，上期指的上年同期；但除此以外，季报里面的上期其实是本年累计
    bool bHaveCSWHJSS; // 是否有城市维护建设税这个项目
    double dyysr_bq;  // 营业收入
    double dyysr_sq;  // 上期，有可能是本年累计金额、上年金额、本年累计数等
    double dyycb_bq;  // 营业成本
    double dyycb_sq;
    double dsjjfj_bq; // 税金及附加
    double dsjjfj_sq;
    double dcswhjss_bq; // 城市维护建设税
    double dcswhjss_sq;
    double dxsfy_bq;  // 销售费用
    double dxsfy_sq;
    double dglfy_bq;  // 管理费用
    double dglfy_sq;
    double dywzdf_bq; // 业务招待费
    double dywzdf_sq;
    double dyffy_bq;  // 研发费用
    double dyffy_sq;
    double dcwfy_bq;  // 财务费用
    double dcwfy_sq;
    double dlxfy_bq;  // 利息费用
    double dlxfy_sq;
    double dlxsr_bq;  // 利息收入
    double dlxsr_sq;
    double dtzsy_bq;  // 投资收益
    double dtzsy_sq;
    double dqtsy_bq;  // 其他收益
    double dqtsy_sq;
    double djcktqsy_bq; // 净敞口套期收益
    double djcktqsy_sq;
    double dgyjzbdsy_bq; //公允价值变动收益
    double dgyjzbdsy_sq;
    double dxyjzss_bq; // 信用减值损失
    double dxyjzss_sq;
    double dzcjzss_bq; // 资产减值损失
    double dzcjzss_sq;
    double dzcczsy_bq; // 资产处置收益
    double dzcczsy_sq;
    double dyylr_bq;  // 营业利润
    double dyylr_sq;
    double dyywsr_bq; // 营业外收入
    double dyywsr_sq;
    double dyywzc_bq; // 营业外支出
    double dyywzc_sq;
    double dlrze_bq;  // 利润总额
    double dlrze_sq;
    double dsdsfy_bq; // 所得税费用
    double dsdsfy_sq;
    double djlr_bq;   // 净利润
    double djlr_sq;
    QString strBQName;
    QString strSQName;
    QString strGS;      // 公司名称
    QString strDW;      // 单位
    QDate dateBSRQ;     // 报送日期
    QDate dateSSQStart; // 税款所属期起
    QDate dateSSQEnd;   // 税款所属期止
public:
    _LRB()
    {
        bNB          = true;
        bSQIsBNLJ    = false; // 默认上期就是上期，年报中的上期就是上期
        bHaveCSWHJSS = false;
        dyysr_bq     = 0.0f;
        dyysr_sq     = 0.0f;
        dyycb_bq     = 0.0f;
        dyycb_sq     = 0.0f;
        dsjjfj_bq    = 0.0f;
        dsjjfj_sq    = 0.0f;
        dcswhjss_bq  = 0.0f;
        dcswhjss_sq  = 0.0f;
        dxsfy_bq     = 0.0f;
        dxsfy_sq     = 0.0f;
        dglfy_bq     = 0.0f;
        dglfy_sq     = 0.0f;
        dywzdf_bq    = 0.0f;
        dywzdf_sq    = 0.0f;
        dyffy_bq     = 0.0f;
        dyffy_sq     = 0.0f;
        dcwfy_bq     = 0.0f;
        dcwfy_sq     = 0.0f;
        dlxfy_bq     = 0.0f;
        dlxfy_sq     = 0.0f;
        dlxsr_bq     = 0.0f;
        dlxsr_sq     = 0.0f;
        dtzsy_bq     = 0.0f;
        dtzsy_sq     = 0.0f;
        dqtsy_bq     = 0.0f;
        dqtsy_sq     = 0.0f;
        djcktqsy_bq  = 0.0f;
        djcktqsy_sq  = 0.0f;
        dgyjzbdsy_bq = 0.0f;
        dgyjzbdsy_sq = 0.0f;
        dxyjzss_bq   = 0.0f;
        dxyjzss_sq   = 0.0f;
        dzcjzss_bq   = 0.0f;
        dzcjzss_sq   = 0.0f;
        dzcczsy_bq   = 0.0f;
        dzcczsy_sq   = 0.0f;
        dyylr_bq     = 0.0f;
        dyylr_sq     = 0.0f;
        dyywsr_bq    = 0.0f;
        dyywsr_sq    = 0.0f;
        dyywzc_bq    = 0.0f;
        dyywzc_sq    = 0.0f;
        dlrze_bq     = 0.0f;
        dlrze_sq     = 0.0f;
        dsdsfy_bq    = 0.0f;
        dsdsfy_sq    = 0.0f;
        djlr_bq      = 0.0f;
        djlr_sq      = 0.0f;
    }
    bool isEmpty() // 是否为空
    {
        if (dyysr_bq!=0.0f || dyysr_sq!=0.0f || dyycb_bq!=0.0f || dyycb_sq!=0.0f || dsjjfj_bq!=0.0f || dsjjfj_sq!=0.0f || dcswhjss_bq!=0.0f || dcswhjss_sq!=0.0f
                || dxsfy_bq!=0.0f || dxsfy_sq!=0.0f || dglfy_bq!=0.0f || dglfy_sq!=0.0f || dywzdf_bq!=0.0f || dywzdf_sq!=0.0f || dyffy_bq!=0.0f || dyffy_sq!=0.0f
                || dcwfy_bq!=0.0f || dcwfy_sq!=0.0f || dlxfy_bq!=0.0f || dlxfy_sq!=0.0f || dlxsr_bq!=0.0f || dlxsr_sq!=0.0f || dtzsy_bq!=0.0f || dtzsy_sq!=0.0f
                || dqtsy_bq!=0.0f || dqtsy_sq!=0.0f || djcktqsy_bq!=0.0f || djcktqsy_sq!=0.0f || dgyjzbdsy_bq!=0.0f || dgyjzbdsy_sq!=0.0f
                || dxyjzss_bq!=0.0f || dxyjzss_sq!=0.0f || dzcjzss_bq!=0.0f || dzcjzss_sq!=0.0f || dzcczsy_bq!=0.0f || dzcczsy_sq!=0.0f
                || dyylr_bq!=0.0f || dyylr_sq!=0.0f
                || dyywsr_bq!=0.0f || dyywsr_sq!=0.0f || dyywzc_bq!=0.0f || dyywzc_sq!=0.0f
                || dlrze_bq!=0.0f || dlrze_sq!=0.0f || dsdsfy_bq!=0.0f || dsdsfy_sq!=0.0f || djlr_bq!=0.0f || djlr_sq!=0.0f)
            return false;
        else
            return true;
    }
    bool isBQEqualToSQ() // 本期和上期是否一致
    {
        if (!qFuzzyCompare(dyysr_bq, dyysr_sq) || !qFuzzyCompare(dyycb_bq, dyycb_sq) || !qFuzzyCompare(dsjjfj_bq, dsjjfj_sq) || !qFuzzyCompare(dcswhjss_bq, dcswhjss_sq)
                || !qFuzzyCompare(dxsfy_bq, dxsfy_sq) || !qFuzzyCompare(dglfy_bq, dglfy_sq) || !qFuzzyCompare(dywzdf_bq, dywzdf_sq) || !qFuzzyCompare(dyffy_bq, dyffy_sq)
                || !qFuzzyCompare(dcwfy_bq, dcwfy_sq) || !qFuzzyCompare(dlxfy_bq, dlxfy_sq) || !qFuzzyCompare(dlxsr_bq, dlxsr_sq) || !qFuzzyCompare(dtzsy_bq, dtzsy_sq)
                || !qFuzzyCompare(dqtsy_bq, dqtsy_sq) || !qFuzzyCompare(djcktqsy_bq, djcktqsy_sq) || !qFuzzyCompare(dgyjzbdsy_bq, dgyjzbdsy_sq)
                || !qFuzzyCompare(dxyjzss_bq, dxyjzss_sq) || !qFuzzyCompare(dzcjzss_bq, dzcjzss_sq) || !qFuzzyCompare(dzcczsy_bq, dzcczsy_sq)
                || !qFuzzyCompare(dyylr_bq, dyylr_sq)
                || !qFuzzyCompare(dyywsr_bq, dyywsr_sq) || !qFuzzyCompare(dyywzc_bq, dyywzc_sq)
                || !qFuzzyCompare(dlrze_bq, dlrze_sq) || !qFuzzyCompare(dsdsfy_bq, dsdsfy_sq) || !qFuzzyCompare(djlr_bq, djlr_sq))
            return false;
        else
            return true;
    }
    bool isBQEmpty()
    {
        if (dyysr_bq!=0.0f || dyycb_bq!=0.0f || dsjjfj_bq!=0.0f || dcswhjss_bq!=0.0f
                || dxsfy_bq!=0.0f || dglfy_bq!=0.0f || dywzdf_bq!=0.0f || dyffy_bq!=0.0f
                || dcwfy_bq!=0.0f || dlxfy_bq!=0.0f || dlxsr_bq!=0.0f || dtzsy_bq!=0.0f
                || dqtsy_bq!=0.0f || djcktqsy_bq!=0.0f || dgyjzbdsy_bq!=0.0f
                || dxyjzss_bq!=0.0f || dzcjzss_bq!=0.0f || dzcczsy_bq!=0.0f
                || dyylr_bq!=0.0f
                || dyywsr_bq!=0.0f || dyywzc_bq!=0.0f
                || dlrze_bq!=0.0f || dsdsfy_bq!=0.0f || djlr_bq!=0.0f)
            return false;
        else
            return true;
    }
    bool isSQEmpty()
    {
        if (dyysr_sq!=0.0f || dyycb_sq!=0.0f || dsjjfj_sq!=0.0f || dcswhjss_sq!=0.0f
                || dxsfy_sq!=0.0f || dglfy_sq!=0.0f || dywzdf_sq!=0.0f || dyffy_sq!=0.0f
                || dcwfy_sq!=0.0f || dlxfy_sq!=0.0f || dlxsr_sq!=0.0f || dtzsy_sq!=0.0f
                || dqtsy_sq!=0.0f || djcktqsy_sq!=0.0f || dgyjzbdsy_sq!=0.0f
                || dxyjzss_sq!=0.0f || dzcjzss_sq!=0.0f || dzcczsy_sq!=0.0f
                || dyylr_sq!=0.0f
                || dyywsr_sq!=0.0f || dyywzc_sq!=0.0f
                || dlrze_sq!=0.0f || dsdsfy_sq!=0.0f || djlr_sq!=0.0f)
            return false;
        else
            return true;
    }
}LRB;

typedef struct _CW3B
{
    ZCFZB zcfzb;
    LRB   lrb;
}CW3B;

typedef struct _CWBB
{
    ZCFZB_New zcfzb;
    LRB lrb;
}CWBB;

enum ENUM_CWBB_Type
{
    eCWBB_none = 0,
    eCWBB_zcfzb,
    eCWBB_lrb,
    eCWBB_xjllb,
};

// 城市数据管理器 - 单例模式
class CityDataManager
{
private:
    std::set<QString> cities;  // 使用std::set替代QSet
    static CityDataManager* instance;

    CityDataManager();
    // 禁止拷贝构造和赋值
    CityDataManager(const CityDataManager&) = delete;
    CityDataManager& operator=(const CityDataManager&) = delete;

public:
    static CityDataManager* getInstance();
    bool loadCitiesFromFile(const QString& filePath);
    QString matchCity(const QString& text);
    QString buildCityRegexPattern();
};

class CWTJ_Base
{
public:
    static QString GetCompanyRegion(QString& companyName);
    static QString MaskCompanyName(QString& companyName);
    static void GetFilePath(QString strName, QString& strFilePath, int nFileType=0); // 0是python脚本，1是财税文库的
    static void UseNativeFile(QString strName, QString& strFilePath, int nFileType=0);
    static bool isDFChange(double dqm, double dqc);
    static bool isXZChange(double dqm, double dqc);
    static QString GetLocaleDouble(double dValue); // 得到52,575,624.15形式的字符串
    static QString GetLocaleCutTail0(double dValue);
    static QString GetStrDouble(double dValue);
    static QString GetChangeBFB(double dqm, double dqc);
    static QString GetBFB(double dfz, double dfm); // dfz是分子，dfm是分母
    static QColor GetRandomColor();
    static QString GetRandomColorStr(); // 返回的是#FF1216这种形式的
    static void GetRandom2ColorStr(QString& strColor1, QString& strColor2);
    static void GetRandom4ColorStr(QString& strColor1, QString& strColor2, QString& strColor3, QString& strColor4, bool bdark=false);
    static void GetRandom5ColorStr(QString& strColor1, QString& strColor2, QString& strColor3, QString& strColor4, QString& strColor5, bool bdark=false);
    static void GetRandom10ColorStr(QString& strColor1, QString& strColor2, QString& strColor3, QString& strColor4, QString& strColor5,
                                    QString& strColor6, QString& strColor7, QString& strColor8, QString& strColor9, QString& strColor10);
    static void GetRandom11ColorStr(QString& strColor1, QString& strColor2, QString& strColor3, QString& strColor4, QString& strColor5,
                                    QString& strColor6, QString& strColor7, QString& strColor8, QString& strColor9, QString& strColor10, QString& strColor11);
    static QString GetZCFZB_SQName(QString strSQName); // 把最后的“余额”、“金额”之类的去掉
    static QString GetTheme(ENUM_Report_Theme etheme);
    static int GetRandomInt(int nMax);
    static vector<QString> GetRightTableHtml(QString strCaption, vector<QStringList> vecContent, set<int> setHighLight, ENUM_Report_Theme etheme);
    static vector<QString> GetTableHtml(QString strCaption, vector<QStringList> vecContent, set<int> setHighLight, ENUM_Report_Theme etheme);
    static vector<QString> GetSYZTablHtml(QString strCaption, vector<QStringList> vecContent, ENUM_Report_Theme etheme);
    static vector<QString> GetSWZCTableHtml(QString strCaption, vector<QStringList> vecContent, ENUM_Report_Theme etheme);
    static vector<QString> GetZXTableHtml(QStringList& lstName, vector<double>& vecValue);
    static QString GetHoleYSHtml(ENUM_Report_Theme etheme);
    static QString GetHoleSWHtml(ENUM_Report_Theme etheme);
    static QString GetGQHtml();
    static QString GetZXHtml();
    static vector<QString> GetFSScript(QString strFSID, QString strRadarID, QString strLabel, QString strFS, int nfs, ENUM_Report_Theme etheme);
    static vector<QString> GetBarScript(QString strID, QStringList lstLabels, QStringList lstSQBQName, QStringList lstData, ENUM_Report_Theme etheme);
    static vector<QString> GetPieScript(QString strID, QString strTitle, QStringList lstLabels, QString strBFB, QString strData, ENUM_Report_Theme etheme);
    static vector<QString> GetBarScript(QString strID, QString& strLabels, QString& strSQName, QString& strSQData, QString& strBQName, QString& strBQData, ENUM_Report_Theme etheme);
    static vector<QString> GetLineScript(QString strID, bool bQCTop, QString& strLabels, QString& strSQName, QString& strSQData, QString& strBQName, QString& strBQData,
                                         ENUM_Report_Theme etheme);
    static QString GetBorderColor(int nIndex, ENUM_Report_Theme etheme, double dRate);
    static QString hexToRgba(const QString& hexColor, qreal alpha=1.0);
    static QString hexToMatlibRgba(const QString& hexColor, qreal alpha=1.0);
};

#endif // CWTJBASE_H

#if 0
    vecLine.push_back("    <h1>财务状况整体分析</h1>");

    int nfd = 0; // 幅度，超过50%认为幅度很大
    strLine = "    <p>" + strGS + "截止到" + strDate + "的财务报表显示，该企业在资产、负债、所有者权益以及经营成果方面呈现出特定态势。";
    if (qFuzzyCompare(cw3b.zcfzb.dzchj_qm, cw3b.zcfzb.dzchj_qc))
        strLine += "资产总计保持不变";
    else
    {
        nfd = (cw3b.zcfzb.dzchj_qm - cw3b.zcfzb.dzchj_qc) / cw3b.zcfzb.dzchj_qc * 100.0f;
        if (nfd > MAX_BJ_FD)
        {
            if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc)
                strLine += "资产总计大幅下降";
            else
                strLine += "资产总计大幅上升";
        }
        else
        {
            if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc)
                strLine += "资产总计下降";
            else
                strLine += "资产总计上升";
        }
    }
    if (qFuzzyCompare(cw3b.zcfzb.dldzchj_qc, cw3b.zcfzb.dldzchj_qm) && qFuzzyCompare(cw3b.zcfzb.dfldzchj_qc, cw3b.zcfzb.dfldzchj_qm))
        strLine += "，流动资产与非流动资产均未产生变动；";
    else if (!qFuzzyCompare(cw3b.zcfzb.dldzchj_qc, cw3b.zcfzb.dldzchj_qm) && qFuzzyCompare(cw3b.zcfzb.dfldzchj_qc, cw3b.zcfzb.dfldzchj_qm))
        strLine += "，主要源于流动资产变化；";
    else if (qFuzzyCompare(cw3b.zcfzb.dldzchj_qc, cw3b.zcfzb.dldzchj_qm) && !qFuzzyCompare(cw3b.zcfzb.dfldzchj_qc, cw3b.zcfzb.dfldzchj_qm))
        strLine += "，主要源于非流动资产变化；";
    else
        strLine += "，流动资产与非流动资产均有变动；";

    if (qFuzzyCompare(cw3b.zcfzb.dfzhj_qc, cw3b.zcfzb.dfzhj_qm))
        strLine += "负债规模未产生变化，";
    else
    {
        nfd = (cw3b.zcfzb.dfzhj_qm - cw3b.zcfzb.dfzhj_qc) / cw3b.zcfzb.dfzhj_qc * 100.0f;
        if (nfd > MAX_BJ_FD)
        {
            if (cw3b.zcfzb.dfzhj_qm < cw3b.zcfzb.dfzhj_qc)
                strLine += "负债规模大幅下降";
            else
                strLine += "负债规模大幅上升";
        }
        else
        {
            if (cw3b.zcfzb.dfzhj_qm < cw3b.zcfzb.dfzhj_qc)
                strLine += "负债规模下降";
            else
                strLine += "负债规模上升";
        }
    }
    if (cw3b.zcfzb.bUseFldfz) // 使用的是非流动负债合计，而非长期负债合计
    {
        if (qFuzzyCompare(cw3b.zcfzb.dldfzhj_qc, cw3b.zcfzb.dldfzhj_qm) && qFuzzyCompare(cw3b.zcfzb.dfldfzhj_qc, cw3b.zcfzb.dfldfzhj_qm))
            strLine += "，流动负债与非流动负债均未产生变动；";
        else if (!qFuzzyCompare(cw3b.zcfzb.dldfzhj_qc, cw3b.zcfzb.dldfzhj_qm) && qFuzzyCompare(cw3b.zcfzb.dfldfzhj_qc, cw3b.zcfzb.dfldfzhj_qm))
            strLine += "，主要源于流动负债变化；";
        else if (qFuzzyCompare(cw3b.zcfzb.dldfzhj_qc, cw3b.zcfzb.dldfzhj_qm) && !qFuzzyCompare(cw3b.zcfzb.dfldfzhj_qc, cw3b.zcfzb.dfldfzhj_qm))
            strLine += "，主要源于非流动负债变化；";
        else
            strLine += "流动负债与非流动负债均有变动；";
    }
    else // 使用的是长期负债合计
    {
        if (qFuzzyCompare(cw3b.zcfzb.dldfzhj_qc, cw3b.zcfzb.dldfzhj_qm) && qFuzzyCompare(cw3b.zcfzb.dcqfzhj_qc, cw3b.zcfzb.dcqfzhj_qm))
            strLine += "，流动负债与长期负债均未产生变动；";
        else if (!qFuzzyCompare(cw3b.zcfzb.dldfzhj_qc, cw3b.zcfzb.dldfzhj_qm) && qFuzzyCompare(cw3b.zcfzb.dcqfzhj_qc, cw3b.zcfzb.dcqfzhj_qm))
            strLine += "，主要源于流动负债变化；";
        else if (qFuzzyCompare(cw3b.zcfzb.dldfzhj_qc, cw3b.zcfzb.dldfzhj_qm) && !qFuzzyCompare(cw3b.zcfzb.dcqfzhj_qc, cw3b.zcfzb.dcqfzhj_qm))
            strLine += "，主要源于长期负债变化；";
        else
            strLine += "流动负债与长期负债均有变动；";
    }

    if (qFuzzyCompare(cw3b.zcfzb.dsyzqyhj_qc, cw3b.zcfzb.dsyzqyhj_qm))
    {
        strLine += "所有者权益未发生变化";
        if (cw3b.zcfzb.dsyzqyhj_qm < 0.0f)
            strLine += "且期末为负值，意味着股东权益受损。";
        else
            strLine += "。";
    }
    else
    {
        bool bDecrease = true;
        nfd = (cw3b.zcfzb.dsyzqyhj_qm - cw3b.zcfzb.dsyzqyhj_qc) / cw3b.zcfzb.dsyzqyhj_qc * 100.0f;
        if (nfd > MAX_BJ_FD)
        {
            if (cw3b.zcfzb.dsyzqyhj_qm < cw3b.zcfzb.dsyzqyhj_qc)
                strLine += "所有者权益出现大幅减少";
            else
            {
                strLine += "所有者权益出现大幅增加";
                bDecrease = false;
            }
        }
        else
        {
            if (cw3b.zcfzb.dsyzqyhj_qm < cw3b.zcfzb.dsyzqyhj_qc)
                strLine += "所有者权益有所减少";
            else
            {
                strLine += "所有者权益有所增加";
                bDecrease = false;
            }
        }

        if (cw3b.zcfzb.dsyzqyhj_qm < 0.0f)
        {
            if (bDecrease) // 是减少导致的
                strLine += "且期末为负值，意味着股东权益受损。";
            else
                strLine += "但期末仍为负值，意味着股东权益受损";
        }
    }

    strLine += "从利润表来看，";

bool CWTJ_DC_CW::GetZCFZB_ZCMS(CW3B &cw3b, vector<QString> &vecAllChart, vector<QString> &vecAllLine, QString &strError)
{
    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    vecAllLine.push_back("<body>");
    if (qFuzzyCompare(cw3b.zcfzb.dzchj_qc, cw3b.zcfzb.dzchj_qm)) // 没有变化的情况
        strLine = "    <p><b>1.1）资产结构与规模</b></p>";
    else
    {
        strLine = "    <p><b>1.1）资产端</b>：";
        if (cw3b.zcfzb.dzchj_qm < 10000.0f)
            strLine += cwtjms.GetZCDKJ();
        else if (qFuzzyCompare(cw3b.zcfzb.dzchj_qc, 0.0f) || qFuzzyCompare(cw3b.zcfzb.dldzchj_qc, 0.0f) || qFuzzyCompare(cw3b.zcfzb.dfldzchj_qc, 0.0f)) // 无法进行比较了
            strLine = strLine.left(strLine.length()-1);
        else
        {
            if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc) // 资产处于下降态势
            {
                if (CWTJ_Base::isDFChange(cw3b.zcfzb.dzchj_qm, cw3b.zcfzb.dzchj_qc)) // 大幅变化
                    strLine += cwtjms.GetZCDFXJ();
                else if (CWTJ_Base::isXZChange(cw3b.zcfzb.dzchj_qm, cw3b.zcfzb.dzchj_qc)) // 显著
                    strLine += cwtjms.GetZCXZXJ();
                else // 只是轻微的下降
                    strLine += cwtjms.GetZCQWXJ();
            }
            else // 资产处于上涨态势
            {
                if (CWTJ_Base::isDFChange(cw3b.zcfzb.dzchj_qm, cw3b.zcfzb.dzchj_qc)) // 大幅变化
                    strLine += cwtjms.GetZCDFSZ();
                else if (CWTJ_Base::isXZChange(cw3b.zcfzb.dzchj_qm, cw3b.zcfzb.dzchj_qc)) // 显著
                    strLine += cwtjms.GetZCXZSZ();
                else // 只是轻微的
                    strLine += cwtjms.GetZCQWSZ();
            }
        }
        strLine += "</p>";
    }
    vecAllLine.push_back(strLine);

    vecAllLine.push_back("    <p>1.1.1）总资产变化：</p>");
    vecAllLine.push_back("    {bar_zcfzb_zcms_html}");
    if (qFuzzyCompare(cw3b.zcfzb.dzchj_qc, cw3b.zcfzb.dzchj_qm))
    {
        strLine = "    <p>总资产相比于";
        strLine += CWTJ_Base::GetZCFZB_SQName(cw3b.zcfzb.strQCName);
        strLine += cwtjms.GetSame();
        strLine += "，";

        if (qFuzzyCompare(cw3b.zcfzb.dldzchj_qc, cw3b.zcfzb.dldzchj_qm) && qFuzzyCompare(cw3b.zcfzb.dfldzchj_qc, cw3b.zcfzb.dfldzchj_qm)) // 其中的流动资产、非流动资产也没有任何变化
        {
            strLine += "且其中的流动资产、非流动资产均";
            strLine += cwtjms.GetSame();
            strLine += "。";
        }
        else // 绝对是一个减少，一个增加，然后两个变化的值中和了。
        {
            if (cw3b.zcfzb.dldzchj_qm < cw3b.zcfzb.dldzchj_qc) // 期末小于期初
            {
                strLine += "但其中的流动资产，从";
                strLine += CWTJ_Base::GetZCFZB_SQName(cw3b.zcfzb.strQCName) + "的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += cwtjms.GetDecrease();
                strLine += "到期末的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "，" + cwtjms.GetDecrease() + "了";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qc - cw3b.zcfzb.dldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "；";
            }
            else
            {
                strLine += "但其中的流动资产，从";
                strLine += CWTJ_Base::GetZCFZB_SQName(cw3b.zcfzb.strQCName) + "的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += cwtjms.GetIncrease();
                strLine += "到期末的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "，" + cwtjms.GetIncrease() + "了";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qm - cw3b.zcfzb.dldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += "；";
            }

            if (cw3b.zcfzb.dfldzchj_qm < cw3b.zcfzb.dfldzchj_qc) // 期末小于期初
            {
                strLine += "非流动资产，从";
                strLine += CWTJ_Base::GetZCFZB_SQName(cw3b.zcfzb.strQCName) + "的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += cwtjms.GetDecrease();
                strLine += "到期末的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "，" + cwtjms.GetDecrease() + "了";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qc - cw3b.zcfzb.dfldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "。";
            }
            else
            {
                strLine += "非流动资产，从";
                strLine += CWTJ_Base::GetZCFZB_SQName(cw3b.zcfzb.strQCName) + "的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += cwtjms.GetIncrease();
                strLine += "到期末的";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "，" + cwtjms.GetIncrease() + "了";
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qm - cw3b.zcfzb.dfldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += "。";
            }
        }
    }
    else
    {
        strLine = "    <p>总资产从";
        strLine += CWTJ_Base::GetZCFZB_SQName(cw3b.zcfzb.strQCName) + "的";
        strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dzchj_qc);
        strLine += cw3b.zcfzb.strDW;
        if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc)
            strLine += cwtjms.GetDecrease();
        else
            strLine += cwtjms.GetIncrease();
        strLine += "至本期末的";
        strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dzchj_qm);
        strLine += cw3b.zcfzb.strDW;
        strLine += "，";
        if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc)
            strLine += cwtjms.GetDecrease() + "了";
        else
            strLine += cwtjms.GetIncrease() + "了";
        if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc)
            strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dzchj_qc-cw3b.zcfzb.dzchj_qm);
        else
            strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dzchj_qm-cw3b.zcfzb.dzchj_qc);
        strLine += cw3b.zcfzb.strDW;
        if (!qFuzzyCompare(cw3b.zcfzb.dzchj_qc, 0.0f))
        {
            strLine += "（";
            strLine += CWTJ_Base::GetChangeBFB(cw3b.zcfzb.dzchj_qm, cw3b.zcfzb.dzchj_qc);
            strLine += "）";
        }
        strLine += "，主要由";
        if (cw3b.zcfzb.dzchj_qm < cw3b.zcfzb.dzchj_qc) // 整体是下降的，看谁降得多
        {
            if (cw3b.zcfzb.dldzchj_qc-cw3b.zcfzb.dldzchj_qm > cw3b.zcfzb.dfldzchj_qc-cw3b.zcfzb.dfldzchj_qm)
                strLine += "流动资产" + cwtjms.GetChangeTo();
            else
                strLine += "非流动资产" + cwtjms.GetChangeTo();
        }
        else // 整体是上升的，看谁升得多
        {
            if (cw3b.zcfzb.dldzchj_qm-cw3b.zcfzb.dldzchj_qc > cw3b.zcfzb.dfldzchj_qm-cw3b.zcfzb.dfldzchj_qc)
                strLine += "流动资产" + cwtjms.GetChangeTo();
            else
                strLine += "非流动资产" + cwtjms.GetChangeTo();
        }

        if (qFuzzyCompare(cw3b.zcfzb.dldzchj_qc, cw3b.zcfzb.dldzchj_qm)) // 流动资产未产生变化
        {
            strLine += "（流动资产";
            strLine += cwtjms.GetSame();
            strLine += "，";
        }
        else
        {
            if (cw3b.zcfzb.dldzchj_qm < cw3b.zcfzb.dldzchj_qc) // 减少了
            {
                strLine += "（流动资产合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qc-cw3b.zcfzb.dldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "，";
            }
            else
            {
                strLine += "（流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dldzchj_qm-cw3b.zcfzb.dldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += "，";
            }
        }

        if (qFuzzyCompare(cw3b.zcfzb.dfldzchj_qc, cw3b.zcfzb.dfldzchj_qm)) // 流动资产未产生变化
        {
            strLine += "非流动资产";
            strLine += cwtjms.GetSame();
            strLine += "）。";
        }
        else
        {
            if (cw3b.zcfzb.dfldzchj_qm < cw3b.zcfzb.dfldzchj_qc) // 减少了
            {
                strLine += "非流动资产合计" + cwtjms.GetDecrease();
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qc-cw3b.zcfzb.dfldzchj_qm);
                strLine += cw3b.zcfzb.strDW;
                strLine += "）。";
            }
            else
            {
                strLine += "非流动资产合计" + cwtjms.GetIncrease();
                strLine += CWTJ_Base::GetLocaleDouble(cw3b.zcfzb.dfldzchj_qm-cw3b.zcfzb.dfldzchj_qc);
                strLine += cw3b.zcfzb.strDW;
                strLine += "）。";
            }
        }
    }
    strLine += "</p>";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</body>");

    QString strColor1, strColor2, strColor3, strColor4;
    //CWTJ_Base::GetRandom2ColorStr(strColor1, strColor2);
    CWTJ_Base::GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    vecAllChart.push_back("    bar_zcfzb_zcms = (");
    vecAllChart.push_back("        Bar()");
    vecAllChart.push_back("        .add_xaxis([\"资产合计\", \"流动资产合计\", \"非流动资产合计\"])");
    strLine = "        .add_yaxis(\"""\", ["; // 这里设置为空
    strLine += CWTJ_Base::GetStrDouble(cw3b.zcfzb.dzchj_qc);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(cw3b.zcfzb.dldzchj_qc);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(cw3b.zcfzb.dfldzchj_qc);
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
    strLine += strColor1;
    strLine += "', '";
    strLine += strColor3;
    strLine += "', '";
    strLine += strColor3;
    strLine += "']}[params.dataIndex]; }}\"), border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = "            label_opts=opts.LabelOpts(position='left', distance=2, font_size=12, formatter=JsCode(\"\"\"function(params) {return '";
    strLine += cw3b.zcfzb.strQCName;
    strLine += "\\\\n' + params.value.toLocaleString();}\"\"\")), bar_width=25)";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(\"""\", [";
    strLine += CWTJ_Base::GetStrDouble(cw3b.zcfzb.dzchj_qm);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(cw3b.zcfzb.dldzchj_qm);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(cw3b.zcfzb.dfldzchj_qm);
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
    strLine += strColor2;
    strLine += "', '";
    strLine += strColor4;
    strLine += "', '";
    strLine += strColor4;
    strLine += "']}[params.dataIndex]; }}\"), border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = "            label_opts=opts.LabelOpts(position='right', distance=2, font_size=12, formatter=JsCode(\"\"\"function(params) {return '";
    strLine += cw3b.zcfzb.strQMName;
    strLine += "\\\\n' + params.value.toLocaleString();}\"\"\")), bar_width=25)";
    vecAllChart.push_back(strLine);
    strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"资产期初期末对比情况\", subtitle=\"单位：";
    strLine += cw3b.zcfzb.strDW + "\"), legend_opts=opts.LegendOpts(is_show=False))";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    bar_zcfzb_zcms_html = bar_zcfzb_zcms.render_embed()");
    vecAllChart.push_back("");

    return true;
}

// 传入进来的参数，外部要确保cw3b里面已经有正常的资产负债表和利润表的内容了，否则解析会出问题
// 注意还要考虑期初为0的情况
bool CWTJ_DC_CW::GenerateReport(CW3B &cw3b, QString& strPyPath, QString& strHtmlPath, QString &strError)
{
    QString strGS = cw3b.zcfzb.strGS;
    if (strGS.isEmpty())
        strGS = "****公司";
    QString strBGQ; // 报告期
    if (cw3b.lrb.bNB)
    {
        if (!cw3b.zcfzb.dateSSQEnd.isNull())
            strBGQ.sprintf("%04d年", cw3b.zcfzb.dateSSQEnd.year());
        else if (!cw3b.zcfzb.dateBSRQ.isNull())
            strBGQ.sprintf("%04d年", cw3b.zcfzb.dateBSRQ.year());
    }
    else
    {
        if (!cw3b.zcfzb.dateSSQEnd.isNull())
        {
            strBGQ.sprintf("%04d年", cw3b.zcfzb.dateSSQEnd.year());
            if (cw3b.zcfzb.dateSSQEnd.month() <= 3)
                strBGQ += "一季度";
            else if (cw3b.zcfzb.dateSSQEnd.month() <= 6)
                strBGQ += "二季度";
            else if (cw3b.zcfzb.dateSSQEnd.month() <= 9)
                strBGQ += "三季度";
            else
                strBGQ += "四季度";
        }
        else if (!cw3b.zcfzb.dateBSRQ.isNull())
            strBGQ.sprintf("%04d年%d月份", cw3b.zcfzb.dateBSRQ.year(), cw3b.zcfzb.dateBSRQ.month());
    }

    QString strDate; // 期末日期或者编制报送日期
    if (!cw3b.zcfzb.dateSSQEnd.isNull())
        strDate.sprintf("%04d-%02d-%02d", cw3b.zcfzb.dateSSQEnd.year(), cw3b.zcfzb.dateSSQEnd.month(), cw3b.zcfzb.dateSSQEnd.day());
    else if (!cw3b.zcfzb.dateBSRQ.isNull())
        strDate.sprintf("%04d-%02d-%02d", cw3b.zcfzb.dateBSRQ.year(), cw3b.zcfzb.dateBSRQ.month(), cw3b.zcfzb.dateBSRQ.day());

    QString strLine;
    vector<QString> vecLastContent, vecAllChart;
    vecLastContent.push_back("from pyecharts import options as opts");
    vecLastContent.push_back("from pyecharts.charts import Bar, Line");
    vecLastContent.push_back("from pyecharts.commons.utils import JsCode");
    vecLastContent.push_back("");
    vecLastContent.push_back("def generate_webpage():");

    vector<QString> vecAllLine;
    vecAllLine.push_back("    html_template = f\"\"\"");
    vecAllLine.push_back("<!DOCTYPE html>");
    vecAllLine.push_back("<html lang=\"en\">");
    vecAllLine.push_back("");
    vecAllLine.push_back("<head>");
    vecAllLine.push_back("    <meta charset=\"UTF-8\">");
    vecAllLine.push_back("    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">");
    strLine = "    <title>" + strGS + strDate + "财务报表分析</title>";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</head>");
    vecAllLine.push_back("");

    vecAllLine.push_back("<body>");
    CWTJ_MS cwtjms;
    strLine = "    <p>以下是对" + strGS + strBGQ + "财务报表的分析，以资产负债表和利润表为基础，" + cwtjms.GetZTMS() + "</p>";
    vecAllLine.push_back(strLine);
    strLine = "    <h2>一、资产负债表分析" + cwtjms.GetZCFXBT() + "</h2>";
    vecAllLine.push_back(strLine);
    vecAllLine.push_back("</body>");
    vecAllLine.push_back("");

    if (!GetZCFZB_ZCMS(cw3b, vecAllChart, vecAllLine, strError))
        return false;

    // 最后收尾的部分
    for (QString str : vecAllChart)
    {
        vecLastContent.push_back(str);
    }
    for (QString str : vecAllLine)
    {
        vecLastContent.push_back(str);
    }
    vecLastContent.push_back("</html>");
    vecLastContent.push_back("    \"\"\"");
    vecLastContent.push_back("");
    strLine = "    with open(\"";
    strHtmlPath = QCoreApplication::applicationDirPath() + "/temp/财务报告_";
    QDateTime curDateTime = QDateTime::currentDateTime();
    QString strTemp;
    strTemp.sprintf("%02d%02d%02d.html", curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second());
    strHtmlPath += strTemp;
    strTemp = strHtmlPath.replace("/", "\\\\");
    strLine += strTemp;
    strLine += "\", \"w\", encoding=\"utf-8\") as f:";
    vecLastContent.push_back(strLine);
    vecLastContent.push_back("        f.write(html_template)");
    vecLastContent.push_back("");
    vecLastContent.push_back("if __name__ == \"__main__\":");
    vecLastContent.push_back("    generate_webpage()");

    CWTJ_Base::GetFilePath("dc_cw", strPyPath); // strFilePath是最终要生成的python脚本的名称
    QFile file(strPyPath);
    if (!file.open(QIODevice::WriteOnly|QIODevice::Append))
    {
        strError = "无法创建报告文件";
        return false;
    }
    QTextStream out(&file);
    out.setCodec("UTF-8");  // 显式设置UTF-8编码
    for (QString str : vecLastContent)
    {
        out << str << "\n";
    }
    file.close();
    return true;
}
#endif
#if 0
    vector<ZCFZB_Item> veczc_change;
    for (size_t i=0; i<veczcxm.size(); ++i)
    {
        if (!qFuzzyCompare(veczcxm.at(i).dqc, veczcxm.at(i).dqm)) // 期初和期末不相等
            veczc_change.push_back(veczcxm.at(i));
    }
    if (veczc_change.empty()) // 没有任何项目有变化呢，这种情况会有吗？
        return true;

    if (veczc_change.size() > 5) // 有变化的项目太多了，挑变动最大的5个
    {
        vector<ZCFZB_Item> vecTemp;
        for (size_t i=0; i<veczc_change.size(); ++i)
        {
            double dchange = qAbs(veczc_change.at(i).dqc - veczc_change.at(i).dqm);
            if (vecTemp.empty())
                vecTemp.push_back(veczc_change.at(i));
            else
            {
                vector<ZCFZB_Item>::iterator it = vecTemp.begin();
                for (; it!=vecTemp.end(); ++it)
                {
                    double dThisChange = qAbs(it->dqc - it->dqm);
                    if (dThisChange > dchange)
                    {
                        it = vecTemp.insert(it, veczc_change.at(i));
                        break;
                    }
                }
                if (it == vecTemp.end())
                    vecTemp.push_back(veczc_change.at(i));
            }
        }

        veczc_change.clear();
        for (size_t i=vecTemp.size()-1; i>=vecTemp.size()-5; --i) // vecTemp里面的数据，是从小到大排序的
        {
            veczc_change.push_back(vecTemp.at(i));
        }
    }

    if (veczc_change.size() > 5) // 不会出现超过5个的情况了
    {
        strError = "资产变动关键项目数量异常";
        return false;
    }

    vecAllLine.push_back("<body>");
    vecAllLine.push_back("    <p><b>1.1.2、关键项目</b>：</p>");
    vecAllLine.push_back("    {bar_zcfzb_zzcbh_gjxm_html}");
    QString strLine, strTemp;
    CWTJ_MS cwtjms;
    for (size_t i=0; i<veczc_change.size(); ++i)
    {
        ZCFZB_Item item = veczc_change.at(i);
        strLine = "    <p>";
        if (veczc_change.size() > 1)
        {
            strTemp.sprintf("%d）", i+1);
            strLine += strTemp;
        }
        strLine += item.strName;
        strLine += "：从";
        strLine += CWTJ_Base::GetLocaleDouble(item.dqc);
        strLine += cwbb.zcfzb.strDW;
        if (item.dqm > item.dqc) // 上升了
            strLine += cwtjms.GetIncrease();
        else
            strLine += cwtjms.GetDecrease();
        strLine += "到";
        strLine += CWTJ_Base::GetLocaleDouble(item.dqm);
        strLine += cwbb.zcfzb.strDW;
        strLine += "，";

        if (qFuzzyCompare(item.dqm, 0.0f)) // 期末降为0了
            strLine += cwtjms.GetTo0MS(item.strName);
        else
        {
            if (item.dqm > item.dqc) // 上升了
                strLine += cwtjms.GetIncrease();
            else
                strLine += cwtjms.GetDecrease();
            strLine += "了";
            strLine += CWTJ_Base::GetLocaleDouble(item.dqm-item.dqc).remove('-');
            strLine += cwbb.zcfzb.strDW;
            if (item.dqc != 0.0f)
            {
                strLine += "（";
                strLine += CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                strLine += "），";
            }
            else
                strLine += "，";

            if (item.dqm > item.dqc) // 上升了
                strLine += cwtjms.GetIncreaseMS(item.strName, item.dqm, item.dqc);
            else
                strLine += cwtjms.GetDecreaseMS(item.strName, item.dqm, item.dqc);
        }
        strLine += "。</p>";
        vecAllLine.push_back(strLine);
    }

    if (veczc_change.size() == 1) // 只有1个指标产生了变化，然后要看资产是不是全部来自于这个指标
    {
        double dzchj_qm = cwbb.zcfzb.GetValue("资产总计", false);
        if (qFuzzyCompare(veczc_change.at(0).dqm, dzchj_qm)) // 资产全部来自某个指标
        {
            strLine = "    <p><b>" + veczc_change.at(0).strName + "占比100%</b>，";
            strLine += cwtjms.GetDepend1MS(veczc_change.at(0).strName);
            strLine += "。</p>";
            vecAllLine.push_back(strLine);
         }
    }

    vecAllLine.push_back("</body>");
#endif

#if 0
    // 创建表格的样式
    void CWTJ_DC_CW::CreateTableCSS(vector<QString> &vecAllChart)
    {
        vecAllChart.push_back("    table_zfzbh_zb_css = \"\"\"");
        vecAllChart.push_back("    <style>");
        vecAllChart.push_back("        .zfzbh-zb-table {max-width: 100% !important; width: 100% !important; margin-left: 0 !important; table-layout: fixed !important;"
                           "border: 1px solid #ddd !important; border-collapse: collapse !important;}");
        vecAllChart.push_back("        .zfzbh-zb-table th:nth-child(1), td:nth-child(1) { width: 10% !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th:nth-child(2), td:nth-child(2) { width: 25% !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th:nth-child(3), td:nth-child(3) { width: 15% !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th:nth-child(4), td:nth-child(4) { width: 10% !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th:nth-child(5), td:nth-child(5) { width: 8% !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th:nth-child(6), td:nth-child(6) { width: 32% !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th,");
        vecAllChart.push_back("        .zfzbh-zb-table td {border: 1px solid #ddd !important; word-break: break-word !important; white-space: normal !important; "
                           "padding: 8px 12px !important; font-size: 15px !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table th {background-color: #f8f9fa !important; font-weight: bold !important; }");
        vecAllChart.push_back("        .zfzbh-zb-table tr:nth-child(even) {background-color: #f2f2f2 !important; }");
        vecAllChart.push_back("    </style>");
        vecAllChart.push_back("    \"\"\"");
        vecAllChart.push_back("");

        vecAllChart.push_back("    table_zzcbh_gjxm_css = \"\"\"");
        vecAllChart.push_back("    <style>");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table {max-width: 100% !important; width: 100% !important; margin-left: 0 !important; table-layout: fixed !important;"
                           "border: 1px solid #ddd !important; border-collapse: collapse !important;}");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th:nth-child(1), td:nth-child(1) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th:nth-child(2), td:nth-child(2) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th:nth-child(3), td:nth-child(3) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th:nth-child(4), td:nth-child(4) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th:nth-child(5), td:nth-child(5) { width: 40% !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th,");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table td {border: 1px solid #ddd !important; word-break: break-word !important; white-space: normal !important; "
                           "padding: 8px 12px !important; font-size: 15px !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table th {background-color: #f8f9fa !important; font-weight: bold !important; }");
        vecAllChart.push_back("        .zcfzb-zzcbh-gjxm-table tr:nth-child(even) {background-color: #f2f2f2 !important; }");
        vecAllChart.push_back("    </style>");
        vecAllChart.push_back("    \"\"\"");
        vecAllChart.push_back("");

        vecAllChart.push_back("    table_zfzbh_gjxm_css = \"\"\"");
        vecAllChart.push_back("    <style>");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table {max-width: 100% !important; width: 100% !important; margin-left: 0 !important; table-layout: fixed !important;"
                           "border: 1px solid #ddd !important; border-collapse: collapse !important;}");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th:nth-child(1), td:nth-child(1) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th:nth-child(2), td:nth-child(2) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th:nth-child(3), td:nth-child(3) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th:nth-child(4), td:nth-child(4) { width: 15% !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th:nth-child(5), td:nth-child(5) { width: 40% !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th,");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table td {border: 1px solid #ddd !important; word-break: break-word !important; white-space: normal !important; "
                           "padding: 8px 12px !important; font-size: 15px !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table th {background-color: #f8f9fa !important; font-weight: bold !important; }");
        vecAllChart.push_back("        .zcfzb-zfzbh-gjxm-table tr:nth-child(even) {background-color: #f2f2f2 !important; }");
        vecAllChart.push_back("    </style>");
        vecAllChart.push_back("    \"\"\"");
        vecAllChart.push_back("");
    }
#endif
#if 0
        if (!strListAdv.empty())
        {
            vecAllLine.push_back("            <div class=\"cy good\">");
            strLine = "                <h2>";
            if (strListAdv.count() > 1)
                strTemp.sprintf("%d大", strListAdv.count());
            else
                strTemp = "主要";
            strLine += strTemp + "亮点</h2>";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("                <ul>");
            for (int i=0; i<strListAdv.count(); ++i)
            {
                strLine = "                    <li><b>";
                strLine += strListAdv.at(i);
                strLine += "</b>：这是一段测试的文字，没有任何意义</li>";
                vecAllLine.push_back(strLine);
            }
            vecAllLine.push_back("                </ul>");
            vecAllLine.push_back("            </div>");
        }
        if (!strListWeak.empty())
        {
            vecAllLine.push_back("            <div class=\"cy risk\">");
            strLine = "                <h2>";
            if (strListWeak.count() > 1)
                strTemp.sprintf("%d大", strListWeak.count());
            else
                strTemp = "主要";
            strLine += strTemp + "风险</h2>";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("                <ul>");
            for (int i=0; i<strListWeak.count(); ++i)
            {
                strLine = "                    <li>";
                strLine += strListWeak.at(i);
                strLine += "</li>";
                vecAllLine.push_back(strLine);
            }
            vecAllLine.push_back("                </ul>");
            vecAllLine.push_back("            </div>");
        }
        if (!strListYD.empty())
        {
            vecAllLine.push_back("            <div class=\"cy suggestion\">");
            strLine = "                <h2>";
            if (strListYD.count() > 1)
                strTemp.sprintf("%d大", strListYD.count());
            else
                strTemp = "主要";
            strLine += strTemp + "建议</h2>";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("                <ul>");
            for (int i=0; i<strListYD.count(); ++i)
            {
                strLine = "                    <li>";
                strLine += strListYD.at(i);
                strLine += "</li>";
                vecAllLine.push_back(strLine);
            }
            vecAllLine.push_back("                </ul>");
            vecAllLine.push_back("            </div>");
        }
#endif
#if 0
        vecAllLine.push_back("            <div class=\"cy-h-container\"> ");
        if (!strListAdv.empty())
        {
            vecAllLine.push_back("                <div class=\"cy-h good-h\">");
            strLine = "                    <h3>";
            if (strListAdv.count() > 1)
                strTemp.sprintf("%d大", strListAdv.count());
            else
                strTemp = "主要";
            strLine += strTemp + "亮点</h3>";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("                    <ul>");
            for (int i=0; i<strListAdv.count(); ++i)
            {
                strLine = "                        <li>";
                strLine += strListAdv.at(i);
                strLine += "</li>";
                vecAllLine.push_back(strLine);
            }
            vecAllLine.push_back("                    </ul>");
            vecAllLine.push_back("                </div>");
        }
        if (!strListWeak.empty())
        {
            vecAllLine.push_back("                <div class=\"cy-h risk-h\">");
            strLine = "                    <h3>";
            if (strListWeak.count() > 1)
                strTemp.sprintf("%d大", strListWeak.count());
            else
                strTemp = "主要";
            strLine += strTemp + "风险</h3>";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("                    <ul>");
            for (int i=0; i<strListWeak.count(); ++i)
            {
                strLine = "                        <li>";
                strLine += strListWeak.at(i);
                strLine += "</li>";
                vecAllLine.push_back(strLine);
            }
            vecAllLine.push_back("                    </ul>");
            vecAllLine.push_back("                </div>");
        }
        if (!strListYD.empty())
        {
            vecAllLine.push_back("                <div class=\"cy-h suggestion-h\">");
            strLine = "                    <h3>";
            if (strListYD.count() > 1)
                strTemp.sprintf("%d大", strListYD.count());
            else
                strTemp = "主要";
            strLine += strTemp + "建议</h3>";
            vecAllLine.push_back(strLine);
            vecAllLine.push_back("                    <ul>");
            for (int i=0; i<strListYD.count(); ++i)
            {
                strLine = "                        <li>";
                strLine += strListYD.at(i);
                strLine += "</li>";
                vecAllLine.push_back(strLine);
            }
            vecAllLine.push_back("                    </ul>");
            vecAllLine.push_back("                </div>");
        }
        vecAllLine.push_back("            </div>");
#endif
#if 0
        vecTable.push_back("    table_zcfzb_zfzbh_gjxm = Table()");
        strLine = "    headers_zcfzb_zfzbh_gjxm = [\"项目\", \"";
        strLine += cwbb.zcfzb.strQCName /*+ "(单位：" + cwbb.zcfzb.strDW + ")"*/;
        strLine += "\", \"";
        strLine += cwbb.zcfzb.strQMName/* + "(单位：" + cwbb.zcfzb.strDW + ")"*/;
        strLine += "\", \"变动幅度\", \"评价\"]";
        vecTable.push_back(strLine);
        vecTable.push_back("    rows_zcfzb_zfzbh_gjxm = [");
        nXMIndex = 0;
        for (int i=vecfz_change.size()-1; i>=0; --i)
        {
            ZCFZB_Item item = vecfz_change.at(i);
            ++nXMIndex;

            strTemp.sprintf("%d", nXMIndex);
            strLine = "        [\"" + item.strName + "\", \"";
            strLine += CWTJ_Base::GetLocaleDouble(item.dqc);
            strLine += "\", \"";
            strLine += CWTJ_Base::GetLocaleDouble(item.dqm);
            strLine += "\", \"";

            if (qFuzzyCompare(item.dqc, item.dqm))
                strLine += "-";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strLine += strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strLine += "↑" + CWTJ_Base::GetLocaleDouble(item.dqm);
                    else
                        strLine += "↓" + CWTJ_Base::GetLocaleDouble(item.dqm);
                }
            }

            strLine += "\", \"";
            strLine += cwtjzb.GetFZZBFX(cwbb, item, ehy);
            strLine += "\"],";
            vecTable.push_back(strLine);
        }

        vecTable.push_back("    ]");
        vecTable.push_back("    table_zcfzb_zfzbh_gjxm.add(headers_zcfzb_zfzbh_gjxm, rows_zcfzb_zfzbh_gjxm)");
        vecTable.push_back("    table_zcfzb_zfzbh_gjxm_html = table_zcfzb_zfzbh_gjxm.render_embed().replace('<table',"
                           " '<table class=\"zcfzb-zfzbh-gjxm-table\"')");
#endif
#if 0
        vecTable.push_back("    table_zcfzb_zzcbh_gjxm = Table()");
        strLine = "    headers_zcfzb_zzcbh_gjxm = [\"项目\", \"";
        strLine += cwbb.zcfzb.strQCName /*+ "(单位：" + cwbb.zcfzb.strDW + ")"*/;
        strLine += "\", \"";
        strLine += cwbb.zcfzb.strQMName/* + "(单位：" + cwbb.zcfzb.strDW + ")"*/;
        strLine += "\", \"变动幅度\", \"评价\"]";
        vecTable.push_back(strLine);
        vecTable.push_back("    rows_zcfzb_zzcbh_gjxm = [");
        nXMIndex = 0;
        for (int i=veczc_change.size()-1; i>=0; --i)
        {
            ZCFZB_Item item = veczc_change.at(i);
            if ((item.dqc==0.0f && item.dqm==0.0f && item.strName!="存货") || item.dqm<0.0f)
                continue;

            ++nXMIndex;

            strTemp.sprintf("%d", nXMIndex);
            strLine = "        [\"" + item.strName + "\", \"";
            strLine += CWTJ_Base::GetLocaleDouble(item.dqc);
            strLine += "\", \"";
            strLine += CWTJ_Base::GetLocaleDouble(item.dqm);
            strLine += "\", \"";

            if (qFuzzyCompare(item.dqc, item.dqm))
                strLine += "-";
            else
            {
                if (item.dqc != 0.0f)
                {
                    strTemp = CWTJ_Base::GetChangeBFB(item.dqm, item.dqc);
                    if (strTemp.left(1) == "+")
                        strTemp.replace("+", "↑");
                    else if (strTemp.left(1) == "-")
                        strTemp.replace("-", "↓");
                    strLine += strTemp;
                }
                else
                {
                    if (item.dqm > 0.0f)
                        strLine += "↑" + CWTJ_Base::GetLocaleDouble(item.dqm);
                    else
                        strLine += "↓" + CWTJ_Base::GetLocaleDouble(item.dqm);
                }
            }

            strLine += "\", \"";
            strLine += cwtjzb.GetZCZBFX(cwbb, item, ehy);
            strLine += "\"],";
            vecTable.push_back(strLine);
        }

        vecTable.push_back("    ]");
        vecTable.push_back("    table_zcfzb_zzcbh_gjxm.add(headers_zcfzb_zzcbh_gjxm, rows_zcfzb_zzcbh_gjxm)");
        vecTable.push_back("    table_zcfzb_zzcbh_gjxm_html = table_zcfzb_zzcbh_gjxm.render_embed().replace('<table',"
                           " '<table class=\"zcfzb-zzcbh-gjxm-table\"')");
#endif
#if 0 // 折线图
    vecAllChart.push_back("    line_zcfzb_zfzbh = (");
    strLine = "        Line(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme() + "\"))";
    vecAllChart.push_back(strLine);
    strLine = "        .add_xaxis([\"" + cwbb.zcfzb.strQCName + "\", \"" + cwbb.zcfzb.strQMName + "\"])";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(series_name=\"负债合计\", y_axis=[" + CWTJ_Base::GetStrDouble(dfzhj_qc) +", " + CWTJ_Base::GetStrDouble(dfzhj_qm) + "],";
    strLine += "is_smooth=True, symbol=\"circle\", symbol_size=8, linestyle_opts=opts.LineStyleOpts(width=3), ";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("            label_opts=opts.LabelOpts(is_show=True, formatter=\"{c}\"), "
            " areastyle_opts=opts.AreaStyleOpts(opacity=0.4, color=\"" + strColor1 + "\"), "
            " itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor1 + "\"))");
    strLine = "        .add_yaxis(series_name=\"流动负债合计\", y_axis=[" + CWTJ_Base::GetStrDouble(dldfzhj_qc) +", " + CWTJ_Base::GetStrDouble(dldfzhj_qm) + "],";
    strLine += "areastyle_opts=opts.AreaStyleOpts(opacity=0.4, color=\"" + strColor2 + "\"), itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor2 + "\") )";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(series_name=\"非流动负债合计\", y_axis=[" + CWTJ_Base::GetStrDouble(dfldfzhj_qc) +", " + CWTJ_Base::GetStrDouble(dfldfzhj_qm) + "],";
    strLine += "areastyle_opts=opts.AreaStyleOpts(opacity=0.4, color=\"" + strColor3 + "\"), itemstyle_opts=opts.ItemStyleOpts(color=\"" + strColor3 + "\") )";
    vecAllChart.push_back(strLine);

    vecAllChart.push_back("        .set_global_opts(");
    strLine = "            title_opts=opts.TitleOpts(title=\"负债期初期末对比情况\", subtitle=\"单位：" + cwbb.zcfzb.strDW + "\"),";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("            tooltip_opts=opts.TooltipOpts(trigger=\"axis\"),");
    vecAllChart.push_back("            yaxis_opts=opts.AxisOpts(name=\"金额（" + cwbb.zcfzb.strDW + "）\", axislabel_opts=opts.LabelOpts(formatter=\"{value}\"),splitline_opts=opts.SplitLineOpts(is_show=True)),");
    vecAllChart.push_back("            xaxis_opts=opts.AxisOpts(boundary_gap=True, axislabel_opts=opts.LabelOpts(rotate=0))");
    vecAllChart.push_back("        )");
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    line_zcfzb_zfzbh_html = line_zcfzb_zfzbh.render_embed()");
    vecAllChart.push_back("");
#endif

#if 0 // 柱状图
    vecAllChart.push_back("    bar_zcfzb_zfzbh = (");
    strLine = "        Bar(init_opts=opts.InitOpts(theme=\"" + CWTJ_Base::GetTheme() + "\"))";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("        .add_xaxis([\"负债合计\", \"流动负债合计\", \"非流动负债合计\"])");
    strLine = "        .add_yaxis(\"\", ["; // 这里设置为空
    strLine += CWTJ_Base::GetStrDouble(dfzhj_qc);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(dldfzhj_qc);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(dfldfzhj_qc);
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
    strLine += strColor1;
    strLine += "', '";
    strLine += strColor3;
    strLine += "', '";
    strLine += strColor3;
    strLine += "']}[params.dataIndex]; }}\"), border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = "            label_opts=opts.LabelOpts(position='left', distance=2, font_size=12, formatter=JsCode(\"\"\"function(params) {return '";
    strLine += cwbb.zcfzb.strQCName;
    strLine += "\\\\n' + params.value.toLocaleString();}\"\"\")), bar_width=25)";
    vecAllChart.push_back(strLine);
    strLine = "        .add_yaxis(\"\", [";
    strLine += CWTJ_Base::GetStrDouble(dfzhj_qm);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(dldfzhj_qm);
    strLine += ", ";
    strLine += CWTJ_Base::GetStrDouble(dfldfzhj_qm);
    strLine += "], ";
    vecAllChart.push_back(strLine);
    strLine = "            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f\"function(params) {{ return {['";
    strLine += strColor2;
    strLine += "', '";
    strLine += strColor4;
    strLine += "', '";
    strLine += strColor4;
    strLine += "']}[params.dataIndex]; }}\"), border_width=0),";
    vecAllChart.push_back(strLine);
    strLine = "            label_opts=opts.LabelOpts(position='right', distance=2, font_size=12, formatter=JsCode(\"\"\"function(params) {return '";
    strLine += cwbb.zcfzb.strQMName;
    strLine += "\\\\n' + params.value.toLocaleString();}\"\"\")), bar_width=25)";
    vecAllChart.push_back(strLine);
    strLine = "        .set_global_opts(title_opts=opts.TitleOpts(title=\"负债期初期末对比情况\", subtitle=\"单位：";
    strLine += cwbb.zcfzb.strDW + "\"), legend_opts=opts.LegendOpts(is_show=False))";
    vecAllChart.push_back(strLine);
    vecAllChart.push_back("    )");
    vecAllChart.push_back("    bar_zcfzb_zfzbh_html = bar_zcfzb_zfzbh.render_embed()");
    vecAllChart.push_back("");
#endif
